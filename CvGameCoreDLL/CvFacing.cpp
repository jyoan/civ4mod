// CvFacing.cpp (added by Trait Workshop)
//
// ConditionalCombat/Facing of the promotions: a unit that defends is stronger or weaker by the side it is attacked on. Its front is the
// plot it looks at and the two beside that one, its back the three plots behind it, its sides the two plots left. No effect in a city.
//
// BtS keeps the direction each unit looks in (CvUnit::m_eFacingDirection, saved), but only the units with bLineOfSight use it. A unit
// looks in the direction of its last move, and after an attack at its enemy. A unit with Facing looks at its attacker only after the
// combat (turnToAttacker), so an attack from one side can make it show its back to another; the other units turn before the combat,
// as in BtS. COMMAND_TURN turns the unit where it is, for all its movement points: the player presses the button and picks a plot
// (INTERFACEMODE_PYTHON_PICK_PLOT, as for the builds with bFromAdjacentPlot), the AI turns its units at the end of its turn
// (CvPlayerAI::AI_turnUnits). The selected unit shows its front in green and its back in red.

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvGameAI.h"
#include "CvMap.h"
#include "CvPlot.h"
#include "CvCity.h"
#include "CvUnit.h"
#include "CvSelectionGroup.h"
#include "CvTeamAI.h"
#include "CvPlayerAI.h"
#include "CvGameCoreUtils.h"
#include "CvGameTextMgr.h"
#include "CvInfos.h"
#include "CvDLLInterfaceIFaceBase.h"
#include "CvDLLEngineIFaceBase.h"


// The button of COMMAND_TURN was pressed: the next plot that the player picks is for it
static bool s_bTurnPick = false;


// --- CvUnit

// The sums of ConditionalCombat/Facing of the promotions of the unit (setHasPromotion, updatePromotionCounts)
void CvUnit::updateFacingPromotions()
{
	m_iFacingCount = countPromotions(&CvPromotionInfo::isFacing);
	m_iFacingFrontPercent = sumPromotionValues(&CvPromotionInfo::getFacingFrontPercent);
	m_iFacingSidePercent = sumPromotionValues(&CvPromotionInfo::getFacingSidePercent);
	m_iFacingRearPercent = sumPromotionValues(&CvPromotionInfo::getFacingRearPercent);
}

bool CvUnit::isFacingCombat() const
{
	return (m_iFacingCount > 0);
}

// The side that a unit looking at eFacing shows to eDirection
static FacingSideTypes getFacingSide(DirectionTypes eFacing, DirectionTypes eDirection)
{
	int iOffset = abs((int)eDirection - (int)eFacing);

	iOffset = std::min(iOffset, NUM_DIRECTION_TYPES - iOffset);	// 0 (the plot it looks at) to 4 (the opposite plot)

	if (iOffset <= 1)
	{
		return FACING_FRONT;
	}

	return ((iOffset == 2) ? FACING_SIDE : FACING_REAR);
}

int CvUnit::getFacingPercent(FacingSideTypes eSide) const
{
	switch (eSide)
	{
	case FACING_FRONT:
		return m_iFacingFrontPercent;
	case FACING_SIDE:
		return m_iFacingSidePercent;
	case FACING_REAR:
		return m_iFacingRearPercent;
	default:
		return 0;
	}
}

// Combat % when this unit is attacked from pFrom, a plot beside its own (maxCombatStr). 0 in a city and for an attack from farther away.
// peSide: the side that is attacked, NO_FACING_SIDE when the side does not count
int CvUnit::getFacingCombatPercent(const CvPlot* pFrom, FacingSideTypes* peSide) const
{
	FacingSideTypes eSide = NO_FACING_SIDE;

	if (isFacingCombat() && pFrom != NULL && !plot()->isCity())
	{
		if (stepDistance(getX_INLINE(), getY_INLINE(), pFrom->getX_INLINE(), pFrom->getY_INLINE()) == 1)
		{
			eSide = getFacingSide(m_eFacingDirection, directionXY(plot(), pFrom));
		}
	}

	if (peSide != NULL)
	{
		*peSide = eSide;
	}

	return getFacingPercent(eSide);
}

// updateCombat, after the combat: a unit with Facing looks at its attacker on pFrom
void CvUnit::turnToAttacker(const CvPlot* pFrom)
{
	DirectionTypes eDirection = estimateDirection(plot(), pFrom);

	if (isFacingCombat() && eDirection != NO_DIRECTION)
	{
		setFacingDirection(eDirection);
	}
}

// COMMAND_TURN: the button (iDirection -1), or the order to look at iDirection. Not in a city, where the side does not count
bool CvUnit::canTurn(int iDirection, bool bTestVisible) const
{
	if (!isFacingCombat())
	{
		return false;
	}

	if (bTestVisible)
	{
		return true;
	}

	if (!canMove() || isCargo() || isFighting() || plot()->isCity())
	{
		return false;
	}

	return (iDirection == NO_DIRECTION || (iDirection >= 0 && iDirection < NUM_DIRECTION_TYPES && iDirection != m_eFacingDirection));
}

void CvUnit::turnTo(DirectionTypes eDirection)
{
	if (eDirection == NO_DIRECTION)
	{
		return;
	}

	setFacingDirection(eDirection);
	finishMoves();

	if (IsSelected())
	{
		gDLL->getInterfaceIFace()->setDirty(ColoredPlots_DIRTY_BIT, true);
	}
}


// --- CvPlayerAI

// The strength of the enemies that the team sees near the plot, by the direction they are in: a third for those two plots away
static void getFacingThreats(const CvPlot* pPlot, TeamTypes eTeam, DomainTypes eDomain, int* aiThreat)
{
	int iDX, iDY;
	int iI;

	for (iI = 0; iI < NUM_DIRECTION_TYPES; iI++)
	{
		aiThreat[iI] = 0;
	}

	for (iDX = -2; iDX <= 2; iDX++)
	{
		for (iDY = -2; iDY <= 2; iDY++)
		{
			CvPlot* pLoopPlot = plotXY(pPlot->getX_INLINE(), pPlot->getY_INLINE(), iDX, iDY);
			CLLNode<IDInfo>* pUnitNode;

			if ((iDX == 0 && iDY == 0) || pLoopPlot == NULL || !pLoopPlot->isVisible(eTeam, false))
			{
				continue;
			}

			pUnitNode = pLoopPlot->headUnitNode();
			while (pUnitNode != NULL)
			{
				CvUnit* pLoopUnit = ::getUnit(pUnitNode->m_data);
				pUnitNode = pLoopPlot->nextUnitNode(pUnitNode);

				if (pLoopUnit != NULL && pLoopUnit->getDomainType() == eDomain && pLoopUnit->canAttack() && pLoopUnit->isEnemy(eTeam) && !pLoopUnit->isInvisible(eTeam, false))
				{
					aiThreat[estimateDirection(iDX, iDY)] += pLoopUnit->currCombatStr(NULL, NULL) / ((std::max(abs(iDX), abs(iDY)) <= 1) ? 1 : 3);
				}
			}
		}
	}
}

// The best direction for the unit against the enemies near it. A direction in the front of another unit with Facing on the plot counts
// half, so that the units of a stack look at different sides. NO_DIRECTION: the direction it has is good enough
static DirectionTypes AI_bestFacing(const CvUnit* pUnit)
{
	CvPlot* pPlot = pUnit->plot();
	CLLNode<IDInfo>* pUnitNode = pPlot->headUnitNode();
	int aiThreat[NUM_DIRECTION_TYPES];
	int iTotal = 0;
	int iCurrentValue = 0;
	int iBestValue = 0;
	DirectionTypes eBestDirection = NO_DIRECTION;
	int iI, iJ;

	getFacingThreats(pPlot, pUnit->getTeam(), pUnit->getDomainType(), aiThreat);

	while (pUnitNode != NULL)
	{
		CvUnit* pLoopUnit = ::getUnit(pUnitNode->m_data);
		pUnitNode = pPlot->nextUnitNode(pUnitNode);

		if (pLoopUnit != NULL && pLoopUnit != pUnit && pLoopUnit->getTeam() == pUnit->getTeam() && pLoopUnit->isFacingCombat())
		{
			for (iI = 0; iI < NUM_DIRECTION_TYPES; iI++)
			{
				if (getFacingSide(pLoopUnit->getFacingDirection(false), (DirectionTypes)iI) == FACING_FRONT)
				{
					aiThreat[iI] = (aiThreat[iI] + 1) / 2;
				}
			}
		}
	}

	for (iI = 0; iI < NUM_DIRECTION_TYPES; iI++)
	{
		int iValue = 0;

		iTotal += aiThreat[iI];

		for (iJ = 0; iJ < NUM_DIRECTION_TYPES; iJ++)
		{
			iValue += aiThreat[iJ] * pUnit->getFacingPercent(getFacingSide((DirectionTypes)iI, (DirectionTypes)iJ));
		}

		if (iI == pUnit->getFacingDirection(false))
		{
			iCurrentValue = iValue;
		}
		if (eBestDirection == NO_DIRECTION || iValue > iBestValue)
		{
			iBestValue = iValue;
			eBestDirection = (DirectionTypes)iI;
		}
	}

	// To turn costs the healing and the fortification of the turn of a unit that has not moved: the gain must be 25% of combat strength
	// against the average enemy, 10% for the others
	if (iTotal == 0 || iBestValue - iCurrentValue < iTotal * (pUnit->hasMoved() ? 10 : 25))
	{
		return NO_DIRECTION;
	}

	return eBestDirection;
}

// CvGame::updateMoves, when the units of the AI have moved: those with Facing that can still move turn to the enemies near them
void CvPlayerAI::AI_turnUnits()
{
	int iLoop;

	if (isHuman())
	{
		return;
	}

	for (CvUnit* pLoopUnit = firstUnit(&iLoop); pLoopUnit != NULL; pLoopUnit = nextUnit(&iLoop))
	{
		if (pLoopUnit->canTurn(NO_DIRECTION, false))
		{
			pLoopUnit->turnTo(AI_bestFacing(pLoopUnit));
		}
	}
}


// --- CvGame: the plot that the player picks for COMMAND_TURN

// handleAction: the button was pressed (true), or another command wants the picked plot
void CvGame::setTurnPick(bool bNewValue)
{
	s_bTurnPick = bNewValue;

	if (bNewValue)
	{
		gDLL->getInterfaceIFace()->setInterfaceMode(INTERFACEMODE_PYTHON_PICK_PLOT);
		gDLL->getInterfaceIFace()->setDirty(ColoredPlots_DIRTY_BIT, true);	// the mode alone does not colour the plots
	}
}

// CvEventReporter::plotPicked: the selected units turn to the plot, which may be far away. False when it was not picked for them
bool CvGame::handleTurnPlotPicked(CvPlot* pPlot)
{
	CvUnit* pHeadSelectedUnit = gDLL->getInterfaceIFace()->getHeadSelectedUnit();

	if (!s_bTurnPick)
	{
		return false;
	}

	if (pHeadSelectedUnit == NULL)
	{
		s_bTurnPick = false;
		return false;
	}

	if (pPlot != NULL && pPlot != pHeadSelectedUnit->plot())
	{
		s_bTurnPick = false;
		selectionListGameNetMessage(GAMEMESSAGE_DO_COMMAND, COMMAND_TURN, estimateDirection(pHeadSelectedUnit->plot(), pPlot));
		gDLL->getInterfaceIFace()->setInterfaceMode(INTERFACEMODE_SELECTION);
	}

	return true;
}

// updateColoredPlots: the front (green) and the back (red) of the selected unit, or the plots around it (white) while the player picks a
// plot. The pick is forgotten when the player leaves the mode
void CvGame::addFacingColoredPlots(const CvUnit* pUnit)
{
	int iI;

	if (gDLL->getInterfaceIFace()->getInterfaceMode() != INTERFACEMODE_PYTHON_PICK_PLOT)
	{
		s_bTurnPick = false;
	}

	if (!pUnit->isFacingCombat() || pUnit->plot()->isCity())
	{
		return;
	}

	for (iI = 0; iI < NUM_DIRECTION_TYPES; iI++)
	{
		CvPlot* pLoopPlot = plotDirection(pUnit->getX_INLINE(), pUnit->getY_INLINE(), (DirectionTypes)iI);
		FacingSideTypes eSide = getFacingSide(pUnit->getFacingDirection(false), (DirectionTypes)iI);
		NiColorA kColor(1.0f, 1.0f, 1.0f, 0.5f);

		if (pLoopPlot == NULL || (eSide == FACING_SIDE && !s_bTurnPick))
		{
			continue;
		}

		if (!s_bTurnPick)
		{
			kColor = ((eSide == FACING_FRONT) ? NiColorA(0.1f, 1.0f, 0.2f, 0.4f) : NiColorA(1.0f, 0.1f, 0.1f, 0.4f));
		}

		gDLL->getEngineIFace()->addColoredPlot(pLoopPlot->getX_INLINE(), pLoopPlot->getY_INLINE(), kColor, PLOT_STYLE_BOX_FILL, PLOT_LANDSCAPE_LAYER_BASE);
	}
}


// --- CvGameTextMgr

// parsePromotionHelp: the three sides, and what the front is
void CvGameTextMgr::setPromotionHelpFacing(CvWStringBuffer& szBuffer, PromotionTypes ePromotion, const wchar* pcNewline)
{
	const CvPromotionInfo& kPromotion = GC.getPromotionInfo(ePromotion);

	if (!kPromotion.isFacing())
	{
		return;
	}

	if (kPromotion.getFacingFrontPercent() != 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_FACING_FRONT", kPromotion.getFacingFrontPercent()));
	}

	if (kPromotion.getFacingSidePercent() != 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_FACING_SIDE", kPromotion.getFacingSidePercent()));
	}

	if (kPromotion.getFacingRearPercent() != 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_FACING_REAR", kPromotion.getFacingRearPercent()));
	}

	szBuffer.append(pcNewline);
	szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_FACING_RULE"));
}

// setUnitHelp: the direction the unit looks in
void CvGameTextMgr::setUnitHelpFacing(CvWStringBuffer& szString, const CvUnit* pUnit)
{
	if (pUnit->isFacingCombat() && !pUnit->plot()->isCity() && pUnit->getFacingDirection(false) != NO_DIRECTION)
	{
		szString.append(L", ");
		szString.append(gDLL->getText("TXT_KEY_UNIT_FACING", CvCity::getRelocateDirectionTextKey(pUnit->getFacingDirection(false))));
	}
}

// setCombatPlotHelp: the side of the defender that is attacked
void CvGameTextMgr::setCombatPlotHelpFacing(CvWStringBuffer& szString, const CvUnit* pAttacker, const CvUnit* pDefender)
{
	FacingSideTypes eSide;
	int iModifier = pDefender->getFacingCombatPercent(pAttacker->plot(), &eSide);

	if (iModifier == 0)
	{
		return;
	}

	szString.append(NEWLINE);

	switch (eSide)
	{
	case FACING_FRONT:
		szString.append(gDLL->getText("TXT_KEY_COMBAT_PLOT_FACING_FRONT_MOD", iModifier));
		break;
	case FACING_SIDE:
		szString.append(gDLL->getText("TXT_KEY_COMBAT_PLOT_FACING_SIDE_MOD", iModifier));
		break;
	default:
		szString.append(gDLL->getText("TXT_KEY_COMBAT_PLOT_FACING_REAR_MOD", iModifier));
		break;
	}
}
