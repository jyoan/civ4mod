// CvSaveBlocks.cpp (added by Trait Workshop)
//
// The data of the mod in the saves: each saved class writes the data of BtS as BtS does and then calls its
// writeTraitWorkshop, which writes one block with its own flag. A mod that takes in Trait Workshop adds one call at the end
// of the write and of the read functions of each class (after the data of its own, in the same order in both), and keeps
// its own flags for the rest. Saves of BtS and of Trait Workshop before 3.0 have no block: CvSaveLegacy.cpp.
//
// New data goes at the end of a block, with the flag of the block raised and the reading under if (uiFlag > N), as in BtS.
// The arrays of the city plots hold the 21 plots of BtS at the place of BtS and the plots of the larger radii here.

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvGameCoreUtils.h"
#include "CvGameAI.h"
#include "CvMap.h"
#include "CvPlot.h"
#include "CvCityAI.h"
#include "CvUnit.h"
#include "CvPlayerAI.h"
#include "CvTeamAI.h"
#include "CvInfos.h"


// --- CvPlayer

void CvPlayer::writeTraitWorkshop(FDataStreamBase* pStream)
{
	int iI;

	uint uiFlag = 1;
	pStream->Write(uiFlag);		// flag of the block

	// Traits given during the game (FreeTraits, ConditionalFreeTraits, temporary and random traits, the counters)
	pStream->Write(GC.getNumTraitInfos(), m_paiFreeTraitCount);
	pStream->Write(GC.getNumTraitInfos(), m_paiConditionalTraitCount);
	pStream->Write(GC.getNumBuildingClassInfos() * NUM_COMMERCE_TYPES, m_paiBuildingClassExtraCommerce);
	pStream->Write(GC.getNumSpecialistInfos() * NUM_COMMERCE_TYPES, m_paiSpecialistTypeExtraCommerce);
	pStream->Write(m_iPeaceAngerTimes100);
	pStream->Write(m_iNumUnitsKilled);
	pStream->Write(m_iNumCitiesConquered);
	pStream->Write(m_iRevolutionAnarchyTurns);
	pStream->Write(m_iAnarchyTurnsSpent);
	pStream->Write(GC.getNumUnitClassInfos(), m_paiLearnedUnit);
	pStream->Write(GC.getNumBuildingClassInfos(), m_paiLearnedBuilding);
	pStream->Write(MAX_PLAYERS, m_abCityConqueredBy);
	pStream->Write(GC.getNumTraitInfos(), m_paiTraitTurns);
	pStream->Write(m_eLastConqueror);
	pStream->Write(m_iRandomBasicTraitTurn);
	pStream->Write(GC.getNumTraitInfos(), m_paiRandomBasicTrait);
	pStream->Write(MAX_PLAYERS, m_abFriendlyTraitGainedFrom);

	// Civic slots: the slots after slot 0 (BtS saves slot 0)
	for (iI = GC.getNumCivicOptionInfos(); iI < getNumCivicEntries(); iI++)
	{
		pStream->Write(m_paeCivics[iI]);
	}

	// ExplorationRewards of the traits
	pStream->Write(NUM_EXPLORE_PLOT_TYPES, m_aiExploredPlotCount);
	pStream->Write(NUM_EXPLORE_PLOT_TYPES * NUM_COMMERCE_TYPES, m_aiExplorationRemainder);

	// FoundingVassal of the traits
	pStream->Write(m_bFoundingVassalDone);
	pStream->Write(m_bFoundingVassal);
	pStream->Write(m_eAIHandicap);
	pStream->Write(GC.getNumTraitInfos(), m_paiTraitCounter);

	// AttitudeCombatPercents of the traits
	pStream->Write(NUM_ATTITUDE_TYPES, m_aiAttitudeCombatCount);

	// FoundingOverlord and iTributeDemandTurns of the traits
	pStream->Write(m_bFoundingOverlordDone);
	pStream->Write(m_eFoundingOverlord);
	pStream->Write(m_iIndependenceState);
	pStream->Write(m_iIndependenceWarTurn);
	pStream->Write(m_iLastTributeDemandTurn);

	// Liberation of the traits; iCostGrowthPercent of the units
	pStream->Write(MAX_PLAYERS, m_aiLiberationAttitude);
	pStream->Write(GC.getNumUnitClassInfos(), m_paiUnitClassTrained);

	// Excommunication and crusade
	pStream->Write((int)m_eExcommunicationReligion);
	pStream->Write(m_iExcommunicationUnhappiness);
	pStream->Write(m_iExcommunicationAttitude);
	pStream->Write(m_iExcommunicationDecayTurns);
	pStream->Write(m_iExcommunicationDecayTimer);
	pStream->Write((int)m_eCrusadeVote);
	pStream->Write(m_iCrusadeTurns);
	pStream->Write(MAX_PLAYERS, m_abCrusader);
	pStream->Write(m_iCrusadeCooldown);

	// bStockEspionageBeforeContact and Barbarian/bUseBonuses of the traits
	pStream->Write(m_iStockedEspionage);
	pStream->Write(GC.getNumBonusInfos(), m_paiBarbarianBonus);

	// The vote and the vote source of the excommunication
	pStream->Write((int)m_eExcommunicationVote);
	pStream->Write((int)m_eExcommunicationVoteSource);
}

void CvPlayer::readTraitWorkshop(FDataStreamBase* pStream)
{
	int iI;
	int iValue;

	uint uiFlag = 0;
	pStream->Read(&uiFlag);		// flag of the block

	// Traits given during the game (FreeTraits, ConditionalFreeTraits, temporary and random traits, the counters)
	pStream->Read(GC.getNumTraitInfos(), m_paiFreeTraitCount);
	pStream->Read(GC.getNumTraitInfos(), m_paiConditionalTraitCount);
	pStream->Read(GC.getNumBuildingClassInfos() * NUM_COMMERCE_TYPES, m_paiBuildingClassExtraCommerce);
	pStream->Read(GC.getNumSpecialistInfos() * NUM_COMMERCE_TYPES, m_paiSpecialistTypeExtraCommerce);
	pStream->Read(&m_iPeaceAngerTimes100);
	pStream->Read(&m_iNumUnitsKilled);
	pStream->Read(&m_iNumCitiesConquered);
	pStream->Read(&m_iRevolutionAnarchyTurns);
	pStream->Read(&m_iAnarchyTurnsSpent);
	pStream->Read(GC.getNumUnitClassInfos(), m_paiLearnedUnit);
	pStream->Read(GC.getNumBuildingClassInfos(), m_paiLearnedBuilding);
	pStream->Read(MAX_PLAYERS, m_abCityConqueredBy);
	pStream->Read(GC.getNumTraitInfos(), m_paiTraitTurns);
	pStream->Read((int*)&m_eLastConqueror);
	pStream->Read(&m_iRandomBasicTraitTurn);
	pStream->Read(GC.getNumTraitInfos(), m_paiRandomBasicTrait);
	pStream->Read(MAX_PLAYERS, m_abFriendlyTraitGainedFrom);

	// Civic slots: the slots after slot 0 (BtS reads slot 0)
	for (iI = GC.getNumCivicOptionInfos(); iI < getNumCivicEntries(); iI++)
	{
		pStream->Read((int*)&m_paeCivics[iI]);
	}

	// ExplorationRewards of the traits
	pStream->Read(NUM_EXPLORE_PLOT_TYPES, m_aiExploredPlotCount);
	pStream->Read(NUM_EXPLORE_PLOT_TYPES * NUM_COMMERCE_TYPES, m_aiExplorationRemainder);

	// FoundingVassal of the traits
	pStream->Read(&m_bFoundingVassalDone);
	pStream->Read(&m_bFoundingVassal);
	pStream->Read((int*)&m_eAIHandicap);
	pStream->Read(GC.getNumTraitInfos(), m_paiTraitCounter);

	// AttitudeCombatPercents of the traits
	pStream->Read(NUM_ATTITUDE_TYPES, m_aiAttitudeCombatCount);

	// FoundingOverlord and iTributeDemandTurns of the traits
	pStream->Read(&m_bFoundingOverlordDone);
	pStream->Read((int*)&m_eFoundingOverlord);
	pStream->Read(&m_iIndependenceState);
	pStream->Read(&m_iIndependenceWarTurn);
	pStream->Read(&m_iLastTributeDemandTurn);

	// Liberation of the traits; iCostGrowthPercent of the units
	pStream->Read(MAX_PLAYERS, m_aiLiberationAttitude);
	pStream->Read(GC.getNumUnitClassInfos(), m_paiUnitClassTrained);

	// Excommunication and crusade
	pStream->Read(&iValue);
	m_eExcommunicationReligion = (ReligionTypes)iValue;
	pStream->Read(&m_iExcommunicationUnhappiness);
	pStream->Read(&m_iExcommunicationAttitude);
	pStream->Read(&m_iExcommunicationDecayTurns);
	pStream->Read(&m_iExcommunicationDecayTimer);
	pStream->Read(&iValue);
	m_eCrusadeVote = (VoteTypes)iValue;
	pStream->Read(&m_iCrusadeTurns);
	pStream->Read(MAX_PLAYERS, m_abCrusader);
	pStream->Read(&m_iCrusadeCooldown);

	// bStockEspionageBeforeContact and Barbarian/bUseBonuses of the traits
	pStream->Read(&m_iStockedEspionage);
	pStream->Read(GC.getNumBonusInfos(), m_paiBarbarianBonus);

	// The vote and the vote source of the excommunication
	pStream->Read(&iValue);
	m_eExcommunicationVote = (VoteTypes)iValue;
	pStream->Read(&iValue);
	m_eExcommunicationVoteSource = (VoteSourceTypes)iValue;

	// Not saved: the traits held are counted again
	m_bHeldTraitsDirty = true;
}


// --- CvCity

void CvCity::writeTraitWorkshop(FDataStreamBase* pStream)
{
	uint uiFlag = 1;
	pStream->Write(uiFlag);		// flag of the block

	// City plot radius: the radius and the plots after the 21 of BtS
	pStream->Write(m_iPlotRadius);
	pStream->Write(NUM_MAX_CITY_PLOTS - NUM_DEFAULT_CITY_PLOTS, &m_pabWorkingPlot[NUM_DEFAULT_CITY_PLOTS]);

	// The changes of the buildings by world wonders and techs, per angry citizen and per unhealthiness; iCultureRangeChange
	pStream->Write(NUM_YIELD_TYPES, m_aiDynamicBuildingYield);
	pStream->Write(GC.getNumSpecialistInfos(), m_paiBuildingChangeSpecialist);
	pStream->Write(NUM_YIELD_TYPES, m_aiAngryYield);
	pStream->Write(NUM_YIELD_TYPES, m_aiUnhealthyYield);
	pStream->Write(NUM_COMMERCE_TYPES, m_aiAngryCommerce);
	pStream->Write(NUM_COMMERCE_TYPES, m_aiUnhealthyCommerce);
	pStream->Write(m_iCultureRange);

	// HurryUnitExperiences; the production of the improvements; the former owner of a capital and the conquest
	pStream->Write(m_eHurriedUnit);
	pStream->Write(m_eHurriedUnitHurry);
	pStream->Write(m_iImprovementProduction);
	pStream->Write(m_eFormerCapitalOwner);
	pStream->Write(m_bAcquiredByConquest);

	// The absorbed bonuses; Water/LongAqueduct and BonusCountYields of the traits
	pStream->Write(GC.getNumBonusInfos(), m_paiAbsorbedBonus);
	pStream->Write(m_iAqueductSourceX);
	pStream->Write(m_iAqueductSourceY);
	pStream->Write(m_bAqueductFreshWater);
	pStream->Write(NUM_YIELD_TYPES, m_aiBonusCountYield);
}

void CvCity::readTraitWorkshop(FDataStreamBase* pStream)
{
	uint uiFlag = 0;
	pStream->Read(&uiFlag);		// flag of the block

	// City plot radius: the radius and the plots after the 21 of BtS
	pStream->Read(&m_iPlotRadius);
	pStream->Read(NUM_MAX_CITY_PLOTS - NUM_DEFAULT_CITY_PLOTS, &m_pabWorkingPlot[NUM_DEFAULT_CITY_PLOTS]);

	// The changes of the buildings by world wonders and techs, per angry citizen and per unhealthiness; iCultureRangeChange
	pStream->Read(NUM_YIELD_TYPES, m_aiDynamicBuildingYield);
	pStream->Read(GC.getNumSpecialistInfos(), m_paiBuildingChangeSpecialist);
	pStream->Read(NUM_YIELD_TYPES, m_aiAngryYield);
	pStream->Read(NUM_YIELD_TYPES, m_aiUnhealthyYield);
	pStream->Read(NUM_COMMERCE_TYPES, m_aiAngryCommerce);
	pStream->Read(NUM_COMMERCE_TYPES, m_aiUnhealthyCommerce);
	pStream->Read(&m_iCultureRange);

	// HurryUnitExperiences; the production of the improvements; the former owner of a capital and the conquest
	pStream->Read((int*)&m_eHurriedUnit);
	pStream->Read((int*)&m_eHurriedUnitHurry);
	pStream->Read(&m_iImprovementProduction);
	pStream->Read((int*)&m_eFormerCapitalOwner);
	pStream->Read(&m_bAcquiredByConquest);

	// The absorbed bonuses; Water/LongAqueduct and BonusCountYields of the traits
	pStream->Read(GC.getNumBonusInfos(), m_paiAbsorbedBonus);
	pStream->Read(&m_iAqueductSourceX);
	pStream->Read(&m_iAqueductSourceY);
	pStream->Read(&m_bAqueductFreshWater);
	pStream->Read(NUM_YIELD_TYPES, m_aiBonusCountYield);

	// Not saved: the wonder in production when the game was saved counts as announced
	m_eRevealedWonderProduction = getProductionBuilding();
	if (m_eRevealedWonderProduction != NO_BUILDING && !isWorldWonderClass((BuildingClassTypes)GC.getBuildingInfo(m_eRevealedWonderProduction).getBuildingClassType()))
	{
		m_eRevealedWonderProduction = NO_BUILDING;
	}
}


// --- CvCityAI

void CvCityAI::AI_writeTraitWorkshop(FDataStreamBase* pStream)
{
	uint uiFlag = 1;
	pStream->Write(uiFlag);		// flag of the block

	// City plot radius: the plots after the 21 of BtS
	pStream->Write(NUM_MAX_CITY_PLOTS - NUM_DEFAULT_CITY_PLOTS, &m_aiBestBuildValue[NUM_DEFAULT_CITY_PLOTS]);
	pStream->Write(NUM_MAX_CITY_PLOTS - NUM_DEFAULT_CITY_PLOTS, (int*)&m_aeBestBuild[NUM_DEFAULT_CITY_PLOTS]);
}

void CvCityAI::AI_readTraitWorkshop(FDataStreamBase* pStream)
{
	uint uiFlag = 0;
	pStream->Read(&uiFlag);		// flag of the block

	// City plot radius: the plots after the 21 of BtS
	pStream->Read(NUM_MAX_CITY_PLOTS - NUM_DEFAULT_CITY_PLOTS, &m_aiBestBuildValue[NUM_DEFAULT_CITY_PLOTS]);
	pStream->Read(NUM_MAX_CITY_PLOTS - NUM_DEFAULT_CITY_PLOTS, (int*)&m_aeBestBuild[NUM_DEFAULT_CITY_PLOTS]);
}


// --- CvUnit

void CvUnit::writeTraitWorkshop(FDataStreamBase* pStream)
{
	uint uiFlag = 1;
	pStream->Write(uiFlag);		// flag of the block

	// Spells
	pStream->Write(m_bHasCasted);
	pStream->Write(m_iDuration);
	pStream->Write(m_iDelayedSpell);
}

void CvUnit::readTraitWorkshop(FDataStreamBase* pStream)
{
	uint uiFlag = 0;
	pStream->Read(&uiFlag);		// flag of the block

	// Spells
	pStream->Read(&m_bHasCasted);
	pStream->Read(&m_iDuration);
	pStream->Read(&m_iDelayedSpell);
	if (m_iDelayedSpell >= GC.getNumSpellInfos())
	{
		m_iDelayedSpell = NO_SPELL;
	}

	// Not saved: the values of the promotions that setHasPromotion keeps
	updatePromotionCounts();
}


// --- CvPlot

void CvPlot::writeTraitWorkshop(FDataStreamBase* pStream)
{
	uint uiFlag = 1;
	pStream->Write(uiFlag);		// flag of the block

	// Transform of the improvements; Water/LongAqueduct of the traits; the walls of the labyrinth
	pStream->Write(m_iTransformProgress);
	pStream->Write(m_iAqueductCount);
	pStream->Write(m_iFreshWaterAqueductCount);
	pStream->Write(m_iLabyrinthWalls);
}

void CvPlot::readTraitWorkshop(FDataStreamBase* pStream)
{
	uint uiFlag = 0;
	pStream->Read(&uiFlag);		// flag of the block

	// Transform of the improvements; Water/LongAqueduct of the traits; the walls of the labyrinth
	pStream->Read(&m_iTransformProgress);
	pStream->Read(&m_iAqueductCount);
	pStream->Read(&m_iFreshWaterAqueductCount);
	pStream->Read(&m_iLabyrinthWalls);
}


// --- CvTeam

void CvTeam::writeTraitWorkshop(FDataStreamBase* pStream)
{
	uint uiFlag = 1;
	pStream->Write(uiFlag);		// flag of the block

	// The order of the circumnavigation; the wars declared on the team; the former masters
	pStream->Write(m_iCircumnavigatedOrder);
	pStream->Write(MAX_TEAMS, m_abWarDeclaredOn);
	pStream->Write(MAX_TEAMS, m_abFormerMaster);
}

void CvTeam::readTraitWorkshop(FDataStreamBase* pStream)
{
	uint uiFlag = 0;
	pStream->Read(&uiFlag);		// flag of the block

	// The order of the circumnavigation; the wars declared on the team; the former masters
	pStream->Read(&m_iCircumnavigatedOrder);
	pStream->Read(MAX_TEAMS, m_abWarDeclaredOn);
	pStream->Read(MAX_TEAMS, m_abFormerMaster);
}


// --- CvGame

void CvGame::writeTraitWorkshop(FDataStreamBase* pStream)
{
	uint uiFlag = 1;
	pStream->Write(uiFlag);		// flag of the block

	// The AI observe mode. m_bObserveContinuous is not saved
	pStream->Write(m_bObserveMode);
}

void CvGame::readTraitWorkshop(FDataStreamBase* pStream)
{
	uint uiFlag = 0;
	pStream->Read(&uiFlag);		// flag of the block

	// The AI observe mode. m_bObserveContinuous is not saved
	pStream->Read(&m_bObserveMode);
}


// --- CvMap

void CvMap::writeTraitWorkshop(FDataStreamBase* pStream)
{
	int iI;

	uint uiFlag = 1;
	pStream->Write(uiFlag);		// flag of the block

	// Regions
	pStream->Write(m_bRegionsCalculated);
	if (m_bRegionsCalculated)
	{
		pStream->Write((int)m_aiPlotRegion.size());
		if (!m_aiPlotRegion.empty())
		{
			pStream->Write((int)m_aiPlotRegion.size(), &m_aiPlotRegion[0]);
		}
		pStream->Write((int)m_abRegionNewWorld.size());
		for (iI = 0; iI < (int)m_abRegionNewWorld.size(); iI++)
		{
			pStream->Write((bool)m_abRegionNewWorld[iI]);
		}
	}

	// MapWrap of the traits: the wrapping the map was made with
	pStream->Write(m_bBaseWrapX);
	pStream->Write(m_bBaseWrapY);

	// MapWrap/bMeltIce of the traits
	pStream->Write(m_bIceMelted);
	pStream->Write((int)m_aiMeltedIcePlots.size());
	if (!m_aiMeltedIcePlots.empty())
	{
		pStream->Write((int)m_aiMeltedIcePlots.size(), &m_aiMeltedIcePlots[0]);
		pStream->Write((int)m_aiMeltedIceFeatures.size(), &m_aiMeltedIceFeatures[0]);
		pStream->Write((int)m_aiMeltedIceVarieties.size(), &m_aiMeltedIceVarieties[0]);
	}
}

void CvMap::readTraitWorkshop(FDataStreamBase* pStream)
{
	int iNum;
	int iI;
	bool bNewWorld;

	uint uiFlag = 0;
	pStream->Read(&uiFlag);		// flag of the block

	// Regions
	pStream->Read(&m_bRegionsCalculated);
	if (m_bRegionsCalculated)
	{
		pStream->Read(&iNum);
		m_aiPlotRegion.resize(iNum);
		if (iNum > 0)
		{
			pStream->Read(iNum, &m_aiPlotRegion[0]);
		}
		pStream->Read(&iNum);
		m_abRegionNewWorld.resize(iNum);
		for (iI = 0; iI < iNum; iI++)
		{
			pStream->Read(&bNewWorld);
			m_abRegionNewWorld[iI] = bNewWorld;
		}
		if ((int)m_aiPlotRegion.size() != numPlotsINLINE())
		{
			m_bRegionsCalculated = false;
		}
	}

	// MapWrap of the traits: the wrapping the map was made with
	pStream->Read(&m_bBaseWrapX);
	pStream->Read(&m_bBaseWrapY);

	// MapWrap/bMeltIce of the traits
	pStream->Read(&m_bIceMelted);
	pStream->Read(&iNum);
	m_aiMeltedIcePlots.resize(iNum);
	m_aiMeltedIceFeatures.resize(iNum);
	m_aiMeltedIceVarieties.resize(iNum);
	if (iNum > 0)
	{
		pStream->Read(iNum, &m_aiMeltedIcePlots[0]);
		pStream->Read(iNum, &m_aiMeltedIceFeatures[0]);
		pStream->Read(iNum, &m_aiMeltedIceVarieties[0]);
	}
}
