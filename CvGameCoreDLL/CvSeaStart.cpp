// CvSeaStart.cpp (added by Trait Workshop)
//
// StartBias/SeaStart of the traits: the player starts on a ship at sea (CvPlayer::findSeaStartingPlot,
// loadSeaStartUnits), and the AI looks for land to settle (CvUnitAI::AI_seaStartExplore). The start bias, which
// CvPlayer::findStartingPlot uses, is in CvStartBias.cpp.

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
#include "CvUnitAI.h"
#include "FAStarNode.h"

// SeaStart of the traits (added by Trait Workshop): the player starts at sea. Not with Advanced Start, nor in a scenario that
// places the players (its starting plots are kept).
bool CvPlayer::isSeaStart() const
{
	if (getLeaderType() == NO_LEADER || isBarbarian())
	{
		return false;
	}

	if (GC.getGameINLINE().isOption(GAMEOPTION_ADVANCED_START))
	{
		return false;
	}

	if (GC.getInitCore().getWBMapScript() && !GC.getInitCore().getWBMapNoPlayers())
	{
		return false;
	}

	return hasTraitFlag(&CvTraitInfo::isSeaStart);
}

// The ship of SeaStart: the unit of ShipUnitClass of the first trait with SeaStart, for the civilization of the player.
// NO_UNIT for NONE, a class the civilization does not have, or a unit that is not a ship (the units stay on the water).
UnitTypes CvPlayer::getSeaStartShip() const
{
	UnitTypes eShip;
	TraitTypes eTrait = findTraitWithFlag(&CvTraitInfo::isSeaStart);

	if (eTrait == NO_TRAIT || GC.getTraitInfo(eTrait).getSeaStartUnitClass() == NO_UNITCLASS)
	{
		return NO_UNIT;
	}

	eShip = (UnitTypes)getCivilizationUnit(GC.getTraitInfo(eTrait).getSeaStartUnitClass());
	if (eShip == NO_UNIT || GC.getUnitInfo(eShip).getDomainType() != DOMAIN_SEA)
	{
		return NO_UNIT;
	}

	return eShip;
}

// A plot of the terrain where SeaStart may put the player: water of an ocean (not a lake), passable (no ice), that the ship
// can enter, without units, and not the starting plot of another player
static bool isSeaStartPlotValid(const CvPlot* pPlot, TerrainTypes eTerrain, UnitTypes eShip, PlayerTypes ePlayer)
{
	int iI;

	if (!pPlot->isWater() || pPlot->getTerrainType() != eTerrain || pPlot->isImpassable() || pPlot->isUnit())
	{
		return false;
	}

	if (pPlot->area()->getNumTiles() < GC.getMIN_WATER_SIZE_FOR_OCEAN())
	{
		return false;
	}

	if (eShip != NO_UNIT)
	{
		if (GC.getUnitInfo(eShip).getTerrainImpassable(eTerrain))
		{
			return false;
		}
		if (pPlot->getFeatureType() != NO_FEATURE && GC.getUnitInfo(eShip).getFeatureImpassable(pPlot->getFeatureType()))
		{
			return false;
		}
	}

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		if (iI != ePlayer && GET_PLAYER((PlayerTypes)iI).isAlive() && GET_PLAYER((PlayerTypes)iI).getStartingPlot() == pPlot)
		{
			return false;
		}
	}

	return true;
}

// The plot where SeaStart puts the player: a random plot of ocean (DEEP_WATER_TERRAIN), or of coast (SHALLOW_WATER_TERRAIN)
// when no ocean plot is valid. First iMinLandDistance to iMaxLandDistance plots from land (coast: from 1) and as far from the
// other starting plots as the land starts are from each other (startingPlotRange), then 1 to 3 plots more than
// iMaxLandDistance and half that distance, then anywhere. NULL without a valid plot (the player starts on land).
CvPlot* CvPlayer::findSeaStartingPlot() const
{
	std::vector<int> aiLandDistance;
	std::vector<int> aiQueue;
	TerrainTypes aeTerrain[2];
	TraitTypes eTrait;
	UnitTypes eShip;
	CvPlot* pLoopPlot;
	CvPlot* pAdjacentPlot;
	CvPlot* pBestPlot;
	int iNumPlots;
	int iHead;
	int iTraitMinLand;
	int iTraitMaxLand;
	int iMinLand;
	int iMaxLand;
	int iMinStart;
	int iStartRange;
	int iValue;
	int iBestValue;
	int iPass;
	int iRelax;
	int iI, iJ, iK;

	eTrait = findTraitWithFlag(&CvTraitInfo::isSeaStart);
	if (eTrait == NO_TRAIT)
	{
		return NULL;
	}
	iTraitMaxLand = std::max(1, GC.getTraitInfo(eTrait).getSeaStartMaxLandDistance());
	iTraitMinLand = std::min(iTraitMaxLand, std::max(1, GC.getTraitInfo(eTrait).getSeaStartMinLandDistance()));

	aeTerrain[0] = (TerrainTypes)GC.getDefineINT("DEEP_WATER_TERRAIN");
	aeTerrain[1] = (TerrainTypes)GC.getDefineINT("SHALLOW_WATER_TERRAIN");
	eShip = getSeaStartShip();
	iNumPlots = GC.getMapINLINE().numPlotsINLINE();

	// The distance of each plot to the nearest land plot (as plotDistance: the adjacent plots, wrapping as the map)
	aiLandDistance.assign(iNumPlots, -1);
	for (iI = 0; iI < iNumPlots; iI++)
	{
		if (!GC.getMapINLINE().plotByIndexINLINE(iI)->isWater())
		{
			aiLandDistance[iI] = 0;
			aiQueue.push_back(iI);
		}
	}
	for (iHead = 0; iHead < (int)aiQueue.size(); iHead++)
	{
		pLoopPlot = GC.getMapINLINE().plotByIndexINLINE(aiQueue[iHead]);
		for (iJ = 0; iJ < NUM_DIRECTION_TYPES; iJ++)
		{
			pAdjacentPlot = plotDirection(pLoopPlot->getX_INLINE(), pLoopPlot->getY_INLINE(), (DirectionTypes)iJ);
			if (pAdjacentPlot != NULL)
			{
				iK = GC.getMapINLINE().plotNumINLINE(pAdjacentPlot->getX_INLINE(), pAdjacentPlot->getY_INLINE());
				if (aiLandDistance[iK] == -1)
				{
					aiLandDistance[iK] = aiLandDistance[aiQueue[iHead]] + 1;
					aiQueue.push_back(iK);
				}
			}
		}
	}

	iStartRange = startingPlotRange();

	for (iPass = 0; iPass < 2; iPass++)
	{
		if (aeTerrain[iPass] == NO_TERRAIN)
		{
			continue;
		}

		for (iRelax = 0; iRelax < 3; iRelax++)
		{
			if (iRelax == 0)
			{
				iMinLand = ((iPass == 0) ? iTraitMinLand : 1);
				iMaxLand = iTraitMaxLand;
				iMinStart = iStartRange;
			}
			else if (iRelax == 1)
			{
				iMinLand = 1;
				iMaxLand = iTraitMaxLand + 3;
				iMinStart = iStartRange / 2;
			}
			else
			{
				iMinLand = -1;
				iMaxLand = MAX_INT;
				iMinStart = 0;
			}

			pBestPlot = NULL;
			iBestValue = 0;

			for (iI = 0; iI < iNumPlots; iI++)
			{
				pLoopPlot = GC.getMapINLINE().plotByIndexINLINE(iI);

				if (!isSeaStartPlotValid(pLoopPlot, aeTerrain[iPass], eShip, getID()))
				{
					continue;
				}

				// -1: no land on the map
				if (iRelax < 2 && (aiLandDistance[iI] < iMinLand || aiLandDistance[iI] > iMaxLand))
				{
					continue;
				}

				if (iMinStart > 0)
				{
					bool bTooClose = false;
					for (iJ = 0; iJ < MAX_CIV_PLAYERS; iJ++)
					{
						CvPlot* pOtherStart = GET_PLAYER((PlayerTypes)iJ).getStartingPlot();
						if (iJ != getID() && GET_PLAYER((PlayerTypes)iJ).isAlive() && pOtherStart != NULL)
						{
							if (plotDistance(pLoopPlot->getX_INLINE(), pLoopPlot->getY_INLINE(), pOtherStart->getX_INLINE(), pOtherStart->getY_INLINE()) < iMinStart)
							{
								bTooClose = true;
								break;
							}
						}
					}
					if (bTooClose)
					{
						continue;
					}
				}

				iValue = 1 + GC.getGameINLINE().getSorenRandNum(1000, "Sea Starting Plot");
				if (iValue > iBestValue)
				{
					iBestValue = iValue;
					pBestPlot = pLoopPlot;
				}
			}

			if (pBestPlot != NULL)
			{
				return pBestPlot;
			}
		}
	}

	return NULL;
}

// SeaStart: moves the starting plot to the sea (CvGame::setInitialItems, after the land starting plots are assigned and
// normalized). It stays on land without a valid plot.
void CvPlayer::moveStartingPlotToSea()
{
	CvPlot* pSeaPlot;

	if (!isSeaStart() || getStartingPlot() == NULL)
	{
		return;
	}

	pSeaPlot = findSeaStartingPlot();
	if (pSeaPlot != NULL)
	{
		setStartingPlot(pSeaPlot, true);
	}
}

// SeaStart: puts the land units on the water starting plot into ships of ShipUnitClass, as many ships as they need (the
// extra units of the AI included). The units a ship cannot carry (cargo, special cargo) stay on the water, as placed with
// the World Builder (CvPlot::verifyUnitValidPlot moves them to land when it checks the plot). With units it cannot carry
// only, one ship.
void CvPlayer::loadSeaStartUnits()
{
	std::vector<CvUnit*> apLandUnits;
	std::vector<CvUnit*> apShips;
	CLLNode<IDInfo>* pUnitNode;
	CvUnit* pLoopUnit;
	CvUnit* pShip;
	CvPlot* pPlot;
	UnitTypes eShip;
	UnitAITypes eShipAI;
	bool bCanCarry;
	int iI, iJ;

	pPlot = getStartingPlot();
	if (pPlot == NULL || !pPlot->isWater() || !isSeaStart())
	{
		return;
	}

	eShip = getSeaStartShip();
	if (eShip == NO_UNIT)
	{
		return;
	}
	CvUnitInfo& kShip = GC.getUnitInfo(eShip);

	pUnitNode = pPlot->headUnitNode();
	while (pUnitNode != NULL)
	{
		pLoopUnit = ::getUnit(pUnitNode->m_data);
		pUnitNode = pPlot->nextUnitNode(pUnitNode);
		if (pLoopUnit != NULL && pLoopUnit->getOwnerINLINE() == getID() && pLoopUnit->getDomainType() == DOMAIN_LAND && !pLoopUnit->isCargo())
		{
			apLandUnits.push_back(pLoopUnit);
		}
	}

	// The ships carry the settlers (UNITAI_SETTLER_SEA) when they can carry anything
	eShipAI = NO_UNITAI;
	if (kShip.getCargoSpace() > 0 && (kShip.getDomainCargo() == NO_DOMAIN || kShip.getDomainCargo() == DOMAIN_LAND))
	{
		eShipAI = UNITAI_SETTLER_SEA;
	}

	for (iI = 0; iI < (int)apLandUnits.size(); iI++)
	{
		pLoopUnit = apLandUnits[iI];

		bCanCarry = (kShip.getCargoSpace() > 0);
		bCanCarry = bCanCarry && (kShip.getSpecialCargo() == NO_SPECIALUNIT || kShip.getSpecialCargo() == pLoopUnit->getSpecialUnitType());
		bCanCarry = bCanCarry && (kShip.getDomainCargo() == NO_DOMAIN || kShip.getDomainCargo() == pLoopUnit->getDomainType());
		if (!bCanCarry)
		{
			continue;
		}

		pShip = NULL;
		for (iJ = 0; iJ < (int)apShips.size(); iJ++)
		{
			if (apShips[iJ]->cargoSpaceAvailable(pLoopUnit->getSpecialUnitType(), pLoopUnit->getDomainType()) > 0)
			{
				pShip = apShips[iJ];
				break;
			}
		}

		if (pShip == NULL)
		{
			pShip = initUnit(eShip, pPlot->getX_INLINE(), pPlot->getY_INLINE(), eShipAI);
			if (pShip == NULL)
			{
				break;
			}
			apShips.push_back(pShip);
			// A new ship that cannot carry what its info says (changed by a promotion): no more ships
			if (pShip->cargoSpaceAvailable(pLoopUnit->getSpecialUnitType(), pLoopUnit->getDomainType()) <= 0)
			{
				break;
			}
		}

		pLoopUnit->setTransportUnit(pShip);
	}

	if (apShips.empty())
	{
		initUnit(eShip, pPlot->getX_INLINE(), pPlot->getY_INLINE(), eShipAI);
	}
}

// SeaStart of the traits (added by Trait Workshop): a ship with a settler before the first city that knows no city site moves for
// one turn toward the water plot next to the most unrevealed plots (and to revealed land), nearer plots first. One turn
// only, so that it looks again for a city site each turn (AI_explore pushes a mission of many turns). Falls back to
// AI_explore.
bool CvUnitAI::AI_seaStartExplore()
{
	PROFILE_FUNC();

	CvPlot* pLoopPlot;
	CvPlot* pAdjacentPlot;
	CvPlot* pBestPlot;
	CvPlot* pBestTargetPlot;
	int iRange;
	int iUnrevealed;
	int iLand;
	int iBaseValue;
	int iValue;
	int iBestValue;
	int iPathTurns;
	int iDX, iDY, iJ;

	iRange = 10;
	iBestValue = 0;
	pBestPlot = NULL;
	pBestTargetPlot = NULL;

	for (iDX = -iRange; iDX <= iRange; iDX++)
	{
		for (iDY = -iRange; iDY <= iRange; iDY++)
		{
			pLoopPlot = plotXY(getX_INLINE(), getY_INLINE(), iDX, iDY);
			if (pLoopPlot == NULL || atPlot(pLoopPlot) || !pLoopPlot->isWater() || !AI_plotValid(pLoopPlot))
			{
				continue;
			}

			iUnrevealed = (pLoopPlot->isRevealed(getTeam(), false) ? 0 : 1);
			iLand = 0;
			for (iJ = 0; iJ < NUM_DIRECTION_TYPES; iJ++)
			{
				pAdjacentPlot = plotDirection(pLoopPlot->getX_INLINE(), pLoopPlot->getY_INLINE(), (DirectionTypes)iJ);
				if (pAdjacentPlot != NULL)
				{
					if (!pAdjacentPlot->isRevealed(getTeam(), false))
					{
						iUnrevealed++;
					}
					else if (!pAdjacentPlot->isWater())
					{
						iLand++;
					}
				}
			}

			if (iUnrevealed == 0)
			{
				continue;
			}

			iBaseValue = (1000 * iUnrevealed) + (2000 * std::min(iLand, 1)) + GC.getGameINLINE().getSorenRandNum(100, "AI Sea Start Explore");
			// The best value it could have (a path of 0 turns): skip the path when it cannot be better
			if ((iBaseValue * 100) <= iBestValue)
			{
				continue;
			}

			if (!pLoopPlot->isVisibleEnemyUnit(this) && generatePath(pLoopPlot, MOVE_NO_ENEMY_TERRITORY, true, &iPathTurns))
			{
				iValue = (iBaseValue * 100) / (1 + iPathTurns);
				if (iValue > iBestValue)
				{
					iBestValue = iValue;
					pBestPlot = getPathEndTurnPlot();
					pBestTargetPlot = pLoopPlot;
				}
			}
		}
	}

	if (pBestPlot != NULL && pBestTargetPlot != NULL && !atPlot(pBestPlot))
	{
		getGroup()->pushMission(MISSION_MOVE_TO, pBestPlot->getX_INLINE(), pBestPlot->getY_INLINE(), MOVE_NO_ENEMY_TERRITORY, false, false, MISSIONAI_EXPLORE, pBestTargetPlot);
		return true;
	}

	return AI_explore();
}

// SeaStart of the traits (added by Trait Workshop): a player still at sea before its first city
bool CvGame::isTeamStillAtSea(TeamTypes eTeam) const
{
	for (int iL = 0; iL < MAX_CIV_PLAYERS; iL++)
	{
		CvPlayer& kSeaPlayer = GET_PLAYER((PlayerTypes)iL);
		if (kSeaPlayer.isAlive() && kSeaPlayer.getTeam() == eTeam && !kSeaPlayer.isFoundedFirstCity() && kSeaPlayer.isSeaStart())
		{
			return true;
		}
	}
	return false;
}
