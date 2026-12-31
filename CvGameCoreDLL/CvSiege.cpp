// CvSiege.cpp (added by Trait Workshop)
//
// Siege of the traits: a player with the trait starves the cities of its enemies out. A city is besieged when the 8 plots around it
// are closed, but for gaps of at most iMaxOpenPlots plots side by side (getSiegeClosedPlots), and when a land unit of the player
// stands on one of them. Closed is a plot with a unit at war with the city (of any player, ships on the water), a plot nobody can
// enter, a lake, water that ships blockade and the edge of the map.
//
// In a besieged city:
// - only the plot of the city can be worked (CvCity::canWork)
// - iFoodPercent % of the food comes in (getFoodIncome), none without the tag, and none of FoodSharing
// - the units do not heal (CvUnit::healRate)
// - when the store is empty, the garrison loses iGarrisonDamage % of its health each turn, down to iGarrisonDamageLimit, and after
//   iSurrenderTurns turns (scaled by the game speed, 0: never) the city surrenders: the garrison is disbanded, and the player gets
//   the city by conquest with its population and buildings (CvPlayer::takeSurrenderedCity)
//
// CvCity keeps the besieger and the turns with an empty store (both saved). The ring is looked at twice a turn: when the owner of the
// city ends its turn, before the growth (CvCity::doTurn), and when all have moved (CvGame::doSieges), where the city surrenders. So the
// owner can break the siege in its turn, and the besieger has to stay in its own.

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvGameAI.h"
#include "CvMap.h"
#include "CvPlot.h"
#include "CvCityAI.h"
#include "CvSelectionGroup.h"
#include "CvTeamAI.h"
#include "CvPlayerAI.h"
#include "CvUnitAI.h"
#include "CvGameCoreUtils.h"
#include "CvGameTextMgr.h"
#include "CvInfos.h"
#include "CvDLLInterfaceIFaceBase.h"
#include "FAStarNode.h"
#include "CvDLLFAStarIFaceBase.h"

// The most open plots side by side around the city, for the closed ones as bits (1 << DirectionTypes, which go around the city)
static int getLongestGap(int iClosedPlots)
{
	int iLongest = 0;
	int iGap = 0;
	int iI;

	for (iI = 0; iI < 2 * NUM_DIRECTION_TYPES; iI++)
	{
		iGap = ((iClosedPlots & (1 << (iI % NUM_DIRECTION_TYPES))) ? 0 : iGap + 1);
		iLongest = std::max(iLongest, iGap);
	}

	return std::min(iLongest, (int)NUM_DIRECTION_TYPES);
}


// --- CvTraitInfo

// The turns with an empty store until the surrender, by the game speed. 0: never
int CvTraitInfo::getSiegeScaledSurrenderTurns() const
{
	int iTurns = getSiegeSurrenderTurns();

	if (iTurns > 0 && GC.getGameINLINE().isFinalInitialized() && GC.getGameINLINE().getGameSpeedType() != NO_GAMESPEED)
	{
		iTurns = std::max(1, (iTurns * GC.getGameSpeedInfo(GC.getGameINLINE().getGameSpeedType()).getGrowthPercent()) / 100);
	}

	return iTurns;
}


// --- CvPlayer

// The Siege of the traits. With several, all the numbers of the one that takes the city first. NULL without it
const CvTraitInfo* CvPlayer::getSiegeTrait() const
{
	const CvTraitInfo* pBestTrait = NULL;
	int iI;

	if (getLeaderType() == NO_LEADER)
	{
		return NULL;
	}

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);

		if (kTrait.isSiege())
		{
			if (pBestTrait == NULL || (kTrait.getSiegeSurrenderTurns() > 0 && (pBestTrait->getSiegeSurrenderTurns() == 0 || kTrait.getSiegeSurrenderTurns() < pBestTrait->getSiegeSurrenderTurns())))
			{
				pBestTrait = &kTrait;
			}
		}
	}

	return pBestTrait;
}


// While the player takes a city that surrendered: acquireCity leaves the population and the buildings
bool CvPlayer::isTakingSurrenderedCity() const
{
	return m_bTakingSurrenderedCity;
}


// The garrison of the city is disbanded, and the strongest unit beside it marches in. The other units (workers) are captured
void CvPlayer::takeSurrenderedCity(CvCity* pCity)
{
	CvPlot* pPlot = pCity->plot();
	PlayerTypes eOldOwner = pCity->getOwnerINLINE();
	TeamTypes eOldTeam = pCity->getTeam();
	CvWString szName = pCity->getNameKey();
	CvWString szBuffer;
	std::vector<IDInfo> aUnits;
	CLLNode<IDInfo>* pUnitNode;
	CvUnit* pLoopUnit;
	CvUnit* pBestUnit = NULL;
	CvCity* pNewCity;
	IDInfo kBestUnit;
	int iI;

	for (iI = 0; iI < NUM_DIRECTION_TYPES; iI++)
	{
		CvPlot* pLoopPlot = plotDirection(pCity->getX_INLINE(), pCity->getY_INLINE(), (DirectionTypes)iI);

		if (pLoopPlot != NULL)
		{
			for (pUnitNode = pLoopPlot->headUnitNode(); pUnitNode != NULL; pUnitNode = pLoopPlot->nextUnitNode(pUnitNode))
			{
				pLoopUnit = ::getUnit(pUnitNode->m_data);

				if (pLoopUnit != NULL && pLoopUnit->getOwnerINLINE() == getID() && pLoopUnit->canOccupyLand())
				{
					if (pBestUnit == NULL || pLoopUnit->currCombatStr(NULL, NULL) > pBestUnit->currCombatStr(NULL, NULL))
					{
						pBestUnit = pLoopUnit;
					}
				}
			}
		}
	}

	if (pBestUnit == NULL)
	{
		return;
	}
	kBestUnit = pBestUnit->getIDInfo();

	for (pUnitNode = pPlot->headUnitNode(); pUnitNode != NULL; pUnitNode = pPlot->nextUnitNode(pUnitNode))
	{
		aUnits.push_back(pUnitNode->m_data);
	}

	for (iI = 0; iI < (int)aUnits.size(); iI++)
	{
		pLoopUnit = ::getUnit(aUnits[iI]);

		if (pLoopUnit != NULL && pLoopUnit->atPlot(pPlot) && pLoopUnit->isEnemy(getTeam()) && !pLoopUnit->canCoexistWithEnemyUnit(getTeam()))
		{
			if (!pLoopUnit->canDefend())
			{
				pLoopUnit->setCapturingPlayer(getID());
			}
			pLoopUnit->kill(false, getID());
		}
	}

	szBuffer = gDLL->getText("TXT_KEY_MISC_SIEGE_SURRENDER", szName.GetCString());
	gDLL->getInterfaceIFace()->addMessage(getID(), true, GC.getEVENT_MESSAGE_TIME(), szBuffer, NULL, MESSAGE_TYPE_MAJOR_EVENT, NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_GREEN"), pPlot->getX_INLINE(), pPlot->getY_INLINE(), true, true);
	gDLL->getInterfaceIFace()->addMessage(eOldOwner, true, GC.getEVENT_MESSAGE_TIME(), szBuffer, NULL, MESSAGE_TYPE_MAJOR_EVENT, NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_RED"), pPlot->getX_INLINE(), pPlot->getY_INLINE(), true, true);

	GET_TEAM(getTeam()).AI_changeWarSuccess(eOldTeam, GC.getDefineINT("WAR_SUCCESS_CITY_CAPTURING"));	// for the peace talks

	m_bTakingSurrenderedCity = true;
	acquireCity(pCity, true, false, true);	// deletes the old city
	m_bTakingSurrenderedCity = false;

	// The AI may have razed the city, or given it away
	pNewCity = pPlot->getPlotCity();
	pBestUnit = ::getUnit(kBestUnit);
	if (pNewCity != NULL && pNewCity->getOwnerINLINE() == getID() && pBestUnit != NULL)
	{
		pBestUnit->setXY(pPlot->getX_INLINE(), pPlot->getY_INLINE());
		pBestUnit->finishMoves();
	}
}


// --- CvCity

// The plots around the city that are closed, as bits (1 << DirectionTypes). ePlanner: also those that its groups are sent to
int CvCity::getSiegeClosedPlots(PlayerTypes ePlanner) const
{
	int iClosedPlots = 0;
	bool bClosed;
	int iI;

	for (iI = 0; iI < NUM_DIRECTION_TYPES; iI++)
	{
		CvPlot* pLoopPlot = plotDirection(getX_INLINE(), getY_INLINE(), (DirectionTypes)iI);

		if (pLoopPlot == NULL || pLoopPlot->isImpassable() || pLoopPlot->isLake())
		{
			bClosed = true;
		}
		else if (pLoopPlot->isWater() && pLoopPlot->getBlockadedCount(getTeam()) > 0)
		{
			bClosed = true;
		}
		else
		{
			bClosed = (pLoopPlot->plotCheck(PUF_canSiege, getOwnerINLINE()) != NULL);
		}

		if (!bClosed && ePlanner != NO_PLAYER)
		{
			bClosed = (GET_PLAYER(ePlanner).AI_plotTargetMissionAIs(pLoopPlot, MISSIONAI_ASSAULT) > 0);
		}

		if (bClosed)
		{
			iClosedPlots |= (1 << iI);
		}
	}

	return iClosedPlots;
}


// The most open plots side by side around the city
int CvCity::getSiegeGap() const
{
	return getLongestGap(getSiegeClosedPlots());
}


// Who besieges the city now: with several, the one with the most land units around it
PlayerTypes CvCity::calculateBesieger() const
{
	PlayerTypes eBesieger = NO_PLAYER;
	int aiUnits[MAX_PLAYERS];
	int iGap = -1;
	int iI;

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		aiUnits[iI] = 0;
	}

	for (iI = 0; iI < NUM_DIRECTION_TYPES; iI++)
	{
		CvPlot* pLoopPlot = plotDirection(getX_INLINE(), getY_INLINE(), (DirectionTypes)iI);

		if (pLoopPlot != NULL && !pLoopPlot->isWater())
		{
			for (CLLNode<IDInfo>* pUnitNode = pLoopPlot->headUnitNode(); pUnitNode != NULL; pUnitNode = pLoopPlot->nextUnitNode(pUnitNode))
			{
				CvUnit* pLoopUnit = ::getUnit(pUnitNode->m_data);

				if (pLoopUnit != NULL && pLoopUnit->canOccupyLand() && pLoopUnit->canSiege(getTeam()))
				{
					aiUnits[pLoopUnit->getOwnerINLINE()]++;
				}
			}
		}
	}

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		if (aiUnits[iI] > 0 && (eBesieger == NO_PLAYER || aiUnits[iI] > aiUnits[eBesieger]))
		{
			const CvTraitInfo* pTrait = GET_PLAYER((PlayerTypes)iI).getSiegeTrait();

			if (pTrait != NULL)
			{
				if (iGap == -1)
				{
					iGap = getSiegeGap();
				}

				if (iGap <= pTrait->getSiegeMaxGap())
				{
					eBesieger = (PlayerTypes)iI;
				}
			}
		}
	}

	return eBesieger;
}


PlayerTypes CvCity::getBesieger() const
{
	return m_eBesieger;
}


bool CvCity::isBesieged() const
{
	return (m_eBesieger != NO_PLAYER);
}


// The turns with an empty store so far
int CvCity::getSiegeTurns() const
{
	return m_iSiegeTurns;
}


// The turns with an empty store until the city surrenders. -1: never
int CvCity::getSiegeTurnsLeft() const
{
	const CvTraitInfo* pTrait = (isBesieged() ? GET_PLAYER(m_eBesieger).getSiegeTrait() : NULL);
	int iTurns = ((pTrait != NULL) ? pTrait->getSiegeScaledSurrenderTurns() : 0);

	return ((iTurns > 0) ? std::max(0, iTurns - m_iSiegeTurns) : -1);
}


// The food that comes in
int CvCity::getFoodIncome() const
{
	const CvTraitInfo* pTrait = (isBesieged() ? GET_PLAYER(m_eBesieger).getSiegeTrait() : NULL);

	return ((pTrait != NULL) ? (getYieldRate(YIELD_FOOD) * pTrait->getSiegeFoodPercent()) / 100 : getYieldRate(YIELD_FOOD));
}


static void addSiegeMessage(PlayerTypes ePlayer, const CvWString& szMessage, const CvCity* pCity, bool bGood, bool bMajor)
{
	if (GET_PLAYER(ePlayer).isAlive())
	{
		gDLL->getInterfaceIFace()->addMessage(ePlayer, false, GC.getEVENT_MESSAGE_TIME(), szMessage, NULL, (bMajor ? MESSAGE_TYPE_MAJOR_EVENT : MESSAGE_TYPE_MINOR_EVENT), NULL, (ColorTypes)GC.getInfoTypeForString(bGood ? "COLOR_GREEN" : "COLOR_RED"), pCity->getX_INLINE(), pCity->getY_INLINE(), true, true);
	}
}


// Looks at the plots around the city. The citizens are placed again when the siege begins or ends
void CvCity::updateSiege()
{
	PlayerTypes eOldBesieger = m_eBesieger;
	PlayerTypes eNewBesieger = calculateBesieger();

	if (eNewBesieger == eOldBesieger)
	{
		return;
	}

	m_eBesieger = eNewBesieger;

	if (eOldBesieger != NO_PLAYER && eNewBesieger != NO_PLAYER)
	{
		return;	// an ally took the siege over
	}

	m_iSiegeTurns = 0;

	verifyWorkingPlots();
	AI_setAssignWorkDirty(true);
	AI_updateAssignWork();

	if (eNewBesieger != NO_PLAYER)
	{
		addSiegeMessage(eNewBesieger, gDLL->getText("TXT_KEY_MISC_SIEGE_BEGINS", getNameKey()), this, true, true);
		addSiegeMessage(getOwnerINLINE(), gDLL->getText("TXT_KEY_MISC_SIEGE_BEGINS_AGAINST_US", GET_PLAYER(eNewBesieger).getCivilizationShortDescriptionKey(), getNameKey()), this, false, true);
	}
	else
	{
		CvWString szBuffer = gDLL->getText("TXT_KEY_MISC_SIEGE_ENDS", getNameKey());

		addSiegeMessage(eOldBesieger, szBuffer, this, false, false);
		addSiegeMessage(getOwnerINLINE(), szBuffer, this, true, false);
	}
}


// After the growth of a turn: with an empty store the garrison suffers, and the turns until the surrender run
void CvCity::doSiegeHunger()
{
	const CvTraitInfo* pTrait = (isBesieged() ? GET_PLAYER(m_eBesieger).getSiegeTrait() : NULL);

	if (pTrait == NULL)
	{
		return;
	}

	if (getFood() > 0 || foodDifference(false) > 0)
	{
		m_iSiegeTurns = 0;
		return;
	}

	m_iSiegeTurns++;

	if (pTrait->getSiegeGarrisonDamage() > 0)
	{
		std::vector<IDInfo> aUnits;
		int iI;

		for (CLLNode<IDInfo>* pUnitNode = plot()->headUnitNode(); pUnitNode != NULL; pUnitNode = plot()->nextUnitNode(pUnitNode))
		{
			aUnits.push_back(pUnitNode->m_data);
		}

		for (iI = 0; iI < (int)aUnits.size(); iI++)
		{
			CvUnit* pLoopUnit = ::getUnit(aUnits[iI]);

			if (pLoopUnit != NULL && pLoopUnit->canFight() && pLoopUnit->isEnemy(GET_PLAYER(m_eBesieger).getTeam()))
			{
				int iLimit = (pLoopUnit->maxHitPoints() * pTrait->getSiegeGarrisonDamageLimit()) / 100;
				int iDamage = std::min(iLimit, pLoopUnit->getDamage() + (pLoopUnit->maxHitPoints() * pTrait->getSiegeGarrisonDamage()) / 100);

				if (iDamage > pLoopUnit->getDamage())
				{
					pLoopUnit->setDamage(iDamage, m_eBesieger);
				}
			}
		}
	}

	if (getSiegeTurnsLeft() >= 0)
	{
		CvWString szBuffer = ((getSiegeTurnsLeft() > 0) ? gDLL->getText("TXT_KEY_MISC_SIEGE_HUNGER", getNameKey(), getSiegeTurnsLeft()) : gDLL->getText("TXT_KEY_MISC_SIEGE_HUNGER_LAST", getNameKey()));

		addSiegeMessage(m_eBesieger, szBuffer, this, true, false);
		addSiegeMessage(getOwnerINLINE(), szBuffer, this, false, true);
	}
	else if (m_iSiegeTurns == 1)
	{
		CvWString szBuffer = gDLL->getText("TXT_KEY_MISC_SIEGE_HUNGER_NO_SURRENDER", getNameKey());

		addSiegeMessage(m_eBesieger, szBuffer, this, true, false);
		addSiegeMessage(getOwnerINLINE(), szBuffer, this, false, true);
	}
}


// --- CvGame

// When all have moved: the sieges as they are now, and the cities that surrender
void CvGame::doSieges()
{
	std::vector<IDInfo> aCities;
	CvCity* pLoopCity;
	int iLoop;
	int iI;

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).isAlive())
		{
			for (pLoopCity = GET_PLAYER((PlayerTypes)iI).firstCity(&iLoop); pLoopCity != NULL; pLoopCity = GET_PLAYER((PlayerTypes)iI).nextCity(&iLoop))
			{
				pLoopCity->updateSiege();

				if (pLoopCity->isBesieged() && pLoopCity->getSiegeTurnsLeft() == 0)
				{
					aCities.push_back(pLoopCity->getIDInfo());
				}
			}
		}
	}

	for (iI = 0; iI < (int)aCities.size(); iI++)
	{
		pLoopCity = ::getCity(aCities[iI]);

		// Another surrender may have changed the war
		if (pLoopCity != NULL && pLoopCity->calculateBesieger() == pLoopCity->getBesieger())
		{
			GET_PLAYER(pLoopCity->getBesieger()).takeSurrenderedCity(pLoopCity);
		}
	}
}


// --- CvUnitAI

// Returns true if a mission was pushed...
// Siege of the traits, before the moves of the kind of unit: a garrison fights its way out, an army closes the plots around a city that
// it cannot storm and stays there
bool CvUnitAI::AI_siegeMove()
{
	CvCity* pCity = plot()->getPlotCity();
	CvCity* pTargetCity = NULL;
	int iI;

	if (isHuman() || isBarbarian() || getDomainType() != DOMAIN_LAND || !canFight() || isCargo() || AI_getUnitAIType() == UNITAI_EXPLORE)
	{
		return false;
	}

	if (pCity != NULL)
	{
		return (pCity->getTeam() == getTeam() && pCity->isBesieged() && AI_breakSiege(pCity));
	}

	if (plot()->isWater() || !canOccupyLand() || GET_PLAYER(getOwnerINLINE()).getSiegeTrait() == NULL)
	{
		return false;
	}

	// The enemy city beside the group, the smallest garrison first
	for (iI = 0; iI < NUM_DIRECTION_TYPES; iI++)
	{
		CvPlot* pLoopPlot = plotDirection(getX_INLINE(), getY_INLINE(), (DirectionTypes)iI);
		CvCity* pLoopCity = ((pLoopPlot != NULL) ? pLoopPlot->getPlotCity() : NULL);

		if (pLoopCity != NULL && canSiege(pLoopCity->getTeam()) && pLoopPlot->isVisible(getTeam(), false))
		{
			if (pTargetCity == NULL || pLoopPlot->getNumVisibleEnemyDefenders(this) < pTargetCity->plot()->getNumVisibleEnemyDefenders(this))
			{
				pTargetCity = pLoopCity;
			}
		}
	}

	return (pTargetCity != NULL && AI_besiege(pTargetCity));
}


// The garrison attacks around the city, against worse odds when the store is empty, and against any odds in the last turn. The last
// defenders stay before that
bool CvUnitAI::AI_breakSiege(CvCity* pCity)
{
	int iTurnsLeft = pCity->getSiegeTurnsLeft();
	int iOdds = 55;

	if (!canAttack())
	{
		return false;
	}

	if (iTurnsLeft >= 0 && iTurnsLeft <= 1)
	{
		return AI_anyAttack(1, 1);
	}

	if (plot()->getNumDefenders(getOwnerINLINE()) <= getGroup()->getNumUnits())
	{
		return false;
	}

	if (pCity->getSiegeTurns() > 0)
	{
		iOdds = 40;
	}

	return AI_anyAttack(1, iOdds);
}


// The group is beside an enemy city. It stays when the plots around the city are closed, or soon will be. When they are not, and the
// group is strong enough, some of its units go to the plots that close the ring, the fewest plots, with the best defense
bool CvUnitAI::AI_besiege(CvCity* pCity)
{
	CvPlayerAI& kOwner = GET_PLAYER(getOwnerINLINE());
	CvPlot* pCityPlot = pCity->plot();
	CvPlot* apPlots[NUM_DIRECTION_TYPES];
	int aiValues[NUM_DIRECTION_TYPES];
	int iMaxOpenPlots = kOwner.getSiegeTrait()->getSiegeMaxGap();
	int iGarrison = pCityPlot->getNumVisibleEnemyDefenders(this);
	int iClosedPlots;
	int iBestPlots = -1;
	int iBestCount = 0;
	int iBestValue = 0;
	int iOwnUnits = 0;
	int iPathTurns;
	int iMask;
	int iI;

	if (iGarrison == 0)
	{
		return false;	// march in
	}

	iClosedPlots = pCity->getSiegeClosedPlots(getOwnerINLINE());

	if (getLongestGap(iClosedPlots) <= iMaxOpenPlots)
	{
		if (AI_bombardCity())
		{
			return true;
		}

		// A city that never surrenders has to be stormed when the garrison is weak
		if (pCity->isBesieged() && pCity->getSiegeTurnsLeft() == -1 && AI_cityAttack(1, 70))
		{
			return true;
		}

		getGroup()->pushMission(MISSION_SKIP, -1, -1, 0, false, false, MISSIONAI_ASSAULT, plot());
		return true;
	}

	// Strong enough to storm the city
	if (getGroup()->AI_compareStacks(pCityPlot, true, true) >= 250)
	{
		return false;
	}

	for (iI = 0; iI < NUM_DIRECTION_TYPES; iI++)
	{
		CvPlot* pLoopPlot = plotDirection(pCity->getX_INLINE(), pCity->getY_INLINE(), (DirectionTypes)iI);

		apPlots[iI] = NULL;
		aiValues[iI] = 0;

		if (pLoopPlot != NULL)
		{
			if (!pLoopPlot->isWater())
			{
				iOwnUnits += pLoopPlot->getNumDefenders(getOwnerINLINE());
			}

			if (!(iClosedPlots & (1 << iI)) && !pLoopPlot->isWater() && AI_plotValid(pLoopPlot) && !pLoopPlot->isVisibleEnemyUnit(this))
			{
				if (generatePath(pLoopPlot, 0, true, &iPathTurns) && iPathTurns <= 2)
				{
					apPlots[iI] = pLoopPlot;
					aiValues[iI] = 100 + pLoopPlot->defenseModifier(getTeam(), false) - 20 * iPathTurns;
				}
			}
		}
	}

	for (iMask = 1; iMask < (1 << NUM_DIRECTION_TYPES); iMask++)
	{
		int iCount = 0;
		int iValue = 0;

		for (iI = 0; iI < NUM_DIRECTION_TYPES; iI++)
		{
			if (iMask & (1 << iI))
			{
				if (apPlots[iI] == NULL)
				{
					break;
				}
				iCount++;
				iValue += aiValues[iI];
			}
		}

		if (iI == NUM_DIRECTION_TYPES && getLongestGap(iClosedPlots | iMask) <= iMaxOpenPlots)
		{
			if (iBestPlots == -1 || iCount < iBestCount || (iCount == iBestCount && iValue > iBestValue))
			{
				iBestPlots = iMask;
				iBestCount = iCount;
				iBestValue = iValue;
			}
		}
	}

	if (iBestPlots == -1 || getGroup()->getNumUnits() <= iBestCount || iOwnUnits * 2 < iGarrison * 3)
	{
		return false;
	}

	// The units that go: not the head of the group, and those that can defend a plot. As many to each plot as stay
	std::vector<IDInfo> aUnits;
	int iPerPlot = std::max(1, getGroup()->getNumUnits() / (iBestCount + 1));
	int iNext = 0;

	for (CLLNode<IDInfo>* pUnitNode = getGroup()->headUnitNode(); pUnitNode != NULL; pUnitNode = getGroup()->nextUnitNode(pUnitNode))
	{
		CvUnit* pLoopUnit = ::getUnit(pUnitNode->m_data);

		if (pLoopUnit != NULL && pLoopUnit != this && pLoopUnit->canMove() && pLoopUnit->canOccupyLand() && !pLoopUnit->noDefensiveBonus() && pLoopUnit->collateralDamage() == 0)
		{
			aUnits.push_back(pUnitNode->m_data);
		}
	}

	if ((int)aUnits.size() < iBestCount)
	{
		return false;
	}
	iPerPlot = std::min(iPerPlot, (int)aUnits.size() / iBestCount);

	for (iI = 0; iI < NUM_DIRECTION_TYPES; iI++)
	{
		if (iBestPlots & (1 << iI))
		{
			CvUnit* pFirstUnit = NULL;
			int iJ;

			for (iJ = 0; iJ < iPerPlot; iJ++)
			{
				CvUnit* pLoopUnit = ::getUnit(aUnits[iNext]);
				iNext++;

				if (pFirstUnit == NULL)
				{
					pLoopUnit->joinGroup(NULL);
					pFirstUnit = pLoopUnit;
				}
				else
				{
					pLoopUnit->joinGroup(pFirstUnit->getGroup());
				}
			}

			pFirstUnit->getGroup()->pushMission(MISSION_MOVE_TO, apPlots[iI]->getX_INLINE(), apPlots[iI]->getY_INLINE(), 0, false, false, MISSIONAI_ASSAULT, apPlots[iI]);
		}
	}

	getGroup()->pushMission(MISSION_SKIP, -1, -1, 0, false, false, MISSIONAI_ASSAULT, plot());
	return true;
}


// --- CvGameTextMgr

// The mouse over a city: the siege as it is, and for a player with the trait what is missing to it
void CvGameTextMgr::setCityHelpSiege(CvWStringBuffer& szString, CvCity* pCity)
{
	PlayerTypes eActivePlayer = GC.getGameINLINE().getActivePlayer();

	if (pCity->isBesieged())
	{
		szString.append(NEWLINE);
		szString.append(gDLL->getText("TXT_KEY_CITY_BAR_BESIEGED", GET_PLAYER(pCity->getBesieger()).getCivilizationShortDescriptionKey()));

		if (pCity->getSiegeTurnsLeft() >= 0)
		{
			szString.append(gDLL->getText((pCity->getSiegeTurns() > 0) ? "TXT_KEY_CITY_BAR_BESIEGED_HUNGER" : "TXT_KEY_CITY_BAR_BESIEGED_FOOD", pCity->getSiegeTurnsLeft()));
		}
	}
	else if (eActivePlayer != NO_PLAYER && ::atWar(GET_PLAYER(eActivePlayer).getTeam(), pCity->getTeam()))
	{
		const CvTraitInfo* pTrait = GET_PLAYER(eActivePlayer).getSiegeTrait();

		if (pTrait != NULL && pCity->plot()->isVisible(GET_PLAYER(eActivePlayer).getTeam(), false))
		{
			szString.append(NEWLINE);
			szString.append(gDLL->getText("TXT_KEY_CITY_BAR_SIEGE_GAP", pCity->getSiegeGap(), pTrait->getSiegeMaxGap()));
		}
	}
}
