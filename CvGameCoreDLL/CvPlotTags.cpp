// CvPlotTags.cpp (added by Trait Workshop)
//
// The other functions of CvPlot added by Trait Workshop, moved out of CvPlot.cpp: the improvements that transform, reach
// out (range, culture, sight) or change the yields of the plots beside them, the limits of the improvements, the routes
// of the features and the units, the shape of the plot (getShapeTerrain), the yields of the traits and the plot builder.
//
// At the end: the larger parts of the mod in movementCost, setImprovementType, setRevealed and doFeature, and
// CvMapGenerator::addUniqueImprovements; and the place of the yield icons on a map that is turned with the camera.

#include "CvGameCoreDLL.h"
#include "CvPlot.h"
#include "CvMapGenerator.h"
#include "CvCity.h"
#include "CvUnit.h"
#include "CvGlobals.h"
#include "CvArea.h"
#include "CvGameAI.h"
#include "CvDLLInterfaceIFaceBase.h"
#include "CvDLLSymbolIFaceBase.h"
#include "CvDLLEntityIFaceBase.h"
#include "CvDLLPlotBuilderIFaceBase.h"
#include "CvDLLEngineIFaceBase.h"
#include "CvDLLFlagEntityIFaceBase.h"
#include "CvMap.h"
#include "CvPlayerAI.h"
#include "CvTeamAI.h"
#include "CvGameCoreUtils.h"
#include "CvRandom.h"
#include "CvDLLFAStarIFaceBase.h"
#include "CvInfos.h"
#include "FProfiler.h"
#include "CvArtFileMgr.h"
#include "CyArgsList.h"
#include "CvDLLPythonIFaceBase.h"
#include "CvEventReporter.h"

// Transform of the improvements (added by Trait Workshop): the turns the citizens worked the plot since the improvement was built
int CvPlot::getTransformProgress() const
{
	return m_iTransformProgress;
}

// Transform of the improvements (added by Trait Workshop): turns of work left before the improvement transforms, -1 when it never does
int CvPlot::getTransformTurnsLeft() const
{
	int iTurns;

	if (getImprovementType() == NO_IMPROVEMENT)
	{
		return -1;
	}

	iTurns = GC.getGameINLINE().getImprovementTransformTurns(getImprovementType());
	if (iTurns <= 0)
	{
		return -1;
	}

	return std::max(0, iTurns - getTransformProgress());
}

// Transform of the improvements (added by Trait Workshop): pCity worked the plot this turn (CvCity::doTurn, not in disorder, as the
// improvement upgrades). The improvement transforms after Transform/iTurns such turns (game speed scaled)
void CvPlot::doImprovementTransform(CvCity* pCity)
{
	int iTurns;

	if (getImprovementType() == NO_IMPROVEMENT)
	{
		return;
	}

	iTurns = GC.getGameINLINE().getImprovementTransformTurns(getImprovementType());
	if (iTurns <= 0)
	{
		return;
	}

	m_iTransformProgress++;
	if (m_iTransformProgress >= iTurns)
	{
		transformImprovement(pCity);
	}
}

// Transform of the improvements (added by Trait Workshop): the citizens worked the improvement for Transform/iTurns turns. With
// bAbsorbBonus the bonus it provides goes from the map to pCity (CvCity::changeAbsorbedBonus). Then, one step each, the first
// pair of PlotChanges for the plot type, of TerrainChanges for the terrain and of FeatureChanges for the feature apply, in that
// order (a feature the new terrain cannot have goes before the feature pairs). Last, the improvement becomes NewImprovementType:
// NONE removes it, the improvement itself stays and counts again from 0. An improvement the changed plot cannot have goes. The
// owner gets a message when something changed.
void CvPlot::transformImprovement(CvCity* pCity)
{
	ImprovementTypes eImprovement = getImprovementType();
	ImprovementTypes eNewImprovement;
	BonusTypes eAbsorbedBonus = NO_BONUS;
	BonusTypes eBonus;
	PlotTypes eOldPlotType;
	TerrainTypes eOldTerrain;
	FeatureTypes eOldFeature;
	FeatureTypes eFeatureBefore;
	FeatureTypes eNewFeature;
	CvWString szBuffer;
	bool bLandChanged;
	int iI;

	if (eImprovement == NO_IMPROVEMENT)
	{
		return;
	}

	CvImprovementInfo& kImprovement = GC.getImprovementInfo(eImprovement);

	// The bonus the improvement provides, as updatePlotGroupBonus: revealed, not obsolete, the trade tech known
	if (kImprovement.isTransformAbsorbBonus() && pCity != NULL && isOwned())
	{
		eBonus = getNonObsoleteBonusType(getTeam());
		if (eBonus != NO_BONUS && kImprovement.isImprovementBonusTrade(eBonus))
		{
			TechTypes eTradeTech = (TechTypes)GC.getBonusInfo(eBonus).getTechCityTrade();
			if (eTradeTech == NO_TECH || GET_TEAM(getTeam()).isHasTech(eTradeTech))
			{
				eAbsorbedBonus = eBonus;
			}
		}
	}

	if (eAbsorbedBonus != NO_BONUS)
	{
		setBonusType(NO_BONUS);
		pCity->changeAbsorbedBonus(eAbsorbedBonus, 1);
	}

	eOldPlotType = getPlotType();
	eOldTerrain = getTerrainType();
	eOldFeature = getFeatureType();

	// PlotChanges (never to water or to a peak: no area to recalculate, no unit to move)
	for (iI = 0; iI < kImprovement.getNumTransformPlotChanges(); iI++)
	{
		if (kImprovement.getTransformPlotChangeFrom(iI) == eOldPlotType)
		{
			setPlotType((PlotTypes)kImprovement.getTransformPlotChangeTo(iI), true, true);
			break;
		}
	}

	// TerrainChanges (land terrains only)
	for (iI = 0; iI < kImprovement.getNumTransformTerrainChanges(); iI++)
	{
		if (kImprovement.getTransformTerrainChangeFrom(iI) == eOldTerrain)
		{
			setTerrainType((TerrainTypes)kImprovement.getTransformTerrainChangeTo(iI), true, true);
			break;
		}
	}

	// A feature the changed plot cannot have goes (jungle on plains, a flatland feature on hills)
	if (getFeatureType() != NO_FEATURE)
	{
		CvFeatureInfo& kFeature = GC.getFeatureInfo(getFeatureType());
		if (isPeak() || !kFeature.isTerrain(getTerrainType()) || (kFeature.isRequiresFlatlands() && isHills()))
		{
			setFeatureType(NO_FEATURE);
		}
	}

	// FeatureChanges: a new feature the plot cannot have does not appear, and the old one stays
	eFeatureBefore = getFeatureType();
	for (iI = 0; iI < kImprovement.getNumTransformFeatureChanges(); iI++)
	{
		if (kImprovement.getTransformFeatureChangeFrom(iI) == eFeatureBefore)
		{
			eNewFeature = (FeatureTypes)kImprovement.getTransformFeatureChangeTo(iI);
			setFeatureType(NO_FEATURE);
			if (eNewFeature != NO_FEATURE)
			{
				if (canHaveFeature(eNewFeature))
				{
					setFeatureType(eNewFeature);
				}
				else if (eFeatureBefore != NO_FEATURE)
				{
					setFeatureType(eFeatureBefore);
				}
			}
			break;
		}
	}

	bLandChanged = (getPlotType() != eOldPlotType || getTerrainType() != eOldTerrain || getFeatureType() != eOldFeature);

	// NewImprovementType, if the changed plot can have it (a lumbermill goes with the forest)
	eNewImprovement = (ImprovementTypes)kImprovement.getTransformImprovement();
	if (eNewImprovement != NO_IMPROVEMENT && !canHaveImprovement(eNewImprovement, getTeam()))
	{
		eNewImprovement = NO_IMPROVEMENT;
	}
	if (eNewImprovement == eImprovement && getImprovementType() == eImprovement)
	{
		// setImprovementType counts again only when the improvement changes
		m_iTransformProgress = 0;
	}
	else
	{
		setImprovementType(eNewImprovement);
	}

	if (isOwned())
	{
		if (eAbsorbedBonus != NO_BONUS)
		{
			szBuffer = gDLL->getText("TXT_KEY_MISC_IMPROVEMENT_TRANSFORM_ABSORB", pCity->getNameKey(), kImprovement.getTextKeyWide(), GC.getBonusInfo(eAbsorbedBonus).getTextKeyWide());
			gDLL->getInterfaceIFace()->addMessage(getOwnerINLINE(), false, GC.getEVENT_MESSAGE_TIME(), szBuffer, "AS2D_DISCOVERBONUS", MESSAGE_TYPE_MINOR_EVENT, GC.getBonusInfo(eAbsorbedBonus).getButton(), (ColorTypes)GC.getInfoTypeForString("COLOR_WHITE"), getX_INLINE(), getY_INLINE(), true, true);
		}
		else if (getImprovementType() != eImprovement || bLandChanged)
		{
			if (getImprovementType() == NO_IMPROVEMENT)
			{
				szBuffer = gDLL->getText("TXT_KEY_MISC_IMPROVEMENT_TRANSFORM_REMOVED", kImprovement.getTextKeyWide());
			}
			else if (getImprovementType() != eImprovement)
			{
				szBuffer = gDLL->getText("TXT_KEY_MISC_IMPROVEMENT_TRANSFORM_CHANGED", kImprovement.getTextKeyWide(), GC.getImprovementInfo(getImprovementType()).getTextKeyWide());
			}
			else
			{
				szBuffer = gDLL->getText("TXT_KEY_MISC_IMPROVEMENT_TRANSFORM_LAND", kImprovement.getTextKeyWide());
			}
			gDLL->getInterfaceIFace()->addMessage(getOwnerINLINE(), false, GC.getEVENT_MESSAGE_TIME(), szBuffer, NULL, MESSAGE_TYPE_MINOR_EVENT, kImprovement.getButton(), (ColorTypes)GC.getInfoTypeForString("COLOR_WHITE"), getX_INLINE(), getY_INLINE(), true, true);
		}
	}
}

// The largest iRange of the improvements with iHealRateChange or iRangeDefenseModifier, -1 when there are none (added by
// Trait Workshop). The infos do not change during a game, so it is computed once
static int getMaxImprovementRange()
{
	static int iMaxRange = -2;
	int iI;

	if (iMaxRange == -2 && GC.getNumImprovementInfos() > 0)
	{
		iMaxRange = -1;
		for (iI = 0; iI < GC.getNumImprovementInfos(); iI++)
		{
			if (GC.getImprovementInfo((ImprovementTypes)iI).getHealRateChange() != 0 || GC.getImprovementInfo((ImprovementTypes)iI).getRangeDefenseModifier() != 0)
			{
				iMaxRange = std::max(iMaxRange, std::max(0, GC.getImprovementInfo((ImprovementTypes)iI).getRange()));
			}
		}
	}

	return iMaxRange;
}

// bEnemyTerritory of the improvement (added by Trait Workshop): a field fort in the territory of a team at war with eTeam. It can be
// built there, and iDefenseModifier, iHealRateChange and iRangeDefenseModifier count for the units of eTeam on this plot. It is
// no city for them (isCity), and the owner of the plot uses it as any improvement of its own
bool CvPlot::isEnemyTerritoryImprovement(TeamTypes eTeam) const
{
	return (getImprovementType() != NO_IMPROVEMENT && GC.getImprovementInfo(getImprovementType()).isEnemyTerritory() && eTeam != NO_TEAM && getTeam() != NO_TEAM && atWar(eTeam, getTeam()));
}

// iHealRateChange and iRangeDefenseModifier of the improvements (added by Trait Workshop, as FFH2): the best value (pfValue)
// among the improvements within their iRange of this plot (plotDistance) whose plot eTeam owns and has no enemy unit on it.
// They do not add up, and only positive values count
int CvPlot::getImprovementRangeValue(TeamTypes eTeam, int (CvImprovementInfo::*pfValue)() const) const
{
	CvPlot* pLoopPlot;
	ImprovementTypes eImprovement;
	int iMaxRange = getMaxImprovementRange();
	int iBest = 0;
	int iValue;
	int iDX;
	int iDY;

	if (iMaxRange < 0 || eTeam == NO_TEAM)
	{
		return 0;
	}

	// bEnemyTerritory: on the plot itself, in enemy territory and in no territory
	if (getImprovementType() != NO_IMPROVEMENT && GC.getImprovementInfo(getImprovementType()).isEnemyTerritory())
	{
		if (getTeam() == NO_TEAM || isEnemyTerritoryImprovement(eTeam))
		{
			iBest = std::max(0, (GC.getImprovementInfo(getImprovementType()).*pfValue)());
		}
	}

	for (iDX = -iMaxRange; iDX <= iMaxRange; iDX++)
	{
		for (iDY = -iMaxRange; iDY <= iMaxRange; iDY++)
		{
			pLoopPlot = plotXY(getX_INLINE(), getY_INLINE(), iDX, iDY);
			if (pLoopPlot == NULL || pLoopPlot->getTeam() != eTeam)
			{
				continue;
			}

			eImprovement = pLoopPlot->getImprovementType();
			if (eImprovement == NO_IMPROVEMENT)
			{
				continue;
			}

			CvImprovementInfo& kImprovement = GC.getImprovementInfo(eImprovement);
			iValue = (kImprovement.*pfValue)();
			if (iValue <= iBest || plotDistance(getX_INLINE(), getY_INLINE(), pLoopPlot->getX_INLINE(), pLoopPlot->getY_INLINE()) > kImprovement.getRange())
			{
				continue;
			}

			if (pLoopPlot->plotCheck(PUF_isEnemy, pLoopPlot->getOwnerINLINE(), false, NO_PLAYER, NO_TEAM, NULL) != NULL)
			{
				continue;
			}

			iBest = iValue;
		}
	}

	return iBest;
}

// The largest iCultureRange of the improvements with iCulture, -1 when there are none (added by Trait Workshop). The infos do not
// change during a game, so it is computed once
static int getMaxImprovementCultureRange()
{
	static int iMaxRange = -2;
	int iI;

	if (iMaxRange == -2 && GC.getNumImprovementInfos() > 0)
	{
		iMaxRange = -1;
		for (iI = 0; iI < GC.getNumImprovementInfos(); iI++)
		{
			if (GC.getImprovementInfo((ImprovementTypes)iI).getCulture() > 0)
			{
				iMaxRange = std::max(iMaxRange, std::max(0, GC.getImprovementInfo((ImprovementTypes)iI).getCultureRange()));
			}
		}
	}

	return iMaxRange;
}

// iCultureRange of the improvements (added by Trait Workshop): this plot is within iCultureRange (plotDistance) of an improvement
// with iCulture on a plot ePlayer owns. Such plots count as within the culture range of ePlayer (isWithinCultureRange), so
// the culture the improvements give them (doImprovementCulture) can bring them into the borders. Nothing is saved: the
// improvements and the owners of their plots decide it
bool CvPlot::isImprovementCultureRange(PlayerTypes ePlayer) const
{
	CvPlot* pLoopPlot;
	ImprovementTypes eImprovement;
	int iMaxRange = getMaxImprovementCultureRange();
	int iDX;
	int iDY;

	// Outpost of the improvements: the builder owns the plot without a city near
	if (ePlayer != NO_PLAYER && getOutpostPlayer() == ePlayer)
	{
		return true;
	}

	if (iMaxRange < 0 || ePlayer == NO_PLAYER)
	{
		return false;
	}

	for (iDX = -iMaxRange; iDX <= iMaxRange; iDX++)
	{
		for (iDY = -iMaxRange; iDY <= iMaxRange; iDY++)
		{
			pLoopPlot = GC.getMapINLINE().plotXYForUnits(ePlayer, getX_INLINE(), getY_INLINE(), iDX, iDY);	// changed by Trait Workshop: MapWrap/bOwnerWrapX
			if (pLoopPlot == NULL || pLoopPlot->getOwnerINLINE() != ePlayer)
			{
				continue;
			}

			eImprovement = pLoopPlot->getImprovementType();
			if (eImprovement != NO_IMPROVEMENT && GC.getImprovementInfo(eImprovement).getCulture() > 0)
			{
				if (plotDistance(0, 0, iDX, iDY) <= std::max(0, GC.getImprovementInfo(eImprovement).getCultureRange()))	// changed by Trait Workshop: MapWrap/bOwnerWrapX
				{
					return true;
				}
			}
		}
	}

	return false;
}

// iCulture of the improvement (added by Trait Workshop): each turn the owner of this plot gets iCulture culture on every plot
// within iCultureRange (plotDistance), also on plots of others (it pushes their borders back). Improvements outside the
// borders (no owner) give nothing
void CvPlot::doImprovementCulture()
{
	CvPlot* pLoopPlot;
	PlayerTypes eOwner;
	int iCulture;
	int iRange;
	int iDX;
	int iDY;

	if (!isOwned() || getImprovementType() == NO_IMPROVEMENT)
	{
		return;
	}

	iCulture = GC.getImprovementInfo(getImprovementType()).getCulture();
	if (iCulture <= 0)
	{
		return;
	}

	eOwner = getOwnerINLINE();
	iRange = std::max(0, GC.getImprovementInfo(getImprovementType()).getCultureRange());

	for (iDX = -iRange; iDX <= iRange; iDX++)
	{
		for (iDY = -iRange; iDY <= iRange; iDY++)
		{
			pLoopPlot = GC.getMapINLINE().plotXYForUnits(eOwner, getX_INLINE(), getY_INLINE(), iDX, iDY);	// changed by Trait Workshop: MapWrap/bOwnerWrapX
			if (pLoopPlot != NULL && plotDistance(0, 0, iDX, iDY) <= iRange)	// changed by Trait Workshop: MapWrap/bOwnerWrapX
			{
				pLoopPlot->changeCulture(eOwner, iCulture, true);
			}
		}
	}
}

// The sight range of the owner from this plot (added by Trait Workshop): PLOT_VISIBILITY_RANGE and iPlotVisibilityChange of the
// improvement. Every change of the owner's sight of the plot uses it, so the counts stay balanced
int CvPlot::getOwnerVisibilityRange() const
{
	int iRange = GC.getDefineINT("PLOT_VISIBILITY_RANGE");

	if (getImprovementType() != NO_IMPROVEMENT)
	{
		iRange += GC.getImprovementInfo(getImprovementType()).getPlotVisibilityChange();
	}

	return std::max(0, iRange);
}

// True if the build would remove the feature of this plot but keeps it (added by Trait Workshop, as FFH2): a build with an
// improvement on a plot whose owner has a trait with MaintainFeatures for the feature. A build without an improvement
// (clearing the feature only) still removes it, and so does any build on a plot nobody owns
bool CvPlot::isBuildKeepsFeature(BuildTypes eBuild) const
{
	if (getFeatureType() == NO_FEATURE || !GC.getBuildInfo(eBuild).isFeatureRemove(getFeatureType()))
	{
		return false;
	}

	if (GC.getBuildInfo(eBuild).getImprovement() == NO_IMPROVEMENT || !isOwned())
	{
		return false;
	}

	return GET_PLAYER(getOwnerINLINE()).isMaintainFeatures(getFeatureType());
}

// Barbarian/bSpawnInSight of the traits (added by Trait Workshop): as isVisibleToCivTeam, without those teams
bool CvPlot::isVisibleToSpawnBlockingTeam() const
{
	int iI;

	for (iI = 0; iI < MAX_CIV_TEAMS; ++iI)
	{
		if (GET_TEAM((TeamTypes)iI).isAlive() && isVisible(((TeamTypes)iI), false) && !GET_TEAM((TeamTypes)iI).isBarbarianSpawnInSight())
		{
			return true;
		}
	}

	return false;
}

// Barbarian/bSpawnInSight of the traits (added by Trait Workshop): whether a unit of a team without it is here
bool CvPlot::isSpawnBlockingUnit() const
{
	CLLNode<IDInfo>* pUnitNode;
	CvUnit* pLoopUnit;

	pUnitNode = headUnitNode();
	while (pUnitNode != NULL)
	{
		pLoopUnit = ::getUnit(pUnitNode->m_data);
		pUnitNode = nextUnitNode(pUnitNode);

		if (pLoopUnit != NULL && !GET_TEAM(pLoopUnit->getTeam()).isBarbarianSpawnInSight())
		{
			return true;
		}
	}

	return false;
}

// The route a feature of this plot counts as, from the traits of the owner (FeatureRoutes, added by Trait Workshop)
RouteTypes CvPlot::getFeatureRouteType() const
{
	if (getFeatureType() == NO_FEATURE || !isOwned())
	{
		return NO_ROUTE;
	}

	return GET_PLAYER(getOwnerINLINE()).getFeatureRouteType(getFeatureType());
}

// The route the unit moves along here (added by Trait Workshop): the route of the plot unless it is an enemy's (BtS), or the
// route of the feature for the units of the owner's team (FeatureRoutes), whichever is better
RouteTypes CvPlot::getUnitRouteType(const CvUnit* pUnit) const
{
	RouteTypes eRoute = NO_ROUTE;
	RouteTypes eFeatureRoute;

	if (isRoute())
	{
		if (!pUnit->isEnemy(getTeam(), this) || pUnit->isEnemyRoute())
		{
			eRoute = getRouteType();
		}
	}

	if (pUnit->getTeam() == getTeam())
	{
		eFeatureRoute = getFeatureRouteType();

		if (eFeatureRoute != NO_ROUTE && (eRoute == NO_ROUTE || GC.getRouteInfo(eFeatureRoute).getValue() > GC.getRouteInfo(eRoute).getValue()))
		{
			eRoute = eFeatureRoute;
		}
	}

	return eRoute;
}

// A route for the trade network of the team: the route of the plot, or a feature that counts as a route in the territory
// of the team (FeatureRoutes, added by Trait Workshop)
bool CvPlot::isNetworkRoute(TeamTypes eTeam) const
{
	if (isRoute())
	{
		return true;
	}

	// The peaks of a range with tunnels count as routes (bTunnel, added by Trait Workshop). Joined to other plots only at the
	// entrances (isTradeNetworkConnected)
	if (isTunnelActive())
	{
		return true;
	}

	return (eTeam != NO_TEAM && getTeam() == eTeam && getFeatureRouteType() != NO_ROUTE);
}

// A land unit can enter this plot even if it is impassable (added by Trait Workshop). isImpassable() stays true: it also keeps
// cities, yields and other improvements off the plot
bool CvPlot::isImprovementPassable() const
{
	return (getImprovementType() != NO_IMPROVEMENT && GC.getImprovementInfo(getImprovementType()).isMakesPassable());
}

// The terrain that stands for the shape of the plot in the tags of Trait Workshop (added by Trait Workshop): TERRAIN_PEAK for a peak,
// TERRAIN_HILL for a hill, NO_TERRAIN for flat land and water
TerrainTypes CvPlot::getShapeTerrain() const
{
	if (isPeak())
	{
		return getPeakTerrain();
	}

	if (isHills())
	{
		return getHillTerrain();
	}

	return NO_TERRAIN;
}

// ConditionalCombat/iFlatland of the promotions (added by Trait Workshop): flat land (no hill, mountain or water) without a feature
// that gives a defense bonus, as the forest and the jungle do. A city on flat land is one too
bool CvPlot::isOpenFlatland() const
{
	return (isFlatlands() && (getFeatureType() == NO_FEATURE || GC.getFeatureInfo(getFeatureType()).getDefenseModifier() <= 0));
}

// The plot has the improvement, or one that replaces it (ReplacedImprovement; added by Trait Workshop)
bool CvPlot::isImprovementOrReplacing(ImprovementTypes eImprovement) const
{
	if (getImprovementType() == NO_IMPROVEMENT)
	{
		return false;
	}

	return (getImprovementType() == eImprovement || GC.getImprovementInfo(getImprovementType()).getReplacedImprovement() == eImprovement);
}

// The adjacent plots that are peaks (added by Trait Workshop)
int CvPlot::getNumAdjacentPeaks() const
{
	CvPlot* pAdjacentPlot;
	int iCount = 0;
	int iI;

	for (iI = 0; iI < NUM_DIRECTION_TYPES; iI++)
	{
		pAdjacentPlot = plotDirection(getX_INLINE(), getY_INLINE(), ((DirectionTypes)iI));

		if (pAdjacentPlot != NULL && pAdjacentPlot->isPeak())
		{
			iCount++;
		}
	}

	return iCount;
}

// The improvement, or an improvement it upgrades into, such as a hamlet for a cottage (added by Trait Workshop)
static bool isImprovementOrUpgrade(ImprovementTypes eImprovement, ImprovementTypes eBase)
{
	int iCount = 0;

	while (eBase != NO_IMPROVEMENT && iCount <= GC.getNumImprovementInfos())
	{
		if (eBase == eImprovement)
		{
			return true;
		}
		eBase = (ImprovementTypes)GC.getImprovementInfo(eBase).getImprovementUpgrade();
		iCount++;
	}

	return false;
}

// The same line of improvements: the same final upgrade, as canBuild compares the improvement already on the plot
// (added by Trait Workshop)
static bool isSameImprovementLine(ImprovementTypes eImprovement, ImprovementTypes eOther)
{
	ImprovementTypes eFinal;

	if (eImprovement == NO_IMPROVEMENT || eOther == NO_IMPROVEMENT)
	{
		return false;
	}

	if (eImprovement == eOther)
	{
		return true;
	}

	eFinal = finalImprovementUpgrade(eImprovement);

	return (eFinal != NO_IMPROVEMENT && eFinal == finalImprovementUpgrade(eOther));
}

// AdjacentImprovementYieldChanges and AdjacentFeatureYieldChanges of the improvement (added by Trait Workshop): for each of the
// 8 adjacent plots, the yields of the improvement on it (or of an improvement it upgrades into: a listed cottage counts a
// hamlet too) and of its feature. Whoever owns the adjacent plots
int CvPlot::getImprovementAdjacentYieldChange(ImprovementTypes eImprovement, YieldTypes eYield) const
{
	CvImprovementInfo& kImprovement = GC.getImprovementInfo(eImprovement);
	CvPlot* pAdjacentPlot;
	ImprovementTypes eAdjacentImprovement;
	int iYield = 0;
	int iI;
	int iJ;

	for (iI = 0; iI < NUM_DIRECTION_TYPES; iI++)
	{
		pAdjacentPlot = plotDirection(getX_INLINE(), getY_INLINE(), ((DirectionTypes)iI));
		if (pAdjacentPlot == NULL)
		{
			continue;
		}

		eAdjacentImprovement = pAdjacentPlot->getImprovementType();
		if (eAdjacentImprovement != NO_IMPROVEMENT)
		{
			for (iJ = 0; iJ < GC.getNumImprovementInfos(); iJ++)
			{
				if (kImprovement.getAdjacentImprovementYieldChange(iJ, eYield) != 0 && isImprovementOrUpgrade(eAdjacentImprovement, (ImprovementTypes)iJ))
				{
					iYield += kImprovement.getAdjacentImprovementYieldChange(iJ, eYield);
				}
			}
		}

		if (pAdjacentPlot->getFeatureType() != NO_FEATURE)
		{
			iYield += kImprovement.getAdjacentFeatureYieldChange(pAdjacentPlot->getFeatureType(), eYield);
		}
	}

	return iYield;
}

// The yields of the improvements around that count this plot (AdjacentImprovementYieldChanges, AdjacentFeatureYieldChanges.
// Added by Trait Workshop): when the improvement or the feature of this plot changes
void CvPlot::updateAdjacentImprovementYields()
{
	CvPlot* pAdjacentPlot;
	int iI;

	for (iI = 0; iI < NUM_DIRECTION_TYPES; iI++)
	{
		pAdjacentPlot = plotDirection(getX_INLINE(), getY_INLINE(), ((DirectionTypes)iI));
		if (pAdjacentPlot != NULL && pAdjacentPlot->getImprovementType() != NO_IMPROVEMENT && GC.getImprovementInfo(pAdjacentPlot->getImprovementType()).isAdjacentYieldChanges())
		{
			pAdjacentPlot->updateYield();
		}
	}
}

// AdjacentPlotYieldChanges of the improvements on the adjacent plots of ePlayer (added by Trait Workshop). The terrain of this plot
// counts, and TERRAIN_HILL / TERRAIN_PEAK for hill and peak plots. bDisplay: what the active team has seen
int CvPlot::getAdjacentPlotYieldChange(YieldTypes eYield, PlayerTypes ePlayer, bool bDisplay) const
{
	CvPlot* pAdjacentPlot;
	ImprovementTypes eAdjacentImprovement;
	PlayerTypes eAdjacentOwner;
	TerrainTypes eShapeTerrain;
	int iYield = 0;
	int iI;

	if (ePlayer == NO_PLAYER)
	{
		return 0;
	}

	eShapeTerrain = getShapeTerrain();

	for (iI = 0; iI < NUM_DIRECTION_TYPES; iI++)
	{
		pAdjacentPlot = plotDirection(getX_INLINE(), getY_INLINE(), ((DirectionTypes)iI));
		if (pAdjacentPlot == NULL)
		{
			continue;
		}

		if (bDisplay)
		{
			eAdjacentImprovement = pAdjacentPlot->getRevealedImprovementType(GC.getGameINLINE().getActiveTeam(), false);
			eAdjacentOwner = pAdjacentPlot->getRevealedOwner(GC.getGameINLINE().getActiveTeam(), false);
		}
		else
		{
			eAdjacentImprovement = pAdjacentPlot->getImprovementType();
			eAdjacentOwner = pAdjacentPlot->getOwnerINLINE();
		}

		if (eAdjacentImprovement == NO_IMPROVEMENT || eAdjacentOwner != ePlayer || !GC.getImprovementInfo(eAdjacentImprovement).isAdjacentPlotYieldChanges())
		{
			continue;
		}

		CvImprovementInfo& kImprovement = GC.getImprovementInfo(eAdjacentImprovement);
		if (!isPeak())
		{
			iYield += kImprovement.getAdjacentPlotYieldChange(getTerrainType(), eYield);
		}
		if (eShapeTerrain != NO_TERRAIN)
		{
			iYield += kImprovement.getAdjacentPlotYieldChange(eShapeTerrain, eYield);
		}
	}

	return iYield;
}

// The yields of the adjacent plots, when the improvement or the owner of this plot changes (AdjacentPlotYieldChanges, added by
// Trait Workshop). eOldImprovement: the improvement before the change, or NO_IMPROVEMENT
void CvPlot::updateAdjacentPlotYields(ImprovementTypes eOldImprovement)
{
	CvPlot* pAdjacentPlot;
	int iI;

	if ((eOldImprovement == NO_IMPROVEMENT || !GC.getImprovementInfo(eOldImprovement).isAdjacentPlotYieldChanges()) &&
		(getImprovementType() == NO_IMPROVEMENT || !GC.getImprovementInfo(getImprovementType()).isAdjacentPlotYieldChanges()))
	{
		return;
	}

	for (iI = 0; iI < NUM_DIRECTION_TYPES; iI++)
	{
		pAdjacentPlot = plotDirection(getX_INLINE(), getY_INLINE(), ((DirectionTypes)iI));
		if (pAdjacentPlot != NULL)
		{
			pAdjacentPlot->updateYield();
		}
	}
}

// The limits on the number of an improvement (added by Trait Workshop), checked when a build starts and each turn of it
// (CvPlot::canBuild without bTestVisible; upgrades of improvements are not checked). The same line counts: a hamlet for a
// cottage.
// - iUniqueRange: no improvement of the same line within this distance (plotDistance; 1 is the 8 adjacent plots)
// - iMaxPerCity: in the radius of each city of ePlayer that can work this plot, fewer than this many of the same line
// - iMaxPerPlayer: fewer than this many of the same line in the territory of ePlayer (CvPlayer::getImprovementCount, which
//   counts the plots the player owns)
ImprovementLimitTypes CvPlot::getImprovementLimit(ImprovementTypes eImprovement, PlayerTypes ePlayer) const
{
	CvImprovementInfo& kImprovement = GC.getImprovementInfo(eImprovement);
	CvPlot* pLoopPlot;
	CvPlot* pCityPlot;
	CvCity* pLoopCity;
	int iRange = kImprovement.getUniqueRange();
	int iCount;
	int iDX;
	int iDY;
	int iI;
	int iJ;

	if (iRange > 0)
	{
		for (iDX = -iRange; iDX <= iRange; iDX++)
		{
			for (iDY = -iRange; iDY <= iRange; iDY++)
			{
				pLoopPlot = plotXY(getX_INLINE(), getY_INLINE(), iDX, iDY);
				if (pLoopPlot != NULL && pLoopPlot != this && plotDistance(getX_INLINE(), getY_INLINE(), pLoopPlot->getX_INLINE(), pLoopPlot->getY_INLINE()) <= iRange)
				{
					if (isSameImprovementLine(pLoopPlot->getImprovementType(), eImprovement))
					{
						return IMPROVEMENT_LIMIT_RANGE;
					}
				}
			}
		}
	}

	if (kImprovement.getMaxPerCity() > 0 && ePlayer != NO_PLAYER)
	{
		for (iI = 0; iI < NUM_MAX_CITY_PLOTS; iI++)
		{
			pLoopPlot = GC.getMapINLINE().plotCityForAnyUnits(getX_INLINE(), getY_INLINE(), iI);	// changed by Trait Workshop: MapWrap/bOwnerWrapX
			if (pLoopPlot == NULL)
			{
				continue;
			}

			pLoopCity = pLoopPlot->getPlotCity();
			if (pLoopCity == NULL || pLoopCity->getOwnerINLINE() != ePlayer || iI >= pLoopCity->getNumCityPlots() || pLoopCity->getCityPlotIndex(this) == -1)
			{
				continue;
			}

			iCount = 0;
			for (iJ = 0; iJ < pLoopCity->getNumCityPlots(); iJ++)
			{
				pCityPlot = pLoopCity->getCityIndexPlot(iJ);
				if (pCityPlot != NULL && pCityPlot != this && isSameImprovementLine(pCityPlot->getImprovementType(), eImprovement))
				{
					iCount++;
				}
			}

			if (iCount >= kImprovement.getMaxPerCity())
			{
				return IMPROVEMENT_LIMIT_CITY;
			}
		}
	}

	if (kImprovement.getMaxPerPlayer() > 0 && ePlayer != NO_PLAYER)
	{
		iCount = 0;
		for (iI = 0; iI < GC.getNumImprovementInfos(); iI++)
		{
			if (isSameImprovementLine((ImprovementTypes)iI, eImprovement))
			{
				iCount += GET_PLAYER(ePlayer).getImprovementCount((ImprovementTypes)iI);
			}
		}

		if (iCount >= kImprovement.getMaxPerPlayer())
		{
			return IMPROVEMENT_LIMIT_PLAYER;
		}
	}

	return NO_IMPROVEMENT_LIMIT;
}

// calculateYield: FeatureYieldChanges of the buildings of the city that works the plot (added by Trait Workshop), with the conditions
// of RiverPlotYieldChanges
int CvPlot::getBuildingFeatureYieldChange(YieldTypes eYield, bool bDisplay) const
{
	CvCity* pWorkingCity;

	if (getFeatureType() == NO_FEATURE || isImpassable())
	{
		return 0;
	}

	pWorkingCity = getWorkingCity();

	if (pWorkingCity == NULL || (bDisplay && !pWorkingCity->isRevealed(GC.getGameINLINE().getActiveTeam(), false)))
	{
		return 0;
	}

	return pWorkingCity->getFeaturePlotYield(getFeatureType(), eYield);
}

// TerrainYieldChanges / FeatureYieldChanges / RiverPlotYieldChanges of ePlayer's traits
// (ImprovementYieldChanges are in calculateImprovementYieldChange).
// TERRAIN_HILL and TERRAIN_PEAK are graphical only terrains that no plot has, so here they stand for hill and peak plots.
// A hill plot gets both its terrain and TERRAIN_HILL. Impassable plots (peaks, ice) have no base yields in BtS,
// so there only the peak or the impassable feature counts, not the terrain under it or the river.
int CvPlot::calculateTraitYieldChange(YieldTypes eYield, PlayerTypes ePlayer) const
{
	CvPlayer& kPlayer = GET_PLAYER(ePlayer);
	TerrainTypes eHillTerrain;
	TerrainTypes ePeakTerrain;
	int iYield = 0;

	if (isPeak())
	{
		ePeakTerrain = getPeakTerrain();
		if (ePeakTerrain != NO_TERRAIN)
		{
			iYield += kPlayer.getTraitTerrainYieldChange(ePeakTerrain, eYield);
			iYield += kPlayer.getTraitTerrainYieldChangePerEra(ePeakTerrain, eYield) * kPlayer.getCurrentEra();
		}
	}
	else if (!isImpassable() || (getFeatureType() == NO_FEATURE))
	{
		// Passable, or impassable because of the terrain itself
		iYield += kPlayer.getTraitTerrainYieldChange(getTerrainType(), eYield);
		iYield += kPlayer.getTraitTerrainYieldChangePerEra(getTerrainType(), eYield) * kPlayer.getCurrentEra();	// TerrainYieldChangesPerEra (added by Trait Workshop)

		if (isHills())
		{
			eHillTerrain = getHillTerrain();
			if (eHillTerrain != NO_TERRAIN)
			{
				iYield += kPlayer.getTraitTerrainYieldChange(eHillTerrain, eYield);
				iYield += kPlayer.getTraitTerrainYieldChangePerEra(eHillTerrain, eYield) * kPlayer.getCurrentEra();
			}
		}
	}

	if (getFeatureType() != NO_FEATURE)
	{
		iYield += kPlayer.getTraitFeatureYieldChange(getFeatureType(), eYield);
	}

	// Same condition as the building RiverPlotYieldChanges
	if (isRiver() && !isImpassable())
	{
		iYield += kPlayer.getTraitRiverPlotYieldChange(eYield);

		// RiverEdgeYieldPercents (added by Trait Workshop): % for each edge of the plot with a river, the sum rounded down
		int iEdgePercent = kPlayer.getTraitRiverEdgeYieldPercent(eYield);
		if (iEdgePercent != 0)
		{
			iYield += (getRiverEdgeCount() * iEdgePercent) / 100;
		}
	}

	if (isLake())
	{
		iYield += kPlayer.getTraitLakePlotYieldChange(eYield);
		iYield += kPlayer.getTraitLakePlotYieldChangePerEra(eYield) * kPlayer.getCurrentEra();	// LakePlotYieldChangesPerEra (added by Trait Workshop)
	}

	iYield += getAqueductYieldChange(eYield, ePlayer);	// LongAqueduct/PlotYieldChanges (added by Trait Workshop)

	// BonusYieldChanges: a bonus the owner can see (its tech reveals it)
	if (getBonusType(kPlayer.getTeam()) != NO_BONUS)
	{
		iYield += kPlayer.getTraitBonusYieldChange(getBonusType(kPlayer.getTeam()), eYield);
	}

	return iYield;
}

// The plot builder lays out the improvement and the bonus of the plot (CIV4PlotLSystem.xml) on the ground it was made on.
// When the plot type or the terrain changes and the ground is rebuilt, a new one: the old one left the improvement at the
// old height (sunk into hills that rose) and lost the crops of a farm, also when a farm was built there later (added by this
// mod)
void CvPlot::recreatePlotBuilder()
{
	if (m_pPlotBuilder != NULL)
	{
		gDLL->getPlotBuilderIFace()->destroy(m_pPlotBuilder);
		m_pPlotBuilder = NULL;
		if (!updatePlotBuilder())
		{
			m_bPlotLayoutDirty = false;
		}
	}

	setLayoutDirty(true);
}

// The bonus the active team sees on the plot, all of them in the debug mode (added by Trait Workshop: from getVisibleBonusState)
BonusTypes CvPlot::getActiveVisibleBonusType() const
{
	TeamTypes eActiveTeam = GC.getGameINLINE().getActiveTeam();

	if (eActiveTeam == NO_TEAM)
	{
		return NO_BONUS;
	}

	if (GC.getGameINLINE().isDebugMode())
	{
		return getBonusType();
	}
	else if (isRevealed(eActiveTeam, false))
	{
		return getBonusType(eActiveTeam);
	}

	return NO_BONUS;
}

// The largest iPlotVisibilityChange of the improvements (added by Trait Workshop), for updateSeeFromSight
int CvPlot::getMaxImprovementPlotVisibilityChange()
{
	static int iMaxChange = -1;
	int iI;

	if (iMaxChange == -1 && GC.getNumImprovementInfos() > 0)
	{
		iMaxChange = 0;
		for (iI = 0; iI < GC.getNumImprovementInfos(); iI++)
		{
			iMaxChange = std::max(iMaxChange, GC.getImprovementInfo((ImprovementTypes)iI).getPlotVisibilityChange());
		}
	}

	return std::max(0, iMaxChange);
}

// iExtraMoveCost of ImpassablePlotPassages (added by Trait Workshop): at most all the moves of the unit
int CvPlot::getExtraMoveCost(const CvUnit* pUnit, const CvPlot* pFromPlot, int iRegularCost) const
{
	if (isImpassable() || isImprovementPassable())
	{
		// iPassageMoveCost of a passable improvement (added by Trait Workshop)
		int iPassageMoveCost = (isImprovementPassable() ? GC.getImprovementInfo(getImprovementType()).getPassageMoveCost() : pUnit->getImpassablePlotPassageMoveCost(this));

		if (iPassageMoveCost > 0)
		{
			iRegularCost = std::min(iRegularCost + (iPassageMoveCost * GC.getMOVE_DENOMINATOR()), (pUnit->baseMoves() * GC.getMOVE_DENOMINATOR()));
		}
	}

	// RIVER_CROSSING_MOVE_COST (GlobalDefinesAlt.xml, added by Trait Workshop): extra moves for a land unit to cross a river, at
	// most all its moves. Not for the units that ignore river penalties (isRiver: Amphibious) or terrain costs. Roads with
	// Bridge Building are below, so they still avoid this.
	if (GC.getRIVER_CROSSING_MOVE_COST() > 0 && pUnit->getDomainType() == DOMAIN_LAND && !(pUnit->isRiver()) && !(pUnit->ignoreTerrainCost()))
	{
		if (pFromPlot->isRiverCrossing(directionXY(pFromPlot, this)))
		{
			iRegularCost = std::min(iRegularCost + (GC.getRIVER_CROSSING_MOVE_COST() * GC.getMOVE_DENOMINATOR()), (pUnit->baseMoves() * GC.getMOVE_DENOMINATOR()));
		}
	}

	// iEnemyMoveCostInBorders of the traits of the owner of this plot (added by Trait Workshop): extra moves for a land unit at war
	// with the owner, at most all its moves. The roads below are not usable by enemies anyway (but by units that can use them)
	if (pUnit->getDomainType() == DOMAIN_LAND && isOwned() && GET_TEAM(pUnit->getTeam()).isAtWar(getTeam()))
	{
		int iEnemyMoveCost = GET_PLAYER(getOwnerINLINE()).getEnemyMoveCostInBorders();
		if (iEnemyMoveCost > 0)
		{
			iRegularCost = std::min(iRegularCost + (iEnemyMoveCost * GC.getMOVE_DENOMINATOR()), (pUnit->baseMoves() * GC.getMOVE_DENOMINATOR()));
		}
	}

	return iRegularCost;
}

// PyOnImprovementChanged of the traits of the plot owner (added by Trait Workshop): builds, upgrades, pillage, events.
// Before the culture of the old improvement can change the owner
void CvPlot::doImprovementChanged(ImprovementTypes eOldImprovement)
{
	if (isOwned() && GC.getGameINLINE().isFinalInitialized())
	{
		GET_PLAYER(getOwnerINLINE()).doImprovementChangedPythonHook(this, eOldImprovement, getImprovementType());
	}

	// iCulture and iCultureRange (added by Trait Workshop): the plots only the old improvement kept within the culture range of
	// the owner may leave the borders. Last, as it can change the owner of this plot too
	if (eOldImprovement != NO_IMPROVEMENT && GC.getImprovementInfo(eOldImprovement).getCulture() > 0)
	{
		int iCultureRange = std::max(0, GC.getImprovementInfo(eOldImprovement).getCultureRange());
		int iDX;
		int iDY;

		for (iDX = -iCultureRange; iDX <= iCultureRange; iDX++)
		{
			for (iDY = -iCultureRange; iDY <= iCultureRange; iDY++)
			{
				CvPlot* pCulturePlot = GC.getMapINLINE().plotXYForUnits(getOwnerINLINE(), getX_INLINE(), getY_INLINE(), iDX, iDY);	// changed by Trait Workshop: MapWrap/bOwnerWrapX
				if (pCulturePlot != NULL && plotDistance(0, 0, iDX, iDY) <= iCultureRange)
				{
					pCulturePlot->updateCulture(true, true);
				}
			}
		}
	}

	updateOutpost();	// Outpost of the improvements (added by Trait Workshop), after the culture above
}

// ExplorationRewards of the traits (added by Trait Workshop): the players of the team count the plot. Not before the
// game starts (the starting visibility), not from another team (map trades, a team joining, a colony) and not
// terrain only (the map revealed by a tech, the visibility of the advanced start)
void CvPlot::doExplored(TeamTypes eTeam)
{
	int iI;

	if (GC.getGameINLINE().isFinalInitialized())
	{
		for (iI = 0; iI < MAX_PLAYERS; iI++)
		{
			if (GET_PLAYER((PlayerTypes)iI).isAlive() && GET_PLAYER((PlayerTypes)iI).getTeam() == eTeam)
			{
				GET_PLAYER((PlayerTypes)iI).onPlotExplored(this);
			}
		}
	}
}

// FeatureConversions of the traits of the owner (added by Trait Workshop): in the territory of the player, the feature may become
// another one. Not where the new feature cannot be (its terrains, coast and river rules, peaks, cities), nor under an
// improvement that needs the old feature (a lumbermill on a forest)
void CvPlot::doFeatureConversion()
{
	int iI;

	if (getFeatureType() != NO_FEATURE && isOwned() && !isPeak() && !isCity())
	{
		FeatureTypes eOldFeature = getFeatureType();
		ImprovementTypes eImprovement = getImprovementType();
		if (eImprovement == NO_IMPROVEMENT || !GC.getImprovementInfo(eImprovement).getFeatureMakesValid(eOldFeature))
		{
			for (iI = 0; iI < GC.getNumFeatureInfos(); iI++)
			{
				int iConversionChance = GET_PLAYER(getOwnerINLINE()).getFeatureConversionChance(eOldFeature, (FeatureTypes)iI);
				if (iConversionChance <= 0)
				{
					continue;
				}

				CvFeatureInfo& kNewFeature = GC.getFeatureInfo((FeatureTypes)iI);
				if (!kNewFeature.isTerrain(getTerrainType()) || (kNewFeature.isNoCoast() && isCoastalLand()) || (kNewFeature.isNoRiver() && isRiver()))
				{
					continue;
				}

				if (GC.getGameINLINE().getSorenRandNum(10000, "Feature Conversion") < iConversionChance)
				{
					setFeatureType((FeatureTypes)iI);
					break;
				}
			}
		}
	}
}

// iUniqueChance of the improvements (added by Trait Workshop, after addUniqueImprovements of FfH): at most one of each in the world, on
// a random plot without a bonus, an improvement or an improvement next to it
void CvMapGenerator::addUniqueImprovements()
{
	CvPlot* pPlot;
	CvPlot* pAdjacentPlot;
	CvPlot* pBestPlot;
	bool bValid;
	int iBestValue;
	int iValue;
	int iI, iJ, iK;

	gDLL->NiTextOut("Adding Unique Improvements...");

	for (iI = 0; iI < GC.getNumImprovementInfos(); iI++)
	{
		// PrereqOrTraits (added by Trait Workshop): only if a civilization or leader in the game has one of the traits. Checked
		// after the roll, so the map random numbers stay the same for the other improvements
		if (GC.getImprovementInfo((ImprovementTypes)iI).getUniqueChance() > GC.getGameINLINE().getMapRand().get(100, "Unique Improvement Chance") && GC.getGameINLINE().isTraitListInGame(GC.getImprovementInfo((ImprovementTypes)iI).getPrereqOrTraitsVector()))
		{
			pBestPlot = NULL;
			iBestValue = -1;

			for (iJ = 0; iJ < GC.getMapINLINE().numPlotsINLINE(); iJ++)
			{
				gDLL->callUpdater();
				pPlot = GC.getMapINLINE().plotByIndexINLINE(iJ);

				bValid = (pPlot->getBonusType() == NO_BONUS && pPlot->getImprovementType() == NO_IMPROVEMENT && pPlot->canHaveImprovement((ImprovementTypes)iI));

				for (iK = 0; bValid && iK < NUM_DIRECTION_TYPES; iK++)
				{
					pAdjacentPlot = plotDirection(pPlot->getX_INLINE(), pPlot->getY_INLINE(), (DirectionTypes)iK);

					if (pAdjacentPlot != NULL && pAdjacentPlot->getImprovementType() != NO_IMPROVEMENT)
					{
						bValid = false;
					}
				}

				if (bValid)
				{
					iValue = GC.getGameINLINE().getMapRand().get(10000, "Unique Improvement Plot");

					if (iValue > iBestValue)
					{
						iBestValue = iValue;
						pBestPlot = pPlot;
					}
				}
			}

			if (pBestPlot != NULL)
			{
				pBestPlot->setFeatureType(NO_FEATURE);
				pBestPlot->setImprovementType((ImprovementTypes)iI);
			}
		}
	}
}


// The yield icons on a turned map (added by Trait Workshop). BtS puts them 40 units to the south of the middle of the plot, which is below
// on the screen only while the north is at the top; the icons themselves always face the camera. So the offset turns with the camera. Only
// the picture on this computer: not saved, no part of the game. CvCameraTurn.py sets the turn, as the DLL cannot ask the camera.
//
// The exe takes the Y from getSymbolOffsetY, but never uses what getSymbolOffsetX returns (measured). To the east and west, the plot itself
// gives a shifted place (getPointX) while the exe places an icon. When the exe does so by itself, the icon only lacks the X.
static float g_fYieldIconTurn = 0.0f;	// degrees, as CyCamera.SetBaseTurn
static float g_fYieldIconCos = 1.0f;
static float g_fYieldIconSin = 0.0f;
static float g_fSymbolShiftX = 0.0f;

NiPoint2 CvPlot::getTurnedSymbolOffset()
{
	float fUp = (-(GC.getPLOT_SIZE() / 2.0f) + 50.0f);	// up on the screen, the number of BtS

	return NiPoint2(-fUp * g_fYieldIconSin, fUp * g_fYieldIconCos);
}

float CvPlot::getSymbolShiftX()
{
	return g_fSymbolShiftX;
}

void CvPlot::updateSymbolPosition(CvSymbol* pSymbol)
{
	g_fSymbolShiftX = getTurnedSymbolOffset().x;
	gDLL->getSymbolIFace()->updatePosition(pSymbol);
	g_fSymbolShiftX = 0.0f;
}

void CvMap::setYieldIconTurn(float fTurn)
{
	int iI;

	if (fTurn == g_fYieldIconTurn)
	{
		return;
	}

	g_fYieldIconTurn = fTurn;
	g_fYieldIconCos = (float)cos(fTurn * 3.14159265 / 180.0);
	g_fYieldIconSin = (float)sin(fTurn * 3.14159265 / 180.0);

	for (iI = 0; iI < numPlotsINLINE(); iI++)
	{
		plotByIndexINLINE(iI)->updateSymbolDisplay();
	}
}

float CvMap::getYieldIconTurn() const
{
	return g_fYieldIconTurn;
}
