#include "CvGameCoreDLL.h"
#include "CvInfos.h"

//
// Python interface for info classes (formerly structs)
// These are simple enough to be exposed directly - no wrappers
//

// The getters of CvTraitInfo added on 2026-11-18 and later, in CyInfoInterface4.cpp (added by Trait Workshop): more definitions
// in this file overflow MSVC 7.1 (fatal error C1204)
void CyInfoPythonInterfaceTrait2(python::class_<CvTraitInfo, python::bases<CvInfoBase> >& kTraitInfo);
void CyInfoPythonInterfaceProject2(python::class_<CvProjectInfo, python::bases<CvInfoBase> >& kProjectInfo);
void CyInfoPythonInterfaceReligion2(python::class_<CvReligionInfo, python::bases<CvInfoBase> >& kReligionInfo);
void CyInfoPythonInterfaceCorporation2(python::class_<CvCorporationInfo, python::bases<CvInfoBase> >& kCorporationInfo);
void CyInfoPythonInterfaceLeaderHead2(python::class_<CvLeaderHeadInfo, python::bases<CvInfoBase> >& kLeaderHeadInfo);
void CyInfoPythonInterfaceProcess2(python::class_<CvProcessInfo, python::bases<CvInfoBase> >& kProcessInfo);
void CyInfoPythonInterface5();	// CyInfoInterface5.cpp

void CyInfoPythonInterface3()
{
	OutputDebugString("Python Extension Module - CyInfoPythonInterface3\n");
	
	python::class_<CvYieldInfo, python::bases<CvInfoBase> >("CvYieldInfo")
		.def("getChar", &CvYieldInfo::getChar, "int ()")
		.def("getHillsChange", &CvYieldInfo::getHillsChange, "int ()")
		.def("getPeakChange", &CvYieldInfo::getPeakChange, "int ()")
		.def("getLakeChange", &CvYieldInfo::getLakeChange, "int ()")
		.def("getCityChange", &CvYieldInfo::getCityChange, "int ()")
		.def("getPopulationChangeOffset", &CvYieldInfo::getPopulationChangeOffset, "int ()")
		.def("getPopulationChangeDivisor", &CvYieldInfo::getPopulationChangeDivisor, "int ()")
		.def("getMinCity", &CvYieldInfo::getMinCity, "int ()")
		.def("getTradeModifier", &CvYieldInfo::getTradeModifier, "int ()")
		.def("getGoldenAgeYield", &CvYieldInfo::getGoldenAgeYield, "int ()")
		.def("getGoldenAgeYieldThreshold", &CvYieldInfo::getGoldenAgeYieldThreshold, "int ()")
		.def("getAIWeightPercent", &CvYieldInfo::getAIWeightPercent, "int ()")
		.def("getColorType", &CvYieldInfo::getColorType, "int ()")
		;

	python::class_<CvTerrainInfo, python::bases<CvInfoBase> >("CvTerrainInfo")

		.def("getMovementCost", &CvTerrainInfo::getMovementCost, "int ()")
		.def("getSeeFromLevel", &CvTerrainInfo::getSeeFromLevel, "int ()")
		.def("getSeeThroughLevel", &CvTerrainInfo::getSeeThroughLevel, "int ()")
		.def("getBuildModifier", &CvTerrainInfo::getBuildModifier, "int ()")
		.def("getDefenseModifier", &CvTerrainInfo::getDefenseModifier, "int ()")

		.def("isWater", &CvTerrainInfo::isWater, "bool ()")
		.def("isImpassable", &CvTerrainInfo::isImpassable, "bool ()")
		.def("isFound", &CvTerrainInfo::isFound, "bool ()")
		.def("isFoundCoast", &CvTerrainInfo::isFoundCoast, "bool ()")
		.def("isFoundFreshWater", &CvTerrainInfo::isFoundFreshWater, "bool ()")

		// Arrays

		.def("getYield", &CvTerrainInfo::getYield, "int (int i)")
		.def("getRiverYieldChange", &CvTerrainInfo::getRiverYieldChange, "int (int i)")
		.def("getHillsYieldChange", &CvTerrainInfo::getHillsYieldChange, "int (int i)")
		;

	// CvInterfaceModeInfo

	python::class_<CvInterfaceModeInfo, python::bases<CvInfoBase> >("CvInterfaceModeInfo")

		.def("getCursorIndex", &CvInterfaceModeInfo::getCursorIndex, "int ()")
		.def("getMissionType", &CvInterfaceModeInfo::getMissionType, "int ()")

		.def("getVisible", &CvInterfaceModeInfo::getVisible, "bool ()")
		.def("getGotoPlot", &CvInterfaceModeInfo::getGotoPlot, "bool ()")
		.def("getHighlightPlot", &CvInterfaceModeInfo::getHighlightPlot, "bool ()")
		.def("getSelectType", &CvInterfaceModeInfo::getSelectType, "bool ()")
		.def("getSelectAll", &CvInterfaceModeInfo::getSelectAll, "bool ()")

		.def("isAltDown", &CvInterfaceModeInfo::isAltDown, "bool ()")
		.def("isShiftDown", &CvInterfaceModeInfo::isShiftDown, "bool ()")
		.def("isCtrlDown", &CvInterfaceModeInfo::isCtrlDown, "bool ()")
		.def("isAltDownAlt", &CvInterfaceModeInfo::isAltDownAlt, "bool ()")
		.def("isShiftDownAlt", &CvInterfaceModeInfo::isShiftDownAlt, "bool ()")
		.def("isCtrlDownAlt", &CvInterfaceModeInfo::isCtrlDownAlt, "bool ()")
		;

	python::class_<CvLeaderHeadInfo, python::bases<CvInfoBase> > kLeaderHeadInfo("CvLeaderHeadInfo");
	kLeaderHeadInfo
		.def("getWonderConstructRand", &CvLeaderHeadInfo::getWonderConstructRand, "int ()")
		.def("getBaseAttitude", &CvLeaderHeadInfo::getBaseAttitude, "int ()")
		.def("getBasePeaceWeight", &CvLeaderHeadInfo::getBasePeaceWeight, "int ()")
		.def("getPeaceWeightRand", &CvLeaderHeadInfo::getPeaceWeightRand, "int ()")
		.def("getWarmongerRespect", &CvLeaderHeadInfo::getWarmongerRespect, "int ()")
		.def("getEspionageWeight", &CvLeaderHeadInfo::getEspionageWeight, "int ()")
		.def("getRefuseToTalkWarThreshold", &CvLeaderHeadInfo::getRefuseToTalkWarThreshold, "int ()")
		.def("getNoTechTradeThreshold", &CvLeaderHeadInfo::getNoTechTradeThreshold, "int ()")
		.def("getTechTradeKnownPercent", &CvLeaderHeadInfo::getTechTradeKnownPercent, "int ()")
		.def("getMaxGoldTradePercent", &CvLeaderHeadInfo::getMaxGoldTradePercent, "int ()")
		.def("getMaxGoldPerTurnTradePercent", &CvLeaderHeadInfo::getMaxGoldPerTurnTradePercent, "int ()")
		.def("getMaxWarRand", &CvLeaderHeadInfo::getMaxWarRand, "int ()")
		.def("getMaxWarNearbyPowerRatio", &CvLeaderHeadInfo::getMaxWarNearbyPowerRatio, "int ()")
		.def("getMaxWarDistantPowerRatio", &CvLeaderHeadInfo::getMaxWarDistantPowerRatio, "int ()")
		.def("getMaxWarMinAdjacentLandPercent", &CvLeaderHeadInfo::getMaxWarMinAdjacentLandPercent, "int ()")
		.def("getLimitedWarRand", &CvLeaderHeadInfo::getLimitedWarRand, "int ()")
		.def("getLimitedWarPowerRatio", &CvLeaderHeadInfo::getLimitedWarPowerRatio, "int ()")
		.def("getDogpileWarRand", &CvLeaderHeadInfo::getDogpileWarRand, "int ()")
		.def("getMakePeaceRand", &CvLeaderHeadInfo::getMakePeaceRand, "int ()")
		.def("getDeclareWarTradeRand", &CvLeaderHeadInfo::getDeclareWarTradeRand, "int ()")
		.def("getDemandRebukedSneakProb", &CvLeaderHeadInfo::getDemandRebukedSneakProb, "int ()")
		.def("getDemandRebukedWarProb", &CvLeaderHeadInfo::getDemandRebukedWarProb, "int ()")
		.def("getRazeCityProb", &CvLeaderHeadInfo::getRazeCityProb, "int ()")
		.def("getBuildUnitProb", &CvLeaderHeadInfo::getBuildUnitProb, "int ()")
		.def("getBaseAttackOddsChange", &CvLeaderHeadInfo::getBaseAttackOddsChange, "int ()")
		.def("getAttackOddsChangeRand", &CvLeaderHeadInfo::getAttackOddsChangeRand, "int ()")
		.def("getWorseRankDifferenceAttitudeChange", &CvLeaderHeadInfo::getWorseRankDifferenceAttitudeChange, "int ()")
		.def("getBetterRankDifferenceAttitudeChange", &CvLeaderHeadInfo::getBetterRankDifferenceAttitudeChange, "int ()")
		.def("getCloseBordersAttitudeChange", &CvLeaderHeadInfo::getCloseBordersAttitudeChange, "int ()")
		.def("getLostWarAttitudeChange", &CvLeaderHeadInfo::getLostWarAttitudeChange, "int ()")
		.def("getAtWarAttitudeDivisor", &CvLeaderHeadInfo::getAtWarAttitudeDivisor, "int ()")
		.def("getAtWarAttitudeChangeLimit", &CvLeaderHeadInfo::getAtWarAttitudeChangeLimit, "int ()")
		.def("getAtPeaceAttitudeDivisor", &CvLeaderHeadInfo::getAtPeaceAttitudeDivisor, "int ()")
		.def("getAtPeaceAttitudeChangeLimit", &CvLeaderHeadInfo::getAtPeaceAttitudeChangeLimit, "int ()")
		.def("getSameReligionAttitudeChange", &CvLeaderHeadInfo::getSameReligionAttitudeChange, "int ()")
		.def("getSameReligionAttitudeDivisor", &CvLeaderHeadInfo::getSameReligionAttitudeDivisor, "int ()")
		.def("getSameReligionAttitudeChangeLimit", &CvLeaderHeadInfo::getSameReligionAttitudeChangeLimit, "int ()")
		.def("getDifferentReligionAttitudeChange", &CvLeaderHeadInfo::getDifferentReligionAttitudeChange, "int ()")
		.def("getDifferentReligionAttitudeDivisor", &CvLeaderHeadInfo::getDifferentReligionAttitudeDivisor, "int ()")
		.def("getDifferentReligionAttitudeChangeLimit", &CvLeaderHeadInfo::getDifferentReligionAttitudeChangeLimit, "int ()")
		.def("getBonusTradeAttitudeDivisor", &CvLeaderHeadInfo::getBonusTradeAttitudeDivisor, "int ()")
		.def("getBonusTradeAttitudeChangeLimit", &CvLeaderHeadInfo::getBonusTradeAttitudeChangeLimit, "int ()")
		.def("getOpenBordersAttitudeDivisor", &CvLeaderHeadInfo::getOpenBordersAttitudeDivisor, "int ()")
		.def("getOpenBordersAttitudeChangeLimit", &CvLeaderHeadInfo::getOpenBordersAttitudeChangeLimit, "int ()")
		.def("getDefensivePactAttitudeDivisor", &CvLeaderHeadInfo::getDefensivePactAttitudeDivisor, "int ()")
		.def("getDefensivePactAttitudeChangeLimit", &CvLeaderHeadInfo::getDefensivePactAttitudeChangeLimit, "int ()")
		.def("getShareWarAttitudeChange", &CvLeaderHeadInfo::getShareWarAttitudeChange, "int ()")
		.def("getShareWarAttitudeDivisor", &CvLeaderHeadInfo::getShareWarAttitudeDivisor, "int ()")
		.def("getShareWarAttitudeChangeLimit", &CvLeaderHeadInfo::getShareWarAttitudeChangeLimit, "int ()")
		.def("getFavoriteCivicAttitudeChange", &CvLeaderHeadInfo::getFavoriteCivicAttitudeChange, "int ()")
		.def("getFavoriteCivicAttitudeDivisor", &CvLeaderHeadInfo::getFavoriteCivicAttitudeDivisor, "int ()")
		.def("getFavoriteCivicAttitudeChangeLimit", &CvLeaderHeadInfo::getFavoriteCivicAttitudeChangeLimit, "int ()")
		.def("getDemandTributeAttitudeThreshold", &CvLeaderHeadInfo::getDemandTributeAttitudeThreshold, "int ()")
		.def("getNoGiveHelpAttitudeThreshold", &CvLeaderHeadInfo::getNoGiveHelpAttitudeThreshold, "int ()")
		.def("getTechRefuseAttitudeThreshold", &CvLeaderHeadInfo::getTechRefuseAttitudeThreshold, "int ()")
		.def("getStrategicBonusRefuseAttitudeThreshold", &CvLeaderHeadInfo::getStrategicBonusRefuseAttitudeThreshold, "int ()")
		.def("getHappinessBonusRefuseAttitudeThreshold", &CvLeaderHeadInfo::getHappinessBonusRefuseAttitudeThreshold, "int ()")
		.def("getHealthBonusRefuseAttitudeThreshold", &CvLeaderHeadInfo::getHealthBonusRefuseAttitudeThreshold, "int ()")
		.def("getMapRefuseAttitudeThreshold", &CvLeaderHeadInfo::getMapRefuseAttitudeThreshold, "int ()")
		.def("getDeclareWarRefuseAttitudeThreshold", &CvLeaderHeadInfo::getDeclareWarRefuseAttitudeThreshold, "int ()")
		.def("getDeclareWarThemRefuseAttitudeThreshold", &CvLeaderHeadInfo::getDeclareWarThemRefuseAttitudeThreshold, "int ()")
		.def("getStopTradingRefuseAttitudeThreshold", &CvLeaderHeadInfo::getStopTradingRefuseAttitudeThreshold, "int ()")
		.def("getStopTradingThemRefuseAttitudeThreshold", &CvLeaderHeadInfo::getStopTradingThemRefuseAttitudeThreshold, "int ()")
		.def("getAdoptCivicRefuseAttitudeThreshold", &CvLeaderHeadInfo::getAdoptCivicRefuseAttitudeThreshold, "int ()")
		.def("getConvertReligionRefuseAttitudeThreshold", &CvLeaderHeadInfo::getConvertReligionRefuseAttitudeThreshold, "int ()")
		.def("getOpenBordersRefuseAttitudeThreshold", &CvLeaderHeadInfo::getOpenBordersRefuseAttitudeThreshold, "int ()")
		.def("getDefensivePactRefuseAttitudeThreshold", &CvLeaderHeadInfo::getDefensivePactRefuseAttitudeThreshold, "int ()")
		.def("getPermanentAllianceRefuseAttitudeThreshold", &CvLeaderHeadInfo::getPermanentAllianceRefuseAttitudeThreshold, "int ()")
		.def("getVassalRefuseAttitudeThreshold", &CvLeaderHeadInfo::getVassalRefuseAttitudeThreshold, "int ()")
		.def("getFavoriteCivic", &CvLeaderHeadInfo::getFavoriteCivic, "int ()")
		.def("getFavoriteReligion", &CvLeaderHeadInfo::getFavoriteReligion, "int ()")
		.def("getVassalPowerModifier", &CvLeaderHeadInfo::getVassalPowerModifier, "int ()")
		.def("getFreedomAppreciation", &CvLeaderHeadInfo::getFreedomAppreciation, "int ()")

		.def("getArtDefineTag", &CvLeaderHeadInfo::getArtDefineTag, "string ()")

		// Arrays

		.def("hasTrait", &CvLeaderHeadInfo::hasTrait, "bool (int i)")

		.def("getFlavorValue", &CvLeaderHeadInfo::getFlavorValue, "int (int i)")
		.def("getContactRand", &CvLeaderHeadInfo::getContactRand, "int (int i)")
		.def("getContactDelay", &CvLeaderHeadInfo::getContactDelay, "int (int i)")
		.def("getMemoryDecayRand", &CvLeaderHeadInfo::getMemoryDecayRand, "int (int i)")
		.def("getMemoryAttitudePercent", &CvLeaderHeadInfo::getMemoryAttitudePercent, "int (int i)")
		.def("getNoWarAttitudeProb", &CvLeaderHeadInfo::getNoWarAttitudeProb, "int (int i)")
		.def("getUnitAIWeightModifier", &CvLeaderHeadInfo::getUnitAIWeightModifier, "int (int i)")
		.def("getImprovementWeightModifier", &CvLeaderHeadInfo::getImprovementWeightModifier, "int (int i)")
		.def("getDiploPeaceIntroMusicScriptIds", &CvLeaderHeadInfo::getDiploPeaceIntroMusicScriptIds, "int (int i)")
		.def("getDiploPeaceMusicScriptIds", &CvLeaderHeadInfo::getDiploPeaceMusicScriptIds, "int (int i)")
		.def("getDiploWarIntroMusicScriptIds", &CvLeaderHeadInfo::getDiploWarIntroMusicScriptIds, "int (int i)")
		.def("getDiploWarMusicScriptIds", &CvLeaderHeadInfo::getDiploWarMusicScriptIds, "int (int i)")

		// Other

		.def("getLeaderHead", &CvLeaderHeadInfo::getLeaderHead, "string ()")
		.def("getButton", &CvLeaderHeadInfo::getButton, "string ()")
		;
	CyInfoPythonInterfaceLeaderHead2(kLeaderHeadInfo);	// added by Trait Workshop

	// CvProcessInfos
	python::class_<CvProcessInfo, python::bases<CvInfoBase> > kProcessInfo("CvProcessInfo");	// changed by Trait Workshop (was without a name)
	kProcessInfo
		.def("getTechPrereq", &CvProcessInfo::getTechPrereq, "int ()")

		// Arrays

		.def("getProductionToCommerceModifier", &CvProcessInfo::getProductionToCommerceModifier, "int (int i)")
		;
	CyInfoPythonInterfaceProcess2(kProcessInfo);	// added by Trait Workshop

	python::class_<CvVoteInfo, python::bases<CvInfoBase> >("CvVoteInfo")
		.def("getPopulationThreshold", &CvVoteInfo::getPopulationThreshold, "int ()")
		.def("getStateReligionVotePercent", &CvVoteInfo::getStateReligionVotePercent, "int ()")
		.def("getTradeRoutes", &CvVoteInfo::getTradeRoutes, "int ()")
		.def("getMinVoters", &CvVoteInfo::getMinVoters, "int ()")

		.def("isSecretaryGeneral", &CvVoteInfo::isSecretaryGeneral, "bool ()")
		.def("isVictory", &CvVoteInfo::isVictory, "bool ()")
		.def("isFreeTrade", &CvVoteInfo::isFreeTrade, "bool ()")
		.def("isNoNukes", &CvVoteInfo::isNoNukes, "bool ()")
		.def("isCityVoting", &CvVoteInfo::isCityVoting, "bool ()")
		.def("isCivVoting", &CvVoteInfo::isCivVoting, "bool ()")
		.def("isDefensivePact", &CvVoteInfo::isDefensivePact, "bool ()")
		.def("isOpenBorders", &CvVoteInfo::isOpenBorders, "bool ()")
		.def("isForcePeace", &CvVoteInfo::isForcePeace, "bool ()")
		.def("isForceNoTrade", &CvVoteInfo::isForceNoTrade, "bool ()")
		.def("isForceWar", &CvVoteInfo::isForceWar, "bool ()")
		.def("isAssignCity", &CvVoteInfo::isAssignCity, "bool ()")

		// Arrays

		.def("isForceCivic", &CvVoteInfo::isForceCivic, "bool (int i)")
		.def("isVoteSourceType", &CvVoteInfo::isVoteSourceType, "bool (int i)")
		;

	python::class_<CvProjectInfo, python::bases<CvInfoBase> > kProjectInfo("CvProjectInfo");
	kProjectInfo
		.def("getVictoryPrereq", &CvProjectInfo::getVictoryPrereq, "int ()")
		.def("getTechPrereq", &CvProjectInfo::getTechPrereq, "int ()")
		.def("getAnyoneProjectPrereq", &CvProjectInfo::getAnyoneProjectPrereq, "int ()")
		.def("getMaxGlobalInstances", &CvProjectInfo::getMaxGlobalInstances, "int ()")
		.def("getMaxTeamInstances", &CvProjectInfo::getMaxTeamInstances, "int ()")
		.def("getProductionCost", &CvProjectInfo::getProductionCost, "int ()")
		.def("getNukeInterception", &CvProjectInfo::getNukeInterception, "int ()")
		.def("getTechShare", &CvProjectInfo::getTechShare, "int ()")
		.def("getEveryoneSpecialUnit", &CvProjectInfo::getEveryoneSpecialUnit, "int ()")
		.def("getEveryoneSpecialBuilding", &CvProjectInfo::getEveryoneSpecialBuilding, "int ()")

		.def("isSpaceship", &CvProjectInfo::isSpaceship, "bool ()")
		.def("isAllowsNukes", &CvProjectInfo::isAllowsNukes, "bool ()")

		.def("getMovieArtDef", &CvProjectInfo::getMovieArtDef, "string ()")
		.def("getCreateSound", &CvProjectInfo::getCreateSound, "string ()")

		// Arrays

		.def("getBonusProductionModifier", &CvProjectInfo::getBonusProductionModifier, "int (int i)")
		.def("getVictoryThreshold", &CvProjectInfo::getVictoryThreshold, "int (int i)")
		.def("getVictoryMinThreshold", &CvProjectInfo::getVictoryMinThreshold, "int (int i)")
		.def("getVictoryDelayPercent", &CvProjectInfo::getVictoryDelayPercent, "int ()")
		.def("getSuccessRate", &CvProjectInfo::getSuccessRate, "int ()")
		.def("getProjectsNeeded", &CvProjectInfo::getProjectsNeeded, "int (int i)")
		;
	CyInfoPythonInterfaceProject2(kProjectInfo);	// added by Trait Workshop

	python::class_<CvReligionInfo, python::bases<CvInfoBase> > kReligionInfo("CvReligionInfo");
	kReligionInfo
		.def("getChar", &CvReligionInfo::getChar, "int ()")
		.def("getHolyCityChar", &CvReligionInfo::getHolyCityChar, "int ()")
		.def("getTechPrereq", &CvReligionInfo::getTechPrereq, "int ()")
		.def("getFreeUnitClass", &CvReligionInfo::getFreeUnitClass, "int ()")
		.def("getNumFreeUnits", &CvReligionInfo::getNumFreeUnits, "int ()")
		.def("getSpreadFactor", &CvReligionInfo::getSpreadFactor, "int ()")
		.def("getMissionType", &CvReligionInfo::getMissionType, "int ()")

		.def("getTechButton", &CvReligionInfo::getTechButton, "string ()")
		.def("getGenericTechButton", &CvReligionInfo::getGenericTechButton, "string ()")
		.def("getMovieFile", &CvReligionInfo::getMovieFile, "string ()")
		.def("getMovieSound", &CvReligionInfo::getMovieSound, "string ()")
		.def("getSound", &CvReligionInfo::getSound, "string ()")
		.def("getButtonDisabled", &CvReligionInfo::getButtonDisabled, "string ()")
		.def("getAdjectiveKey", &CvReligionInfo::pyGetAdjectiveKey, "wstring ()")

		// Arrays

		.def("getGlobalReligionCommerce", &CvReligionInfo::getGlobalReligionCommerce, "int (int i)")
		.def("getHolyCityCommerce", &CvReligionInfo::getHolyCityCommerce, "int (int i)")
		.def("getStateReligionCommerce", &CvReligionInfo::getStateReligionCommerce, "int (int i)")
		;
	CyInfoPythonInterfaceReligion2(kReligionInfo);	// added by Trait Workshop

	python::class_<CvCorporationInfo, python::bases<CvInfoBase> > kCorporationInfo("CvCorporationInfo");
	kCorporationInfo
		.def("getChar", &CvCorporationInfo::getChar, "int ()")
		.def("getHeadquarterChar", &CvCorporationInfo::getHeadquarterChar, "int ()")
		.def("getTechPrereq", &CvCorporationInfo::getTechPrereq, "int ()")
		.def("getFreeUnitClass", &CvCorporationInfo::getFreeUnitClass, "int ()")
		.def("getSpreadFactor", &CvCorporationInfo::getSpreadFactor, "int ()")
		.def("getSpreadCost", &CvCorporationInfo::getSpreadCost, "int ()")
		.def("getMaintenance", &CvCorporationInfo::getMaintenance, "int ()")
		.def("getMissionType", &CvCorporationInfo::getMissionType, "int ()")

		.def("getMovieFile", &CvCorporationInfo::getMovieFile, "string ()")
		.def("getMovieSound", &CvCorporationInfo::getMovieSound, "string ()")
		.def("getSound", &CvCorporationInfo::getSound, "string ()")

		// Arrays

		.def("getPrereqBonus", &CvCorporationInfo::getPrereqBonus, "int (int i)")
		.def("getHeadquarterCommerce", &CvCorporationInfo::getHeadquarterCommerce, "int (int i)")
		.def("getCommerceProduced", &CvCorporationInfo::getCommerceProduced, "int (int i)")
		.def("getYieldProduced", &CvCorporationInfo::getYieldProduced, "int (int i)")
		;
	CyInfoPythonInterfaceCorporation2(kCorporationInfo);	// added by Trait Workshop

	python::class_<CvTraitInfo, python::bases<CvInfoBase> > kTraitInfo("CvTraitInfo");
	kTraitInfo
		.def("getHealth", &CvTraitInfo::getHealth, "int ()")
		.def("getHappiness", &CvTraitInfo::getHappiness, "int ()")
		.def("getMaxAnarchy", &CvTraitInfo::getMaxAnarchy, "int ()")
		.def("getUpkeepModifier", &CvTraitInfo::getUpkeepModifier, "int ()")
		.def("getLevelExperienceModifier", &CvTraitInfo::getLevelExperienceModifier, "int ()")
		.def("getGreatPeopleRateModifier", &CvTraitInfo::getGreatPeopleRateModifier, "int ()")
		.def("getGreatGeneralRateModifier", &CvTraitInfo::getGreatGeneralRateModifier, "int ()")
		.def("getDomesticGreatGeneralRateModifier", &CvTraitInfo::getDomesticGreatGeneralRateModifier, "int ()")
		.def("getMaxGlobalBuildingProductionModifier", &CvTraitInfo::getMaxGlobalBuildingProductionModifier, "int ()")
		.def("getMaxTeamBuildingProductionModifier", &CvTraitInfo::getMaxTeamBuildingProductionModifier, "int ()")
		.def("getMaxPlayerBuildingProductionModifier", &CvTraitInfo::getMaxPlayerBuildingProductionModifier, "int ()")
		.def("getWorkerSpeedModifier", &CvTraitInfo::getWorkerSpeedModifier, "int ()")
		.def("getFreeExperience", &CvTraitInfo::getFreeExperience, "int ()")
		.def("getMilitaryProductionModifier", &CvTraitInfo::getMilitaryProductionModifier, "int ()")
		.def("getImprovementUpgradeRateModifier", &CvTraitInfo::getImprovementUpgradeRateModifier, "int ()")
		.def("getDistanceMaintenanceModifier", &CvTraitInfo::getDistanceMaintenanceModifier, "int ()")
		.def("getNumCitiesMaintenanceModifier", &CvTraitInfo::getNumCitiesMaintenanceModifier, "int ()")
		.def("getWarWearinessModifier", &CvTraitInfo::getWarWearinessModifier, "int ()")
		.def("getFreeSpecialist", &CvTraitInfo::getFreeSpecialist, "int ()")
		.def("getTradeRoutes", &CvTraitInfo::getTradeRoutes, "int ()")
		.def("getExpInBorderModifier", &CvTraitInfo::getExpInBorderModifier, "int ()")
		.def("getCityRadiusChange", &CvTraitInfo::getCityRadiusChange, "int ()")
		.def("getCityRadiusCultureLevel", &CvTraitInfo::getCityRadiusCultureLevel, "int ()")
		.def("getSummonDuration", &CvTraitInfo::getSummonDuration, "int ()")
		.def("getGoldenAgeModifier", &CvTraitInfo::getGoldenAgeModifier, "int ()")
		.def("getGoldenAgeGreatPeopleRateModifier", &CvTraitInfo::getGoldenAgeGreatPeopleRateModifier, "int ()")
		.def("getBonusYieldChange", &CvTraitInfo::getBonusYieldChange, "int (int iBonus, int iYield)")
		.def("getCapitalBuildingProductionModifier", &CvTraitInfo::getCapitalBuildingProductionModifier, "int ()")
		.def("getPillageGoldModifier", &CvTraitInfo::getPillageGoldModifier, "int ()")
		.def("getCityCaptureGoldModifier", &CvTraitInfo::getCityCaptureGoldModifier, "int ()")
		.def("getNewCityCultureLevel", &CvTraitInfo::getNewCityCultureLevel, "int ()")
		.def("getMaxCities", &CvTraitInfo::getMaxCities, "int ()")
		.def("getUnitCostModifier", &CvTraitInfo::getUnitCostModifier, "int ()")
		.def("getBuildingCostModifier", &CvTraitInfo::getBuildingCostModifier, "int ()")
		.def("isNoPillageInBorders", &CvTraitInfo::isNoPillageInBorders, "bool ()")
		.def("getMinCityRangeChange", &CvTraitInfo::getMinCityRangeChange, "int ()")
		.def("isFoundInForeignTerritory", &CvTraitInfo::isFoundInForeignTerritory, "bool ()")
		.def("isNoGlobalWarmingInBorders", &CvTraitInfo::isNoGlobalWarmingInBorders, "bool ()")
		.def("getReligionSpreadChange", &CvTraitInfo::getReligionSpreadChange, "int ()")
		.def("getCorporationSpreadChange", &CvTraitInfo::getCorporationSpreadChange, "int ()")
		.def("getGoldenAgeLandMovesChange", &CvTraitInfo::getGoldenAgeLandMovesChange, "int ()")
		.def("getGoldenAgeSeaMovesChange", &CvTraitInfo::getGoldenAgeSeaMovesChange, "int ()")
		.def("isInlandCanals", &CvTraitInfo::isInlandCanals, "bool ()")
		.def("isBarbarianAlly", &CvTraitInfo::isBarbarianAlly, "bool ()")
		.def("getStartBiasCoastal", &CvTraitInfo::getStartBiasCoastal, "int ()")
		.def("getStartBiasRiver", &CvTraitInfo::getStartBiasRiver, "int ()")
		.def("getStartBiasTerrain", &CvTraitInfo::getStartBiasTerrain, "int (int i)")
		.def("getStartBiasFeature", &CvTraitInfo::getStartBiasFeature, "int (int i)")
		.def("getStartBiasBonus", &CvTraitInfo::getStartBiasBonus, "int (int i)")
		.def("getNumCityFoundedUnits", &CvTraitInfo::getNumCityFoundedUnits, "int ()")
		.def("getCityFoundedUnitClass", &CvTraitInfo::getCityFoundedUnitClass, "int (int i)")
		.def("getCityFoundedUnitNum", &CvTraitInfo::getCityFoundedUnitNum, "int (int i)")
		.def("getGoldInterestPercent", &CvTraitInfo::getGoldInterestPercent, "int ()")
		.def("getGoldInterestMax", &CvTraitInfo::getGoldInterestMax, "int ()")
		.def("getPeaceAngerPerTurn", &CvTraitInfo::getPeaceAngerPerTurn, "int ()")
		.def("getPeaceAngerDecayPerTurn", &CvTraitInfo::getPeaceAngerDecayPerTurn, "int ()")
		.def("getPeaceAngerMax", &CvTraitInfo::getPeaceAngerMax, "int ()")
		.def("getCultureRangeChange", &CvTraitInfo::getCultureRangeChange, "int ()")
		.def("getMaxCitiesPercent", &CvTraitInfo::getMaxCitiesPercent, "int ()")
		.def("getMaxCitiesLimit", &CvTraitInfo::getMaxCitiesLimit, "int (WorldSizeTypes eWorldSize)")
		.def("getNewCityPopulation", &CvTraitInfo::getNewCityPopulation, "int ()")
		.def("isNewCityStateReligion", &CvTraitInfo::isNewCityStateReligion, "bool ()")
		.def("getOccupationTimeModifier", &CvTraitInfo::getOccupationTimeModifier, "int ()")
		.def("getConquestCulturePercent", &CvTraitInfo::getConquestCulturePercent, "int ()")
		.def("getConquestBuildingSurviveModifier", &CvTraitInfo::getConquestBuildingSurviveModifier, "int ()")
		.def("isNoConquestPopulationLoss", &CvTraitInfo::isNoConquestPopulationLoss, "bool ()")
		.def("isNoAutoRaze", &CvTraitInfo::isNoAutoRaze, "bool ()")
		.def("isConquestLearnUniqueUnits", &CvTraitInfo::isConquestLearnUniqueUnits, "bool ()")
		.def("isConquestLearnUniqueBuildings", &CvTraitInfo::isConquestLearnUniqueBuildings, "bool ()")
		.def("getStateReligionHappiness", &CvTraitInfo::getStateReligionHappiness, "int ()")
		.def("getStateReligionHealth", &CvTraitInfo::getStateReligionHealth, "int ()")
		.def("getGreatPeopleClassRateModifier", &CvTraitInfo::getGreatPeopleClassRateModifier, "int (int iUnitClass)")
		.def("getEnemyMoveCostInBorders", &CvTraitInfo::getEnemyMoveCostInBorders, "int ()")
		.def("getSpecialBuildingProductionModifier", &CvTraitInfo::getSpecialBuildingProductionModifier, "int (int iSpecialBuilding)")
		.def("getKnownTechCostModifier", &CvTraitInfo::getKnownTechCostModifier, "int ()")
		.def("getKnownTechCostLimit", &CvTraitInfo::getKnownTechCostLimit, "int ()")
		.def("isConquestHeal", &CvTraitInfo::isConquestHeal, "bool ()")
		.def("getNewWorldCityPopulation", &CvTraitInfo::getNewWorldCityPopulation, "int ()")
		.def("getOverseasCityPopulation", &CvTraitInfo::getOverseasCityPopulation, "int ()")
		.def("getOverseasMaintenanceModifier", &CvTraitInfo::getOverseasMaintenanceModifier, "int ()")
		.def("getDistantTradeRouteModifier", &CvTraitInfo::getDistantTradeRouteModifier, "int ()")
		.def("getEnemyAttritionInBorders", &CvTraitInfo::getEnemyAttritionInBorders, "int ()")
		.def("getEnemyAttritionLimit", &CvTraitInfo::getEnemyAttritionLimit, "int ()")
		.def("getAnarchyGoldenAgePercent", &CvTraitInfo::getAnarchyGoldenAgePercent, "int ()")
		.def("getTechCostModifier", &CvTraitInfo::getTechCostModifier, "int ()")
		.def("getAttitudeChange", &CvTraitInfo::getAttitudeChange, "int ()")
		.def("getRouteMovementModifierInBorders", &CvTraitInfo::getRouteMovementModifierInBorders, "int ()")
		.def("getHappinessPerReligion", &CvTraitInfo::getHappinessPerReligion, "int ()")
		.def("getCommercePerReligion", &CvTraitInfo::getCommercePerReligion, "int (int i)")
		.def("getWorldWonderCommerceChange", &CvTraitInfo::getWorldWonderCommerceChange, "int (int i)")
		.def("getGlobalWorldWonderCommerceChange", &CvTraitInfo::getGlobalWorldWonderCommerceChange, "int (int i)")
		.def("getEnemyWarWearinessModifier", &CvTraitInfo::getEnemyWarWearinessModifier, "int ()")
		.def("isConquestStateReligion", &CvTraitInfo::isConquestStateReligion, "bool ()")
		.def("isConquestReligionBuilding", &CvTraitInfo::isConquestReligionBuilding, "bool (int iSpecialBuilding)")
		.def("isNoTechCivic", &CvTraitInfo::isNoTechCivic, "bool (int i)")
		.def("getMaxNationalWondersPerCity", &CvTraitInfo::getMaxNationalWondersPerCity, "int ()")
		.def("getMaxNationalWondersPerCityForOCC", &CvTraitInfo::getMaxNationalWondersPerCityForOCC, "int ()")
		.def("isHumanCanBeVassal", &CvTraitInfo::isHumanCanBeVassal, "bool ()")
		.def("getYieldModifier", &CvTraitInfo::getYieldModifier, "int (int i)")
		.def("getSpecialistExtraCommerce", &CvTraitInfo::getSpecialistExtraCommerce, "int (int i)")
		.def("getUnitCombatFreeExperience", &CvTraitInfo::getUnitCombatFreeExperience, "int (int i)")
		.def("getUnitCombatProductionModifier", &CvTraitInfo::getUnitCombatProductionModifier, "int (int i)")
		.def("getUnitCombatUpgradeDiscount", &CvTraitInfo::getUnitCombatUpgradeDiscount, "int (int i)")
		.def("isUpgradeAnywhereUnitCombat", &CvTraitInfo::isUpgradeAnywhereUnitCombat, "bool (int i)")
		.def("isUpgradeAnywhereExcludeEnemy", &CvTraitInfo::isUpgradeAnywhereExcludeEnemy, "bool (int i)")
		.def("getTerrainYieldChange", &CvTraitInfo::getTerrainYieldChange, "int (int iTerrain, int iYield)")
		.def("getFeatureYieldChange", &CvTraitInfo::getFeatureYieldChange, "int (int iFeature, int iYield)")
		.def("getFeatureProductionChange", &CvTraitInfo::getFeatureProductionChange, "int (int iFeature)")
		.def("getFeatureGrowthChange", &CvTraitInfo::getFeatureGrowthChange, "int (int iFeature)")
		.def("getFeatureHealthChange", &CvTraitInfo::getFeatureHealthChange, "int (int iFeature)")
		.def("getSpecialistYieldChange", &CvTraitInfo::getSpecialistYieldChange, "int (int iSpecialist, int iYield)")
		.def("getSpecialistCommerceChange", &CvTraitInfo::getSpecialistCommerceChange, "int (int iSpecialist, int iCommerce)")
		.def("getImprovementYieldChanges", &CvTraitInfo::getImprovementYieldChanges, "int (int iImprovement, int iYield)")
		.def("getRiverPlotYieldChange", &CvTraitInfo::getRiverPlotYieldChange, "int (int i)")
		.def("getRiverEdgeYieldPercent", &CvTraitInfo::getRiverEdgeYieldPercent, "int (int i)")
		.def("getNumUniqueUnits", &CvTraitInfo::getNumUniqueUnits, "int ()")
		.def("getUniqueUnitClass", &CvTraitInfo::getUniqueUnitClass, "int (int i)")
		.def("getUniqueUnit", &CvTraitInfo::getUniqueUnit, "int (int i)")
		.def("getUniqueUnitForClass", &CvTraitInfo::getUniqueUnitForClass, "int (int iUnitClass)")
		.def("getNumUniqueBuildings", &CvTraitInfo::getNumUniqueBuildings, "int ()")
		.def("getUniqueBuildingClass", &CvTraitInfo::getUniqueBuildingClass, "int (int i)")
		.def("getUniqueBuilding", &CvTraitInfo::getUniqueBuilding, "int (int i)")
		.def("getUniqueBuildingForClass", &CvTraitInfo::getUniqueBuildingForClass, "int (int iBuildingClass)")
		.def("getLakePlotYieldChange", &CvTraitInfo::getLakePlotYieldChange, "int (int i)")
		.def("getAngryYieldChange", &CvTraitInfo::getAngryYieldChange, "int (int i)")
		.def("getAngryCommerceChange", &CvTraitInfo::getAngryCommerceChange, "int (int i)")
		.def("getUnhealthyYieldChange", &CvTraitInfo::getUnhealthyYieldChange, "int (int i)")
		.def("getUnhealthyCommerceChange", &CvTraitInfo::getUnhealthyCommerceChange, "int (int i)")

		.def("getShortDescription", &CvTraitInfo::getShortDescription, "int (int i)")
		.def("getExtraYieldThreshold", &CvTraitInfo::getExtraYieldThreshold, "int (int i)")
		.def("getTradeYieldModifier", &CvTraitInfo::getTradeYieldModifier, "int (int i)")
		.def("getCommerceChange", &CvTraitInfo::getCommerceChange, "int (int i)")
		.def("getCommerceModifier", &CvTraitInfo::getCommerceModifier, "int (int i)")

		.def("isFreePromotion", &CvTraitInfo::isFreePromotion, "int (int i)")
		.def("isMaintainFeatures", &CvTraitInfo::isMaintainFeatures, "bool (int i)")
		.def("getFeatureRouteType", &CvTraitInfo::getFeatureRouteType, "int (int i)")
		.def("isIgnoreBuildingObsolescence", &CvTraitInfo::isIgnoreBuildingObsolescence, "bool ()")
		.def("isNoObsoleteBuildingClass", &CvTraitInfo::isNoObsoleteBuildingClass, "bool (int i)")
		.def("isNoObsoleteSpecialBuilding", &CvTraitInfo::isNoObsoleteSpecialBuilding, "bool (int i)")
		.def("isIgnoreBonusObsolescence", &CvTraitInfo::isIgnoreBonusObsolescence, "bool ()")
		.def("isNoObsoleteBonus", &CvTraitInfo::isNoObsoleteBonus, "bool (int i)")
		.def("getNumConditionalFreeTraits", &CvTraitInfo::getNumConditionalFreeTraits, "int ()")
		.def("getConditionalFreeTraitType", &CvTraitInfo::getConditionalFreeTraitType, "int (int i)")
		.def("getNumFreePromotionSets", &CvTraitInfo::getNumFreePromotionSets, "int ()")
		.def("isFreePromotionSetPromotion", &CvTraitInfo::isFreePromotionSetPromotion, "bool (int iSet, int iPromotion)")
		.def("isFreePromotionSetUnitCombat", &CvTraitInfo::isFreePromotionSetUnitCombat, "bool (int iSet, int iUnitCombat)")
		.def("isUnitCombatFreePromotion", &CvTraitInfo::isUnitCombatFreePromotion, "bool (int iUnitCombat, int iPromotion)")
		.def("isFreePromotionSetUnitClass", &CvTraitInfo::isFreePromotionSetUnitClass, "bool (int iSet, int iUnitClass)")
		.def("isFreePromotionSetNoUnitCombat", &CvTraitInfo::isFreePromotionSetNoUnitCombat, "bool (int iSet)")
		.def("isFreePromotionSetDomain", &CvTraitInfo::isFreePromotionSetDomain, "bool (int iSet, int iDomain)")
		.def("isFreePromotionSetUnit", &CvTraitInfo::isFreePromotionSetUnit, "bool (int iSet, int iUnit)")
		.def("isUnitFreePromotion", &CvTraitInfo::isUnitFreePromotion, "bool (int iUnit, int iPromotion)")
		;

	// The rest of CvTraitInfo in another function (added by Trait Workshop): more in this function overflows MSVC 7.1 (C1204)
	CyInfoPythonInterfaceTrait2(kTraitInfo);

	// CvWorldInfo
	python::class_<CvWorldInfo, python::bases<CvInfoBase> >("CvWorldInfo")
		.def("getDefaultPlayers", &CvWorldInfo::getDefaultPlayers, "int ()")
		.def("getUnitNameModifier", &CvWorldInfo::getUnitNameModifier, "int ()")
		.def("getTargetNumCities", &CvWorldInfo::getTargetNumCities, "int ()")
		.def("getNumFreeBuildingBonuses", &CvWorldInfo::getNumFreeBuildingBonuses, "int ()")
		.def("getBuildingClassPrereqModifier", &CvWorldInfo::getBuildingClassPrereqModifier, "int ()")
		.def("getMaxConscriptModifier", &CvWorldInfo::getMaxConscriptModifier, "int ()")
		.def("getWarWearinessModifier", &CvWorldInfo::getWarWearinessModifier, "int ()")
		.def("getGridWidth", &CvWorldInfo::getGridWidth, "int ()")
		.def("getGridHeight", &CvWorldInfo::getGridHeight, "int ()")
		.def("getTerrainGrainChange", &CvWorldInfo::getTerrainGrainChange, "int ()")
		.def("getFeatureGrainChange", &CvWorldInfo::getFeatureGrainChange, "int ()")
		.def("getResearchPercent", &CvWorldInfo::getResearchPercent, "int ()")
		.def("getTradeProfitPercent", &CvWorldInfo::getTradeProfitPercent, "int ()")
		.def("getDistanceMaintenancePercent", &CvWorldInfo::getDistanceMaintenancePercent, "int ()")
		.def("getNumCitiesMaintenancePercent", &CvWorldInfo::getNumCitiesMaintenancePercent, "int ()")
		.def("getColonyMaintenancePercent", &CvWorldInfo::getColonyMaintenancePercent, "int ()")
		.def("getCorporationMaintenancePercent", &CvWorldInfo::getCorporationMaintenancePercent, "int ()")
		.def("getNumCitiesAnarchyPercent", &CvWorldInfo::getNumCitiesAnarchyPercent, "int ()")
		;

	python::class_<CvClimateInfo, python::bases<CvInfoBase> >("CvClimateInfo")
		.def("getDesertPercentChange", &CvClimateInfo::getDesertPercentChange, "int ()")
		.def("getJungleLatitude", &CvClimateInfo::getJungleLatitude, "int ()")
		.def("getHillRange", &CvClimateInfo::getHillRange, "int ()")
		.def("getPeakPercent", &CvClimateInfo::getPeakPercent, "int ()")

		.def("getSnowLatitudeChange", &CvClimateInfo::getSnowLatitudeChange, "float ()")
		.def("getTundraLatitudeChange", &CvClimateInfo::getTundraLatitudeChange, "float ()")
		.def("getGrassLatitudeChange", &CvClimateInfo::getGrassLatitudeChange, "float ()")
		.def("getDesertBottomLatitudeChange", &CvClimateInfo::getDesertBottomLatitudeChange, "float ()")
		.def("getDesertTopLatitudeChange", &CvClimateInfo::getDesertTopLatitudeChange, "float ()")
		.def("getIceLatitude", &CvClimateInfo::getIceLatitude, "float ()")
		.def("getRandIceLatitude", &CvClimateInfo::getRandIceLatitude, "float ()")
		;

	python::class_<CvSeaLevelInfo, python::bases<CvInfoBase> >("CvSeaLevelInfo")
		.def("getSeaLevelChange", &CvSeaLevelInfo::getSeaLevelChange, "int ()")
		;

	python::class_<CvAssetInfoBase>("CvAssetInfoBase")
		.def("setTag", &CvAssetInfoBase::setTag, "void (string)")
		.def("getTag", &CvAssetInfoBase::getTag, "string ()")
		.def("setPath", &CvAssetInfoBase::setPath, "void (string)")
		.def("getPath", &CvAssetInfoBase::getPath, "string ()")
		;

	python::class_<CvArtInfoAsset, python::bases<CvAssetInfoBase> >("CvArtInfoAsset")
		.def("getButton", &CvArtInfoAsset::getButton, "string ()")
		.def("setNIF", &CvArtInfoAsset::setNIF, "void (string)")
		.def("getNIF", &CvArtInfoAsset::getNIF, "string ()")
		.def("setKFM", &CvArtInfoAsset::setKFM, "void (string)")
		.def("getKFM", &CvArtInfoAsset::getKFM, "string ()")
		;

	python::class_<CvArtInfoScalableAsset, python::bases<CvArtInfoAsset, CvScalableInfo> >("CvArtInfoScalableAsset")
		;

	python::class_<CvArtInfoInterface, python::bases<CvArtInfoAsset> >("CvArtInfoInterface")
		;

	python::class_<CvArtInfoMovie, python::bases<CvArtInfoAsset> >("CvArtInfoMovie")
		;

	python::class_<CvArtInfoMisc, python::bases<CvArtInfoAsset> >("CvArtInfoMisc")
		;

	python::class_<CvArtInfoUnit, python::bases<CvArtInfoScalableAsset> >("CvArtInfoUnit")
		.def("getInterfaceScale", &CvArtInfoUnit::getInterfaceScale, "float ()")
		.def("getKFM", &CvArtInfoUnit::getKFM, "string ()")
		;

	python::class_<CvArtInfoBuilding, python::bases<CvArtInfoScalableAsset> >("CvArtInfoBuilding")
		.def("isAnimated", &CvArtInfoBuilding::isAnimated, "bool ()")
		;

	python::class_<CvArtInfoCivilization, python::bases<CvArtInfoAsset> >("CvArtInfoCivilization")
		.def("isWhiteFlag", &CvArtInfoCivilization::isWhiteFlag, "bool ()")
		;

	python::class_<CvArtInfoLeaderhead, python::bases<CvArtInfoAsset> >("CvArtInfoLeaderhead")
		;

	python::class_<CvArtInfoBonus, python::bases<CvArtInfoScalableAsset> >("CvArtInfoBonus")
		;

	python::class_<CvArtInfoImprovement, python::bases<CvArtInfoScalableAsset> >("CvArtInfoImprovement")
		.def("isExtraAnimations", &CvArtInfoImprovement::isExtraAnimations, "bool ()")
		;

	python::class_<CvArtInfoTerrain, python::bases<CvArtInfoAsset> >("CvArtInfoTerrain")
		;

	python::class_<CvArtInfoFeature, python::bases<CvArtInfoScalableAsset> >("CvArtInfoFeature")
		.def("isAnimated", &CvArtInfoFeature::isAnimated, "bool ()")
		.def("isRiverArt", &CvArtInfoFeature::isRiverArt, "bool ()")
		.def("getFeatureDummyNodeName", &CvArtInfoFeature::getFeatureDummyNodeName, "string (int variety, string tagName)")
		;

	CyInfoPythonInterface5();	// added by Trait Workshop: the other infos (CyInfoInterface5.cpp)
}
