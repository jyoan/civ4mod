// CvTeamTags.cpp (added by Trait Workshop)
//
// The other functions of CvTeam added by Trait Workshop, moved out of CvTeam.cpp: the trait flags and sums of the players
// of a team (hasPlayerTraitFlag, sumPlayerTraitValues), the hooks of war and peace, the cost and the ban of the techs,
// the declared and the defensive wars, the order of the circumnavigations and the religions a team claims.
//
// At the end: the larger parts of the mod in declareWar, makePeace, setAtWar, setVassal, makeHasMet, setHasTech and
// getResearchCost.

#include "CvGameCoreDLL.h"
#include "CvPlayerAI.h"
#include "CvDefines.h"
#include "CvGameCoreUtils.h"
#include "CvGlobals.h"
#include "CvTeamAI.h"
#include "CvGameAI.h"
#include "CvMap.h"
#include "CvPlot.h"
#include "CvTeam.h"
#include "CvDLLInterfaceIFaceBase.h"
#include "CvEventReporter.h"
#include "CvDLLEngineIFaceBase.h"
#include "CvArtFileMgr.h"
#include "CvDiploParameters.h"
#include "CvInfos.h"
#include "CvPopupInfo.h"
#include "CvDLLPythonIFaceBase.h"
#include "CyArgsList.h"
#include "FProfiler.h"

// PyOnWarDeclared (bWar) / PyOnPeaceMade of the traits (added by Trait Workshop): for each player of this team and of eTeam, with
// the other team, and for a war bAggressor (1 for this team, which declared it). A defensive pact or a vassal that joins the
// war declares it too, so its players are aggressors of that war; for a defensive pact (and the wars that follow from it)
// bDefensivePact is 1 for both sides. Not before the game starts, nor in the world builder
void CvTeam::doWarPeaceTraitPythonHooks(TeamTypes eTeam, bool bWar, bool bDefensivePact)
{
	TraitPythonHookTypes eHook = (bWar ? TRAIT_PYHOOK_WAR_DECLARED : TRAIT_PYHOOK_PEACE_MADE);
	CvTraitHookArgs aThisSide;
	CvTraitHookArgs aOtherSide;
	int iI;

	if (!(GC.getGameINLINE().isFinalInitialized()) || gDLL->GetWorldBuilderMode())
	{
		return;
	}

	// iOtherTeam, and for a war bAggressor and bDefensivePact
	aThisSide.addInt(eTeam);
	aOtherSide.addInt(getID());
	if (bWar)
	{
		aThisSide.addInt(1);
		aOtherSide.addInt(0);
		aThisSide.addInt(bDefensivePact);
		aOtherSide.addInt(bDefensivePact);
	}

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		CvPlayer& kPlayer = GET_PLAYER((PlayerTypes)iI);
		if (kPlayer.isAlive())
		{
			if (kPlayer.getTeam() == getID())
			{
				kPlayer.doTraitPythonHook(eHook, aThisSide);
			}
			else if (kPlayer.getTeam() == eTeam)
			{
				kPlayer.doTraitPythonHook(eHook, aOtherSide);
			}
		}
	}
}

// RivalTechCosts of the traits of the other teams (added by Trait Workshop): the % of the research cost of eTech, 0 if none, while a
// player with the trait is alive and does not have the tech yet, whether the teams have met or not. With several of them the highest %
// counts. peHolder: the player with that trait (NO_PLAYER if none), for the text
int CvTeam::getRivalTechCostModifier(TechTypes eTech, PlayerTypes* peHolder) const
{
	PlayerTypes eHolder = NO_PLAYER;
	int iBest = 0;
	int iModifier;
	int iI;

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		const CvPlayer& kHolder = GET_PLAYER((PlayerTypes)iI);
		if (!kHolder.isAlive() || kHolder.getTeam() == getID() || kHolder.isMinorCiv() || kHolder.isObserver() || GET_TEAM(kHolder.getTeam()).isHasTech(eTech))
		{
			continue;
		}

		iModifier = kHolder.getRivalTechCostModifier(eTech);
		if (iModifier != 0 && (eHolder == NO_PLAYER || iModifier > iBest))
		{
			iBest = iModifier;
			eHolder = (PlayerTypes)iI;
		}
	}

	if (peHolder != NULL)
	{
		*peHolder = eHolder;
	}

	return iBest;
}

// KnownTechCost/iModifier, KnownTechCost/iLimit and KnownTechCost/iUnknownModifier of the traits of the members (added by Trait Workshop):
// the % of the research cost of eTech, 0 if none. The other alive teams of full civilizations that this team has met and that have
// the tech are counted; iUnknownModifier is used when there is none. The member with the lowest % counts
int CvTeam::getKnownTechCostModifier(TechTypes eTech) const
{
	int iBest = 0;
	bool bAny = false;
	int iKnown = -1;
	int iI;

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		CvPlayer& kMember = GET_PLAYER((PlayerTypes)iI);
		if (!kMember.isAlive() || kMember.getTeam() != getID())
		{
			continue;
		}

		int iPerCiv = kMember.getKnownTechCostModifier();
		int iUnknown = kMember.getKnownTechCostUnknownModifier();
		if (iPerCiv == 0 && iUnknown == 0)
		{
			continue;
		}

		if (iKnown < 0)
		{
			iKnown = 0;
			for (int iJ = 0; iJ < MAX_CIV_TEAMS; iJ++)
			{
				CvTeam& kTeam = GET_TEAM((TeamTypes)iJ);
				if (iJ != getID() && kTeam.isAlive() && !kTeam.isMinorCiv() && !kTeam.isBarbarian() && isHasMet((TeamTypes)iJ) && kTeam.isHasTech(eTech))
				{
					iKnown++;
				}
			}
		}

		int iModifier;
		if (iKnown == 0)
		{
			iModifier = iUnknown;
		}
		else
		{
			iModifier = std::max(iPerCiv * iKnown, kMember.getKnownTechCostLimit());
		}
		if (!bAny || iModifier < iBest)
		{
			iBest = iModifier;
			bAny = true;
		}
	}

	return iBest;
}

// DisableTraits of the techs (added by Trait Workshop): a living player of the team has one of the traits. For the team the tech
// does not exist: it cannot have it (setHasTech: no research, trade, theft, free tech or tech of a team member), and the techs
// after it do not need it (CvPlayer::canResearch)
bool CvTeam::isTechDisabled(TechTypes eTech) const
{
	const std::vector<int>& aiTraits = GC.getTechInfo(eTech).getDisableTraitsVector();
	int iI;

	if (aiTraits.empty())
	{
		return false;
	}

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).isAlive() && GET_PLAYER((PlayerTypes)iI).getTeam() == getID() && GET_PLAYER((PlayerTypes)iI).hasDisableTrait(aiTraits))
		{
			return true;
		}
	}

	return false;
}

// A living player of the team has a trait that says yes (CvPlayer::hasTraitFlag; added by Trait Workshop)
bool CvTeam::hasPlayerTraitFlag(bool (CvTraitInfo::*pGetter)() const) const
{
	int iI;

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).isAlive() && GET_PLAYER((PlayerTypes)iI).getTeam() == getID() && GET_PLAYER((PlayerTypes)iI).hasTraitFlag(pGetter))
		{
			return true;
		}
	}

	return false;
}

bool CvTeam::hasPlayerTraitFlag(bool (CvTraitInfo::*pGetter)(int) const, int iArg) const
{
	int iI;

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).isAlive() && GET_PLAYER((PlayerTypes)iI).getTeam() == getID() && GET_PLAYER((PlayerTypes)iI).hasTraitFlag(pGetter, iArg))
		{
			return true;
		}
	}

	return false;
}

// The sum of a value of the traits (CvPlayer::sumTraitValues) over the living players of the team (added by Trait Workshop)
int CvTeam::sumPlayerTraitValues(int (CvTraitInfo::*pGetter)() const) const
{
	int iSum = 0;
	int iI;

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).isAlive() && GET_PLAYER((PlayerTypes)iI).getTeam() == getID())
		{
			iSum += GET_PLAYER((PlayerTypes)iI).sumTraitValues(pGetter);
		}
	}

	return iSum;
}

// A living player of the team runs a civic with the flag (added by Trait Workshop)
bool CvTeam::hasPlayerCivicFlag(bool (CvCivicInfo::*pGetter)() const) const
{
	int iI;

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).isAlive() && GET_PLAYER((PlayerTypes)iI).getTeam() == getID() && GET_PLAYER((PlayerTypes)iI).hasCivicFlag(pGetter))
		{
			return true;
		}
	}

	return false;
}

// The team knows a tech with bMapVisible (added by Trait Workshop): bHiddenTerritory of the civics no longer hides plots from it
bool CvTeam::hasMapVisibleTech() const
{
	int iI;

	for (iI = 0; iI < GC.getNumTechInfos(); iI++)
	{
		if (GC.getTechInfo((TechTypes)iI).isMapVisible() && isHasTech((TechTypes)iI))
		{
			return true;
		}
	}

	return false;
}

// A living player of the team has a trait with bIgnoreBonusObsolescence, or the bonus in NoObsoleteBonuses (added by Trait Workshop)
bool CvTeam::isBonusObsolescenceIgnored(BonusTypes eBonus) const
{
	return hasPlayerTraitFlag(&CvTraitInfo::isBonusObsolescenceIgnored, eBonus);
}

int CvTeam::getCircumnavigatedOrder() const
{
	return m_iCircumnavigatedOrder;
}

// The side that declared the war (added by Trait Workshop): this team declared the current war with eTeam. Set by declareWar
// (false for a team that joins by a defensive pact), copied from the team whose war a team joins (a permanent alliance, a new
// vassal or master), cleared by setAtWar (peace). Both sides are false for a war that no one declared (the start of the game)
bool CvTeam::isWarDeclaredOn(TeamTypes eTeam) const
{
	FAssertMsg(eTeam >= 0, "eTeam is expected to be non-negative (invalid Index)");
	FAssertMsg(eTeam < MAX_TEAMS, "eTeam is expected to be within maximum bounds (invalid Index)");
	return m_abWarDeclaredOn[eTeam];
}

// bDefensiveWar of ConditionalFreeTraits (added by Trait Workshop): at war with a team (not a minor civilization nor the
// barbarians) that declared that war on this team
bool CvTeam::isAtDefensiveWar() const
{
	int iI;

	for (iI = 0; iI < MAX_CIV_TEAMS; iI++)
	{
		if (iI != getID() && GET_TEAM((TeamTypes)iI).isAlive() && !GET_TEAM((TeamTypes)iI).isMinorCiv())
		{
			if (isAtWar((TeamTypes)iI) && GET_TEAM((TeamTypes)iI).isWarDeclaredOn(getID()))
			{
				return true;
			}
		}
	}

	return false;
}

// bOutmatched of ConditionalFreeTraits (added by Trait Workshop): the teams at war with this team (not the minor civilizations nor
// the barbarians; the vassals of an enemy are at war too, each with its own power) have more power together than this team and its vassals
bool CvTeam::isOutmatchedInWar() const
{
	int iEnemyPower = 0;
	int iI;

	for (iI = 0; iI < MAX_CIV_TEAMS; iI++)
	{
		if (iI != getID() && GET_TEAM((TeamTypes)iI).isAlive() && !GET_TEAM((TeamTypes)iI).isMinorCiv() && isAtWar((TeamTypes)iI))
		{
			iEnemyPower += GET_TEAM((TeamTypes)iI).getPower(false);
		}
	}

	return (iEnemyPower > getPower(true));
}

// bInvaded of ConditionalFreeTraits (added by Trait Workshop): a land unit that can fight, of a team at war with this team (not a
// minor civilization nor the barbarians), is on land in the territory of this team. The units on ships do not count
bool CvTeam::isInvaded() const
{
	CvUnit* pLoopUnit;
	int iLoop;
	int iI;

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		const CvPlayer& kLoopPlayer = GET_PLAYER((PlayerTypes)iI);

		if (kLoopPlayer.isAlive() && kLoopPlayer.getTeam() != getID() && !kLoopPlayer.isMinorCiv() && isAtWar(kLoopPlayer.getTeam()))
		{
			for (pLoopUnit = kLoopPlayer.firstUnit(&iLoop); pLoopUnit != NULL; pLoopUnit = kLoopPlayer.nextUnit(&iLoop))
			{
				if (pLoopUnit->getDomainType() == DOMAIN_LAND && pLoopUnit->canFight() && !pLoopUnit->isDead()
					&& pLoopUnit->plot()->getTeam() == getID() && !pLoopUnit->plot()->isWater())
				{
					return true;
				}
			}
		}
	}

	return false;
}

// The side that declared the war with eEnemy (added by Trait Workshop), for both teams. Updates the ConditionalFreeTraits of their
// players when it changes
void CvTeam::setWarDeclaration(TeamTypes eEnemy, bool bThisDeclared, bool bEnemyDeclared)
{
	int iI;

	if (eEnemy == NO_TEAM || eEnemy == getID())
	{
		return;
	}

	if (m_abWarDeclaredOn[eEnemy] == bThisDeclared && GET_TEAM(eEnemy).m_abWarDeclaredOn[getID()] == bEnemyDeclared)
	{
		return;
	}

	m_abWarDeclaredOn[eEnemy] = bThisDeclared;
	GET_TEAM(eEnemy).m_abWarDeclaredOn[getID()] = bEnemyDeclared;

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		CvPlayer& kLoopPlayer = GET_PLAYER((PlayerTypes)iI);
		if (kLoopPlayer.isAlive() && (kLoopPlayer.getTeam() == getID() || kLoopPlayer.getTeam() == eEnemy))
		{
			kLoopPlayer.updateConditionalTraits();
		}
	}
}

// bClaimLastReligion of the traits (added by Trait Workshop): this team is the first to have eTech (CvTeam::setHasTech). Returns
// the player of another team with the trait (the first by player number) who takes a religion, and sets eSlotReligion to
// its slot, or returns NO_PLAYER. Only the religions with a tech count, whose slot is free and whose tech no team has yet:
// - bBeforeFounding (before the religions of eTech are founded): when one religion of eTech and one other religion are
//   left, a player of a third team (neither this one nor the claimant's) researches the other tech and should finish it
//   within a turn, and eTech costs more beakers (base cost) than the other tech, the claimant takes the religion of eTech
//   instead of this team. The research of the players runs one after another, so this stands for "at the same time"
// - else (this team founded a religion of eTech): when one religion is left, the claimant takes it
PlayerTypes CvTeam::getLastReligionClaim(TechTypes eTech, bool bBeforeFounding, ReligionTypes& eSlotReligion) const
{
	ReligionTypes eThisSlot = NO_RELIGION;
	ReligionTypes eOtherSlot = NO_RELIGION;
	TechTypes eLoopTech;
	TechTypes eOtherTech;
	int iNumThis = 0;
	int iNumOther = 0;
	int iI;
	int iJ;

	eSlotReligion = NO_RELIGION;

	if (!GC.getGameINLINE().isFinalInitialized() || gDLL->GetWorldBuilderMode())
	{
		return NO_PLAYER;
	}

	for (iI = 0; iI < GC.getNumReligionInfos(); iI++)
	{
		eLoopTech = (TechTypes)GC.getReligionInfo((ReligionTypes)iI).getTechPrereq();

		if (eLoopTech != NO_TECH && !GC.getGameINLINE().isReligionSlotTaken((ReligionTypes)iI))
		{
			if (eLoopTech == eTech)
			{
				iNumThis++;
				eThisSlot = (ReligionTypes)iI;
			}
			else if (GC.getGameINLINE().countKnownTechNumTeams(eLoopTech) == 0)
			{
				iNumOther++;
				eOtherSlot = (ReligionTypes)iI;
			}
		}
	}

	if (iNumOther != 1 || iNumThis != (bBeforeFounding ? 1 : 0))
	{
		return NO_PLAYER;
	}

	eOtherTech = (TechTypes)GC.getReligionInfo(eOtherSlot).getTechPrereq();

	if (bBeforeFounding && GC.getTechInfo(eTech).getResearchCost() <= GC.getTechInfo(eOtherTech).getResearchCost())
	{
		return NO_PLAYER;
	}

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		CvPlayer& kClaimant = GET_PLAYER((PlayerTypes)iI);

		if (kClaimant.getTeam() == getID() || !kClaimant.canClaimLastReligion())
		{
			continue;
		}

		if (bBeforeFounding)
		{
			for (iJ = 0; iJ < MAX_PLAYERS; iJ++)
			{
				CvPlayer& kRival = GET_PLAYER((PlayerTypes)iJ);

				if (kRival.isAlive() && !kRival.isBarbarian() && kRival.getTeam() != getID() && kRival.getTeam() != kClaimant.getTeam())
				{
					// getResearchTurnsLeft is 1 also without research (MAX_INT overflows), hence the rate
					if (kRival.getCurrentResearch() == eOtherTech && kRival.calculateResearchRate(eOtherTech) > 0 && kRival.getResearchTurnsLeft(eOtherTech, true) <= 1)
					{
						break;
					}
				}
			}

			if (iJ == MAX_PLAYERS)
			{
				// No rival: the same for any other claimant
				return NO_PLAYER;
			}

			eSlotReligion = eThisSlot;
		}
		else
		{
			eSlotReligion = eOtherSlot;
		}

		return ((PlayerTypes)iI);
	}

	return NO_PLAYER;
}

// Conquest/bLearnFromVassals of the traits (added by Trait Workshop): from setVassal, when this team becomes a vassal of eMaster (a
// capitulation, a treaty or a colony that got its freedom). The players of the master with the trait learn the uniques of the
// civilizations of this team as from a conquered city. They keep them when the vassal leaves
void CvTeam::teachVassalUniques(TeamTypes eMaster) const
{
	int iI;
	int iJ;

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		CvPlayer& kMaster = GET_PLAYER((PlayerTypes)iI);

		if (kMaster.getTeam() != eMaster || !kMaster.isAlive() || !kMaster.isLearnFromVassals())
		{
			continue;
		}

		for (iJ = 0; iJ < MAX_CIV_PLAYERS; iJ++)
		{
			// a colony has no city yet and is not alive (CvPlayer::splitEmpire)
			if (GET_PLAYER((PlayerTypes)iJ).getTeam() == getID() && (GET_PLAYER((PlayerTypes)iJ).isAlive() || !isAlive()))
			{
				kMaster.learnConquestUniques((PlayerTypes)iJ);
			}
		}
	}
}

// TechShare of the traits (added by Trait Workshop): the team gets every technology that this many known teams have, as with the
// Internet (updateTechShare). The lowest number of the traits of its players, MAX_INT without such a trait. The traits with an
// attitude or a limit per turn are left to doTraitTechShare
int CvTeam::getTraitTechShare() const
{
	int iBestShare = MAX_INT;
	int iI;
	uint iJ;

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		const CvPlayer& kLoopPlayer = GET_PLAYER((PlayerTypes)iI);

		if (!kLoopPlayer.isAlive() || kLoopPlayer.getTeam() != getID())
		{
			continue;
		}

		const std::vector<TraitTypes>& aeTraits = kLoopPlayer.getHeldTraits();
		for (iJ = 0; iJ < aeTraits.size(); iJ++)
		{
			const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iJ]);
			if (kTrait.getTechShare() > 0 && !kTrait.isTechShareTurn())
			{
				iBestShare = std::min(iBestShare, kTrait.getTechShare());
			}
		}
	}

	return iBestShare;
}

// The technologies that enough known teams have already, when a player of the team gets a trait with TechShare
void CvTeam::updateTraitTechShare()
{
	updateTechShare();
}

// TechShare/AttitudeThreshold (added by Trait Workshop): the team has an AI leader that likes the player at least that much. What a
// human thinks is not known, so a team of humans does not count
static bool isTechShareFriend(TeamTypes eTeam, PlayerTypes ePlayer, int iAttitude)
{
	int iI;

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		CvPlayerAI& kLoopPlayer = GET_PLAYER((PlayerTypes)iI);
		if (kLoopPlayer.isAlive() && kLoopPlayer.getTeam() == eTeam && !kLoopPlayer.isHuman() && kLoopPlayer.AI_getAttitude(ePlayer) >= iAttitude)
		{
			return true;
		}
	}

	return false;
}

// TechShare of the traits with AttitudeThreshold or iMaxPerTurn (added by Trait Workshop), at the start of the turn: the
// technologies that iTeams of those teams have, the cheapest ones first
void CvTeam::doTraitTechShare()
{
	int iPlayer;
	int iTeam;
	int iTech;
	int iTaken;
	int iCount;
	uint iTrait;
	uint iFriend;

	for (iPlayer = 0; iPlayer < MAX_CIV_PLAYERS; iPlayer++)
	{
		CvPlayer& kPlayer = GET_PLAYER((PlayerTypes)iPlayer);
		if (!kPlayer.isAlive() || kPlayer.getTeam() != getID())
		{
			continue;
		}

		const std::vector<TraitTypes> aeTraits = kPlayer.getHeldTraits();	// a copy: a technology can change the traits
		for (iTrait = 0; iTrait < aeTraits.size(); iTrait++)
		{
			const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iTrait]);
			std::vector<TeamTypes> aeFriends;

			if (!kTrait.isTechShareTurn())
			{
				continue;
			}

			for (iTeam = 0; iTeam < MAX_CIV_TEAMS; iTeam++)
			{
				if (iTeam != getID() && GET_TEAM((TeamTypes)iTeam).isAlive() && isHasMet((TeamTypes)iTeam))
				{
					if (kTrait.getTechShareAttitude() == NO_ATTITUDE || isTechShareFriend((TeamTypes)iTeam, kPlayer.getID(), kTrait.getTechShareAttitude()))
					{
						aeFriends.push_back((TeamTypes)iTeam);
					}
				}
			}

			for (iTaken = 0; kTrait.getTechShareMaxPerTurn() <= 0 || iTaken < kTrait.getTechShareMaxPerTurn(); iTaken++)
			{
				TechTypes eBestTech = NO_TECH;

				for (iTech = 0; iTech < GC.getNumTechInfos(); iTech++)
				{
					if (isHasTech((TechTypes)iTech) || isTechDisabled((TechTypes)iTech))
					{
						continue;
					}

					iCount = 0;
					for (iFriend = 0; iFriend < aeFriends.size(); iFriend++)
					{
						if (GET_TEAM(aeFriends[iFriend]).isHasTech((TechTypes)iTech))
						{
							iCount++;
						}
					}

					if (iCount >= kTrait.getTechShare() && (eBestTech == NO_TECH || GC.getTechInfo((TechTypes)iTech).getResearchCost() < GC.getTechInfo(eBestTech).getResearchCost()))
					{
						eBestTech = (TechTypes)iTech;
					}
				}

				if (eBestTech == NO_TECH)
				{
					break;
				}

				setHasTech(eBestTech, true, kPlayer.getID(), true, true);
				if (!isHasTech(eBestTech))
				{
					break;
				}

				CvWString szBuffer = gDLL->getText("TXT_KEY_MISC_TECH_SHARE", GC.getTechInfo(eBestTech).getTextKeyWide());
				gDLL->getInterfaceIFace()->addMessage(kPlayer.getID(), false, GC.getEVENT_MESSAGE_TIME(), szBuffer, NULL, MESSAGE_TYPE_MINOR_EVENT, GC.getTechInfo(eBestTech).getButton(), (ColorTypes)GC.getInfoTypeForString("COLOR_GREEN"));
			}
		}
	}
}

// FoundingOverlord of the traits (added by Trait Workshop): the war of independence begins
void CvTeam::startWarTraits(TeamTypes eTeam)
{
	int iI;

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).getTeam() == getID())
		{
			GET_PLAYER((PlayerTypes)iI).startIndependenceWar(eTeam);
			GET_PLAYER((PlayerTypes)iI).endMarriages(eTeam);	// Marriage of the traits (added by Trait Workshop)
			GET_PLAYER((PlayerTypes)iI).endTributes(eTeam);	// PeaceTribute of the traits (added by Trait Workshop)
		}
		else if (GET_PLAYER((PlayerTypes)iI).getTeam() == eTeam)
		{
			GET_PLAYER((PlayerTypes)iI).startIndependenceWar(getID());
			GET_PLAYER((PlayerTypes)iI).endMarriages(getID());	// Marriage of the traits (added by Trait Workshop)
			GET_PLAYER((PlayerTypes)iI).endTributes(getID());	// PeaceTribute of the traits (added by Trait Workshop)
		}
	}
}

// FoundingOverlord of the traits (added by Trait Workshop): the war of independence ends, judged before the war success is
// reset below
void CvTeam::endWarTraits(TeamTypes eTeam)
{
	int iI;

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).getTeam() == getID())
		{
			GET_PLAYER((PlayerTypes)iI).endIndependenceWar(eTeam, false);
		}
		else if (GET_PLAYER((PlayerTypes)iI).getTeam() == eTeam)
		{
			GET_PLAYER((PlayerTypes)iI).endIndependenceWar(getID(), false);
		}
	}

	startTributes(eTeam);	// PeaceTribute of the traits (added by Trait Workshop), also before the war success is reset
}

// The members that joined by FoundingVassal of the traits do not count (added by Trait Workshop), unless a member that did not
// join that way has a trait with FoundingVassal/bTechCostMember
int CvTeam::getTechCostMembers() const
{
	int iCostMembers = getNumMembers();
	bool bVassalsCount = false;
	int iMember;
	for (iMember = 0; iMember < MAX_PLAYERS; iMember++)
	{
		if (GET_PLAYER((PlayerTypes)iMember).getTeam() == getID() && !GET_PLAYER((PlayerTypes)iMember).isFoundingVassal()
			&& GET_PLAYER((PlayerTypes)iMember).hasTraitFlag(&CvTraitInfo::isFoundingVassalTechCostMember))
		{
			bVassalsCount = true;
			break;
		}
	}
	for (iMember = 0; !bVassalsCount && iMember < MAX_PLAYERS; iMember++)
	{
		if (GET_PLAYER((PlayerTypes)iMember).getTeam() == getID() && GET_PLAYER((PlayerTypes)iMember).isFoundingVassal())
		{
			iCostMembers--;
		}
	}

	return iCostMembers;
}

// iTechCostModifier of the traits (added by Trait Workshop): the average of the alive members of the team
int CvTeam::getTraitTechCost(TechTypes eTech, int iCost) const
{
	int iTraitModifier = 0;
	int iMembers = 0;
	int iI;
	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).isAlive() && GET_PLAYER((PlayerTypes)iI).getTeam() == getID())
		{
			iTraitModifier += GET_PLAYER((PlayerTypes)iI).getTechCostModifier();
			iMembers++;
		}
	}
	if (iMembers > 0 && iTraitModifier != 0)
	{
		iCost *= std::max(0, 100 + (iTraitModifier / iMembers));
		iCost /= 100;
	}

	// KnownTechCost/iModifier of the traits (added by Trait Workshop): % for each known full civilization (team) that has the tech,
	// down to KnownTechCost/iLimit, or KnownTechCost/iUnknownModifier when none has it. The member with the lowest % counts
	int iKnownModifier = getKnownTechCostModifier(eTech);
	if (iKnownModifier != 0)
	{
		iCost *= std::max(0, 100 + iKnownModifier);
		iCost /= 100;
	}

	iCost = (iCost * std::max(0, 100 + getRivalTechCostModifier(eTech))) / 100;	// RivalTechCosts of the traits of the other teams (added by Trait Workshop)

	return iCost;
}

// PyOnFirstContact of the traits of the players of this team (added by Trait Workshop), however the teams met (units,
// contact trade). Not for the barbarians, not before the game starts, nor in the world builder
void CvTeam::doFirstContactHooks(TeamTypes eIndex)
{
	int iI;

	if (eIndex != getID() && !(GET_TEAM(eIndex).isBarbarian()) && GC.getGameINLINE().isFinalInitialized() && !(gDLL->GetWorldBuilderMode()))
	{
		for (iI = 0; iI < MAX_PLAYERS; iI++)
		{
			if (GET_PLAYER((PlayerTypes)iI).isAlive() && GET_PLAYER((PlayerTypes)iI).getTeam() == getID())
			{
				GET_PLAYER((PlayerTypes)iI).doTraitPythonHook(TRAIT_PYHOOK_FIRST_CONTACT, CvTraitHookArgs().addInt(eIndex));
			}
		}
	}
}

// ConditionalFreeTraits (bAtWar, bAtPeace) of the players of the team (added by Trait Workshop)
void CvTeam::updateWarTraits(bool bNewValue)
{
	int iI;

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).isAlive() && GET_PLAYER((PlayerTypes)iI).getTeam() == getID())
		{
			GET_PLAYER((PlayerTypes)iI).updateConditionalTraits();
			// Labyrinth (added by Trait Workshop): the walls stand while the team is at war with another civilization
			if (!bNewValue && getAtWarCount(true) == 0)
			{
				GET_PLAYER((PlayerTypes)iI).clearLabyrinth();
			}
		}
	}
}

// bVassal, bHasVassal of ConditionalFreeTraits of the players of both teams (added by Trait Workshop)
void CvTeam::updateVassalTraits(TeamTypes eIndex)
{
	for (int iPlayer = 0; iPlayer < MAX_PLAYERS; iPlayer++)
	{
		CvPlayer& kLoopPlayer = GET_PLAYER((PlayerTypes)iPlayer);
		if (kLoopPlayer.isAlive() && (kLoopPlayer.getTeam() == getID() || kLoopPlayer.getTeam() == eIndex))
		{
			kLoopPlayer.updateConditionalTraits();
		}
		if (kLoopPlayer.isAlive() && kLoopPlayer.getTeam() == getID())
		{
			kLoopPlayer.updateMasterEffects();	// MultipleMasters of the traits (added by Trait Workshop)
		}
	}

	GC.getGameINLINE().updateJustWars();	// JustWar of the traits (added by Trait Workshop)
}

// PyOnBecameVassal and PyOnFreedFromMaster of the traits of the players of this team (the vassal), PyOnVassalLost of
// those of the master team eIndex (added by Trait Workshop)
void CvTeam::doVassalHooks(TeamTypes eIndex, bool bNewValue, bool bCapitulated)
{
	{
		int iHookPlayer;
		for (iHookPlayer = 0; iHookPlayer < MAX_PLAYERS; iHookPlayer++)
		{
			CvPlayer& kHookPlayer = GET_PLAYER((PlayerTypes)iHookPlayer);
			if (!kHookPlayer.isAlive())
			{
				continue;
			}
			if (kHookPlayer.getTeam() == getID())
			{
				if (bNewValue)
				{
					kHookPlayer.doTraitPythonHook(TRAIT_PYHOOK_BECAME_VASSAL, CvTraitHookArgs().addInt(eIndex).addInt(bCapitulated));
				}
				else
				{
					kHookPlayer.doTraitPythonHook(TRAIT_PYHOOK_FREED_FROM_MASTER, CvTraitHookArgs().addInt(eIndex));
				}
			}
			else if (!bNewValue && kHookPlayer.getTeam() == eIndex)
			{
				kHookPlayer.doTraitPythonHook(TRAIT_PYHOOK_VASSAL_LOST, CvTraitHookArgs().addInt(getID()));
			}
		}
	}

	// PyOnVassalGained of the traits of the players of the master team eIndex (added by Trait Workshop): with this team
	// (the vassal) and bCapitulated
	if (bNewValue)
	{
		for (int iPlayer = 0; iPlayer < MAX_PLAYERS; iPlayer++)
		{
			CvPlayer& kMasterPlayer = GET_PLAYER((PlayerTypes)iPlayer);
			if (kMasterPlayer.isAlive() && kMasterPlayer.getTeam() == eIndex)
			{
				kMasterPlayer.doTraitPythonHook(TRAIT_PYHOOK_VASSAL_GAINED, CvTraitHookArgs().addInt(getID()).addInt(bCapitulated));
			}
		}
	}
}

// OnDiscovered of the tech and PyOnTechAcquired of the traits (added by Trait Workshop): each player of the team, after the
// effects of the tech, however the team got it (research, trade, goody, espionage, Python). bFirst: the team is the
// first to have it. Not for the techs of the start of the game, nor in the world builder
void CvTeam::doTechAcquiredEvents(TechTypes eIndex, bool bNewValue, bool bFirst)
{
	int iI;

	if (bNewValue && GC.getGameINLINE().isFinalInitialized() && !(gDLL->GetWorldBuilderMode()))
	{
		bool bFirstToHave = (bFirst && GC.getGameINLINE().countKnownTechNumTeams(eIndex) == 1);
		for (iI = 0; iI < MAX_PLAYERS; iI++)
		{
			if (GET_PLAYER((PlayerTypes)iI).isAlive() && GET_PLAYER((PlayerTypes)iI).getTeam() == getID())
			{
				if (GC.getTechInfo(eIndex).getEvents().has(TECH_EVENT_DISCOVERED))
				{
					GET_PLAYER((PlayerTypes)iI).doTechEvent(eIndex, bFirstToHave);
				}
				GET_PLAYER((PlayerTypes)iI).doTraitPythonHook(TRAIT_PYHOOK_TECH_ACQUIRED, CvTraitHookArgs().addInt(eIndex).addInt(bFirstToHave));
			}
		}
	}
}
