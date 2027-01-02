#pragma once

// CvGameTextMgrUtils.h (added by Trait Workshop)
//
// Help text helpers shared by CvGameTextMgr.cpp and CvGameTextMgrTrait.cpp. getBuildResultDescription is defined in
// CvGameTextMgr.cpp; getLinkText, getConditionalFreeTraitConditions, getCityConditionNames, getCityConditionText and
// formatHundredths in CvGameTextMgrTrait.cpp; getFoodProductionText in CvGameTextMgrTags.cpp.

#ifndef CV_GAME_TEXT_MGR_UTILS_H
#define CV_GAME_TEXT_MGR_UTILS_H

struct ConditionalFreeTrait;
struct CityCondition;
struct FoodProductionItems;

// What the build makes: the improvement, the route, or the build itself
const wchar* getBuildResultDescription(const CvBuildInfo& kBuild);
// A name that links to its Civilopedia page
CvWString getLinkText(const wchar* szName);
// The conditions of an item of ConditionalFreeTraits as text (see CvGameTextMgrTrait.cpp)
CvWString getConditionalFreeTraitConditions(const ConditionalFreeTrait& kCondition, bool bShowRecord, PlayerTypes eActivePlayer, int iSkipCivic);
// The conditions of a CityCondition as a list: "Capital, Coastal Cities" (added by Trait Workshop)
CvWString getCityConditionNames(const CityCondition& kCondition);
// A CityCondition as the end of a line: " in Capital" (added by Trait Workshop; see CvGameTextMgrTrait.cpp)
CvWString getCityConditionText(const CityCondition& kCondition);
// A value in 1/100 with its sign: "+1" or "+0.50" (added by Trait Workshop)
CvWString formatHundredths(int iValue);
// ExtraTrainedUnits (added by Trait Workshop; see CvExtraTrainedUnits.cpp): the lines of a trait or a building, and the line of a unit
// that the city would train
void appendExtraTrainedUnitsHelp(CvWStringBuffer& szBuffer, const CvExtraTrainedUnitList& kList, const wchar* pcNewline);
void appendNextExtraTrainedUnits(CvWStringBuffer& szBuffer, const CvCity* pCity, UnitTypes eUnit);
// iTradeRouteCultureToCapitalPercent of the traits (added by Trait Workshop; see CvGameTextMgrTags.cpp): the line of the help of a
// trade route of the city, and that of the culture of the capital
void appendTradeRouteCultureToCapital(CvWStringBuffer& szBuffer, const CvCity* pCity, const CvCity* pOtherCity);
void appendTradeRouteCultureIncome(CvWStringBuffer& szBuffer, const CvCity* pCity);
// IncomingTradeRoutes/bPreferred of the traits (added by Trait Workshop): why the city chose that other city for a trade route
void appendPreferredTradeRoute(CvWStringBuffer& szBuffer, const CvCity* pCity, const CvCity* pOtherCity);
// The line of FoodProduction of a trait or a civic: "Surplus food also goes into World Wonders" (added by Trait Workshop); empty without it
CvWString getFoodProductionText(const FoodProductionItems& kItems);

// FontSymbolOf of the religions and the corporations (added by Trait Workshop; see CvGameTextMgrTags.cpp): the religion or the
// corporation whose symbols an item uses, or NO_RELIGION / NO_CORPORATION if it has symbols of its own in the font
ReligionTypes getFontSymbolReligion(ReligionTypes eReligion);
CorporationTypes getFontSymbolCorporation(CorporationTypes eCorporation);
// Gives the items that use the symbols of another item the same characters (called by CvGameTextMgr::assignFontIds)
void assignAliasedFontIds();

// The start bias of a civilization or a trait as a list: "Coast +200%, Desert +40% per tile" (added by Trait Workshop)
template <class T>
CvWString getStartBiasText(const T& kInfo)
{
	CvWString szList;
	int iI;

	if (kInfo.getStartBiasCoastal() != 0)
	{
		szList += gDLL->getText("TXT_KEY_START_BIAS_COASTAL", kInfo.getStartBiasCoastal());
	}
	if (kInfo.getStartBiasRiver() != 0)
	{
		szList += (szList.empty() ? L"" : L", ");
		szList += gDLL->getText("TXT_KEY_START_BIAS_RIVER", kInfo.getStartBiasRiver());
	}
	if (kInfo.getStartBiasLake() != 0)
	{
		szList += (szList.empty() ? L"" : L", ");
		szList += gDLL->getText("TXT_KEY_START_BIAS_LAKE", kInfo.getStartBiasLake());
	}
	for (iI = 0; iI < kInfo.getNumStartBiasLatitudes(); iI++)
	{
		szList += (szList.empty() ? L"" : L", ");
		szList += CvGameTextMgr::GetInstance().getStartBiasLatitudeText(kInfo.getStartBiasLatitudeMin(iI), kInfo.getStartBiasLatitudeMax(iI), kInfo.getStartBiasLatitudePercent(iI));
	}
	for (iI = 0; iI < GC.getNumTerrainInfos(); iI++)
	{
		if (kInfo.getStartBiasTerrain(iI) != 0)
		{
			szList += (szList.empty() ? L"" : L", ");
			szList += gDLL->getText("TXT_KEY_START_BIAS_PLOT", GC.getTerrainInfo((TerrainTypes)iI).getTextKeyWide(), kInfo.getStartBiasTerrain(iI));
		}
	}
	for (iI = 0; iI < GC.getNumFeatureInfos(); iI++)
	{
		if (kInfo.getStartBiasFeature(iI) != 0)
		{
			szList += (szList.empty() ? L"" : L", ");
			szList += gDLL->getText("TXT_KEY_START_BIAS_PLOT", GC.getFeatureInfo((FeatureTypes)iI).getTextKeyWide(), kInfo.getStartBiasFeature(iI));
		}
	}
	for (iI = 0; iI < GC.getNumBonusInfos(); iI++)
	{
		if (kInfo.getStartBiasBonus(iI) != 0)
		{
			szList += (szList.empty() ? L"" : L", ");
			szList += gDLL->getText("TXT_KEY_START_BIAS_PLOT", GC.getBonusInfo((BonusTypes)iI).getTextKeyWide(), kInfo.getStartBiasBonus(iI));
		}
	}

	return szList;
}

// Parts of the functions of CvGameTextMgr.cpp moved to CvGameTextMgrTags.cpp and CvAqueduct.cpp
bool isBuildForActivePlayer(BuildTypes eBuild);
bool isTraitOfLeaderCivilizations(LeaderHeadTypes eLeader, int iTrait);
void appendPromotionCombatLines(CvWStringBuffer& szString, const CvUnit* pUnit);
void appendTunnelHelp(CvWStringBuffer& szString, const CvPlot* pPlot);
void appendTechDisableTraits(CvWStringBuffer& szBuffer, TechTypes eTech, bool bCivilopediaText, bool bPlayerContext);
void appendExcommunicationAttitude(CvWStringBuffer& szBuffer, PlayerTypes ePlayer, PlayerTypes eTargetPlayer);
int appendCommerceModifiers(CvWStringBuffer& szBuffer, const CvCity& city, CommerceTypes eCommerceType);
int appendSpecialistYieldModifiers(CvWStringBuffer& szBuffer, const CvCity& city, YieldTypes eYieldType);
int appendReligionGreatPeopleModifiers(CvWStringBuffer& szBuffer, const CvCity& city, CvTraitInfo& trait);
void updateAqueductUnderMouse(CvPlot* pMouseOverPlot);

#endif
