// CvTraitBonuses.cpp (added by Trait Workshop)
//
// The bonuses with PrereqOrTraits, on the map only in a game with one of the traits (CvGame::updateTraitBonuses,
// removeUnusedTraitBonuses), and the wandering bonuses (Wander of the bonuses), which move every few turns until a
// stop flag settles them (CvGame::doWanderingBonuses).

#include "CvGameCoreDLL.h"
#include "CvGameCoreUtils.h"
#include "CvGame.h"
#include "CvGameAI.h"
#include "CvMap.h"
#include "CvPlot.h"
#include "CvPlayerAI.h"
#include "CvRandom.h"
#include "CvTeamAI.h"
#include "CvGlobals.h"
#include "CvInitCore.h"
#include "CvMapGenerator.h"
#include "CvArtFileMgr.h"
#include "CvDiploParameters.h"
#include "CvReplayMessage.h"
#include "CyArgsList.h"
#include "CvInfos.h"
#include "CvPopupInfo.h"
#include "FProfiler.h"
#include "CvReplayInfo.h"
#include "CvGameTextMgr.h"
#include <set>
#include "CvEventReporter.h"
#include "CvMessageControl.h"
#include "CvDLLInterfaceIFaceBase.h"
#include "CvDLLEngineIFaceBase.h"
#include "CvDLLPythonIFaceBase.h"
#include "CvDefines.h"
#include "CvTeam.h"

// A bonus with PrereqOrTraits goes on the map only if a civilization or leader in the game has one of the traits (added by this
// mod). The map is made before the players are, so this asks the slots; a slot with a random civilization or leader counts
bool CvGame::isTraitBonusInGame(BonusTypes eBonus) const
{
	return isTraitListInGame(GC.getBonusInfo(eBonus).getPrereqOrTraitsVector());
}

// Places the bonuses with PrereqOrTraits that are not on the map yet when a player gets one of the traits later: a new
// player of a split empire or a trait from FreeTraits (added by Trait Workshop). Not on the maps of scenarios
void CvGame::updateTraitBonuses()
{
	int iI, iJ;

	if (GC.getInitCore().getWBMapScript())
	{
		return;
	}

	for (iI = 0; iI < GC.getNumBonusInfos(); iI++)
	{
		const CvBonusInfo& kBonus = GC.getBonusInfo((BonusTypes)iI);

		// A wandering bonus that turns into another bonus is placed only once: the copies are used up (added by Trait Workshop)
		if (kBonus.getWanderTurns() > 0 && kBonus.getWanderSettleBonus() != NO_BONUS)
		{
			continue;
		}

		if (kBonus.getNumPrereqOrTraits() > 0 && kBonus.getPlacementOrder() >= 0 && GC.getMapINLINE().getNumBonuses((BonusTypes)iI) == 0)
		{
			for (iJ = 0; iJ < MAX_CIV_PLAYERS; iJ++)
			{
				if (GET_PLAYER((PlayerTypes)iJ).isAlive() && GET_PLAYER((PlayerTypes)iJ).hasPrereqOrTrait(kBonus.getPrereqOrTraitsVector()))
				{
					if (kBonus.isOneArea())
					{
						CvMapGenerator::GetInstance().addUniqueBonusType((BonusTypes)iI);
					}
					else
					{
						CvMapGenerator::GetInstance().addNonUniqueBonusType((BonusTypes)iI);
					}
					break;
				}
			}
		}
	}
}

// At the start of a new game, removes the bonuses with PrereqOrTraits that no player has (added by Trait Workshop). The map is
// made before the players, so isTraitBonusInGame places them for a slot with a random civilization or leader, which may
// become another civilization. Not on the maps of scenarios. A player who gets the trait later gets them again from
// updateTraitBonuses (but not the wandering bonuses that are used up)
void CvGame::removeUnusedTraitBonuses()
{
	CvPlot* pPlot;
	BonusTypes eBonus;
	bool bUsed;
	int iI, iJ;

	if (GC.getInitCore().getWBMapScript())
	{
		return;
	}

	for (iI = 0; iI < GC.getNumBonusInfos(); iI++)
	{
		eBonus = (BonusTypes)iI;

		if (GC.getBonusInfo(eBonus).getNumPrereqOrTraits() == 0 || GC.getMapINLINE().getNumBonuses(eBonus) == 0)
		{
			continue;
		}

		bUsed = false;
		for (iJ = 0; iJ < MAX_CIV_PLAYERS; iJ++)
		{
			if (GET_PLAYER((PlayerTypes)iJ).isAlive() && GET_PLAYER((PlayerTypes)iJ).hasPrereqOrTrait(GC.getBonusInfo(eBonus).getPrereqOrTraitsVector()))
			{
				bUsed = true;
				break;
			}
		}

		if (!bUsed)
		{
			for (iJ = 0; iJ < GC.getMapINLINE().numPlotsINLINE(); iJ++)
			{
				pPlot = GC.getMapINLINE().plotByIndexINLINE(iJ);
				if (pPlot->getBonusType() == eBonus)
				{
					pPlot->setBonusType(NO_BONUS);
				}
			}
		}
	}
}

// Wandering bonuses (added by Trait Workshop). At the end of each turn a bonus with iWanderTurns first checks its stop flags; a
// stopped bonus turns into WanderSettleBonus (with NONE it only stays while stopped). Otherwise, on turns divisible by
// iWanderTurns, it moves to a random plot within iWanderRange in the same area where it can be placed (canHaveBonus)
void CvGame::doWanderingBonuses()
{
	std::vector<int> aiPlots;
	std::vector<CvPlot*> apTargets;
	CvPlot* pPlot;
	CvPlot* pLoopPlot;
	BonusTypes eBonus;
	int iRange;
	int iI, iDX, iDY;

	for (iI = 0; iI < GC.getMapINLINE().numPlotsINLINE(); iI++)
	{
		eBonus = GC.getMapINLINE().plotByIndexINLINE(iI)->getBonusType();

		if (eBonus != NO_BONUS && GC.getBonusInfo(eBonus).getWanderTurns() > 0)
		{
			aiPlots.push_back(iI);
		}
	}

	for (iI = 0; iI < (int)aiPlots.size(); iI++)
	{
		pPlot = GC.getMapINLINE().plotByIndexINLINE(aiPlots[iI]);
		eBonus = pPlot->getBonusType();

		if (settleWanderingBonus(pPlot, eBonus))
		{
			continue;
		}

		if (getGameTurn() % GC.getBonusInfo(eBonus).getWanderTurns() != 0)
		{
			continue;
		}

		apTargets.clear();
		iRange = GC.getBonusInfo(eBonus).getWanderRange();

		for (iDX = -iRange; iDX <= iRange; iDX++)
		{
			for (iDY = -iRange; iDY <= iRange; iDY++)
			{
				if (iDX == 0 && iDY == 0)
				{
					continue;
				}

				pLoopPlot = plotXY(pPlot->getX_INLINE(), pPlot->getY_INLINE(), iDX, iDY);

				if (pLoopPlot != NULL && pLoopPlot->getArea() == pPlot->getArea() && plotDistance(pPlot->getX_INLINE(), pPlot->getY_INLINE(), pLoopPlot->getX_INLINE(), pLoopPlot->getY_INLINE()) <= iRange)
				{
					if (pLoopPlot->canHaveBonus(eBonus))
					{
						apTargets.push_back(pLoopPlot);
					}
				}
			}
		}

		if (apTargets.empty())
		{
			continue;
		}

		pLoopPlot = apTargets[getSorenRandNum((int)apTargets.size(), "Wandering bonus")];
		pPlot->setBonusType(NO_BONUS);
		pLoopPlot->setBonusType(eBonus);

		settleWanderingBonus(pLoopPlot, eBonus);
	}
}

// The stop flags of a wandering bonus: in the culture of a player who sees it (the traits and TechReveal), a unit of such a
// player on the plot, or an improvement that connects the bonus (added by Trait Workshop)
bool CvGame::isWanderingBonusStopped(const CvPlot* pPlot, BonusTypes eBonus) const
{
	const CvBonusInfo& kBonus = GC.getBonusInfo(eBonus);
	CLLNode<IDInfo>* pUnitNode;
	CvUnit* pLoopUnit;

	if (kBonus.isWanderStopTerritory() && pPlot->isOwned())
	{
		if (pPlot->getBonusType(GET_PLAYER(pPlot->getOwnerINLINE()).getTeam()) == eBonus)
		{
			return true;
		}
	}

	if (kBonus.isWanderStopUnit())
	{
		pUnitNode = pPlot->headUnitNode();

		while (pUnitNode != NULL)
		{
			pLoopUnit = ::getUnit(pUnitNode->m_data);
			pUnitNode = pPlot->nextUnitNode(pUnitNode);

			if (pPlot->getBonusType(pLoopUnit->getTeam()) == eBonus)
			{
				return true;
			}
		}
	}

	if (kBonus.isWanderStopImprovement() && pPlot->getImprovementType() != NO_IMPROVEMENT)
	{
		if (GC.getImprovementInfo(pPlot->getImprovementType()).isImprovementBonusTrade(eBonus))
		{
			return true;
		}
	}

	return false;
}

// A stopped wandering bonus turns into WanderSettleBonus and the players who saw it get a message. Returns whether it stopped
bool CvGame::settleWanderingBonus(CvPlot* pPlot, BonusTypes eBonus)
{
	BonusTypes eSettleBonus = (BonusTypes)GC.getBonusInfo(eBonus).getWanderSettleBonus();
	CvWString szBuffer;
	bool abSaw[MAX_CIV_PLAYERS];
	int iI;

	if (!isWanderingBonusStopped(pPlot, eBonus))
	{
		return false;
	}

	if (eSettleBonus == NO_BONUS)
	{
		return true;
	}

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		abSaw[iI] = (GET_PLAYER((PlayerTypes)iI).isAlive() && pPlot->getBonusType(GET_PLAYER((PlayerTypes)iI).getTeam()) == eBonus);
	}

	pPlot->setBonusType(eSettleBonus);

	szBuffer = gDLL->getText("TXT_KEY_MISC_WANDERING_BONUS_SETTLED", GC.getBonusInfo(eBonus).getTextKeyWide(), GC.getBonusInfo(eSettleBonus).getTextKeyWide());
	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		if (abSaw[iI])
		{
			gDLL->getInterfaceIFace()->addMessage((PlayerTypes)iI, false, GC.getEVENT_MESSAGE_TIME(), szBuffer, "AS2D_DISCOVERBONUS", MESSAGE_TYPE_MINOR_EVENT, GC.getBonusInfo(eBonus).getButton(), (ColorTypes)GC.getInfoTypeForString("COLOR_WHITE"), pPlot->getX_INLINE(), pPlot->getY_INLINE(), true, true);
		}
	}

	return true;
}

// A player of this team has one of the traits the bonus needs (added by Trait Workshop)
bool CvTeam::hasBonusTraits(BonusTypes eBonus) const
{
	int iI;

	if (GC.getBonusInfo(eBonus).getNumPrereqOrTraits() == 0)
	{
		return true;
	}

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).getTeam() == getID() && GET_PLAYER((PlayerTypes)iI).isAlive())
		{
			if (GET_PLAYER((PlayerTypes)iI).hasPrereqOrTrait(GC.getBonusInfo(eBonus).getPrereqOrTraitsVector()))
			{
				return true;
			}
		}
	}

	return false;
}

// RevealBonuses of the traits (added by Trait Workshop): a living player of the team has a trait that reveals the bonus. The
// team sees it as with its TechReveal or a random event (CvPlot::getBonusType): the plot yields, and the improvements can
// discover it. Using the bonus still needs its TechCityTrade (CvPlot::updatePlotGroupBonus)
bool CvTeam::isTraitRevealedBonus(BonusTypes eBonus) const
{
	return hasPlayerTraitFlag(&CvTraitInfo::isRevealBonus, eBonus);
}
