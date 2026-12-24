// CvCityAITags.cpp (added by Trait Workshop)
//
// The other functions of CvCityAI added by Trait Workshop: the AI values of a city for the tags of the mod (the free
// specialists of the improvements, the great people points of the specialists, the feature yields of the buildings, the
// surplus food in the production).

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvCityAI.h"
#include "CvPlayerAI.h"
#include "CvPlot.h"
#include "CvInfos.h"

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
