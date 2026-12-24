// CvAIControl.cpp (added by Trait Workshop)
//
// bAIControl of the promotions, as in FFH2: the AI moves the unit, also for a human player, who cannot give it orders or group it with
// others. CvSelectionGroup::isAutomated is true for such a unit of a human player, so CvPlayerAI::AI_unitUpdate moves it and the turn does
// not wait for it; CvGame::canHandleAction and CvGame::selectionListGameNetMessage refuse the orders.
// The unit attacks what it can reach (CvUnitAI::AI_controlledMove). A storm (bOnlyDefensive, with a spell that damages the units around it)
// follows the enemy ships instead (AI_stormMove), and CvPlayerAI::AI_doSpells casts its spell at the end of the turn.

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvGameAI.h"
#include "CvMap.h"
#include "CvPlot.h"
#include "CvTeamAI.h"
#include "CvPlayerAI.h"
#include "CvSelectionGroup.h"
#include "CvUnitAI.h"
#include "CvGameCoreUtils.h"
#include "CvInfos.h"

// A storm without enemies within its reach looks for them so many turns away
static const int AI_STORM_SEARCH_TURNS = 3;


// --- CvUnit

// bAIControl of the promotions
bool CvUnit::isAIControl() const
{
	return (m_iAIControlCount > 0);
}


// --- CvSelectionGroup

// A unit of the group has bAIControl (it is alone then: CvUnit::canJoinGroup)
bool CvSelectionGroup::isAIControl() const
{
	CLLNode<IDInfo>* pUnitNode = headUnitNode();
	CvUnit* pLoopUnit;

	while (pUnitNode != NULL)
	{
		pLoopUnit = ::getUnit(pUnitNode->m_data);
		pUnitNode = nextUnitNode(pUnitNode);

		if (pLoopUnit != NULL && pLoopUnit->isAIControl())
		{
			return true;
		}
	}

	return false;
}


// --- CvUnitAI

// The move of a unit with bAIControl, from AI_update. False for the units that move by their unit AI: those without it, and those of an AI
// player (storms aside), which the AI moves anyway
bool CvUnitAI::AI_controlledMove()
{
	int iStormRange;

	if (!isAIControl())
	{
		return false;
	}

	iStormRange = AI_getStormRange();
	if (iStormRange > 0)
	{
		AI_stormMove(iStormRange);
		return true;
	}

	if (!isHuman())
	{
		return false;
	}

	if (getDomainType() != DOMAIN_AIR && canAttack())
	{
		if (AI_anyAttack(3, 20))
		{
			return true;
		}

		if (AI_anyAttack(10, 20))
		{
			return true;
		}

		if (AI_patrol())
		{
			return true;
		}
	}

	getGroup()->pushMission(MISSION_SKIP);
	return true;
}

// The range of the storm: a unit that only defends, with a spell of its own (by its unit, unit class or promotion) that damages the units
// around it. 0 for the other units
int CvUnitAI::AI_getStormRange() const
{
	int iRange = 0;
	int iI;

	if (!isOnlyDefensive())
	{
		return 0;
	}

	for (iI = 0; iI < GC.getNumSpellInfos(); iI++)
	{
		CvSpellInfo& kSpell = GC.getSpellInfo((SpellTypes)iI);

		if (kSpell.getDamage() > 0 && kSpell.getRange() > iRange)
		{
			if (kSpell.getUnitPrereq() == getUnitType() || kSpell.getUnitClassPrereq() == getUnitClassType()
				|| (kSpell.getPromotionPrereq1() != NO_PROMOTION && isHasPromotion((PromotionTypes)kSpell.getPromotionPrereq1())))
			{
				iRange = kSpell.getRange();
			}
		}
	}

	return iRange;
}

// What the storm hits from the plot: the enemies in its range that the team sees, the ships before the land units, and most of all the
// ships with a cargo, which sinks with them
int CvUnitAI::AI_stormPlotValue(const CvPlot* pPlot, int iRange) const
{
	CLLNode<IDInfo>* pUnitNode;
	CvUnit* pLoopUnit;
	CvPlot* pLoopPlot;
	int iValue = 0;
	int iDX, iDY;

	for (iDX = -iRange; iDX <= iRange; iDX++)
	{
		for (iDY = -iRange; iDY <= iRange; iDY++)
		{
			pLoopPlot = plotXY(pPlot->getX_INLINE(), pPlot->getY_INLINE(), iDX, iDY);

			if (pLoopPlot != NULL && pLoopPlot != pPlot && pLoopPlot->isVisible(getTeam(), false))
			{
				pUnitNode = pLoopPlot->headUnitNode();

				while (pUnitNode != NULL)
				{
					pLoopUnit = ::getUnit(pUnitNode->m_data);
					pUnitNode = pLoopPlot->nextUnitNode(pUnitNode);

					if (pLoopUnit != NULL && !pLoopUnit->isDelayedDeath() && pLoopUnit->isEnemy(getTeam()) && !pLoopUnit->isInvisible(getTeam(), false))
					{
						iValue += ((pLoopUnit->getDomainType() == DOMAIN_SEA) ? (10 + 10 * pLoopUnit->getCargo()) : 5);
					}
				}
			}
		}
	}

	return iValue;
}

// The storm goes where it hits the most of what it reaches this turn, or toward the nearest enemies, and waits there for the end of the turn
void CvUnitAI::AI_stormMove(int iRange)
{
	CvPlot* pLoopPlot;
	CvPlot* pBestPlot = NULL;
	int iPlotValue = AI_stormPlotValue(plot(), iRange);
	int iBestValue = iPlotValue;
	int iValue;
	int iPathTurns;
	int iMoves = std::max(1, maxMoves() / GC.getMOVE_DENOMINATOR());
	int iSearch = (iPlotValue > 0) ? iMoves : (iMoves * AI_STORM_SEARCH_TURNS);
	int iBestTurns = (iPlotValue > 0) ? 1 : MAX_INT;	// with enemies around it already, only for a better plot this turn
	int iDX, iDY;

	for (iDX = -iSearch; iDX <= iSearch; iDX++)
	{
		for (iDY = -iSearch; iDY <= iSearch; iDY++)
		{
			pLoopPlot = plotXY(getX_INLINE(), getY_INLINE(), iDX, iDY);

			if (pLoopPlot == NULL || atPlot(pLoopPlot) || !AI_plotValid(pLoopPlot) || pLoopPlot->isCity() || pLoopPlot->isVisibleEnemyUnit(this))
			{
				continue;
			}

			iValue = AI_stormPlotValue(pLoopPlot, iRange);

			// Fewer turns come before a larger fleet
			if (iValue > 0 && (iValue > iBestValue || iBestTurns > 1) && generatePath(pLoopPlot, 0, true, &iPathTurns))
			{
				if (iPathTurns < iBestTurns || (iPathTurns == iBestTurns && iValue > iBestValue))
				{
					iBestTurns = iPathTurns;
					iBestValue = iValue;
					pBestPlot = pLoopPlot;
				}
			}
		}
	}

	if (pBestPlot != NULL && generatePath(pBestPlot, 0, true))
	{
		pBestPlot = getPathEndTurnPlot();

		if (pBestPlot != NULL && !atPlot(pBestPlot))
		{
			getGroup()->pushMission(MISSION_MOVE_TO, pBestPlot->getX_INLINE(), pBestPlot->getY_INLINE());
			return;
		}
	}

	getGroup()->pushMission(MISSION_SKIP);
}
