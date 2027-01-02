// CyTraitWorkshop.cpp (added by Trait Workshop)
//
// The functions that Trait Workshop adds to the Python classes of BtS (CyPlayer, CyCity, CyUnit, CyPlot, CyMap, CyTeam,
// CyGame and CyGameTextMgr), moved out of their files. They are registered in the Cy*Interface*.cpp files.

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvArea.h"
#include "CvArtFileMgr.h"
#include "CvCity.h"
#include "CvDLLInterfaceIFaceBase.h"
#include "CvDLLPythonIFaceBase.h"
#include "CvDLLWidgetData.h"
#include "CvGameAI.h"
#include "CvGameCoreUtils.h"
#include "CvGameTextMgr.h"
#include "CvInfos.h"
#include "CvInitCore.h"
#include "CvMap.h"
#include "CvPlayerAI.h"
#include "CvPlot.h"
#include "CvSelectionGroup.h"
#include "CvTeamAI.h"
#include "CvUnit.h"
#include "CyArea.h"
#include "CyCity.h"
#include "CyGame.h"
#include "CyGameTextMgr.h"
#include "CyMap.h"
#include "CyPlayer.h"
#include "CyPlot.h"
#include "CySelectionGroup.h"
#include "CyTeam.h"
#include "CyUnit.h"

int CyPlayer::getSummonDuration()
{
	return m_pPlayer ? m_pPlayer->getSummonDuration() : -1;
}

int CyPlayer::getNewCityPopulation()
{
	return m_pPlayer ? m_pPlayer->getNewCityPopulation() : -1;
}

bool CyPlayer::isNewCityStateReligion()
{
	return m_pPlayer ? m_pPlayer->isNewCityStateReligion() : false;
}

int CyPlayer::getGoldenAgeGreatPeopleRateModifier()
{
	return m_pPlayer ? m_pPlayer->getGoldenAgeGreatPeopleRateModifier() : -1;
}

int CyPlayer::getCapitalBuildingProductionModifier()
{
	return m_pPlayer ? m_pPlayer->getCapitalBuildingProductionModifier() : -1;
}

int CyPlayer::getPillageGoldModifier()
{
	return m_pPlayer ? m_pPlayer->getPillageGoldModifier() : -1;
}

int CyPlayer::getCityCaptureGoldModifier()
{
	return m_pPlayer ? m_pPlayer->getCityCaptureGoldModifier() : -1;
}

int CyPlayer::getNewCityCultureLevel()
{
	return m_pPlayer ? m_pPlayer->getNewCityCultureLevel() : -1;
}

int CyPlayer::getFeatureRouteType(int /*FeatureTypes*/ eFeature)
{
	return m_pPlayer ? m_pPlayer->getFeatureRouteType((FeatureTypes)eFeature) : -1;
}

int CyPlayer::getUnitCostModifier()
{
	return m_pPlayer ? m_pPlayer->getUnitCostModifier() : 0;
}

int CyPlayer::getBuildingCostModifier()
{
	return m_pPlayer ? m_pPlayer->getBuildingCostModifier() : 0;
}

int CyPlayer::getNumWorldWonders()
{
	return m_pPlayer ? m_pPlayer->getNumWorldWonders() : -1;
}

int CyPlayer::getGoldInterest()
{
	return m_pPlayer ? m_pPlayer->getGoldInterest() : 0;
}

// iDebtTurns of the traits (added by Trait Workshop)
int CyPlayer::getDebtLimit()
{
	return m_pPlayer ? m_pPlayer->getDebtLimit() : 0;
}

// iNonAggressionTurns and ProvokeWar of the traits (added by Trait Workshop)
int CyPlayer::getNonAggressionTurns(int /*PlayerTypes*/ ePlayer)
{
	return (m_pPlayer && ePlayer > NO_PLAYER && ePlayer < MAX_PLAYERS) ? m_pPlayer->getNonAggressionTurns((PlayerTypes)ePlayer) : 0;
}

bool CyPlayer::canProvokeWar(int /*PlayerTypes*/ eTarget)
{
	return (m_pPlayer && eTarget > NO_PLAYER && eTarget < MAX_PLAYERS) ? m_pPlayer->canProvokeWar((PlayerTypes)eTarget) : false;
}

void CyPlayer::provokeWar(int /*PlayerTypes*/ eTarget)
{
	if (m_pPlayer && eTarget > NO_PLAYER && eTarget < MAX_PLAYERS)
	{
		m_pPlayer->provokeWar((PlayerTypes)eTarget);
	}
}

// The text key of the option of the talk, a wide string as getNameKey (the arguments of the user comments)
std::wstring CyPlayer::getProvokeWarOptionKey()
{
	return m_pPlayer ? CvWString(m_pPlayer->getProvokeWarText(false)) : std::wstring();
}

// HireWar and Deals/bReexport and BuildingCosts of the traits (added by Trait Workshop)
int CyPlayer::getHireWarPriceModifier()
{
	return m_pPlayer ? m_pPlayer->getHireWarPriceModifier() : 0;
}

int CyPlayer::getHireWarCitiesLeft(int /*TeamTypes*/ eHired, int /*TeamTypes*/ eTarget)
{
	return m_pPlayer ? m_pPlayer->getHireWarCitiesLeft((TeamTypes)eHired, (TeamTypes)eTarget) : 0;
}

// Marriage of the traits (added by Trait Workshop)
bool CyPlayer::canMarry(int /*PlayerTypes*/ ePlayer)
{
	return (m_pPlayer && ePlayer > NO_PLAYER && ePlayer < MAX_PLAYERS) ? m_pPlayer->canMarry((PlayerTypes)ePlayer) : false;
}

bool CyPlayer::isMarried(int /*PlayerTypes*/ ePlayer)
{
	return (m_pPlayer && ePlayer > NO_PLAYER && ePlayer < MAX_PLAYERS) ? m_pPlayer->isMarried((PlayerTypes)ePlayer) : false;
}

int CyPlayer::getMarriageTurns(int /*PlayerTypes*/ ePlayer)
{
	return (m_pPlayer && ePlayer > NO_PLAYER && ePlayer < MAX_PLAYERS) ? m_pPlayer->getMarriageTurns((PlayerTypes)ePlayer) : 0;
}

// PeaceTribute of the traits (added by Trait Workshop)
int CyPlayer::getTributePaymentsLeft(int /*PlayerTypes*/ ePayer)
{
	return m_pPlayer ? m_pPlayer->getTributePaymentsLeft((PlayerTypes)ePayer) : 0;
}

int CyPlayer::getTributeTurnsLeft(int /*PlayerTypes*/ ePayer)
{
	return m_pPlayer ? m_pPlayer->getTributeTurnsLeft((PlayerTypes)ePayer) : 0;
}

int CyPlayer::getTributeWarSuccessLeft(int /*TeamTypes*/ eTeam)
{
	return (m_pPlayer && eTeam > NO_TEAM && eTeam < MAX_TEAMS) ? m_pPlayer->getTributeWarSuccessLeft((TeamTypes)eTeam) : -1;
}

// JustWar of the traits (added by Trait Workshop)
bool CyPlayer::hasJustWarTrait()
{
	return m_pPlayer ? m_pPlayer->hasTraitFlag(&CvTraitInfo::isJustWar) : false;
}

int CyPlayer::getJustWarCauses(int /*TeamTypes*/ eTeam)
{
	return m_pPlayer ? m_pPlayer->calculateJustWarCauses((TeamTypes)eTeam) : 0;
}

bool CyPlayer::isJustWar(int /*TeamTypes*/ eTeam)
{
	return m_pPlayer ? m_pPlayer->isJustWar((TeamTypes)eTeam) : false;
}

int CyPlayer::getJustWarCombatPercent(int /*TeamTypes*/ eTeam)
{
	return m_pPlayer ? m_pPlayer->getJustWarCombatPercent((TeamTypes)eTeam) : 0;
}

std::wstring CyPlayer::getJustWarCausesText(int /*TeamTypes*/ eTeam)
{
	return m_pPlayer ? m_pPlayer->getJustWarCausesText((TeamTypes)eTeam) : std::wstring();
}

int CyPlayer::getNumTimeZones()
{
	return (m_pPlayer ? m_pPlayer->getNumTimeZones() : 0);
}

int CyPlayer::getTimeZone(int iX)
{
	return (m_pPlayer ? m_pPlayer->getTimeZone(iX) : -1);
}

bool CyPlayer::isCityTimeZone(int iZone)
{
	return (m_pPlayer ? m_pPlayer->isCityTimeZone(iZone) : false);
}

bool CyPlayer::isSeaTimeZone(int iZone)
{
	return (m_pPlayer ? m_pPlayer->isSeaTimeZone(iZone) : false);
}

bool CyPlayer::isTimeZoneHeld(int iZone)
{
	return (m_pPlayer ? m_pPlayer->isTimeZoneHeld(iZone) : false);
}

int CyPlayer::getNumCityTimeZones()
{
	return (m_pPlayer ? m_pPlayer->getNumCityTimeZones() : 0);
}

int CyPlayer::getTimeZoneRecord()
{
	return (m_pPlayer ? m_pPlayer->getTimeZoneRecord() : 0);
}

bool CyPlayer::isFoundInOcean()
{
	return (m_pPlayer ? m_pPlayer->isFoundInOcean() : false);
}

bool CyPlayer::isNoInlandCities()
{
	return (m_pPlayer ? m_pPlayer->isNoInlandCities() : false);
}

int CyPlayer::getFarthestVoyage()
{
	return (m_pPlayer ? m_pPlayer->getFarthestVoyage() : 0);
}

// The named Actions of a trait as goals, for the screen of bActionProgressScreen (CvActionList::getGoals)
python::list CyPlayer::getTraitActionGoals(int /*TraitTypes*/ eTrait, bool bDetails)
{
	python::list kList;
	std::vector<CvActionGoal> aGoals;
	int iI, iJ;

	if (m_pPlayer == NULL || eTrait < 0 || eTrait >= GC.getNumTraitInfos())
	{
		return kList;
	}

	GC.getTraitInfo((TraitTypes)eTrait).getActions().getGoals(*m_pPlayer, aGoals, bDetails);
	for (iI = 0; iI < (int)aGoals.size(); iI++)
	{
		const CvActionGoal& kGoal = aGoals[iI];
		python::list kTraits;

		for (iJ = 0; iJ < (int)kGoal.aiTraits.size(); iJ++)
		{
			kTraits.append(kGoal.aiTraits[iJ]);
		}
		kList.append(python::make_tuple(std::wstring(gDLL->getText(kGoal.szName.GetCString())), kGoal.bDone, kGoal.iCount, kGoal.iNeeded, kGoal.bPercent, kGoal.bFinal,
			kTraits, std::wstring(kGoal.szReward), std::wstring(kGoal.szHelp)));
	}

	return kList;
}

int CyPlayer::getUnionPlayer()
{
	return (m_pPlayer ? m_pPlayer->getUnionPlayer() : NO_PLAYER);
}

bool CyPlayer::isUnionHead()
{
	return (m_pPlayer ? m_pPlayer->isUnionHead() : false);
}

bool CyPlayer::isUnionHuman()
{
	return (m_pPlayer ? m_pPlayer->isUnionHuman() : false);
}

bool CyPlayer::isUnionLinked()
{
	return (m_pPlayer ? m_pPlayer->isUnionLinked() : false);
}

int CyPlayer::getUnionBonus(int /*BonusTypes*/ eBonus)
{
	return (m_pPlayer ? m_pPlayer->getUnionBonus((BonusTypes)eBonus) : 0);
}

int CyPlayer::getTransitTradeGold()
{
	return (m_pPlayer ? m_pPlayer->getTransitTradeGold() : 0);
}

int CyPlayer::getIncomingTradeGold()
{
	return (m_pPlayer ? m_pPlayer->getIncomingTradeGold() : 0);
}

int CyPlayer::getTransitBonus(int /*BonusTypes*/ eBonus)
{
	return (m_pPlayer ? m_pPlayer->getTransitBonus((BonusTypes)eBonus) : 0);
}

int CyPlayer::getPresenceAttitude(int /*PlayerTypes*/ ePlayer)
{
	return (m_pPlayer ? m_pPlayer->getPresenceAttitude((PlayerTypes)ePlayer) : 0);
}

bool CyPlayer::AI_isWillingToTalk(int /*PlayerTypes*/ ePlayer)
{
	return ((m_pPlayer && ePlayer >= 0 && ePlayer < MAX_PLAYERS && ePlayer != m_pPlayer->getID()) ? GET_PLAYER(m_pPlayer->getID()).AI_isWillingToTalk((PlayerTypes)ePlayer) : false);
}

int CyUnit::getPresenceCombatPercent()
{
	return (m_pUnit ? m_pUnit->getPresenceCombatPercent() : 0);
}

int CyUnit::getPresenceCityAttackPercent(CyCity* pCity)
{
	return ((m_pUnit && pCity) ? m_pUnit->getPresenceCityAttackPercent(pCity->getCity()) : 0);
}

int CyCity::getPresenceMilitaryProductionModifier()
{
	return (m_pCity ? m_pCity->getPresenceMilitaryProductionModifier() : 0);
}

// ExtraTrainedUnits of the traits and the buildings
int CyCity::getNextExtraTrainedUnits(int /*UnitTypes*/ eUnit)
{
	return (m_pCity ? m_pCity->getNextExtraTrainedUnits((UnitTypes)eUnit) : 0);
}

int CyCity::getExtraTrainedUnitsPercent(int /*UnitTypes*/ eUnit)
{
	return (m_pCity ? m_pCity->getExtraTrainedUnitsPercent((UnitTypes)eUnit) : 0);
}

bool CyPlayer::isReexport()
{
	return m_pPlayer ? m_pPlayer->isReexport() : false;
}

int CyPlayer::getBuildingProductionCost(int /*BuildingTypes*/ eBuilding)
{
	return (m_pPlayer && eBuilding >= 0 && eBuilding < GC.getNumBuildingInfos()) ? m_pPlayer->getBuildingProductionCost((BuildingTypes)eBuilding) : -1;
}

// The number of the resource brought home by the missions with SmuggleBonuses (added by Trait Workshop)
int CyPlayer::getSmuggledBonus(int /*BonusTypes*/ eBonus)
{
	return m_pPlayer ? m_pPlayer->getSmuggledBonus((BonusTypes)eBonus) : 0;
}

// ProductionTransfer of the processes (added by Trait Workshop): the % that a city of the player sends now
int CyPlayer::getProductionTransferPercent(int /*ProcessTypes*/ iProcess)
{
	return ((m_pPlayer != NULL && iProcess >= 0 && iProcess < GC.getNumProcessInfos()) ? m_pPlayer->getProductionTransferPercent((ProcessTypes)iProcess) : 0);
}

// PrereqOrTraits of the process (added by Trait Workshop): empty, or the player has one of the traits
bool CyPlayer::isProcessTraitAllowed(int /*ProcessTypes*/ iProcess)
{
	return ((m_pPlayer != NULL && iProcess >= 0 && iProcess < GC.getNumProcessInfos()) ? m_pPlayer->isProcessTraitAllowed((ProcessTypes)iProcess) : false);
}

int CyPlayer::getPeaceAngerPercentAnger()
{
	return m_pPlayer ? m_pPlayer->getPeaceAngerPercentAnger() : 0;
}

int CyPlayer::getCultureVictoryCities(int /*VictoryTypes*/ eVictory)
{
	return m_pPlayer ? m_pPlayer->getCultureVictoryCities((VictoryTypes)eVictory) : 0;
}

int CyPlayer::getCultureVictoryThreshold(int /*VictoryTypes*/ eVictory)
{
	return m_pPlayer ? m_pPlayer->getCultureVictoryThreshold((VictoryTypes)eVictory) : 0;
}

bool CyPlayer::hasCultureVictoryCities(int /*VictoryTypes*/ eVictory)
{
	return (m_pPlayer && m_pPlayer->getCultureVictoryCities((VictoryTypes)eVictory) > 0) ? GET_TEAM(m_pPlayer->getTeam()).hasCultureVictoryCities((VictoryTypes)eVictory) : false;
}

int CyPlayer::getVictoryLandPercent(int /*VictoryTypes*/ eVictory)
{
	return m_pPlayer ? GET_TEAM(m_pPlayer->getTeam()).getVictoryLandPercent((VictoryTypes)eVictory) : 0;
}

int CyPlayer::getCultureRangeChange()
{
	return m_pPlayer ? m_pPlayer->getCultureRangeChange() : 0;
}

int CyPlayer::getCivilizationUnit(int iUnitClass)
{
	return m_pPlayer ? m_pPlayer->getCivilizationUnit(iUnitClass) : -1;
}

int CyPlayer::getCivilizationBuilding(int iBuildingClass)
{
	return m_pPlayer ? m_pPlayer->getCivilizationBuilding(iBuildingClass) : -1;
}

bool CyPlayer::isFavoriteCivicWithTraits(int /*CivicTypes*/ eCivic)
{
	return m_pPlayer ? m_pPlayer->isFavoriteCivicWithTraits((CivicTypes)eCivic) : false;
}

bool CyPlayer::isCivicReplaced(int /*CivicTypes*/ eCivic)
{
	return m_pPlayer ? m_pPlayer->isCivicReplaced((CivicTypes)eCivic) : false;
}

bool CyPlayer::canDoCivicByTraits(int /*CivicTypes*/ eCivic)
{
	return m_pPlayer ? m_pPlayer->canDoCivicByTraits((CivicTypes)eCivic) : false;
}

bool CyPlayer::canBuildByTraits(int /*BuildTypes*/ eBuild)
{
	return m_pPlayer ? m_pPlayer->canBuildByTraits((BuildTypes)eBuild) : false;
}

// iMinCityRangeChange and bFoundInForeignTerritory of the traits (added by Trait Workshop)
int CyPlayer::getMinCityRange()
{
	return m_pPlayer ? m_pPlayer->getMinCityRange() : -1;
}

bool CyPlayer::isFoundInForeignTerritory()
{
	return m_pPlayer ? m_pPlayer->isFoundInForeignTerritory() : false;
}

// iGoldenAgeLandMovesChange / iGoldenAgeSeaMovesChange of the traits (added by Trait Workshop)
int CyPlayer::getGoldenAgeMovesChange(int /*DomainTypes*/ eDomain)
{
	return m_pPlayer ? m_pPlayer->getGoldenAgeMovesChange((DomainTypes)eDomain) : 0;
}

// bInlandCanals of the traits (added by Trait Workshop)
bool CyPlayer::isInlandCanals()
{
	return m_pPlayer ? m_pPlayer->isInlandCanals() : false;
}

// bNoGlobalWarmingInBorders of the traits (added by Trait Workshop)
bool CyPlayer::isNoGlobalWarmingInBorders()
{
	return m_pPlayer ? m_pPlayer->isNoGlobalWarmingInBorders() : false;
}

bool CyPlayer::isNoPillageInBorders()
{
	return m_pPlayer ? m_pPlayer->isNoPillageInBorders() : false;
}

int CyPlayer::getMaxCities()
{
	return m_pPlayer ? m_pPlayer->getMaxCities() : -1;
}

// WonderReplica of the traits (added by Trait Workshop)
// RuleChanges of the traits (added by Trait Workshop): a constant of GlobalDefines.xml for this player. One that the traits cannot change
// has the value of the file
int CyPlayer::getRuleValue(std::string szDefineName)
{
	TraitRuleTypes eRule = findTraitRule(szDefineName.c_str());

	if (m_pPlayer == NULL || eRule == NO_TRAIT_RULE)
	{
		return GC.getDefineINT(szDefineName.c_str());
	}

	return m_pPlayer->getRuleValue(eRule);
}

bool CyPlayer::canReplicateWonder(int /*BuildingClassTypes*/ eBuildingClass)
{
	if (!m_pPlayer || eBuildingClass < 0 || eBuildingClass >= GC.getNumBuildingClassInfos())
	{
		return false;
	}

	return m_pPlayer->canReplicateWonder((BuildingClassTypes)eBuildingClass);
}

bool CyPlayer::isWonderReplica(int /*BuildingTypes*/ eBuilding)
{
	if (!m_pPlayer || eBuilding < 0 || eBuilding >= GC.getNumBuildingInfos())
	{
		return false;
	}

	return m_pPlayer->isWonderReplica((BuildingTypes)eBuilding);
}

bool CyPlayer::isMaxCitiesReached()
{
	return m_pPlayer ? m_pPlayer->isMaxCitiesReached() : false;
}

int CyPlayer::getBuildingClassExtraCommerce(int /*BuildingClassTypes*/ eBuildingClass, int /*CommerceTypes*/ eCommerce)
{
	return m_pPlayer ? m_pPlayer->getBuildingClassExtraCommerce((BuildingClassTypes)eBuildingClass, (CommerceTypes)eCommerce) : 0;
}

int CyPlayer::getConditionalTraitCount(int /*TraitTypes*/ eTrait)
{
	return m_pPlayer ? m_pPlayer->getConditionalTraitCount((TraitTypes)eTrait) : -1;
}

int CyPlayer::getTraitTurns(int /*TraitTypes*/ eTrait)
{
	return m_pPlayer ? m_pPlayer->getTraitTurns((TraitTypes)eTrait) : -1;
}

bool CyPlayer::isRandomBasicTrait(int /*TraitTypes*/ eTrait)
{
	return m_pPlayer ? m_pPlayer->isRandomBasicTrait((TraitTypes)eTrait) : false;
}

int CyPlayer::getRandomBasicTraitTurn()
{
	return m_pPlayer ? m_pPlayer->getRandomBasicTraitTurn() : -1;
}

bool CyPlayer::isFriendlyTraitGainedFrom(int /*PlayerTypes*/ ePlayer)
{
	return m_pPlayer ? m_pPlayer->isFriendlyTraitGainedFrom((PlayerTypes)ePlayer) : false;
}

bool CyPlayer::isEspionageMissionAllowed(int /*EspionageMissionTypes*/ eMission)
{
	return m_pPlayer ? m_pPlayer->isEspionageMissionAllowed((EspionageMissionTypes)eMission) : false;
}

int CyPlayer::getGreatPersonUnit(int /*SpecialistTypes*/ eSpecialist)
{
	return m_pPlayer ? (int)m_pPlayer->getGreatPersonUnit((SpecialistTypes)eSpecialist) : (int)NO_UNIT;
}

void CyPlayer::setTraitTurns(int /*TraitTypes*/ eTrait, int iTurns)
{
	if (m_pPlayer)
	{
		m_pPlayer->setTraitTurns((TraitTypes)eTrait, iTurns);
	}
}

int CyPlayer::getTraitCounter(int /*TraitTypes*/ eTrait)
{
	return m_pPlayer ? m_pPlayer->getTraitCounter((TraitTypes)eTrait) : 0;
}

void CyPlayer::setTraitCounter(int /*TraitTypes*/ eTrait, int iValue)
{
	if (m_pPlayer)
	{
		m_pPlayer->setTraitCounter((TraitTypes)eTrait, iValue);
	}
}

void CyPlayer::changeTraitCounter(int /*TraitTypes*/ eTrait, int iChange)
{
	if (m_pPlayer)
	{
		m_pPlayer->changeTraitCounter((TraitTypes)eTrait, iChange);
	}
}

// The record of the player for ConditionalFreeTraits (added by Trait Workshop)
int CyPlayer::getNumUnitsKilled()
{
	return m_pPlayer ? m_pPlayer->getNumUnitsKilled() : -1;
}

int CyPlayer::getNumCitiesConquered()
{
	return m_pPlayer ? m_pPlayer->getNumCitiesConquered() : -1;
}

void CyPlayer::updateConditionalTraits()
{
	if (m_pPlayer)
	{
		m_pPlayer->updateConditionalTraits();
	}
}

bool CyPlayer::hasBaseTrait(int /*TraitTypes*/ eTrait)
{
	return m_pPlayer ? m_pPlayer->hasBaseTrait((TraitTypes)eTrait) : false;
}

int CyPlayer::getFreeTraitCount(int /*TraitTypes*/ eTrait)
{
	return m_pPlayer ? m_pPlayer->getFreeTraitCount((TraitTypes)eTrait) : -1;
}

void CyPlayer::changeFreeTraitCount(int /*TraitTypes*/ eTrait, int iChange)
{
	if (m_pPlayer)
	{
		m_pPlayer->changeFreeTraitCount((TraitTypes)eTrait, iChange);
	}
}

bool CyPlayer::isIgnoreObsoleteBuilding(int /*BuildingTypes*/ eBuilding)
{
	return m_pPlayer ? m_pPlayer->isIgnoreObsoleteBuilding((BuildingTypes)eBuilding) : false;
}

bool CyPlayer::isObsoleteBuilding(int /*BuildingTypes*/ eBuilding)
{
	return m_pPlayer ? m_pPlayer->isObsoleteBuilding((BuildingTypes)eBuilding) : false;
}

bool CyPlayer::isMaintainFeatures(int /*FeatureTypes*/ eFeature)
{
	return m_pPlayer ? m_pPlayer->isMaintainFeatures((FeatureTypes)eFeature) : false;
}

int CyPlayer::getOccupationTimeModifier()
{
	return m_pPlayer ? m_pPlayer->getOccupationTimeModifier() : -1;
}

int CyPlayer::getConquestCulturePercent()
{
	return m_pPlayer ? m_pPlayer->getConquestCulturePercent() : -1;
}

int CyPlayer::getConquestBuildingSurviveModifier()
{
	return m_pPlayer ? m_pPlayer->getConquestBuildingSurviveModifier() : -1;
}

bool CyPlayer::isNoConquestPopulationLoss()
{
	return m_pPlayer ? m_pPlayer->isNoConquestPopulationLoss() : false;
}

bool CyPlayer::isNoAutoRaze()
{
	return m_pPlayer ? m_pPlayer->isNoAutoRaze() : false;
}

int CyPlayer::getNewWorldCityPopulation()
{
	return m_pPlayer ? m_pPlayer->getNewWorldCityPopulation() : 0;
}

int CyPlayer::getOverseasCityPopulation()
{
	return m_pPlayer ? m_pPlayer->getOverseasCityPopulation() : 0;
}

int CyPlayer::getOverseasMaintenanceModifier()
{
	return m_pPlayer ? m_pPlayer->getOverseasMaintenanceModifier() : 0;
}

int CyPlayer::getDistantTradeRouteModifier()
{
	return m_pPlayer ? m_pPlayer->getDistantTradeRouteModifier() : 0;
}

int CyPlayer::getEnemyAttritionInBorders()
{
	return m_pPlayer ? m_pPlayer->getEnemyAttritionInBorders() : 0;
}

int CyPlayer::getEnemyAttritionLimit()
{
	return m_pPlayer ? m_pPlayer->getEnemyAttritionLimit() : 0;
}

int CyPlayer::getAnarchyGoldenAgePercent()
{
	return m_pPlayer ? m_pPlayer->getAnarchyGoldenAgePercent() : 0;
}

int CyPlayer::getTechCostModifier()
{
	return m_pPlayer ? m_pPlayer->getTechCostModifier() : 0;
}

int CyPlayer::getAttitudeChange()
{
	return m_pPlayer ? m_pPlayer->getAttitudeChange() : 0;
}

int CyPlayer::getDenounceAttitudeChange()
{
	return m_pPlayer ? m_pPlayer->getDenounceAttitudeChange() : 0;
}

// Liberation/iAttitudeChange of the traits of ePlayer (added by Trait Workshop)
int CyPlayer::getLiberationAttitude(int /*PlayerTypes*/ ePlayer)
{
	return (m_pPlayer && ePlayer >= 0 && ePlayer < MAX_PLAYERS) ? m_pPlayer->getLiberationAttitude((PlayerTypes)ePlayer) : 0;
}

// Excommunication of the traits (added by Trait Workshop)
int CyPlayer::getExcommunicationAttitude()
{
	return m_pPlayer ? (int)m_pPlayer->getExcommunicationAttitude() : -1;
}

bool CyPlayer::canExcommunicate(int /*PlayerTypes*/ eTarget)
{
	return (m_pPlayer && eTarget >= 0 && eTarget < MAX_PLAYERS) ? m_pPlayer->canExcommunicate((PlayerTypes)eTarget) : false;
}

bool CyPlayer::isAlwaysSecretaryGeneral(int /*VoteSourceTypes*/ eVoteSource)
{
	return (m_pPlayer && eVoteSource >= 0 && eVoteSource < GC.getNumVoteSourceInfos()) ? m_pPlayer->isAlwaysSecretaryGeneral((VoteSourceTypes)eVoteSource) : false;
}

int CyPlayer::getVoteSourceExtraVotesPercent(int /*VoteSourceTypes*/ eVoteSource)
{
	return (m_pPlayer && eVoteSource >= 0 && eVoteSource < GC.getNumVoteSourceInfos()) ? m_pPlayer->getVoteSourceExtraVotesPercent((VoteSourceTypes)eVoteSource) : 0;
}

int CyPlayer::getVoteSourceIntervalPercent(int /*VoteSourceTypes*/ eVoteSource)
{
	return (m_pPlayer && eVoteSource >= 0 && eVoteSource < GC.getNumVoteSourceInfos()) ? m_pPlayer->getVoteSourceIntervalPercent((VoteSourceTypes)eVoteSource) : 0;
}

int CyPlayer::getExcommunicationReligion()
{
	return m_pPlayer ? (int)m_pPlayer->getExcommunicationReligion() : -1;
}

int CyPlayer::getExcommunicationUnhappiness()
{
	return m_pPlayer ? m_pPlayer->getExcommunicationUnhappiness() : 0;
}

int CyPlayer::getExcommunicatedAttitude(int /*PlayerTypes*/ eFromPlayer)
{
	return (m_pPlayer && eFromPlayer >= 0 && eFromPlayer < MAX_PLAYERS) ? m_pPlayer->getExcommunicatedAttitude((PlayerTypes)eFromPlayer) : 0;
}

bool CyPlayer::isExcommunicated(int /*VoteSourceTypes*/ eVoteSource)
{
	return m_pPlayer ? m_pPlayer->isExcommunicated((VoteSourceTypes)eVoteSource) : false;
}

bool CyPlayer::isExcommunicationTradeBanned(int /*PlayerTypes*/ eOther)
{
	return (m_pPlayer && eOther >= 0 && eOther < MAX_PLAYERS) ? m_pPlayer->isExcommunicationTradeBanned((PlayerTypes)eOther) : false;
}

int CyPlayer::getExcommunicationTurnsLeft()
{
	return m_pPlayer ? m_pPlayer->getExcommunicationTurnsLeft() : -1;
}

int CyPlayer::getCrusadeVote()
{
	return m_pPlayer ? (int)m_pPlayer->getCrusadeVote() : -1;
}

int CyPlayer::getCrusadeTurns()
{
	return m_pPlayer ? m_pPlayer->getCrusadeTurns() : 0;
}

int CyPlayer::getCrusadeCooldown()
{
	return m_pPlayer ? m_pPlayer->getCrusadeCooldown() : 0;
}

bool CyPlayer::isCrusader(int /*PlayerTypes*/ ePlayer)
{
	return m_pPlayer ? m_pPlayer->isCrusader((PlayerTypes)ePlayer) : false;
}

int CyPlayer::getCrusadeAttitude(int /*PlayerTypes*/ eFromPlayer)
{
	return (m_pPlayer && eFromPlayer >= 0 && eFromPlayer < MAX_PLAYERS) ? m_pPlayer->getCrusadeAttitude((PlayerTypes)eFromPlayer) : 0;
}

int CyPlayer::getExcommunicationJudgeAttitude(int /*PlayerTypes*/ eTarget)
{
	return (m_pPlayer && eTarget >= 0 && eTarget < MAX_PLAYERS && eTarget != m_pPlayer->getID()) ? (int)m_pPlayer->getExcommunicationJudgeAttitude((PlayerTypes)eTarget) : -1;
}

// NationalWonderMaxChanges of the traits (added by Trait Workshop)
int CyPlayer::getMaxPlayerBuildingClassInstances(int /*BuildingClassTypes*/ eBuildingClass)
{
	return (m_pPlayer && eBuildingClass >= 0 && eBuildingClass < GC.getNumBuildingClassInfos()) ? m_pPlayer->getMaxPlayerBuildingClassInstances((BuildingClassTypes)eBuildingClass) : -1;
}

int CyPlayer::getRouteMovementModifierInBorders()
{
	return m_pPlayer ? m_pPlayer->getRouteMovementModifierInBorders() : 0;
}

int CyPlayer::getHappinessPerReligion()
{
	return m_pPlayer ? m_pPlayer->getHappinessPerReligion() : 0;
}

int CyPlayer::getCommercePerReligion(int /*CommerceTypes*/ eCommerce)
{
	return m_pPlayer ? m_pPlayer->getCommercePerReligion((CommerceTypes)eCommerce) : 0;
}

int CyPlayer::getAttitudeCombatCount(int /*AttitudeTypes*/ eAttitude)
{
	return m_pPlayer ? m_pPlayer->getAttitudeCombatCount((AttitudeTypes)eAttitude) : 0;
}

bool CyPlayer::isNoForcedCivics()
{
	return m_pPlayer ? m_pPlayer->isNoForcedCivics() : false;
}

bool CyPlayer::isForcedCivicOption(int /*CivicOptionTypes*/ eCivicOption)
{
	if (m_pPlayer == NULL || eCivicOption < 0 || eCivicOption >= GC.getNumCivicOptionInfos())
	{
		return false;
	}
	return m_pPlayer->isForcedCivicOption((CivicOptionTypes)eCivicOption);
}

bool CyPlayer::isLockedImprovement(int /*ImprovementTypes*/ eImprovement)
{
	if (m_pPlayer == NULL || eImprovement < 0 || eImprovement >= GC.getNumImprovementInfos())
	{
		return false;
	}
	return m_pPlayer->isLockedImprovement((ImprovementTypes)eImprovement);
}

bool CyPlayer::isCorporationTraitAllowed(int /*CorporationTypes*/ eCorporation)
{
	if (m_pPlayer == NULL || eCorporation < 0 || eCorporation >= GC.getNumCorporationInfos())
	{
		return false;
	}
	return m_pPlayer->isCorporationTraitAllowed((CorporationTypes)eCorporation);
}

int CyPlayer::getTraitRiverEdgeYieldPercent(int /*YieldTypes*/ eYield)
{
	return m_pPlayer ? m_pPlayer->getTraitRiverEdgeYieldPercent((YieldTypes)eYield) : 0;
}

int CyPlayer::getTraitWorldWonderCommerce(int /*CommerceTypes*/ eCommerce)
{
	return m_pPlayer ? m_pPlayer->getTraitWorldWonderCommerce((CommerceTypes)eCommerce) : 0;
}

int CyPlayer::getTraitGlobalWorldWonderCommerce(int /*CommerceTypes*/ eCommerce)
{
	return m_pPlayer ? m_pPlayer->getTraitGlobalWorldWonderCommerce((CommerceTypes)eCommerce) : 0;
}

bool CyPlayer::hasStartBias()
{
	return m_pPlayer ? m_pPlayer->hasStartBias() : false;
}

int CyPlayer::getStartBiasValue(CyPlot* pPlot, int iFoundValue)
{
	return (m_pPlayer && pPlot) ? m_pPlayer->getStartBiasValue(pPlot->getPlot(), iFoundValue) : iFoundValue;
}

bool CyPlayer::isConquestStateReligion()
{
	return m_pPlayer ? m_pPlayer->isConquestStateReligion() : false;
}

bool CyPlayer::isConquestReligionBuilding(int /*SpecialBuildingTypes*/ eSpecialBuilding)
{
	return m_pPlayer ? m_pPlayer->isConquestReligionBuilding((SpecialBuildingTypes)eSpecialBuilding) : false;
}

bool CyPlayer::isNoTechCivic(int /*CivicTypes*/ eCivic)
{
	return m_pPlayer ? m_pPlayer->isNoTechCivic((CivicTypes)eCivic) : false;
}

bool CyPlayer::isNoAnarchyCivic(int /*CivicTypes*/ eCivic)
{
	return m_pPlayer ? m_pPlayer->isNoAnarchyCivic((CivicTypes)eCivic) : false;
}

int CyPlayer::getMaxNationalWondersPerCity()
{
	return m_pPlayer ? m_pPlayer->getMaxNationalWondersPerCity() : -1;
}

bool CyPlayer::isOneCityChallenge()
{
	return m_pPlayer ? m_pPlayer->isOneCityChallenge() : false;
}

int CyPlayer::getBonusStackLimit()
{
	return m_pPlayer ? m_pPlayer->getBonusStackLimit() : 0;
}

bool CyPlayer::isHumanCanBeVassal()
{
	return m_pPlayer ? m_pPlayer->isHumanCanBeVassal() : false;
}

bool CyPlayer::isConquestLearnUniqueUnits()
{
	return m_pPlayer ? m_pPlayer->isConquestLearnUniqueUnits() : false;
}

bool CyPlayer::isConquestLearnUniqueBuildings()
{
	return m_pPlayer ? m_pPlayer->isConquestLearnUniqueBuildings() : false;
}

int CyPlayer::getLearnedUnit(int iUnitClass)
{
	return m_pPlayer ? m_pPlayer->getLearnedUnit(iUnitClass) : -1;
}

int CyPlayer::getLearnedBuilding(int iBuildingClass)
{
	return m_pPlayer ? m_pPlayer->getLearnedBuilding(iBuildingClass) : -1;
}

bool CyPlayer::isLearnFromVassals()
{
	return m_pPlayer ? m_pPlayer->isLearnFromVassals() : false;
}

bool CyPlayer::isStackUniques()
{
	return m_pPlayer ? m_pPlayer->isStackUniques() : false;
}

int CyPlayer::getProjectsCreated(int /*ProjectTypes*/ eProject)
{
	return (m_pPlayer && eProject >= 0 && eProject < GC.getNumProjectInfos()) ? m_pPlayer->getProjectsCreated((ProjectTypes)eProject) : 0;
}

int CyPlayer::getProjectStock(int /*ProjectTypes*/ eProject)
{
	return (m_pPlayer && eProject >= 0 && eProject < GC.getNumProjectInfos()) ? m_pPlayer->getProjectStock((ProjectTypes)eProject) : -1;
}

bool CyPlayer::isNoStateReligion()
{
	return m_pPlayer ? m_pPlayer->isNoStateReligion() : false;
}

int /*ReligionTypes*/ CyPlayer::getLastStateReligion()
{
	return m_pPlayer ? (int)m_pPlayer->getLastStateReligion() : -1;
}

int CyPlayer::getNumTrainableUnits()
{
	return m_pPlayer ? m_pPlayer->getNumTrainableUnits() : 0;
}

int CyPlayer::getTrainableUnit(int iIndex)
{
	return m_pPlayer ? m_pPlayer->getTrainableUnit(iIndex) : -1;
}

int CyPlayer::getNumConstructableBuildings()
{
	return m_pPlayer ? m_pPlayer->getNumConstructableBuildings() : 0;
}

int CyPlayer::getConstructableBuilding(int iIndex)
{
	return m_pPlayer ? m_pPlayer->getConstructableBuilding(iIndex) : -1;
}

int CyPlayer::getTraitStateReligionHealth()
{
	return m_pPlayer ? m_pPlayer->getTraitStateReligionHealth() : 0;
}

int CyPlayer::getGreatPeopleClassRateModifier(int iUnitClass)
{
	return m_pPlayer ? m_pPlayer->getGreatPeopleClassRateModifier((UnitClassTypes)iUnitClass) : 0;
}

int CyPlayer::getEnemyMoveCostInBorders()
{
	return m_pPlayer ? m_pPlayer->getEnemyMoveCostInBorders() : 0;
}

int CyPlayer::getWarWearinessAngerPercentAgainst(int ePlayer)
{
	return m_pPlayer ? m_pPlayer->getWarWearinessAngerPercentAgainst((PlayerTypes)ePlayer) : 0;
}

bool CyPlayer::isCityConqueredBy(int ePlayer)
{
	return m_pPlayer ? m_pPlayer->isCityConqueredBy((PlayerTypes)ePlayer) : false;
}

int CyPlayer::getSpecialBuildingProductionModifier(int eSpecialBuilding)
{
	return m_pPlayer ? m_pPlayer->getSpecialBuildingProductionModifier((SpecialBuildingTypes)eSpecialBuilding) : 0;
}

int CyPlayer::getKnownTechCostModifier()
{
	return m_pPlayer ? m_pPlayer->getKnownTechCostModifier() : 0;
}

int CyPlayer::getKnownTechCostLimit()
{
	return m_pPlayer ? m_pPlayer->getKnownTechCostLimit() : 0;
}

int CyPlayer::getKnownTechCostUnknownModifier()
{
	return m_pPlayer ? m_pPlayer->getKnownTechCostUnknownModifier() : 0;
}

int CyPlayer::getIgnoreTechPrereqEras()
{
	return m_pPlayer ? m_pPlayer->getIgnoreTechPrereqEras() : 0;
}

bool CyPlayer::canIgnoreTechPrereqs(int /*TechTypes*/ eTech)
{
	return m_pPlayer ? m_pPlayer->canIgnoreTechPrereqs((TechTypes)eTech) : false;
}

bool CyPlayer::isTechPrereqsKnown(int /*TechTypes*/ eTech, bool bTrade)
{
	return m_pPlayer ? m_pPlayer->isTechPrereqsKnown((TechTypes)eTech, bTrade) : false;
}

bool CyPlayer::makeLabyrinth(int iOpenPercent, int iGateEdges)
{
	return m_pPlayer ? m_pPlayer->makeLabyrinth(iOpenPercent, iGateEdges) : false;
}

int CyPlayer::getBorderWallGateEdges()
{
	return m_pPlayer ? m_pPlayer->getBorderWallGateEdges() : -1;
}

bool CyPlayer::hasBorderWalls()
{
	return m_pPlayer ? m_pPlayer->hasBorderWalls() : false;
}

// Changes the game state: call it on every computer
void CyPlayer::changeLeader(int /*LeaderHeadTypes*/ eNewLeader)
{
	if (m_pPlayer)
	{
		m_pPlayer->changeLeader((LeaderHeadTypes)eNewLeader);
	}
}

bool CyPlayer::hasLabyrinth()
{
	return m_pPlayer ? m_pPlayer->hasLabyrinth() : false;
}

// Functions that set the mechanisms of the mod going (added by Trait Workshop). They change the game: call them where the
// code runs on every computer of a multiplayer game (the hooks and the events), not from a screen
void CyPlayer::clearLabyrinth()
{
	if (m_pPlayer)
	{
		m_pPlayer->clearLabyrinth();
	}
}

void CyPlayer::excommunicate(int /*VoteTypes*/ eVote, int /*VoteSourceTypes*/ eVoteSource)
{
	if (m_pPlayer && m_pPlayer->isAlive() && eVote >= 0 && eVote < GC.getNumVoteInfos() && eVoteSource >= 0 && eVoteSource < GC.getNumVoteSourceInfos())
	{
		m_pPlayer->excommunicate((VoteTypes)eVote, (VoteSourceTypes)eVoteSource, true);
	}
}

void CyPlayer::endCrusade()
{
	if (m_pPlayer)
	{
		m_pPlayer->endCrusade();
	}
}

void CyPlayer::lendLease(int /*PlayerTypes*/ eTarget, int iUnitID)
{
	if (m_pPlayer && eTarget >= 0 && eTarget < MAX_PLAYERS)
	{
		m_pPlayer->lendLease((PlayerTypes)eTarget, iUnitID);
	}
}

void CyPlayer::changeLiberationAttitude(int /*PlayerTypes*/ ePlayer, int iChange)
{
	if (m_pPlayer && ePlayer >= 0 && ePlayer < MAX_PLAYERS)
	{
		m_pPlayer->changeLiberationAttitude((PlayerTypes)ePlayer, iChange);
	}
}

void CyPlayer::gainBasicTraitsOf(int /*PlayerTypes*/ eFrom, bool bAll, std::string szMessageKey)
{
	if (m_pPlayer && eFrom >= 0 && eFrom < MAX_PLAYERS && !szMessageKey.empty())
	{
		m_pPlayer->gainBasicTraitsOf((PlayerTypes)eFrom, bAll, szMessageKey.c_str());
	}
}

bool CyPlayer::liftExcommunication()
{
	return m_pPlayer ? m_pPlayer->liftExcommunication() : false;
}

// -1 for eLeader, eVoteSource, eReligion: none
bool CyPlayer::startCrusade(int /*VoteTypes*/ eVote, int /*PlayerTypes*/ eLeader, int /*VoteSourceTypes*/ eVoteSource, int /*ReligionTypes*/ eReligion, bool bAtWar, bool bDeclareWar, int iTurns, bool bCheckCooldown, std::string szMessageKey)
{
	if (m_pPlayer == NULL || m_pPlayer->getID() >= MAX_CIV_PLAYERS || eVote < 0 || eVote >= GC.getNumVoteInfos())
	{
		return false;
	}
	if (eLeader < -1 || eLeader >= MAX_CIV_PLAYERS || eVoteSource < -1 || eVoteSource >= GC.getNumVoteSourceInfos() || eReligion < -1 || eReligion >= GC.getNumReligionInfos())
	{
		return false;
	}
	return m_pPlayer->startCrusade((VoteTypes)eVote, (PlayerTypes)eLeader, (VoteSourceTypes)eVoteSource, (ReligionTypes)eReligion, bAtWar, bDeclareWar, iTurns, bCheckCooldown, szMessageKey.c_str());
}

int CyPlayer::getCrusadeReligion()
{
	return m_pPlayer ? (int)m_pPlayer->getCrusadeReligion() : -1;
}

bool CyPlayer::setIndependenceMaster(int /*PlayerTypes*/ eMaster, int iPeacePercent, int iCityPercent, int iEliminatePercent)
{
	if (m_pPlayer == NULL || eMaster < 0 || eMaster >= MAX_CIV_PLAYERS)
	{
		return false;
	}
	return m_pPlayer->setIndependenceMaster((PlayerTypes)eMaster, iPeacePercent, iCityPercent, iEliminatePercent);
}

bool CyPlayer::declareIndependence()
{
	return m_pPlayer ? m_pPlayer->declareIndependence() : false;
}

bool CyPlayer::isConquestHeal()
{
	return m_pPlayer ? m_pPlayer->isConquestHeal() : false;
}

bool CyPlayer::isStackCityDefense()
{
	return m_pPlayer ? m_pPlayer->isStackCityDefense() : false;
}

bool CyPlayer::isRevealWonderProduction()
{
	return m_pPlayer ? m_pPlayer->isRevealWonderProduction() : false;
}

bool CyPlayer::isRevealWarPlans()
{
	return m_pPlayer ? m_pPlayer->isRevealWarPlans() : false;
}

bool CyPlayer::isRevealHiddenAttitude()
{
	return m_pPlayer ? m_pPlayer->isRevealHiddenAttitude() : false;
}

bool CyPlayer::canSeeWonderProduction(int /*PlayerTypes*/ eTarget)
{
	return m_pPlayer ? m_pPlayer->canSeeWonderProduction((PlayerTypes)eTarget) : false;
}

bool CyPlayer::canSeeWarPlans(int /*PlayerTypes*/ eTarget)
{
	return m_pPlayer ? m_pPlayer->canSeeWarPlans((PlayerTypes)eTarget) : false;
}

bool CyPlayer::canSeeHiddenAttitude(int /*PlayerTypes*/ eTarget)
{
	return m_pPlayer ? m_pPlayer->canSeeHiddenAttitude((PlayerTypes)eTarget) : false;
}

bool CyPlayer::isLongCountCalendar()
{
	return m_pPlayer ? m_pPlayer->isLongCountCalendar() : false;
}

bool CyPlayer::isImprovementUpgradeUnworked()
{
	return m_pPlayer ? m_pPlayer->isImprovementUpgradeUnworked() : false;
}

bool CyPlayer::isUnsettleGreatPeople()
{
	return m_pPlayer ? m_pPlayer->isUnsettleGreatPeople() : false;
}

int CyPlayer::getGreatPeopleHurryGold()
{
	return m_pPlayer ? m_pPlayer->getGreatPeopleHurryGold() : 0;
}

int CyPlayer::getGreatPeopleHurryUnit()
{
	return m_pPlayer ? (int)m_pPlayer->getGreatPeopleHurryUnit() : (int)NO_UNIT;
}

bool CyPlayer::canUnsettleSpecialist(int /*SpecialistTypes*/ eSpecialist)
{
	return m_pPlayer ? m_pPlayer->canUnsettleSpecialist((SpecialistTypes)eSpecialist) : false;
}

bool CyPlayer::isIgnoreEvents()
{
	return m_pPlayer ? m_pPlayer->isIgnoreEvents() : false;
}

bool CyPlayer::isAvoidBadEvents()
{
	return m_pPlayer ? m_pPlayer->isAvoidBadEvents() : false;
}

int CyPlayer::getEventChanceChange()
{
	return m_pPlayer ? m_pPlayer->getEventChanceChange() : 0;
}

bool CyPlayer::isNoFirstEventDelay()
{
	return m_pPlayer ? m_pPlayer->isNoFirstEventDelay() : false;
}

int CyPlayer::getEventChancePercent()
{
	return m_pPlayer ? m_pPlayer->getEventChancePercent() : 0;
}

bool CyPlayer::isBuyCities()
{
	return m_pPlayer ? m_pPlayer->isBuyCities() : false;
}

int CyPlayer::getDealCityValueModifier()
{
	return m_pPlayer ? m_pPlayer->getDealCityValueModifier() : 0;
}

int CyPlayer::getDealGoldLimitModifier()
{
	return m_pPlayer ? m_pPlayer->getDealGoldLimitModifier() : 0;
}

int CyPlayer::getDealGoldValueModifier()
{
	return m_pPlayer ? m_pPlayer->getDealGoldValueModifier() : 0;
}

bool CyPlayer::isLendLease()
{
	return m_pPlayer ? m_pPlayer->isLendLease() : false;
}

int CyPlayer::getLendLeaseResearchPercent()
{
	return m_pPlayer ? m_pPlayer->getLendLeaseResearchPercent() : 0;
}

int CyPlayer::getLendLeaseGoldPercent()
{
	return m_pPlayer ? m_pPlayer->getLendLeaseGoldPercent() : 0;
}

int CyPlayer::getLendLeaseAttitudeChange()
{
	return m_pPlayer ? m_pPlayer->getLendLeaseAttitudeChange() : 0;
}

int CyPlayer::getLendLeaseAttitudeLimit()
{
	return m_pPlayer ? m_pPlayer->getLendLeaseAttitudeLimit() : 0;
}

bool CyPlayer::isLendLeaseOpenBordersOnly()
{
	return m_pPlayer ? m_pPlayer->isLendLeaseOpenBordersOnly() : false;
}

bool CyPlayer::isLendLeaseMilitaryOnly()
{
	return m_pPlayer ? m_pPlayer->isLendLeaseMilitaryOnly() : false;
}

bool CyPlayer::canLendLeaseTo(int /*PlayerTypes*/ eTarget)
{
	return m_pPlayer ? m_pPlayer->canLendLeaseTo((PlayerTypes)eTarget) : false;
}

void CyPlayer::ignoreEvent(int iEventTriggeredId)
{
	if (m_pPlayer)
	{
		m_pPlayer->ignoreEvent(iEventTriggeredId);
	}
}

bool CyPlayer::isNoCultureFlip()
{
	return m_pPlayer ? m_pPlayer->isNoCultureFlip() : false;
}

bool CyPlayer::isNoRevoltAndNoCultureFlip()
{
	return m_pPlayer ? m_pPlayer->isNoRevoltAndNoCultureFlip() : false;
}

bool CyPlayer::isInstantCultureFlip()
{
	return m_pPlayer ? m_pPlayer->isInstantCultureFlip() : false;
}

int CyPlayer::getCultureRevoltChance()
{
	return m_pPlayer ? m_pPlayer->getCultureRevoltChance() : 0;
}

int CyPlayer::getMaxExperienceAfterUpgrade()
{
	return m_pPlayer ? m_pPlayer->getMaxExperienceAfterUpgrade() : 0;
}

int CyPlayer::getExpOutsideBordersChange()
{
	return m_pPlayer ? m_pPlayer->getExpOutsideBordersChange() : 0;
}

int CyPlayer::getWeLoveTheKingChance()
{
	return m_pPlayer ? m_pPlayer->getWeLoveTheKingChance() : 0;
}

int CyPlayer::getTraitSpecialistSlotChange(int /*SpecialistTypes*/ eSpecialist)
{
	return m_pPlayer ? m_pPlayer->getTraitSpecialistSlotChange((SpecialistTypes)eSpecialist) : 0;
}

bool CyPlayer::isTraitRevealBonus(int /*BonusTypes*/ eBonus)
{
	return m_pPlayer ? m_pPlayer->isTraitRevealBonus((BonusTypes)eBonus) : false;
}

bool CyPlayer::isNoTechProcess(int /*ProcessTypes*/ eProcess)
{
	return m_pPlayer ? m_pPlayer->isNoTechProcess((ProcessTypes)eProcess) : false;
}

bool CyPlayer::isNoConscriptExperiencePenalty()
{
	return m_pPlayer ? m_pPlayer->isNoConscriptExperiencePenalty() : false;
}

bool CyPlayer::isTraitHurry(int /*HurryTypes*/ eHurry, int /*UnitTypes*/ eUnit, int /*BuildingTypes*/ eBuilding)
{
	return m_pPlayer ? m_pPlayer->isTraitHurry((HurryTypes)eHurry, (UnitTypes)eUnit, (BuildingTypes)eBuilding) : false;
}

int CyPlayer::getTraitHurryCostModifier(int /*HurryTypes*/ eHurry, int /*UnitTypes*/ eUnit, int /*BuildingTypes*/ eBuilding)
{
	return m_pPlayer ? m_pPlayer->getTraitHurryCostModifier((HurryTypes)eHurry, (UnitTypes)eUnit, (BuildingTypes)eBuilding) : 0;
}

int CyPlayer::getTraitHurryExperience(int /*HurryTypes*/ eHurry, int /*UnitTypes*/ eUnit)
{
	return m_pPlayer ? m_pPlayer->getTraitHurryExperience((HurryTypes)eHurry, (UnitTypes)eUnit) : 0;
}

int CyPlayer::getTraitCommerceHappiness(int /*CommerceTypes*/ eCommerce)
{
	return m_pPlayer ? m_pPlayer->getTraitCommerceHappiness((CommerceTypes)eCommerce) : 0;
}

int CyPlayer::getTraitCommerceHealth(int /*CommerceTypes*/ eCommerce)
{
	return m_pPlayer ? m_pPlayer->getTraitCommerceHealth((CommerceTypes)eCommerce) : 0;
}

int CyPlayer::getTraitYieldChange(int /*YieldTypes*/ eYield)
{
	return m_pPlayer ? m_pPlayer->getTraitYieldChange((YieldTypes)eYield) : 0;
}

int CyPlayer::getHealthPerReligion()
{
	return m_pPlayer ? m_pPlayer->getHealthPerReligion() : 0;
}

int CyPlayer::getYieldPerReligion(int /*YieldTypes*/ eYield)
{
	return m_pPlayer ? m_pPlayer->getYieldPerReligion((YieldTypes)eYield) : 0;
}

int CyPlayer::getTraitWorldWonderYield(int /*YieldTypes*/ eYield)
{
	return m_pPlayer ? m_pPlayer->getTraitWorldWonderYield((YieldTypes)eYield) : 0;
}

int CyPlayer::getTraitGlobalWorldWonderYield(int /*YieldTypes*/ eYield)
{
	return m_pPlayer ? m_pPlayer->getTraitGlobalWorldWonderYield((YieldTypes)eYield) : 0;
}

int CyPlayer::getSpecialistTypeExtraCommerce(int /*SpecialistTypes*/ eSpecialist, int /*CommerceTypes*/ eCommerce)
{
	return m_pPlayer ? m_pPlayer->getSpecialistTypeExtraCommerce((SpecialistTypes)eSpecialist, (CommerceTypes)eCommerce) : 0;
}

int CyPlayer::getBonusHealChange()
{
	return m_pPlayer ? m_pPlayer->getBonusHealChange() : 0;
}

int CyPlayer::getBonusHealChangeEnemy()
{
	return m_pPlayer ? m_pPlayer->getBonusHealChangeEnemy() : 0;
}

int CyPlayer::getBonusDiscoverRandModifier()
{
	return m_pPlayer ? m_pPlayer->getBonusDiscoverRandModifier() : 0;
}

int CyPlayer::getFeatureProductionChange(int /*FeatureTypes*/ eFeature)
{
	return m_pPlayer ? m_pPlayer->getFeatureProductionChange((FeatureTypes)eFeature) : 0;
}

int CyPlayer::getFeatureGrowthChange(int /*FeatureTypes*/ eFeature)
{
	return m_pPlayer ? m_pPlayer->getFeatureGrowthChange((FeatureTypes)eFeature) : 0;
}

int CyPlayer::getFeatureHealthChange(int /*FeatureTypes*/ eFeature)
{
	return m_pPlayer ? m_pPlayer->getFeatureHealthChange((FeatureTypes)eFeature) : 0;
}

// SplitEmpire of the traits (added by Trait Workshop)
bool CyPlayer::isSplitSameArea() const
{
	return m_pPlayer ? m_pPlayer->isSplitSameArea() : false;
}

bool CyPlayer::isSplitColonyArea() const
{
	return m_pPlayer ? m_pPlayer->isSplitColonyArea() : false;
}

int CyPlayer::getSplitMaxColonies() const
{
	return m_pPlayer ? m_pPlayer->getSplitMaxColonies() : -1;
}

int CyPlayer::getNumColonies() const
{
	return m_pPlayer ? m_pPlayer->getNumColonies() : 0;
}

bool CyPlayer::canSplitCity(CyCity* pCity) const
{
	return (m_pPlayer && pCity) ? (m_pPlayer->canSplitEmpire() && m_pPlayer->canSplitCity(pCity->getCity())) : false;
}

bool CyPlayer::splitEmpireCity(CyCity* pCity)
{
	return (m_pPlayer && pCity && pCity->getCity()) ? m_pPlayer->splitEmpire(-pCity->getCity()->getID()) : false;
}

// Civic slots (added by Trait Workshop)
int CyPlayer::getNumCivicSlots(int /*CivicOptionTypes*/ eCivicOption)
{
	return m_pPlayer ? m_pPlayer->getNumCivicSlots((CivicOptionTypes)eCivicOption) : 1;
}

// FoundingVassal of the traits (added by Trait Workshop)
int CyPlayer::getAIHandicapType()
{
	return m_pPlayer ? (int)m_pPlayer->getAIHandicapType() : (int)NO_HANDICAP;
}

bool CyPlayer::isFoundingVassal()
{
	return m_pPlayer ? m_pPlayer->isFoundingVassal() : false;
}

// FoundingOverlord and iTributeDemandTurns of the traits (added by Trait Workshop)
int CyPlayer::getFoundingOverlord()
{
	return m_pPlayer ? (int)m_pPlayer->getFoundingOverlord() : (int)NO_PLAYER;
}

int CyPlayer::getIndependenceState()
{
	return m_pPlayer ? m_pPlayer->getIndependenceState() : 0;
}

bool CyPlayer::canDeclareIndependenceWar()
{
	return m_pPlayer ? m_pPlayer->canDeclareIndependenceWar() : false;
}

int CyPlayer::getTributeDemandTurns()
{
	return m_pPlayer ? m_pPlayer->getTributeDemandTurns() : 0;
}

bool CyPlayer::isTributeDemandWaiting()
{
	return m_pPlayer ? m_pPlayer->isTributeDemandWaiting() : false;
}

// MultipleMasters of the traits (added by Trait Workshop)
int CyPlayer::getMasterHappiness()
{
	return m_pPlayer ? m_pPlayer->getMasterHappiness() : 0;
}

int CyPlayer::getMasterHealth()
{
	return m_pPlayer ? m_pPlayer->getMasterHealth() : 0;
}

int CyPlayer::getMasterTradeCommerce()
{
	return m_pPlayer ? m_pPlayer->getMasterTradeCommerce() : 0;
}

// ExplorationRewards of the traits (added by Trait Workshop)
int CyPlayer::getExploredPlotCount(int /*ExplorePlotTypes*/ eExplorePlot)
{
	return m_pPlayer ? m_pPlayer->getExploredPlotCount((ExplorePlotTypes)eExplorePlot) : 0;
}

int CyPlayer::getStockedEspionage()
{
	return m_pPlayer ? m_pPlayer->getStockedEspionage() : 0;
}

int CyPlayer::getCivicSlot(int /*CivicOptionTypes*/ eCivicOption, int iSlot)
{
	if (m_pPlayer == NULL || eCivicOption < 0 || eCivicOption >= GC.getNumCivicOptionInfos() || iSlot < 0 || iSlot >= MAX_CIVIC_SLOTS)
	{
		return NO_CIVIC;
	}
	return m_pPlayer->getCivicSlot((CivicOptionTypes)eCivicOption, iSlot);
}

int CyPlayer::getMaxCivicSlots()
{
	return MAX_CIVIC_SLOTS;
}

int CyCity::getPlotRadius()
{
	return m_pCity ? m_pCity->getPlotRadius() : -1;
}

int CyCity::getNumCityPlots()
{
	return m_pCity ? m_pCity->getNumCityPlots() : -1;
}

// The chance (percent) of the revolt test of the city against the culture of ePlayer, with the traits (added by Trait Workshop)
int CyCity::getRevoltTestProbability(int /*PlayerTypes*/ ePlayer)
{
	return m_pCity ? m_pCity->getRevoltTestProbability((PlayerTypes)ePlayer) : -1;
}

// BuildingEffects/Airlift/Button of the traits (added by Trait Workshop)
int CyCity::getAirliftTrait()
{
	return m_pCity ? m_pCity->getAirliftTrait() : -1;
}

int CyCity::getImprovementProduction()
{
	return m_pCity ? m_pCity->getImprovementProduction() : -1;
}

void CyCity::changeImprovementProduction(int iChange)
{
	if (m_pCity)
	{
		m_pCity->changeImprovementProduction(iChange);
	}
}

// FeatureYieldChanges of the buildings (added by Trait Workshop)
int CyCity::getFeaturePlotYield(int /*FeatureTypes*/ eFeature, int /*YieldTypes*/ eYield)
{
	return (m_pCity && eFeature > NO_FEATURE && eFeature < GC.getNumFeatureInfos() && eYield > NO_YIELD && eYield < NUM_YIELD_TYPES) ? m_pCity->getFeaturePlotYield((FeatureTypes)eFeature, (YieldTypes)eYield) : 0;
}

int CyCity::getDynamicBuildingYieldByBuilding(int /*YieldTypes*/ eIndex, int /*BuildingTypes*/ iBuilding)
{
	return m_pCity ? m_pCity->getDynamicBuildingYieldByBuilding((YieldTypes)eIndex, (BuildingTypes)iBuilding) : 0;
}

int CyCity::getCultureRange()
{
	return m_pCity ? m_pCity->getCultureRange() : -1;
}

int CyCity::getExtraCultureLevel()
{
	return m_pCity ? m_pCity->getExtraCultureLevel() : 0;
}

std::wstring CyCity::getCultureLevelName()
{
	return m_pCity ? std::wstring(m_pCity->getCultureLevelName()) : std::wstring(L"");
}

int CyCity::getCultureIncomeTimes100()
{
	return m_pCity ? m_pCity->getCultureIncomeTimes100() : 0;
}

int CyCity::getMiseryYieldByBuilding(int /*YieldTypes*/ eIndex, int /*BuildingTypes*/ iBuilding)
{
	return m_pCity ? m_pCity->getMiseryYieldByBuilding((YieldTypes)eIndex, (BuildingTypes)iBuilding) : 0;
}

int CyCity::getMiseryCommerceByBuilding(int /*CommerceTypes*/ eIndex, int /*BuildingTypes*/ iBuilding)
{
	return m_pCity ? m_pCity->getMiseryCommerceByBuilding((CommerceTypes)eIndex, (BuildingTypes)iBuilding) : 0;
}

bool CyCity::canUnsettleGreatPerson(int /*SpecialistTypes*/ eSpecialist)
{
	return m_pCity ? m_pCity->canUnsettleGreatPerson((SpecialistTypes)eSpecialist) : false;
}

bool CyCity::isNoAnarchyDisorder()
{
	return m_pCity ? m_pCity->isNoAnarchyDisorder() : false;
}

bool CyCity::unsettleGreatPerson(int /*SpecialistTypes*/ eSpecialist)
{
	return m_pCity ? m_pCity->unsettleGreatPerson((SpecialistTypes)eSpecialist) : false;
}

int CyCity::getTotalGreatPeopleUnitProgress()
{
	return m_pCity ? m_pCity->getTotalGreatPeopleUnitProgress() : 0;
}

int CyCity::getGreatPeopleHurryPoints()
{
	return m_pCity ? m_pCity->getGreatPeopleHurryPoints() : 0;
}

// iGreatPeopleToCapitalPercent of the traits (added by Trait Workshop)
int CyCity::getGreatPeoplePoolProgress()
{
	return m_pCity ? m_pCity->getGreatPeoplePoolProgress() : 0;
}

int CyCity::getGreatPeopleBarRate()
{
	return m_pCity ? m_pCity->getGreatPeopleBarRate() : 0;
}

int CyCity::getGreatPeopleHurryCost()
{
	return m_pCity ? m_pCity->getGreatPeopleHurryCost() : 0;
}

bool CyCity::canHurryGreatPeople()
{
	return m_pCity ? m_pCity->canHurryGreatPeople() : false;
}

bool CyCity::hurryGreatPeople()
{
	return m_pCity ? m_pCity->hurryGreatPeople() : false;
}

// CityPlotBuildingProductionModifiers of the traits (added by Trait Workshop)
int CyCity::countCityPlots(int /*TerrainTypes*/ eTerrain, int /*FeatureTypes*/ eFeature)
{
	return m_pCity ? m_pCity->countCityPlots((TerrainTypes)eTerrain, (FeatureTypes)eFeature) : 0;
}

int CyCity::getCityPlotBuildingProductionModifier(int /*BuildingTypes*/ eBuilding)
{
	return m_pCity ? m_pCity->getCityPlotBuildingProductionModifier((BuildingTypes)eBuilding) : 0;
}

// BuildingProductionModifiers of the CityEffects of the traits (added by Trait Workshop)
int CyCity::getCityEffectBuildingProductionModifier(int /*BuildingTypes*/ eBuilding)
{
	return m_pCity ? m_pCity->getCityEffectBuildingProductionModifier((BuildingTypes)eBuilding) : 0;
}

int CyCity::getFormerCapitalOwner()
{
	return m_pCity ? m_pCity->getFormerCapitalOwner() : -1;
}

bool CyCity::isFormerForeignCapital()
{
	return m_pCity ? m_pCity->isFormerForeignCapital() : false;
}

// Liberation of the traits (added by Trait Workshop)
bool CyCity::isAcquiredByConquest()
{
	return m_pCity ? m_pCity->isAcquiredByConquest() : false;
}

// JustWar of the traits (added by Trait Workshop): the player gave the city away and has not had it since
bool CyCity::isCededBy(int /*PlayerTypes*/ ePlayer)
{
	return m_pCity ? m_pCity->isCededBy((PlayerTypes)ePlayer) : false;
}

// RelocateDirection of the projects (added by Trait Workshop)
bool CyCity::canRelocate(int /*DirectionTypes*/ eDirection)
{
	return m_pCity ? m_pCity->canRelocate((DirectionTypes)eDirection) : false;
}

bool CyCity::relocate(int /*DirectionTypes*/ eDirection)
{
	return m_pCity ? m_pCity->relocate((DirectionTypes)eDirection) : false;
}

int CyCity::getAqueductLength()
{
	return m_pCity ? m_pCity->getAqueductLength() : -1;
}

bool CyCity::isFreshWaterCity(bool bAround)
{
	return m_pCity ? m_pCity->isFreshWaterCity(bAround) : false;
}

// iFreeCitizen of the CityEffects of the traits (added by Trait Workshop)
int CyCity::getFreeCitizens()
{
	return m_pCity ? m_pCity->getFreeCitizens() : -1;
}

int CyCity::getWorkingFreeCitizens()
{
	return m_pCity ? m_pCity->getWorkingFreeCitizens() : -1;
}

bool CyCity::isFreeCitizenPlot(CyPlot* pPlot)
{
	return (m_pCity && pPlot && pPlot->getPlot()) ? m_pCity->isFreeCitizenPlot(pPlot->getPlot()) : false;
}

int CyCity::getAbsorbedBonus(int /*BonusTypes*/ eIndex)
{
	return m_pCity ? m_pCity->getAbsorbedBonus((BonusTypes)eIndex) : -1;
}

// FoodProduction of the traits and the civics (added by Trait Workshop): as isUnitFoodProduction
bool CyCity::isBuildingFoodProduction(int /*BuildingTypes*/ iBuilding)
{
	return m_pCity ? m_pCity->isFoodProduction((BuildingTypes)iBuilding) : false;
}

bool CyCity::isProjectFoodProduction(int /*ProjectTypes*/ iProject)
{
	return m_pCity ? m_pCity->isFoodProduction((ProjectTypes)iProject) : false;
}

// BuildingEraChanges of the traits (added by Trait Workshop)
int CyCity::getNumErasSinceBuilt(int /*BuildingTypes*/ iBuilding)
{
	return m_pCity ? m_pCity->getNumErasSinceBuilt((BuildingTypes)iBuilding) : 0;
}

// FoodSharing of the traits (added by Trait Workshop)
int CyCity::getSharedFood()
{
	return m_pCity ? m_pCity->getSharedFood() : 0;
}

// Siege of the traits (added by Trait Workshop, CvSiege.cpp)
int /*PlayerTypes*/ CyCity::getBesieger()
{
	return m_pCity ? m_pCity->getBesieger() : -1;
}

int CyCity::getSiegeTurns()
{
	return m_pCity ? m_pCity->getSiegeTurns() : 0;
}

int CyCity::getSiegeTurnsLeft()
{
	return m_pCity ? m_pCity->getSiegeTurnsLeft() : -1;
}

int CyCity::getSiegeGap()
{
	return m_pCity ? m_pCity->getSiegeGap() : 0;
}

// ProductionTransfer of the processes (added by Trait Workshop): the ID of the city that receives the production of this city now, or -1
int CyCity::getProductionTargetID()
{
	return ((m_pCity != NULL && m_pCity->getProductionTarget() != NULL) ? m_pCity->getProductionTarget()->getID() : -1);
}

int CyCity::getReceivedProduction()
{
	return m_pCity ? m_pCity->getReceivedProduction() : 0;
}

bool CyUnit::canCast(int iSpell, bool bTestVisible)
{
	return m_pUnit ? m_pUnit->canCast(iSpell, bTestVisible) : false;
}

void CyUnit::cast(int iSpell)
{
	if (m_pUnit)
		m_pUnit->cast(iSpell);
}

bool CyUnit::isHasCasted()
{
	return m_pUnit ? m_pUnit->isHasCasted() : false;
}

void CyUnit::setHasCasted(bool bNewValue)
{
	if (m_pUnit)
		m_pUnit->setHasCasted(bNewValue);
}

int CyUnit::getDuration()
{
	return m_pUnit ? m_pUnit->getDuration() : 0;
}

void CyUnit::setDuration(int iNewValue)
{
	if (m_pUnit)
		m_pUnit->setDuration(iNewValue);
}

void CyUnit::changeDuration(int iChange)
{
	if (m_pUnit)
		m_pUnit->changeDuration(iChange);
}

int CyUnit::getDelayedSpell()
{
	return m_pUnit ? m_pUnit->getDelayedSpell() : -1;
}

// The unit becomes a unit of eNewOwner on the same plot, with its experience, promotions and damage, as the barbarians that join
// with Barbarian/bUnitsJoin (added by Trait Workshop). Not a unit on a transport or with cargo, nor a unit that is dying. Returns
// the new unit (isNone when nothing happened); this one is gone
CyUnit* CyUnit::joinPlayer(int /*PlayerTypes*/ eNewOwner)
{
	CvUnit* pNewUnit = NULL;

	if (m_pUnit && eNewOwner >= 0 && eNewOwner < MAX_PLAYERS && eNewOwner != m_pUnit->getOwnerINLINE() && GET_PLAYER((PlayerTypes)eNewOwner).isAlive() &&
		!m_pUnit->isDelayedDeath() && !m_pUnit->isCargo() && !m_pUnit->hasCargo())
	{
		pNewUnit = m_pUnit->joinPlayer((PlayerTypes)eNewOwner);
	}
	return new CyUnit(pNewUnit);
}

bool CyUnit::isRiverNavigation()
{
	return m_pUnit ? m_pUnit->isRiverNavigation() : false;
}

int CyUnit::getBuildingCombatPercent()
{
	return m_pUnit ? m_pUnit->getBuildingCombatPercent() : 0;
}

int CyUnit::getBonusCombatPercent()
{
	return m_pUnit ? m_pUnit->getBonusCombatPercent() : 0;
}

bool CyUnit::isRiverAttack()
{
	return m_pUnit ? m_pUnit->isRiverAttack() : false;
}

int CyUnit::getAttackFromPlotPercent(CyPlot* pPlot)
{
	return (m_pUnit && pPlot) ? m_pUnit->getAttackFromPlotPercent(pPlot->getPlot()) : 0;
}

int CyUnit::getWarWearinessCombatModifier(int ePlayer)
{
	return m_pUnit ? m_pUnit->getWarWearinessCombatModifier((PlayerTypes)ePlayer) : 0;
}

int CyUnit::getStrongerEnemyCombatModifier(int ePlayer)
{
	return m_pUnit ? m_pUnit->getStrongerEnemyCombatModifier((PlayerTypes)ePlayer) : 0;
}

int CyUnit::getFormerMasterCombatModifier(int ePlayer)
{
	return m_pUnit ? m_pUnit->getFormerMasterCombatModifier((PlayerTypes)ePlayer) : 0;
}

int CyUnit::getRevengeCombatModifier(int ePlayer)
{
	return m_pUnit ? m_pUnit->getRevengeCombatModifier((PlayerTypes)ePlayer) : 0;
}

// added by Trait Workshop
int CyUnit::getCivicCombatModifier(int ePlayer)
{
	return m_pUnit ? m_pUnit->getCivicCombatModifier((PlayerTypes)ePlayer) : 0;
}

int CyUnit::getJustWarCombatModifier(int ePlayer)
{
	return m_pUnit ? m_pUnit->getJustWarCombatModifier((PlayerTypes)ePlayer) : 0;
}

int CyUnit::getTechGapCombatModifier(int ePlayer)
{
	return m_pUnit ? m_pUnit->getTechGapCombatModifier((PlayerTypes)ePlayer) : 0;
}

int CyUnit::getDefenseCombatPercent()
{
	return m_pUnit ? m_pUnit->getDefenseCombatPercent() : 0;
}

int CyUnit::getAttitudeCombatPercent()
{
	return m_pUnit ? m_pUnit->getAttitudeCombatPercent() : 0;
}

int CyUnit::getAnarchyCombatModifier()
{
	return m_pUnit ? m_pUnit->getAnarchyCombatModifier() : 0;
}

int CyUnit::getGoldenAgeCombatModifier()
{
	return m_pUnit ? m_pUnit->getGoldenAgeCombatModifier() : 0;
}

// Encirclement of the promotions (added by Trait Workshop): pCenter is the plot of the defender, pFront the plot of the attacker
int CyUnit::getEncirclementPercent(CyPlot* pCenter, CyPlot* pFront)
{
	return (m_pUnit && pCenter && pFront) ? m_pUnit->getEncirclementPercent(pCenter->getPlot(), pFront->getPlot()) : 0;
}

// ConditionalCombat/Facing of the promotions (added by Trait Workshop)
bool CyUnit::isFacingCombat()
{
	return m_pUnit ? m_pUnit->isFacingCombat() : false;
}

int CyUnit::getFacingCombatPercent(CyPlot* pFrom)
{
	return (m_pUnit && pFrom) ? m_pUnit->getFacingCombatPercent(pFrom->getPlot()) : 0;
}

void CyUnit::turnTo(int /*DirectionTypes*/ eDirection)
{
	if (m_pUnit && eDirection >= 0 && eDirection < NUM_DIRECTION_TYPES)
	{
		m_pUnit->turnTo((DirectionTypes)eDirection);
	}
}

bool CyUnit::isFreeEmbark()
{
	return m_pUnit ? m_pUnit->isFreeEmbark() : false;
}

// bNoDamagePenalty of the promotions (added by Trait Workshop)
bool CyUnit::isNoDamagePenalty()
{
	return m_pUnit ? m_pUnit->isNoDamagePenalty() : false;
}

// bAIControl of the promotions (added by Trait Workshop)
bool CyUnit::isAIControl()
{
	return m_pUnit ? m_pUnit->isAIControl() : false;
}

// Regions (added by Trait Workshop)
int CyPlot::getRegion()
{
	return m_pPlot ? m_pPlot->getRegion() : -1;
}

bool CyPlot::isNewWorld()
{
	return m_pPlot ? m_pPlot->isNewWorld() : false;
}

int CyPlot::getRiverEdgeCount()
{
	return m_pPlot ? m_pPlot->getRiverEdgeCount() : 0;
}

bool CyPlot::isRiverEdge(int /*DirectionTypes*/ eEdge)
{
	return m_pPlot ? m_pPlot->isRiverEdge((DirectionTypes)eEdge) : false;
}

bool CyPlot::isOverseas(int /*PlayerTypes*/ ePlayer)
{
	return m_pPlot ? m_pPlot->isOverseas((PlayerTypes)ePlayer) : false;
}

bool CyPlot::isDistant(int /*PlayerTypes*/ ePlayer)
{
	return m_pPlot ? m_pPlot->isDistant((PlayerTypes)ePlayer) : false;
}

bool CyPlot::isAqueduct()
{
	return m_pPlot ? m_pPlot->isAqueduct() : false;
}

int CyPlot::getOutpostPlayer()
{
	return m_pPlot ? m_pPlot->getOutpostPlayer() : -1;
}

int CyPlot::getTransformProgress()
{
	return m_pPlot ? m_pPlot->getTransformProgress() : -1;
}

int CyPlot::getTransformTurnsLeft()
{
	return m_pPlot ? m_pPlot->getTransformTurnsLeft() : -1;
}

// The improvement transforms now, as after its Transform/iTurns turns of work (added by Trait Workshop): the city that works the
// plot gets the bonus of bAbsorbBonus. Nothing for an improvement without Transform
bool CyPlot::transformImprovement()
{
	if (m_pPlot == NULL || m_pPlot->getImprovementType() == NO_IMPROVEMENT || GC.getGameINLINE().getImprovementTransformTurns(m_pPlot->getImprovementType()) <= 0)
	{
		return false;
	}
	m_pPlot->transformImprovement(m_pPlot->getWorkingCity());
	return true;
}

// The walls of the labyrinth on the edges of the plot (added by Trait Workshop, CvLabyrinth.cpp)
int CyPlot::getLabyrinthWalls()
{
	return m_pPlot ? m_pPlot->getLabyrinthWalls() : 0;
}

bool CyPlot::isLabyrinthWall(int /*CardinalDirectionTypes*/ eEdge)
{
	return (m_pPlot && eEdge >= 0 && eEdge < NUM_CARDINALDIRECTION_TYPES) ? m_pPlot->isLabyrinthWall((CardinalDirectionTypes)eEdge) : false;
}

void CyPlot::setLabyrinthWall(int /*CardinalDirectionTypes*/ eEdge, bool bNewValue)
{
	if (m_pPlot && eEdge >= 0 && eEdge < NUM_CARDINALDIRECTION_TYPES)
	{
		m_pPlot->setLabyrinthWall((CardinalDirectionTypes)eEdge, bNewValue);
	}
}

void CyPlot::clearLabyrinthWalls()
{
	if (m_pPlot)
	{
		m_pPlot->clearLabyrinthWalls();
	}
}

// Borders/Occupation of the traits (added by Trait Workshop, CvOccupation.cpp)
int /*PlayerTypes*/ CyPlot::getOccupier()
{
	return m_pPlot ? m_pPlot->getOccupier() : -1;
}

int CyPlot::getOccupationTurns()
{
	return m_pPlot ? m_pPlot->getOccupationTurns() : 0;
}

// Regions (added by Trait Workshop)
int CyMap::getNumRegions()
{
	return m_pMap ? m_pMap->getNumRegions() : -1;
}

bool CyMap::isRegionNewWorld(int iRegion)
{
	return m_pMap ? m_pMap->isRegionNewWorld(iRegion) : false;
}

// The edges and the ice of Python (added by Trait Workshop). It changes the game: call it where the code runs on every computer
// of a multiplayer game (the hooks and the events), not from a screen
void CyMap::setExtraWrap(bool bWrapX, bool bWrapY, bool bMeltIce)
{
	if (m_pMap)
	{
		m_pMap->setExtraWrap(bWrapX, bWrapY, bMeltIce);
	}
}

bool CyMap::isExtraWrapX()
{
	return m_pMap ? m_pMap->isExtraWrapX() : false;
}

bool CyMap::isExtraWrapY()
{
	return m_pMap ? m_pMap->isExtraWrapY() : false;
}

void CyMap::setYieldIconTurn(float fTurn)
{
	if (m_pMap)
	{
		m_pMap->setYieldIconTurn(fTurn);
	}
}

float CyMap::getYieldIconTurn()
{
	return m_pMap ? m_pMap->getYieldIconTurn() : 0.0f;
}

bool CyMap::isExtraMeltIce()
{
	return m_pMap ? m_pMap->isExtraMeltIce() : false;
}

// bBarbarianAlly of the traits (added by Trait Workshop)
bool CyTeam::isBarbarianAlly()
{
	return m_pTeam ? m_pTeam->isBarbarianAlly() : false;
}

// bBarbarianVision of the traits (added by Trait Workshop)
bool CyTeam::isBarbarianVision()
{
	return m_pTeam ? m_pTeam->isBarbarianVision() : false;
}

int CyTeam::getCircumnavigatedOrder()
{
	return m_pTeam ? m_pTeam->getCircumnavigatedOrder() : 0;
}

bool CyTeam::isWarDeclaredOn(int /*TeamTypes*/ eTeam)
{
	return m_pTeam ? m_pTeam->isWarDeclaredOn((TeamTypes)eTeam) : false;
}

bool CyTeam::isAtDefensiveWar()
{
	return m_pTeam ? m_pTeam->isAtDefensiveWar() : false;
}

bool CyTeam::isOutmatchedInWar()
{
	return m_pTeam ? m_pTeam->isOutmatchedInWar() : false;
}

bool CyTeam::isInvaded()
{
	return m_pTeam ? m_pTeam->isInvaded() : false;
}

bool CyTeam::isFormerMaster(int /*TeamTypes*/ eTeam)
{
	return m_pTeam ? m_pTeam->isFormerMaster((TeamTypes)eTeam) : false;
}

bool CyTeam::isMasterOrFormerMaster(int /*TeamTypes*/ eTeam)
{
	return m_pTeam ? m_pTeam->isMasterOrFormerMaster((TeamTypes)eTeam) : false;
}

// bPrereqMetAllCivs of the buildings (added by Trait Workshop)
bool CyTeam::hasMetAllCivs()
{
	return m_pTeam ? m_pTeam->hasMetAllCivs() : false;
}

// iNonAggressionTurns of the traits (added by Trait Workshop)
int CyTeam::getNonAggressionTurnsLeft(int /*TeamTypes*/ eTeam)
{
	return (m_pTeam && eTeam > NO_TEAM && eTeam < MAX_TEAMS) ? m_pTeam->getNonAggressionTurnsLeft((TeamTypes)eTeam) : 0;
}

bool CyTeam::isNonAggressionPact(int /*TeamTypes*/ eTeam)
{
	return (getNonAggressionTurnsLeft(eTeam) > 0);
}

// Submission/bBeforeWar of the traits (added by Trait Workshop)
bool CyTeam::isSubmissionBeforeWar()
{
	return m_pTeam ? m_pTeam->isSubmissionBeforeWar() : false;
}

// VassalLoyalty of the traits of eMaster (added by Trait Workshop)
bool CyTeam::isVassalNoIndependence(int /*TeamTypes*/ eMaster)
{
	return m_pTeam ? m_pTeam->isVassalNoIndependence((TeamTypes)eMaster) : false;
}

// MultipleMasters of the traits (added by Trait Workshop)
bool CyTeam::isMultipleMasters()
{
	return m_pTeam ? m_pTeam->isMultipleMasters() : false;
}

int CyTeam::getNumMasters()
{
	return m_pTeam ? m_pTeam->getNumMasters() : 0;
}

int CyTeam::getMaxMasters()
{
	return m_pTeam ? m_pTeam->getMaxMasters() : 1;
}

bool CyTeam::canTakeMaster(int /*TeamTypes*/ eMaster)
{
	return m_pTeam ? m_pTeam->canTakeMaster((TeamTypes)eMaster) : false;
}

bool CyTeam::isVassalNeutral(int /*TeamTypes*/ eTeam)
{
	return m_pTeam ? m_pTeam->isVassalNeutral((TeamTypes)eTeam) : false;
}

int CyGame::getImprovementTransformTurns(int /*ImprovementTypes*/ eImprovement)
{
	return m_pGame ? m_pGame->getImprovementTransformTurns((ImprovementTypes) eImprovement) : -1;
}

// A deal between two players, with lists of TradeData for what each gives. Nobody is asked
static void getTradesFromList(boost::python::list& kList, CLinkList<TradeData>& kTrades)
{
	int iLength = boost::python::extract<int>(kList.attr("__len__")());
	int iI;

	for (iI = 0; iI < iLength; iI++)
	{
		TradeData kItem = boost::python::extract<TradeData>(kList[iI]);

		kTrades.insertAtEnd(kItem);
	}
}

void CyGame::implementDeal(int /*PlayerTypes*/ eWho, int /*PlayerTypes*/ eOtherWho, boost::python::list& kOurs, boost::python::list& kTheirs)
{
	CLinkList<TradeData> ourTrades;
	CLinkList<TradeData> theirTrades;

	if (m_pGame && eWho >= 0 && eWho < MAX_PLAYERS && eOtherWho >= 0 && eOtherWho < MAX_PLAYERS && eWho != eOtherWho)
	{
		getTradesFromList(kOurs, ourTrades);
		getTradesFromList(kTheirs, theirTrades);
		m_pGame->implementDeal((PlayerTypes)eWho, (PlayerTypes)eOtherWho, &ourTrades, &theirTrades);
	}
}

bool CyGame::isObserveMode() const
{
	return m_pGame ? m_pGame->isObserveMode() : false;
}

void CyGame::startObserveMode()
{
	if (m_pGame)
		m_pGame->startObserveMode();
}

bool CyGame::isObserveContinuous() const
{
	return m_pGame ? m_pGame->isObserveContinuous() : false;
}

void CyGame::setObserveContinuous(bool bNewValue)
{
	if (m_pGame)
		m_pGame->setObserveContinuous(bNewValue);
}

// Added by Trait Workshop: forces the civic as a passed resolution does (count > 0), for scenarios and tests
void CyGame::changeForceCivicCount(int /*CivicTypes*/ eIndex, int iChange)
{
	if (m_pGame != NULL && eIndex >= 0 && eIndex < GC.getNumCivicInfos() && m_pGame->getForceCivicCount((CivicTypes)eIndex) + iChange >= 0)
	{
		m_pGame->changeForceCivicCount((CivicTypes)eIndex, iChange);
	}
}

bool CyGame::isCorporationInGame(int /*CorporationTypes*/ eCorporation)
{
	if (m_pGame == NULL || eCorporation < 0 || eCorporation >= GC.getNumCorporationInfos())
	{
		return false;
	}
	return m_pGame->isCorporationInGame((CorporationTypes)eCorporation);
}

// The laws, Law of the votes (added by Trait Workshop, CvLaws.cpp). isVotePassed says whether a law is in force
bool CyGame::isLaw(int /*VoteTypes*/ eVote) const
{
	return (eVote >= 0 && eVote < GC.getNumVoteInfos() && GC.getVoteInfo((VoteTypes)eVote).isLaw());
}

std::wstring CyGame::getLawHelp(int /*VoteTypes*/ eVote) const
{
	CvWStringBuffer szBuffer;

	if (isLaw(eVote))
	{
		GAMETEXT.setLawHelp(szBuffer, (VoteTypes)eVote);
	}
	return szBuffer.getCString();
}

bool CyGame::isFreeSeas() const
{
	return m_pGame ? m_pGame->isFreeSeas() : false;
}

bool CyGame::isNoNewWars() const
{
	return m_pGame ? m_pGame->isNoNewWars() : false;
}

bool CyGame::isNoNewVassals() const
{
	return m_pGame ? m_pGame->isNoNewVassals() : false;
}

bool CyGame::isNoSpyMissions() const
{
	return m_pGame ? m_pGame->isNoSpyMissions() : false;
}

bool CyGame::isNoHiddenNationality() const
{
	return m_pGame ? m_pGame->isNoHiddenNationality() : false;
}

// Somebody has the building or can have its PrereqOrTraits (added by Trait Workshop)
bool CyGame::isBuildingInGame(int /*BuildingTypes*/ eBuilding) const
{
	return (m_pGame != NULL && eBuilding >= 0 && eBuilding < GC.getNumBuildingInfos() && m_pGame->isBuildingInGame((BuildingTypes)eBuilding));
}

// A building of the vote source can appear in this game (added by Trait Workshop)
bool CyGame::isVoteSourceInGame(int /*VoteSourceTypes*/ eVoteSource) const
{
	return (m_pGame != NULL && eVoteSource >= 0 && eVoteSource < GC.getNumVoteSourceInfos() && m_pGame->isVoteSourceInGame((VoteSourceTypes)eVoteSource));
}

// Added by Trait Workshop (spells)
std::wstring CyGameTextMgr::getSpellHelp(int iSpell, bool bCivilopediaText)
{
	CvWStringBuffer szBuffer;
	if (iSpell > -1 && iSpell < GC.getNumSpellInfos())
	{
		GAMETEXT.setSpellHelp(szBuffer, (SpellTypes)iSpell, bCivilopediaText);
	}
	return szBuffer.getCString();
}

// Added by Trait Workshop: the texts that the game shows under the mouse, from the functions that the exe calls. No picture shows them, so the
// automated tests read them here (tools/autotest)
std::wstring CyGameTextMgr::getWidgetHelp(int iWidget, int iData1, int iData2, bool bOption)
{
	CvWStringBuffer szBuffer;
	CvWidgetDataStruct kWidget;

	kWidget.m_eWidgetType = (WidgetTypes)iWidget;
	kWidget.m_iData1 = iData1;
	kWidget.m_iData2 = iData2;
	kWidget.m_bOption = bOption;
	CvDLLWidgetData::getInstance().parseHelp(szBuffer, kWidget);

	return szBuffer.getCString();
}

std::wstring CyGameTextMgr::getPlotHelp(CyPlot* pPlot, CyCity* pCity, bool bAlt)
{
	CvWStringBuffer szBuffer;

	GAMETEXT.getPlotHelp((pPlot != NULL) ? pPlot->getPlot() : NULL, (pCity != NULL) ? pCity->getCity() : NULL, NULL, bAlt, szBuffer);

	return szBuffer.getCString();
}

std::wstring CyGameTextMgr::getStartBiasLatitudeText(int iMin, int iMax, int iPercent)
{
	return GAMETEXT.getStartBiasLatitudeText(iMin, iMax, iPercent).GetCString();
}

std::wstring CyGameTextMgr::parsePlayerLeaderTraits(int /*PlayerTypes*/ iPlayer, bool bDawnOfMan)
{
	CvWStringBuffer szBuffer;
	GAMETEXT.parsePlayerLeaderTraits(szBuffer, (PlayerTypes)iPlayer, bDawnOfMan);
	return szBuffer.getCString();
}

std::wstring CyGameTextMgr::parseTraits(int /*TraitTypes*/ iTrait, int /*CivilizationTypes*/ iCivilization, bool bDawnOfMan)
{
	CvWStringBuffer szBuffer;
	if (iTrait > -1 && iTrait < GC.getNumTraitInfos())
	{
		GAMETEXT.parseTraits(szBuffer, (TraitTypes)iTrait, (CivilizationTypes) iCivilization, bDawnOfMan);
	}
	return szBuffer.getCString();
}


// Commander of the traits (added by Trait Workshop)
bool CyPlayer::isCommanderPlayer()
{
	return m_pPlayer && m_pPlayer->getCommanderTrait() != NULL;
}

int CyPlayer::getCommanderRights()
{
	return m_pPlayer ? m_pPlayer->getCommanderRights() : 0;
}

int CyPlayer::countCommanderTacticsLeft()
{
	return m_pPlayer ? m_pPlayer->countCommanderTacticsLeft() : 0;
}

int CyPlayer::countCommanderTacticsReady()
{
	return m_pPlayer ? m_pPlayer->countCommanderTacticsReady() : 0;
}

// Only the interface: the popup of the player of this computer
void CyPlayer::showCommanderPopup()
{
	if (m_pPlayer && m_pPlayer->getID() == GC.getGameINLINE().getActivePlayer())
	{
		m_pPlayer->showCommanderPopup();
	}
}

// CombatLevel of the traits (added by Trait Workshop)
int CyPlayer::getCombatLevel()
{
	return m_pPlayer ? m_pPlayer->getCombatLevel() : 0;
}

int CyPlayer::getCombatLevelPercent()
{
	return m_pPlayer ? m_pPlayer->getCombatLevelPercent() : 0;
}

// Liberation and occupation
int CyPlayer::getNumLiberations()
{
	return m_pPlayer ? m_pPlayer->getNumLiberations() : 0;
}

int CyPlayer::getNumOccupiedCities()
{
	return m_pPlayer ? m_pPlayer->getNumOccupiedCities() : 0;
}
