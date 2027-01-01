// CvSmuggling.cpp (added by Trait Workshop)
//
// SmuggleBonuses of the espionage missions: a spy on a resource of the list, in the territory of another civilization, brings
// the resource home. The plot and its improvement stay as they are. The player keeps the resource
// (CvPlayer::changeSmuggledBonus) and the capital counts it (CvPlot::updatePlotGroupBonus), so it moves with the capital.
// Called from CvPlayer::getEspionageMissionBaseCost and doEspionageMission, CvGameTextMgr::setEspionageCostHelp and the AI
// (CvPlayerAI::AI_bestPlotEspionage and AI_espionageVal, CvUnitAI::AI_spyMove).

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvGameAI.h"
#include "CvMap.h"
#include "CvPlot.h"
#include "CvCity.h"
#include "CvSelectionGroup.h"
#include "CvTeamAI.h"
#include "CvPlayerAI.h"
#include "CvUnitAI.h"
#include "CvGameCoreUtils.h"
#include "CvGameTextMgr.h"
#include "CvInfos.h"
#include "CvDLLInterfaceIFaceBase.h"

#include <algorithm>


// --- CvPlayer

// If a mission with SmuggleBonuses is open to the player (PrereqOrTraits, DisableTraits and the tech)
bool CvPlayer::hasSmuggleMission() const
{
	int iI;

	for (iI = 0; iI < GC.getNumEspionageMissionInfos(); iI++)
	{
		CvEspionageMissionInfo& kMission = GC.getEspionageMissionInfo((EspionageMissionTypes)iI);

		if (!kMission.getSmuggleBonusesVector().empty() && kMission.getCost() != -1 && isEspionageMissionAllowed((EspionageMissionTypes)iI))
		{
			if (kMission.getTechPrereq() == NO_TECH || GET_TEAM(getTeam()).isHasTech((TechTypes)kMission.getTechPrereq()))
			{
				return true;
			}
		}
	}

	return false;
}

// The resource the mission brings home from pPlot, NO_BONUS when it cannot be done there (also for a mission without
// SmuggleBonuses). The plot is in the territory of eTargetPlayer and has a resource of the list that we see, and we do not have
// the resource of our own. The resource goes to the capital, so a player without one cannot smuggle
BonusTypes CvPlayer::getSmuggleBonus(EspionageMissionTypes eMission, PlayerTypes eTargetPlayer, const CvPlot* pPlot) const
{
	const std::vector<int>& aiBonuses = GC.getEspionageMissionInfo(eMission).getSmuggleBonusesVector();
	BonusTypes eBonus;

	if (aiBonuses.empty() || NULL == pPlot || pPlot->getOwnerINLINE() != eTargetPlayer || NULL == getCapitalCity())
	{
		return NO_BONUS;
	}

	eBonus = pPlot->getNonObsoleteBonusType(getTeam());

	if (NO_BONUS == eBonus || std::find(aiBonuses.begin(), aiBonuses.end(), (int)eBonus) == aiBonuses.end() || hasOwnBonus(eBonus))
	{
		return NO_BONUS;
	}

	return eBonus;
}

// The part of doEspionageMission for SmuggleBonuses. szTargetMessage: what the target is told. False when there is nothing to
// smuggle (also for a mission without SmuggleBonuses)
bool CvPlayer::doSmuggleMission(EspionageMissionTypes eMission, PlayerTypes eTargetPlayer, const CvPlot* pPlot, CvWString& szTargetMessage)
{
	BonusTypes eBonus = getSmuggleBonus(eMission, eTargetPlayer, pPlot);
	CvCity* pCapital = getCapitalCity();

	if (NO_BONUS == eBonus)
	{
		return false;
	}

	changeSmuggledBonus(eBonus, 1);

	szTargetMessage = gDLL->getText("TXT_KEY_ESPIONAGE_TARGET_BONUS_SMUGGLED", GC.getBonusInfo(eBonus).getTextKeyWide());
	gDLL->getInterfaceIFace()->addMessage(getID(), true, GC.getEVENT_MESSAGE_TIME(), gDLL->getText("TXT_KEY_ESPIONAGE_BONUS_SMUGGLED_TO", GC.getBonusInfo(eBonus).getTextKeyWide(), pCapital->getNameKey()), "AS2D_POSITIVE_DINK", MESSAGE_TYPE_INFO, GC.getBonusInfo(eBonus).getButton(), (ColorTypes)GC.getInfoTypeForString("COLOR_GREEN"), pCapital->getX_INLINE(), pCapital->getY_INLINE());

	return true;
}

// If the player has the resource of their own: smuggled before, in the capital's trade network without what comes in trade (from
// a building, a corporation or a trait), or anywhere in the territory, also without an improvement
bool CvPlayer::hasOwnBonus(BonusTypes eBonus) const
{
	int iI;

	if (getSmuggledBonus(eBonus) > 0 || getNumAvailableBonuses(eBonus) - getBonusImport(eBonus) - getTransitBonus(eBonus) + getBonusExport(eBonus) > 0)
	{
		return true;
	}

	for (iI = 0; iI < GC.getMapINLINE().numPlotsINLINE(); iI++)
	{
		CvPlot* pLoopPlot = GC.getMapINLINE().plotByIndexINLINE(iI);

		if (pLoopPlot->getOwnerINLINE() == getID() && pLoopPlot->getBonusType(getTeam()) == eBonus)
		{
			return true;
		}
	}

	return false;
}

int CvPlayer::getSmuggledBonus(BonusTypes eBonus) const
{
	FAssertMsg(eBonus >= 0, "eBonus is expected to be non-negative (invalid Index)");
	FAssertMsg(eBonus < GC.getNumBonusInfos(), "eBonus is expected to be within maximum bounds (invalid Index)");
	return m_paiSmuggledBonus[eBonus];
}

// As changeBonusImport: the capital counts the resources of the player
void CvPlayer::changeSmuggledBonus(BonusTypes eBonus, int iChange)
{
	FAssertMsg(eBonus >= 0, "eBonus is expected to be non-negative (invalid Index)");
	FAssertMsg(eBonus < GC.getNumBonusInfos(), "eBonus is expected to be within maximum bounds (invalid Index)");

	if (iChange != 0)
	{
		CvCity* pCapital = getCapitalCity();

		if (NULL != pCapital)
		{
			pCapital->plot()->updatePlotGroupBonus(false);
		}

		m_paiSmuggledBonus[eBonus] += iChange;
		FAssert(getSmuggledBonus(eBonus) >= 0);

		if (NULL != pCapital)
		{
			pCapital->plot()->updatePlotGroupBonus(true);
		}
	}
}


// --- CvGameTextMgr

// setEspionageCostHelp: "Smuggle Silk to Constantinople"
void CvGameTextMgr::setEspionageCostHelpSmuggle(CvWStringBuffer& szBuffer, EspionageMissionTypes eMission, const CvPlayer& kPlayer, PlayerTypes eTargetPlayer, const CvPlot* pPlot)
{
	BonusTypes eBonus = kPlayer.getSmuggleBonus(eMission, eTargetPlayer, pPlot);

	if (NO_BONUS != eBonus)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_ESPIONAGE_HELP_SMUGGLE_BONUS", GC.getBonusInfo(eBonus).getTextKeyWide(), kPlayer.getCapitalCity()->getNameKey()));
		szBuffer.append(NEWLINE);
	}
}


// --- CvPlayerAI

// AI_bestPlotEspionage and CvUnitAI::AI_smuggleSpy: the best mission with SmuggleBonuses on pSpyPlot, if it is worth more than
// iBestValue. Nothing is damaged, so the attitude and the war plans that BtS asks for sabotage do not count; only from a friend
// the AI does not smuggle (a spy who is caught costs attitude)
void CvPlayerAI::AI_bestPlotSmuggling(CvPlot* pSpyPlot, int& iBestValue, EspionageMissionTypes& eBestMission, PlayerTypes& eTargetPlayer, CvPlot*& pPlot, int& iData) const
{
	PlayerTypes eOwner = pSpyPlot->getOwnerINLINE();
	int iValue;
	int iI;

	if (NO_PLAYER == eOwner || GET_PLAYER(eOwner).isBarbarian() || GET_PLAYER(eOwner).getTeam() == getTeam() || GET_TEAM(getTeam()).isVassal(GET_PLAYER(eOwner).getTeam()))
	{
		return;
	}

	if (NO_BONUS == pSpyPlot->getNonObsoleteBonusType(getTeam()) || AI_getAttitude(eOwner) >= ATTITUDE_FRIENDLY)
	{
		return;
	}

	for (iI = 0; iI < GC.getNumEspionageMissionInfos(); iI++)
	{
		if (!GC.getEspionageMissionInfo((EspionageMissionTypes)iI).getSmuggleBonusesVector().empty())
		{
			iValue = AI_espionageVal(eOwner, (EspionageMissionTypes)iI, pSpyPlot, -1);

			if (iValue > iBestValue)
			{
				iBestValue = iValue;
				eBestMission = (EspionageMissionTypes)iI;
				eTargetPlayer = eOwner;
				pPlot = pSpyPlot;
				iData = -1;
			}
		}
	}
}

// AI_espionageVal: SmuggleBonuses. Twice what one more of the resource is worth to us in trade, as we keep it for good. 0 for the
// other missions
int CvPlayerAI::AI_smuggleMissionValue(EspionageMissionTypes eMission, PlayerTypes eTargetPlayer, const CvPlot* pPlot) const
{
	BonusTypes eBonus = getSmuggleBonus(eMission, eTargetPlayer, pPlot);

	return ((NO_BONUS != eBonus) ? 2 * AI_bonusVal(eBonus, 1) : 0);
}


// --- CvUnitAI

// AI_spyMove: SmuggleBonuses of the missions. On a plot with something to smuggle the spy does the mission (in the turn after it
// arrived: a unit that moved cannot). From elsewhere it goes to the best such plot within iMaxPath turns, one spy to each. A spy
// in a city of a rival stays at its work there. True when the spy has done something (or was caught)
bool CvUnitAI::AI_smuggleSpy(int iMaxPath)
{
	CvPlayerAI& kOwner = GET_PLAYER(getOwnerINLINE());
	EspionageMissionTypes eMission = NO_ESPIONAGEMISSION;
	PlayerTypes eTargetPlayer = NO_PLAYER;
	CvPlot* pTargetPlot = NULL;
	CvPlot* pBestPlot = NULL;
	CvPlot* pBestMovePlot = NULL;
	int iMissionValue = 0;
	int iBestValue = 0;
	int iData = -1;
	int iPathTurns;
	int iValue;
	int iI;

	if (!kOwner.hasSmuggleMission())
	{
		return false;
	}

	kOwner.AI_bestPlotSmuggling(plot(), iMissionValue, eMission, eTargetPlayer, pTargetPlot, iData);
	if (iMissionValue > 0)
	{
		if (hasMoved())
		{
			getGroup()->pushMission(MISSION_SKIP, -1, -1, 0, false, false, MISSIONAI_ATTACK_SPY, plot());
			return true;
		}

		return (espionage(eMission, iData) || isDelayedDeath());
	}

	if (plot()->isCity() && plot()->getTeam() != getTeam())
	{
		return false;
	}

	for (iI = 0; iI < GC.getMapINLINE().numPlotsINLINE(); iI++)
	{
		CvPlot* pLoopPlot = GC.getMapINLINE().plotByIndexINLINE(iI);

		if (pLoopPlot->isRevealed(getTeam(), false) && AI_plotValid(pLoopPlot))
		{
			iMissionValue = 0;
			kOwner.AI_bestPlotSmuggling(pLoopPlot, iMissionValue, eMission, eTargetPlayer, pTargetPlot, iData);

			if (iMissionValue > 0 && kOwner.AI_plotTargetMissionAIs(pLoopPlot, MISSIONAI_ATTACK_SPY, getGroup()) == 0)
			{
				if (generatePath(pLoopPlot, 0, true, &iPathTurns) && iPathTurns <= iMaxPath)
				{
					iValue = (iMissionValue * 100) / (iPathTurns + 2);

					if (iValue > iBestValue)
					{
						iBestValue = iValue;
						pBestPlot = pLoopPlot;
						pBestMovePlot = getPathEndTurnPlot();
					}
				}
			}
		}
	}

	if (NULL == pBestPlot || NULL == pBestMovePlot)
	{
		return false;
	}

	if (atPlot(pBestMovePlot))
	{
		getGroup()->pushMission(MISSION_SKIP, -1, -1, 0, false, false, MISSIONAI_ATTACK_SPY, pBestPlot);
	}
	else
	{
		getGroup()->pushMission(MISSION_MOVE_TO, pBestMovePlot->getX_INLINE(), pBestMovePlot->getY_INLINE(), 0, false, false, MISSIONAI_ATTACK_SPY, pBestPlot);
	}
	return true;
}
