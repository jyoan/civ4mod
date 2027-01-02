// CvSaveBlocks.cpp (added by Trait Workshop)
//
// The data members of the mod in the classes of the game.
//
// Their initialization: the constructor, the destructor, reset and uninit of CvPlayer and CvCity call constructTraitWorkshop,
// destructTraitWorkshop, resetTraitWorkshop and uninitTraitWorkshop, and reset of CvUnit, CvPlot and CvMap calls
// resetTraitWorkshop, each from one line. A new member gets its value there (and its array is made and freed there).
//
// Their saves: each saved class writes the data of BtS as BtS does and then calls its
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

// From the constructor, before reset: the arrays of a fixed size, the pointers and the cache of the held traits
void CvPlayer::constructTraitWorkshop()
{
	m_abCityConqueredBy = new bool[MAX_PLAYERS];	// added by Trait Workshop
	m_abFriendlyTraitGainedFrom = new bool[MAX_PLAYERS];	// added by Trait Workshop

	m_paiBarbarianBonus = NULL;
	m_paiSmuggledBonus = NULL;
	m_paiUnionBonus = NULL;
	m_paiTransitBonus = NULL;
	m_bUnionHuman = false;
	m_paiEraYear = NULL;
	m_paiFreeTraitCount = NULL;
	m_bHeldTraitsDirty = true;
	m_eHeldTraitsLeader = NO_LEADER;
	m_eHeldTraitsCivilization = NO_CIVILIZATION;
	m_bHeldTraitsNoCivTraits = false;
	m_bHeldTraitsNoLeaderTraits = false;
	m_iHeldTraitsLandMoves = 0;
	m_iHeldTraitsSeaMoves = 0;
	for (int iI = 0; iI < NUM_TRAIT_RULE_TYPES; iI++)
	{
		m_aiRuleChanges[iI] = 0;	// RuleChanges of the traits
	}
	m_paiConditionalTraitCount = NULL;
	m_paiTraitTurns = NULL;
	m_paiTraitCounter = NULL;
	m_paiRandomBasicTrait = NULL;
	m_paiLearnedUnit = NULL;
	m_paiLearnedBuilding = NULL;
	m_paiBuildingClassExtraCommerce = NULL;
	m_paiSpecialistTypeExtraCommerce = NULL;
	m_paiUnitClassTrained = NULL;
	m_paiProjectsCreated = NULL;
	m_iCivicChangeDepth = 0;
}

// From the destructor, at the end
void CvPlayer::destructTraitWorkshop()
{
	SAFE_DELETE_ARRAY(m_abCityConqueredBy);
	SAFE_DELETE_ARRAY(m_abFriendlyTraitGainedFrom);
}

// From reset, after the arrays of BtS. The arrays that depend on the numbers of the infos are made only after the
// constructor, as in BtS
void CvPlayer::resetTraitWorkshop(bool bConstructorCall)
{
	m_iCommanderRights = 0;
	m_iCombatLevelGenerals = 0;
	m_iActionCombatLevel = 0;
	m_iCombatLevelGeneralsNoRight = 0;
	int iI;

	m_iPeaceAngerTimes100 = 0;
	m_iTransitTradeGold = 0;
	m_iIncomingTradeGold = 0;
	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		m_aiPresenceAttitude[iI] = 0;
		m_aiPresenceAttitudeDecay[iI] = 0;
	}
	m_bTakingSurrenderedCity = false;	// added by Trait Workshop: Siege of the traits, not saved
	m_eExcommunicationReligion = NO_RELIGION;	// added by Trait Workshop
	m_iExcommunicationUnhappiness = 0;
	m_iExcommunicationAttitude = 0;
	m_iExcommunicationDecayTurns = 0;
	m_iExcommunicationDecayTimer = 0;
	m_eExcommunicationVote = NO_VOTE;
	m_eExcommunicationVoteSource = NO_VOTESOURCE;
	m_eCrusadeVote = NO_VOTE;	// added by Trait Workshop
	m_iCrusadeTurns = 0;
	m_iCrusadeCooldown = 0;
	m_eCrusadeReligion = NO_RELIGION;
	m_iStockedEspionage = 0;	// added by Trait Workshop
	m_iRevolutionAnarchyTurns = 0;
	m_iAnarchyTurnsSpent = 0;
	m_kActionRecords.clear();	// added by Trait Workshop
	m_iNumUnitsKilled = 0;
	m_aHireWars.clear();	// HireWar of the traits (added by Trait Workshop)
	m_aMarriages.clear();	// Marriage of the traits (added by Trait Workshop)
	m_aTributes.clear();	// PeaceTribute of the traits (added by Trait Workshop)
	m_aiStackedUnits.clear();	// bStackUniques of the traits (added by Trait Workshop)
	m_aiStackedBuildings.clear();
	m_iFarthestVoyage = 0;	// PyOnFarthestVoyage of the traits (added by Trait Workshop)
	m_iTimeZoneRecord = 0;	// TimeZones of the traits (added by Trait Workshop)
	m_iSeaZonesVisited = 0;
	m_aiTimeZoneLand.clear();
	m_iNumCityTimeZones = 0;
	m_iCountedTimeZones = 0;
	m_bCityTimeZonesDirty = true;
	m_bPersonalUnionDone = false;	// PersonalUnion of the traits (added by Trait Workshop)
	m_bUnionHead = false;
	m_bUnionHuman = false;
	m_bUnionLinked = false;
	m_eUnionPlayer = NO_PLAYER;
	m_iNumCitiesConquered = 0;
	m_eLastConqueror = NO_PLAYER;
	m_iRandomBasicTraitTurn = -1;
	m_bDebt = false;	// iDebtTurns of the traits (added by Trait Workshop)
	m_bFoundingVassalDone = false;	// FoundingVassal of the traits (added by Trait Workshop)
	m_bStackPromotionsDeferred = false;	// StackPromotions of the traits (added by Trait Workshop)
	m_bFoundingVassal = false;
	m_eAIHandicap = NO_HANDICAP;
	m_bFoundingOverlordDone = false;	// FoundingOverlord of the traits (added by Trait Workshop)
	m_eFoundingOverlord = NO_PLAYER;
	m_iIndependenceState = 0;
	m_iIndependenceWarTurn = -1;
	m_iIndependencePeacePercent = -1;	// setIndependenceMaster: -1 is the value of the trait with FoundingOverlord
	m_iIndependenceCityPercent = -1;
	m_iIndependenceEliminatePercent = -1;
	m_iLastTributeDemandTurn = -1;	// iTributeDemandTurns of the traits (added by Trait Workshop)
	m_bUpdatingTraitDependents = false;
	m_bUpdatingConditionalTraits = false;

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		m_abCityConqueredBy[iI] = false;
		m_abFriendlyTraitGainedFrom[iI] = false;
	}

	for (iI = 0; iI < NUM_EXPLORE_PLOT_TYPES; iI++)
	{
		m_aiExploredPlotCount[iI] = 0;
	}
	for (iI = 0; iI < NUM_ATTITUDE_TYPES; iI++)
	{
		m_aiAttitudeCombatCount[iI] = 0;
	}
	for (iI = 0; iI < MAX_TEAMS; iI++)
	{
		m_aiJustWarCauses[iI] = 0;	// JustWar of the traits (added by Trait Workshop)
	}
	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		m_aiLiberationAttitude[iI] = 0;
		m_abCrusader[iI] = false;	// added by Trait Workshop
	}
	m_aWarTradeCities.clear();
	m_aszLiberatedCities.clear();
	for (iI = 0; iI < NUM_EXPLORE_PLOT_TYPES * NUM_COMMERCE_TYPES; iI++)
	{
		m_aiExplorationRemainder[iI] = 0;
	}

	if (!bConstructorCall)
	{
		FAssertMsg(m_paiBarbarianBonus==NULL, "about to leak memory, CvPlayer::m_paiBarbarianBonus");
		m_paiBarbarianBonus = new int [GC.getNumBonusInfos()];
		for (iI = 0; iI < GC.getNumBonusInfos(); iI++)
		{
			m_paiBarbarianBonus[iI] = 0;
		}

		FAssertMsg(m_paiSmuggledBonus==NULL, "about to leak memory, CvPlayer::m_paiSmuggledBonus");
		m_paiSmuggledBonus = new int [GC.getNumBonusInfos()];
		for (iI = 0; iI < GC.getNumBonusInfos(); iI++)
		{
			m_paiSmuggledBonus[iI] = 0;
		}

		FAssertMsg(m_paiUnionBonus==NULL, "about to leak memory, CvPlayer::m_paiUnionBonus");
		m_paiUnionBonus = new int [GC.getNumBonusInfos()];
		for (iI = 0; iI < GC.getNumBonusInfos(); iI++)
		{
			m_paiUnionBonus[iI] = 0;
		}

		FAssertMsg(m_paiTransitBonus==NULL, "about to leak memory, CvPlayer::m_paiTransitBonus");
		m_paiTransitBonus = new int [GC.getNumBonusInfos()];
		for (iI = 0; iI < GC.getNumBonusInfos(); iI++)
		{
			m_paiTransitBonus[iI] = 0;
		}

		FAssertMsg(m_paiFreeTraitCount==NULL, "about to leak memory, CvPlayer::m_paiFreeTraitCount");
		m_paiFreeTraitCount = new int [GC.getNumTraitInfos()];
		for (iI = 0; iI < GC.getNumTraitInfos(); iI++)
		{
			m_paiFreeTraitCount[iI] = 0;
		}

		FAssertMsg(m_paiConditionalTraitCount==NULL, "about to leak memory, CvPlayer::m_paiConditionalTraitCount");
		m_paiConditionalTraitCount = new int [GC.getNumTraitInfos()];
		for (iI = 0; iI < GC.getNumTraitInfos(); iI++)
		{
			m_paiConditionalTraitCount[iI] = 0;
		}

		FAssertMsg(m_paiTraitTurns==NULL, "about to leak memory, CvPlayer::m_paiTraitTurns");
		m_paiTraitTurns = new int [GC.getNumTraitInfos()];
		for (iI = 0; iI < GC.getNumTraitInfos(); iI++)
		{
			m_paiTraitTurns[iI] = 0;
		}

		FAssertMsg(m_paiTraitCounter==NULL, "about to leak memory, CvPlayer::m_paiTraitCounter");
		m_paiTraitCounter = new int [GC.getNumTraitInfos()];
		for (iI = 0; iI < GC.getNumTraitInfos(); iI++)
		{
			m_paiTraitCounter[iI] = 0;
		}

		FAssertMsg(m_paiRandomBasicTrait==NULL, "about to leak memory, CvPlayer::m_paiRandomBasicTrait");
		m_paiRandomBasicTrait = new int [GC.getNumTraitInfos()];
		for (iI = 0; iI < GC.getNumTraitInfos(); iI++)
		{
			m_paiRandomBasicTrait[iI] = 0;
		}

		FAssertMsg(m_paiLearnedUnit==NULL, "about to leak memory, CvPlayer::m_paiLearnedUnit");
		m_paiLearnedUnit = new int [GC.getNumUnitClassInfos()];
		for (iI = 0; iI < GC.getNumUnitClassInfos(); iI++)
		{
			m_paiLearnedUnit[iI] = NO_UNIT;
		}

		FAssertMsg(m_paiLearnedBuilding==NULL, "about to leak memory, CvPlayer::m_paiLearnedBuilding");
		m_paiLearnedBuilding = new int [GC.getNumBuildingClassInfos()];
		for (iI = 0; iI < GC.getNumBuildingClassInfos(); iI++)
		{
			m_paiLearnedBuilding[iI] = NO_BUILDING;
		}

		FAssertMsg(m_paiBuildingClassExtraCommerce==NULL, "about to leak memory, CvPlayer::m_paiBuildingClassExtraCommerce");
		m_paiBuildingClassExtraCommerce = new int [GC.getNumBuildingClassInfos() * NUM_COMMERCE_TYPES];
		for (iI = 0; iI < GC.getNumBuildingClassInfos() * NUM_COMMERCE_TYPES; iI++)
		{
			m_paiBuildingClassExtraCommerce[iI] = 0;
		}

		FAssertMsg(m_paiSpecialistTypeExtraCommerce==NULL, "about to leak memory, CvPlayer::m_paiSpecialistTypeExtraCommerce");
		m_paiSpecialistTypeExtraCommerce = new int [GC.getNumSpecialistInfos() * NUM_COMMERCE_TYPES];
		for (iI = 0; iI < GC.getNumSpecialistInfos() * NUM_COMMERCE_TYPES; iI++)
		{
			m_paiSpecialistTypeExtraCommerce[iI] = 0;
		}

		FAssertMsg(m_paiUnitClassTrained==NULL, "about to leak memory, CvPlayer::m_paiUnitClassTrained");
		m_paiUnitClassTrained = new int [GC.getNumUnitClassInfos()];
		for (iI = 0; iI < GC.getNumUnitClassInfos(); iI++)
		{
			m_paiUnitClassTrained[iI] = 0;
		}

		FAssertMsg(m_paiProjectsCreated==NULL, "about to leak memory, CvPlayer::m_paiProjectsCreated");
		m_paiProjectsCreated = new int [GC.getNumProjectInfos()];
		for (iI = 0; iI < GC.getNumProjectInfos(); iI++)
		{
			m_paiProjectsCreated[iI] = 0;
		}

		FAssertMsg(m_paiEraYear==NULL, "about to leak memory, CvPlayer::m_paiEraYear");
		m_paiEraYear = new int [GC.getNumEraInfos()];
		for (iI = 0; iI < GC.getNumEraInfos(); iI++)
		{
			m_paiEraYear[iI] = MIN_INT;
		}

		m_iCivicChangeDepth = 0;
	}
}

// From uninit, at the start
void CvPlayer::uninitTraitWorkshop()
{
	SAFE_DELETE_ARRAY(m_paiBarbarianBonus);
	SAFE_DELETE_ARRAY(m_paiSmuggledBonus);
	SAFE_DELETE_ARRAY(m_paiUnionBonus);
	SAFE_DELETE_ARRAY(m_paiTransitBonus);
	m_bUnionHuman = false;	// before updateHuman of reset
	SAFE_DELETE_ARRAY(m_paiEraYear);
	SAFE_DELETE_ARRAY(m_paiFreeTraitCount);
	m_aeHeldTraits.clear();
	m_bHeldTraitsDirty = true;
	SAFE_DELETE_ARRAY(m_paiConditionalTraitCount);
	SAFE_DELETE_ARRAY(m_paiTraitTurns);
	SAFE_DELETE_ARRAY(m_paiTraitCounter);
	SAFE_DELETE_ARRAY(m_paiRandomBasicTrait);
	SAFE_DELETE_ARRAY(m_paiLearnedUnit);
	SAFE_DELETE_ARRAY(m_paiLearnedBuilding);
	SAFE_DELETE_ARRAY(m_paiBuildingClassExtraCommerce);
	SAFE_DELETE_ARRAY(m_paiSpecialistTypeExtraCommerce);
	SAFE_DELETE_ARRAY(m_paiUnitClassTrained);
	SAFE_DELETE_ARRAY(m_paiProjectsCreated);
}

void CvPlayer::writeTraitWorkshop(FDataStreamBase* pStream)
{
	int iI;

	uint uiFlag = 23;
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

	// The religion of the crusade and the golden ages of setIndependenceMaster (uiFlag 2)
	pStream->Write((int)m_eCrusadeReligion);
	pStream->Write(m_iIndependencePeacePercent);
	pStream->Write(m_iIndependenceCityPercent);
	pStream->Write(m_iIndependenceEliminatePercent);

	// The counts of the Actions (uiFlag 3)
	m_kActionRecords.write(pStream);

	// iDebtTurns of the traits (uiFlag 4)
	pStream->Write(m_bDebt);

	// SmuggleBonuses of the espionage missions (uiFlag 5)
	pStream->Write(GC.getNumBonusInfos(), m_paiSmuggledBonus);

	// The years of the eras for BuildingEraChanges of the traits (uiFlag 6)
	pStream->Write(GC.getNumEraInfos(), m_paiEraYear);

	// The contracts of HireWar of the traits (uiFlag 7)
	pStream->Write((int)m_aHireWars.size());
	for (iI = 0; iI < (int)m_aHireWars.size(); iI++)
	{
		pStream->Write((int)m_aHireWars[iI].eTrait);
		pStream->Write((int)m_aHireWars[iI].eHired);
		pStream->Write((int)m_aHireWars[iI].eTarget);
		pStream->Write(m_aHireWars[iI].iStartTurn);
		pStream->Write(m_aHireWars[iI].iCitiesLeft);
	}

	// The marriages of the traits, also the ones that are over (uiFlag 8)
	pStream->Write((int)m_aMarriages.size());
	for (iI = 0; iI < (int)m_aMarriages.size(); iI++)
	{
		pStream->Write((int)m_aMarriages[iI].eTrait);
		pStream->Write((int)m_aMarriages[iI].eSpouse);
		pStream->Write(m_aMarriages[iI].iStartTurn);
		pStream->Write(m_aMarriages[iI].bActive);
		pStream->Write(m_aMarriages[iI].bExtinct);
	}

	// PyOnFarthestVoyage of the traits (uiFlag 9)
	pStream->Write(m_iFarthestVoyage);

	// PersonalUnion of the traits (uiFlag 10)
	pStream->Write(m_bPersonalUnionDone);
	pStream->Write(m_bUnionHead);
	pStream->Write(m_bUnionHuman);
	pStream->Write(m_bUnionLinked);
	pStream->Write(m_eUnionPlayer);
	pStream->Write(GC.getNumBonusInfos(), m_paiUnionBonus);

	// PyOnTimeZones of the traits (uiFlag 11)
	pStream->Write(m_iTimeZoneRecord);

	// The tributes of PeaceTribute of the traits (uiFlag 12)
	pStream->Write((int)m_aTributes.size());
	for (iI = 0; iI < (int)m_aTributes.size(); iI++)
	{
		pStream->Write((int)m_aTributes[iI].eTrait);
		pStream->Write((int)m_aTributes[iI].ePayer);
		pStream->Write(m_aTributes[iI].iNextTurn);
		pStream->Write(m_aTributes[iI].iPaymentsLeft);
	}

	// JustWar of the traits (uiFlag 13)
	pStream->Write(MAX_TEAMS, m_aiJustWarCauses);

	// The uniques of bStackUniques of the traits (uiFlag 14)
	pStream->Write((int)m_aiStackedUnits.size());
	for (iI = 0; iI < (int)m_aiStackedUnits.size(); iI++)
	{
		pStream->Write(m_aiStackedUnits[iI]);
	}
	pStream->Write((int)m_aiStackedBuildings.size());
	for (iI = 0; iI < (int)m_aiStackedBuildings.size(); iI++)
	{
		pStream->Write(m_aiStackedBuildings[iI]);
	}

	// The projects created, for iStockPerEra and iCostGrowthPercent of the projects (uiFlag 15)
	pStream->Write(GC.getNumProjectInfos(), m_paiProjectsCreated);

	// The sea zones of TimeZones (uiFlag 16)
	pStream->Write(m_iSeaZonesVisited);

	// The rights of Commander of the traits (uiFlag 17)
	pStream->Write(m_iCommanderRights);

	// The level of CombatLevel (uiFlag 18)
	pStream->Write(m_iCombatLevelGenerals);
	pStream->Write(m_iCombatLevelGeneralsNoRight);

	// The cities given back (uiFlag 19)
	pStream->Write((int)m_aszLiberatedCities.size());
	for (iI = 0; iI < (int)m_aszLiberatedCities.size(); iI++)
	{
		pStream->WriteString(m_aszLiberatedCities[iI]);
	}

	// The levels of CombatLevel from the Actions (uiFlag 20)
	pStream->Write(m_iActionCombatLevel);

	// The foreign cities on the trade routes when a war began (uiFlag 21)
	pStream->Write((int)m_aWarTradeCities.size());
	for (iI = 0; iI < (int)m_aWarTradeCities.size(); iI++)
	{
		pStream->Write(m_aWarTradeCities[iI].eOwner);
		pStream->Write(m_aWarTradeCities[iI].iID);
	}

	// TransitTrade of the traits (uiFlag 22)
	pStream->Write(m_iTransitTradeGold);
	pStream->Write(GC.getNumBonusInfos(), m_paiTransitBonus);
	pStream->Write(MAX_PLAYERS, m_aiPresenceAttitude);	// Presences of the promotions
	pStream->Write(MAX_PLAYERS, m_aiPresenceAttitudeDecay);

	// IncomingTradeRoutes of the traits (uiFlag 23)
	pStream->Write(m_iIncomingTradeGold);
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

	// The religion of the crusade and the golden ages of setIndependenceMaster
	if (uiFlag > 1)
	{
		pStream->Read(&iValue);
		m_eCrusadeReligion = (ReligionTypes)iValue;
		pStream->Read(&m_iIndependencePeacePercent);
		pStream->Read(&m_iIndependenceCityPercent);
		pStream->Read(&m_iIndependenceEliminatePercent);
	}

	// The counts of the Actions
	if (uiFlag > 2)
	{
		m_kActionRecords.read(pStream);
	}

	// iDebtTurns of the traits
	if (uiFlag > 3)
	{
		pStream->Read(&m_bDebt);
	}

	// SmuggleBonuses of the espionage missions
	if (uiFlag > 4)
	{
		pStream->Read(GC.getNumBonusInfos(), m_paiSmuggledBonus);
	}

	// The years of the eras for BuildingEraChanges of the traits. In an older save the eras of the past do not count
	if (uiFlag > 5)
	{
		pStream->Read(GC.getNumEraInfos(), m_paiEraYear);
	}

	// The contracts of HireWar of the traits
	if (uiFlag > 6)
	{
		int iNumHireWars = 0;
		CvHireWar kHireWar;

		pStream->Read(&iNumHireWars);
		for (iI = 0; iI < iNumHireWars; iI++)
		{
			pStream->Read(&iValue);
			kHireWar.eTrait = (TraitTypes)iValue;
			pStream->Read(&iValue);
			kHireWar.eHired = (TeamTypes)iValue;
			pStream->Read(&iValue);
			kHireWar.eTarget = (TeamTypes)iValue;
			pStream->Read(&kHireWar.iStartTurn);
			pStream->Read(&kHireWar.iCitiesLeft);
			m_aHireWars.push_back(kHireWar);
		}
	}

	// The marriages of the traits
	if (uiFlag > 7)
	{
		int iNumMarriages = 0;
		CvMarriage kMarriage;

		pStream->Read(&iNumMarriages);
		for (iI = 0; iI < iNumMarriages; iI++)
		{
			pStream->Read(&iValue);
			kMarriage.eTrait = (TraitTypes)iValue;
			pStream->Read(&iValue);
			kMarriage.eSpouse = (PlayerTypes)iValue;
			pStream->Read(&kMarriage.iStartTurn);
			pStream->Read(&kMarriage.bActive);
			pStream->Read(&kMarriage.bExtinct);
			m_aMarriages.push_back(kMarriage);
		}
	}

	// PyOnFarthestVoyage of the traits
	if (uiFlag > 8)
	{
		pStream->Read(&m_iFarthestVoyage);
	}

	// PersonalUnion of the traits
	if (uiFlag > 9)
	{
		pStream->Read(&m_bPersonalUnionDone);
		pStream->Read(&m_bUnionHead);
		pStream->Read(&m_bUnionHuman);
		pStream->Read(&m_bUnionLinked);
		pStream->Read((int*)&m_eUnionPlayer);
		pStream->Read(GC.getNumBonusInfos(), m_paiUnionBonus);
		updateHuman();
	}

	// PyOnTimeZones of the traits
	if (uiFlag > 10)
	{
		pStream->Read(&m_iTimeZoneRecord);
	}

	// The tributes of PeaceTribute of the traits
	if (uiFlag > 11)
	{
		int iNumTributes = 0;
		CvTribute kTribute;

		pStream->Read(&iNumTributes);
		for (iI = 0; iI < iNumTributes; iI++)
		{
			pStream->Read(&iValue);
			kTribute.eTrait = (TraitTypes)iValue;
			pStream->Read(&iValue);
			kTribute.ePayer = (PlayerTypes)iValue;
			pStream->Read(&kTribute.iNextTurn);
			pStream->Read(&kTribute.iPaymentsLeft);
			m_aTributes.push_back(kTribute);
		}
	}

	// JustWar of the traits
	if (uiFlag > 12)
	{
		pStream->Read(MAX_TEAMS, m_aiJustWarCauses);
	}

	// The uniques of bStackUniques of the traits
	if (uiFlag > 13)
	{
		int iNumStacked = 0;

		pStream->Read(&iNumStacked);
		for (iI = 0; iI < iNumStacked; iI++)
		{
			pStream->Read(&iValue);
			m_aiStackedUnits.push_back(iValue);
		}
		pStream->Read(&iNumStacked);
		for (iI = 0; iI < iNumStacked; iI++)
		{
			pStream->Read(&iValue);
			m_aiStackedBuildings.push_back(iValue);
		}
	}
	if (uiFlag > 14)
	{
		pStream->Read(GC.getNumProjectInfos(), m_paiProjectsCreated);
	}

	// The sea zones of TimeZones
	if (uiFlag > 15)
	{
		pStream->Read(&m_iSeaZonesVisited);
	}

	// The rights of Commander of the traits
	if (uiFlag > 16)
	{
		pStream->Read(&m_iCommanderRights);
	}

	// The level of CombatLevel
	if (uiFlag > 17)
	{
		pStream->Read(&m_iCombatLevelGenerals);
		pStream->Read(&m_iCombatLevelGeneralsNoRight);
	}

	// The cities given back
	if (uiFlag > 18)
	{
		CvWString szName;
		int iCount;

		pStream->Read(&iCount);
		for (iI = 0; iI < iCount; iI++)
		{
			pStream->ReadString(szName);
			m_aszLiberatedCities.push_back(szName);
		}
	}

	// The levels of CombatLevel from the Actions
	if (uiFlag > 19)
	{
		pStream->Read(&m_iActionCombatLevel);
	}

	// The foreign cities on the trade routes when a war began
	if (uiFlag > 20)
	{
		IDInfo kCity;
		int iCount;

		pStream->Read(&iCount);
		for (iI = 0; iI < iCount; iI++)
		{
			pStream->Read((int*)&kCity.eOwner);
			pStream->Read(&kCity.iID);
			m_aWarTradeCities.push_back(kCity);
		}
	}

	// TransitTrade of the traits
	if (uiFlag > 21)
	{
		pStream->Read(&m_iTransitTradeGold);
		pStream->Read(GC.getNumBonusInfos(), m_paiTransitBonus);
		pStream->Read(MAX_PLAYERS, m_aiPresenceAttitude);	// Presences of the promotions
		pStream->Read(MAX_PLAYERS, m_aiPresenceAttitudeDecay);
	}

	// IncomingTradeRoutes of the traits
	if (uiFlag > 22)
	{
		pStream->Read(&m_iIncomingTradeGold);
	}

	// Not saved: the traits held and the time zones with a city are counted again
	m_bHeldTraitsDirty = true;
	m_bCityTimeZonesDirty = true;
}


// --- CvCity

// From the constructor, before reset: the arrays of a fixed size and the pointers
void CvCity::constructTraitWorkshop()
{
	m_aiDynamicBuildingYield = new int[NUM_YIELD_TYPES];
	m_aiAngryYield = new int[NUM_YIELD_TYPES];
	m_aiUnhealthyYield = new int[NUM_YIELD_TYPES];
	m_aiAngryCommerce = new int[NUM_COMMERCE_TYPES];
	m_aiUnhealthyCommerce = new int[NUM_COMMERCE_TYPES];

	m_paiAbsorbedBonus = NULL;	// added by Trait Workshop
	m_paiBuildingChangeSpecialist = NULL;
}

// From the destructor, at the end
void CvCity::destructTraitWorkshop()
{
	SAFE_DELETE_ARRAY(m_aiDynamicBuildingYield);
	SAFE_DELETE_ARRAY(m_aiAngryYield);
	SAFE_DELETE_ARRAY(m_aiUnhealthyYield);
	SAFE_DELETE_ARRAY(m_aiAngryCommerce);
	SAFE_DELETE_ARRAY(m_aiUnhealthyCommerce);
}

// From reset, after the arrays of BtS. The arrays that depend on the numbers of the infos are made only after the
// constructor, as in BtS
void CvCity::resetTraitWorkshop(bool bConstructorCall)
{
	int iI;

	m_iPlotRadius = CITY_PLOTS_DEFAULT_RADIUS;
	m_iImprovementProduction = 0;
	m_eFormerCapitalOwner = NO_PLAYER;
	m_bAcquiredByConquest = false;
	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		m_abCededBy[iI] = false;	// JustWar of the traits (added by Trait Workshop)
	}
	m_iAqueductSourceX = INVALID_PLOT_COORD;	// added by Trait Workshop
	m_iAqueductSourceY = INVALID_PLOT_COORD;	// added by Trait Workshop
	m_bAqueductFreshWater = false;	// added by Trait Workshop
	m_iFreshWaterEffect = 0;	// added by Trait Workshop
	m_iProductionTarget = -1;	// added by Trait Workshop
	m_iSharedFood = 0;	// added by Trait Workshop: FoodSharing of the traits
	m_bSharedFoodFixed = false;
	m_bSharedFoodWanted = false;
	m_eBesieger = NO_PLAYER;	// added by Trait Workshop: Siege of the traits
	m_iSiegeTurns = 0;
	m_iCultureRange = NO_CULTURELEVEL;
	m_eHurriedUnit = NO_UNIT;
	m_eHurriedUnitHurry = NO_HURRY;
	m_eRevealedWonderProduction = NO_BUILDING;
	m_kActionRecords.clear();	// added by Trait Workshop

	for (iI = 0; iI < NUM_YIELD_TYPES; iI++)
	{
		m_aiDynamicBuildingYield[iI] = 0;
		m_aiAngryYield[iI] = 0;
		m_aiUnhealthyYield[iI] = 0;
		m_aiBonusCountYield[iI] = 0;	// added by Trait Workshop
	}

	for (iI = 0; iI < NUM_COMMERCE_TYPES; iI++)
	{
		m_aiAngryCommerce[iI] = 0;
		m_aiUnhealthyCommerce[iI] = 0;
	}

	if (!bConstructorCall)
	{
		m_paiAbsorbedBonus = new int[GC.getNumBonusInfos()];	// added by Trait Workshop
		for (iI = 0; iI < GC.getNumBonusInfos(); iI++)
		{
			m_paiAbsorbedBonus[iI] = 0;
		}

		m_paiBuildingChangeSpecialist = new int[GC.getNumSpecialistInfos()];
		for (iI = 0; iI < GC.getNumSpecialistInfos(); iI++)
		{
			m_paiBuildingChangeSpecialist[iI] = 0;
		}
	}
}

// From uninit, at the start
void CvCity::uninitTraitWorkshop()
{
	SAFE_DELETE_ARRAY(m_paiAbsorbedBonus);	// added by Trait Workshop
	SAFE_DELETE_ARRAY(m_paiBuildingChangeSpecialist);
}

void CvCity::writeTraitWorkshop(FDataStreamBase* pStream)
{
	uint uiFlag = 7;	// 7: Siege of the traits, 6: the players that gave the city away, 5: FoodSharing of the traits, 4: ProductionTransfer of the processes, 3: the fresh water of the CityEffects, 2: the counts of the Actions of the buildings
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

	// The counts of the Actions of the buildings
	m_kActionRecords.write(pStream);

	// bFreshWater and bAddsFreshWater of the CityEffects of the traits (uiFlag 3)
	pStream->Write(m_iFreshWaterEffect);

	// ProductionTransfer of the processes (uiFlag 4)
	pStream->Write(m_iProductionTarget);

	// FoodSharing of the traits (uiFlag 5)
	pStream->Write(m_bSharedFoodWanted);

	// The players that gave the city away, for JustWar of the traits (uiFlag 6)
	pStream->Write(MAX_PLAYERS, m_abCededBy);

	// Siege of the traits (uiFlag 7)
	pStream->Write(m_eBesieger);
	pStream->Write(m_iSiegeTurns);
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

	// uiFlag < 2: saved before the counts of the Actions of the buildings existed
	if (uiFlag > 1)
	{
		m_kActionRecords.read(pStream);
	}

	// uiFlag < 3: saved before bFreshWater of the CityEffects existed. The start of the turn counts it
	if (uiFlag > 2)
	{
		pStream->Read(&m_iFreshWaterEffect);
	}

	// ProductionTransfer of the processes
	if (uiFlag > 3)
	{
		pStream->Read(&m_iProductionTarget);
	}

	// FoodSharing of the traits
	if (uiFlag > 4)
	{
		pStream->Read(&m_bSharedFoodWanted);
	}

	// The players that gave the city away, for JustWar of the traits
	if (uiFlag > 5)
	{
		pStream->Read(MAX_PLAYERS, m_abCededBy);
	}

	// Siege of the traits
	if (uiFlag > 6)
	{
		pStream->Read((int*)&m_eBesieger);
		pStream->Read(&m_iSiegeTurns);
	}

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

// From reset, after the unit type: the bonus affinities come from the unit type
void CvUnit::resetTraitWorkshop()
{
	m_iCombatPercentInBorders = 0;
	m_iCombatPercentOverseas = 0;
	m_iCombatPercentForeignTerritory = 0;
	m_iFlatlandCombatPercent = 0;
	m_iFlatlandWithdrawal = 0;
	m_iCoastalCombatPercent = 0;
	m_iBarbarianCombatPercent = 0;
	m_iOtherReligionCombatPercent = 0;
	m_iStateReligionCityAttack = 0;
	m_iConqueredCityAttack = 0;
	m_iRivalTerritoryCount = 0;
	m_iRiverNavigationCount = 0;
	m_iRiverAttackCount = 0;
	m_iForcedLaborCount = 0;
	m_iConstructionCount = 0;
	m_iConstructionWorkRate = 0;
	m_iFreeEmbarkCount = 0;
	m_iBuildingCombatCount = 0;
	m_iEncirclementCount = 0;
	m_iFacingCount = 0;
	m_iFacingFrontPercent = 0;
	m_iFacingSidePercent = 0;
	m_iFacingRearPercent = 0;
	m_iBonusCombatCount = 0;
	m_iCivicCombatCount = 0;
	m_iAttackFromPlotCount = 0;
	m_iWarWearinessCombatPercent = 0;
	m_iWarWearinessCombatMaxPercent = 0;
	m_iStrongerEnemyCombatPercent = 0;
	m_iFormerMasterCombatPercent = 0;
	m_iRevengeCombatPercent = 0;
	m_iJustWarCombatPercent = 0;	// JustWar of the promotions (added by Trait Workshop)
	m_iDefenseCombatPercent = 0;
	m_iTechGapPerTech = 0;
	m_iTechGapPerTechCost = 0;
	m_iTechGapMaxPercent = 0;
	m_iAttitudeCombatCount = 0;
	m_iPresenceCount = 0;
	m_iAnarchyCombatPercent = 0;
	m_iGoldenAgeCombatPercent = 0;
	m_iNoDamagePenaltyCount = 0;
	m_iAIControlCount = 0;
	m_iHiddenNationalityCount = 0;
	m_iMoveStopCount = 0;
	m_iDuration = 0;
	m_iDelayedSpell = NO_SPELL;
	m_bHasCasted = false;
	m_bInSetup = false;
	m_kActionRecords.clear();

	// BonusAffinities of the unit type (added by Trait Workshop); setHasPromotion adds those of the promotions
	m_aiBonusAffinity.clear();
	if (NO_UNIT != m_eUnitType)
	{
		for (int iAffinityBonus = 0; iAffinityBonus < GC.getNumBonusInfos(); iAffinityBonus++)
		{
			changeBonusAffinity((BonusTypes)iAffinityBonus, m_pUnitInfo->getBonusAffinity(iAffinityBonus));
		}
	}
}

void CvUnit::writeTraitWorkshop(FDataStreamBase* pStream)
{
	uint uiFlag = 2;	// 2: the counts of the Actions
	pStream->Write(uiFlag);		// flag of the block

	// Spells
	pStream->Write(m_bHasCasted);
	pStream->Write(m_iDuration);
	pStream->Write(m_iDelayedSpell);

	// The counts of the Actions (uiFlag 2)
	m_kActionRecords.write(pStream);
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

	// The counts of the Actions
	if (uiFlag > 1)
	{
		m_kActionRecords.read(pStream);
	}

	// Not saved: the values of the promotions that setHasPromotion keeps
	updatePromotionCounts();
}


// --- CvPlot

// From reset
void CvPlot::resetTraitWorkshop()
{
	m_iTransformProgress = 0;	// added by Trait Workshop
	m_iAqueductCount = 0;	// added by Trait Workshop
	m_iFreshWaterAqueductCount = 0;	// added by Trait Workshop
	m_iLabyrinthWalls = 0;	// added by Trait Workshop
	m_eOccupier = NO_PLAYER;	// added by Trait Workshop
	m_iOccupationTurns = 0;	// added by Trait Workshop
	m_iOccupationUnheldTurns = 0;	// added by Trait Workshop
	m_iFollowedBorders = 0;	// added by Trait Workshop
	m_eOutpostPlayer = NO_PLAYER;	// added by Trait Workshop
}

void CvPlot::writeTraitWorkshop(FDataStreamBase* pStream)
{
	uint uiFlag = 5;
	pStream->Write(uiFlag);		// flag of the block

	// Transform of the improvements; Water/LongAqueduct of the traits; the walls of the labyrinth
	pStream->Write(m_iTransformProgress);
	pStream->Write(m_iAqueductCount);
	pStream->Write(m_iFreshWaterAqueductCount);
	pStream->Write(m_iLabyrinthWalls);

	// Borders/Occupation of the traits
	pStream->Write(m_eOccupier);
	pStream->Write(m_iOccupationTurns);
	pStream->Write(m_iOccupationUnheldTurns);

	// Borders/Follow of the traits
	pStream->Write(m_iFollowedBorders);

	// Outpost of the improvements
	pStream->Write(m_eOutpostPlayer);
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

	// Borders/Occupation of the traits
	if (uiFlag > 1)
	{
		pStream->Read((int*)&m_eOccupier);
		pStream->Read(&m_iOccupationTurns);
	}
	if (uiFlag > 2)
	{
		pStream->Read(&m_iOccupationUnheldTurns);
	}

	// Borders/Follow of the traits
	if (uiFlag > 3)
	{
		pStream->Read(&m_iFollowedBorders);
	}

	// Outpost of the improvements
	if (uiFlag > 4)
	{
		pStream->Read((int*)&m_eOutpostPlayer);
	}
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

	updateLaws();	// from the outcomes of the votes, read before (CvLaws.cpp)
}


// --- CvMap

// From reset, after the wrapping of the map
void CvMap::resetTraitWorkshop()
{
	// Regions (added by Trait Workshop)
	m_bRegionsCalculated = false;
	m_aiPlotRegion.clear();
	m_abRegionNewWorld.clear();

	// Mountain ranges (added by Trait Workshop)
	m_bPeakRangesCalculated = false;
	m_aiPlotPeakRange.clear();
	m_aiPeakRangeTunnels.clear();

	m_bUpdatingFollowedBorders = false;	// Borders/Follow of the traits (added by Trait Workshop)

	// MapWrap of the traits (added by Trait Workshop): the wrapping the map is made with stays under the traits gained later
	m_bBaseWrapX = m_bWrapX;
	m_bBaseWrapY = m_bWrapY;
	m_bExtraWrapX = false;	// the edges and the ice of Python
	m_bExtraWrapY = false;
	m_bExtraMeltIce = false;

	// MapWrap/bMeltIce of the traits (added by Trait Workshop)
	m_bIceMelted = false;
	m_aiMeltedIcePlots.clear();
	m_aiMeltedIceFeatures.clear();
	m_aiMeltedIceVarieties.clear();

	// MapWrap/bOwnerWrapX, bOwnerWrapY of the traits (added by Trait Workshop)
	int iI;
	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		m_abUnitsWrapX[iI] = false;
		m_abUnitsWrapY[iI] = false;
	}
	m_bAnyUnitsWrapX = false;
	m_bAnyUnitsWrapY = false;
}

void CvMap::writeTraitWorkshop(FDataStreamBase* pStream)
{
	int iI;

	uint uiFlag = 3;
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

	// The edges and the ice of Python (uiFlag 2)
	pStream->Write(m_bExtraWrapX);
	pStream->Write(m_bExtraWrapY);
	pStream->Write(m_bExtraMeltIce);

	// MapWrap/bOwnerWrapX, bOwnerWrapY of the traits (uiFlag 3)
	pStream->Write(MAX_PLAYERS, m_abUnitsWrapX);
	pStream->Write(MAX_PLAYERS, m_abUnitsWrapY);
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

	// The edges and the ice of Python
	if (uiFlag > 1)
	{
		pStream->Read(&m_bExtraWrapX);
		pStream->Read(&m_bExtraWrapY);
		pStream->Read(&m_bExtraMeltIce);
	}

	// MapWrap/bOwnerWrapX, bOwnerWrapY of the traits
	if (uiFlag > 2)
	{
		pStream->Read(MAX_PLAYERS, m_abUnitsWrapX);
		pStream->Read(MAX_PLAYERS, m_abUnitsWrapY);
		updateAnyUnitsWrap();
	}
}
