// CvCityAITags.cpp (added by Trait Workshop)
//
// The other functions of CvCityAI added by Trait Workshop: the AI values of a city for the tags of the mod (the yields of the
// traits on the plots, the free specialists of the improvements, the great people points of the specialists, the feature yields
// of the buildings, the surplus food in the production, the commerce of the buildings for each era, the food for the other cities).

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvCityAI.h"
#include "CvPlayerAI.h"
#include "CvPlot.h"
#include "CvInfos.h"

// AI_yieldValue: FoodSharing of the traits (added by Trait Workshop). BtS counts food for next to nothing when another citizen would be
// angry, but here it feeds the other cities (CvFoodSharing.cpp). iValuePerFood is the value if the city gives all of it. 0 if no city can
// use it, and in a city whose surplus goes into a settler or a worker
int CvCityAI::AI_sharedFoodValue(int iFood, int iValuePerFood) const
{
	if (!isSharedFoodWanted() || isFoodProduction())
	{
		return 0;
	}

	return (iFood * iValuePerFood * GET_PLAYER(getOwnerINLINE()).getFoodSharingCappedPercent()) / 100;
}

// AI_buildingValueThreshold: FeatureYieldChanges of a building (added by Trait Workshop), valued as BtS values the river plots: 4 for
// each yield of a plot that the city can work
int CvCityAI::AI_buildingFeatureYieldValue(BuildingTypes eBuilding, YieldTypes eYield) const
{
	CvBuildingInfo& kBuilding = GC.getBuildingInfo(eBuilding);
	CvPlot* pLoopPlot;
	int iYield = 0;
	int iI;

	if (!kBuilding.isFeatureYieldChange())
	{
		return 0;
	}

	for (iI = 0; iI < getNumCityPlots(); iI++)
	{
		pLoopPlot = getCityIndexPlot(iI);

		if (pLoopPlot != NULL && pLoopPlot->getWorkingCity() == this && pLoopPlot->getFeatureType() != NO_FEATURE && !pLoopPlot->isImpassable())
		{
			iYield += kBuilding.getFeatureYieldChange(pLoopPlot->getFeatureType(), eYield);
		}
	}

	return iYield * 4;
}

// AI_bestPlotBuild, AI_updateBestBuild: the yields that the traits, the improvements around it and the buildings give to a plot, whatever is
// built on it (added by Trait Workshop). BtS estimates the yields after a build as the natural ones and those of the improvement, and
// compares them with getYield, which has all of these too: each build seemed to lose them, and nothing was built on the plots that a trait
// makes rich (a lake with 1 more food, a plot with 3 edges at a river). bFeatureRemoved: without those of the feature. The yields of the sea are
// here for the improvements on lakes; those of a levee are missing, as in BtS
int CvCityAI::AI_lastingYieldChange(const CvPlot* pPlot, YieldTypes eYield, bool bFeatureRemoved) const
{
	const CvPlayer& kOwner = GET_PLAYER(getOwnerINLINE());
	int iYield = pPlot->calculateTraitYieldChange(eYield, getOwnerINLINE()) + pPlot->getAdjacentPlotYieldChange(eYield, getOwnerINLINE(), false);

	if (pPlot->getFeatureType() != NO_FEATURE)
	{
		if (bFeatureRemoved)
		{
			iYield -= kOwner.getTraitFeatureYieldChange(pPlot->getFeatureType(), eYield);
		}
		else
		{
			iYield += pPlot->getBuildingFeatureYieldChange(eYield, false);
		}
	}

	if (pPlot->isWater() && !pPlot->isImpassable())
	{
		iYield += kOwner.getSeaPlotYield(eYield) + getSeaPlotYield(eYield);
	}

	return iYield;
}

// AI_bestPlotBuild: ImprovementSpecialistThresholds of the traits (added by Trait Workshop). BtS gives 2000 to an improvement with a
// free specialist of the buildings; here a plot is one of iThreshold
int CvCityAI::AI_improvementSpecialistValue(ImprovementTypes eImprovement) const
{
	const std::vector<TraitTypes>& aeTraits = GET_PLAYER(getOwnerINLINE()).getHeldTraits();
	int iReplaced = GC.getImprovementInfo(eImprovement).getReplacedImprovement();
	int iValue = 0;
	int iThreshold;
	int iI;

	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		iThreshold = GC.getTraitInfo(aeTraits[iI]).getImprovementSpecialistThreshold(eImprovement);
		if (iThreshold > 0)
		{
			iValue += 2000 / iThreshold;
		}

		// A plot also counts for the improvement it replaces
		iThreshold = GC.getTraitInfo(aeTraits[iI]).getImprovementSpecialistThreshold(iReplaced);
		if (iThreshold > 0)
		{
			iValue += 2000 / iThreshold;
		}
	}

	return iValue;
}

// AI_specialistValue: SpecialistGreatPeoplePoints of the traits (added by Trait Workshop), with the basic weight BtS gives to the points
// of a specialist. The settled great people have no unit class of their own, so the special cases of BtS do not fit here
int CvCityAI::AI_traitGreatPeopleValue(SpecialistTypes eSpecialist)
{
	return GET_PLAYER(getOwnerINLINE()).getSpecialistGreatPeoplePoints(eSpecialist) * (AI_isEmphasizeGreatPeople() ? 20 : 4);
}

// AI_bestBuildingThreshold and AI_bestProject: FoodProduction of the traits and the civics (added by Trait Workshop). What is built with
// the surplus food stops the growth, so a small city that still can grow, as bGrowMore of AI_bestUnitAI sees it, waits with it
bool CvCityAI::AI_isGrowBeforeFoodProduction()
{
	if (getPopulation() >= 4 || getYieldRate(YIELD_FOOD) <= foodConsumption())
	{
		return false;
	}

	return (angryPopulation(1) == 0 && healthRate(false, 1) == 0 && AI_countGoodTiles(true, false, 100) >= getPopulation());
}

// AI_bestUnitAI: bMilitaryFoodProduction, and FoodProduction/bUnits (added by Trait Workshop). BtS lets no city that should grow train a unit
// that takes its food, which would leave a city without defenders here. So a small city waits with these units only in peace, with a
// defender in it, no danger near it and something else to build
bool CvCityAI::AI_isGrowBeforeFoodUnits(bool bAsync)
{
	if (!GET_PLAYER(getOwnerINLINE()).isMilitaryFoodProduction() && !GET_PLAYER(getOwnerINLINE()).isFoodProductionUnits())
	{
		return false;
	}

	if (GET_TEAM(getTeam()).getAnyWarPlanCount(true) > 0 || plot()->getNumDefenders(getOwnerINLINE()) == 0)
	{
		return false;
	}

	return (AI_isGrowBeforeFoodProduction() && !AI_isDanger() && AI_bestBuilding(0, 0, bAsync) != NO_BUILDING);
}

// The eras that BuildingEraChanges of the traits is valued for (added by Trait Workshop)
static int getValuedEras(const CvPlayer& kPlayer)
{
	return std::max(0, std::min(2, GC.getNumEraInfos() - 1 - kPlayer.getCurrentEra()));
}

// AI_buildingValueThreshold: BuildingEraChanges of the traits (added by Trait Workshop), valued as BtS values the commerce of a
// building: 4 for each, as if two more eras would come (fewer at the end of the game)
int CvCityAI::AI_buildingEraCommerceValue(BuildingTypes eBuilding, CommerceTypes eCommerce) const
{
	return GET_PLAYER(getOwnerINLINE()).sumTraitValues(&CvTraitInfo::getBuildingEraCommerceChange, GC.getBuildingInfo(eBuilding).getBuildingClassType(), eCommerce) * getValuedEras(GET_PLAYER(getOwnerINLINE())) * 4;
}

// The same for the yields: 6 for each
int CvCityAI::AI_buildingEraYieldValue(BuildingTypes eBuilding, YieldTypes eYield) const
{
	return GET_PLAYER(getOwnerINLINE()).sumTraitValues(&CvTraitInfo::getBuildingEraYieldChange, GC.getBuildingInfo(eBuilding).getBuildingClassType(), eYield) * getValuedEras(GET_PLAYER(getOwnerINLINE())) * 6;
}
