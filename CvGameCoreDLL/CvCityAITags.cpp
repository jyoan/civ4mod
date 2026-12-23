// CvCityAITags.cpp (added by Trait Workshop)
//
// The other functions of CvCityAI added by Trait Workshop: the AI values of a city for the tags of the mod (the free
// specialists of the improvements).

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvCityAI.h"
#include "CvPlayerAI.h"
#include "CvInfos.h"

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
