// CvRegions.cpp (added by Trait Workshop)
//
// The regions of the map: the land and the shallow water joined to each other (CvMap::calculateRegions), the regions
// where no player started (CvPlot::isNewWorld), the plots in another region than the home of a player or far from it
// (CvPlot::isOverseas, isDistant), the map layer of the regions, and ExplorationRewards of the traits, which count the
// plots a player explores (CvPlayer::onPlotExplored, doExplorationRewards).

#include "CvGameCoreDLL.h"
#include <algorithm>
#include "CvMap.h"
#include "CvCity.h"
#include "CvPlotGroup.h"
#include "CvGlobals.h"
#include "CvGameAI.h"
#include "CvPlayerAI.h"
#include "CvRandom.h"
#include "CvGameCoreUtils.h"
#include "CvFractal.h"
#include "CvPlot.h"
#include "CvMapGenerator.h"
#include "FAStarNode.h"
#include "CvInitCore.h"
#include "CvInfos.h"
#include "FProfiler.h"
#include "CyArgsList.h"
#include "CvDLLEngineIFaceBase.h"
#include "CvDLLInterfaceIFaceBase.h"
#include "CvDLLIniParserIFaceBase.h"
#include "CvDLLFAStarIFaceBase.h"
#include "CvDLLPythonIFaceBase.h"
#include "CvUnit.h"
#include "CvArea.h"
#include "CvDLLSymbolIFaceBase.h"
#include "CvDLLEntityIFaceBase.h"
#include "CvDLLPlotBuilderIFaceBase.h"
#include "CvDLLFlagEntityIFaceBase.h"
#include "CvTeamAI.h"
#include "CvArtFileMgr.h"
#include "CvEventReporter.h"
#include "CvPlayer.h"
#include "CvDiploParameters.h"
#include "CvPopupInfo.h"
#include "CvGameTextMgr.h"
#include "CyCity.h"
#include "CyPlot.h"
#include "CyUnit.h"
#include "CyPlayer.h"

// Regions (added by Trait Workshop). A region is land joined with the shallow water around it (coast and lakes), bounded by deep
// water (ocean, DEEP_WATER_TERRAIN) and impassable water (ice). The early ships cannot enter the ocean, so a region the
// player does not start in is a place the player cannot reach before the ocean-going ships. Islands joined by shallow
// water are one region. A region with fewer land plots than REGION_MIN_LAND_PLOTS joins the nearest large region (the
// fewest steps from its plots; on a tie the larger region, then the region found first). A region is New World when no
// player (other than the barbarians) has a starting plot in it.
// Computed once at the start of the game (CvGame::setInitialItems, after the starting plots are normalized) and saved,
// so later changes of the terrain do not move the regions. Saves made before Trait Workshop computed them are done on first use.
static bool isRegionPlot(const CvPlot* pPlot)
{
	if (!pPlot->isWater())
	{
		return true;
	}

	if (pPlot->getTerrainType() == ((TerrainTypes)(GC.getDefineINT("DEEP_WATER_TERRAIN"))))
	{
		return false;
	}

	if (pPlot->getTerrainType() != NO_TERRAIN && GC.getTerrainInfo(pPlot->getTerrainType()).isImpassable())
	{
		return false;
	}

	if (pPlot->getFeatureType() != NO_FEATURE && GC.getFeatureInfo(pPlot->getFeatureType()).isImpassable())
	{
		return false;
	}

	return true;
}

void CvMap::calculateRegions()
{
	PROFILE_FUNC();

	CvPlot* pPlot;
	CvPlot* pAdjacentPlot;
	int iNumPlots = numPlotsINLINE();
	int iNumRawRegions = 0;
	int iMinLandPlots = GC.getDefineINT("REGION_MIN_LAND_PLOTS");
	bool bAnyLarge = false;
	int iAdjacent;
	int iRegion;
	int iBest;
	int iBestDistance;
	int iI;
	int iJ;
	size_t iHead;

	if (iNumPlots <= 0)
	{
		return;
	}

	// The regions before joining the small ones, numbered in the order of their first plot
	std::vector<int> aiRawRegion(iNumPlots, -1);
	std::vector<int> aiRawLandPlots;
	std::vector<int> aiQueue;
	aiQueue.reserve(iNumPlots);

	for (iI = 0; iI < iNumPlots; iI++)
	{
		if (aiRawRegion[iI] != -1 || !isRegionPlot(plotByIndexINLINE(iI)))
		{
			continue;
		}

		aiRawRegion[iI] = iNumRawRegions;
		aiRawLandPlots.push_back(0);
		aiQueue.clear();
		aiQueue.push_back(iI);

		for (iHead = 0; iHead < aiQueue.size(); iHead++)
		{
			pPlot = plotByIndexINLINE(aiQueue[iHead]);
			if (!pPlot->isWater())
			{
				aiRawLandPlots[iNumRawRegions]++;
			}

			for (iJ = 0; iJ < NUM_DIRECTION_TYPES; iJ++)
			{
				pAdjacentPlot = plotDirection(pPlot->getX_INLINE(), pPlot->getY_INLINE(), ((DirectionTypes)iJ));
				if (pAdjacentPlot != NULL)
				{
					iAdjacent = plotNumINLINE(pAdjacentPlot->getX_INLINE(), pAdjacentPlot->getY_INLINE());
					if (aiRawRegion[iAdjacent] == -1 && isRegionPlot(pAdjacentPlot))
					{
						aiRawRegion[iAdjacent] = iNumRawRegions;
						aiQueue.push_back(iAdjacent);
					}
				}
			}
		}

		iNumRawRegions++;
	}

	// The large region each region joins (itself for the large ones)
	std::vector<int> aiTarget(iNumRawRegions);
	for (iI = 0; iI < iNumRawRegions; iI++)
	{
		aiTarget[iI] = iI;
		if (aiRawLandPlots[iI] >= iMinLandPlots)
		{
			bAnyLarge = true;
		}
	}

	if (bAnyLarge)
	{
		// Breadth-first search from all plots of the large regions over all plots. A plot reached in the same step from
		// two large regions belongs to the larger one (the queue keeps the steps in order, so a plot is settled before it
		// is expanded).
		std::vector<int> aiOwner(iNumPlots, -1);
		std::vector<int> aiDistance(iNumPlots, -1);
		aiQueue.clear();

		for (iI = 0; iI < iNumPlots; iI++)
		{
			iRegion = aiRawRegion[iI];
			if (iRegion != -1 && aiRawLandPlots[iRegion] >= iMinLandPlots)
			{
				aiOwner[iI] = iRegion;
				aiDistance[iI] = 0;
				aiQueue.push_back(iI);
			}
		}

		for (iHead = 0; iHead < aiQueue.size(); iHead++)
		{
			pPlot = plotByIndexINLINE(aiQueue[iHead]);
			iRegion = aiOwner[aiQueue[iHead]];

			for (iJ = 0; iJ < NUM_DIRECTION_TYPES; iJ++)
			{
				pAdjacentPlot = plotDirection(pPlot->getX_INLINE(), pPlot->getY_INLINE(), ((DirectionTypes)iJ));
				if (pAdjacentPlot != NULL)
				{
					iAdjacent = plotNumINLINE(pAdjacentPlot->getX_INLINE(), pAdjacentPlot->getY_INLINE());
					if (aiDistance[iAdjacent] == -1)
					{
						aiDistance[iAdjacent] = aiDistance[aiQueue[iHead]] + 1;
						aiOwner[iAdjacent] = iRegion;
						aiQueue.push_back(iAdjacent);
					}
					else if (aiDistance[iAdjacent] == aiDistance[aiQueue[iHead]] + 1 && aiOwner[iAdjacent] != iRegion)
					{
						if (aiRawLandPlots[iRegion] > aiRawLandPlots[aiOwner[iAdjacent]] ||
							(aiRawLandPlots[iRegion] == aiRawLandPlots[aiOwner[iAdjacent]] && iRegion < aiOwner[iAdjacent]))
						{
							aiOwner[iAdjacent] = iRegion;
						}
					}
				}
			}
		}

		// Each small region joins the large region nearest to its plots
		std::vector<int> aiBest(iNumRawRegions, -1);
		std::vector<int> aiBestDistance(iNumRawRegions, -1);
		for (iI = 0; iI < iNumPlots; iI++)
		{
			iRegion = aiRawRegion[iI];
			if (iRegion == -1 || aiRawLandPlots[iRegion] >= iMinLandPlots || aiOwner[iI] == -1)
			{
				continue;
			}

			iBest = aiBest[iRegion];
			iBestDistance = aiBestDistance[iRegion];
			if (iBest == -1 || aiDistance[iI] < iBestDistance ||
				(aiDistance[iI] == iBestDistance && (aiRawLandPlots[aiOwner[iI]] > aiRawLandPlots[iBest] ||
				(aiRawLandPlots[aiOwner[iI]] == aiRawLandPlots[iBest] && aiOwner[iI] < iBest))))
			{
				aiBest[iRegion] = aiOwner[iI];
				aiBestDistance[iRegion] = aiDistance[iI];
			}
		}

		for (iI = 0; iI < iNumRawRegions; iI++)
		{
			if (aiBest[iI] != -1)
			{
				aiTarget[iI] = aiBest[iI];
			}
		}
	}

	// Number the final regions in the order of their first plot
	std::vector<int> aiFinal(iNumRawRegions, -1);
	int iNumRegions = 0;
	m_aiPlotRegion.assign(iNumPlots, -1);
	for (iI = 0; iI < iNumPlots; iI++)
	{
		if (aiRawRegion[iI] != -1)
		{
			iRegion = aiTarget[aiRawRegion[iI]];
			if (aiFinal[iRegion] == -1)
			{
				aiFinal[iRegion] = iNumRegions;
				iNumRegions++;
			}
			m_aiPlotRegion[iI] = aiFinal[iRegion];
		}
	}

	// New World: no player started in it
	m_abRegionNewWorld.assign(iNumRegions, true);
	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		CvPlayer& kPlayer = GET_PLAYER((PlayerTypes)iI);
		if (kPlayer.isAlive() && !kPlayer.isBarbarian())
		{
			pPlot = kPlayer.getStartingPlot();
			if (pPlot != NULL)
			{
				iRegion = m_aiPlotRegion[plotNumINLINE(pPlot->getX_INLINE(), pPlot->getY_INLINE())];
				if (iRegion != -1)
				{
					m_abRegionNewWorld[iRegion] = false;
				}
			}
		}
	}

	m_bRegionsCalculated = true;
}

// Saves made before Trait Workshop computed the regions compute them on first use (the map and the starting plots are saved, so
// every computer gets the same regions)
void CvMap::ensureRegions() const
{
	if (!m_bRegionsCalculated)
	{
		const_cast<CvMap*>(this)->calculateRegions();
	}
}

int CvMap::getNumRegions() const
{
	ensureRegions();
	return (int)m_abRegionNewWorld.size();
}

int CvMap::getPlotRegion(int iPlotIndex) const
{
	ensureRegions();
	if (iPlotIndex < 0 || iPlotIndex >= (int)m_aiPlotRegion.size())
	{
		return -1;
	}
	return m_aiPlotRegion[iPlotIndex];
}

bool CvMap::isRegionNewWorld(int iRegion) const
{
	ensureRegions();
	if (iRegion < 0 || iRegion >= (int)m_abRegionNewWorld.size())
	{
		return false;
	}
	return m_abRegionNewWorld[iRegion];
}

// Regions (added by Trait Workshop): see CvMap::calculateRegions. Deep water and impassable water are in no region (-1)
int CvPlot::getRegion() const
{
	return GC.getMapINLINE().getPlotRegion(GC.getMapINLINE().plotNumINLINE(getX_INLINE(), getY_INLINE()));
}

// In a region where no player started
bool CvPlot::isNewWorld() const
{
	int iRegion = getRegion();

	return (iRegion != -1 && GC.getMapINLINE().isRegionNewWorld(iRegion));
}

// In another region than the home of the player (the region of the capital, or of the starting plot before the first city)
bool CvPlot::isOverseas(PlayerTypes ePlayer) const
{
	CvPlot* pHomePlot;
	int iRegion;

	if (ePlayer == NO_PLAYER)
	{
		return false;
	}

	pHomePlot = GET_PLAYER(ePlayer).getHomePlot();
	if (pHomePlot == NULL)
	{
		return false;
	}

	iRegion = getRegion();

	return (iRegion != -1 && pHomePlot->getRegion() != -1 && iRegion != pHomePlot->getRegion());
}

// At least REGION_DISTANT_PERCENT of the largest distance of the map from the capital (or the starting plot before the
// first city). Any plot, also deep water; it does not use the regions
bool CvPlot::isDistant(PlayerTypes ePlayer) const
{
	CvPlot* pHomePlot;

	if (ePlayer == NO_PLAYER)
	{
		return false;
	}

	pHomePlot = GET_PLAYER(ePlayer).getHomePlot();
	if (pHomePlot == NULL)
	{
		return false;
	}

	return (plotDistance(pHomePlot->getX_INLINE(), pHomePlot->getY_INLINE(), getX_INLINE(), getY_INLINE()) * 100 >= GC.getMapINLINE().maxPlotDistance() * GC.getDefineINT("REGION_DISTANT_PERCENT"));
}

// A color for each region (added by Trait Workshop): the hue goes round by the golden ratio, so close numbers get far hues
static NiColorA getRegionLayerColor(int iRegion)
{
	float fHue = iRegion * 0.618034f;
	fHue = (fHue - (int)fHue) * 6.0f;
	int iSector = (int)fHue;
	float fPart = fHue - iSector;
	float fValue = 0.95f;
	float fSaturation = 0.75f;
	float fLow = fValue * (1.0f - fSaturation);
	float fDown = fValue * (1.0f - fSaturation * fPart);
	float fUp = fValue * (1.0f - fSaturation * (1.0f - fPart));

	switch (iSector)
	{
	case 0: return NiColorA(fValue, fUp, fLow, 0.8f);
	case 1: return NiColorA(fDown, fValue, fLow, 0.8f);
	case 2: return NiColorA(fLow, fValue, fUp, 0.8f);
	case 3: return NiColorA(fLow, fDown, fValue, 0.8f);
	case 4: return NiColorA(fUp, fLow, fValue, 0.8f);
	default: return NiColorA(fValue, fLow, fDown, 0.8f);
	}
}

// The globe layer of the regions (added by Trait Workshop). Only the plots the player has seen, so it does not show the shape
// of unexplored lands. Display only: no game state and no game random numbers
void CvPlayer::getRegionLayerColors(GlobeLayerRegionOptionTypes eOption, std::vector<NiColorA>& aColors, std::vector<CvPlotIndicatorData>& aIndicators) const
{
	CvPlot* pLoopPlot;
	CvPlot* pHomePlot = getHomePlot();
	int iHomeRegion = ((pHomePlot != NULL) ? pHomePlot->getRegion() : -1);
	int iRegion;
	int iI;

	aColors.resize(GC.getMapINLINE().numPlotsINLINE(), NiColorA(0, 0, 0, 0));
	aIndicators.clear();

	for (iI = 0; iI < GC.getMapINLINE().numPlotsINLINE(); iI++)
	{
		pLoopPlot = GC.getMapINLINE().plotByIndexINLINE(iI);
		if (!pLoopPlot->isRevealed(getTeam(), true))
		{
			continue;
		}

		iRegion = pLoopPlot->getRegion();

		switch (eOption)
		{
		case SHOW_REGIONS:
			if (iRegion != -1)
			{
				aColors[iI] = getRegionLayerColor(iRegion);
			}
			break;
		case SHOW_NEW_WORLD:
			if (iRegion != -1)
			{
				aColors[iI] = (GC.getMapINLINE().isRegionNewWorld(iRegion) ? NiColorA(0.2f, 0.85f, 0.3f, 0.8f) : NiColorA(0.85f, 0.6f, 0.25f, 0.8f));
			}
			break;
		case SHOW_OVERSEAS:
			if (iRegion != -1 && iHomeRegion != -1)
			{
				aColors[iI] = ((iRegion == iHomeRegion) ? NiColorA(0.25f, 0.45f, 1.0f, 0.8f) : NiColorA(1.0f, 0.3f, 0.25f, 0.8f));
			}
			break;
		case SHOW_DISTANT:
			if (pLoopPlot->isDistant(getID()))
			{
				aColors[iI] = NiColorA(1.0f, 0.85f, 0.1f, 0.8f);
			}
			break;
		default:
			break;
		}
	}
}

// ExplorationRewards of the traits (added by Trait Workshop): the kind of a plot for this player. Land is home (the region of the
// capital, CvPlot::isOverseas), else overseas in the New World or not (CvPlot::isNewWorld). Home goes first, so the land of
// a capital in the New World is home
ExplorePlotTypes CvPlayer::getExplorePlotType(const CvPlot* pPlot) const
{
	if (pPlot == NULL)
	{
		return NO_EXPLORE_PLOT;
	}

	if (pPlot->isWater())
	{
		return EXPLORE_PLOT_WATER;
	}

	if (!pPlot->isOverseas(getID()))
	{
		// bOverseasByLandmass of the traits: another island of the home region counts as overseas land of the old world
		const CvPlot* pHomePlot = getHomePlot();
		if (pHomePlot != NULL && !pHomePlot->isWater() && pHomePlot->getArea() != pPlot->getArea() && hasTraitFlag(&CvTraitInfo::isOverseasByLandmass))
		{
			return EXPLORE_PLOT_OVERSEAS_OLD_WORLD;
		}

		return EXPLORE_PLOT_HOME;
	}

	return (pPlot->isNewWorld() ? EXPLORE_PLOT_OVERSEAS_NEW_WORLD : EXPLORE_PLOT_OVERSEAS_OLD_WORLD);
}

int CvPlayer::getExploredPlotCount(ExplorePlotTypes eExplorePlot) const
{
	return (eExplorePlot >= 0 && eExplorePlot < NUM_EXPLORE_PLOT_TYPES) ? m_aiExploredPlotCount[eExplorePlot] : 0;
}

// A plot was revealed to the team of this player for the first time (CvPlot::setRevealed decides which reveals count). The
// kind is decided now, so moving the capital later in the turn does not change it. Every player counts, so a trait gained
// later in the turn gets the plots of the whole turn
void CvPlayer::onPlotExplored(const CvPlot* pPlot)
{
	ExplorePlotTypes eExplorePlot;

	// Not during the advanced start (the visibility bought there can be sold back)
	if (!isAlive() || getAdvancedStartPoints() >= 0)
	{
		return;
	}

	eExplorePlot = getExplorePlotType(pPlot);
	if (eExplorePlot != NO_EXPLORE_PLOT)
	{
		m_aiExploredPlotCount[eExplorePlot]++;
	}
}

// ExplorationRewards of the traits (added by Trait Workshop): at the end of the turn of this player (the start of doTurn), each
// plot revealed during the turn gives the sum of iPercent of its kind and the commerce in 1/100. What is less than 1 is
// carried to the next turn. Gold to the treasury, research to the current research (to the overflow without one), culture
// to the capital (carried whole until there is one), espionage divided among the teams by the espionage weights (before the
// first contact see receiveEspionage). Then the counts start again from 0
void CvPlayer::doExplorationRewards()
{
	CvWString szRewards;
	CvWString szTemp;
	CvCity* pCapital = getCapitalCity();
	bool bNoEspionage = GC.getGameINLINE().isOption(GAMEOPTION_NO_ESPIONAGE);
	int aiReward[NUM_COMMERCE_TYPES];
	int iPercent;
	int iTotal;
	int iReward;
	int iI;
	int iJ;

	for (iJ = 0; iJ < NUM_COMMERCE_TYPES; iJ++)
	{
		aiReward[iJ] = 0;
	}

	for (iI = 0; iI < NUM_EXPLORE_PLOT_TYPES; iI++)
	{
		for (iJ = 0; iJ < NUM_COMMERCE_TYPES; iJ++)
		{
			iPercent = sumTraitValues(&CvTraitInfo::getExplorationRewardPercentFor, iI, iJ);
			if (iPercent <= 0)
			{
				continue;
			}

			iTotal = m_aiExploredPlotCount[iI] * iPercent + m_aiExplorationRemainder[iI * NUM_COMMERCE_TYPES + iJ];
			// Without espionage it is culture, as the commerce of BtS (CvPlayer::getCommerceRate)
			iReward = ((bNoEspionage && iJ == COMMERCE_ESPIONAGE) ? COMMERCE_CULTURE : iJ);
			if (iReward == COMMERCE_CULTURE && pCapital == NULL)
			{
				m_aiExplorationRemainder[iI * NUM_COMMERCE_TYPES + iJ] = iTotal;
				continue;
			}
			aiReward[iReward] += iTotal / 100;
			m_aiExplorationRemainder[iI * NUM_COMMERCE_TYPES + iJ] = iTotal % 100;
		}
	}

	for (iI = 0; iI < NUM_EXPLORE_PLOT_TYPES; iI++)
	{
		m_aiExploredPlotCount[iI] = 0;
	}

	if (aiReward[COMMERCE_GOLD] > 0)
	{
		changeGold(aiReward[COMMERCE_GOLD]);
	}

	if (aiReward[COMMERCE_RESEARCH] > 0)
	{
		receiveResearch(aiReward[COMMERCE_RESEARCH]);
	}

	if (aiReward[COMMERCE_CULTURE] > 0)
	{
		pCapital->changeCulture(getID(), aiReward[COMMERCE_CULTURE], true, true);
	}

	if (aiReward[COMMERCE_ESPIONAGE] > 0 && !receiveEspionage(aiReward[COMMERCE_ESPIONAGE]))
	{
		aiReward[COMMERCE_ESPIONAGE] = 0;	// lost: not in the message
	}

	// One message for the turn
	if (isHuman())
	{
		for (iJ = 0; iJ < NUM_COMMERCE_TYPES; iJ++)
		{
			if (aiReward[iJ] > 0)
			{
				szTemp.Format(L"%s+%d%c", (szRewards.empty() ? L"" : L", "), aiReward[iJ], GC.getCommerceInfo((CommerceTypes)iJ).getChar());
				szRewards += szTemp;
			}
		}

		if (!szRewards.empty())
		{
			szTemp = gDLL->getText("TXT_KEY_MISC_EXPLORATION_REWARD", szRewards.GetCString());
			// Before the first city the screen shows neither the research nor the overflow: say how much is kept
			if (aiReward[COMMERCE_RESEARCH] > 0 && !isFoundedFirstCity() && getOverflowResearch() > 0)
			{
				szTemp += gDLL->getText("TXT_KEY_MISC_EXPLORATION_REWARD_KEPT", getOverflowResearch());
			}
			gDLL->getInterfaceIFace()->addMessage(getID(), false, GC.getEVENT_MESSAGE_TIME(), szTemp, NULL, MESSAGE_TYPE_MINOR_EVENT);
		}
	}
}
