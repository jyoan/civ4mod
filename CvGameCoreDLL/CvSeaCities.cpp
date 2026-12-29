// CvSeaCities.cpp (added by Trait Workshop)
//
// SeaCities of the traits: bFoundInOcean lets the settlers of the player found cities in the ocean, from the ship that carries them. The
// tile first becomes an island (IslandTerrain, a hill with bIslandHills) and the ocean around it coast, so the city is an ordinary coastal
// city. bNoInlandCities forbids new cities on land without a coast of an ocean.
// The rules are asked in CvPlayer::canFoundPlot, the island rises in CvPlayer::initFoundedCity (from CvPlayer::found), and the AI looks for
// sites in the ocean (CvPlayerAI::AI_foundValue) and founds the cities from its settler ships (CvUnitAI::AI_settlerSeaTransport).

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvArea.h"
#include "CvCity.h"
#include "CvGameAI.h"
#include "CvMap.h"
#include "CvPlot.h"
#include "CvTeamAI.h"
#include "CvPlayerAI.h"
#include "CvUnitAI.h"
#include "CvGameCoreUtils.h"
#include "CvGameTextMgr.h"
#include "CvInfos.h"

// The plot whose units stay while it becomes land and gets its city (CvPlot::isRisingIsland), NULL most of the time
static const CvPlot* s_pRisingIsland = NULL;

// The AI founds its first city in the ocean only after so many turns without a site on a coast
static const int AI_FIRST_OCEAN_CITY_TURNS = 10;
// ... and the others at most so many plots from another city
static const int AI_OCEAN_CITY_RANGE = 8;


// --- CvPlot

// The plot becomes an island for a new city now: CvPlot::erase and CvPlot::verifyUnitValidPlot leave its units alone
bool CvPlot::isRisingIsland() const
{
	return (this == s_pRisingIsland);
}

// Deep water of an ocean (not of a lake), not beside land and without ice
bool CvPlot::isOpenOcean() const
{
	if (!isWater() || getTerrainType() != (TerrainTypes)GC.getDefineINT("DEEP_WATER_TERRAIN") || isImpassable())
	{
		return false;
	}

	return (area()->getNumTiles() >= GC.getMIN_WATER_SIZE_FOR_OCEAN() && !isAdjacentToLand());
}

// The water plot becomes land of the terrain (LAND_TERRAIN for NO_TERRAIN or a terrain of water), and the water around it coast
void CvPlot::raiseIsland(TerrainTypes eTerrain, bool bHills)
{
	setPlotType((bHills ? PLOT_HILLS : PLOT_LAND), true, true);

	if (eTerrain != NO_TERRAIN && !GC.getTerrainInfo(eTerrain).isWater())
	{
		setTerrainType(eTerrain, true, true);
	}
}


// --- CvPlayer

// SeaCities/bFoundInOcean
bool CvPlayer::isFoundInOcean() const
{
	return hasTraitFlag(&CvTraitInfo::isFoundInOcean);
}

// SeaCities/bNoInlandCities
bool CvPlayer::isNoInlandCities() const
{
	return hasTraitFlag(&CvTraitInfo::isNoInlandCities);
}

// The player can found a city on this plot of the ocean (for canFoundPlot: only the kind of the plot)
bool CvPlayer::isOceanCityPlot(const CvPlot* pPlot) const
{
	return (pPlot->isWater() && isFoundInOcean() && pPlot->isOpenOcean());
}

// bNoInlandCities forbids a city on this plot of land. Not on a map without an ocean, where the player could found no city at all
bool CvPlayer::isInlandCityForbidden(const CvPlot* pPlot) const
{
	CvArea* pLoopArea;
	int iLoop;

	if (pPlot->isWater() || !isNoInlandCities() || pPlot->isCoastalLand(GC.getMIN_WATER_SIZE_FOR_OCEAN()))
	{
		return false;
	}

	for (pLoopArea = GC.getMapINLINE().firstArea(&iLoop); pLoopArea != NULL; pLoopArea = GC.getMapINLINE().nextArea(&iLoop))
	{
		if (pLoopArea->isWater() && pLoopArea->getNumTiles() >= GC.getMIN_WATER_SIZE_FOR_OCEAN())
		{
			return true;
		}
	}

	return false;
}

// The new city of CvPlayer::found. In the ocean an island rises first; the ships on the plot stay, with their cargo, and are in the port of
// the city. The units of others that cannot stay go to a plot beside it, as at a new city on land
CvCity* CvPlayer::initFoundedCity(int iX, int iY)
{
	CvPlot* pPlot = GC.getMapINLINE().plotINLINE(iX, iY);
	CLLNode<IDInfo>* pUnitNode;
	CvUnit* pLoopUnit;
	CvCity* pCity;
	TraitTypes eTrait;

	if (!pPlot->isWater())
	{
		return initCity(iX, iY, true, true);
	}

	eTrait = findTraitWithFlag(&CvTraitInfo::isFoundInOcean);

	s_pRisingIsland = pPlot;
	if (eTrait != NO_TRAIT)
	{
		pPlot->raiseIsland((TerrainTypes)GC.getTraitInfo(eTrait).getIslandTerrain(), GC.getTraitInfo(eTrait).isIslandHills());
	}
	pCity = initCity(iX, iY, true, true);
	s_pRisingIsland = NULL;

	pPlot->verifyUnitValidPlot();

	// The ships are drawn at the height of the new land
	pUnitNode = pPlot->headUnitNode();
	while (pUnitNode != NULL)
	{
		pLoopUnit = ::getUnit(pUnitNode->m_data);
		pUnitNode = pPlot->nextUnitNode(pUnitNode);
		if (pLoopUnit != NULL && !pLoopUnit->isCargo())
		{
			pLoopUnit->SetPosition(pPlot);
		}
	}

	return pCity;
}


// --- CvPlayerAI

// The player has a kind of ship for settlers that it can build and that can enter the ocean
bool CvPlayerAI::AI_isOceanSettlerShip() const
{
	TerrainTypes eOcean = (TerrainTypes)GC.getDefineINT("DEEP_WATER_TERRAIN");
	UnitTypes eUnit;
	TechTypes eTech;
	int iI;

	for (iI = 0; iI < GC.getNumUnitClassInfos(); iI++)
	{
		eUnit = (UnitTypes)getCivilizationUnit((UnitClassTypes)iI);
		if (eUnit == NO_UNIT)
		{
			continue;
		}

		CvUnitInfo& kUnit = GC.getUnitInfo(eUnit);
		if (kUnit.getDomainType() != DOMAIN_SEA || kUnit.getCargoSpace() <= 0 || !kUnit.getUnitAIType(UNITAI_SETTLER_SEA))
		{
			continue;
		}

		if (kUnit.getTerrainImpassable(eOcean))
		{
			eTech = (TechTypes)kUnit.getTerrainPassableTech(eOcean);
			if (eTech == NO_TECH || !GET_TEAM(getTeam()).isHasTech(eTech))
			{
				continue;
			}
		}

		if (canTrain(eUnit))
		{
			return true;
		}
	}

	return false;
}

// AI_foundValue: a plot of the ocean worth a look as a city site
bool CvPlayerAI::AI_isOceanCitySite(const CvPlot* pPlot) const
{
	CvCity* pNearestCity;

	if (!isOceanCityPlot(pPlot))
	{
		return false;
	}

	// The island would bury the resource
	if (pPlot->getBonusType(getTeam()) != NO_BONUS)
	{
		return false;
	}

	// The first city is better on a coast, for its production
	if (getNumCities() == 0)
	{
		return (isHuman() || GC.getGameINLINE().getElapsedGameTurns() >= AI_FIRST_OCEAN_CITY_TURNS);
	}

	pNearestCity = GC.getMapINLINE().findCity(pPlot->getX_INLINE(), pPlot->getY_INLINE(), getID(), NO_TEAM, false);
	if (pNearestCity == NULL || plotDistance(pPlot->getX_INLINE(), pPlot->getY_INLINE(), pNearestCity->getX_INLINE(), pNearestCity->getY_INLINE()) > AI_OCEAN_CITY_RANGE)
	{
		return false;
	}

	return AI_isOceanSettlerShip();
}

// AI_foundValue: the value of a site in the ocean, from that of a coastal site with the same plots. An island has little production, so 60%,
// and 2% more for each water plot that feeds its citizen with the yields of our traits
int CvPlayerAI::AI_oceanCityFoundValue(const CvPlot* pPlot, int iValue) const
{
	CvPlot* pLoopPlot;
	int iPercent = 60;
	int iI;

	for (iI = 0; iI < calculateNumCityPlots(getNextCityRadius()); iI++)
	{
		pLoopPlot = plotCity(pPlot->getX_INLINE(), pPlot->getY_INLINE(), iI);
		if (pLoopPlot != NULL && pLoopPlot != pPlot && pLoopPlot->isWater() && !pLoopPlot->isImpassable())
		{
			if (pLoopPlot->calculateNatureYield(YIELD_FOOD, getTeam()) + pLoopPlot->calculateTraitYieldChange(YIELD_FOOD, getID()) >= getRuleValue(TRAIT_RULE_FOOD_CONSUMPTION_PER_POPULATION))	// RuleChanges of the traits (changed by Trait Workshop)
			{
				iPercent += 2;
			}
		}
	}

	return std::max(1, (iValue * std::min(100, iPercent)) / 100);
}


// --- CvUnitAI

// AI_settlerSeaMove: the settlers of a player who founds cities in the ocean sail without an escort. BtS waits for a full ship, or for a
// defender and a worker, but the defenders of a small island stay in its city, and the ships waited in the port all game long. Not while
// another unit is on its way to the ship
bool CvUnitAI::AI_isOceanSettlerReady()
{
	return (GET_PLAYER(getOwnerINLINE()).isFoundInOcean() && GET_PLAYER(getOwnerINLINE()).AI_unitTargetMissionAIs(this, MISSIONAI_LOAD_SETTLER) == 0);
}

// AI_settlerSeaTransport: the ship is at a site in the ocean, and the settler on board founds the city. True if the ship has done something:
// it stays for the next turn when the settler has no moves left
bool CvUnitAI::AI_foundOceanCity(CvUnit* pSettlerUnit)
{
	if (!plot()->isWater() || !GET_PLAYER(getOwnerINLINE()).AI_isPlotCitySite(plot()) || !pSettlerUnit->canFound(plot()))
	{
		return false;
	}

	if (!pSettlerUnit->canMove() || !pSettlerUnit->found())
	{
		getGroup()->pushMission(MISSION_SKIP);
	}

	return true;
}


// --- CvGameTextMgr

// The help of the button that founds a city: an island rises, or the trait forbids the city
void CvGameTextMgr::setFoundHelp(CvWStringBuffer& szBuffer, PlayerTypes ePlayer, const CvPlot* pPlot)
{
	const CvPlayer& kPlayer = GET_PLAYER(ePlayer);

	if (kPlayer.isInlandCityForbidden(pPlot))
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_ACTION_CANNOT_FOUND_INLAND"));
	}
	else if (kPlayer.isOceanCityPlot(pPlot) && kPlayer.canFound(pPlot->getX_INLINE(), pPlot->getY_INLINE()))
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_ACTION_FOUND_ISLAND"));
	}
}
