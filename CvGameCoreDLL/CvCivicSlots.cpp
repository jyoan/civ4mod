// CvCivicSlots.cpp (added by Trait Workshop)
//
// CivicOptionExtraSlots of the traits: several civics of one civic option at a time. A civic option has 1 + its extra
// slots (CvPlayer::getNumCivicSlots), and the civics of the player are one flat array of entries (CvPlayer::getCivicEntry).
//
// At the end: the parts of verifyCivics and canRevolution.

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvArea.h"
#include "CvGameAI.h"
#include "CvMap.h"
#include "CvPlot.h"
#include "CvRandom.h"
#include "CvTeamAI.h"
#include "CvGameCoreUtils.h"
#include "CvPlayerAI.h"
#include "CvPlayer.h"
#include "CvArtFileMgr.h"
#include "CvDiploParameters.h"
#include "CvInitCore.h"
#include "CyArgsList.h"
#include "CvInfos.h"
#include "CvPopupInfo.h"
#include "FProfiler.h"
#include "CvGameTextMgr.h"
#include "CyCity.h"
#include "CyPlot.h"
#include "CyUnit.h"
#include "CyPlayer.h"
#include "CvEventReporter.h"
#include "CvDLLInterfaceIFaceBase.h"
#include "CvDLLEntityIFaceBase.h"
#include "CvDLLEngineIFaceBase.h"
#include "CvDLLFAStarIFaceBase.h"
#include "CvDLLPythonIFaceBase.h"

// Civic slots (added by Trait Workshop): see CvPlayer.h
int CvPlayer::getNumCivicEntries()
{
	return GC.getNumCivicOptionInfos() * MAX_CIVIC_SLOTS;
}

int CvPlayer::getCivicEntry(CivicOptionTypes eCivicOption, int iSlot)
{
	return iSlot * GC.getNumCivicOptionInfos() + eCivicOption;
}

CivicTypes CvPlayer::getCivicByEntry(int iEntry) const
{
	FAssertMsg(iEntry >= 0 && iEntry < getNumCivicEntries(), "iEntry is expected to be within bounds");
	return m_paeCivics[iEntry];
}

// 1 + CivicOptionExtraSlots of the traits, from 1 to MAX_CIVIC_SLOTS
int CvPlayer::getNumCivicSlots(CivicOptionTypes eCivicOption) const
{
	if (getLeaderType() == NO_LEADER)
	{
		return 1;
	}

	return range(1 + sumTraitValues(&CvTraitInfo::getCivicOptionExtraSlots, eCivicOption), 1, MAX_CIVIC_SLOTS);
}

CivicTypes CvPlayer::getCivicSlot(CivicOptionTypes eCivicOption, int iSlot) const
{
	FAssertMsg(eCivicOption >= 0 && eCivicOption < GC.getNumCivicOptionInfos(), "eCivicOption is expected to be within bounds");
	FAssertMsg(iSlot >= 0 && iSlot < MAX_CIVIC_SLOTS, "iSlot is expected to be within bounds");
	return m_paeCivics[getCivicEntry(eCivicOption, iSlot)];
}

void CvPlayer::getCivicsArray(CivicTypes* paeCivics) const
{
	int iI;

	for (iI = 0; iI < getNumCivicEntries(); iI++)
	{
		paeCivics[iI] = m_paeCivics[iI];
	}
}

// Empties the slots the traits no longer give, and the other slots of a civic option a resolution forces. Not while
// setCivicSlot or revolution is changing the civics: the last of them calls this
void CvPlayer::verifyCivicSlots()
{
	int iI;
	int iSlot;

	if (m_iCivicChangeDepth > 0 || m_paeCivics == NULL)
	{
		return;
	}

	for (iI = 0; iI < GC.getNumCivicOptionInfos(); iI++)
	{
		int iNumSlots = -1;	// only looked up for a civic option with a civic in another slot

		for (iSlot = MAX_CIVIC_SLOTS - 1; iSlot > 0; iSlot--)
		{
			if (getCivicSlot((CivicOptionTypes)iI, iSlot) != NO_CIVIC)
			{
				if (iNumSlots < 0)
				{
					iNumSlots = isForcedCivicOption((CivicOptionTypes)iI) ? 1 : getNumCivicSlots((CivicOptionTypes)iI);
				}
				if (iSlot >= iNumSlots)
				{
					setCivicSlot((CivicOptionTypes)iI, iSlot, NO_CIVIC);
				}
			}
		}
	}
}

// Puts the civic in slot 0 of its civic option, unless the array already has it in a slot of that option
void CvPlayer::addCivicToArray(CivicTypes* paeCivics, CivicTypes eCivic)
{
	if (eCivic == NO_CIVIC || isCivicInArray(paeCivics, eCivic))
	{
		return;
	}

	paeCivics[GC.getCivicInfo(eCivic).getCivicOptionType()] = eCivic;
}

bool CvPlayer::isCivicInArray(const CivicTypes* paeCivics, CivicTypes eCivic)
{
	int iSlot;

	if (eCivic == NO_CIVIC)
	{
		return false;
	}

	for (iSlot = 0; iSlot < MAX_CIVIC_SLOTS; iSlot++)
	{
		if (paeCivics[getCivicEntry((CivicOptionTypes)GC.getCivicInfo(eCivic).getCivicOptionType(), iSlot)] == eCivic)
		{
			return true;
		}
	}

	return false;
}

// Whether the set of civics of the civic option differs from the player's (the order of the slots does not count)
bool CvPlayer::isCivicOptionChanged(const CivicTypes* paeNewCivics, CivicOptionTypes eCivicOption) const
{
	int iSlot;

	for (iSlot = 0; iSlot < MAX_CIVIC_SLOTS; iSlot++)
	{
		CivicTypes eNewCivic = paeNewCivics[getCivicEntry(eCivicOption, iSlot)];
		if (eNewCivic != NO_CIVIC && !isCivic(eNewCivic))
		{
			return true;
		}

		CivicTypes eOldCivic = getCivicSlot(eCivicOption, iSlot);
		if (eOldCivic != NO_CIVIC && !isCivicInArray(paeNewCivics, eOldCivic))
		{
			return true;
		}
	}

	return false;
}

// Rearranges the new civics of each civic option: a civic the player keeps stays in its slot, the new civics fill the other
// slots in order, slot 0 is not empty while another slot has a civic, and a civic is in the array only once
void CvPlayer::arrangeCivicSlots(CivicTypes* paeNewCivics) const
{
	CivicTypes aeNew[MAX_CIVIC_SLOTS];
	CivicTypes aeResult[MAX_CIVIC_SLOTS];
	int iI;
	int iSlot;
	int iOtherSlot;

	for (iI = 0; iI < GC.getNumCivicOptionInfos(); iI++)
	{
		for (iSlot = 0; iSlot < MAX_CIVIC_SLOTS; iSlot++)
		{
			aeNew[iSlot] = paeNewCivics[getCivicEntry((CivicOptionTypes)iI, iSlot)];
			aeResult[iSlot] = NO_CIVIC;
			for (iOtherSlot = 0; iOtherSlot < iSlot; iOtherSlot++)
			{
				if (aeNew[iOtherSlot] == aeNew[iSlot])
				{
					aeNew[iSlot] = NO_CIVIC;
					break;
				}
			}
		}

		// The civics the player keeps, in their slots
		for (iSlot = 0; iSlot < MAX_CIVIC_SLOTS; iSlot++)
		{
			if (aeNew[iSlot] == NO_CIVIC)
			{
				continue;
			}
			for (iOtherSlot = 0; iOtherSlot < MAX_CIVIC_SLOTS; iOtherSlot++)
			{
				if (getCivicSlot((CivicOptionTypes)iI, iOtherSlot) == aeNew[iSlot])
				{
					aeResult[iOtherSlot] = aeNew[iSlot];
					aeNew[iSlot] = NO_CIVIC;
					break;
				}
			}
		}

		// The new civics, in the empty slots
		for (iSlot = 0; iSlot < MAX_CIVIC_SLOTS; iSlot++)
		{
			if (aeNew[iSlot] == NO_CIVIC)
			{
				continue;
			}
			for (iOtherSlot = 0; iOtherSlot < MAX_CIVIC_SLOTS; iOtherSlot++)
			{
				if (aeResult[iOtherSlot] == NO_CIVIC)
				{
					aeResult[iOtherSlot] = aeNew[iSlot];
					break;
				}
			}
		}

		// Slot 0 not empty
		if (aeResult[0] == NO_CIVIC)
		{
			for (iSlot = 1; iSlot < MAX_CIVIC_SLOTS; iSlot++)
			{
				if (aeResult[iSlot] != NO_CIVIC)
				{
					aeResult[0] = aeResult[iSlot];
					aeResult[iSlot] = NO_CIVIC;
					break;
				}
			}
		}

		for (iSlot = 0; iSlot < MAX_CIVIC_SLOTS; iSlot++)
		{
			paeNewCivics[getCivicEntry((CivicOptionTypes)iI, iSlot)] = aeResult[iSlot];
		}
	}
}

void CvPlayer::setCivicSlot(CivicOptionTypes eIndex, int iSlot, CivicTypes eNewValue)
{
	CvWString szBuffer;
	CivicTypes eOldCivic;
	int iI;

	FAssertMsg(eIndex >= 0, "eIndex is expected to be non-negative (invalid Index)");
	FAssertMsg(eIndex < GC.getNumCivicOptionInfos(), "eIndex is expected to be within maximum bounds (invalid Index)");
	FAssertMsg(iSlot >= 0 && iSlot < MAX_CIVIC_SLOTS, "iSlot is expected to be within bounds");
	FAssertMsg(eNewValue >= NO_CIVIC, "eNewValue is expected to be NO_CIVIC or more (invalid Index)");
	FAssertMsg(eNewValue < GC.getNumCivicInfos(), "eNewValue is expected to be within maximum bounds (invalid Index)");

	eOldCivic = getCivicSlot(eIndex, iSlot);

	if (eOldCivic != eNewValue)
	{
		m_iCivicChangeDepth++;	// civic slots (added by Trait Workshop): verifyCivicSlots waits until the end

		m_paeCivics[getCivicEntry(eIndex, iSlot)] = eNewValue;

		if (eOldCivic != NO_CIVIC)
		{
			processCivics(eOldCivic, -1);
		}
		if (getCivicSlot(eIndex, iSlot) != NO_CIVIC)
		{
			processCivics(getCivicSlot(eIndex, iSlot), 1);
		}

		// ConditionalFreeTraits (PrereqCivic, bFavoriteCivic, StateReligion; added by Trait Workshop)
		updateConditionalTraits();

		// OnRevoke and OnAdopt of the civics (added by Trait Workshop). Not for the civics set at the start of the game
		if (GC.getGameINLINE().isFinalInitialized())
		{
			if (eOldCivic != NO_CIVIC && GC.getCivicInfo(eOldCivic).getEvents().has(CIVIC_EVENT_REVOKE))
			{
				doCivicEvent(eOldCivic, CIVIC_EVENT_REVOKE);
			}
			if (getCivicSlot(eIndex, iSlot) != NO_CIVIC && GC.getCivicInfo(getCivicSlot(eIndex, iSlot)).getEvents().has(CIVIC_EVENT_ADOPT))
			{
				doCivicEvent(getCivicSlot(eIndex, iSlot), CIVIC_EVENT_ADOPT);
			}

			// PyOnCivicChanged of the traits (added by Trait Workshop): once per slot that changes
			if (!(gDLL->GetWorldBuilderMode()))
			{
				doTraitPythonHook(TRAIT_PYHOOK_CIVIC_CHANGED, CvTraitHookArgs().addInt(getCivicSlot(eIndex, iSlot)).addInt(eOldCivic));
			}
		}

		GC.getGameINLINE().updateSecretaryGeneral();

		// bClosedBorders (added by Trait Workshop): the units of other teams leave the territory
		if (getCivicSlot(eIndex, iSlot) != NO_CIVIC && GC.getCivicInfo(getCivicSlot(eIndex, iSlot)).isClosedBorders() && GC.getGameINLINE().isFinalInitialized())
		{
			GC.getMapINLINE().verifyUnitValidPlot();
		}

		GC.getGameINLINE().AI_makeAssignWorkDirty();

		if (GC.getGameINLINE().isFinalInitialized())
		{
			// FoodProduction (added by Trait Workshop): the growth and the production shown on the cities, as changeMilitaryFoodProductionCount
			if (getTeam() == GC.getGameINLINE().getActiveTeam())
			{
				gDLL->getInterfaceIFace()->setDirty(CityInfo_DIRTY_BIT, true);
			}

			if (gDLL->isDiplomacy() && (gDLL->getDiplomacyPlayer() == getID()))
			{
				gDLL->updateDiplomacyAttitude(true);
			}

			if (!isBarbarian())
			{
				if (getCivicSlot(eIndex, iSlot) != NO_CIVIC)
				{
					if (getCivicSlot(eIndex, iSlot) != getInitialCivic(eIndex))	// with ReplacedCivic (changed by Trait Workshop)
					{
						for (iI = 0; iI < MAX_PLAYERS; iI++)
						{
							if (GET_PLAYER((PlayerTypes)iI).isAlive())
							{
								if (GET_TEAM(getTeam()).isHasMet(GET_PLAYER((PlayerTypes)iI).getTeam()))
								{
									szBuffer = gDLL->getText("TXT_KEY_MISC_PLAYER_ADOPTED_CIVIC", getNameKey(), GC.getCivicInfo(getCivicSlot(eIndex, iSlot)).getTextKeyWide());
									gDLL->getInterfaceIFace()->addMessage(((PlayerTypes)iI), false, GC.getEVENT_MESSAGE_TIME(), szBuffer, "AS2D_CIVIC_ADOPT", MESSAGE_TYPE_MAJOR_EVENT);
								}
							}
						}

						szBuffer = gDLL->getText("TXT_KEY_MISC_PLAYER_ADOPTED_CIVIC", getNameKey(), GC.getCivicInfo(getCivicSlot(eIndex, iSlot)).getTextKeyWide());
						GC.getGameINLINE().addReplayMessage(REPLAY_MESSAGE_MAJOR_EVENT, getID(), szBuffer);
					}
				}
			}
		}

		// Civic slots (added by Trait Workshop): a trait this civic gave or took away may change the slots
		m_iCivicChangeDepth--;
		verifyCivicSlots();
	}
}

// ReplacedCivic of the civics (added by Trait Workshop): the civic that replaces the one of slot 0, if the player can adopt it.
// Not a civic of another slot
void CvPlayer::adoptReplacingCivic(CivicOptionTypes eCivicOption)
{
	int iJ;

	for (iJ = 0; iJ < GC.getNumCivicInfos(); iJ++)
	{
		if (GC.getCivicInfo((CivicTypes)iJ).getReplacedCivic() == getCivics(eCivicOption) && canDoCivics((CivicTypes)iJ) && !isCivic((CivicTypes)iJ))
		{
			setCivics(eCivicOption, (CivicTypes)iJ);
			break;
		}
	}
}

// Civic slots (added by Trait Workshop): every civic the player can adopt is in another slot, so one moves to slot 0
void CvPlayer::moveCivicToFirstSlot(CivicOptionTypes eCivicOption)
{
	int iSlot;

	if (!canDoCivics(getCivics(eCivicOption)))
	{
		for (iSlot = 1; iSlot < MAX_CIVIC_SLOTS; iSlot++)
		{
			CivicTypes eOther = getCivicSlot(eCivicOption, iSlot);
			if (eOther != NO_CIVIC && canDoCivics(eOther))
			{
				setCivicSlot(eCivicOption, iSlot, NO_CIVIC);
				setCivics(eCivicOption, eOther);
				break;
			}
		}
	}
}

// The other civic slots (added by Trait Workshop): a civic the player can no longer adopt gives way to the civic that
// replaces it, or leaves its slot empty
void CvPlayer::verifyOtherCivicSlots()
{
	int iSlot;
	int iI;
	int iJ;

	for (iSlot = 1; iSlot < MAX_CIVIC_SLOTS; iSlot++)
	{
		for (iI = 0; iI < GC.getNumCivicOptionInfos(); iI++)
		{
			CivicTypes eCivic = getCivicSlot((CivicOptionTypes)iI, iSlot);
			if (eCivic != NO_CIVIC && !canDoCivics(eCivic))
			{
				CivicTypes eNewCivic = NO_CIVIC;
				for (iJ = 0; iJ < GC.getNumCivicInfos(); iJ++)
				{
					if (GC.getCivicInfo((CivicTypes)iJ).getReplacedCivic() == eCivic && canDoCivics((CivicTypes)iJ) && !isCivic((CivicTypes)iJ))
					{
						eNewCivic = (CivicTypes)iJ;
						break;
					}
				}
				setCivicSlot((CivicOptionTypes)iI, iSlot, eNewCivic);
			}
		}
	}
}

// A new civic the player cannot adopt (PrereqOrTraits, DisableTraits of the civics; added by Trait Workshop). BtS
// relies on the civics screen and the popups to offer only valid civics, but the popup for a new tech offers the
// civics of the tech without checking canDoCivics: the revolution set the civic, gave anarchy, and verifyCivics
// took the civic back at the start of the turn. This also keeps that popup from appearing.
// Civic slots (added by Trait Workshop): every slot, and a civic the player already runs in another slot is not new.
bool CvPlayer::canAdoptCivicEntries(const CivicTypes* paeNewCivics) const
{
	int iI;
	int iSlot;
	int iOtherSlot;

	for (iI = 0; iI < getNumCivicEntries(); ++iI)
	{
		if (paeNewCivics[iI] != NO_CIVIC && !isCivic(paeNewCivics[iI]) && !canDoCivics(paeNewCivics[iI]))
		{
			return false;
		}
	}

	// Civic slots (added by Trait Workshop): a civic only in the slots of its own civic option that the traits give, and
	// not twice
	for (iI = 0; iI < GC.getNumCivicOptionInfos(); ++iI)
	{
		for (iSlot = 0; iSlot < MAX_CIVIC_SLOTS; ++iSlot)
		{
			CivicTypes eCivic = paeNewCivics[getCivicEntry((CivicOptionTypes)iI, iSlot)];
			if (eCivic == NO_CIVIC)
			{
				continue;
			}
			if (GC.getCivicInfo(eCivic).getCivicOptionType() != iI || iSlot >= getNumCivicSlots((CivicOptionTypes)iI))
			{
				return false;
			}
			for (iOtherSlot = 0; iOtherSlot < iSlot; ++iOtherSlot)
			{
				if (paeNewCivics[getCivicEntry((CivicOptionTypes)iI, iOtherSlot)] == eCivic)
				{
					return false;
				}
			}
		}
	}

	return true;
}

// bNoForcedCivics (added by Trait Workshop): the new civics decide, so a player who stops such a civic takes the forced
// civics in the same revolution
bool CvPlayer::hasNoForcedCivics(const CivicTypes* paeNewCivics) const
{
	int iI;

	for (iI = 0; iI < getNumCivicEntries(); ++iI)
	{
		if (paeNewCivics[iI] != NO_CIVIC && GC.getCivicInfo(paeNewCivics[iI]).isNoForcedCivics())
		{
			return true;
		}
	}

	return false;
}
