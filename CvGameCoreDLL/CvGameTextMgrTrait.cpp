//---------------------------------------------------------------------------------------
//
//  FILE:    CvGameTextMgrTrait.cpp
//
//  PURPOSE: The help text of the traits added by Trait Workshop (the parts of CvGameTextMgr::parseTraits),
//           moved out of CvGameTextMgr.cpp because of its size. The helpers shared with CvGameTextMgr.cpp
//           are declared in CvGameTextMgrUtils.h
//
//---------------------------------------------------------------------------------------

#include "CvGameCoreDLL.h"
#include "CvGameTextMgr.h"
#include "CvGameCoreUtils.h"
#include "CvDLLUtilityIFaceBase.h"
#include "CvDLLInterfaceIFaceBase.h"
#include "CvDLLSymbolIFaceBase.h"
#include "CvInfos.h"
#include "CvXMLLoadUtility.h"
#include "CvCity.h"
#include "CvPlayerAI.h"
#include "CvTeamAI.h"
#include "CvGameAI.h"
#include "CvSelectionGroup.h"
#include "CvMap.h"
#include "CvArea.h"
#include "CvPlot.h"
#include "CvPopupInfo.h"
#include "FProfiler.h"
#include "CyArgsList.h"
#include "CvDLLPythonIFaceBase.h"
#include "CvGameTextMgrUtils.h"

// 1/10 % as text: 5 -> "0.5", 200 -> "20" (added by Trait Workshop)
static CvWString getPerMilleText(int iValue)
{
	return ((iValue % 10) == 0) ? CvWString::format(L"%d", iValue / 10) : CvWString::format(L"%d.%d", iValue / 10, iValue % 10);
}

// Joins the conditions of ConditionalFreeTraits (added by Trait Workshop)
static void appendConditionText(CvWString& szConditions, const CvWString& szCondition)
{
	if (!szConditions.empty())
	{
		szConditions += gDLL->getText("TXT_KEY_CONDITION_SEPARATOR");
	}
	szConditions += szCondition;
}

// One line of the help of a trait, with the newline and the indent of the trait (added by Trait Workshop)
static void appendTraitLine(CvWStringBuffer& szHelpString, const CvWString& szLine)
{
	szHelpString.append(NEWLINE L"  ");
	szHelpString.append(szLine);
}

// One line of the help of a trait with szKey and iValue, when iValue is not 0 (added by Trait Workshop)
static void appendTraitValueLine(CvWStringBuffer& szHelpString, const char* szKey, int iValue)
{
	if (iValue != 0)
	{
		appendTraitLine(szHelpString, gDLL->getText(szKey, iValue));
	}
}

// "A, B, C" with the civilizations of a CivilizationTypes list (added by Trait Workshop)
static CvWString getCivListText(const std::vector<int>& aiCivs)
{
	CvWString szList;
	int iI;

	for (iI = 0; iI < (int)aiCivs.size(); iI++)
	{
		if (!szList.empty())
		{
			szList += L", ";
		}
		szList += getLinkText(GC.getCivilizationInfo((CivilizationTypes)aiCivs[iI]).getShortDescription());
	}

	return szList;
}

// FoundingVassal and FoundingOverlord (added by Trait Workshop): "Rome", "one of A, B (at random)" or "a civilization", with
// "led by Caesar" when the leader is set
static CvWString getFoundingCivText(int iCiv, const std::vector<int>& aiCivs, int iLeader)
{
	CvWString szCiv;

	if (iCiv != NO_CIVILIZATION)
	{
		szCiv = getLinkText(GC.getCivilizationInfo((CivilizationTypes)iCiv).getShortDescription());
	}
	else if (!aiCivs.empty())
	{
		// CivilizationTypes: "one of A, B, C (at random)"
		szCiv = gDLL->getText("TXT_KEY_TRAIT_FOUNDING_VASSAL_ONE_OF", getCivListText(aiCivs).GetCString());
	}
	else
	{
		szCiv = gDLL->getText("TXT_KEY_TRAIT_FOUNDING_VASSAL_ANY_CIV");
	}

	if (iLeader != NO_LEADER)
	{
		CvWString szLeader = getLinkText(GC.getLeaderHeadInfo((LeaderHeadTypes)iLeader).getDescription());
		szCiv = gDLL->getText("TXT_KEY_TRAIT_FOUNDING_VASSAL_LED_BY", szCiv.GetCString(), szLeader.GetCString());
	}

	return szCiv;
}

// FoundingVassal and FoundingOverlord (added by Trait Workshop): the difficulty of the AI modifiers of the new AI, when set
static void appendFoundingHandicapLine(CvWStringBuffer& szHelpString, int iHandicap)
{
	if (iHandicap != NO_HANDICAP)
	{
		CvWString szHandicapLine = L"  ";
		szHandicapLine += gDLL->getText("TXT_KEY_TRAIT_FOUNDING_VASSAL_HANDICAP", GC.getHandicapInfo((HandicapTypes)iHandicap).getTextKeyWide());
		appendTraitLine(szHelpString, szHandicapLine);
	}
}

// One line of the help of a trait with szKey, when bFlag is set (added by Trait Workshop)
static void appendTraitFlagLine(CvWStringBuffer& szHelpString, const char* szKey, bool bFlag)
{
	if (bFlag)
	{
		appendTraitLine(szHelpString, gDLL->getText(szKey));
	}
}

// SplitEmpire (added by Trait Workshop): the cities that can be granted independence, then the limits
static void appendSplitEmpireLines(CvWStringBuffer& szHelpString, const CvTraitInfo& kTrait)
{
	if (!kTrait.isSplitEmpire())
	{
		return;
	}

	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_SPLIT_SAME_AREA", kTrait.isSplitSameArea());
	if (kTrait.isSplitSameArea() && kTrait.getSplitRange() > 0)
	{
		appendTraitLine(szHelpString, CvWString(L"  ") + gDLL->getText("TXT_KEY_TRAIT_SPLIT_RANGE", kTrait.getSplitRange()));
	}
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_SPLIT_COLONY_AREA", kTrait.isSplitColonyArea());
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_SPLIT_MIN_CITIES", kTrait.getSplitMinCities());
	if (kTrait.getSplitMaxColonies() >= 0)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_SPLIT_MAX_COLONIES", kTrait.getSplitMaxColonies()));
	}
	if (kTrait.getNumSplitCivilizations() > 0)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_SPLIT_CIVILIZATIONS", getCivListText(kTrait.getSplitCivilizationsVector()).GetCString()));
	}
}

// TransitTrade (added by Trait Workshop): the gold of the trade routes and the resources, each with its limit
static void appendTransitTradeLines(CvWStringBuffer& szHelpString, const CvTraitInfo& kTrait)
{
	if (!kTrait.isTransitTrade())
	{
		return;
	}

	if (kTrait.getTransitTradeRoutePercent() > 0)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_TRANSIT_TRADE_GOLD", kTrait.getTransitTradeRoutePercent()));
		if (kTrait.getTransitTradeMaxGold() >= 0)
		{
			appendTraitLine(szHelpString, CvWString(L"  ") + gDLL->getText("TXT_KEY_TRAIT_TRANSIT_TRADE_MAX_GOLD", kTrait.getTransitTradeMaxGold()));
		}
	}

	if (kTrait.isTransitTradeSupplyBonuses())
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_TRANSIT_TRADE_BONUSES"));
		if (kTrait.getTransitTradeMaxBonuses() >= 0)
		{
			appendTraitLine(szHelpString, CvWString(L"  ") + gDLL->getText("TXT_KEY_TRAIT_TRANSIT_TRADE_MAX_BONUSES", kTrait.getTransitTradeMaxBonuses()));
		}
	}
}

// IncomingTradeRoutes (added by Trait Workshop): which cities the others choose first, and the gold of their trade routes to ours with its limit
static void appendIncomingTradeRoutesLines(CvWStringBuffer& szHelpString, const CvTraitInfo& kTrait)
{
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_INCOMING_TRADE_ROUTES_PREFERRED", kTrait.isIncomingTradeRoutesPreferred());

	if (kTrait.getIncomingTradeRoutePercent() > 0)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_INCOMING_TRADE_ROUTES_GOLD", kTrait.getIncomingTradeRoutePercent()));
		if (kTrait.getIncomingTradeMaxGold() >= 0)
		{
			appendTraitLine(szHelpString, CvWString(L"  ") + gDLL->getText("TXT_KEY_TRAIT_TRANSIT_TRADE_MAX_GOLD", kTrait.getIncomingTradeMaxGold()));
		}
	}
}

// TechShare (added by Trait Workshop): the text of the Internet, or the attitude the leaders need, then the limit per turn
static void appendTechShareLines(CvWStringBuffer& szHelpString, const CvTraitInfo& kTrait)
{
	if (kTrait.getTechShare() <= 0)
	{
		return;
	}

	if (kTrait.getTechShareAttitude() != NO_ATTITUDE)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_TECH_SHARE_ATTITUDE", kTrait.getTechShare(), GC.getAttitudeInfo((AttitudeTypes)kTrait.getTechShareAttitude()).getTextKeyWide()));
	}
	else
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_PROJECT_TECH_SHARE", kTrait.getTechShare()));
	}

	if (kTrait.getTechShareMaxPerTurn() > 0)
	{
		appendTraitLine(szHelpString, CvWString(L"  ") + gDLL->getText("TXT_KEY_TRAIT_TECH_SHARE_LIMIT", kTrait.getTechShareMaxPerTurn()));
	}
}

// VassalLoyalty (added by Trait Workshop): for all the vassals or for the colonies of the player
static void appendVassalLoyaltyLines(CvWStringBuffer& szHelpString, const CvTraitInfo& kTrait)
{
	bool bAll = kTrait.isVassalLoyaltyAll();

	appendTraitFlagLine(szHelpString, bAll ? "TXT_KEY_TRAIT_VASSAL_NO_INDEPENDENCE" : "TXT_KEY_TRAIT_COLONY_NO_INDEPENDENCE", kTrait.isVassalNoIndependence());
	appendTraitValueLine(szHelpString, bAll ? "TXT_KEY_TRAIT_VASSAL_ATTITUDE" : "TXT_KEY_TRAIT_COLONY_ATTITUDE", kTrait.getVassalLoyaltyAttitude());
}

// MultipleMasters (added by Trait Workshop): the masters at the same time, then what each of them gives
static void appendMultipleMastersLines(CvWStringBuffer& szHelpString, const CvTraitInfo& kTrait)
{
	CvWString szIndent = L"  ";

	if (!kTrait.isMultipleMasters())
	{
		return;
	}

	appendTraitLine(szHelpString, (kTrait.getMaxMasters() < 0) ? gDLL->getText("TXT_KEY_TRAIT_MASTERS_ANY") : gDLL->getText("TXT_KEY_TRAIT_MASTERS_LIMIT", kTrait.getMaxMasters()));
	appendTraitLine(szHelpString, szIndent + gDLL->getText("TXT_KEY_TRAIT_MASTERS_NEUTRAL"));
	if (kTrait.getMastersTech() != NO_TECH)
	{
		appendTraitLine(szHelpString, szIndent + gDLL->getText("TXT_KEY_TRAIT_MASTERS_TECH", getLinkText(GC.getTechInfo((TechTypes)kTrait.getMastersTech()).getDescription()).GetCString()));
	}
	if (kTrait.isNoMasterUnhappiness())
	{
		appendTraitLine(szHelpString, szIndent + gDLL->getText("TXT_KEY_TRAIT_MASTERS_NO_UNHAPPINESS"));
	}
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_MASTERS_HAPPINESS", kTrait.getMasterHappiness());
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_MASTERS_HEALTH", kTrait.getMasterHealth());
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_MASTERS_TRADE", kTrait.getMasterTradePercent());
	if (kTrait.getMaxBonusMasters() >= 0)
	{
		appendTraitLine(szHelpString, szIndent + gDLL->getText("TXT_KEY_TRAIT_MASTERS_MAX_BONUS", kTrait.getMaxBonusMasters()));
	}
}

// ", +2[symbol]" in a list, when the value is not 0 (added by Trait Workshop)
static void appendSymbolValue(CvWString& szList, int iValue, int iSymbol)
{
	if (iValue != 0)
	{
		szList += (szList.empty() ? L"" : L", ") + CvWString::format(L"%+d%c", iValue, iSymbol);
	}
}

// CapitalBuildingEffects (added by Trait Workshop): "Each Castle in another city gives the capital: +1 free specialist, ..."
static void appendCapitalBuildingLines(CvWStringBuffer& szHelpString, const CvTraitInfo& kTrait)
{
	int iI, iJ;

	for (iI = 0; iI < kTrait.getNumCapitalBuildingEffects(); iI++)
	{
		const CapitalBuildingEffect& kEffect = kTrait.getCapitalBuildingEffect(iI);
		CvWString szBuilding = getLinkText(GC.getBuildingClassInfo((BuildingClassTypes)kEffect.iBuildingClass).getDescription());
		CvWString szEffects;

		if (kEffect.iFreeSpecialist != 0)
		{
			szEffects = gDLL->getText("TXT_KEY_TRAIT_CAPITAL_BUILDING_SPECIALIST", kEffect.iFreeSpecialist);
		}
		appendSymbolValue(szEffects, kEffect.iHappiness, gDLL->getSymbolID(HAPPY_CHAR));
		appendSymbolValue(szEffects, kEffect.iHealth, gDLL->getSymbolID(HEALTHY_CHAR));
		for (iJ = 0; iJ < NUM_YIELD_TYPES; iJ++)
		{
			appendSymbolValue(szEffects, kEffect.getYieldChange(iJ), GC.getYieldInfo((YieldTypes)iJ).getChar());
		}
		for (iJ = 0; iJ < NUM_COMMERCE_TYPES; iJ++)
		{
			appendSymbolValue(szEffects, kEffect.getCommerceChange(iJ), GC.getCommerceInfo((CommerceTypes)iJ).getChar());
		}

		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_CAPITAL_BUILDING", szBuilding.GetCString(), szEffects.GetCString()));
	}
}

// Submission (added by Trait Workshop): the capitulation of the AI
static void appendSubmissionLines(CvWStringBuffer& szHelpString, const CvTraitInfo& kTrait)
{
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_SUBMISSION_BEFORE_WAR", kTrait.isSubmissionBeforeWar());
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_SUBMISSION_POWER", kTrait.getSubmissionPowerModifier());
}

// WonderReplica (added by Trait Workshop): the wonders that can be built once more, then their cost
static void appendWonderReplicaLines(CvWStringBuffer& szHelpString, const CvTraitInfo& kTrait)
{
	if (kTrait.isWonderReplica())
	{
		appendTraitLine(szHelpString, gDLL->getText(kTrait.isWonderReplicaDefeatedOnly() ? "TXT_KEY_TRAIT_WONDER_REPLICA_DEFEATED" : "TXT_KEY_TRAIT_WONDER_REPLICA"));
		if (kTrait.getWonderReplicaCostModifier() != 0)
		{
			appendTraitLine(szHelpString, CvWString(L"  ") + gDLL->getText("TXT_KEY_TRAIT_WONDER_REPLICA_COST", kTrait.getWonderReplicaCostModifier()));
		}
	}
}

// A name that links to its Civilopedia page (added by Trait Workshop)
CvWString getLinkText(const wchar* szName)
{
	return CvWString::format(L"<link=literal>%s</link>", szName);
}

// The unit of a unit class that a trait gives (SeaStart, CityFoundedUnits), for its help (added by Trait Workshop): the unit of
// eCivilization. Without a civilization (the page of the trait), the unit of the civilizations that have the trait when
// they share it, else the default unit. NO_UNIT: the civilization does not have the class
static UnitTypes getTraitHelpUnit(TraitTypes eTrait, int iUnitClass, CivilizationTypes eCivilization)
{
	UnitTypes eUnit = NO_UNIT;
	UnitTypes eLoopUnit;
	bool bFound = false;
	int iI;

	if (iUnitClass == NO_UNITCLASS)
	{
		return NO_UNIT;
	}

	if (eCivilization != NO_CIVILIZATION)
	{
		return (UnitTypes)GC.getCivilizationInfo(eCivilization).getCivilizationUnits(iUnitClass);
	}

	for (iI = 0; iI < GC.getNumCivilizationInfos(); iI++)
	{
		if (GC.getCivilizationInfo((CivilizationTypes)iI).hasTrait(eTrait))
		{
			eLoopUnit = (UnitTypes)GC.getCivilizationInfo((CivilizationTypes)iI).getCivilizationUnits(iUnitClass);
			if (bFound && eLoopUnit != eUnit)
			{
				return (UnitTypes)GC.getUnitClassInfo((UnitClassTypes)iUnitClass).getDefaultUnitIndex();
			}
			eUnit = eLoopUnit;
			bFound = true;
		}
	}

	return (bFound ? eUnit : (UnitTypes)GC.getUnitClassInfo((UnitClassTypes)iUnitClass).getDefaultUnitIndex());
}

// One entry of TerrainYieldChanges and the like: "+1 food: Forest, Jungle". iLast starts a new line when the value changes
// (added by Trait Workshop)
static void appendTraitPlotYieldChange(CvWStringBuffer& szHelpString, int iChange, int iYield, const wchar* szName, int& iLast, const char* szKey = "TXT_KEY_CIVIC_IMPROVEMENT_YIELD_CHANGE")
{
	if (iChange != 0)
	{
		CvWString szStart;
		szStart.Format(L"%s  %s", NEWLINE, gDLL->getText(szKey, iChange, GC.getYieldInfo((YieldTypes)iYield).getChar()).c_str());
		setListHelp(szHelpString, szStart.GetCString(), getLinkText(szName).GetCString(), L", ", (iChange != iLast));
		iLast = iChange;
	}
}

// setProductionHelp: the line of iNonMilitaryProductionModifier of the traits (added by Trait Workshop). Returns the %
int CvGameTextMgr::setNonMilitaryProductionHelp(CvWStringBuffer& szBuffer, const CvCity& city, UnitTypes eUnit)
{
	int iModifier = 0;

	if (!GC.getUnitInfo(eUnit).isMilitaryProduction())
	{
		iModifier = GET_PLAYER(city.getOwnerINLINE()).getNonMilitaryProductionModifier();
		if (iModifier != 0)
		{
			szBuffer.append(gDLL->getText("TXT_KEY_MISC_HELP_PROD_NON_MILITARY", iModifier));
			szBuffer.append(NEWLINE);
		}
	}

	return iModifier;
}

// The parts of parseTraits (added by Trait Workshop), in the order of the text.
void CvGameTextMgr::parseTraitCivicEffects(CvWStringBuffer& szHelpString, TraitTypes eTrait)
{
	CvTraitInfo& kTrait = GC.getTraitInfo(eTrait);
	CvWString szTempBuffer;
	CvWString szText;
	int iI;

	// Civic-like modifiers. The civic text keys start with [ICON_BULLET] and no newline,
	// so the newline and the trait indent are added here.
	appendTraitValueLine(szHelpString, "TXT_KEY_CIVIC_FREE_XP", kTrait.getFreeExperience());
	appendTraitValueLine(szHelpString, "TXT_KEY_CIVIC_MILITARY_PRODUCTION", kTrait.getMilitaryProductionModifier());
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_NON_MILITARY_PRODUCTION", kTrait.getNonMilitaryProductionModifier());

	if (kTrait.getImprovementUpgradeRateModifier() != 0)
	{
		bool bFirstImprovement = true;
		for (iI = 0; iI < GC.getNumImprovementInfos(); ++iI)
		{
			if (GC.getImprovementInfo((ImprovementTypes)iI).getImprovementUpgrade() != NO_IMPROVEMENT)
			{
				szTempBuffer.Format(L"%s  %s", NEWLINE, gDLL->getText("TXT_KEY_CIVIC_IMPROVEMENT_UPGRADE", kTrait.getImprovementUpgradeRateModifier()).c_str());
				szText = getLinkText(GC.getImprovementInfo((ImprovementTypes)iI).getDescription());
				setListHelp(szHelpString, szTempBuffer.GetCString(), szText.GetCString(), L", ", bFirstImprovement);
				bFirstImprovement = false;
			}
		}
	}

	if (kTrait.getDistanceMaintenanceModifier() != 0)
	{
		if (kTrait.getDistanceMaintenanceModifier() <= -100)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_CIVIC_DISTANCE_MAINT"));
		}
		else
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_CIVIC_DISTANCE_MAINT_MOD", kTrait.getDistanceMaintenanceModifier()));
		}
	}

	if (kTrait.getNumCitiesMaintenanceModifier() != 0)
	{
		if (kTrait.getNumCitiesMaintenanceModifier() <= -100)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_CIVIC_NO_MAINT_NUM_CITIES"));
		}
		else
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_CIVIC_NO_MAINT_NUM_CITIES_MOD", kTrait.getNumCitiesMaintenanceModifier()));
		}
	}

	if (kTrait.getWarWearinessModifier() != 0)
	{
		if (kTrait.getWarWearinessModifier() <= -100)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_CIVIC_NO_WAR_WEARINESS"));
		}
		else
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_CIVIC_EXTRA_WAR_WEARINESS", kTrait.getWarWearinessModifier()));
		}
	}

	appendTraitValueLine(szHelpString, "TXT_KEY_CIVIC_FREE_SPECIALISTS", kTrait.getFreeSpecialist());
	appendTraitValueLine(szHelpString, "TXT_KEY_CIVIC_TRADE_ROUTES", kTrait.getTradeRoutes());
	appendTraitValueLine(szHelpString, "TXT_KEY_CIVIC_EXPERIENCE_IN_BORDERS", kTrait.getExpInBorderModifier());

	if (kTrait.getCityRadiusChange() != 0)
	{
		if (kTrait.getCityRadiusCultureLevel() == NO_CULTURELEVEL)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_CITY_RADIUS_CHANGE", kTrait.getCityRadiusChange(), CITY_PLOTS_MAX_RADIUS));
		}
		else
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_CITY_RADIUS_CHANGE_CULTURE", kTrait.getCityRadiusChange(), CITY_PLOTS_MAX_RADIUS, GC.getCultureLevelInfo((CultureLevelTypes)kTrait.getCityRadiusCultureLevel()).getTextKeyWide()));
		}
	}
}

// The conditions of an item of ConditionalFreeTraits as text: "at war, Buddhism is the state religion" (added by Trait Workshop).
// bShowRecord: with the record and the favorite civic of eActivePlayer. iSkipCivic: a PrereqCivic not to name (the help of
// that civic lists the item)
CvWString getConditionalFreeTraitConditions(const ConditionalFreeTrait& kCondition, bool bShowRecord, PlayerTypes eActivePlayer, int iSkipCivic)
{
	CvWString szConditions;
	CvWString szText;

	if (kCondition.bAtWar)
	{
		appendConditionText(szConditions, gDLL->getText("TXT_KEY_CONDITION_AT_WAR"));
	}
	if (kCondition.bAtPeace)
	{
		appendConditionText(szConditions, gDLL->getText("TXT_KEY_CONDITION_AT_PEACE"));
	}
	if (kCondition.bDefensiveWar)
	{
		appendConditionText(szConditions, gDLL->getText("TXT_KEY_CONDITION_DEFENSIVE_WAR"));
	}
	// bOutmatched, bInvaded (added by Trait Workshop)
	if (kCondition.bOutmatched)
	{
		appendConditionText(szConditions, gDLL->getText("TXT_KEY_CONDITION_OUTMATCHED"));
	}
	if (kCondition.bInvaded)
	{
		appendConditionText(szConditions, gDLL->getText("TXT_KEY_CONDITION_INVADED"));
	}
	if (kCondition.iStateReligion != NO_RELIGION)
	{
		szText = getLinkText(GC.getReligionInfo((ReligionTypes)kCondition.iStateReligion).getDescription());
		appendConditionText(szConditions, gDLL->getText("TXT_KEY_CONDITION_STATE_RELIGION", szText.GetCString()));
	}
	if (kCondition.bNoStateReligion)
	{
		appendConditionText(szConditions, gDLL->getText("TXT_KEY_CONDITION_NO_STATE_RELIGION"));
	}
	if (kCondition.iEraMin != NO_ERA && kCondition.iEraMin == kCondition.iEraMax)
	{
		appendConditionText(szConditions, GC.getEraInfo((EraTypes)kCondition.iEraMin).getDescription());
	}
	else if (kCondition.iEraMin != NO_ERA && kCondition.iEraMax != NO_ERA)
	{
		appendConditionText(szConditions, gDLL->getText("TXT_KEY_CONDITION_ERA_RANGE", GC.getEraInfo((EraTypes)kCondition.iEraMin).getTextKeyWide(), GC.getEraInfo((EraTypes)kCondition.iEraMax).getTextKeyWide()));
	}
	else if (kCondition.iEraMin != NO_ERA)
	{
		appendConditionText(szConditions, gDLL->getText("TXT_KEY_CONDITION_ERA_MIN", GC.getEraInfo((EraTypes)kCondition.iEraMin).getTextKeyWide()));
	}
	else if (kCondition.iEraMax != NO_ERA)
	{
		appendConditionText(szConditions, gDLL->getText("TXT_KEY_CONDITION_ERA_MAX", GC.getEraInfo((EraTypes)kCondition.iEraMax).getTextKeyWide()));
	}
	if (kCondition.iPrereqCivic != NO_CIVIC && kCondition.iPrereqCivic != iSkipCivic)
	{
		szText = getLinkText(GC.getCivicInfo((CivicTypes)kCondition.iPrereqCivic).getDescription());
		appendConditionText(szConditions, gDLL->getText("TXT_KEY_CONDITION_CIVIC", szText.GetCString()));
	}
	// PrereqTech (added by Trait Workshop)
	if (kCondition.iPrereqTech != NO_TECH)
	{
		szText = getLinkText(GC.getTechInfo((TechTypes)kCondition.iPrereqTech).getDescription());
		appendConditionText(szConditions, gDLL->getText("TXT_KEY_CONDITION_TECH", szText.GetCString()));
	}
	if (kCondition.bFavoriteCivic)
	{
		appendConditionText(szConditions, gDLL->getText("TXT_KEY_CONDITION_FAVORITE_CIVIC"));
		if (bShowRecord && GC.getLeaderHeadInfo(GET_PLAYER(eActivePlayer).getLeaderType()).getFavoriteCivic() != NO_CIVIC)
		{
			szText = getLinkText(GC.getCivicInfo((CivicTypes)GC.getLeaderHeadInfo(GET_PLAYER(eActivePlayer).getLeaderType()).getFavoriteCivic()).getDescription());
			szConditions += gDLL->getText("TXT_KEY_CONDITION_FAVORITE_CIVIC_NOW", szText.GetCString());
		}
	}
	if (kCondition.iMinUnitsKilled > 0)
	{
		appendConditionText(szConditions, gDLL->getText("TXT_KEY_CONDITION_UNITS_KILLED", kCondition.iMinUnitsKilled));
		if (bShowRecord)
		{
			szConditions += gDLL->getText("TXT_KEY_CONDITION_RECORD_NOW", GET_PLAYER(eActivePlayer).getNumUnitsKilled());
		}
	}
	if (kCondition.iMinCitiesConquered > 0)
	{
		appendConditionText(szConditions, gDLL->getText("TXT_KEY_CONDITION_CITIES_CONQUERED", kCondition.iMinCitiesConquered));
		if (bShowRecord)
		{
			szConditions += gDLL->getText("TXT_KEY_CONDITION_RECORD_NOW", GET_PLAYER(eActivePlayer).getNumCitiesConquered());
		}
	}
	// bGoldenAge, bNoGoldenAge, bAnarchy, bNoAnarchy (added by Trait Workshop)
	if (kCondition.bGoldenAge)
	{
		appendConditionText(szConditions, gDLL->getText("TXT_KEY_CONDITION_GOLDEN_AGE"));
	}
	if (kCondition.bNoGoldenAge)
	{
		appendConditionText(szConditions, gDLL->getText("TXT_KEY_CONDITION_NO_GOLDEN_AGE"));
	}
	if (kCondition.bAnarchy)
	{
		appendConditionText(szConditions, gDLL->getText("TXT_KEY_CONDITION_ANARCHY"));
	}
	if (kCondition.bNoAnarchy)
	{
		appendConditionText(szConditions, gDLL->getText("TXT_KEY_CONDITION_NO_ANARCHY"));
	}
	// iMinCities, iMaxCities (added by Trait Workshop)
	if (kCondition.iMinCities > 0 || kCondition.iMaxCities > 0)
	{
		if (kCondition.iMinCities > 0 && kCondition.iMaxCities > 0)
		{
			appendConditionText(szConditions, gDLL->getText("TXT_KEY_CONDITION_CITIES_RANGE", kCondition.iMinCities, kCondition.iMaxCities));
		}
		else if (kCondition.iMinCities > 0)
		{
			appendConditionText(szConditions, gDLL->getText("TXT_KEY_CONDITION_MIN_CITIES", kCondition.iMinCities));
		}
		else
		{
			appendConditionText(szConditions, gDLL->getText("TXT_KEY_CONDITION_MAX_CITIES", kCondition.iMaxCities));
		}
		if (bShowRecord)
		{
			szConditions += gDLL->getText("TXT_KEY_CONDITION_RECORD_NOW", GET_PLAYER(eActivePlayer).getNumCities());
		}
	}
	// PrereqBonus, PrereqBuildingClass (the default building of the class) (added by Trait Workshop)
	if (kCondition.iPrereqBonus != NO_BONUS)
	{
		szText = getLinkText(GC.getBonusInfo((BonusTypes)kCondition.iPrereqBonus).getDescription());
		appendConditionText(szConditions, gDLL->getText("TXT_KEY_CONDITION_BONUS", szText.GetCString()));
	}
	if (kCondition.iPrereqBuildingClass != NO_BUILDINGCLASS)
	{
		BuildingTypes eBuilding = (BuildingTypes)GC.getBuildingClassInfo((BuildingClassTypes)kCondition.iPrereqBuildingClass).getDefaultBuildingIndex();
		if (eBuilding != NO_BUILDING)
		{
			szText = getLinkText(GC.getBuildingInfo(eBuilding).getDescription());
		}
		else
		{
			szText = GC.getBuildingClassInfo((BuildingClassTypes)kCondition.iPrereqBuildingClass).getDescription();
		}
		appendConditionText(szConditions, gDLL->getText("TXT_KEY_CONDITION_BUILDING", szText.GetCString()));
	}
	// bVassal, bHasVassal, iMinScoreRank (added by Trait Workshop)
	if (kCondition.bVassal)
	{
		appendConditionText(szConditions, gDLL->getText("TXT_KEY_CONDITION_VASSAL"));
	}
	if (kCondition.bHasVassal)
	{
		appendConditionText(szConditions, gDLL->getText("TXT_KEY_CONDITION_HAS_VASSAL"));
	}
	if (kCondition.iMinScoreRank > 0)
	{
		appendConditionText(szConditions, gDLL->getText("TXT_KEY_CONDITION_SCORE_RANK", kCondition.iMinScoreRank));
		if (bShowRecord)
		{
			szConditions += gDLL->getText("TXT_KEY_CONDITION_RECORD_NOW", GC.getGameINLINE().getPlayerRank(eActivePlayer) + 1);
		}
	}
	// PrereqAndTraits (added by Trait Workshop)
	if (!kCondition.aiPrereqAndTraits.empty())
	{
		szText = L"";
		for (int iI = 0; iI < (int)kCondition.aiPrereqAndTraits.size(); iI++)
		{
			if (iI > 0)
			{
				szText += gDLL->getText("TXT_KEY_CONDITION_SEPARATOR");
			}
			szText += getLinkText(GC.getTraitInfo((TraitTypes)kCondition.aiPrereqAndTraits[iI]).getDescription());
		}
		appendConditionText(szConditions, gDLL->getText("TXT_KEY_CONDITION_ALL_TRAITS", szText.GetCString()));
		if (bShowRecord)
		{
			szConditions += gDLL->getText("TXT_KEY_CONDITION_RECORD_NOW_OF", GET_PLAYER(eActivePlayer).countPrereqAndTraits(kCondition), (int)kCondition.aiPrereqAndTraits.size());
		}
	}
	// PyCondition: its PyConditionText, or a generic text (added by Trait Workshop)
	if (!kCondition.szPyCondition.empty())
	{
		appendConditionText(szConditions, gDLL->getText(kCondition.szPyConditionText.empty() ? "TXT_KEY_CONDITION_PYTHON" : kCondition.szPyConditionText.GetCString()));
	}

	return szConditions;
}

// Actions (added by Trait Workshop): "When you found a city (Capital): 1 Scout", one line for each Action
void CvGameTextMgr::parseTraitActions(CvWStringBuffer& szHelpString, TraitTypes eTrait)
{
	const CvActionList& kActions = GC.getTraitInfo(eTrait).getActions();
	int iI;

	// As in parseTraitConditionalFreeTraits: the numbers of the player so far only in a game
	PlayerTypes eActivePlayer = GC.getGameINLINE().getActivePlayer();
	bool bShowRecord = (GC.getGameINLINE().isFinalInitialized() && eActivePlayer != NO_PLAYER && GET_PLAYER(eActivePlayer).getLeaderType() != NO_LEADER && GET_PLAYER(eActivePlayer).hasTrait(eTrait));

	for (iI = 0; iI < kActions.getNumActions(); iI++)
	{
		CvWString szText = kActions.getHelpText(iI, bShowRecord);

		if (!szText.empty())
		{
			appendTraitLine(szHelpString, szText);
		}
	}
}

void CvGameTextMgr::parseTraitConditionalFreeTraits(CvWStringBuffer& szHelpString, TraitTypes eTrait)
{
	CvTraitInfo& kTrait = GC.getTraitInfo(eTrait);
	CvWString szText;
	int iI;

	// The record so far and the favorite civic, for a trait of the player who reads this. Only in a game: on the screen that
	// chooses the civilization there is an active player whose leader is NO_LEADER, and hasTrait() cannot take that
	PlayerTypes eActivePlayer = GC.getGameINLINE().getActivePlayer();
	bool bShowRecord = (GC.getGameINLINE().isFinalInitialized() && eActivePlayer != NO_PLAYER && GET_PLAYER(eActivePlayer).getLeaderType() != NO_LEADER && GET_PLAYER(eActivePlayer).hasTrait(eTrait));

	// ConditionalFreeTraits: "Gains Aggressive (at war, Buddhism is the state religion)" (added by Trait Workshop)
	for (iI = 0; iI < kTrait.getNumConditionalFreeTraits(); iI++)
	{
		const ConditionalFreeTrait& kCondition = kTrait.getConditionalFreeTrait(iI);
		CvWString szConditions = getConditionalFreeTraitConditions(kCondition, bShowRecord, eActivePlayer, NO_CIVIC);

		szText = getLinkText(GC.getTraitInfo((TraitTypes)kCondition.iTrait).getDescription());
		if (szConditions.empty())
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_CONDITIONAL_FREE_TRAIT_ALWAYS", szText.GetCString()));
		}
		else
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_CONDITIONAL_FREE_TRAIT", szText.GetCString(), szConditions.GetCString()));
		}
	}
}

// The part of the trait help for the cities and their founding (iMaxCities, new cities, occupation, iMinCityRangeChange, bFoundInForeignTerritory) (added by Trait Workshop)
void CvGameTextMgr::parseTraitCityFoundingEffects(CvWStringBuffer& szHelpString, TraitTypes eTrait)
{
	CvTraitInfo& kTrait = GC.getTraitInfo(eTrait);

	// iMaxCities / iMaxCitiesPercent: "Can found up to 5 cities" on the map size of the game (added by Trait Workshop)
	if (kTrait.getMaxCitiesLimit(GC.getMapINLINE().getWorldSize()) >= 0)
	{
		appendTraitLine(szHelpString, gDLL->getText(((kTrait.getMaxCitiesPercent() != 0) ? "TXT_KEY_TRAIT_MAX_CITIES_MAP" : "TXT_KEY_TRAIT_MAX_CITIES"), kTrait.getMaxCitiesLimit(GC.getMapINLINE().getWorldSize())));
	}

	// bOneCityChallenge: "One-City Challenge (also for the AI)"
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_ONE_CITY_CHALLENGE", kTrait.isOneCityChallenge());

	appendTraitValueLine(szHelpString, "TXT_KEY_NEW_CITY_POPULATION", kTrait.getNewCityPopulation());

	// Regions (added by Trait Workshop)
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_NEW_WORLD_CITY_POPULATION", kTrait.getNewWorldCityPopulation());
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_OVERSEAS_CITY_POPULATION", kTrait.getOverseasCityPopulation());
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_OVERSEAS_MAINTENANCE", kTrait.getOverseasMaintenanceModifier());
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_DISTANT_TRADE_ROUTE", kTrait.getDistantTradeRouteModifier());

	// iTechCostModifier, iAttitudeChange (added by Trait Workshop)
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_TECH_COST", kTrait.getTechCostModifier());
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_ATTITUDE_CHANGE", kTrait.getAttitudeChange());
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_DENOUNCE_ATTITUDE", kTrait.getDenounceAttitudeChange());
	// Liberation (added by Trait Workshop)
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_LIBERATION_GREAT_GENERALS", kTrait.getLiberationGreatGenerals());
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_LIBERATION_ATTITUDE", kTrait.getLiberationAttitudeChange());
	// Excommunication (added by Trait Workshop)
	if (kTrait.getExcommunicationAttitude() != NO_ATTITUDE)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_EXCOMMUNICATION", GC.getAttitudeInfo((AttitudeTypes)kTrait.getExcommunicationAttitude()).getTextKeyWide()));
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_EXCOMMUNICATION_DEMAND"));
	}
	// VoteSources (added by Trait Workshop)
	for (int iVoteSource = 0; iVoteSource < GC.getNumVoteSourceInfos(); iVoteSource++)
	{
		const wchar* szVoteSource = GC.getVoteSourceInfo((VoteSourceTypes)iVoteSource).getTextKeyWide();
		if (kTrait.isAlwaysSecretaryGeneral(iVoteSource))
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_ALWAYS_SECRETARY_GENERAL", szVoteSource));
		}
		if (kTrait.getVoteSourceExtraVotesPercent(iVoteSource) != 0)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_VOTE_SOURCE_EXTRA_VOTES", szVoteSource, kTrait.getVoteSourceExtraVotesPercent(iVoteSource)));
		}
		if (kTrait.getVoteSourceIntervalPercent(iVoteSource) != 0)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_VOTE_SOURCE_INTERVAL", szVoteSource, kTrait.getVoteSourceIntervalPercent(iVoteSource)));
		}
	}

	// iAnarchyGoldenAgePercent (added by Trait Workshop)
	if (kTrait.getAnarchyGoldenAgePercent() > 0)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_ANARCHY_GOLDEN_AGE", kTrait.getAnarchyGoldenAgePercent()));
	}

	// EnemyAttrition/iPercent, EnemyAttrition/iLimit (added by Trait Workshop)
	if (kTrait.getEnemyAttritionInBorders() > 0)
	{
		if (kTrait.getEnemyAttritionLimit() < 100)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_ENEMY_ATTRITION_LIMIT", kTrait.getEnemyAttritionInBorders(), std::max(0, 100 - kTrait.getEnemyAttritionLimit())));
		}
		else
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_ENEMY_ATTRITION", kTrait.getEnemyAttritionInBorders()));
		}
	}

	appendTraitFlagLine(szHelpString, "TXT_KEY_NEW_CITY_STATE_RELIGION", kTrait.isNewCityStateReligion());

	appendTraitValueLine(szHelpString, "TXT_KEY_OCCUPATION_TIME_MODIFIER", kTrait.getOccupationTimeModifier());
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_CONQUEST_CULTURE", kTrait.getConquestCulturePercent());
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_CONQUEST_BUILDING_SURVIVE", kTrait.getConquestBuildingSurviveModifier());

	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_NO_CONQUEST_POPULATION_LOSS", kTrait.isNoConquestPopulationLoss());
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_NO_AUTO_RAZE", kTrait.isNoAutoRaze());

	// bConquestLearnUniqueUnits and bConquestLearnUniqueBuildings (added by Trait Workshop)
	// (bStackUniques: beside the others of their class)
	appendTraitFlagLine(szHelpString, (kTrait.isStackUniques() ? "TXT_KEY_TRAIT_STACK_UNIQUE_UNITS" : "TXT_KEY_TRAIT_CONQUEST_LEARN_UNIQUE_UNITS"), kTrait.isConquestLearnUniqueUnits());
	appendTraitFlagLine(szHelpString, (kTrait.isStackUniques() ? "TXT_KEY_TRAIT_STACK_UNIQUE_BUILDINGS" : "TXT_KEY_TRAIT_CONQUEST_LEARN_UNIQUE_BUILDINGS"), kTrait.isConquestLearnUniqueBuildings());
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_LEARN_FROM_VASSALS", kTrait.isLearnFromVassals());

	// Batch of 2026-11-17 (added by Trait Workshop). iStateReligionHappiness uses the civic text key
	if (kTrait.getStateReligionHappiness() != 0)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_CIVIC_RELIGION_HAPPINESS", abs(kTrait.getStateReligionHappiness()), ((kTrait.getStateReligionHappiness() > 0) ? gDLL->getSymbolID(HAPPY_CHAR) : gDLL->getSymbolID(UNHAPPY_CHAR))));
	}

	if (kTrait.getStateReligionHealth() != 0)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_STATE_RELIGION_HEALTH", abs(kTrait.getStateReligionHealth()), ((kTrait.getStateReligionHealth() > 0) ? gDLL->getSymbolID(HEALTHY_CHAR) : gDLL->getSymbolID(UNHEALTHY_CHAR))));
	}

	// iStateReligionGreatPeopleRateModifier, iStateReligionUnitProductionModifier, iStateReligionBuildingProductionModifier,
	// iStateReligionFreeExperience (added by Trait Workshop): the civic text keys
	if (kTrait.getStateReligionGreatPeopleRateModifier() != 0)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_CIVIC_GREAT_PEOPLE_MOD_STATE_RELIGION", kTrait.getStateReligionGreatPeopleRateModifier(), gDLL->getSymbolID(RELIGION_CHAR)));
	}

	appendTraitValueLine(szHelpString, "TXT_KEY_CIVIC_STATE_REL_TRAIN_BONUS", kTrait.getStateReligionUnitProductionModifier());
	appendTraitValueLine(szHelpString, "TXT_KEY_CIVIC_STATE_REL_BUILDING_BONUS", kTrait.getStateReligionBuildingProductionModifier());
	appendTraitValueLine(szHelpString, "TXT_KEY_CIVIC_STATE_REL_FREE_XP", kTrait.getStateReligionFreeExperience());

	if (kTrait.isAnyGreatPeopleClassRateModifier())
	{
		for (int iUnitClass = 0; iUnitClass < GC.getNumUnitClassInfos(); iUnitClass++)
		{
			if (kTrait.getGreatPeopleClassRateModifier(iUnitClass) != 0)
			{
				appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_GREAT_PEOPLE_CLASS_RATE", kTrait.getGreatPeopleClassRateModifier(iUnitClass), GC.getUnitClassInfo((UnitClassTypes)iUnitClass).getTextKeyWide()));
			}
		}
	}

	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_ENEMY_MOVE_COST_IN_BORDERS", kTrait.getEnemyMoveCostInBorders());

	// Borders/Wall (added by Trait Workshop)
	if (kTrait.isBorderWall())
	{
		appendTraitLine(szHelpString, (kTrait.getBorderWallGateEdges() > 0) ? gDLL->getText("TXT_KEY_TRAIT_BORDER_WALL", kTrait.getBorderWallGateEdges()) : gDLL->getText("TXT_KEY_TRAIT_BORDER_WALL_NO_GATE"));
	}

	// Borders/Occupation (added by Trait Workshop)
	if (kTrait.isOccupation())
	{
		CvWString szReturn;

		if (kTrait.getOccupationKeepTurns() > 0)
		{
			szReturn = gDLL->getText("TXT_KEY_TRAIT_OCCUPATION_KEEP_TURNS", kTrait.getOccupationKeepTurns());
		}
		else
		{
			szReturn = gDLL->getText((kTrait.getOccupationKeepTurns() == 0) ? "TXT_KEY_TRAIT_OCCUPATION_NO_KEEP" : "TXT_KEY_TRAIT_OCCUPATION_KEEP");
		}

		if (kTrait.getOccupationUnheldTurns() > 0)
		{
			szReturn += gDLL->getText("TXT_KEY_TRAIT_OCCUPATION_UNHELD", kTrait.getOccupationUnheldTurns());
		}
		if (kTrait.isOccupationRetakeOnEnter())
		{
			szReturn += gDLL->getText("TXT_KEY_TRAIT_OCCUPATION_RETAKE");
		}

		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_OCCUPATION") + szReturn);
	}

	// Borders/Follow (added by Trait Workshop)
	if (kTrait.isFollowBorders())
	{
		CvWString szNames;
		int iK;

		for (iK = 0; iK < GC.getNumFeatureInfos(); ++iK)
		{
			if (kTrait.isFollowedBorderFeature(iK))
			{
				szNames += (szNames.empty() ? L"" : L", ") + getLinkText(GC.getFeatureInfo((FeatureTypes)iK).getDescription());
			}
		}

		for (iK = 0; iK < GC.getNumRouteInfos(); ++iK)
		{
			if (kTrait.isFollowedBorderRoute(iK))
			{
				szNames += (szNames.empty() ? L"" : L", ") + CvWString(GC.getRouteInfo((RouteTypes)iK).getDescription());
			}
		}

		if (kTrait.getFollowBorderRange() > 0)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_FOLLOW_BORDERS_RANGE", szNames.GetCString(), kTrait.getFollowBorderRange()));
		}
		else
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_FOLLOW_BORDERS", szNames.GetCString()));
		}
	}

	if (kTrait.getKnownTechCostModifier() != 0)
	{
		if (kTrait.getKnownTechCostLimit() != 0)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_KNOWN_TECH_COST_LIMIT", kTrait.getKnownTechCostModifier(), kTrait.getKnownTechCostLimit()));
		}
		else
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_KNOWN_TECH_COST", kTrait.getKnownTechCostModifier()));
		}
	}
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_UNKNOWN_TECH_COST", kTrait.getKnownTechCostUnknownModifier());
	appendTechShareLines(szHelpString, kTrait);	// TechShare (added by Trait Workshop)
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_IGNORE_TECH_PREREQS", kTrait.getIgnoreTechPrereqEras());

	// IgnoreTechPrereqs/Techs (added by Trait Workshop)
	if (!kTrait.getIgnoreTechPrereqTechs().empty())
	{
		CvWString szTechs;
		for (int iListed = 0; iListed < (int)kTrait.getIgnoreTechPrereqTechs().size(); iListed++)
		{
			if (iListed > 0)
			{
				szTechs += L", ";
			}
			szTechs += getLinkText(GC.getTechInfo((TechTypes)kTrait.getIgnoreTechPrereqTechs()[iListed]).getDescription());
		}
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_IGNORE_TECH_PREREQS_TECHS", szTechs.GetCString()));
	}

	// RivalTechCosts (added by Trait Workshop)
	if (kTrait.isAnyRivalTechCostModifier())
	{
		for (int iTech = 0; iTech < GC.getNumTechInfos(); iTech++)
		{
			if (kTrait.getRivalTechCostModifier(iTech) != 0)
			{
				appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_RIVAL_TECH_COST", getLinkText(GC.getTechInfo((TechTypes)iTech).getDescription()).GetCString(), kTrait.getRivalTechCostModifier(iTech)));
			}
		}
	}

	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_CONQUEST_HEAL", kTrait.isConquestHeal());
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_STACK_CITY_DEFENSE", kTrait.isStackCityDefense());

	// iMinCityRangeChange: the range of this trait alone (added by Trait Workshop)
	if (kTrait.getMinCityRangeChange() != 0)
	{
		int iRange = std::max(0, GC.getMIN_CITY_RANGE() + kTrait.getMinCityRangeChange());
		if (iRange == 0)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_MIN_CITY_RANGE_ZERO", GC.getMIN_CITY_RANGE()));
		}
		else
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_MIN_CITY_RANGE", iRange, GC.getMIN_CITY_RANGE()));
		}
	}

	// bFoundInForeignTerritory (added by Trait Workshop)
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_FOUND_IN_FOREIGN_TERRITORY", kTrait.isFoundInForeignTerritory());

	// SeaCities (added by Trait Workshop): the island as "Plains, Hills"
	if (kTrait.isFoundInOcean())
	{
		TerrainTypes eIsland = (TerrainTypes)kTrait.getIslandTerrain();
		if (eIsland == NO_TERRAIN)
		{
			eIsland = (TerrainTypes)GC.getDefineINT("LAND_TERRAIN");
		}
		CvWString szIsland = getLinkText(GC.getTerrainInfo(eIsland).getDescription());
		if (kTrait.isIslandHills())
		{
			szIsland = gDLL->getText("TXT_KEY_TRAIT_SEA_CITIES_HILLS", szIsland.GetCString());
		}
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_SEA_CITIES_OCEAN", szIsland.GetCString()));
	}
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_SEA_CITIES_NO_INLAND", kTrait.isNoInlandCities());
}

// The part of the trait help for spreads and units (iReligionSpreadChange, golden age moves, CityFoundedUnits) (added by Trait Workshop)
void CvGameTextMgr::parseTraitSpreadAndUnitEffects(CvWStringBuffer& szHelpString, TraitTypes eTrait, CivilizationTypes eCivilization)
{
	CvTraitInfo& kTrait = GC.getTraitInfo(eTrait);
	CvWString szTempBuffer;
	CvWString szText;
	int iI;

	// iReligionSpreadChange / iCorporationSpreadChange (added by Trait Workshop)
	if (kTrait.getReligionSpreadChange() >= 100)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_RELIGION_SPREAD_ALWAYS"));
	}
	else if (kTrait.getReligionSpreadChange() != 0)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_RELIGION_SPREAD_CHANGE", kTrait.getReligionSpreadChange()));
	}
	if (kTrait.getCorporationSpreadChange() >= 100)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_CORPORATION_SPREAD_ALWAYS"));
	}
	else if (kTrait.getCorporationSpreadChange() != 0)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_CORPORATION_SPREAD_CHANGE", kTrait.getCorporationSpreadChange()));
	}

	// bNoCorporationCompetition (added by Trait Workshop)
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_NO_CORPORATION_COMPETITION", kTrait.isNoCorporationCompetition());

	// iLandMovesChange / iSeaMovesChange (added by Trait Workshop)
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_LAND_MOVES", kTrait.getLandMovesChange());
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_SEA_MOVES", kTrait.getSeaMovesChange());

	// iGoldenAgeLandMovesChange / iGoldenAgeSeaMovesChange (added by Trait Workshop)
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_GOLDEN_AGE_LAND_MOVES", kTrait.getGoldenAgeLandMovesChange());
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_GOLDEN_AGE_SEA_MOVES", kTrait.getGoldenAgeSeaMovesChange());

	// GoldenAgeUnitClasses (added by Trait Workshop): "Great General can start a golden age"
	if (kTrait.getNumGoldenAgeUnitClasses() > 0)
	{
		szText.clear();
		for (iI = 0; iI < kTrait.getNumGoldenAgeUnitClasses(); iI++)
		{
			if (iI > 0)
			{
				szText += L", ";
			}
			szText += getLinkText(GC.getUnitClassInfo((UnitClassTypes)kTrait.getGoldenAgeUnitClass(iI)).getDescription());
		}
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_GOLDEN_AGE_UNIT_CLASSES", szText.GetCString()));
	}

	// iGoldenAgeUnitsChange (added by Trait Workshop)
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_GOLDEN_AGE_UNITS_CHANGE", kTrait.getGoldenAgeUnitsChange());

	// CityFoundedUnits (added by Trait Workshop): "Founding a city gives 1 Galley in Coastal Cities". No condition: no end. A ship
	// always needs the coast
	for (iI = 0; iI < kTrait.getNumCityFoundedUnits(); iI++)
	{
		UnitTypes eFoundedUnit = getTraitHelpUnit(eTrait, kTrait.getCityFoundedUnitClass(iI), eCivilization);
		if (eFoundedUnit == NO_UNIT)
		{
			continue;
		}
		szText = getLinkText(GC.getUnitInfo(eFoundedUnit).getDescription());
		CityCondition kFoundedUnitCondition = kTrait.getCityFoundedUnitCondition(iI);
		if (GC.getUnitInfo(eFoundedUnit).getDomainType() == DOMAIN_SEA)
		{
			kFoundedUnitCondition.bCoastal = true;
		}
		szTempBuffer.clear();
		if (!kFoundedUnitCondition.isEmpty())
		{
			szTempBuffer = getCityConditionText(kFoundedUnitCondition);
		}
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_CITY_FOUNDED_UNIT", szText.GetCString(), kTrait.getCityFoundedUnitNum(iI), szTempBuffer.GetCString()));
	}

	// CityFoundedTerrains (added by Trait Workshop): "Founding a city turns Tundra into Grassland on it and the plots around it"
	for (iI = 0; iI < kTrait.getNumCityFoundedTerrains(); iI++)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_CITY_FOUNDED_TERRAIN", GC.getTerrainInfo((TerrainTypes)kTrait.getCityFoundedTerrainFrom(iI)).getTextKeyWide(),
			GC.getTerrainInfo((TerrainTypes)kTrait.getCityFoundedTerrainTo(iI)).getTextKeyWide(), kTrait.getCityFoundedTerrainRange()));
	}
}

// The part of the trait help for the territory (start bias, bBarbarianAlly, bInlandCanals, global warming, pillage) (added by Trait Workshop)
void CvGameTextMgr::parseTraitTerritoryEffects(CvWStringBuffer& szHelpString, TraitTypes eTrait, CivilizationTypes eCivilization)
{
	CvTraitInfo& kTrait = GC.getTraitInfo(eTrait);
	CvWString szTempBuffer;
	CvWString szText;
	bool bFirst;
	int iI;

	// LockedImprovements (added by Trait Workshop): "Cannot replace or pillage your own: Workshop"
	bFirst = true;
	for (iI = 0; iI < GC.getNumImprovementInfos(); iI++)
	{
		if (kTrait.isLockedImprovement(iI))
		{
			szTempBuffer.Format(L"%s  %s", NEWLINE, gDLL->getText("TXT_KEY_TRAIT_LOCKED_IMPROVEMENTS").c_str());
			szText = getLinkText(GC.getImprovementInfo((ImprovementTypes)iI).getDescription());
			setListHelp(szHelpString, szTempBuffer.GetCString(), szText.GetCString(), L", ", bFirst);
			bFirst = false;
		}
	}

	// Start bias (added by Trait Workshop)
	CvWString szStartBias = getStartBiasText(kTrait);
	if (!szStartBias.empty())
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_START_BIAS", szStartBias.GetCString()));
	}

	// SeaStart (added by Trait Workshop): "Starts at sea with the starting units on Galleons (...)"
	if (kTrait.isSeaStart())
	{
		UnitTypes eShip = getTraitHelpUnit(eTrait, kTrait.getSeaStartUnitClass(), eCivilization);
		if (eShip != NO_UNIT)
		{
			CvWString szShip = getLinkText(GC.getUnitInfo(eShip).getDescription());
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_SEA_START", szShip.GetCString()));
		}
		else
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_SEA_START_NO_SHIP"));
		}
	}

	// MapWrap (added by Trait Workshop): the edges of the map are connected for everyone in the game
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_MAP_WRAP_X", kTrait.isWrapX());
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_MAP_WRAP_Y", kTrait.isWrapY());
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_MAP_MELT_ICE", kTrait.isMeltIce());
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_MAP_NO_WRAP_X", kTrait.isNoWrapX());
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_MAP_NO_WRAP_Y", kTrait.isNoWrapY());
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_MAP_UNITS_WRAP_X", kTrait.isUnitsWrapX());
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_MAP_UNITS_WRAP_Y", kTrait.isUnitsWrapY());

	// FoundingVassal (added by Trait Workshop): "When founding the first city, Rome led by Caesar joins the game within 5 tiles of
	// it ...", then the difficulty of its AI modifiers
	if (kTrait.isFoundingVassal())
	{
		CvWString szCiv = getFoundingCivText(kTrait.getFoundingVassalCivilization(), kTrait.getFoundingVassalCivilizationsVector(), kTrait.getFoundingVassalLeader());
		appendTraitLine(szHelpString, gDLL->getText(kTrait.isFoundingVassalState() ? "TXT_KEY_TRAIT_FOUNDING_VASSAL_STATE" : "TXT_KEY_TRAIT_FOUNDING_VASSAL", szCiv.GetCString(), std::max(1, kTrait.getFoundingVassalRange())));
		appendFoundingHandicapLine(szHelpString, kTrait.getFoundingVassalHandicap());
		if (kTrait.isFoundingVassalTechCostMember() && !kTrait.isFoundingVassalState())
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_FOUNDING_VASSAL_TECH_COST", GC.getDefineINT("TECH_COST_EXTRA_TEAM_MEMBER_MODIFIER")));
		}
	}

	// FoundingOverlord (added by Trait Workshop): "When founding the first city, ... joins the game far away and you become its
	// vassal", the difficulty, then the war of independence and its golden ages
	if (kTrait.isFoundingOverlord())
	{
		CvWString szCiv = getFoundingCivText(kTrait.getFoundingOverlordCivilization(), kTrait.getFoundingOverlordCivilizationsVector(), kTrait.getFoundingOverlordLeader());
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_FOUNDING_OVERLORD", szCiv.GetCString()));
		appendFoundingHandicapLine(szHelpString, kTrait.getFoundingOverlordHandicap());
		appendTraitLine(szHelpString, CvWString(L"  ") + gDLL->getText("TXT_KEY_TRAIT_INDEPENDENCE_WAR"));
		appendTraitLine(szHelpString, CvWString(L"    ") + gDLL->getText("TXT_KEY_TRAIT_INDEPENDENCE_ELIMINATE", kTrait.getIndependenceEliminateGoldenAgePercent()));
		appendTraitLine(szHelpString, CvWString(L"    ") + gDLL->getText("TXT_KEY_TRAIT_INDEPENDENCE_CITY", kTrait.getIndependenceCityGoldenAgePercent()));
		appendTraitLine(szHelpString, CvWString(L"    ") + gDLL->getText("TXT_KEY_TRAIT_INDEPENDENCE_PEACE", kTrait.getIndependencePeaceGoldenAgePercent()));
	}

	// PersonalUnion (added by Trait Workshop): "When founding the first city, ... joins the game within 10 tiles of it ...", then what
	// a human plays and what the two share
	if (kTrait.isPersonalUnion())
	{
		CvWString szCiv = getFoundingCivText(kTrait.getPersonalUnionCivilization(), std::vector<int>(), kTrait.getPersonalUnionLeader());
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_PERSONAL_UNION", szCiv.GetCString(), std::max(1, kTrait.getPersonalUnionRange())));
		if (kTrait.isPersonalUnionPlayBoth())
		{
			appendTraitLine(szHelpString, CvWString(L"  ") + gDLL->getText("TXT_KEY_TRAIT_PERSONAL_UNION_PLAY_BOTH"));
		}
		if (kTrait.isPersonalUnionShareGold())
		{
			appendTraitLine(szHelpString, CvWString(L"  ") + gDLL->getText("TXT_KEY_TRAIT_PERSONAL_UNION_SHARE_GOLD"));
		}
		if (kTrait.isPersonalUnionShareBonuses())
		{
			appendTraitLine(szHelpString, CvWString(L"  ") + gDLL->getText("TXT_KEY_TRAIT_PERSONAL_UNION_SHARE_BONUSES"));
		}
		appendTraitLine(szHelpString, CvWString(L"  ") + gDLL->getText("TXT_KEY_TRAIT_PERSONAL_UNION_RESEARCH", GC.getDefineINT("TECH_COST_EXTRA_TEAM_MEMBER_MODIFIER")));
	}

	// SplitEmpire and VassalLoyalty (added by Trait Workshop)
	appendSplitEmpireLines(szHelpString, kTrait);
	appendVassalLoyaltyLines(szHelpString, kTrait);
	appendSubmissionLines(szHelpString, kTrait);	// added by Trait Workshop
	appendMultipleMastersLines(szHelpString, kTrait);	// added by Trait Workshop
	appendCapitalBuildingLines(szHelpString, kTrait);	// added by Trait Workshop

	// iTributeDemandTurns (added by Trait Workshop)
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_TRIBUTE_DEMAND_TURNS", kTrait.getTributeDemandTurns());

	// iNonAggressionTurns and ProvokeWar (added by Trait Workshop): the line of ProvokeWar begins with the option of the talk
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_NON_AGGRESSION_TURNS", kTrait.getNonAggressionTurns());
	if (kTrait.isProvokeWar())
	{
		const TCHAR* szOption = kTrait.getProvokeWarOptionText();
		if (NULL == szOption || szOption[0] == '\0')
		{
			szOption = "TXT_KEY_USER_DIPLO_PROVOKE_WAR_DEFAULT";
		}
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_PROVOKE_WAR", gDLL->getText(szOption).GetCString()));
	}

	// HireWar (added by Trait Workshop)
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_HIRE_WAR_IGNORE_ATTITUDE", kTrait.isHireWarIgnoreAttitude());
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_HIRE_WAR_PRICE", kTrait.getHireWarPriceModifier());
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_HIRE_WAR_TOTAL", kTrait.isHireWarTotal());
	if (kTrait.getHireWarMaxCities() != 0)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_HIRE_WAR_CITIES", getHireWarCitiesText(eTrait, kTrait.getHireWarMaxCities()).GetCString()));
		if (kTrait.getHireWarGarrison() > 0)
		{
			appendTraitLine(szHelpString, CvWString(L"  ") + gDLL->getText("TXT_KEY_TRAIT_HIRE_WAR_GARRISON", kTrait.getHireWarGarrison()));
		}
		if (kTrait.getHireWarTurns() > 0)
		{
			appendTraitLine(szHelpString, CvWString(L"  ") + gDLL->getText("TXT_KEY_TRAIT_HIRE_WAR_TURNS", kTrait.getHireWarTurns()));
		}
	}

	// Marriage (added by Trait Workshop)
	if (kTrait.getMarriageTurns() > 0)
	{
		if (kTrait.getMarriageAttitudeThreshold() != NO_ATTITUDE)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_MARRIAGE_ATTITUDE", kTrait.getMarriageTurns(), GC.getAttitudeInfo((AttitudeTypes)kTrait.getMarriageAttitudeThreshold()).getTextKeyWide()));
		}
		else
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_MARRIAGE", kTrait.getMarriageTurns()));
		}
		if (kTrait.getMarriageAttitudeChange() != 0)
		{
			appendTraitLine(szHelpString, CvWString(L"  ") + gDLL->getText("TXT_KEY_TRAIT_MARRIAGE_ATTITUDE_CHANGE", kTrait.getMarriageAttitudeChange()));
		}
		if (kTrait.getMarriageMaxCities() != 0)
		{
			appendTraitLine(szHelpString, CvWString(L"  ") + ((kTrait.getMarriageMaxCities() < 0) ? gDLL->getText("TXT_KEY_TRAIT_MARRIAGE_ALL_CITIES") : gDLL->getText("TXT_KEY_TRAIT_MARRIAGE_CITIES", kTrait.getMarriageMaxCities(), std::max(2, kTrait.getMarriageMinCities()))));
		}
		if (kTrait.isMarriageExtinction())
		{
			appendTraitLine(szHelpString, CvWString(L"  ") + gDLL->getText("TXT_KEY_TRAIT_MARRIAGE_EXTINCTION"));
		}
		if (kTrait.getMarriageGarrison() > 0)
		{
			appendTraitLine(szHelpString, CvWString(L"  ") + gDLL->getText("TXT_KEY_TRAIT_MARRIAGE_GARRISON", kTrait.getMarriageGarrison()));
		}
		appendTraitLine(szHelpString, CvWString(L"  ") + gDLL->getText("TXT_KEY_TRAIT_MARRIAGE_WAR"));
	}

	// PeaceTribute (added by Trait Workshop)
	if (kTrait.getPeaceTributePayments() > 0)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_PEACE_TRIBUTE", kTrait.getPeaceTributePopulation()));
		if (kTrait.getPeaceTributePayments() > 1)
		{
			appendTraitLine(szHelpString, CvWString(L"  ") + gDLL->getText("TXT_KEY_TRAIT_PEACE_TRIBUTE_PAYMENTS", kTrait.getPeaceTributePayments(), kTrait.getPeaceTributeTurns()));
		}
		appendTraitLine(szHelpString, CvWString(L"  ") + gDLL->getText("TXT_KEY_TRAIT_PEACE_TRIBUTE_WAR"));
	}

	// JustWar (added by Trait Workshop)
	if (kTrait.isJustWar())
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_JUST_WAR"));
		if (kTrait.isJustWarDefense())
		{
			appendTraitLine(szHelpString, CvWString(L"  ") + gDLL->getText("TXT_KEY_TRAIT_JUST_WAR_DEFENSE"));
		}
		if (kTrait.isJustWarRecovery())
		{
			appendTraitLine(szHelpString, CvWString(L"  ") + gDLL->getText("TXT_KEY_TRAIT_JUST_WAR_RECOVERY"));
		}
		if (kTrait.isJustWarPunishment())
		{
			appendTraitLine(szHelpString, CvWString(L"  ") + gDLL->getText("TXT_KEY_TRAIT_JUST_WAR_PUNISHMENT"));
		}
		if (kTrait.isJustWarNoWarWeariness())
		{
			appendTraitLine(szHelpString, CvWString(L"  ") + gDLL->getText("TXT_KEY_TRAIT_JUST_WAR_NO_WAR_WEARINESS"));
		}
		if (kTrait.isJustWarNoAttitudePenalty())
		{
			appendTraitLine(szHelpString, CvWString(L"  ") + gDLL->getText("TXT_KEY_TRAIT_JUST_WAR_NO_ATTITUDE_PENALTY"));
		}
	}

	// bBarbarianAlly (added by Trait Workshop)
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_BARBARIAN_ALLY", kTrait.isBarbarianAlly());

	// bBarbarianVision (added by Trait Workshop)
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_BARBARIAN_VISION", kTrait.isBarbarianVision());

	// Barbarian/bPermanentAlliance, bNoAIBonus, bNoCityFlip, bHeal (added by Trait Workshop)
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_BARBARIAN_PERMANENT_ALLIANCE", kTrait.isBarbarianPermanentAlliance());
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_BARBARIAN_NO_AI_BONUS", kTrait.isBarbarianNoAIBonus());
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_BARBARIAN_NO_CITY_FLIP", kTrait.isBarbarianNoCityFlip());
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_BARBARIAN_HEAL", kTrait.isBarbarianHeal());
	// Barbarian/bHandOverCities, bCityView (added by Trait Workshop)
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_BARBARIAN_HAND_OVER_CITIES", kTrait.isBarbarianHandOverCities());
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_BARBARIAN_CITY_VIEW", kTrait.isBarbarianCityView());
	// Barbarian/bUnitsJoin, iGatherRange (added by Trait Workshop)
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_BARBARIAN_UNITS_JOIN", kTrait.isBarbarianUnitsJoin());
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_BARBARIAN_GATHER_RANGE", kTrait.getBarbarianGatherRange());
	// Barbarian/bShareMilitaryTech, bTrade, bUseBonuses (added by Trait Workshop)
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_BARBARIAN_SHARE_MILITARY_TECH", kTrait.isBarbarianShareMilitaryTech());
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_BARBARIAN_TRADE", kTrait.isBarbarianTrade());
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_BARBARIAN_USE_BONUSES", kTrait.isBarbarianUseBonuses());
	// Barbarian/bSpawnInSight (added by Trait Workshop)
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_BARBARIAN_SPAWN_IN_SIGHT", kTrait.isBarbarianSpawnInSight());

	// PassableTerrainsInBorders / PassableFeaturesInBorders and FeatureHealChanges (added by Trait Workshop)
	{
		CvWString szNames;
		int iK;

		for (iK = 0; iK < GC.getNumTerrainInfos(); ++iK)
		{
			if (kTrait.isPassableTerrainInBorders(iK))
			{
				szNames += (szNames.empty() ? L"" : L", ") + getLinkText(GC.getTerrainInfo((TerrainTypes)iK).getDescription());
			}
		}

		for (iK = 0; iK < GC.getNumFeatureInfos(); ++iK)
		{
			if (kTrait.isPassableFeatureInBorders(iK))
			{
				szNames += (szNames.empty() ? L"" : L", ") + getLinkText(GC.getFeatureInfo((FeatureTypes)iK).getDescription());
			}
		}

		if (!szNames.empty())
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_PASSABLE_IN_BORDERS", szNames.GetCString()));
		}

		for (iK = 0; iK < GC.getNumFeatureInfos(); ++iK)
		{
			if (kTrait.getFeatureHealChange(iK) != 0)
			{
				appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_FEATURE_HEAL", kTrait.getFeatureHealChange(iK), getLinkText(GC.getFeatureInfo((FeatureTypes)iK).getDescription()).GetCString()));
			}
		}
	}

	// bInlandCanals (added by Trait Workshop)
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_INLAND_CANALS", kTrait.isInlandCanals());

	// bNoGlobalWarmingInBorders (added by Trait Workshop)
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_NO_GLOBAL_WARMING_IN_BORDERS", kTrait.isNoGlobalWarmingInBorders());

	// bNoPillageInBorders (added by Trait Workshop)
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_NO_PILLAGE_IN_BORDERS", kTrait.isNoPillageInBorders());
}

static bool isTypeInList(const std::vector<int>& aiTypes, int iType);

// CultureVictory, iVictoryLandPercentChange and ExtraCultureLevels (added by Trait Workshop): the amounts of culture in a game, as they
// depend on its speed, else in % of the culture level
static CvWString getCultureAmountText(CultureLevelTypes eLevel, int iPercent)
{
	if (GC.getGameINLINE().isFinalInitialized())
	{
		return CvWString::format(L"%d", GC.getGameINLINE().getCultureThreshold(eLevel) * iPercent / 100);
	}

	return gDLL->getText("TXT_KEY_TRAIT_CULTURE_PERCENT_OF_LEVEL", iPercent, GC.getCultureLevelInfo(eLevel).getTextKeyWide());
}

static void parseTraitCultureVictory(CvWStringBuffer& szHelpString, const CvTraitInfo& kTrait)
{
	CultureLevelTypes eLastLevel = (CultureLevelTypes)(GC.getNumCultureLevelInfos() - 1);
	CvWString szLevels;
	int iI;

	if (kTrait.getCultureVictoryCities() > 0 || kTrait.getCultureVictoryPercent() > 0)
	{
		for (iI = 0; iI < GC.getNumVictoryInfos(); iI++)
		{
			const CvVictoryInfo& kVictory = GC.getVictoryInfo((VictoryTypes)iI);

			if (kVictory.getCityCulture() != NO_CULTURELEVEL && kVictory.getNumCultureCities() > 0)
			{
				int iCities = ((kTrait.getCultureVictoryCities() > 0) ? kTrait.getCultureVictoryCities() : kVictory.getNumCultureCities());
				int iPercent = ((kTrait.getCultureVictoryPercent() > 0) ? kTrait.getCultureVictoryPercent() : 100);

				appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_CULTURE_VICTORY", kVictory.getTextKeyWide(), iCities, getCultureAmountText((CultureLevelTypes)kVictory.getCityCulture(), iPercent).GetCString()));
			}
		}
	}

	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_VICTORY_LAND_PERCENT", kTrait.getVictoryLandPercentChange());

	for (iI = 0; iI < kTrait.getNumExtraCultureLevels(); iI++)
	{
		if (iI > 0)
		{
			szLevels += gDLL->getText("TXT_KEY_CONDITION_SEPARATOR");
		}
		szLevels += gDLL->getText("TXT_KEY_TRAIT_EXTRA_CULTURE_LEVEL", gDLL->getText("TXT_KEY_CULTURE_LEVEL_EXTRA", GC.getCultureLevelInfo(eLastLevel).getTextKeyWide(), iI + 2).GetCString(), getCultureAmountText(eLastLevel, kTrait.getExtraCultureLevelPercent(iI)).GetCString());
	}
	if (!szLevels.empty())
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_EXTRA_CULTURE_LEVELS", szLevels.GetCString()));
	}
}

// The part of the trait help for the economy and the rest (interest, culture range, peace anger, disabled civics, costs, Civ5 abilities) (added by Trait Workshop)
void CvGameTextMgr::parseTraitEconomyEffects(CvWStringBuffer& szHelpString, TraitTypes eTrait)
{
	CvTraitInfo& kTrait = GC.getTraitInfo(eTrait);
	CvWString szTempBuffer;
	CvWString szText;
	int iI;

	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_DEBT", std::max(0, kTrait.getDebtTurns()));	// iDebtTurns (added by Trait Workshop)

	// GoldInterest/iPercent / GoldInterest/iMax: "3% of the treasury as gold every turn (at most 25)" (added by Trait Workshop)
	if (kTrait.getGoldInterestPercent() > 0)
	{
		if (kTrait.getGoldInterestMax() > 0)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_GOLD_INTEREST_MAX", kTrait.getGoldInterestPercent(), kTrait.getGoldInterestMax()));
		}
		else
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_GOLD_INTEREST", kTrait.getGoldInterestPercent()));
		}
	}

	// iCultureRangeChange: "+1 culture range of all cities" (added by Trait Workshop)
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_CULTURE_RANGE_CHANGE", kTrait.getCultureRangeChange());
	parseTraitCultureVictory(szHelpString, kTrait);	// CultureVictory, iVictoryLandPercentChange, ExtraCultureLevels

	// Revolts and flips by culture (added by Trait Workshop)
	if (kTrait.isNoRevoltAndNoCultureFlip())
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_NO_REVOLT_AND_NO_CULTURE_FLIP"));
	}
	else if (kTrait.isNoCultureFlip())
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_NO_CULTURE_FLIP"));
	}

	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_INSTANT_CULTURE_FLIP", kTrait.isInstantCultureFlip());

	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_CULTURE_REVOLT_CHANCE", kTrait.getCultureRevoltChance());

	// PeaceAnger/iPerTurn: "Cities grow angry in peace" (added by Trait Workshop)
	if (kTrait.getPeaceAngerPerTurn() > 0 && kTrait.getPeaceAngerMax() > 0)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_PEACE_ANGER", getPerMilleText(kTrait.getPeaceAngerPerTurn()).GetCString(), getPerMilleText(kTrait.getPeaceAngerMax()).GetCString(), getPerMilleText(kTrait.getPeaceAngerDecayPerTurn()).GetCString()));
	}

	// DisableTraits of the civics: "Cannot adopt: Slavery, Serfdom" (added by Trait Workshop)
	bool bFirstCivic = true;
	for (iI = 0; iI < GC.getNumCivicInfos(); iI++)
	{
		if (isTypeInList(GC.getCivicInfo((CivicTypes)iI).getDisableTraitsVector(), eTrait))
		{
			szTempBuffer.Format(L"%s  %s", NEWLINE, gDLL->getText("TXT_KEY_TRAIT_DISABLED_CIVICS").c_str());
			szText = getLinkText(GC.getCivicInfo((CivicTypes)iI).getDescription());
			setListHelp(szHelpString, szTempBuffer.GetCString(), szText.GetCString(), L", ", bFirstCivic);
			bFirstCivic = false;
		}
	}

	// DisableTraits of the techs: "Techs that do not exist: Pottery" (added by Trait Workshop)
	bool bFirstTech = true;
	for (iI = 0; iI < GC.getNumTechInfos(); iI++)
	{
		if (isTypeInList(GC.getTechInfo((TechTypes)iI).getDisableTraitsVector(), eTrait))
		{
			szTempBuffer.Format(L"%s  %s", NEWLINE, gDLL->getText("TXT_KEY_TRAIT_DISABLED_TECHS").c_str());
			szText = getLinkText(GC.getTechInfo((TechTypes)iI).getDescription());
			setListHelp(szHelpString, szTempBuffer.GetCString(), szText.GetCString(), L", ", bFirstTech);
			bFirstTech = false;
		}
	}

	// NoTechCivics: "Can adopt without the tech: Caste System" (added by Trait Workshop)
	bFirstCivic = true;
	for (iI = 0; iI < GC.getNumCivicInfos(); iI++)
	{
		if (kTrait.isNoTechCivic(iI))
		{
			szTempBuffer.Format(L"%s  %s", NEWLINE, gDLL->getText("TXT_KEY_TRAIT_NO_TECH_CIVICS").c_str());
			szText = getLinkText(GC.getCivicInfo((CivicTypes)iI).getDescription());
			setListHelp(szHelpString, szTempBuffer.GetCString(), szText.GetCString(), L", ", bFirstCivic);
			bFirstCivic = false;
		}
	}

	// NoAnarchyCivics: "Can adopt without anarchy: Emancipation" (added by Trait Workshop)
	bFirstCivic = true;
	for (iI = 0; iI < GC.getNumCivicInfos(); iI++)
	{
		if (kTrait.isNoAnarchyCivic(iI))
		{
			szTempBuffer.Format(L"%s  %s", NEWLINE, gDLL->getText("TXT_KEY_TRAIT_NO_ANARCHY_CIVICS").c_str());
			szText = getLinkText(GC.getCivicInfo((CivicTypes)iI).getDescription());
			setListHelp(szHelpString, szTempBuffer.GetCString(), szText.GetCString(), L", ", bFirstCivic);
			bFirstCivic = false;
		}
	}

	// CivicOptionExtraSlots: "Can adopt 1 more civics of Legal at the same time" (added by Trait Workshop)
	for (iI = 0; iI < GC.getNumCivicOptionInfos(); iI++)
	{
		if (kTrait.getCivicOptionExtraSlots(iI) > 0)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_CIVIC_OPTION_EXTRA_SLOTS", GC.getCivicOptionInfo((CivicOptionTypes)iI).getTextKeyWide(), kTrait.getCivicOptionExtraSlots(iI)));
		}
	}

	// iRouteMovementModifierInBorders, bConquestStateReligion, bConquestReligionBuildings (added by Trait Workshop)
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_ROUTE_MOVEMENT_IN_BORDERS", kTrait.getRouteMovementModifierInBorders());

	// iHappinessPerReligion, CommercePerReligion, iEnemyWarWearinessModifier (added by Trait Workshop)
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_HAPPINESS_PER_RELIGION", kTrait.getHappinessPerReligion());
	// CommercePercentPerReligion, iExperiencePerReligion, iGreatPeopleRatePerReligion, SpecialBuildingNotRequireds,
	// bOtherReligionsToCapital, bNoForeignCultureAnger (added by Trait Workshop)
	for (iI = 0; iI < NUM_COMMERCE_TYPES; ++iI)
	{
		if (kTrait.getCommercePercentPerReligion(iI) != 0)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_COMMERCE_PERCENT_PER_RELIGION", kTrait.getCommercePercentPerReligion(iI), GC.getCommerceInfo((CommerceTypes)iI).getChar()));
		}
	}
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_EXPERIENCE_PER_RELIGION", kTrait.getExperiencePerReligion());
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_GREAT_PEOPLE_RATE_PER_RELIGION", kTrait.getGreatPeopleRatePerReligion());
	for (iI = 0; iI < GC.getNumSpecialBuildingInfos(); ++iI)
	{
		if (kTrait.isSpecialBuildingNotRequired(iI))
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_SPECIAL_BUILDING_NOT_REQUIRED", GC.getSpecialBuildingInfo((SpecialBuildingTypes)iI).getTextKeyWide()));
		}
	}
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_OTHER_RELIGIONS_TO_CAPITAL", kTrait.isOtherReligionsToCapital());
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_NO_FOREIGN_CULTURE_ANGER", kTrait.isNoForeignCultureAnger());
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_NO_STATE_RELIGION", kTrait.isNoStateReligion());	// Religion/bNoStateReligion
	// Religion/NaturalSpread (added by Trait Workshop)
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_NATURAL_SPREAD_OWN_CITIES", kTrait.isNaturalSpreadIntoOwnCities());
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_NATURAL_SPREAD_STATE_RELIGION", kTrait.isNaturalSpreadStateReligion());
	if (kTrait.getNaturalSpreadMaxReligions() >= 0)
	{
		appendTraitLine(szHelpString, CvWString(L"  ") + gDLL->getText("TXT_KEY_TRAIT_NATURAL_SPREAD_MAX", kTrait.getNaturalSpreadMaxReligions()));
	}
	if (kTrait.getNaturalSpreadChancePercent() != 0)
	{
		appendTraitLine(szHelpString, CvWString(L"  ") + gDLL->getText("TXT_KEY_TRAIT_NATURAL_SPREAD_CHANCE", kTrait.getNaturalSpreadChancePercent()));
	}
	// CityPlotBuildingProductionModifiers, iWonderGreatPeopleTurns, iWonderProductionCulturePercent (added by Trait Workshop)
	for (iI = 0; iI < kTrait.getNumCityPlotBuildingProductionModifiers(); ++iI)
	{
		CvWString szPlot;
		CvWString szTarget;
		if (kTrait.getCityPlotBuildingProductionFeature(iI) != NO_FEATURE)
		{
			szPlot = GC.getFeatureInfo((FeatureTypes)kTrait.getCityPlotBuildingProductionFeature(iI)).getDescription();
		}
		if (kTrait.getCityPlotBuildingProductionTerrain(iI) != NO_TERRAIN)
		{
			szPlot = CvWString(GC.getTerrainInfo((TerrainTypes)kTrait.getCityPlotBuildingProductionTerrain(iI)).getDescription()) + (szPlot.empty() ? L"" : L"/") + szPlot;
		}
		if (kTrait.getCityPlotBuildingProductionBuildingClass(iI) != NO_BUILDINGCLASS)
		{
			szTarget = GC.getBuildingClassInfo((BuildingClassTypes)kTrait.getCityPlotBuildingProductionBuildingClass(iI)).getDescription();
		}
		else if (kTrait.getCityPlotBuildingProductionSpecialBuilding(iI) != NO_SPECIALBUILDING)
		{
			szTarget = GC.getSpecialBuildingInfo((SpecialBuildingTypes)kTrait.getCityPlotBuildingProductionSpecialBuilding(iI)).getDescription();
		}
		else if (kTrait.isCityPlotBuildingProductionReligious(iI))
		{
			szTarget = gDLL->getText("TXT_KEY_TRAIT_RELIGIOUS_BUILDINGS");
		}
		else if (kTrait.isCityPlotBuildingProductionWorldWonders(iI))
		{
			szTarget = gDLL->getText("TXT_KEY_TRAIT_WORLD_WONDERS");
		}
		if (!szPlot.empty() && !szTarget.empty() && kTrait.getCityPlotBuildingProductionModifier(iI) != 0)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_CITY_PLOT_BUILDING_PRODUCTION", szPlot.GetCString(), szTarget.GetCString(), kTrait.getCityPlotBuildingProductionModifier(iI)));
		}
	}
	// NationalWonderMaxChanges (added by Trait Workshop)
	for (iI = 0; iI < GC.getNumBuildingClassInfos(); ++iI)
	{
		if (kTrait.getNationalWonderMaxChange(iI) != 0 && isNationalWonderClass((BuildingClassTypes)iI))
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_NATIONAL_WONDER_MAX", getLinkText(GC.getBuildingClassInfo((BuildingClassTypes)iI).getDescription()).GetCString(), std::max(0, GC.getBuildingClassInfo((BuildingClassTypes)iI).getMaxPlayerInstances() + kTrait.getNationalWonderMaxChange(iI))));
		}
	}
	appendWonderReplicaLines(szHelpString, kTrait);	// added by Trait Workshop
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_GREAT_PEOPLE_POOL", kTrait.getGreatPeoplePoolPercent());	// added by Trait Workshop
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_WONDER_GREAT_PEOPLE_TURNS", kTrait.getWonderGreatPeopleTurns());
	// FeatureConversions (added by Trait Workshop): "Each turn, a Forest in our territory becomes a Jungle (1%)"
	for (iI = 0; iI < kTrait.getNumFeatureConversions(); ++iI)
	{
		int iConvertChance = kTrait.getFeatureConversionChance(iI);
		CvWString szChance = (iConvertChance % 100 == 0) ? CvWString::format(L"%d", iConvertChance / 100) : CvWString::format(L"%d.%02d", iConvertChance / 100, iConvertChance % 100);
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_FEATURE_CONVERSION", GC.getFeatureInfo((FeatureTypes)kTrait.getFeatureConversionFrom(iI)).getTextKeyWide(), GC.getFeatureInfo((FeatureTypes)kTrait.getFeatureConversionTo(iI)).getTextKeyWide(), szChance.GetCString()));
	}
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_WONDER_PRODUCTION_CULTURE", kTrait.getWonderProductionCulturePercent());

	for (iI = 0; iI < NUM_COMMERCE_TYPES; iI++)
	{
		if (kTrait.getCommercePerReligion(iI) != 0)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_COMMERCE_PER_RELIGION", kTrait.getCommercePerReligion(iI), GC.getCommerceInfo((CommerceTypes)iI).getChar()));
		}
	}


	// WorldWonderCommerceChanges, GlobalWorldWonderCommerceChanges (added by Trait Workshop)
	for (iI = 0; iI < NUM_COMMERCE_TYPES; iI++)
	{
		if (kTrait.getWorldWonderCommerceChange(iI) != 0)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_PER_CITY_WORLD_WONDER", kTrait.getWorldWonderCommerceChange(iI), GC.getCommerceInfo((CommerceTypes)iI).getChar()));
		}
	}

	for (iI = 0; iI < NUM_COMMERCE_TYPES; iI++)
	{
		if (kTrait.getGlobalWorldWonderCommerceChange(iI) != 0)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_PER_WORLD_WONDER", kTrait.getGlobalWorldWonderCommerceChange(iI), GC.getCommerceInfo((CommerceTypes)iI).getChar()));
		}
	}

	// NearbyCityCommerce: parseTraitCityEffects (added by Trait Workshop)

	appendTraitValueLine(szHelpString, "TXT_KEY_BUILDING_ENEMY_WAR_WEAR", kTrait.getEnemyWarWearinessModifier());

	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_CONQUEST_STATE_RELIGION", kTrait.isConquestStateReligion());

	// ConquestReligionBuildings: "Conquered cities get (when they could build it): Temple, Cathedral". Special buildings have
	// no Civilopedia page: no link
	bool bFirstConquestBuilding = true;
	for (iI = 0; iI < GC.getNumSpecialBuildingInfos(); iI++)
	{
		if (kTrait.isConquestReligionBuilding(iI))
		{
			szTempBuffer.Format(L"%s  %s", NEWLINE, gDLL->getText("TXT_KEY_TRAIT_CONQUEST_RELIGION_BUILDINGS").c_str());
			setListHelp(szHelpString, szTempBuffer.GetCString(), GC.getSpecialBuildingInfo((SpecialBuildingTypes)iI).getDescription(), L", ", bFirstConquestBuilding);
			bFirstConquestBuilding = false;
		}
	}

	// iMaxNationalWondersPerCity (ForOCC): "National wonders per city: 4" / "no limit" (added by Trait Workshop)
	if (kTrait.getMaxNationalWondersPerCity() != 0)
	{
		szText = (kTrait.getMaxNationalWondersPerCity() == -1) ? gDLL->getText("TXT_KEY_TRAIT_NO_LIMIT") : CvWString::format(L"%d", kTrait.getMaxNationalWondersPerCity());
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_MAX_NATIONAL_WONDERS", szText.GetCString()));
	}

	if (kTrait.getMaxNationalWondersPerCityForOCC() != 0)
	{
		szText = (kTrait.getMaxNationalWondersPerCityForOCC() == -1) ? gDLL->getText("TXT_KEY_TRAIT_NO_LIMIT") : CvWString::format(L"%d", kTrait.getMaxNationalWondersPerCityForOCC());
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_MAX_NATIONAL_WONDERS_OCC", szText.GetCString()));
	}

	// bHumanCanBeVassal (added by Trait Workshop)
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_HUMAN_CAN_BE_VASSAL", kTrait.isHumanCanBeVassal());

	// bGainTraitOnCapitalCapture / bGainTraitsOnElimination (added by Trait Workshop)
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_GAIN_TRAIT_ON_CAPITAL_CAPTURE", kTrait.isGainTraitOnCapitalCapture());
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_GAIN_TRAITS_ON_ELIMINATION", kTrait.isGainTraitsOnElimination());

	// GainTraitsOnFriendly (added by Trait Workshop)
	if (kTrait.isGainTraitsOnFriendly())
	{
		appendTraitLine(szHelpString, gDLL->getText(kTrait.isGainTraitsOnFriendlyAll() ? "TXT_KEY_TRAIT_GAIN_TRAITS_ON_FRIENDLY_ALL" : "TXT_KEY_TRAIT_GAIN_TRAIT_ON_FRIENDLY"));
	}

	// RandomBasicTraits: "Every 5 turns, gains 2 random basic traits in place of the last ones" (added by Trait Workshop). The turns
	// are scaled by the game speed when it is known
	if (kTrait.isRandomBasicTraits() && kTrait.getRandomBasicTraitCount() > 0)
	{
		if (kTrait.getRandomBasicTraitTurns() <= 0)
		{
			// iTurns 0: "Gains 1 random basic trait (it does not change)"
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_RANDOM_BASIC_TRAITS_ONCE", kTrait.getRandomBasicTraitCount()));
		}
		else
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_RANDOM_BASIC_TRAITS", CvPlayer::getRandomBasicTraitTurnsForSpeed(kTrait.getRandomBasicTraitTurns()), kTrait.getRandomBasicTraitCount()));
		}
	}

	// iUnitCostModifier / iBuildingCostModifier: "-20% production cost of units" (added by Trait Workshop)
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_UNIT_COST_MODIFIER", kTrait.getUnitCostModifier());
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_BUILDING_COST_MODIFIER", kTrait.getBuildingCostModifier());
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_SUMMON_DURATION", kTrait.getSummonDuration());

	// Civ5 abilities (added by Trait Workshop)
	appendTraitValueLine(szHelpString, "TXT_KEY_BUILDING_GOLDENAGE_MOD", kTrait.getGoldenAgeModifier());
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_GOLDEN_AGE_GREAT_PEOPLE", kTrait.getGoldenAgeGreatPeopleRateModifier());
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_CAPITAL_BUILDING_PRODUCTION", kTrait.getCapitalBuildingProductionModifier());
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_PILLAGE_GOLD", kTrait.getPillageGoldModifier());
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_CITY_CAPTURE_GOLD", kTrait.getCityCaptureGoldModifier());

	if (kTrait.getNewCityCultureLevel() != NO_CULTURELEVEL)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_NEW_CITY_CULTURE_LEVEL", GC.getCultureLevelInfo((CultureLevelTypes)kTrait.getNewCityCultureLevel()).getTextKeyWide()));
	}
}

void CvGameTextMgr::parseTraitUnitCombatEffects(CvWStringBuffer& szHelpString, TraitTypes eTrait)
{
	CvTraitInfo& kTrait = GC.getTraitInfo(eTrait);
	int iI;

	appendExtraTrainedUnitsHelp(szHelpString, kTrait.getExtraTrainedUnits(), L"\n  ");	// ExtraTrainedUnits (added by Trait Workshop)

	// UnitCombatFreeExperiences / UnitCombatProductionModifiers (building text keys)
	for (iI = 0; iI < GC.getNumUnitCombatInfos(); ++iI)
	{
		if (kTrait.getUnitCombatFreeExperience(iI) != 0)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_BUILDING_FREE_XP", GC.getUnitCombatInfo((UnitCombatTypes)iI).getTextKeyWide(), kTrait.getUnitCombatFreeExperience(iI)));
		}
	}

	for (iI = 0; iI < GC.getNumUnitCombatInfos(); ++iI)
	{
		if (kTrait.getUnitCombatProductionModifier(iI) != 0)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_BUILDING_BUILDS_FASTER_DOMAIN", GC.getUnitCombatInfo((UnitCombatTypes)iI).getTextKeyWide(), kTrait.getUnitCombatProductionModifier(iI)));
		}
	}

	// UnitCombatUpgradeDiscounts: shown as a cost change, so a 50% discount reads "-50%"
	for (iI = 0; iI < GC.getNumUnitCombatInfos(); ++iI)
	{
		if (kTrait.getUnitCombatUpgradeDiscount(iI) != 0)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_UNITCOMBAT_UPGRADE_COST_MODIFIER", GC.getUnitCombatInfo((UnitCombatTypes)iI).getTextKeyWide(), -kTrait.getUnitCombatUpgradeDiscount(iI)));
		}
	}

	// UpgradeAnywhereUnitCombats
	for (iI = 0; iI < GC.getNumUnitCombatInfos(); ++iI)
	{
		if (kTrait.isUpgradeAnywhereUnitCombat(iI))
		{
			appendTraitLine(szHelpString, gDLL->getText(kTrait.isUpgradeAnywhereExcludeEnemy(iI) ? "TXT_KEY_UNITCOMBAT_UPGRADE_ANYWHERE_NOT_ENEMY" : "TXT_KEY_UNITCOMBAT_UPGRADE_ANYWHERE", GC.getUnitCombatInfo((UnitCombatTypes)iI).getTextKeyWide()));
		}
	}
}

void CvGameTextMgr::parseTraitYieldEffects(CvWStringBuffer& szHelpString, TraitTypes eTrait)
{
	CvTraitInfo& kTrait = GC.getTraitInfo(eTrait);
	CvWString szTempBuffer;
	int iLast;
	int iI, iJ;

	// Yield / commerce modifiers: bNewLine=false and the newline, indent and bullet passed as szStart,
	// so nothing is written when all values are zero
	szTempBuffer.Format(L"%s  %c", NEWLINE, gDLL->getSymbolID(BULLET_CHAR));
	setYieldChangeHelp(szHelpString, szTempBuffer, L"", gDLL->getText("TXT_KEY_CIVIC_IN_ALL_CITIES"), kTrait.getYieldModifierArray(), true, false);
	// The capital: parseTraitCityEffects (added by Trait Workshop)
	setCommerceChangeHelp(szHelpString, szTempBuffer, L"", gDLL->getText("TXT_KEY_CIVIC_PER_SPECIALIST"), kTrait.getSpecialistExtraCommerceArray(), false, false);

	// SpecialistYieldChanges / SpecialistCommerceChanges: "Scientist: +1 food, +2 gold" (added by Trait Workshop)
	for (iI = 0; iI < GC.getNumSpecialistInfos(); ++iI)
	{
		CvWString szStart;
		szStart.Format(L"%s  %c%s", NEWLINE, gDLL->getSymbolID(BULLET_CHAR), getLinkText(GC.getSpecialistInfo((SpecialistTypes)iI).getDescription()).GetCString());
		if (kTrait.getSpecialistYieldChangeArray(iI) != NULL)
		{
			setYieldChangeHelp(szHelpString, szStart, L": ", L"", kTrait.getSpecialistYieldChangeArray(iI), false, false);
		}
		if (kTrait.getSpecialistCommerceChangeArray(iI) != NULL)
		{
			setCommerceChangeHelp(szHelpString, szStart, L": ", L"", kTrait.getSpecialistCommerceChangeArray(iI), false, false);
		}
	}

	// TerrainYieldChanges / FeatureYieldChanges: one line per yield and value, like the civic improvement yields
	for (iI = 0; iI < NUM_YIELD_TYPES; ++iI)
	{
		iLast = 0;

		for (iJ = 0; iJ < GC.getNumTerrainInfos(); ++iJ)
		{
			appendTraitPlotYieldChange(szHelpString, kTrait.getTerrainYieldChange(iJ, iI), iI, GC.getTerrainInfo((TerrainTypes)iJ).getDescription(), iLast);
		}

		for (iJ = 0; iJ < GC.getNumFeatureInfos(); ++iJ)
		{
			appendTraitPlotYieldChange(szHelpString, kTrait.getFeatureYieldChange(iJ, iI), iI, GC.getFeatureInfo((FeatureTypes)iJ).getDescription(), iLast);
		}

		for (iJ = 0; iJ < GC.getNumImprovementInfos(); ++iJ)
		{
			appendTraitPlotYieldChange(szHelpString, kTrait.getImprovementYieldChanges(iJ, iI), iI, GC.getImprovementInfo((ImprovementTypes)iJ).getDescription(), iLast);
		}

		for (iJ = 0; iJ < GC.getNumBonusInfos(); ++iJ)
		{
			appendTraitPlotYieldChange(szHelpString, kTrait.getBonusYieldChange(iJ, iI), iI, GC.getBonusInfo((BonusTypes)iJ).getDescription(), iLast);
		}

		// TerrainYieldChangesPerEra (added by Trait Workshop): a line of its own
		iLast = 0;
		for (iJ = 0; iJ < GC.getNumTerrainInfos(); ++iJ)
		{
			appendTraitPlotYieldChange(szHelpString, kTrait.getTerrainYieldChangePerEra(iJ, iI), iI, GC.getTerrainInfo((TerrainTypes)iJ).getDescription(), iLast, "TXT_KEY_TRAIT_YIELD_CHANGE_PER_ERA");
		}
	}

	// FeatureProductionChanges, FeatureGrowthChanges, FeatureHealthChanges: one line per feature (added by Trait Workshop). The growth
	// (1/10000) and the health (1/100) are shown as decimals
	for (iJ = 0; iJ < GC.getNumFeatureInfos(); ++iJ)
	{
		CvWString szFeature = getLinkText(GC.getFeatureInfo((FeatureTypes)iJ).getDescription());
		int iValue;

		iValue = kTrait.getFeatureProductionChange(iJ);
		if (iValue != 0)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_FEATURE_PRODUCTION_CHANGE", szFeature.GetCString(), iValue));
		}

		iValue = kTrait.getFeatureGrowthChange(iJ);
		if (iValue != 0)
		{
			szTempBuffer.Format(L"%c%d.%02d", ((iValue > 0) ? L'+' : L'-'), abs(iValue) / 100, abs(iValue) % 100);
			// The feature twice: %s1 and %s3 (getText replaces only one occurrence of an argument)
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_FEATURE_GROWTH_CHANGE", szFeature.GetCString(), szTempBuffer.GetCString(), szFeature.GetCString()));
		}

		iValue = kTrait.getFeatureHealthChange(iJ);
		if (iValue != 0)
		{
			szTempBuffer.Format(L"%c%d.%02d", ((iValue > 0) ? L'+' : L'-'), abs(iValue) / 100, abs(iValue) % 100);
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_FEATURE_HEALTH_CHANGE", szFeature.GetCString(), szTempBuffer.GetCString()));
		}
	}

	// RiverPlotYieldChanges: "River Tiles: +1 food", with the building text key
	if (kTrait.getRiverPlotYieldChangeArray() != NULL)
	{
		szTempBuffer.Format(L"%s  %c%s", NEWLINE, gDLL->getSymbolID(BULLET_CHAR), gDLL->getText("TXT_KEY_BUILDING_RIVER_PLOTS").c_str());
		setYieldChangeHelp(szHelpString, szTempBuffer, L": ", L"", kTrait.getRiverPlotYieldChangeArray(), false, false);
	}

	// RiverEdgeYieldPercents (added by Trait Workshop): the yield for 1, 2, 3 and 4 river edges, "+0, +0, +1, +1 food"
	for (iI = 0; iI < NUM_YIELD_TYPES; iI++)
	{
		int iPercent = kTrait.getRiverEdgeYieldPercent(iI);
		if (iPercent != 0)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_RIVER_EDGE_YIELD", iPercent / 100, (2 * iPercent) / 100, (3 * iPercent) / 100, (4 * iPercent) / 100, GC.getYieldInfo((YieldTypes)iI).getChar()));
		}
	}

	// Water/LongAqueduct (added by Trait Workshop): the building and the range, then one line for each effect
	if (kTrait.getLongAqueductRange() > 0 && kTrait.getLongAqueductBuildingClass() != NO_BUILDINGCLASS)
	{
		CvWString szBuilding = getLinkText(GC.getBuildingClassInfo((BuildingClassTypes)kTrait.getLongAqueductBuildingClass()).getDescription());

		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_LONG_AQUEDUCT", szBuilding.GetCString(), kTrait.getLongAqueductRange()));

		if (kTrait.getLongAqueductHealthPerPlot() != 0)
		{
			appendTraitLine(szHelpString, CvWString(L"    ") + gDLL->getText("TXT_KEY_TRAIT_LONG_AQUEDUCT_HEALTH", kTrait.getLongAqueductHealthPerPlot()));
		}

		if (kTrait.isLongAqueductFreshWater())
		{
			appendTraitLine(szHelpString, CvWString(L"    ") + gDLL->getText("TXT_KEY_TRAIT_LONG_AQUEDUCT_FRESH_WATER"));
		}

		if (kTrait.getLongAqueductPlotYieldChangeArray() != NULL)
		{
			szTempBuffer.Format(L"%s      %s", NEWLINE, gDLL->getText("TXT_KEY_TRAIT_LONG_AQUEDUCT_PLOTS").c_str());
			setYieldChangeHelp(szHelpString, szTempBuffer, L": ", L"", kTrait.getLongAqueductPlotYieldChangeArray(), false, false);
		}
	}
}

void CvGameTextMgr::parseTraitUniqueElements(CvWStringBuffer& szHelpString, TraitTypes eTrait)
{
	CvTraitInfo& kTrait = GC.getTraitInfo(eTrait);
	int iI;

	// UniqueUnits and UniqueBuildings: "Unique unit: X (instead of Y)" (added by Trait Workshop)
	for (iI = 0; iI < kTrait.getNumUniqueUnits(); iI++)
	{
		CvUnitInfo& kUnique = GC.getUnitInfo((UnitTypes)kTrait.getUniqueUnit(iI));
		int iDefault = GC.getUnitClassInfo((UnitClassTypes)kTrait.getUniqueUnitClass(iI)).getDefaultUnitIndex();
		CvWString szUnique;
		CvWString szDefault;
		szUnique = getLinkText(kUnique.getDescription());
		szDefault = getLinkText((iDefault != NO_UNIT) ? GC.getUnitInfo((UnitTypes)iDefault).getDescription() : L"");
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_UNIQUE_UNIT", szUnique.GetCString(), szDefault.GetCString()));
	}

	for (iI = 0; iI < kTrait.getNumUniqueBuildings(); iI++)
	{
		CvBuildingInfo& kUnique = GC.getBuildingInfo((BuildingTypes)kTrait.getUniqueBuilding(iI));
		int iDefault = GC.getBuildingClassInfo((BuildingClassTypes)kTrait.getUniqueBuildingClass(iI)).getDefaultBuildingIndex();
		CvWString szUnique;
		CvWString szDefault;
		szUnique = getLinkText(kUnique.getDescription());
		szDefault = getLinkText((iDefault != NO_BUILDING) ? GC.getBuildingInfo((BuildingTypes)iDefault).getDescription() : L"");
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_UNIQUE_BUILDING", szUnique.GetCString(), szDefault.GetCString()));
	}

	// Bonuses that need this trait (PrereqOrTraits): "Unique resource: X" (added by Trait Workshop)
	for (iI = 0; iI < GC.getNumBonusInfos(); iI++)
	{
		const CvBonusInfo& kBonus = GC.getBonusInfo((BonusTypes)iI);
		for (int iBonusTrait = 0; iBonusTrait < kBonus.getNumPrereqOrTraits(); iBonusTrait++)
		{
			if (kBonus.getPrereqOrTraits(iBonusTrait) == eTrait)
			{
				CvWString szBonus;
				szBonus = getLinkText(kBonus.getDescription());
				appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_UNIQUE_BONUS", szBonus.GetCString()));
			}
		}
	}

	// Civics that need this trait (PrereqOrTraits, ReplacedCivic): "Unique civic: X (instead of Y)" (added by Trait Workshop)
	for (iI = 0; iI < GC.getNumCivicInfos(); iI++)
	{
		const CvCivicInfo& kCivic = GC.getCivicInfo((CivicTypes)iI);
		for (int iCivicTrait = 0; iCivicTrait < kCivic.getNumPrereqOrTraits(); iCivicTrait++)
		{
			if (kCivic.getPrereqOrTraits(iCivicTrait) == eTrait)
			{
				CvWString szCivic;
				szCivic = getLinkText(kCivic.getDescription());
				szHelpString.append(NEWLINE L"  ");
				if (kCivic.getReplacedCivic() != NO_CIVIC)
				{
					CvWString szReplaced;
					szReplaced = getLinkText(GC.getCivicInfo((CivicTypes)kCivic.getReplacedCivic()).getDescription());
					szHelpString.append(gDLL->getText("TXT_KEY_TRAIT_UNIQUE_CIVIC_REPLACES", szCivic.GetCString(), szReplaced.GetCString()));
				}
				else
				{
					szHelpString.append(gDLL->getText("TXT_KEY_TRAIT_UNIQUE_CIVIC", szCivic.GetCString()));
				}
			}
		}
	}

	// Projects that need this trait (PrereqOrTraits): "Unique project: X" (added by Trait Workshop)
	for (iI = 0; iI < GC.getNumProjectInfos(); iI++)
	{
		const std::vector<int>& aiProjectTraits = GC.getProjectInfo((ProjectTypes)iI).getPrereqOrTraitsVector();
		if (std::find(aiProjectTraits.begin(), aiProjectTraits.end(), (int)eTrait) != aiProjectTraits.end())
		{
			CvWString szProject;
			szProject = getLinkText(GC.getProjectInfo((ProjectTypes)iI).getDescription());
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_UNIQUE_PROJECT", szProject.GetCString()));
		}
	}
}

void CvGameTextMgr::parseTraitMiseryAndLakeEffects(CvWStringBuffer& szHelpString, TraitTypes eTrait)
{
	CvTraitInfo& kTrait = GC.getTraitInfo(eTrait);
	CvWString szTempBuffer;

	// AngryYieldChanges and the like (added by Trait Workshop)
	buildMiseryChangesString(szHelpString, kTrait.getAngryYieldChangeArray(), kTrait.getAngryCommerceChangeArray(), kTrait.getUnhealthyYieldChangeArray(), kTrait.getUnhealthyCommerceChangeArray(), true);

	// LakePlotYieldChanges: "Lake Tiles: +1 production" (added by Trait Workshop)
	if (kTrait.getLakePlotYieldChangeArray() != NULL)
	{
		szTempBuffer.Format(L"%s  %c%s", NEWLINE, gDLL->getSymbolID(BULLET_CHAR), gDLL->getText("TXT_KEY_TRAIT_LAKE_PLOTS").c_str());
		setYieldChangeHelp(szHelpString, szTempBuffer, L": ", L"", kTrait.getLakePlotYieldChangeArray(), false, false);
	}

	// LakePlotYieldChangesPerEra (added by Trait Workshop)
	if (kTrait.getLakePlotYieldChangePerEraArray() != NULL)
	{
		szTempBuffer.Format(L"%s  %c%s", NEWLINE, gDLL->getSymbolID(BULLET_CHAR), gDLL->getText("TXT_KEY_TRAIT_LAKE_PLOTS_PER_ERA").c_str());
		setYieldChangeHelp(szHelpString, szTempBuffer, L": ", L"", kTrait.getLakePlotYieldChangePerEraArray(), false, false);
	}
}

// A value in 1/100 as "+1" or "+0.50" (added by Trait Workshop)
CvWString formatHundredths(int iValue)
{
	CvWString szValue;

	if (iValue % 100 == 0)
	{
		szValue.Format(L"%c%d", ((iValue < 0) ? L'-' : L'+'), abs(iValue) / 100);
	}
	else
	{
		szValue.Format(L"%c%d.%02d", ((iValue < 0) ? L'-' : L'+'), abs(iValue) / 100, abs(iValue) % 100);
	}

	return szValue;
}

// The tags of 2026-11-18 (added by Trait Workshop): upgrades, combat experience, celebration, specialist slots, hurry, improved
// bonuses and the changes per extra happiness and health
void CvGameTextMgr::parseTraitUnitAndCityEffects(CvWStringBuffer& szHelpString, TraitTypes eTrait)
{
	CvTraitInfo& kTrait = GC.getTraitInfo(eTrait);
	int iValue;
	int iLast;
	int iI, iJ;

	iValue = kTrait.getMaxExperienceAfterUpgrade();
	if (iValue < 0)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_KEEP_UPGRADE_EXPERIENCE"));
	}
	else if (iValue > 0)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_MAX_UPGRADE_EXPERIENCE", iValue));
	}

	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_UPGRADE_KEEP_MOVES", kTrait.isUpgradeKeepMoves());
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_UPGRADE_WITHOUT_MOVES", kTrait.isUpgradeWithoutMoves());

	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_EXP_OUTSIDE_BORDERS", kTrait.getExpOutsideBordersChange());

	iValue = kTrait.getWeLoveTheKingChance();
	if (iValue >= 100)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_WE_LOVE_THE_KING_ALWAYS", GC.getDefineINT("WE_LOVE_THE_KING_POPULATION_MIN_POPULATION")));
	}
	else if (iValue > 0)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_WE_LOVE_THE_KING_CHANCE", iValue, GC.getDefineINT("WE_LOVE_THE_KING_POPULATION_MIN_POPULATION")));
	}

	for (iI = 0; iI < GC.getNumSpecialistInfos(); iI++)
	{
		iValue = kTrait.getSpecialistSlotChange(iI);
		if (iValue != 0)
		{
			CvWString szSpecialist = getLinkText(GC.getSpecialistInfo((SpecialistTypes)iI).getDescription());
			if (iValue < 0)
			{
				appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_SPECIALIST_UNLIMITED", szSpecialist.GetCString()));
			}
			else
			{
				appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_SPECIALIST_SLOTS", szSpecialist.GetCString(), iValue));
			}
		}
	}

	// SpecialistGreatPeoplePoints (added by Trait Workshop): the settled great people are the specialists that cannot be chosen
	for (iI = 0; iI < kTrait.getNumSpecialistGreatPeoplePoints(); iI++)
	{
		const SpecialistGreatPeoplePoint& kPoint = kTrait.getSpecialistGreatPeoplePoint(iI);
		const CvSpecialistInfo& kSpecialist = GC.getSpecialistInfo((SpecialistTypes)kPoint.iSpecialist);
		appendTraitLine(szHelpString, gDLL->getText((kSpecialist.isVisible() ? "TXT_KEY_TRAIT_SPECIALIST_POINTS" : "TXT_KEY_TRAIT_SETTLED_SPECIALIST_POINTS"),
			getLinkText(kSpecialist.getDescription()).GetCString(), GC.getUnitClassInfo((UnitClassTypes)kPoint.iUnitClass).getTextKeyWide(), kPoint.iPoints));
	}

	// ImprovementSpecialistThresholds (added by Trait Workshop)
	if (kTrait.isAnyImprovementSpecialistThreshold())
	{
		for (iI = 0; iI < GC.getNumImprovementInfos(); iI++)
		{
			iValue = kTrait.getImprovementSpecialistThreshold(iI);
			if (iValue > 0)
			{
				appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_IMPROVEMENT_SPECIALISTS", iValue, getLinkText(GC.getImprovementInfo((ImprovementTypes)iI).getDescription()).GetCString()));
			}
		}
	}

	// Hurrys: "Can hurry with gold without the civic (units): cost -25%, +3 experience"
	for (iI = 0; iI < kTrait.getNumHurrys(); iI++)
	{
		const TraitHurry& kHurry = kTrait.getHurry(iI);
		CvWString szTargets;
		CvWString szExtras;

		if (kHurry.bUnitsOnly)
		{
			szTargets += gDLL->getText("TXT_KEY_TRAIT_HURRY_TARGET_UNITS");
		}
		if (kHurry.bBuildingsOnly)
		{
			szTargets += (szTargets.empty() ? L"" : L", ") + gDLL->getText("TXT_KEY_TRAIT_HURRY_TARGET_BUILDINGS");
		}
		if (kHurry.bWondersOnly)
		{
			szTargets += (szTargets.empty() ? L"" : L", ") + gDLL->getText("TXT_KEY_TRAIT_HURRY_TARGET_WONDERS");
		}
		if (kHurry.bWorldWondersOnly)
		{
			szTargets += (szTargets.empty() ? L"" : L", ") + gDLL->getText("TXT_KEY_TRAIT_HURRY_TARGET_WORLD_WONDERS");
		}
		if (kHurry.bNationalWondersOnly)
		{
			szTargets += (szTargets.empty() ? L"" : L", ") + gDLL->getText("TXT_KEY_TRAIT_HURRY_TARGET_NATIONAL_WONDERS");
		}
		if (!szTargets.empty())
		{
			szTargets = gDLL->getText("TXT_KEY_TRAIT_HURRY_TARGETS", szTargets.GetCString());
		}

		if (kHurry.iCostModifier != 0)
		{
			szExtras += gDLL->getText("TXT_KEY_TRAIT_HURRY_COST", kHurry.iCostModifier);
		}
		if (kHurry.bIgnoreCostModifier)
		{
			szExtras += (szExtras.empty() ? L"" : L", ") + gDLL->getText("TXT_KEY_TRAIT_HURRY_IGNORE_COST");
		}
		if (kHurry.iExperience != 0)
		{
			szExtras += (szExtras.empty() ? L"" : L", ") + gDLL->getText("TXT_KEY_TRAIT_HURRY_EXPERIENCE", kHurry.iExperience);
		}
		if (!szExtras.empty())
		{
			szExtras = gDLL->getText("TXT_KEY_TRAIT_HURRY_EXTRAS", szExtras.GetCString());
		}

		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_HURRY", GC.getHurryInfo((HurryTypes)kHurry.iHurry).getTextKeyWide(), szTargets.GetCString(), szExtras.GetCString()));
	}

	// ImprovedBonusYieldChanges: one line per yield and value, "+3 commerce from these developed resources: gold, silver"
	for (iI = 0; iI < NUM_YIELD_TYPES; iI++)
	{
		iLast = 0;

		for (iJ = 0; iJ < GC.getNumBonusInfos(); iJ++)
		{
			iValue = kTrait.getImprovedBonusYieldChange(iJ, iI);
			if (iValue != 0)
			{
				CvWString szStart;
				szStart.Format(L"%s  %s", NEWLINE, gDLL->getText("TXT_KEY_TRAIT_IMPROVED_BONUS_YIELD_CHANGE", iValue, GC.getYieldInfo((YieldTypes)iI).getChar()).c_str());
				setListHelp(szHelpString, szStart.GetCString(), getLinkText(GC.getBonusInfo((BonusTypes)iJ).getDescription()).GetCString(), L", ", (iValue != iLast));
				iLast = iValue;
			}
		}
	}

	// BonusCountYields: one line per yield and value, "+0.50 food in every city for each of these resources: wheat, rice"
	for (iI = 0; iI < NUM_YIELD_TYPES; iI++)
	{
		iLast = 0;

		for (iJ = 0; iJ < GC.getNumBonusInfos(); iJ++)
		{
			iValue = kTrait.getBonusCountYield(iJ, iI);
			if (iValue != 0)
			{
				CvWString szStart;
				szStart.Format(L"%s  %s", NEWLINE, gDLL->getText("TXT_KEY_TRAIT_BONUS_COUNT_YIELD", formatHundredths(iValue).GetCString(), GC.getYieldInfo((YieldTypes)iI).getChar()).c_str());
				setListHelp(szHelpString, szStart.GetCString(), getLinkText(GC.getBonusInfo((BonusTypes)iJ).getDescription()).GetCString(), L", ", (iValue != iLast));
				iLast = iValue;
			}
		}
	}

	// RelocateWaterRanges: one line per tech
	for (iJ = 0; iJ < GC.getNumTechInfos(); iJ++)
	{
		iValue = kTrait.getRelocateWaterPlots(iJ);
		if (iValue > 0)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_RELOCATE_WATER", GC.getTechInfo((TechTypes)iJ).getTextKeyWide(), iValue));
		}
	}

	// HappyYieldPercents and the like: "+0.50 food per extra happiness"
	for (iI = 0; iI < NUM_YIELD_TYPES; iI++)
	{
		if (kTrait.getHappyYieldPercent(iI) != 0)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_HAPPY_PERCENT", formatHundredths(kTrait.getHappyYieldPercent(iI)).GetCString(), GC.getYieldInfo((YieldTypes)iI).getChar()));
		}
	}

	for (iI = 0; iI < NUM_COMMERCE_TYPES; iI++)
	{
		if (kTrait.getHappyCommercePercent(iI) != 0)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_HAPPY_PERCENT", formatHundredths(kTrait.getHappyCommercePercent(iI)).GetCString(), GC.getCommerceInfo((CommerceTypes)iI).getChar()));
		}
	}

	for (iI = 0; iI < NUM_YIELD_TYPES; iI++)
	{
		if (kTrait.getHealthyYieldPercent(iI) != 0)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_HEALTHY_PERCENT", formatHundredths(kTrait.getHealthyYieldPercent(iI)).GetCString(), GC.getYieldInfo((YieldTypes)iI).getChar()));
		}
	}

	for (iI = 0; iI < NUM_COMMERCE_TYPES; iI++)
	{
		if (kTrait.getHealthyCommercePercent(iI) != 0)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_HEALTHY_PERCENT", formatHundredths(kTrait.getHealthyCommercePercent(iI)).GetCString(), GC.getCommerceInfo((CommerceTypes)iI).getChar()));
		}
	}
}

// The part of the trait help for the counterparts of the tags that existed for only one of happiness/health or
// yield/commerce (added by Trait Workshop). The texts of the civics and buildings, with a newline and an indent
void CvGameTextMgr::parseTraitCounterpartEffects(CvWStringBuffer& szHelpString, TraitTypes eTrait)
{
	CvTraitInfo& kTrait = GC.getTraitInfo(eTrait);
	CvWString szTempBuffer;
	CvWString szFirstBuffer;
	CvWString szText;
	int iValue;
	int iLast;
	int iI;

	// YieldChanges and SpecialistExtraYields: "+1[food] in all cities", "+1[production] per specialist"
	szTempBuffer.Format(L"%s  %c", NEWLINE, gDLL->getSymbolID(BULLET_CHAR));
	setYieldChangeHelp(szHelpString, szTempBuffer, L"", gDLL->getText("TXT_KEY_CIVIC_IN_ALL_CITIES"), kTrait.getYieldChangeArray(), false, false);
	setYieldChangeHelp(szHelpString, szTempBuffer, L"", gDLL->getText("TXT_KEY_CIVIC_PER_SPECIALIST"), kTrait.getSpecialistExtraYieldArray(), false, false);

	// iHealthPerReligion, YieldPerReligion
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_HEALTH_PER_RELIGION", kTrait.getHealthPerReligion());

	for (iI = 0; iI < NUM_YIELD_TYPES; iI++)
	{
		if (kTrait.getYieldPerReligion(iI) != 0)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_COMMERCE_PER_RELIGION", kTrait.getYieldPerReligion(iI), GC.getYieldInfo((YieldTypes)iI).getChar()));
		}
		if (kTrait.getYieldPercentPerReligion(iI) != 0)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_COMMERCE_PERCENT_PER_RELIGION", kTrait.getYieldPercentPerReligion(iI), GC.getYieldInfo((YieldTypes)iI).getChar()));
		}
	}

	// WorldWonderYieldChanges, GlobalWorldWonderYieldChanges: the texts of the commerce versions
	for (iI = 0; iI < NUM_YIELD_TYPES; iI++)
	{
		if (kTrait.getWorldWonderYieldChange(iI) != 0)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_PER_CITY_WORLD_WONDER", kTrait.getWorldWonderYieldChange(iI), GC.getYieldInfo((YieldTypes)iI).getChar()));
		}
	}

	for (iI = 0; iI < NUM_YIELD_TYPES; iI++)
	{
		if (kTrait.getGlobalWorldWonderYieldChange(iI) != 0)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_PER_WORLD_WONDER", kTrait.getGlobalWorldWonderYieldChange(iI), GC.getYieldInfo((YieldTypes)iI).getChar()));
		}
	}

	// iNonStateReligionHappiness: the text of the civics
	iValue = kTrait.getNonStateReligionHappiness();
	if (iValue != 0)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_CIVIC_NON_STATE_REL_HAPPINESS_WITH_STATE", abs(iValue), ((iValue > 0) ? gDLL->getSymbolID(HAPPY_CHAR) : gDLL->getSymbolID(UNHAPPY_CHAR))));
	}

	// FeatureHappinessChanges: "+1[happy] from Forest, Jungle", as the civics
	iLast = 0;
	for (iI = 0; iI < GC.getNumFeatureInfos(); iI++)
	{
		iValue = kTrait.getFeatureHappinessChange(iI);
		if (iValue != 0)
		{
			szFirstBuffer.Format(L"%s  %s", NEWLINE, gDLL->getText("TXT_KEY_CIVIC_FEATURE_HAPPINESS", abs(iValue), ((iValue > 0) ? gDLL->getSymbolID(HAPPY_CHAR) : gDLL->getSymbolID(UNHAPPY_CHAR))).c_str());
			szText = getLinkText(GC.getFeatureInfo((FeatureTypes)iI).getDescription());
			setListHelp(szHelpString, szFirstBuffer, szText, L", ", (iValue != iLast));
			iLast = iValue;
		}
	}

	// BuildingHappinessChanges, BuildingHealthChanges: "+1[happy] from Colosseum", as the civics (the building class)
	for (iI = 0; iI < GC.getNumBuildingClassInfos(); iI++)
	{
		iValue = kTrait.getBuildingHappinessChange(iI);
		if (iValue != 0)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_CIVIC_BUILDING_HAPPINESS", abs(iValue), ((iValue > 0) ? gDLL->getSymbolID(HAPPY_CHAR) : gDLL->getSymbolID(UNHAPPY_CHAR)), GC.getBuildingClassInfo((BuildingClassTypes)iI).getTextKeyWide()));
		}

		iValue = kTrait.getBuildingHealthChange(iI);
		if (iValue != 0)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_CIVIC_BUILDING_HAPPINESS", abs(iValue), ((iValue > 0) ? gDLL->getSymbolID(HEALTHY_CHAR) : gDLL->getSymbolID(UNHEALTHY_CHAR)), GC.getBuildingClassInfo((BuildingClassTypes)iI).getTextKeyWide()));
		}
	}

	// BuildingEraChanges (added by Trait Workshop): "Library for each era since it was built: +2 research"
	for (iI = 0; iI < GC.getNumBuildingClassInfos(); iI++)
	{
		if (kTrait.getBuildingEraCommerceChangeArray(iI) != NULL || kTrait.getBuildingEraYieldChangeArray(iI) != NULL)
		{
			szFirstBuffer.Format(L"%s  %c%s", NEWLINE, gDLL->getSymbolID(BULLET_CHAR), gDLL->getText("TXT_KEY_TRAIT_BUILDING_ERA_CHANGE", GC.getBuildingClassInfo((BuildingClassTypes)iI).getTextKeyWide()).c_str());
			if (kTrait.getBuildingEraYieldChangeArray(iI) != NULL)
			{
				setYieldChangeHelp(szHelpString, szFirstBuffer, L": ", L"", kTrait.getBuildingEraYieldChangeArray(iI), false, false);
			}
			if (kTrait.getBuildingEraCommerceChangeArray(iI) != NULL)
			{
				setCommerceChangeHelp(szHelpString, szFirstBuffer, L": ", L"", kTrait.getBuildingEraCommerceChangeArray(iI), false, false);
			}
		}
	}

	// BuildingCosts (added by Trait Workshop): "Can construct for 600 production: ...", one line for each cost
	iLast = 0;
	do
	{
		iValue = 0;
		for (iI = 0; iI < GC.getNumBuildingInfos(); iI++)
		{
			int iCost = kTrait.getBuildingProductionCost(iI);
			if (iCost > iLast && (iValue == 0 || iCost < iValue))
			{
				iValue = iCost;
			}
		}
		if (iValue > 0)
		{
			bool bFirstCost = true;
			szFirstBuffer.Format(L"%s  %s", NEWLINE, gDLL->getText("TXT_KEY_TRAIT_BUILDING_COSTS", iValue).c_str());
			for (iI = 0; iI < GC.getNumBuildingInfos(); iI++)
			{
				if (kTrait.getBuildingProductionCost(iI) == iValue)
				{
					szText = getLinkText(GC.getBuildingInfo((BuildingTypes)iI).getDescription());
					setListHelp(szHelpString, szFirstBuffer, szText, L", ", bFirstCost);
					bFirstCost = false;
				}
			}
		}
		iLast = iValue;
	}
	while (iValue > 0);

	// BonusHappinessChanges, BonusHealthChanges: "+1[happy] from Wine, Silk", as the buildings
	iLast = 0;
	for (iI = 0; iI < GC.getNumBonusInfos(); iI++)
	{
		iValue = kTrait.getBonusHappinessChange(iI);
		if (iValue != 0)
		{
			szFirstBuffer.Format(L"%s  %s", NEWLINE, gDLL->getText("TXT_KEY_BUILDING_HEALTH_HAPPINESS_CHANGE", abs(iValue), ((iValue > 0) ? gDLL->getSymbolID(HAPPY_CHAR) : gDLL->getSymbolID(UNHAPPY_CHAR))).c_str());
			szText = getLinkText(GC.getBonusInfo((BonusTypes)iI).getDescription());
			setListHelp(szHelpString, szFirstBuffer, szText, L", ", (iValue != iLast));
			iLast = iValue;
		}
	}

	iLast = 0;
	for (iI = 0; iI < GC.getNumBonusInfos(); iI++)
	{
		iValue = kTrait.getBonusHealthChange(iI);
		if (iValue != 0)
		{
			szFirstBuffer.Format(L"%s  %s", NEWLINE, gDLL->getText("TXT_KEY_BUILDING_HEALTH_HAPPINESS_CHANGE", abs(iValue), ((iValue > 0) ? gDLL->getSymbolID(HEALTHY_CHAR) : gDLL->getSymbolID(UNHEALTHY_CHAR))).c_str());
			szText = getLinkText(GC.getBonusInfo((BonusTypes)iI).getDescription());
			setListHelp(szHelpString, szFirstBuffer, szText, L", ", (iValue != iLast));
			iLast = iValue;
		}
	}

	// iBonusStackLimit: "The happiness and health of a resource count for up to 2 copies"
	if (kTrait.getBonusStackLimit() == -1)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_BONUS_STACK_NO_LIMIT"));
	}
	else if (kTrait.getBonusStackLimit() > 1)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_BONUS_STACK_LIMIT", kTrait.getBonusStackLimit()));
	}

	// Trade routes and defense: the building text keys
	appendTraitValueLine(szHelpString, "TXT_KEY_BUILDING_COASTAL_TRADE_ROUTES", kTrait.getCoastalTradeRoutes());
	appendTraitValueLine(szHelpString, "TXT_KEY_BUILDING_TRADE_ROUTE_MOD", kTrait.getTradeRouteModifier());
	appendTraitValueLine(szHelpString, "TXT_KEY_BUILDING_FOREIGN_TRADE_ROUTE_MOD", kTrait.getForeignTradeRouteModifier());
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_TRADE_ROUTE_CULTURE", kTrait.getTradeRouteCulturePercent());
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_TRADE_ROUTE_CULTURE_TO_CAPITAL", kTrait.getTradeRouteCultureToCapitalPercent());
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_KEEP_TRADE_ROUTES_DURING_WAR", kTrait.isKeepTradeRoutesDuringWar());
	appendTransitTradeLines(szHelpString, kTrait);	// TransitTrade
	appendIncomingTradeRoutesLines(szHelpString, kTrait);	// IncomingTradeRoutes
	appendTraitValueLine(szHelpString, "TXT_KEY_BUILDING_DEFENSE_MOD_ALL_CITIES", kTrait.getAllCityDefense());

	if (kTrait.getBombardDefense() != 0)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_BUILDING_BOMBARD_DEFENSE_MOD", -kTrait.getBombardDefense()));
	}

	appendTraitValueLine(szHelpString, "TXT_KEY_BUILDING_ESPIONAGE_DEFENSE_MOD", kTrait.getEspionageDefense());
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_STOCK_ESPIONAGE_BEFORE_CONTACT", kTrait.isStockEspionageBeforeContact());

	// The world size of the game, also on the screens before a game, where it may not be set yet
	WorldSizeTypes eWorldSize = GC.getMapINLINE().getWorldSize();

	// Cities and population: the civic and building text keys
	iValue = kTrait.getLargestCityHappiness();
	if (iValue != 0)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_CIVIC_LARGEST_CITIES_HAPPINESS", abs(iValue), ((iValue > 0) ? gDLL->getSymbolID(HAPPY_CHAR) : gDLL->getSymbolID(UNHAPPY_CHAR)), ((eWorldSize != NO_WORLDSIZE) ? GC.getWorldInfo(eWorldSize).getTargetNumCities() : 0)));
	}

	iValue = kTrait.getHappyPerMilitaryUnit();
	if (iValue != 0)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_CIVIC_UNIT_HAPPINESS", abs(iValue), ((iValue > 0) ? gDLL->getSymbolID(HAPPY_CHAR) : gDLL->getSymbolID(UNHAPPY_CHAR))));
	}

	appendTraitFlagLine(szHelpString, "TXT_KEY_CIVIC_NO_POP_UNHEALTHY", kTrait.isNoUnhealthyPopulation());
	appendTraitFlagLine(szHelpString, "TXT_KEY_CIVIC_NO_BUILDING_UNHEALTHY", kTrait.isBuildingOnlyHealthy());

	appendTraitValueLine(szHelpString, "TXT_KEY_BUILDING_STORES_FOOD", kTrait.getFoodKept());
	// FoodSharing (added by Trait Workshop)
	if (kTrait.getFoodSharingPercent() != 0 || kTrait.getFoodSharingCappedPercent() != 0)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_FOOD_SHARING", kTrait.getFoodSharingPercent()));
		if (kTrait.getFoodSharingCappedPercent() != kTrait.getFoodSharingPercent())
		{
			appendTraitLine(szHelpString, CvWString(L"  ") + gDLL->getText("TXT_KEY_TRAIT_FOOD_SHARING_CAPPED", kTrait.getFoodSharingCappedPercent()));
		}
		if (kTrait.getFoodSharingDeliveryBonus() > 0)
		{
			appendTraitLine(szHelpString, CvWString(L"  ") + gDLL->getText("TXT_KEY_TRAIT_FOOD_SHARING_BONUS", kTrait.getFoodSharingDeliveryBonus()));
		}
	}

	// FreeBonuses, BonusProductionModifiers, CommerceHappinesses, CommerceHealths: the building text keys
	for (iI = 0; iI < GC.getNumBonusInfos(); iI++)
	{
		if (kTrait.getFreeBonus(iI) != 0)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_BUILDING_PROVIDES", kTrait.getFreeBonus(iI), GC.getBonusInfo((BonusTypes)iI).getTextKeyWide(), GC.getBonusInfo((BonusTypes)iI).getChar()));
		}
	}

	for (iI = 0; iI < GC.getNumBonusInfos(); iI++)
	{
		if (kTrait.getBonusProductionModifier(iI) != 0)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_BONUS_PRODUCTION", kTrait.getBonusProductionModifier(iI), GC.getBonusInfo((BonusTypes)iI).getTextKeyWide()));
		}

		if (kTrait.getBonusWonderProductionModifier(iI) != 0)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_BONUS_WONDER_PRODUCTION", kTrait.getBonusWonderProductionModifier(iI), GC.getBonusInfo((BonusTypes)iI).getTextKeyWide()));
		}
	}

	for (iI = 0; iI < NUM_COMMERCE_TYPES; iI++)
	{
		iValue = kTrait.getCommerceHappiness(iI);
		if (iValue != 0)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_BUILDING_PER_LEVEL", ((iValue > 0) ? gDLL->getSymbolID(HAPPY_CHAR) : gDLL->getSymbolID(UNHAPPY_CHAR)), abs(100 / iValue), GC.getCommerceInfo((CommerceTypes)iI).getChar()));
		}

		iValue = kTrait.getCommerceHealth(iI);
		if (iValue != 0)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_BUILDING_PER_LEVEL", ((iValue > 0) ? gDLL->getSymbolID(HEALTHY_CHAR) : gDLL->getSymbolID(UNHEALTHY_CHAR)), abs(100 / iValue), GC.getCommerceInfo((CommerceTypes)iI).getChar()));
		}
	}

	// TerrainTrades: "Connects the trade network: Desert"
	bool bFirstTerrain = true;
	for (iI = 0; iI < GC.getNumTerrainInfos(); iI++)
	{
		if (kTrait.isTerrainTrade(iI))
		{
			szTempBuffer.Format(L"%s  %s", NEWLINE, gDLL->getText("TXT_KEY_TRAIT_TERRAIN_TRADE").c_str());
			szText = getLinkText(GC.getTerrainInfo((TerrainTypes)iI).getDescription());
			setListHelp(szHelpString, szTempBuffer.GetCString(), szText.GetCString(), L", ", bFirstTerrain);
			bFirstTerrain = false;
		}
	}

	// Unit support and maintenance: the civic and building text keys
	appendTraitValueLine(szHelpString, "TXT_KEY_CIVIC_FREE_UNITS", kTrait.getBaseFreeUnits());
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_FREE_UNITS_POPULATION", kTrait.getFreeUnitsPopulationPercent());
	appendTraitValueLine(szHelpString, "TXT_KEY_CIVIC_FREE_MILITARY_UNITS", kTrait.getBaseFreeMilitaryUnits());
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_FREE_MILITARY_UNITS_POPULATION", kTrait.getFreeMilitaryUnitsPopulationPercent());

	if (kTrait.getGoldPerUnit() != 0)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_CIVIC_SUPPORT_COSTS", kTrait.getGoldPerUnit(), GC.getCommerceInfo(COMMERCE_GOLD).getChar()));
	}

	if (kTrait.getGoldPerMilitaryUnit() != 0)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_CIVIC_MILITARY_SUPPORT_COSTS", kTrait.getGoldPerMilitaryUnit(), GC.getCommerceInfo(COMMERCE_GOLD).getChar()));
	}

	// iUnitUpkeepModifier and iUnitSupplyModifier (added by Trait Workshop)
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_UNIT_UPKEEP", kTrait.getUnitUpkeepModifier());
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_UNIT_SUPPLY", kTrait.getUnitSupplyModifier());

	if (kTrait.getCorporationMaintenanceModifier() != 0)
	{
		if (kTrait.getCorporationMaintenanceModifier() <= -100)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_CIVIC_NO_MAINT_CORPORATION"));
		}
		else
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_CIVIC_NO_MAINT_CORPORATION_MOD", kTrait.getCorporationMaintenanceModifier()));
		}
	}

	appendTraitValueLine(szHelpString, "TXT_KEY_BUILDING_MAINT_MOD", kTrait.getMaintenanceModifier());

	// Military: the civic and building text keys. The draft with the modifier of the world size, as the civics
	if (kTrait.getMaxConscript() != 0)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_CIVIC_CONSCRIPTION", (kTrait.getMaxConscript() * std::max(0, (((eWorldSize != NO_WORLDSIZE) ? GC.getWorldInfo(eWorldSize).getMaxConscriptModifier() : 0) + 100))) / 100));
	}

	// The other children of Conscription (added by Trait Workshop)
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_CONSCRIPT_POPULATION", kTrait.getConscriptPopulationModifier());
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_CONSCRIPT_MIN_POPULATION", kTrait.getConscriptMinCityPopulationChange());
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_CONSCRIPT_MIN_CULTURE", kTrait.getConscriptMinCulturePercentChange());
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_CONSCRIPT_ANGER", kTrait.getConscriptPopAngerChange());
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_CONSCRIPT_ANGER_LENGTH", kTrait.getConscriptAngerLengthPercent());

	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_NO_CONSCRIPT_EXPERIENCE_PENALTY", kTrait.isNoConscriptExperiencePenalty());
	appendTraitFlagLine(szHelpString, "TXT_KEY_CIVIC_MILITARY_FOOD", kTrait.isMilitaryFoodProduction());

	// FoodProduction (added by Trait Workshop)
	if (kTrait.getFoodProductionItems().isAny())
	{
		appendTraitLine(szHelpString, getFoodProductionText(kTrait.getFoodProductionItems()));
	}

	appendTraitValueLine(szHelpString, "TXT_KEY_BUILDING_HEAL_MOD", kTrait.getHealRateChange());

	for (iI = 0; iI < NUM_DOMAIN_TYPES; iI++)
	{
		if (kTrait.getDomainFreeExperience(iI) != 0)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_BUILDING_FREE_XP", GC.getDomainInfo((DomainTypes)iI).getTextKeyWide(), kTrait.getDomainFreeExperience(iI)));
		}

		if (kTrait.getDomainProductionModifier(iI) != 0)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_BUILDING_BUILDS_FASTER_DOMAIN", GC.getDomainInfo((DomainTypes)iI).getTextKeyWide(), kTrait.getDomainProductionModifier(iI)));
		}
	}
}

// The part of the trait help for the tags of 2026-11-19: RevealBonuses, NoTechProcesses, FreeTechs (added by Trait Workshop)
void CvGameTextMgr::parseTraitRevealAndStartEffects(CvWStringBuffer& szHelpString, TraitTypes eTrait)
{
	CvTraitInfo& kTrait = GC.getTraitInfo(eTrait);
	CvWString szTempBuffer;
	CvWString szText;
	bool bFirst;
	int iI;

	// "Reveals without the technology: Uranium"
	bFirst = true;
	for (iI = 0; iI < GC.getNumBonusInfos(); iI++)
	{
		if (kTrait.isRevealBonus(iI))
		{
			szTempBuffer.Format(L"%s  %s", NEWLINE, gDLL->getText("TXT_KEY_TRAIT_REVEAL_BONUSES").c_str());
			szText = getLinkText(GC.getBonusInfo((BonusTypes)iI).getDescription());
			setListHelp(szHelpString, szTempBuffer.GetCString(), szText.GetCString(), L", ", bFirst);
			bFirst = false;
		}
	}

	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_REVEAL_WONDER_PRODUCTION", kTrait.isRevealWonderProduction());
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_REVEAL_WAR_PLANS", kTrait.isRevealWarPlans());
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_REVEAL_HIDDEN_ATTITUDE", kTrait.isRevealHiddenAttitude());
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_LONG_COUNT_CALENDAR", kTrait.isLongCountCalendar());
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_IMPROVEMENT_UPGRADE_UNWORKED", kTrait.isImprovementUpgradeUnworked());
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_UNSETTLE_GREAT_PEOPLE", kTrait.isUnsettleGreatPeople());
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_CLAIM_LAST_RELIGION", kTrait.isClaimLastReligion());

	// StackPromotions: "Melee Units on the same plot as Sun Tzu or Great General: Combat I, Drill I", one line for each set
	for (iI = 0; iI < kTrait.getNumStackPromotionSets(); iI++)
	{
		const StackPromotionSet& kSet = kTrait.getStackPromotionSet(iI);
		CvWString szClasses;
		CvWString szCombats;
		CvWString szPromotions;
		int iJ;

		for (iJ = 0; iJ < (int)kSet.aiUnitClasses.size(); iJ++)
		{
			szClasses += ((iJ > 0) ? CvWString(gDLL->getText("TXT_KEY_OR")) : CvWString(L""));
			szClasses += GC.getUnitClassInfo((UnitClassTypes)kSet.aiUnitClasses[iJ]).getDescription();
		}

		for (iJ = 0; iJ < (int)kSet.aiUnitCombats.size(); iJ++)
		{
			szCombats += ((iJ > 0) ? L", " : L"");
			szCombats += GC.getUnitCombatInfo((UnitCombatTypes)kSet.aiUnitCombats[iJ]).getDescription();
		}
		if (szCombats.empty())
		{
			szCombats = gDLL->getText("TXT_KEY_TRAIT_STACK_PROMOTION_UNITS");
		}

		for (iJ = 0; iJ < (int)kSet.aiPromotions.size(); iJ++)
		{
			szPromotions += ((iJ > 0) ? L", " : L"");
			szPromotions += getLinkText(GC.getPromotionInfo((PromotionTypes)kSet.aiPromotions[iJ]).getDescription());
		}

		CvWString szLine = gDLL->getText("TXT_KEY_TRAIT_STACK_PROMOTION", szClasses.GetCString(), szCombats.GetCString(), szPromotions.GetCString());
		// bStackUnitsToo: " (Great General too)"
		if (kSet.bStackUnitsToo)
		{
			szLine += gDLL->getText("TXT_KEY_TRAIT_STACK_PROMOTION_UNITS_TOO", szClasses.GetCString());
		}
		// bStackHeldOnly: " (only what the source has)"
		if (kSet.bStackHeldOnly)
		{
			szLine += gDLL->getText("TXT_KEY_TRAIT_STACK_PROMOTION_HELD_ONLY", szClasses.GetCString());
		}
		appendTraitLine(szHelpString, szLine);
	}

	// Commander: the unit, the tactics that a great general becomes, and the share of the experience
	if (kTrait.isCommander())
	{
		CvWString szTactics;
		const wchar* szUnit = GC.getUnitClassInfo((UnitClassTypes)kTrait.getCommanderUnitClass()).getDescription();

		for (iI = 0; iI < kTrait.getNumCommanderTactics(); iI++)
		{
			szTactics += (szTactics.empty() ? L"" : L", ");
			szTactics += getLinkText(GC.getTraitInfo((TraitTypes)kTrait.getCommanderTactic(iI)).getDescription());
		}

		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_COMMANDER", szUnit, szTactics.GetCString()));
		if (kTrait.getCommanderMaxExperiencePerCombat() < 0)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_COMMANDER_EXPERIENCE", szUnit));
		}
		else if (kTrait.getCommanderMaxExperiencePerCombat() > 0)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_COMMANDER_EXPERIENCE_CAP", szUnit, kTrait.getCommanderMaxExperiencePerCombat()));
		}
	}

	// CombatLevel: "+5 % combat strength of all units for each great general" (or combat level), with its conditions
	if (kTrait.getCombatLevelPercent() != 0)
	{
		CvWString szLine = gDLL->getText(kTrait.isCombatLevelGreatGenerals() ? "TXT_KEY_TRAIT_COMBAT_LEVEL_GENERALS" : "TXT_KEY_TRAIT_COMBAT_LEVEL", kTrait.getCombatLevelPercent());

		if (kTrait.isCombatLevelGreatGenerals() && kTrait.isCombatLevelAfterTactics())
		{
			szLine += gDLL->getText("TXT_KEY_TRAIT_COMBAT_LEVEL_AFTER_TACTICS");
		}
		if (kTrait.isCombatLevelGreatGenerals() && kTrait.isCombatLevelNoGreatGeneralUnit())
		{
			szLine += gDLL->getText("TXT_KEY_TRAIT_COMBAT_LEVEL_NO_UNIT");
		}
		if (kTrait.getMaxCombatLevel() >= 0)
		{
			szLine += gDLL->getText("TXT_KEY_TRAIT_COMBAT_LEVEL_MAX", kTrait.getMaxCombatLevel());
		}
		appendTraitLine(szHelpString, szLine);
	}

	// UnsettleSpecialists: "Settled great people that can become units again: Confucius (settled)"
	if (!kTrait.isUnsettleGreatPeople())
	{
		bFirst = true;
		for (iI = 0; iI < (int)kTrait.getUnsettleSpecialists().size(); iI++)
		{
			szTempBuffer.Format(L"%s  %s", NEWLINE, gDLL->getText("TXT_KEY_TRAIT_UNSETTLE_SPECIALISTS").c_str());
			szText = getLinkText(GC.getSpecialistInfo((SpecialistTypes)kTrait.getUnsettleSpecialists()[iI]).getDescription());
			setListHelp(szHelpString, szTempBuffer.GetCString(), szText.GetCString(), L", ", bFirst);
			bFirst = false;
		}
	}

	// GreatPeopleHurry: "Click the great people bar of a city to buy the missing points for 3 gold each: Great Artist at
	// once", or without UnitClassType "...: a great person by the shares of the city"
	if (kTrait.getGreatPeopleHurryGold() > 0)
	{
		if (kTrait.getGreatPeopleHurryUnitClass() != NO_UNITCLASS)
		{
			szText = getLinkText(GC.getUnitClassInfo((UnitClassTypes)kTrait.getGreatPeopleHurryUnitClass()).getDescription());
		}
		else
		{
			szText = gDLL->getText("TXT_KEY_GREAT_PEOPLE_HURRY_BY_SHARES");
		}
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_GREAT_PEOPLE_HURRY", kTrait.getGreatPeopleHurryGold(), szText.GetCString()));
	}

	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_IGNORE_EVENTS", kTrait.isIgnoreEvents());

	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_AVOID_BAD_EVENTS", kTrait.isAvoidBadEvents());

	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_EVENT_CHANCE_CHANGE", kTrait.getEventChanceChange());

	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_EVENT_CHANCE_PERCENT", kTrait.getEventChancePercent());

	if (kTrait.isNoFirstEventDelay())
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_NO_FIRST_EVENT_DELAY", GC.getDefineINT("FIRST_EVENT_DELAY_TURNS")));
	}

	// Deals
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_DEAL_BUY_CITIES", kTrait.isBuyCities());

	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_DEAL_CITY_VALUE_MODIFIER", kTrait.getDealCityValueModifier());
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_DEAL_GOLD_LIMIT_MODIFIER", kTrait.getDealGoldLimitModifier());
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_DEAL_GOLD_VALUE_MODIFIER", kTrait.getDealGoldValueModifier());
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_DEAL_REEXPORT", kTrait.isReexport());

	// iInflationModifier (added by Trait Workshop)
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_INFLATION_MODIFIER", kTrait.getInflationModifier());

	// LendLease
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_LEND_LEASE", kTrait.isLendLease());
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_LEND_LEASE_RESEARCH_PERCENT", kTrait.getLendLeaseResearchPercent());
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_LEND_LEASE_GOLD_PERCENT", kTrait.getLendLeaseGoldPercent());
	if (kTrait.getLendLeaseAttitudeChange() != 0)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_LEND_LEASE_ATTITUDE", kTrait.getLendLeaseAttitudeChange(), ((kTrait.getLendLeaseAttitudeLimit() <= 0 || kTrait.getLendLeaseAttitudeLimit() > 4) ? 4 : kTrait.getLendLeaseAttitudeLimit())));
	}
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_LEND_LEASE_OPEN_BORDERS_ONLY", kTrait.isLendLeaseOpenBordersOnly());
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_LEND_LEASE_MILITARY_ONLY", kTrait.isLendLeaseMilitaryOnly());

	// "Can build without the technology: Research"
	bFirst = true;
	for (iI = 0; iI < GC.getNumProcessInfos(); iI++)
	{
		if (kTrait.isNoTechProcess(iI))
		{
			szTempBuffer.Format(L"%s  %s", NEWLINE, gDLL->getText("TXT_KEY_TRAIT_NO_TECH_PROCESSES").c_str());
			setListHelp(szHelpString, szTempBuffer.GetCString(), GC.getProcessInfo((ProcessTypes)iI).getDescription(), L", ", bFirst);
			bFirst = false;
		}
	}

	// "Starts with: The Wheel, Bronze Working"
	bFirst = true;
	for (iI = 0; iI < GC.getNumTechInfos(); iI++)
	{
		if (kTrait.isFreeTech(iI))
		{
			szTempBuffer.Format(L"%s  %s", NEWLINE, gDLL->getText("TXT_KEY_TRAIT_FREE_TECHS").c_str());
			szText = getLinkText(GC.getTechInfo((TechTypes)iI).getDescription());
			setListHelp(szHelpString, szTempBuffer.GetCString(), szText.GetCString(), L", ", bFirst);
			bFirst = false;
		}
	}

	parseTraitExplorationRewards(szHelpString, eTrait);
}

// ExplorationRewards (added by Trait Workshop): "Each 10 water plots revealed: +1 gold", one line per entry, then one note with a
// link to the concept of the regions
void CvGameTextMgr::parseTraitExplorationRewards(CvWStringBuffer& szHelpString, TraitTypes eTrait)
{
	static const char* aszPlotKeys[NUM_EXPLORE_PLOT_TYPES] =
	{
		"TXT_KEY_EXPLORE_PLOT_WATER",
		"TXT_KEY_EXPLORE_PLOT_HOME",
		"TXT_KEY_EXPLORE_PLOT_OVERSEAS_OLD_WORLD",
		"TXT_KEY_EXPLORE_PLOT_OVERSEAS_NEW_WORLD",
	};
	CvTraitInfo& kTrait = GC.getTraitInfo(eTrait);
	CvWString szAmount;
	CvWString szText;
	int iPlotType;
	int iCommerce;
	int iPercent;
	int iPlots;
	int iI;

	// bOverseasByLandmass (added by Trait Workshop)
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_OVERSEAS_BY_LANDMASS", kTrait.isOverseasByLandmass());

	if (kTrait.getNumExplorationRewards() <= 0)
	{
		return;
	}

	for (iI = 0; iI < kTrait.getNumExplorationRewards(); iI++)
	{
		iPlotType = kTrait.getExplorationRewardPlotType(iI);
		iCommerce = kTrait.getExplorationRewardCommerceType(iI);
		iPercent = kTrait.getExplorationRewardPercent(iI);
		if (iPlotType < 0 || iPlotType >= NUM_EXPLORE_PLOT_TYPES || iCommerce < 0 || iCommerce >= NUM_COMMERCE_TYPES || iPercent <= 0)
		{
			continue;
		}

		// 10 -> each 10 plots +1; 250 -> each plot +2.5; 30 -> each plot +0.3
		if ((100 % iPercent) == 0)
		{
			iPlots = 100 / iPercent;
			szAmount = L"1";
		}
		else
		{
			iPlots = 1;
			if ((iPercent % 10) == 0)
			{
				szAmount.Format(L"%d.%d", iPercent / 100, (iPercent % 100) / 10);
			}
			else
			{
				szAmount.Format(L"%d.%02d", iPercent / 100, iPercent % 100);
			}
		}
		if ((iPercent % 100) == 0)
		{
			szAmount.Format(L"%d", iPercent / 100);
		}

		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_EXPLORATION_REWARD", gDLL->getText(aszPlotKeys[iPlotType]).GetCString(), iPlots, szAmount.GetCString(), GC.getCommerceInfo((CommerceTypes)iCommerce).getChar()));
	}

	szText = getLinkText(gDLL->getText("TXT_KEY_CONCEPT_REGIONS").GetCString());
	appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_EXPLORATION_REWARD_NOTE", szText.GetCString()));
}

static bool isTypeInList(const std::vector<int>& aiTypes, int iType)
{
	return (std::find(aiTypes.begin(), aiTypes.end(), iType) != aiTypes.end());
}

// The name of an espionage mission for the trait help, with the resources of SmuggleBonuses: "Smuggle Resource (Silk, Dye)"
// (added by Trait Workshop)
static CvWString getEspionageMissionText(const CvEspionageMissionInfo& kMission)
{
	const std::vector<int>& aiBonuses = kMission.getSmuggleBonusesVector();
	CvWString szMission = kMission.getDescription();
	CvWString szBonuses;
	int iI;

	for (iI = 0; iI < (int)aiBonuses.size(); iI++)
	{
		if (iI > 0)
		{
			szBonuses += L", ";
		}
		szBonuses += getLinkText(GC.getBonusInfo((BonusTypes)aiBonuses[iI]).getDescription());
	}

	if (!szBonuses.empty())
	{
		szMission += gDLL->getText("TXT_KEY_TRAIT_MISSION_SMUGGLES", szBonuses.GetCString());
	}

	return szMission;
}

// BuyCity of an espionage mission for the trait help: "Bribe City: ..." (added by Trait Workshop)
static void appendBuyCityLines(CvWStringBuffer& szHelpString, const CvEspionageMissionInfo& kMission)
{
	if (kMission.getBuyCityCostFactor() <= 0)
	{
		return;
	}

	if (kMission.isBuyCityArmy())
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_BUY_CITY_ARMY", kMission.getTextKeyWide()));
	}

	if (kMission.isBuyCityNoCapital())
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_BUY_CITY_NO_CAPITAL", kMission.getTextKeyWide()));
	}

	if (kMission.getBuyCityCostPerPopulation() != 0)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_BUY_CITY_COST_POPULATION", kMission.getTextKeyWide(), kMission.getBuyCityCostPerPopulation()));
	}

	if (kMission.getBuyCityCostPerDefender() != 0)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_BUY_CITY_COST_DEFENDER", kMission.getTextKeyWide(), kMission.getBuyCityCostPerDefender()));
	}
}

// The part of the trait help for PrereqOrTraits and DisableTraits of the espionage missions and PrereqOrTraits of the
// processes (added by Trait Workshop)
void CvGameTextMgr::parseTraitEspionageMissions(CvWStringBuffer& szHelpString, TraitTypes eTrait)
{
	CvWString szTempBuffer;
	CvWString szProcess;
	bool bFirst;
	int iI;
	int iJ;

	// "Unique process: Espionage (100% of the production into espionage)"
	bFirst = true;
	for (iI = 0; iI < GC.getNumProcessInfos(); iI++)
	{
		CvProcessInfo& kProcess = GC.getProcessInfo((ProcessTypes)iI);
		if (isTypeInList(kProcess.getPrereqOrTraitsVector(), eTrait))
		{
			szProcess = kProcess.getDescription();
			for (iJ = 0; iJ < NUM_COMMERCE_TYPES; iJ++)
			{
				if (kProcess.getProductionToCommerceModifier(iJ) != 0)
				{
					szProcess += gDLL->getText("TXT_KEY_TRAIT_PROCESS_CONVERTS", kProcess.getProductionToCommerceModifier(iJ), GC.getYieldInfo(YIELD_PRODUCTION).getChar(), GC.getCommerceInfo((CommerceTypes)iJ).getChar());
				}
			}
			szProcess += getProcessTransferText((ProcessTypes)iI);
			szTempBuffer.Format(L"%s  %s", NEWLINE, gDLL->getText("TXT_KEY_TRAIT_UNIQUE_PROCESSES").c_str());
			setListHelp(szHelpString, szTempBuffer.GetCString(), szProcess.GetCString(), L", ", bFirst);
			bFirst = false;
		}
	}

	// "Espionage missions: Assassinate a Great Person"
	bFirst = true;
	for (iI = 0; iI < GC.getNumEspionageMissionInfos(); iI++)
	{
		CvEspionageMissionInfo& kMission = GC.getEspionageMissionInfo((EspionageMissionTypes)iI);
		if (isTypeInList(kMission.getPrereqOrTraitsVector(), eTrait) && !isTypeInList(kMission.getDisableTraitsVector(), eTrait) && kMission.getCost() != -1)
		{
			szTempBuffer.Format(L"%s  %s", NEWLINE, gDLL->getText("TXT_KEY_TRAIT_ENABLED_ESPIONAGE_MISSIONS").c_str());
			setListHelp(szHelpString, szTempBuffer.GetCString(), getEspionageMissionText(kMission).GetCString(), L", ", bFirst);
			bFirst = false;
		}
	}
	for (iI = 0; iI < GC.getNumEspionageMissionInfos(); iI++)
	{
		if (isTypeInList(GC.getEspionageMissionInfo((EspionageMissionTypes)iI).getPrereqOrTraitsVector(), eTrait))
		{
			appendBuyCityLines(szHelpString, GC.getEspionageMissionInfo((EspionageMissionTypes)iI));
		}
	}

	// "Cannot do the espionage missions: Poison Water"
	bFirst = true;
	for (iI = 0; iI < GC.getNumEspionageMissionInfos(); iI++)
	{
		CvEspionageMissionInfo& kMission = GC.getEspionageMissionInfo((EspionageMissionTypes)iI);
		if (isTypeInList(kMission.getDisableTraitsVector(), eTrait) && kMission.getCost() != -1)
		{
			szTempBuffer.Format(L"%s  %s", NEWLINE, gDLL->getText("TXT_KEY_TRAIT_DISABLED_ESPIONAGE_MISSIONS").c_str());
			setListHelp(szHelpString, szTempBuffer.GetCString(), kMission.getDescription(), L", ", bFirst);
			bFirst = false;
		}
	}
}

void CvGameTextMgr::parseTraitUniqueImprovements(CvWStringBuffer& szHelpString, TraitTypes eTrait)
{
	CvTraitInfo& kTrait = GC.getTraitInfo(eTrait);
	CvWString szTempBuffer;
	CvWString szText;
	BuildTypes eRiverBuild = NO_BUILD;
	int iI, iJ;

	// PrereqOrTraits of the builds: "Unique improvement: Terrace", "Unique improvement: Terrace (replaces Farm)" (added by
	// Trait Workshop). Builds digging a river (RiverEdge, one per direction) make one line together below.
	for (iI = 0; iI < GC.getNumBuildInfos(); ++iI)
	{
		CvBuildInfo& kBuild = GC.getBuildInfo((BuildTypes)iI);

		for (iJ = 0; iJ < kBuild.getNumPrereqOrTraits(); ++iJ)
		{
			if (kBuild.getPrereqOrTraits(iJ) == eTrait && kBuild.getRiverEdge() != NO_DIRECTION)
			{
				if (eRiverBuild == NO_BUILD)
				{
					eRiverBuild = (BuildTypes)iI;
				}
				break;
			}

			if (kBuild.getPrereqOrTraits(iJ) == eTrait)
			{
				szText = getLinkText(getBuildResultDescription(kBuild));
				if (kBuild.getReplacedBuild() != NO_BUILD)
				{
					CvWString szReplaced;
					szReplaced = getLinkText(getBuildResultDescription(GC.getBuildInfo((BuildTypes)kBuild.getReplacedBuild())));
					szTempBuffer.Format(L"%s  %c%s", NEWLINE, gDLL->getSymbolID(BULLET_CHAR), gDLL->getText("TXT_KEY_TRAIT_UNIQUE_IMPROVEMENT_REPLACES", szText.GetCString(), szReplaced.GetCString()).c_str());
				}
				else
				{
					szTempBuffer.Format(L"%s  %c%s", NEWLINE, gDLL->getSymbolID(BULLET_CHAR), gDLL->getText("TXT_KEY_TRAIT_UNIQUE_IMPROVEMENT", szText.GetCString()).c_str());
				}
				szHelpString.append(szTempBuffer);
				break;
			}
		}
	}

	// DisableTraits of the builds: "Cannot build: Cottage, Forest Preserve" (added by Trait Workshop)
	bool bFirstDisabledBuild = true;
	for (iI = 0; iI < GC.getNumBuildInfos(); ++iI)
	{
		if (isTypeInList(GC.getBuildInfo((BuildTypes)iI).getDisableTraitsVector(), eTrait))
		{
			szTempBuffer.Format(L"%s  %s", NEWLINE, gDLL->getText("TXT_KEY_TRAIT_DISABLED_BUILDS").c_str());
			szText = getLinkText(getBuildResultDescription(GC.getBuildInfo((BuildTypes)iI)));
			setListHelp(szHelpString, szTempBuffer.GetCString(), szText.GetCString(), L", ", bFirstDisabledBuild);
			bFirstDisabledBuild = false;
		}
	}

	// "Workers can dig rivers (Engineering)"
	if (eRiverBuild != NO_BUILD)
	{
		TechTypes eTech = (TechTypes)GC.getBuildInfo(eRiverBuild).getTechPrereq();
		if (eTech != NO_TECH)
		{
			szText = getLinkText(GC.getTechInfo(eTech).getDescription());
			szTempBuffer.Format(L"%s  %c%s", NEWLINE, gDLL->getSymbolID(BULLET_CHAR), gDLL->getText("TXT_KEY_TRAIT_DIG_RIVER_TECH", szText.GetCString()).c_str());
		}
		else
		{
			szTempBuffer.Format(L"%s  %c%s", NEWLINE, gDLL->getSymbolID(BULLET_CHAR), gDLL->getText("TXT_KEY_TRAIT_DIG_RIVER").c_str());
		}
		szHelpString.append(szTempBuffer);
	}
}

void CvGameTextMgr::parseTraitFeatureAndObsolescenceEffects(CvWStringBuffer& szHelpString, TraitTypes eTrait, CivilizationTypes eCivilization)
{
	CvTraitInfo& kTrait = GC.getTraitInfo(eTrait);
	CvWString szTempBuffer;
	CvWString szText;
	int iI, iJ;

	// MaintainFeatures: "Improvements keep: Forest, Jungle"
	bool bFirstFeature = true;
	for (iI = 0; iI < GC.getNumFeatureInfos(); ++iI)
	{
		if (kTrait.isMaintainFeatures(iI))
		{
			szTempBuffer.Format(L"%s  %s", NEWLINE, gDLL->getText("TXT_KEY_TRAIT_MAINTAIN_FEATURES").c_str());
			szText = getLinkText(GC.getFeatureInfo((FeatureTypes)iI).getDescription());
			setListHelp(szHelpString, szTempBuffer.GetCString(), szText.GetCString(), L", ", bFirstFeature);
			bFirstFeature = false;
		}
	}

	// FeatureRoutes: "Counts as Road in our territory (movement and trade network): Forest, Jungle", a line for each
	// route type
	for (iJ = 0; iJ < GC.getNumRouteInfos(); ++iJ)
	{
		bFirstFeature = true;
		for (iI = 0; iI < GC.getNumFeatureInfos(); ++iI)
		{
			if (kTrait.getFeatureRouteType(iI) == iJ)
			{
				szTempBuffer.Format(L"%s  %s", NEWLINE, gDLL->getText("TXT_KEY_TRAIT_FEATURE_ROUTES", GC.getRouteInfo((RouteTypes)iJ).getTextKeyWide()).c_str());
				szText = getLinkText(GC.getFeatureInfo((FeatureTypes)iI).getDescription());
				setListHelp(szHelpString, szTempBuffer.GetCString(), szText.GetCString(), L", ", bFirstFeature);
				bFirstFeature = false;
			}
		}
	}

	// TerritoryRoutes (added by Trait Workshop): "Builds Road on the plots that become ours: Hills", a line for each route type
	for (iJ = 0; iJ < GC.getNumRouteInfos(); ++iJ)
	{
		bFirstFeature = true;
		for (iI = 0; iI < GC.getNumTerrainInfos(); ++iI)
		{
			if (kTrait.getTerritoryRouteType(iI) == iJ)
			{
				szTempBuffer.Format(L"%s  %s", NEWLINE, gDLL->getText("TXT_KEY_TRAIT_TERRITORY_ROUTES", GC.getRouteInfo((RouteTypes)iJ).getTextKeyWide()).c_str());
				setListHelp(szHelpString, szTempBuffer.GetCString(), GC.getTerrainInfo((TerrainTypes)iI).getDescription(), L", ", bFirstFeature);
				bFirstFeature = false;
			}
		}
	}

	// bIgnoreBuildingObsolescence: "Buildings never become obsolete". Otherwise NoObsoleteBuildingClasses and
	// NoObsoleteSpecialBuildings: "Never obsolete: Castle, Monastery" (the buildings of the civilization)
	if (kTrait.isIgnoreBuildingObsolescence())
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_IGNORE_BUILDING_OBSOLESCENCE"));
	}
	else
	{
		bool bFirstBuilding = true;
		for (iI = 0; iI < GC.getNumBuildingClassInfos(); ++iI)
		{
			if (kTrait.isNoObsoleteBuildingClass(iI))
			{
				BuildingTypes eLoopBuilding = NO_BUILDING;
				if (eCivilization != NO_CIVILIZATION)
				{
					eLoopBuilding = (BuildingTypes)GC.getCivilizationInfo(eCivilization).getCivilizationBuildings(iI);
				}
				if (eLoopBuilding == NO_BUILDING)
				{
					eLoopBuilding = (BuildingTypes)GC.getBuildingClassInfo((BuildingClassTypes)iI).getDefaultBuildingIndex();
				}

				if (eLoopBuilding != NO_BUILDING)
				{
					szTempBuffer.Format(L"%s  %s", NEWLINE, gDLL->getText("TXT_KEY_TRAIT_NO_OBSOLETE_BUILDINGS").c_str());
					szText = getLinkText(GC.getBuildingInfo(eLoopBuilding).getDescription());
					setListHelp(szHelpString, szTempBuffer.GetCString(), szText.GetCString(), L", ", bFirstBuilding);
					bFirstBuilding = false;
				}
			}
		}

		// Special buildings have no Civilopedia page: no link
		for (iI = 0; iI < GC.getNumSpecialBuildingInfos(); ++iI)
		{
			if (kTrait.isNoObsoleteSpecialBuilding(iI))
			{
				szTempBuffer.Format(L"%s  %s", NEWLINE, gDLL->getText("TXT_KEY_TRAIT_NO_OBSOLETE_BUILDINGS").c_str());
				setListHelp(szHelpString, szTempBuffer.GetCString(), GC.getSpecialBuildingInfo((SpecialBuildingTypes)iI).getDescription(), L", ", bFirstBuilding);
				bFirstBuilding = false;
			}
		}
	}

	// bIgnoreBonusObsolescence: "Resources never become obsolete". Otherwise NoObsoleteBonuses: "Never obsolete: Fur, Ivory"
	if (kTrait.isIgnoreBonusObsolescence())
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_IGNORE_BONUS_OBSOLESCENCE"));
	}
	else
	{
		bool bFirstBonus = true;
		for (iI = 0; iI < GC.getNumBonusInfos(); ++iI)
		{
			if (kTrait.isNoObsoleteBonus(iI))
			{
				szTempBuffer.Format(L"%s  %s", NEWLINE, gDLL->getText("TXT_KEY_TRAIT_NO_OBSOLETE_BONUSES").c_str());
				szText = getLinkText(GC.getBonusInfo((BonusTypes)iI).getDescription());
				setListHelp(szHelpString, szTempBuffer.GetCString(), szText.GetCString(), L", ", bFirstBonus);
				bFirstBonus = false;
			}
		}
	}
}

// BuildingEffects (added by Trait Workshop): the lines of the buildings that the trait gives to all the cities or to the player, with the
// text keys of the building help
void CvGameTextMgr::parseTraitBuildingEffects(CvWStringBuffer& szHelpString, TraitTypes eTrait)
{
	CvTraitInfo& kTrait = GC.getTraitInfo(eTrait);
	CvWString szTempBuffer;

	if (kTrait.getAnarchyModifier() == -100)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_BUILDING_NO_ANARCHY"));
	}
	else if (kTrait.getAnarchyModifier() != 0)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_BUILDING_ANARCHY_MOD", kTrait.getAnarchyModifier()));
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_BUILDING_ANARCHY_TIMER_MOD", kTrait.getAnarchyModifier()));
	}

	if (kTrait.getAirlift() > 0)
	{
		// the limits (added by Trait Workshop): "only between Coastal Cities, at most 10 plots, not across an ocean before Astronomy"
		CvWString szLimits;

		if (!kTrait.getAirliftCityCondition().isEmpty())
		{
			szLimits += gDLL->getText("TXT_KEY_TRAIT_AIRLIFT_CONDITION", getCityConditionNames(kTrait.getAirliftCityCondition()).GetCString());
		}
		if (kTrait.getAirliftRange() > 0)
		{
			szLimits += (szLimits.empty() ? CvWString(L"") : gDLL->getText("TXT_KEY_TRAIT_AIRLIFT_SEPARATOR")) + gDLL->getText("TXT_KEY_TRAIT_AIRLIFT_RANGE", kTrait.getAirliftRange());
		}
		if (kTrait.isAirliftNoOcean())
		{
			szLimits += (szLimits.empty() ? CvWString(L"") : gDLL->getText("TXT_KEY_TRAIT_AIRLIFT_SEPARATOR"));
			if (kTrait.getAirliftOceanTech() != NO_TECH)
			{
				szLimits += gDLL->getText("TXT_KEY_TRAIT_AIRLIFT_OCEAN_TECH", GC.getTechInfo((TechTypes)kTrait.getAirliftOceanTech()).getTextKeyWide());
			}
			else
			{
				szLimits += gDLL->getText("TXT_KEY_TRAIT_AIRLIFT_NO_OCEAN");
			}
		}

		if (szLimits.empty())
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_BUILDING_AIRLIFT", kTrait.getAirlift()));
		}
		else
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_AIRLIFT_LIMITED", kTrait.getAirlift(), szLimits.GetCString()));
		}
	}
	appendTraitValueLine(szHelpString, "TXT_KEY_BUILDING_AIR_UNIT_CAPACITY", kTrait.getAirUnitCapacity());
	appendTraitValueLine(szHelpString, "TXT_KEY_BUILDING_HURRY_ANGER_MOD", kTrait.getHurryAngerModifier());
	appendTraitFlagLine(szHelpString, "TXT_KEY_PROJECT_ENABLES_NUKES", kTrait.isAllowsNukes());
	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_NUKE_IMMUNE_BUILDINGS", kTrait.isNukeImmuneBuildings());
	appendTraitValueLine(szHelpString, "TXT_KEY_BUILDING_SPACESHIP_MOD_ALL_CITIES", kTrait.getGlobalSpaceProductionModifier());

	szTempBuffer.Format(L"%s  %c", NEWLINE, gDLL->getSymbolID(BULLET_CHAR));
	if (kTrait.getGlobalSeaPlotYieldChangeArray() != NULL)
	{
		setYieldChangeHelp(szHelpString, szTempBuffer, L"", L" " + gDLL->getText("TXT_KEY_BUILDING_WATER_PLOTS_ALL_CITIES"), kTrait.getGlobalSeaPlotYieldChangeArray(), false, false);
	}
}

// Spaceship (added by Trait Workshop): the lines of the launch of the spaceship (the turns to arrive, the chance of success)
void CvGameTextMgr::parseTraitSpaceship(CvWStringBuffer& szHelpString, TraitTypes eTrait)
{
	CvTraitInfo& kTrait = GC.getTraitInfo(eTrait);

	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_LAUNCH_DELAY", kTrait.getLaunchDelayPercent());
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_LAUNCH_SUCCESS", kTrait.getLaunchSuccessChange());
}

// CivicRules (added by Trait Workshop): the lines of the civics that the trait gives to the player, with the text keys of the civic help
void CvGameTextMgr::parseTraitCivicRuleEffects(CvWStringBuffer& szHelpString, TraitTypes eTrait)
{
	CvTraitInfo& kTrait = GC.getTraitInfo(eTrait);
	int iI;

	for (iI = 0; iI < NUM_TRAIT_CIVIC_RULE_TYPES; iI++)
	{
		appendTraitFlagLine(szHelpString, getTraitCivicRuleTextKey((TraitCivicRuleTypes)iI), kTrait.isCivicRule((TraitCivicRuleTypes)iI));
	}
}

// Conquest/Knowledge (added by Trait Workshop)
void CvGameTextMgr::parseTraitConquestKnowledge(CvWStringBuffer& szHelpString, TraitTypes eTrait)
{
	const CvTraitInfo& kTrait = GC.getTraitInfo(eTrait);
	CvWString szResearch;

	if (!kTrait.isConquestKnowledge())
	{
		return;
	}

	if (kTrait.getConquestScaledResearchPerPopulation() != 0)
	{
		szResearch += gDLL->getText("TXT_KEY_TRAIT_CONQUEST_RESEARCH_POPULATION", kTrait.getConquestScaledResearchPerPopulation());
	}
	if (kTrait.getConquestResearchBuildingCostPercent() != 0)
	{
		szResearch += (szResearch.empty() ? L"" : L", ");
		szResearch += gDLL->getText("TXT_KEY_TRAIT_CONQUEST_RESEARCH_BUILDINGS", kTrait.getConquestResearchBuildingCostPercent());
	}
	if (kTrait.getConquestResearchCulturePercent() != 0)
	{
		szResearch += (szResearch.empty() ? L"" : L", ");
		szResearch += gDLL->getText("TXT_KEY_TRAIT_CONQUEST_RESEARCH_CULTURE", kTrait.getConquestResearchCulturePercent());
	}

	appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_CONQUEST_TECH", kTrait.isConquestTech());

	if (!szResearch.empty())
	{
		appendTraitLine(szHelpString, gDLL->getText((kTrait.isConquestTech() ? "TXT_KEY_TRAIT_CONQUEST_RESEARCH_INSTEAD" : "TXT_KEY_TRAIT_CONQUEST_RESEARCH"), szResearch.GetCString()));
	}

	if (kTrait.isConquestTech())
	{
		appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_CONQUEST_TECH_BARBARIANS", kTrait.isConquestTechFromBarbarians());
		appendTraitFlagLine(szHelpString, "TXT_KEY_TRAIT_CONQUEST_NO_TECH_BARBARIANS", !kTrait.isConquestTechFromBarbarians() && !szResearch.empty());
	}
}

// Siege (added by Trait Workshop)
void CvGameTextMgr::parseTraitSiege(CvWStringBuffer& szHelpString, TraitTypes eTrait)
{
	const CvTraitInfo& kTrait = GC.getTraitInfo(eTrait);

	if (!kTrait.isSiege())
	{
		return;
	}

	appendTraitLine(szHelpString, (kTrait.getSiegeMaxGap() > 0) ? gDLL->getText("TXT_KEY_TRAIT_SIEGE", kTrait.getSiegeMaxGap() + 1) : gDLL->getText("TXT_KEY_TRAIT_SIEGE_FULL"));

	if (kTrait.getSiegeFoodPercent() > 0)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_SIEGE_FOOD", kTrait.getSiegeFoodPercent()));
	}
	else
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_SIEGE_NO_FOOD"));
	}

	if (kTrait.getSiegeGarrisonDamage() > 0)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_SIEGE_GARRISON_DAMAGE", kTrait.getSiegeGarrisonDamage()));
	}

	if (kTrait.getSiegeSurrenderTurns() > 0)
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_SIEGE_SURRENDER", kTrait.getSiegeScaledSurrenderTurns()));
	}
}

// RuleChanges (added by Trait Workshop): the value of each constant with this trait alone, and the normal one
void CvGameTextMgr::parseTraitRuleChanges(CvWStringBuffer& szHelpString, TraitTypes eTrait)
{
	CvTraitInfo& kTrait = GC.getTraitInfo(eTrait);
	int iI;

	for (iI = 0; iI < NUM_TRAIT_RULE_TYPES; iI++)
	{
		TraitRuleTypes eRule = (TraitRuleTypes)iI;

		if (kTrait.getRuleChange(eRule) != 0)
		{
			appendTraitLine(szHelpString, gDLL->getText(getTraitRuleTextKey(eRule), limitTraitRule(eRule, getTraitRuleBase(eRule) + kTrait.getRuleChange(eRule)), getTraitRuleBase(eRule)));
		}
	}
}

// Abilities (added by Trait Workshop): the lines of the techs that the trait gives to the team, with the text keys of the tech help
void CvGameTextMgr::parseTraitAbilityEffects(CvWStringBuffer& szHelpString, TraitTypes eTrait)
{
	CvTraitInfo& kTrait = GC.getTraitInfo(eTrait);
	int iI;

	for (iI = 0; iI < NUM_TRAIT_ABILITY_TYPES; iI++)
	{
		if (getTraitAbilityTextKey((TraitAbilityTypes)iI) != NULL)
		{
			appendTraitFlagLine(szHelpString, getTraitAbilityTextKey((TraitAbilityTypes)iI), kTrait.isAbility((TraitAbilityTypes)iI));
		}
	}

	// RiverTrade has no text of its own: "Enables [trade] on Rivers", as the tech help
	if (kTrait.isAbility(TRAIT_ABILITY_RIVER_TRADE))
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_MISC_ENABLES_ON_TERRAIN", gDLL->getSymbolID(TRADE_CHAR), gDLL->getText("TXT_KEY_MISC_RIVERS").GetCString()));
	}

	for (iI = 0; iI < NUM_DOMAIN_TYPES; iI++)
	{
		if (kTrait.getDomainExtraMoves(iI) != 0)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_MISC_EXTRA_MOVES", kTrait.getDomainExtraMoves(iI), GC.getDomainInfo((DomainTypes)iI).getTextKeyWide()));
		}
	}

	for (iI = 0; iI < NUM_COMMERCE_TYPES; iI++)
	{
		if (kTrait.isCommerceFlexible(iI))
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_MISC_ADJUST_COMMERCE_RATE", GC.getCommerceInfo((CommerceTypes)iI).getChar()));
		}
	}

	appendTraitValueLine(szHelpString, "TXT_KEY_FEATURE_PRODUCTION_MODIFIER", kTrait.getFeatureProductionModifier());
}

// One condition of a CityCondition in the list of getCityConditionText (added by Trait Workshop). iValue: the number in the text, if
// it has one
static void appendCityConditionName(CvWString& szList, bool bSet, const char* szKey, int iValue = 0)
{
	if (bSet)
	{
		if (!szList.empty())
		{
			szList += gDLL->getText("TXT_KEY_CONDITION_SEPARATOR");
		}
		szList += gDLL->getText(szKey, iValue);
	}
}

// The conditions of a CityCondition as a list (added by Trait Workshop): "Capital, Coastal Cities"
CvWString getCityConditionNames(const CityCondition& kCondition)
{
	CvWString szList;

	appendCityConditionName(szList, kCondition.bCapital, "TXT_KEY_CITY_CONDITION_CAPITAL");
	appendCityConditionName(szList, kCondition.bFormerCapital, "TXT_KEY_CITY_CONDITION_FORMER_CAPITAL");
	appendCityConditionName(szList, kCondition.bCoastal, "TXT_KEY_CITY_CONDITION_COASTAL");
	appendCityConditionName(szList, kCondition.bFreshWater, "TXT_KEY_CITY_CONDITION_FRESH_WATER");
	appendCityConditionName(szList, kCondition.bRiver, "TXT_KEY_CITY_CONDITION_RIVER");
	appendCityConditionName(szList, kCondition.bHills, "TXT_KEY_CITY_CONDITION_HILLS");
	appendCityConditionName(szList, kCondition.bOverseas, "TXT_KEY_CITY_CONDITION_OVERSEAS");
	appendCityConditionName(szList, kCondition.bConquered, "TXT_KEY_CITY_CONDITION_CONQUERED");
	appendCityConditionName(szList, kCondition.bStateReligion, "TXT_KEY_CITY_CONDITION_STATE_RELIGION");
	appendCityConditionName(szList, (kCondition.iMinPopulation > 0), "TXT_KEY_CITY_CONDITION_MIN_POPULATION", kCondition.iMinPopulation);
	appendCityConditionName(szList, (kCondition.iMaxPopulation > 0), "TXT_KEY_CITY_CONDITION_MAX_POPULATION", kCondition.iMaxPopulation);
	appendCityConditionName(szList, (kCondition.iMinReligions > 0), "TXT_KEY_CITY_CONDITION_MIN_RELIGIONS", kCondition.iMinReligions);

	return szList;
}

// A CityCondition as the end of the lines of a CityEffect or a CityFoundedUnit (added by Trait Workshop): " in All Cities" without a
// condition, " in Capital" with one, " in Cities That Are All of: ..." with more. Shared by the infos that get CityEffects
CvWString getCityConditionText(const CityCondition& kCondition)
{
	if (kCondition.isEmpty())
	{
		return gDLL->getText("TXT_KEY_CIVIC_IN_ALL_CITIES");
	}

	return gDLL->getText(((kCondition.getNumSet() > 1) ? "TXT_KEY_CITY_CONDITION_IN_ALL" : "TXT_KEY_CITY_CONDITION_IN"), getCityConditionNames(kCondition).GetCString());
}

// One line of a CityEffect with one number (added by Trait Workshop), when it is not 0: "+2[happy] in Capital"
static void appendCityEffectValueLine(CvWStringBuffer& szHelpString, const char* szKey, int iValue, const CvWString& szCondition)
{
	if (iValue != 0)
	{
		appendTraitLine(szHelpString, gDLL->getText(szKey, iValue, szCondition.GetCString()));
	}
}

// The values (1/100) of one thing as "+0.50[food], +1[commerce]" for a CityEffect (added by Trait Workshop): appends them to szList
static void appendHundredths(CvWString& szList, int iValue, int iChar)
{
	if (iValue != 0)
	{
		szList += (szList.empty() ? L"" : L", ") + CvWString::format(L"%s%c", formatHundredths(iValue).GetCString(), iChar);
	}
}

// iFreeCitizen of a CityEffect (added by Trait Workshop): what the free citizens are, and the plots they can work, "tiles without an
// improvement, Farm"
static CvWString getFreeCitizenText(const CityEffect& kEffect)
{
	CvWString szPlots;
	int iI;

	if (kEffect.bFreeCitizenUnimproved)
	{
		appendConditionText(szPlots, gDLL->getText("TXT_KEY_TRAIT_FREE_CITIZEN_UNIMPROVED"));
	}
	for (iI = 0; iI < (int)kEffect.aiFreeCitizenImprovements.size(); iI++)
	{
		appendConditionText(szPlots, getLinkText(GC.getImprovementInfo((ImprovementTypes)kEffect.aiFreeCitizenImprovements[iI]).getDescription()));
	}

	return (szPlots.empty() ? gDLL->getText("TXT_KEY_TRAIT_FREE_CITIZEN_ANY") : gDLL->getText("TXT_KEY_TRAIT_FREE_CITIZEN_PLOTS", szPlots.GetCString()));
}

// CityEffects (added by Trait Workshop): the effects of each item, each line ending with the condition of the item ("(in
// Capital)"). The values of the XML only, so it also works before the game starts
void CvGameTextMgr::parseTraitCityEffects(CvWStringBuffer& szHelpString, TraitTypes eTrait)
{
	CvTraitInfo& kTrait = GC.getTraitInfo(eTrait);
	CvWString szStart;
	CvWString szCondition;
	CvWString szText;
	CvWString szYields;
	int iValue;
	int iI, iJ, iK;

	szStart.Format(L"%s  %c", NEWLINE, gDLL->getSymbolID(BULLET_CHAR));

	for (iI = 0; iI < kTrait.getNumCityEffects(); iI++)
	{
		const CityEffect& kEffect = kTrait.getCityEffect(iI);
		szCondition = getCityConditionText(kEffect.kCondition);

		// iHappiness, iHealth, iFreeSpecialist, iTradeRoutes: "+2[happy] in Capital"
		appendCityEffectValueLine(szHelpString, "TXT_KEY_TRAIT_CITY_HAPPINESS", kEffect.iHappiness, szCondition);
		appendCityEffectValueLine(szHelpString, "TXT_KEY_TRAIT_CITY_HEALTH", kEffect.iHealth, szCondition);
		appendCityEffectValueLine(szHelpString, "TXT_KEY_TRAIT_CITY_FREE_SPECIALIST", kEffect.iFreeSpecialist, szCondition);
		appendCityEffectValueLine(szHelpString, "TXT_KEY_TRAIT_CITY_TRADE_ROUTES", kEffect.iTradeRoutes, szCondition);

		// bAddsFreshWater, bFreshWater: "Fresh water on the city tile in Capital"
		if (kEffect.bAddsFreshWater)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_CITY_ADDS_FRESH_WATER", szCondition.GetCString()));
		}
		else if (kEffect.bFreshWater)
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_CITY_FRESH_WATER", szCondition.GetCString()));
		}

		// iFreeCitizen, FreeCitizenPlots: "+1 Free Citizen in All Cities", and a second line
		appendCityEffectValueLine(szHelpString, "TXT_KEY_TRAIT_CITY_FREE_CITIZEN", kEffect.iFreeCitizen, szCondition);
		if (kEffect.iFreeCitizen > 0)
		{
			appendTraitLine(szHelpString, CvWString(L"    ") + getFreeCitizenText(kEffect));
		}

		// YieldChanges, CommerceChanges: "+2[production] in Capital"
		if (!kEffect.aiYieldChanges.empty())
		{
			setYieldChangeHelp(szHelpString, szStart, L"", szCondition, &kEffect.aiYieldChanges[0], false, false);
		}
		if (!kEffect.aiCommerceChanges.empty())
		{
			setCommerceChangeHelp(szHelpString, szStart, L"", szCondition, &kEffect.aiCommerceChanges[0], false, false);
		}

		// PopulationYieldPercents, PopulationCommercePercents: "+0.50[food], +0.25[research] per population in Capital"
		szYields.clear();
		for (iK = 0; iK < NUM_YIELD_TYPES; iK++)
		{
			appendHundredths(szYields, kEffect.getPopulationYieldPercent(iK), GC.getYieldInfo((YieldTypes)iK).getChar());
		}
		for (iK = 0; iK < NUM_COMMERCE_TYPES; iK++)
		{
			appendHundredths(szYields, kEffect.getPopulationCommercePercent(iK), GC.getCommerceInfo((CommerceTypes)iK).getChar());
		}
		if (!szYields.empty())
		{
			appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_CITY_PER_POPULATION", szYields.GetCString(), szCondition.GetCString()));
		}

		// YieldModifiers, CommerceModifiers: "+25%[production] (in Capital)", as the civics
		if (!kEffect.aiYieldModifiers.empty())
		{
			setYieldChangeHelp(szHelpString, szStart, L"", szCondition, &kEffect.aiYieldModifiers[0], true, false);
		}
		if (!kEffect.aiCommerceModifiers.empty())
		{
			setCommerceChangeHelp(szHelpString, szStart, L"", szCondition, &kEffect.aiCommerceModifiers[0], true, false);
		}

		// TerrainYieldPercents: "+0.50[food], +1[commerce] for each Desert in the city radius (in Capital)"
		for (iJ = 0; iJ < GC.getNumTerrainInfos(); iJ++)
		{
			szYields.clear();
			for (iK = 0; iK < NUM_YIELD_TYPES; iK++)
			{
				appendHundredths(szYields, kEffect.getTerrainYieldPercent(iJ, iK), GC.getYieldInfo((YieldTypes)iK).getChar());
			}
			if (!szYields.empty())
			{
				szText = getLinkText(GC.getTerrainInfo((TerrainTypes)iJ).getDescription());
				appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_CITY_TERRAIN_YIELD", szText.GetCString(), szYields.GetCString(), szCondition.GetCString()));
			}
		}

		// BuildingProductionModifiers: "+100% production of Forbidden Palace (in Former Capitals of Other Civilizations)"
		for (iJ = 0; iJ < GC.getNumBuildingClassInfos(); iJ++)
		{
			iValue = kEffect.getBuildingProductionModifier(iJ);
			if (iValue != 0)
			{
				szText = getLinkText(GC.getBuildingClassInfo((BuildingClassTypes)iJ).getDescription());
				appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_CITY_BUILDING_PRODUCTION", szText.GetCString(), iValue, szCondition.GetCString()));
			}
		}

		// NearbyCityCommerce: "+1[research] for each other city of yours within 3 tiles (in All Cities)"
		for (iJ = 0; iJ < NUM_COMMERCE_TYPES; iJ++)
		{
			iValue = kEffect.getNearbyCityCommerce(iJ);
			if (iValue != 0)
			{
				appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_CITY_NEARBY_CITY_COMMERCE", iValue, GC.getCommerceInfo((CommerceTypes)iJ).getChar(), kEffect.iNearbyCityRange, szCondition.GetCString()));
			}
		}
	}
}

// TimeZones (added by Trait Workshop): the number of the zones, in a game with the zones of the player so far, and "+5%[production]
// in the capital for each time zone with a city of yours"
void CvGameTextMgr::parseTraitTimeZones(CvWStringBuffer& szHelpString, TraitTypes eTrait)
{
	const CvTraitInfo& kTrait = GC.getTraitInfo(eTrait);
	PlayerTypes eActivePlayer = GC.getGameINLINE().getActivePlayer();
	int aiModifiers[NUM_YIELD_TYPES];
	int aiCommerceModifiers[NUM_COMMERCE_TYPES];
	int iI;

	if (kTrait.getNumTimeZones() == 0)
	{
		return;
	}

	// As in parseTraitActions
	if (GC.getGameINLINE().isFinalInitialized() && eActivePlayer != NO_PLAYER && GET_PLAYER(eActivePlayer).getLeaderType() != NO_LEADER && GET_PLAYER(eActivePlayer).hasTrait(eTrait))
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_TIME_ZONES_NOW", GET_PLAYER(eActivePlayer).getNumTimeZones(), GET_PLAYER(eActivePlayer).getNumCityTimeZones()));
	}
	else
	{
		appendTraitLine(szHelpString, gDLL->getText("TXT_KEY_TRAIT_TIME_ZONES", kTrait.getNumTimeZones()));
	}

	for (iI = 0; iI < NUM_YIELD_TYPES; iI++)
	{
		aiModifiers[iI] = kTrait.getTimeZoneYieldModifier(iI);
	}
	setYieldChangeHelp(szHelpString, CvWString::format(L"%s  %c", NEWLINE, gDLL->getSymbolID(BULLET_CHAR)), L"", gDLL->getText("TXT_KEY_TRAIT_TIME_ZONES_CAPITAL"), aiModifiers, true, false);
	for (iI = 0; iI < NUM_COMMERCE_TYPES; iI++)
	{
		aiCommerceModifiers[iI] = kTrait.getTimeZoneCommerceModifier(iI);
	}
	setCommerceChangeHelp(szHelpString, CvWString::format(L"%s  %c", NEWLINE, gDLL->getSymbolID(BULLET_CHAR)), L"", gDLL->getText("TXT_KEY_TRAIT_TIME_ZONES_CAPITAL"), aiCommerceModifiers, true, false);
	appendTraitValueLine(szHelpString, "TXT_KEY_TRAIT_TIME_ZONES_SEA", kTrait.getSeaZoneLand());
}

// parseTraits, with the turns left of a temporary trait after its name (added by Trait Workshop; parseTraits is exported, so its
// arguments stay)
void CvGameTextMgr::parseTraitsWithTurns(CvWStringBuffer &szHelpString, TraitTypes eTrait, CivilizationTypes eCivilization, bool bDawnOfMan, int iTurnsLeft)
{
	PROFILE_FUNC();

	CvWString szTempBuffer;
	BuildingTypes eLoopBuilding;
	UnitTypes eLoopUnit;
	int iLast;
	int iI, iJ;
	CvWString szText;

	// Trait Name
	szText = GC.getTraitInfo(eTrait).getDescription();
	if (bDawnOfMan)
	{
		szTempBuffer.Format(L"%s", szText.GetCString());
	}
	else
	{
		// The name links to the trait's Civilopedia page
		szTempBuffer.Format(NEWLINE SETCOLR L"<link=literal>%s</link>" ENDCOLR, TEXT_COLOR("COLOR_ALT_HIGHLIGHT_TEXT"), szText.GetCString());
	}
	szHelpString.append(szTempBuffer);

	// Temporary trait (added by Trait Workshop)
	if (iTurnsLeft > 0)
	{
		szHelpString.append(gDLL->getText("TXT_KEY_TRAIT_TURNS_LEFT", iTurnsLeft));
	}

	if (!bDawnOfMan)
	{
		if (!CvWString(GC.getTraitInfo(eTrait).getHelp()).empty())
		{
			szHelpString.append(GC.getTraitInfo(eTrait).getHelp());
		}

		// iHealth
		if (GC.getTraitInfo(eTrait).getHealth() != 0)
		{
			szHelpString.append(gDLL->getText("TXT_KEY_TRAIT_HEALTH", GC.getTraitInfo(eTrait).getHealth()));
		}

		// iHappiness
		if (GC.getTraitInfo(eTrait).getHappiness() != 0)
		{
			szHelpString.append(gDLL->getText("TXT_KEY_TRAIT_HAPPINESS", GC.getTraitInfo(eTrait).getHappiness()));
		}

		// iMaxAnarchy
		if (GC.getTraitInfo(eTrait).getMaxAnarchy() != -1)
		{
			if (GC.getTraitInfo(eTrait).getMaxAnarchy() == 0)
			{
				szHelpString.append(gDLL->getText("TXT_KEY_TRAIT_NO_ANARCHY"));
			}
			else
			{
				szHelpString.append(gDLL->getText("TXT_KEY_TRAIT_MAX_ANARCHY", GC.getTraitInfo(eTrait).getMaxAnarchy()));
			}
		}

		// iUpkeepModifier
		if (GC.getTraitInfo(eTrait).getUpkeepModifier() != 0)
		{
			szHelpString.append(gDLL->getText("TXT_KEY_TRAIT_CIVIC_UPKEEP_MODIFIER", GC.getTraitInfo(eTrait).getUpkeepModifier()));
		}

		// iLevelExperienceModifier
		if (GC.getTraitInfo(eTrait).getLevelExperienceModifier() != 0)
		{
			szHelpString.append(gDLL->getText("TXT_KEY_TRAIT_CIVIC_LEVEL_MODIFIER", GC.getTraitInfo(eTrait).getLevelExperienceModifier()));
		}

		// iGreatPeopleRateModifier
		if (GC.getTraitInfo(eTrait).getGreatPeopleRateModifier() != 0)
		{
			szHelpString.append(gDLL->getText("TXT_KEY_TRAIT_GREAT_PEOPLE_MODIFIER", GC.getTraitInfo(eTrait).getGreatPeopleRateModifier()));
		}

		// iGreatGeneralRateModifier
		if (GC.getTraitInfo(eTrait).getGreatGeneralRateModifier() != 0)
		{
			szHelpString.append(gDLL->getText("TXT_KEY_TRAIT_GREAT_GENERAL_MODIFIER", GC.getTraitInfo(eTrait).getGreatGeneralRateModifier()));
		}

		if (GC.getTraitInfo(eTrait).getDomesticGreatGeneralRateModifier() != 0)
		{
			szHelpString.append(gDLL->getText("TXT_KEY_TRAIT_DOMESTIC_GREAT_GENERAL_MODIFIER", GC.getTraitInfo(eTrait).getDomesticGreatGeneralRateModifier()));
		}

		// iWorkerSpeedModifier
		if (GC.getTraitInfo(eTrait).getWorkerSpeedModifier() != 0)
		{
			szHelpString.append(gDLL->getText("TXT_KEY_TRAIT_WORKER_SPEED_MODIFIER", GC.getTraitInfo(eTrait).getWorkerSpeedModifier()));
		}

		// The parts of the mod (added by Trait Workshop)
		parseTraitCivicEffects(szHelpString, eTrait);
		parseTraitConditionalFreeTraits(szHelpString, eTrait);
		parseTraitCityFoundingEffects(szHelpString, eTrait);
		parseTraitSpreadAndUnitEffects(szHelpString, eTrait, eCivilization);
		parseTraitTerritoryEffects(szHelpString, eTrait, eCivilization);
		parseTraitEconomyEffects(szHelpString, eTrait);
		parseTraitUnitCombatEffects(szHelpString, eTrait);
		parseTraitYieldEffects(szHelpString, eTrait);
		parseTraitCityEffects(szHelpString, eTrait);
		parseTraitTimeZones(szHelpString, eTrait);
		parseTraitUniqueElements(szHelpString, eTrait);
		parseTraitMiseryAndLakeEffects(szHelpString, eTrait);
		parseTraitUnitAndCityEffects(szHelpString, eTrait);
		parseTraitRevealAndStartEffects(szHelpString, eTrait);
		parseTraitAbilityEffects(szHelpString, eTrait);
		parseTraitCivicRuleEffects(szHelpString, eTrait);
		parseTraitRuleChanges(szHelpString, eTrait);
		parseTraitSiege(szHelpString, eTrait);
		parseTraitConquestKnowledge(szHelpString, eTrait);
		parseTraitBuildingEffects(szHelpString, eTrait);
		parseTraitSpaceship(szHelpString, eTrait);
		parseTraitEspionageMissions(szHelpString, eTrait);
		parseTraitCounterpartEffects(szHelpString, eTrait);
		parseTraitUniqueImprovements(szHelpString, eTrait);
		parseTraitFeatureAndObsolescenceEffects(szHelpString, eTrait, eCivilization);
		parseTraitActions(szHelpString, eTrait);

		// Wonder Production Effects
		if ((GC.getTraitInfo(eTrait).getMaxGlobalBuildingProductionModifier() != 0)
			|| (GC.getTraitInfo(eTrait).getMaxTeamBuildingProductionModifier() != 0)
			|| (GC.getTraitInfo(eTrait).getMaxPlayerBuildingProductionModifier() != 0))
		{
			if ((GC.getTraitInfo(eTrait).getMaxGlobalBuildingProductionModifier() == GC.getTraitInfo(eTrait).getMaxTeamBuildingProductionModifier())
				&& 	(GC.getTraitInfo(eTrait).getMaxGlobalBuildingProductionModifier() == GC.getTraitInfo(eTrait).getMaxPlayerBuildingProductionModifier()))
			{
				szHelpString.append(gDLL->getText("TXT_KEY_TRAIT_WONDER_PRODUCTION_MODIFIER", GC.getTraitInfo(eTrait).getMaxGlobalBuildingProductionModifier()));
			}
			else
			{
				if (GC.getTraitInfo(eTrait).getMaxGlobalBuildingProductionModifier() != 0)
				{
					szHelpString.append(gDLL->getText("TXT_KEY_TRAIT_WORLD_WONDER_PRODUCTION_MODIFIER", GC.getTraitInfo(eTrait).getMaxGlobalBuildingProductionModifier()));
				}

				if (GC.getTraitInfo(eTrait).getMaxTeamBuildingProductionModifier() != 0)
				{
					szHelpString.append(gDLL->getText("TXT_KEY_TRAIT_TEAM_WONDER_PRODUCTION_MODIFIER", GC.getTraitInfo(eTrait).getMaxTeamBuildingProductionModifier()));
				}

				if (GC.getTraitInfo(eTrait).getMaxPlayerBuildingProductionModifier() != 0)
				{
					szHelpString.append(gDLL->getText("TXT_KEY_TRAIT_NATIONAL_WONDER_PRODUCTION_MODIFIER", GC.getTraitInfo(eTrait).getMaxPlayerBuildingProductionModifier()));
				}
			}
		}

		// ExtraYieldThresholds
		for (iI = 0; iI < NUM_YIELD_TYPES; ++iI)
		{
			if (GC.getTraitInfo(eTrait).getExtraYieldThreshold(iI) > 0)
			{
				szHelpString.append(gDLL->getText("TXT_KEY_TRAIT_EXTRA_YIELD_THRESHOLDS", GC.getYieldInfo((YieldTypes) iI).getChar(), GC.getTraitInfo(eTrait).getExtraYieldThreshold(iI), GC.getYieldInfo((YieldTypes) iI).getChar()));
			}
			// Trade Yield Modifiers
			if (GC.getTraitInfo(eTrait).getTradeYieldModifier(iI) != 0)
			{
				szHelpString.append(gDLL->getText("TXT_KEY_TRAIT_TRADE_YIELD_MODIFIERS", GC.getTraitInfo(eTrait).getTradeYieldModifier(iI), GC.getYieldInfo((YieldTypes) iI).getChar(), "YIELD"));
			}
		}

		// CommerceChanges
		for (iI = 0; iI < NUM_COMMERCE_TYPES; ++iI)
		{
			if (GC.getTraitInfo(eTrait).getCommerceChange(iI) != 0)
			{
				szHelpString.append(gDLL->getText("TXT_KEY_TRAIT_COMMERCE_CHANGES", 	GC.getTraitInfo(eTrait).getCommerceChange(iI), GC.getCommerceInfo((CommerceTypes) iI).getChar(), "COMMERCE"));
			}

			if (GC.getTraitInfo(eTrait).getCommerceModifier(iI) != 0)
			{
				szHelpString.append(gDLL->getText("TXT_KEY_TRAIT_COMMERCE_MODIFIERS", GC.getTraitInfo(eTrait).getCommerceModifier(iI), GC.getCommerceInfo((CommerceTypes) iI).getChar(), "COMMERCE"));
			}
		}

		// Free Promotions
		bool bFoundPromotion = false;
		szTempBuffer.clear();
		for (iI = 0; iI < GC.getNumPromotionInfos(); ++iI)
		{
			if (GC.getTraitInfo(eTrait).isFreePromotion(iI))
			{
				if (bFoundPromotion)
				{
					szTempBuffer += L", ";
				}

				szTempBuffer += CvWString::format(L"<link=literal>%s</link>", GC.getPromotionInfo((PromotionTypes) iI).getDescription());
				bFoundPromotion = true;
			}
		}

		if (bFoundPromotion)
		{
			szHelpString.append(gDLL->getText("TXT_KEY_TRAIT_FREE_PROMOTIONS", szTempBuffer.GetCString()));

			for (iJ = 0; iJ < GC.getNumUnitCombatInfos(); iJ++)
			{
				if (GC.getTraitInfo(eTrait).isFreePromotionUnitCombat(iJ))
				{
					szTempBuffer.Format(L"\n        %c<link=literal>%s</link>", gDLL->getSymbolID(BULLET_CHAR), GC.getUnitCombatInfo((UnitCombatTypes)iJ).getDescription());
					szHelpString.append(szTempBuffer);
				}
			}
		}

		// Free Promotion Sets (same layout as above, once per set)
		for (int iSet = 0; iSet < GC.getTraitInfo(eTrait).getNumFreePromotionSets(); ++iSet)
		{
			bFoundPromotion = false;
			szTempBuffer.clear();
			for (iI = 0; iI < GC.getNumPromotionInfos(); ++iI)
			{
				if (GC.getTraitInfo(eTrait).isFreePromotionSetPromotion(iSet, iI))
				{
					if (bFoundPromotion)
					{
						szTempBuffer += L", ";
					}

					szTempBuffer += CvWString::format(L"<link=literal>%s</link>", GC.getPromotionInfo((PromotionTypes) iI).getDescription());
					bFoundPromotion = true;
				}
			}

			if (bFoundPromotion)
			{
				szHelpString.append(gDLL->getText("TXT_KEY_TRAIT_FREE_PROMOTIONS", szTempBuffer.GetCString()));

				for (iJ = 0; iJ < GC.getNumUnitCombatInfos(); iJ++)
				{
					if (GC.getTraitInfo(eTrait).isFreePromotionSetUnitCombat(iSet, iJ))
					{
						szTempBuffer.Format(L"\n        %c<link=literal>%s</link>", gDLL->getSymbolID(BULLET_CHAR), GC.getUnitCombatInfo((UnitCombatTypes)iJ).getDescription());
						szHelpString.append(szTempBuffer);
					}
				}

				// FreePromotionUnitClasses, bFreePromotionNoUnitCombat, FreePromotionDomains (added by Trait Workshop)
				for (iJ = 0; iJ < GC.getNumUnitClassInfos(); iJ++)
				{
					if (GC.getTraitInfo(eTrait).isFreePromotionSetUnitClass(iSet, iJ))
					{
						szTempBuffer.Format(L"\n        %c<link=literal>%s</link>", gDLL->getSymbolID(BULLET_CHAR), GC.getUnitClassInfo((UnitClassTypes)iJ).getDescription());
						szHelpString.append(szTempBuffer);
					}
				}
				if (GC.getTraitInfo(eTrait).isFreePromotionSetAllUnitCombats(iSet))
				{
					szTempBuffer.Format(L"\n        %c%s", gDLL->getSymbolID(BULLET_CHAR), gDLL->getText("TXT_KEY_TRAIT_FREE_PROMOTION_ALL_UNIT_COMBATS").GetCString());
					szHelpString.append(szTempBuffer);
				}
				if (GC.getTraitInfo(eTrait).isFreePromotionSetNoUnitCombat(iSet))
				{
					szTempBuffer.Format(L"\n        %c%s", gDLL->getSymbolID(BULLET_CHAR), gDLL->getText("TXT_KEY_TRAIT_FREE_PROMOTION_NO_UNIT_COMBAT").GetCString());
					szHelpString.append(szTempBuffer);
				}
				CvWString szDomains;
				bool bAllDomains = true;
				for (iJ = 0; iJ < NUM_DOMAIN_TYPES; iJ++)
				{
					if (GC.getTraitInfo(eTrait).isFreePromotionSetDomain(iSet, iJ))
					{
						szDomains += (szDomains.empty() ? L"" : L", ");
						szDomains += GC.getDomainInfo((DomainTypes)iJ).getDescription();
					}
					else
					{
						bAllDomains = false;
					}
				}
				if (!bAllDomains)
				{
					szTempBuffer.Format(L"\n        %s", gDLL->getText("TXT_KEY_TRAIT_FREE_PROMOTION_DOMAINS", szDomains.GetCString()).GetCString());
					szHelpString.append(szTempBuffer);
				}
				// bFreePromotionExistingUnits (added by Trait Workshop)
				if (GC.getTraitInfo(eTrait).isFreePromotionSetExistingUnits(iSet))
				{
					szTempBuffer.Format(L"\n        %s", gDLL->getText("TXT_KEY_TRAIT_FREE_PROMOTION_EXISTING_UNITS").GetCString());
					szHelpString.append(szTempBuffer);
				}
			}
		}

		// No Civic Maintenance
		for (iI = 0; iI < GC.getNumCivicOptionInfos(); ++iI)
		{
			if (GC.getCivicOptionInfo((CivicOptionTypes) iI).getTraitNoUpkeep(eTrait))
			{
				szHelpString.append(gDLL->getText("TXT_KEY_TRAIT_NO_UPKEEP", GC.getCivicOptionInfo((CivicOptionTypes)iI).getTextKeyWide()));
			}
		}

		// Increase Building/Unit Production Speeds
		iLast = 0;
		for (iI = 0; iI < GC.getNumSpecialUnitInfos(); ++iI)
		{
			if (GC.getSpecialUnitInfo((SpecialUnitTypes) iI).getProductionTraits(eTrait) != 0)
			{
				if (GC.getSpecialUnitInfo((SpecialUnitTypes) iI).getProductionTraits(eTrait) == 100)
				{
					szText = gDLL->getText("TXT_KEY_TRAIT_DOUBLE_SPEED");
				}
				else
				{
					szText = gDLL->getText("TXT_KEY_TRAIT_PRODUCTION_MODIFIER", GC.getSpecialUnitInfo((SpecialUnitTypes) iI).getProductionTraits(eTrait));
				}
				setListHelp(szHelpString, szText.GetCString(), GC.getSpecialUnitInfo((SpecialUnitTypes) iI).getDescription(), L", ", (GC.getSpecialUnitInfo((SpecialUnitTypes) iI).getProductionTraits(eTrait) != iLast));
				iLast = GC.getSpecialUnitInfo((SpecialUnitTypes) iI).getProductionTraits(eTrait);
			}
		}

		// Unit Classes
		iLast = 0;
		for (iI = 0; iI < GC.getNumUnitClassInfos();++iI)
		{
			if (eCivilization == NO_CIVILIZATION)
			{
				eLoopUnit = ((UnitTypes)(GC.getUnitClassInfo((UnitClassTypes)iI).getDefaultUnitIndex()));
			}
			else
			{
				eLoopUnit = ((UnitTypes)(GC.getCivilizationInfo(eCivilization).getCivilizationUnits(iI)));
			}

			if (eLoopUnit != NO_UNIT && !isWorldUnitClass((UnitClassTypes)iI))
			{
				if (GC.getUnitInfo(eLoopUnit).getProductionTraits(eTrait) != 0)
				{
					if (GC.getUnitInfo(eLoopUnit).getProductionTraits(eTrait) == 100)
					{
						szText = gDLL->getText("TXT_KEY_TRAIT_DOUBLE_SPEED");
					}
					else
					{
						szText = gDLL->getText("TXT_KEY_TRAIT_PRODUCTION_MODIFIER", GC.getUnitInfo(eLoopUnit).getProductionTraits(eTrait));
					}
					CvWString szUnit;
					szUnit.Format(L"<link=literal>%s</link>", GC.getUnitInfo(eLoopUnit).getDescription());
					setListHelp(szHelpString, szText.GetCString(), szUnit, L", ", (GC.getUnitInfo(eLoopUnit).getProductionTraits(eTrait) != iLast));
					iLast = GC.getUnitInfo(eLoopUnit).getProductionTraits(eTrait);
				}
			}
		}

		// SpecialBuildings
		iLast = 0;
		for (iI = 0; iI < GC.getNumSpecialBuildingInfos(); ++iI)
		{
			// with SpecialBuildingProductionModifiers of the trait (changed by Trait Workshop)
			int iSpecialBuildingProduction = GC.getSpecialBuildingInfo((SpecialBuildingTypes) iI).getProductionTraits(eTrait) + GC.getTraitInfo(eTrait).getSpecialBuildingProductionModifier(iI);
			if (iSpecialBuildingProduction != 0)
			{
				if (iSpecialBuildingProduction == 100)
				{
					szText = gDLL->getText("TXT_KEY_TRAIT_DOUBLE_SPEED");
				}
				else
				{
					szText = gDLL->getText("TXT_KEY_TRAIT_PRODUCTION_MODIFIER", iSpecialBuildingProduction);
				}
				setListHelp(szHelpString, szText.GetCString(), GC.getSpecialBuildingInfo((SpecialBuildingTypes) iI).getDescription(), L", ", (iSpecialBuildingProduction != iLast));
				iLast = iSpecialBuildingProduction;
			}
		}

		// Buildings
		iLast = 0;
		for (iI = 0; iI < GC.getNumBuildingClassInfos(); ++iI)
		{
			if (eCivilization == NO_CIVILIZATION)
			{
				eLoopBuilding = ((BuildingTypes)(GC.getBuildingClassInfo((BuildingClassTypes)iI).getDefaultBuildingIndex()));
			}
			else
			{
				eLoopBuilding = ((BuildingTypes)(GC.getCivilizationInfo(eCivilization).getCivilizationBuildings(iI)));
			}

			if (eLoopBuilding != NO_BUILDING && !isWorldWonderClass((BuildingClassTypes)iI))
			{
				if (GC.getBuildingInfo(eLoopBuilding).getProductionTraits(eTrait) != 0)
				{
					if (GC.getBuildingInfo(eLoopBuilding).getProductionTraits(eTrait) == 100)
					{
						szText = gDLL->getText("TXT_KEY_TRAIT_DOUBLE_SPEED");
					}
					else
					{
						szText = gDLL->getText("TXT_KEY_TRAIT_PRODUCTION_MODIFIER", GC.getBuildingInfo(eLoopBuilding).getProductionTraits(eTrait));
					}

					CvWString szBuilding;
					szBuilding.Format(L"<link=literal>%s</link>", GC.getBuildingInfo(eLoopBuilding).getDescription());
					setListHelp(szHelpString, szText.GetCString(), szBuilding, L", ", (GC.getBuildingInfo(eLoopBuilding).getProductionTraits(eTrait) != iLast));
					iLast = GC.getBuildingInfo(eLoopBuilding).getProductionTraits(eTrait);
				}
			}
		}

		// Buildings
		iLast = 0;
		for (iI = 0; iI < GC.getNumBuildingClassInfos(); ++iI)
		{
			if (eCivilization == NO_CIVILIZATION)
			{
				eLoopBuilding = ((BuildingTypes)(GC.getBuildingClassInfo((BuildingClassTypes)iI).getDefaultBuildingIndex()));
			}
			else
			{
				eLoopBuilding = ((BuildingTypes)(GC.getCivilizationInfo(eCivilization).getCivilizationBuildings(iI)));
			}

			if (eLoopBuilding != NO_BUILDING && !isWorldWonderClass((BuildingClassTypes)iI))
			{
				int iHappiness = GC.getBuildingInfo(eLoopBuilding).getHappinessTraits(eTrait);
				if (iHappiness != 0)
				{
					if (iHappiness > 0)
					{
						szText = gDLL->getText("TXT_KEY_TRAIT_BUILDING_HAPPINESS", iHappiness, gDLL->getSymbolID(HAPPY_CHAR));
					}
					else
					{
						szText = gDLL->getText("TXT_KEY_TRAIT_BUILDING_HAPPINESS", -iHappiness, gDLL->getSymbolID(UNHAPPY_CHAR));
					}

					CvWString szBuilding;
					szBuilding.Format(L"<link=literal>%s</link>", GC.getBuildingInfo(eLoopBuilding).getDescription());
					setListHelp(szHelpString, szText.GetCString(), szBuilding, L", ", (iHappiness != iLast));
					iLast = iHappiness;
				}
			}
		}

	}

//	return szHelpString;
}

// The traits the player has now (added by Trait Workshop): also the traits given during the game (FreeTraits)
void CvGameTextMgr::parsePlayerLeaderTraits(CvWStringBuffer &szHelpString, PlayerTypes ePlayer, bool bDawnOfMan)
{
	if (ePlayer == NO_PLAYER)
	{
		return;
	}

	buildLeaderTraitsString(szHelpString, GET_PLAYER(ePlayer).getLeaderType(), GET_PLAYER(ePlayer).getCivilizationType(), ePlayer, bDawnOfMan, false);
}

// parseLeaderTraits: the traits of the leader and the civilization. With ePlayer (added by Trait Workshop): the traits the player
// has now (CvPlayer::hasTrait)
void CvGameTextMgr::buildLeaderTraitsString(CvWStringBuffer &szHelpString, LeaderHeadTypes eLeader, CivilizationTypes eCivilization, PlayerTypes ePlayer, bool bDawnOfMan, bool bCivilopediaText)
{
	PROFILE_FUNC();

	CvWString szTempBuffer;	// Formatting
	int iI;

	//	Build help string
	if (eLeader != NO_LEADER)
	{
		if (!bDawnOfMan && !bCivilopediaText)
		{
			szTempBuffer.Format( SETCOLR L"%s" ENDCOLR , TEXT_COLOR("COLOR_HIGHLIGHT_TEXT"), GC.getLeaderHeadInfo(eLeader).getDescription());
			szHelpString.append(szTempBuffer);
		}

		FAssert((GC.getNumTraitInfos() > 0) &&
			"GC.getNumTraitInfos() is less than or equal to zero but is expected to be larger than zero in CvSimpleCivPicker::setLeaderText");

		// Also list the civilization's traits, except on the leader's own Civilopedia page
		bool bCivTraits = ((eCivilization != NO_CIVILIZATION) && !bCivilopediaText);

		bool bFirst = true;
		for (iI = 0; iI < GC.getNumTraitInfos(); ++iI)
		{
			if ((ePlayer != NO_PLAYER) ? GET_PLAYER(ePlayer).hasTrait((TraitTypes)iI) : (GC.getLeaderHeadInfo(eLeader).hasTrait(iI) || (bCivTraits && GC.getCivilizationInfo(eCivilization).hasTrait(iI))))
			{
				if (!bFirst)
				{
					if (bDawnOfMan)
					{
						szHelpString.append(L", ");
					}
				}
				else
				{
					bFirst = false;
				}
				parseTraitsWithTurns(szHelpString, ((TraitTypes)iI), eCivilization, bDawnOfMan, ((ePlayer != NO_PLAYER) ? GET_PLAYER(ePlayer).getTraitTurns((TraitTypes)iI) : 0));
			}
		}

		if (bCivilopediaText)
		{
			parseLeaderPreferences(szHelpString, eLeader);	// added by Trait Workshop
		}
	}
	else
	{
		//	Random leader
		szTempBuffer.Format( SETCOLR L"%s" ENDCOLR , TEXT_COLOR("COLOR_HIGHLIGHT_TEXT"), gDLL->getText("TXT_KEY_TRAIT_PLAYER_UNKNOWN").c_str());
		szHelpString.append(szTempBuffer);
	}

//	return szHelpString;
}

// A line under the heading of the likes and dislikes of a leader, which comes before the first one
static void appendPreferenceLine(CvWStringBuffer& szHelpString, const CvWString& szLine, bool& bFirst)
{
	if (bFirst)
	{
		szHelpString.append(CvWString::format(NEWLINE SETCOLR L"%s" ENDCOLR, TEXT_COLOR("COLOR_ALT_HIGHLIGHT_TEXT"), gDLL->getText("TXT_KEY_LEADER_PREFERENCES").GetCString()));
		bFirst = false;
	}
	appendTraitLine(szHelpString, szLine);
}

// DislikedCivics, DislikedReligions, BonusPreferences and Agendas of the leader (added by Trait Workshop): under the traits
// on the page of the leader in the Civilopedia. Only the AI has them, so the other places that list the traits leave them out
void CvGameTextMgr::parseLeaderPreferences(CvWStringBuffer& szHelpString, LeaderHeadTypes eLeader)
{
	const CvLeaderHeadInfo& kLeader = GC.getLeaderHeadInfo(eLeader);
	CvWString szLine;
	CvWString szName;
	const char* szKey;
	bool bFirst = true;
	int iType;
	int iAttitude;
	int iI, iJ;

	for (iI = 0; iI < NUM_LEADER_PREFERENCE_TYPES; iI++)
	{
		for (iJ = 0; iJ < kLeader.getNumPreferences(iI); iJ++)
		{
			iType = kLeader.getPreferenceType(iI, iJ);
			iAttitude = kLeader.getPreferenceAttitude(iI, iJ);
			switch (iI)
			{
			case LEADER_PREFERENCE_CIVIC:
				szKey = "TXT_KEY_LEADER_DISLIKED_CIVIC";
				szName = getLinkText(GC.getCivicInfo((CivicTypes)iType).getDescription());
				break;
			case LEADER_PREFERENCE_RELIGION:
				szKey = "TXT_KEY_LEADER_DISLIKED_RELIGION";
				szName = getLinkText(GC.getReligionInfo((ReligionTypes)iType).getDescription());
				break;
			default:
				// Without an attitude, the value tells whether the leader likes the bonus
				szKey = ((iAttitude > 0 || (iAttitude == 0 && kLeader.getPreferenceValuePercent(iI, iType) > 100)) ? "TXT_KEY_LEADER_LIKED_BONUS" : "TXT_KEY_LEADER_DISLIKED_BONUS");
				szName = getLinkText(GC.getBonusInfo((BonusTypes)iType).getDescription());
				break;
			}

			szLine = gDLL->getText(szKey, szName.GetCString());
			if (iAttitude != 0)
			{
				szLine += gDLL->getText("TXT_KEY_LEADER_PREFERENCE_ATTITUDE", iAttitude);
			}
			appendPreferenceLine(szHelpString, szLine, bFirst);
		}
	}

	for (iI = 0; iI < NUM_AGENDA_TYPES; iI++)
	{
		static const char* const aszKeys[NUM_AGENDA_TYPES][2] =
		{
			{ "TXT_KEY_LEADER_LIKED_LIBERATOR", "TXT_KEY_LEADER_DISLIKED_LIBERATOR" },
			{ "TXT_KEY_LEADER_LIKED_OCCUPIER", "TXT_KEY_LEADER_DISLIKED_OCCUPIER" },
		};
		const char* szPediaText;
		int iMax;

		iAttitude = kLeader.getAgendaAttitudeChange(iI);
		if (iAttitude == 0)
		{
			continue;
		}
		// iMaxAttitudeChange with the sign of the change, 0 without a limit
		iMax = std::max(0, kLeader.getAgendaMaxAttitudeChange(iI)) * ((iAttitude > 0) ? 1 : -1);

		// not into a CvWString that is in use: an empty char* leaves its old value (CvString.h)
		szPediaText = kLeader.getAgendaPediaText(iI);
		if (szPediaText[0] != '\0')
		{
			szLine = gDLL->getText(szPediaText, iAttitude, iMax);
		}
		else
		{
			szLine = gDLL->getText(aszKeys[iI][(iAttitude > 0) ? 0 : 1]);
			// an occupation counts only until peace
			if (iMax != 0)
			{
				szLine += gDLL->getText((iI == AGENDA_OCCUPIED_CITIES) ? "TXT_KEY_LEADER_AGENDA_PER_CITY_MAX_PEACE" : "TXT_KEY_LEADER_AGENDA_PER_CITY_MAX", iAttitude, iMax);
			}
			else
			{
				szLine += gDLL->getText((iI == AGENDA_OCCUPIED_CITIES) ? "TXT_KEY_LEADER_AGENDA_PER_CITY_PEACE" : "TXT_KEY_LEADER_AGENDA_PER_CITY", iAttitude);
			}
		}
		appendPreferenceLine(szHelpString, szLine, bFirst);
	}
}
