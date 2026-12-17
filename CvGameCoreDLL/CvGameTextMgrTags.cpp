// CvGameTextMgrTags.cpp (added by Trait Workshop)
//
// The other functions of CvGameTextMgr added by Trait Workshop, moved out of CvGameTextMgr.cpp (the help of the traits
// is in CvGameTextMgrTrait.cpp): the effects of the promotions and the specialists, the prereqs and the changes of the
// buildings, the bonus effects, the builds, the Long Count date and where the base yields of a city come from.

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

// What the build makes: the improvement, the route, or the build itself
const wchar* getBuildResultDescription(const CvBuildInfo& kBuild)
{
	if (kBuild.getImprovement() != NO_IMPROVEMENT)
	{
		return GC.getImprovementInfo((ImprovementTypes)kBuild.getImprovement()).getDescription();
	}

	if (kBuild.getRoute() != NO_ROUTE)
	{
		return GC.getRouteInfo((RouteTypes)kBuild.getRoute()).getDescription();
	}

	return kBuild.getDescription();
}

// The date of the game turn in the Maya Long Count, b'ak'tun.k'atun.tun.winal.k'in (bLongCountCalendar of the traits,
// added by Trait Workshop). Counted back from 13.0.0.0.0 on 21 December 2012 (the GMT correlation). The days before the
// creation date (11 August 3114 BC) are in the cycle before it, which also ends with 13.0.0.0.0. The game has months
// at most (a month is 365.2425 / 12 days here), so the last two numbers are approximate.
void CvGameTextMgr::setLongCountStr(CvWString& szString, int iGameTurn)
{
	const int iDaysPerBaktun = 144000;
	const int iDaysPerKatun = 7200;
	const int iDaysPerTun = 360;
	const int iDaysPerWinal = 20;
	const int iDaysPerCycle = 13 * iDaysPerBaktun;
	CvGame& kGame = GC.getGameINLINE();
	int iNumMonths = std::max(1, GC.getNumMonthInfos());
	int iTurnMonth = getTurnMonthForGame(iGameTurn, kGame.getStartYear(), kGame.getCalendar(), kGame.getGameSpeedType());
	// Months from December 2012, whose day 21 is 13.0.0.0.0
	int iMonthsFrom2012 = iTurnMonth - (2012 * iNumMonths + iNumMonths - 1);
	int iDays = iDaysPerCycle - 20 + (int)floor(iMonthsFrom2012 * 365.2425 / iNumMonths);
	while (iDays < 0)
	{
		iDays += iDaysPerCycle;
	}

	CvWString szDate;
	szDate.Format(L"%d.%d.%d.%d.%d", iDays / iDaysPerBaktun, (iDays % iDaysPerBaktun) / iDaysPerKatun, (iDays % iDaysPerKatun) / iDaysPerTun,
		(iDays % iDaysPerTun) / iDaysPerWinal, iDays % iDaysPerWinal);
	szString = gDLL->getText("TXT_KEY_TIME_LONG_COUNT", szDate.GetCString());
}

// City effects of the specialist (added by Trait Workshop). The lines of the same effects of the buildings are reused
void CvGameTextMgr::parseSpecialistCityEffectsHelp(CvWStringBuffer &szHelpString, SpecialistTypes eSpecialist)
{
	const CvSpecialistInfo& kSpecialist = GC.getSpecialistInfo(eSpecialist);
	CvWString szFirstBuffer;
	CvWString szFeature;
	int aiCommerces[NUM_COMMERCE_TYPES];
	int aiYields[NUM_YIELD_TYPES];
	int iLast;
	int iValue;
	int iI;

	for (iI = 0; iI < NUM_YIELD_TYPES; iI++)
	{
		aiYields[iI] = kSpecialist.getYieldModifier(iI);
	}
	setYieldChangeHelp(szHelpString, L"", L"", L"", aiYields, true);

	for (iI = 0; iI < NUM_COMMERCE_TYPES; iI++)
	{
		aiCommerces[iI] = kSpecialist.getExtraSpecialistCommerce(iI);
	}
	setCommerceChangeHelp(szHelpString, L"", L"", gDLL->getText("TXT_KEY_SPECIALIST_PER_SPECIALIST_IN_CITY"), aiCommerces);

	for (iI = 0; iI < NUM_COMMERCE_TYPES; iI++)
	{
		aiCommerces[iI] = kSpecialist.getCommerceModifier(iI);
	}
	setCommerceChangeHelp(szHelpString, L"", L"", L"", aiCommerces, true);

	// FreeSpecialistCounts: the line of the buildings
	for (iI = 0; iI < GC.getNumSpecialistInfos(); iI++)
	{
		if (kSpecialist.getFreeSpecialistCount(iI) > 0)
		{
			szHelpString.append(NEWLINE);
			szHelpString.append(gDLL->getText("TXT_KEY_BUILDING_FREE_SPECIALIST", kSpecialist.getFreeSpecialistCount(iI), GC.getSpecialistInfo((SpecialistTypes)iI).getTextKeyWide()));
		}
	}

	if (kSpecialist.isNoUnhappiness())
	{
		szHelpString.append(NEWLINE);
		szHelpString.append(gDLL->getText("TXT_KEY_BUILDING_NO_UNHAPPY"));
	}

	iLast = 0;
	for (iI = 0; iI < GC.getNumFeatureInfos(); iI++)
	{
		iValue = kSpecialist.getFeatureHappinessChange(iI);
		if (iValue != 0)
		{
			szFirstBuffer.Format(L"%s%s", NEWLINE, gDLL->getText("TXT_KEY_CIVIC_FEATURE_HAPPINESS", abs(iValue), ((iValue > 0) ? gDLL->getSymbolID(HAPPY_CHAR) : gDLL->getSymbolID(UNHAPPY_CHAR))).c_str());
			szFeature.Format(L"<link=literal>%s</link>", GC.getFeatureInfo((FeatureTypes)iI).getDescription());
			setListHelp(szHelpString, szFirstBuffer, szFeature, L", ", (iValue != iLast));
			iLast = iValue;
		}
	}

	if (kSpecialist.getGreatPeopleRateModifier() != 0)
	{
		szHelpString.append(NEWLINE);
		szHelpString.append(gDLL->getText("TXT_KEY_BUILDING_BIRTH_RATE_MOD", kSpecialist.getGreatPeopleRateModifier()));
	}

	if (kSpecialist.getMaintenanceModifier() != 0)
	{
		szHelpString.append(NEWLINE);
		szHelpString.append(gDLL->getText("TXT_KEY_BUILDING_MAINT_MOD", kSpecialist.getMaintenanceModifier()));
	}

	if (kSpecialist.getDefense() != 0)
	{
		szHelpString.append(NEWLINE);
		szHelpString.append(gDLL->getText("TXT_KEY_BUILDING_DEFENSE_MOD", kSpecialist.getDefense()));
	}

	if (kSpecialist.getBombardDefense() != 0)
	{
		szHelpString.append(NEWLINE);
		szHelpString.append(gDLL->getText("TXT_KEY_BUILDING_BOMBARD_DEFENSE_MOD", -kSpecialist.getBombardDefense()));
	}

	if (kSpecialist.getEspionageDefense() != 0)
	{
		szHelpString.append(NEWLINE);
		szHelpString.append(gDLL->getText("TXT_KEY_BUILDING_ESPIONAGE_DEFENSE_MOD", kSpecialist.getEspionageDefense()));
	}

	if (kSpecialist.getDomesticGreatGeneralRateModifier() != 0)
	{
		szHelpString.append(NEWLINE);
		szHelpString.append(gDLL->getText("TXT_KEY_SPECIALIST_CITY_GREAT_GENERAL_MOD", kSpecialist.getDomesticGreatGeneralRateModifier()));
	}

	if (kSpecialist.isNoAnarchyDisorder())
	{
		szHelpString.append(NEWLINE);
		szHelpString.append(gDLL->getText("TXT_KEY_SPECIALIST_NO_ANARCHY_DISORDER"));
	}

	if (kSpecialist.isExclusiveSettle())
	{
		szHelpString.append(NEWLINE);
		szHelpString.append(gDLL->getText("TXT_KEY_SPECIALIST_EXCLUSIVE_SETTLE"));
	}
}

// The part of parsePromotionHelp for status promotions and combat results (iExpireChance, PromotionCombatApply, capture, enslavement...) (added by Trait Workshop)
void CvGameTextMgr::parsePromotionStatusEffects(CvWStringBuffer& szBuffer, PromotionTypes ePromotion, const wchar* pcNewline)
{
	int iI;

	// Status and combat result tags (added by Trait Workshop)
	if (GC.getPromotionInfo(ePromotion).getExpireChance() > 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_EXPIRE_CHANCE", GC.getPromotionInfo(ePromotion).getExpireChance()));
	}

	if (GC.getPromotionInfo(ePromotion).isRemovedByCombat())
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_REMOVED_BY_COMBAT"));
	}

	if (GC.getPromotionInfo(ePromotion).isRemovedWhenHealed())
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_REMOVED_WHEN_HEALED"));
	}

	if (GC.getPromotionInfo(ePromotion).getFreeXPPerTurn() > 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_FREE_XP_PER_TURN", GC.getPromotionInfo(ePromotion).getFreeXPPerTurn(), GC.getPromotionInfo(ePromotion).getFreeXPCap()));
	}

	if (GC.getPromotionInfo(ePromotion).getPromotionCombatApply() != NO_PROMOTION)
	{
		szBuffer.append(pcNewline);
		if (GC.getPromotionInfo(ePromotion).getPromotionCombatApplyChance() >= 100)
		{
			szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_COMBAT_APPLY", GC.getPromotionInfo((PromotionTypes)GC.getPromotionInfo(ePromotion).getPromotionCombatApply()).getTextKeyWide()));
		}
		else
		{
			szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_COMBAT_APPLY_CHANCE", GC.getPromotionInfo((PromotionTypes)GC.getPromotionInfo(ePromotion).getPromotionCombatApply()).getTextKeyWide(), GC.getPromotionInfo(ePromotion).getPromotionCombatApplyChance()));
		}
	}

	if (GC.getPromotionInfo(ePromotion).getGoldFromCombat() != 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_GOLD_FROM_COMBAT", GC.getPromotionInfo(ePromotion).getGoldFromCombat()));
	}

	// iCombatGoldPerStrength (added by Trait Workshop)
	if (GC.getPromotionInfo(ePromotion).getCombatGoldPerStrength() != 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_COMBAT_GOLD_PER_STRENGTH", GC.getPromotionInfo(ePromotion).getCombatGoldPerStrength()));
	}

	if (GC.getPromotionInfo(ePromotion).getCombatCapturePercent() != 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_COMBAT_CAPTURE", GC.getPromotionInfo(ePromotion).getCombatCapturePercent()));
	}

	// Combat results (added by Trait Workshop)
	if (GC.getPromotionInfo(ePromotion).getCombatHealPercent() != 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_COMBAT_HEAL_PERCENT", GC.getPromotionInfo(ePromotion).getCombatHealPercent()));
	}

	if (GC.getPromotionInfo(ePromotion).getEnslavementChance() > 0)
	{
		if (GC.getPromotionInfo(ePromotion).getEnslavedUnitClass() != NO_UNITCLASS)
		{
			szBuffer.append(pcNewline);
			szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_ENSLAVEMENT", GC.getPromotionInfo(ePromotion).getEnslavementChance(), GC.getUnitClassInfo((UnitClassTypes)GC.getPromotionInfo(ePromotion).getEnslavedUnitClass()).getTextKeyWide()));
		}

		for (iI = 0; iI < GC.getPromotionInfo(ePromotion).getNumEnslavementUnitClasses(); iI++)
		{
			szBuffer.append(pcNewline);
			if (GC.getPromotionInfo(ePromotion).getEnslavementUnitClassEnslaved(iI) == NO_UNITCLASS)
			{
				szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_ENSLAVEMENT_NOT", GC.getUnitClassInfo((UnitClassTypes)GC.getPromotionInfo(ePromotion).getEnslavementUnitClassType(iI)).getTextKeyWide()));
			}
			else
			{
				szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_ENSLAVEMENT_UNITCLASS", GC.getPromotionInfo(ePromotion).getEnslavementChance(), GC.getUnitClassInfo((UnitClassTypes)GC.getPromotionInfo(ePromotion).getEnslavementUnitClassType(iI)).getTextKeyWide(), GC.getUnitClassInfo((UnitClassTypes)GC.getPromotionInfo(ePromotion).getEnslavementUnitClassEnslaved(iI)).getTextKeyWide()));
			}
		}
	}

	if (GC.getPromotionInfo(ePromotion).getCombatGoldStealPercent() > 0)
	{
		szBuffer.append(pcNewline);
		if (GC.getPromotionInfo(ePromotion).getCombatGoldStealMax() > 0)
		{
			szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_COMBAT_GOLD_STEAL_MAX", GC.getPromotionInfo(ePromotion).getCombatGoldStealPercent(), GC.getPromotionInfo(ePromotion).getCombatGoldStealMax()));
		}
		else
		{
			szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_COMBAT_GOLD_STEAL", GC.getPromotionInfo(ePromotion).getCombatGoldStealPercent()));
		}
	}

	if (GC.getPromotionInfo(ePromotion).getCombatPromotionStealChance() > 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_COMBAT_PROMOTION_STEAL", GC.getPromotionInfo(ePromotion).getCombatPromotionStealChance()));
	}
}

// The part of parsePromotionHelp for the map (ImpassablePlotPassages, iRiverCrossingDamagePercent, FeatureSpreads) (added by Trait Workshop)
void CvGameTextMgr::parsePromotionMapEffects(CvWStringBuffer& szBuffer, PromotionTypes ePromotion, const wchar* pcNewline)
{
	int iI;

	// ImpassablePlotPassages (added by Trait Workshop)
	for (iI = 0; iI < GC.getPromotionInfo(ePromotion).getNumImpassablePlotPassages(); ++iI)
	{
		int iPassageTerrain = GC.getPromotionInfo(ePromotion).getImpassablePlotPassageTerrain(iI);
		int iPassageFeature = GC.getPromotionInfo(ePromotion).getImpassablePlotPassageFeature(iI);
		int iPassageDamage = GC.getPromotionInfo(ePromotion).getImpassablePlotPassageDamage(iI);
		CvWString szPassage = (iPassageFeature != NO_FEATURE) ? GC.getFeatureInfo((FeatureTypes)iPassageFeature).getDescription() : GC.getTerrainInfo((TerrainTypes)iPassageTerrain).getDescription();

		szBuffer.append(pcNewline);
		if (iPassageDamage > 0)
		{
			szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_IMPASSABLE_PASSAGE_DAMAGE", szPassage.GetCString(), iPassageDamage));
		}
		else
		{
			szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_IMPASSABLE_PASSAGE", szPassage.GetCString()));
		}

		if (GC.getPromotionInfo(ePromotion).getImpassablePlotPassageMoveCost(iI) > 0)
		{
			szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_IMPASSABLE_PASSAGE_MOVE_COST", GC.getPromotionInfo(ePromotion).getImpassablePlotPassageMoveCost(iI)));
		}

		if (GC.getPromotionInfo(ePromotion).isImpassablePlotPassageRemoveFeature(iI))
		{
			szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_IMPASSABLE_PASSAGE_REMOVE"));
		}
	}

	// iRiverCrossingDamagePercent (added by Trait Workshop)
	if (GC.getPromotionInfo(ePromotion).getRiverCrossingDamagePercent() != 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_RIVER_CROSSING_DAMAGE", GC.getPromotionInfo(ePromotion).getRiverCrossingDamagePercent()));
	}

	// FeatureSpreads (added by Trait Workshop)
	for (iI = 0; iI < GC.getPromotionInfo(ePromotion).getNumFeatureSpreads(); iI++)
	{
		CvPromotionInfo& kSpreadPromotion = GC.getPromotionInfo(ePromotion);
		const char* szSpreadKey = "TXT_KEY_PROMOTION_FEATURE_SPREAD_PLOT";
		if (kSpreadPromotion.getFeatureSpreadRange(iI) > 0)
		{
			szSpreadKey = (kSpreadPromotion.isFeatureSpreadNotOwnPlot(iI) ? "TXT_KEY_PROMOTION_FEATURE_SPREAD_AROUND" : "TXT_KEY_PROMOTION_FEATURE_SPREAD_AREA");
		}
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText(szSpreadKey, kSpreadPromotion.getFeatureSpreadChance(iI), GC.getFeatureInfo((FeatureTypes)kSpreadPromotion.getFeatureSpreadFeature(iI)).getTextKeyWide(), kSpreadPromotion.getFeatureSpreadRange(iI)));
		if (kSpreadPromotion.isFeatureSpreadForce(iI))
		{
			szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_FEATURE_SPREAD_FORCE"));
		}
	}
}

// The part of parsePromotionHelp for special abilities (bHiddenNationality, bChooseGoody, bNoDamagePenalty, iCombatPercentInBorders, PromotionVictory) (added by Trait Workshop)
void CvGameTextMgr::parsePromotionSpecialEffects(CvWStringBuffer& szBuffer, PromotionTypes ePromotion, const wchar* pcNewline)
{
	int iAttitude;

	// BonusAffinities (added by Trait Workshop)
	for (int iAffinityBonus = 0; iAffinityBonus < GC.getNumBonusInfos(); ++iAffinityBonus)
	{
		if (GC.getPromotionInfo(ePromotion).getBonusAffinity(iAffinityBonus) != 0)
		{
			szBuffer.append(pcNewline);
			szBuffer.append(gDLL->getText("TXT_KEY_BONUS_AFFINITY", GC.getPromotionInfo(ePromotion).getBonusAffinity(iAffinityBonus), getLinkText(GC.getBonusInfo((BonusTypes)iAffinityBonus).getDescription()).GetCString()));
		}
	}

	// BonusCombatPercents and iBonusCombatMaxPercent (added by Trait Workshop)
	if (GC.getPromotionInfo(ePromotion).isBonusCombat())
	{
		for (int iCombatBonus = 0; iCombatBonus < GC.getNumBonusInfos(); ++iCombatBonus)
		{
			if (GC.getPromotionInfo(ePromotion).getBonusCombatPercent(iCombatBonus) != 0)
			{
				szBuffer.append(pcNewline);
				szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_BONUS_COMBAT", GC.getPromotionInfo(ePromotion).getBonusCombatPercent(iCombatBonus), getLinkText(GC.getBonusInfo((BonusTypes)iCombatBonus).getDescription()).GetCString()));
			}
		}

		if (GC.getPromotionInfo(ePromotion).getBonusCombatMaxPercent() > 0)
		{
			szBuffer.append(pcNewline);
			szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_BONUS_COMBAT_MAX", GC.getPromotionInfo(ePromotion).getBonusCombatMaxPercent()));
		}
	}

	// iWarWearinessCombatPercent, iWarWearinessCombatMaxPercent, iStrongerEnemyCombatPercent (added by Trait Workshop)
	if (GC.getPromotionInfo(ePromotion).getWarWearinessCombatPercent() != 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_WAR_WEARINESS_COMBAT", GC.getPromotionInfo(ePromotion).getWarWearinessCombatPercent()));
		if (GC.getPromotionInfo(ePromotion).getWarWearinessCombatMaxPercent() > 0)
		{
			szBuffer.append(pcNewline);
			szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_WAR_WEARINESS_COMBAT_MAX", GC.getPromotionInfo(ePromotion).getWarWearinessCombatMaxPercent()));
		}
	}

	if (GC.getPromotionInfo(ePromotion).getStrongerEnemyCombatPercent() != 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_STRONGER_ENEMY_COMBAT", GC.getPromotionInfo(ePromotion).getStrongerEnemyCombatPercent()));
	}

	// iFormerMasterCombatPercent (added by Trait Workshop)
	if (GC.getPromotionInfo(ePromotion).getFormerMasterCombatPercent() != 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_FORMER_MASTER_COMBAT", GC.getPromotionInfo(ePromotion).getFormerMasterCombatPercent()));
	}

	// ConditionalCombat/TechGap (added by Trait Workshop)
	if (GC.getPromotionInfo(ePromotion).getTechGapPerTech() != 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_TECH_GAP_PER_TECH_COMBAT", GC.getPromotionInfo(ePromotion).getTechGapPerTech()));
	}

	if (GC.getPromotionInfo(ePromotion).getTechGapPerTechCost() != 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_TECH_GAP_PER_COST_COMBAT", GC.getPromotionInfo(ePromotion).getTechGapPerTechCost()));
	}

	if ((GC.getPromotionInfo(ePromotion).getTechGapPerTech() != 0 || GC.getPromotionInfo(ePromotion).getTechGapPerTechCost() != 0) && GC.getPromotionInfo(ePromotion).getTechGapMaxPercent() > 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_TECH_GAP_MAX", GC.getPromotionInfo(ePromotion).getTechGapMaxPercent()));
	}

	// ConditionalCombat/iRevenge (added by Trait Workshop)
	if (GC.getPromotionInfo(ePromotion).getRevengeCombatPercent() != 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_REVENGE_COMBAT", GC.getPromotionInfo(ePromotion).getRevengeCombatPercent()));
	}

	// ConditionalCombat/iDefense (added by Trait Workshop)
	if (GC.getPromotionInfo(ePromotion).getDefenseCombatPercent() != 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_DEFENSE_COMBAT", GC.getPromotionInfo(ePromotion).getDefenseCombatPercent()));
	}

	// ConditionalCombat/AttitudeCombatPercents (added by Trait Workshop): from furious to friendly, then the cap
	for (iAttitude = 0; iAttitude < NUM_ATTITUDE_TYPES; iAttitude++)
	{
		if (GC.getPromotionInfo(ePromotion).getAttitudeCombatPercent(iAttitude) != 0)
		{
			szBuffer.append(pcNewline);
			szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_ATTITUDE_COMBAT", GC.getAttitudeInfo((AttitudeTypes)iAttitude).getTextKeyWide(), GC.getPromotionInfo(ePromotion).getAttitudeCombatPercent(iAttitude)));
		}
	}
	if (GC.getPromotionInfo(ePromotion).isAttitudeCombat() && GC.getPromotionInfo(ePromotion).getAttitudeCombatMaxPercent() >= 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_ATTITUDE_COMBAT_MAX", GC.getPromotionInfo(ePromotion).getAttitudeCombatMaxPercent()));
	}

	// ConditionalCombat/iAnarchy and iGoldenAge (added by Trait Workshop)
	if (GC.getPromotionInfo(ePromotion).getAnarchyCombatPercent() != 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_ANARCHY_COMBAT", GC.getPromotionInfo(ePromotion).getAnarchyCombatPercent()));
	}
	if (GC.getPromotionInfo(ePromotion).getGoldenAgeCombatPercent() != 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_GOLDEN_AGE_COMBAT", GC.getPromotionInfo(ePromotion).getGoldenAgeCombatPercent()));
	}

	// AttackFromTerrains / AttackFromFeatures (added by Trait Workshop): the terrains have no Civilopedia link here (TERRAIN_HILL and
	// TERRAIN_PEAK are not real terrains)
	if (GC.getPromotionInfo(ePromotion).isAttackFromPlot())
	{
		for (int iFromTerrain = 0; iFromTerrain < GC.getNumTerrainInfos(); ++iFromTerrain)
		{
			if (GC.getPromotionInfo(ePromotion).getAttackFromTerrainPercent(iFromTerrain) != 0)
			{
				szBuffer.append(pcNewline);
				szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_ATTACK_FROM", GC.getPromotionInfo(ePromotion).getAttackFromTerrainPercent(iFromTerrain), GC.getTerrainInfo((TerrainTypes)iFromTerrain).getTextKeyWide()));
			}
		}

		for (int iFromFeature = 0; iFromFeature < GC.getNumFeatureInfos(); ++iFromFeature)
		{
			if (GC.getPromotionInfo(ePromotion).getAttackFromFeaturePercent(iFromFeature) != 0)
			{
				szBuffer.append(pcNewline);
				szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_ATTACK_FROM", GC.getPromotionInfo(ePromotion).getAttackFromFeaturePercent(iFromFeature), GC.getFeatureInfo((FeatureTypes)iFromFeature).getTextKeyWide()));
			}
		}
	}

	// BuildingCombatPercents (added by Trait Workshop): a building class by its default building (with a link), a special
	// building by its name (no Civilopedia page)
	for (int iBuildingCombat = 0; iBuildingCombat < GC.getPromotionInfo(ePromotion).getNumBuildingCombatPercents(); ++iBuildingCombat)
	{
		CvWString szBuildingName;
		int iCombatBuildingClass = GC.getPromotionInfo(ePromotion).getBuildingCombatBuildingClass(iBuildingCombat);
		int iCombatSpecialBuilding = GC.getPromotionInfo(ePromotion).getBuildingCombatSpecialBuilding(iBuildingCombat);

		if (iCombatBuildingClass != NO_BUILDINGCLASS)
		{
			BuildingTypes eCombatBuilding = (BuildingTypes)GC.getBuildingClassInfo((BuildingClassTypes)iCombatBuildingClass).getDefaultBuildingIndex();
			if (eCombatBuilding != NO_BUILDING)
			{
				szBuildingName = getLinkText(GC.getBuildingInfo(eCombatBuilding).getDescription());
			}
			else
			{
				szBuildingName = GC.getBuildingClassInfo((BuildingClassTypes)iCombatBuildingClass).getDescription();
			}
		}
		else if (iCombatSpecialBuilding != NO_SPECIALBUILDING)
		{
			szBuildingName = GC.getSpecialBuildingInfo((SpecialBuildingTypes)iCombatSpecialBuilding).getDescription();
		}

		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_BUILDING_COMBAT", GC.getPromotionInfo(ePromotion).getBuildingCombatPercent(iBuildingCombat), szBuildingName.GetCString()));
		if (GC.getPromotionInfo(ePromotion).isBuildingCombatStateReligion(iBuildingCombat))
		{
			szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_BUILDING_COMBAT_STATE_RELIGION"));
		}
	}

	if (GC.getPromotionInfo(ePromotion).isBuildingCombat() && GC.getPromotionInfo(ePromotion).getBuildingCombatMaxPercent() >= 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_BUILDING_COMBAT_MAX", GC.getPromotionInfo(ePromotion).getBuildingCombatMaxPercent()));
	}

	// Encirclement (added by Trait Workshop)
	if (GC.getPromotionInfo(ePromotion).isEncirclement())
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_ENCIRCLEMENT", GC.getPromotionInfo(ePromotion).getEncirclementSidePercent(), GC.getPromotionInfo(ePromotion).getEncirclementRearPercent()));

		if (GC.getPromotionInfo(ePromotion).getEncirclementMaxUnitsPerPlot() >= 0)
		{
			szBuffer.append(pcNewline);
			szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_ENCIRCLEMENT_MAX", GC.getPromotionInfo(ePromotion).getEncirclementMaxUnitsPerPlot()));
		}
	}

	// bHiddenNationality (added by Trait Workshop)
	if (GC.getPromotionInfo(ePromotion).isHiddenNationality())
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_HIDDEN_NATIONALITY"));
	}

	// bChooseGoody (added by Trait Workshop)
	if (GC.getPromotionInfo(ePromotion).isChooseGoody())
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_CHOOSE_GOODY"));
	}

	// bNoDamagePenalty (added by Trait Workshop)
	if (GC.getPromotionInfo(ePromotion).isNoDamagePenalty())
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_NO_DAMAGE_PENALTY"));
	}

	if (GC.getPromotionInfo(ePromotion).getCombatPercentInBorders() != 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_COMBAT_PERCENT_IN_BORDERS", GC.getPromotionInfo(ePromotion).getCombatPercentInBorders()));
	}

	// iCombatPercentOverseas (added by Trait Workshop)
	if (GC.getPromotionInfo(ePromotion).getCombatPercentOverseas() != 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_COMBAT_PERCENT_OVERSEAS", GC.getPromotionInfo(ePromotion).getCombatPercentOverseas()));
	}

	// bRivalTerritory (added by Trait Workshop)
	if (GC.getPromotionInfo(ePromotion).isRivalTerritory())
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_RIVAL_TERRITORY"));
	}

	// bRiverNavigation, bFreeEmbark, bPillageNoMoveCost, iPillageHealPercent (added by Trait Workshop)
	if (GC.getPromotionInfo(ePromotion).isRiverNavigation())
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_RIVER_NAVIGATION"));
	}

	// bRiverAttack (added by Trait Workshop)
	if (GC.getPromotionInfo(ePromotion).isRiverAttack())
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_RIVER_ATTACK"));
	}

	// bForcedLabor (added by Trait Workshop)
	if (GC.getPromotionInfo(ePromotion).isForcedLabor())
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_FORCED_LABOR"));
	}

	// Construction (added by Trait Workshop)
	if (GC.getPromotionInfo(ePromotion).isConstruction())
	{
		CvWString szBuilds;
		for (int iBuild = 0; iBuild < GC.getPromotionInfo(ePromotion).getNumConstructionBuilds(); iBuild++)
		{
			if (!szBuilds.empty())
			{
				szBuilds += L", ";
			}
			szBuilds += GC.getBuildInfo((BuildTypes)GC.getPromotionInfo(ePromotion).getConstructionBuild(iBuild)).getDescription();
		}
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_CONSTRUCTION_BUILDS", szBuilds.GetCString()));
	}

	if (GC.getPromotionInfo(ePromotion).getConstructionWorkRate() != 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_CONSTRUCTION_WORK_RATE", GC.getPromotionInfo(ePromotion).getConstructionWorkRate()));
	}

	if (GC.getPromotionInfo(ePromotion).isFreeEmbark())
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_FREE_EMBARK"));
	}

	// Shipwreck (added by Trait Workshop)
	if (GC.getPromotionInfo(ePromotion).getShipwreckRange() > 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_SHIPWRECK", GC.getPromotionInfo(ePromotion).getShipwreckRange()));

		if (GC.getPromotionInfo(ePromotion).getNumShipwreckDeadlyTerrains() > 0)
		{
			CvWString szTerrains;
			for (int iTerrain = 0; iTerrain < GC.getPromotionInfo(ePromotion).getNumShipwreckDeadlyTerrains(); iTerrain++)
			{
				if (!szTerrains.empty())
				{
					szTerrains += L", ";
				}
				szTerrains += GC.getTerrainInfo((TerrainTypes)GC.getPromotionInfo(ePromotion).getShipwreckDeadlyTerrain(iTerrain)).getDescription();
			}
			szBuffer.append(pcNewline);
			szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_SHIPWRECK_DEADLY", szTerrains.GetCString()));
		}

		if (GC.getPromotionInfo(ePromotion).getShipwreckHealthPercent() > 0 && GC.getPromotionInfo(ePromotion).getShipwreckHealthPercent() < 100)
		{
			szBuffer.append(pcNewline);
			szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_SHIPWRECK_HEALTH", GC.getPromotionInfo(ePromotion).getShipwreckHealthPercent()));
		}
	}

	if (GC.getPromotionInfo(ePromotion).isPillageNoMoveCost())
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_PILLAGE_NO_MOVE_COST"));
	}

	if (GC.getPromotionInfo(ePromotion).getPillageHealPercent() > 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_PILLAGE_HEAL", GC.getPromotionInfo(ePromotion).getPillageHealPercent()));
	}

	// iPillageExperience (added by Trait Workshop)
	if (GC.getPromotionInfo(ePromotion).getPillageExperience() > 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_PILLAGE_EXPERIENCE", GC.getPromotionInfo(ePromotion).getPillageExperience()));
	}

	// iOtherReligionCombatPercent, iStateReligionCityAttack (added by Trait Workshop)
	if (GC.getPromotionInfo(ePromotion).getOtherReligionCombatPercent() != 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_OTHER_RELIGION_COMBAT", GC.getPromotionInfo(ePromotion).getOtherReligionCombatPercent()));
	}

	// iGoldenAgeAdvantageCombatPercent (added by Trait Workshop)
	if (GC.getPromotionInfo(ePromotion).getGoldenAgeAdvantageCombatPercent() != 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_GOLDEN_AGE_ADVANTAGE_COMBAT", GC.getPromotionInfo(ePromotion).getGoldenAgeAdvantageCombatPercent()));
	}

	if (GC.getPromotionInfo(ePromotion).getStateReligionCityAttack() != 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_STATE_RELIGION_CITY_ATTACK", GC.getPromotionInfo(ePromotion).getStateReligionCityAttack()));
	}

	// iConqueredCityAttack (added by Trait Workshop)
	if (GC.getPromotionInfo(ePromotion).getConqueredCityAttack() != 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_CONQUERED_CITY_ATTACK", GC.getPromotionInfo(ePromotion).getConqueredCityAttack()));
	}

	if (GC.getPromotionInfo(ePromotion).getPromotionVictory() != NO_PROMOTION)
	{
		szBuffer.append(pcNewline);
		if (GC.getPromotionInfo(ePromotion).getPromotionVictoryChance() >= 100)
		{
			szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_VICTORY", GC.getPromotionInfo((PromotionTypes)GC.getPromotionInfo(ePromotion).getPromotionVictory()).getTextKeyWide()));
		}
		else
		{
			szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_VICTORY_CHANCE", GC.getPromotionInfo((PromotionTypes)GC.getPromotionInfo(ePromotion).getPromotionVictory()).getTextKeyWide(), GC.getPromotionInfo(ePromotion).getPromotionVictoryChance()));
		}
	}
}

// PrereqOrTraits of units, buildings and civics: "Requires Trait A or Trait B". The trait names link to the trait pages.
void CvGameTextMgr::buildPrereqOrTraitsString(CvWStringBuffer& szBuffer, const std::vector<int>& aiPrereqOrTraits)
{
	CvWString szTempBuffer;
	CvWString szTrait;
	bool bFirst = true;
	int iI;

	for (iI = 0; iI < (int)aiPrereqOrTraits.size(); iI++)
	{
		szTempBuffer.Format(L"%s%s", NEWLINE, gDLL->getText("TXT_KEY_REQUIRES").c_str());
		szTrait.Format(L"<link=literal>%s</link>", GC.getTraitInfo((TraitTypes)aiPrereqOrTraits[iI]).getDescription());
		setListHelp(szBuffer, szTempBuffer, szTrait, gDLL->getText("TXT_KEY_OR").c_str(), bFirst);
		bFirst = false;
	}

	if (!bFirst)
	{
		szBuffer.append(ENDCOLR);
	}
}

// FreeTraits of civics, buildings and techs: "Gives Trait A, Trait B" (added by Trait Workshop). The trait names link to the
// trait pages.
void CvGameTextMgr::buildFreeTraitsString(CvWStringBuffer& szBuffer, const std::vector<int>& aiFreeTraits)
{
	CvWString szTempBuffer;
	CvWString szTrait;
	bool bFirst = true;
	int iI;

	for (iI = 0; iI < (int)aiFreeTraits.size(); iI++)
	{
		szTempBuffer.Format(L"%s%s", NEWLINE, gDLL->getText("TXT_KEY_FREE_TRAITS").c_str());
		szTrait.Format(L"<link=literal>%s</link>", GC.getTraitInfo((TraitTypes)aiFreeTraits[iI]).getDescription());
		setListHelp(szBuffer, szTempBuffer, szTrait, L", ", bFirst);
		bFirst = false;
	}
}

// PrereqAndSettledSpecialists (bAnd) / PrereqOrSettledSpecialists of buildings: "Requires 2 settled Great Scientists and
// 1 settled Great Engineer" / "Requires 1 settled Great Scientist or 2 settled Great Engineers" (added by Trait Workshop). The
// specialist names link to the specialist pages.
void CvGameTextMgr::buildPrereqSettledSpecialistsString(CvWStringBuffer& szBuffer, BuildingTypes eBuilding, bool bAnd)
{
	CvBuildingInfo& kBuilding = GC.getBuildingInfo(eBuilding);
	CvWString szTempBuffer;
	CvWString szSpecialist;
	bool bFirst = true;
	int iNum = (bAnd ? kBuilding.getNumPrereqAndSettledSpecialists() : kBuilding.getNumPrereqOrSettledSpecialists());
	int iI;

	for (iI = 0; iI < iNum; iI++)
	{
		szTempBuffer.Format(L"%s%s", NEWLINE, gDLL->getText("TXT_KEY_REQUIRES").c_str());
		szSpecialist.Format(L"<link=literal>%s</link>", GC.getSpecialistInfo((SpecialistTypes)(bAnd ? kBuilding.getPrereqAndSettledSpecialistType(iI) : kBuilding.getPrereqOrSettledSpecialistType(iI))).getDescription());
		szSpecialist = gDLL->getText("TXT_KEY_SETTLED_SPECIALIST_NUM", szSpecialist.GetCString(), (bAnd ? kBuilding.getPrereqAndSettledSpecialistNum(iI) : kBuilding.getPrereqOrSettledSpecialistNum(iI)));
		setListHelp(szBuffer, szTempBuffer, szSpecialist, gDLL->getText(bAnd ? "TXT_KEY_AND" : "TXT_KEY_OR").c_str(), bFirst);
		bFirst = false;
	}

	if (!bFirst)
	{
		szBuffer.append(ENDCOLR);
	}
}

// PrereqAndCivics (bAnd) / PrereqOrCivics of buildings: "Requires Slavery and Paganism" / "Requires Slavery or Serfdom"
// (added by Trait Workshop). The civic names link to the civic pages.
void CvGameTextMgr::buildPrereqCivicsString(CvWStringBuffer& szBuffer, BuildingTypes eBuilding, bool bAnd)
{
	CvBuildingInfo& kBuilding = GC.getBuildingInfo(eBuilding);
	CvWString szTempBuffer;
	CvWString szCivic;
	bool bFirst = true;
	int iNum = (bAnd ? kBuilding.getNumPrereqAndCivics() : kBuilding.getNumPrereqOrCivics());
	int iI;

	for (iI = 0; iI < iNum; iI++)
	{
		szTempBuffer.Format(L"%s%s", NEWLINE, gDLL->getText("TXT_KEY_REQUIRES").c_str());
		szCivic.Format(L"<link=literal>%s</link>", GC.getCivicInfo((CivicTypes)(bAnd ? kBuilding.getPrereqAndCivic(iI) : kBuilding.getPrereqOrCivic(iI))).getDescription());
		setListHelp(szBuffer, szTempBuffer, szCivic, gDLL->getText(bAnd ? "TXT_KEY_AND" : "TXT_KEY_OR").c_str(), bFirst);
		bFirst = false;
	}

	if (!bFirst)
	{
		szBuffer.append(ENDCOLR);
	}
}

// The changes of a building that depend on something its owner has, one group per tech or resource: "With Pottery: +2 gold", "With
// Mysticism: +2 happy", "With Writing: Scientist slots +1" (added by Trait Workshop). Always all of them, like the other effects
// of the building: the player can see what is still to come.
void CvGameTextMgr::buildBuildingChangesString(CvWStringBuffer& szBuffer, BuildingTypes eBuilding)
{
	CvBuildingInfo& kBuilding = GC.getBuildingInfo(eBuilding);
	std::vector<int> aiDone;
	CvWString szSource;
	CvWString szTempBuffer;
	int aiYields[NUM_YIELD_TYPES];
	int aiCommerces[NUM_COMMERCE_TYPES];
	int iHappiness;
	int iHealth;
	int iI, iJ;

	for (iI = 0; iI < kBuilding.getNumBuildingChanges(); iI++)
	{
		const BuildingChange& kFirst = kBuilding.getBuildingChange(iI);

		// The changes are in the order of the XML lists, so the same tech or resource can appear in several places
		if (std::find(aiDone.begin(), aiDone.end(), kFirst.iSourceType * GC.getNumTechInfos() * GC.getNumBonusInfos() + kFirst.iSource) != aiDone.end())
		{
			continue;
		}
		aiDone.push_back(kFirst.iSourceType * GC.getNumTechInfos() * GC.getNumBonusInfos() + kFirst.iSource);

		switch (kFirst.iSourceType)
		{
		case BUILDINGCHANGE_SOURCE_BONUS:
			szSource = gDLL->getText("TXT_KEY_BUILDING_CHANGE_BONUS", GC.getBonusInfo((BonusTypes)kFirst.iSource).getTextKeyWide());
			break;
		case BUILDINGCHANGE_SOURCE_VICINITY_BONUS:
			szSource = gDLL->getText("TXT_KEY_BUILDING_CHANGE_VICINITY_BONUS", GC.getBonusInfo((BonusTypes)kFirst.iSource).getTextKeyWide());
			break;
		default:
			szSource = gDLL->getText("TXT_KEY_BUILDING_CHANGE_TECH", GC.getTechInfo((TechTypes)kFirst.iSource).getTextKeyWide());
			break;
		}

		for (iJ = 0; iJ < NUM_YIELD_TYPES; iJ++)
		{
			aiYields[iJ] = 0;
		}
		for (iJ = 0; iJ < NUM_COMMERCE_TYPES; iJ++)
		{
			aiCommerces[iJ] = 0;
		}
		iHappiness = 0;
		iHealth = 0;

		for (iJ = 0; iJ < kBuilding.getNumBuildingChanges(); iJ++)
		{
			const BuildingChange& kChange = kBuilding.getBuildingChange(iJ);

			if (kChange.iSourceType == kFirst.iSourceType && kChange.iSource == kFirst.iSource)
			{
				switch (kChange.iEffect)
				{
				case BUILDINGCHANGE_EFFECT_YIELD:
					aiYields[kChange.iIndex] += kChange.iChange;
					break;
				case BUILDINGCHANGE_EFFECT_COMMERCE:
					aiCommerces[kChange.iIndex] += kChange.iChange;
					break;
				case BUILDINGCHANGE_EFFECT_HAPPINESS:
					iHappiness += kChange.iChange;
					break;
				case BUILDINGCHANGE_EFFECT_HEALTH:
					iHealth += kChange.iChange;
					break;
				}
			}
		}

		setYieldChangeHelp(szBuffer, szSource, L": ", L"", aiYields);
		setCommerceChangeHelp(szBuffer, szSource, L": ", L"", aiCommerces);

		if (iHappiness != 0)
		{
			szTempBuffer.Format(L"%s%c%s: +%d%c", NEWLINE, gDLL->getSymbolID(BULLET_CHAR), szSource.GetCString(), abs(iHappiness), gDLL->getSymbolID((iHappiness > 0) ? HAPPY_CHAR : UNHAPPY_CHAR));
			szBuffer.append(szTempBuffer);
		}

		if (iHealth != 0)
		{
			szTempBuffer.Format(L"%s%c%s: +%d%c", NEWLINE, gDLL->getSymbolID(BULLET_CHAR), szSource.GetCString(), abs(iHealth), gDLL->getSymbolID((iHealth > 0) ? HEALTHY_CHAR : UNHEALTHY_CHAR));
			szBuffer.append(szTempBuffer);
		}

		for (iJ = 0; iJ < kBuilding.getNumBuildingChanges(); iJ++)
		{
			const BuildingChange& kChange = kBuilding.getBuildingChange(iJ);

			if (kChange.iSourceType == kFirst.iSourceType && kChange.iSource == kFirst.iSource && kChange.iEffect == BUILDINGCHANGE_EFFECT_SPECIALIST)
			{
				szBuffer.append(NEWLINE);
				szBuffer.append(gDLL->getText("TXT_KEY_BUILDING_CHANGE_SPECIALIST", szSource.GetCString(), GC.getSpecialistInfo((SpecialistTypes)kChange.iIndex).getTextKeyWide(), kChange.iChange));
			}
		}
	}
}

// iHappinessPercentPerPopulation / iHealthPercentPerPopulation of buildings: "Per 2 population: +1 happy" (added by this
// mod). A percent that does not divide 100 stays per 100 population: "Per 100 population: +30 happy".
void CvGameTextMgr::buildPerPopulationString(CvWStringBuffer& szBuffer, int iPercent, int iGoodSymbol, int iBadSymbol)
{
	CvWString szEffect;
	int iAbsPercent = abs(iPercent);

	if (iAbsPercent == 0)
	{
		return;
	}

	bool bDivides = (100 % iAbsPercent == 0);
	szEffect.Format(L"+%d%c", bDivides ? 1 : iAbsPercent, gDLL->getSymbolID((iPercent > 0) ? iGoodSymbol : iBadSymbol));

	szBuffer.append(NEWLINE);
	szBuffer.append(gDLL->getText("TXT_KEY_BUILDING_PER_POPULATION", bDivides ? (100 / iAbsPercent) : 100, szEffect.GetCString()));
}

// AngryYieldChanges and the like: "Per angry citizen: +1 production" (added by Trait Workshop). bIndent is the line format of the
// trait help
void CvGameTextMgr::buildMiseryChangesString(CvWStringBuffer& szBuffer, const int* piAngryYield, const int* piAngryCommerce, const int* piUnhealthyYield, const int* piUnhealthyCommerce, bool bIndent)
{
	CvWString szAngry = gDLL->getText("TXT_KEY_MISERY_PER_ANGRY");
	CvWString szUnhealthy = gDLL->getText("TXT_KEY_MISERY_PER_UNHEALTHY");

	if (bIndent)
	{
		szAngry = CvWString::format(L"%s  %c%s", NEWLINE, gDLL->getSymbolID(BULLET_CHAR), szAngry.GetCString());
		szUnhealthy = CvWString::format(L"%s  %c%s", NEWLINE, gDLL->getSymbolID(BULLET_CHAR), szUnhealthy.GetCString());
	}

	setYieldChangeHelp(szBuffer, szAngry, L": ", L"", piAngryYield, false, !bIndent);
	setCommerceChangeHelp(szBuffer, szAngry, L": ", L"", piAngryCommerce, false, !bIndent);
	setYieldChangeHelp(szBuffer, szUnhealthy, L": ", L"", piUnhealthyYield, false, !bIndent);
	setCommerceChangeHelp(szBuffer, szUnhealthy, L": ", L"", piUnhealthyCommerce, false, !bIndent);
}

// GlobalBuildingExtraCommerces of buildings: "All Libraries: +1 research" (added by Trait Workshop). The building names are those of
// the active player's civilization and link to the building pages.
void CvGameTextMgr::buildGlobalBuildingExtraCommercesString(CvWStringBuffer& szBuffer, BuildingTypes eBuilding)
{
	CvBuildingInfo& kBuilding = GC.getBuildingInfo(eBuilding);
	PlayerTypes eActivePlayer = GC.getGameINLINE().getActivePlayer();
	std::vector<int> aiDone;
	int aiCommerces[NUM_COMMERCE_TYPES];
	BuildingTypes eLoopBuilding;
	int iI, iJ;

	for (iI = 0; iI < kBuilding.getNumGlobalBuildingExtraCommerces(); iI++)
	{
		int iClass = kBuilding.getGlobalBuildingExtraCommerce(iI).iSource;

		if (std::find(aiDone.begin(), aiDone.end(), iClass) != aiDone.end())
		{
			continue;
		}
		aiDone.push_back(iClass);

		if (eActivePlayer != NO_PLAYER)
		{
			eLoopBuilding = (BuildingTypes)GET_PLAYER(eActivePlayer).getCivilizationBuilding(iClass);
		}
		else
		{
			eLoopBuilding = (BuildingTypes)GC.getBuildingClassInfo((BuildingClassTypes)iClass).getDefaultBuildingIndex();
		}

		if (eLoopBuilding == NO_BUILDING)
		{
			continue;
		}

		for (iJ = 0; iJ < NUM_COMMERCE_TYPES; iJ++)
		{
			aiCommerces[iJ] = 0;
		}

		for (iJ = 0; iJ < kBuilding.getNumGlobalBuildingExtraCommerces(); iJ++)
		{
			const BuildingChange& kExtra = kBuilding.getGlobalBuildingExtraCommerce(iJ);

			if (kExtra.iSource == iClass)
			{
				aiCommerces[kExtra.iIndex] += kExtra.iChange;
			}
		}

		setCommerceChangeHelp(szBuffer, gDLL->getText("TXT_KEY_BUILDING_GLOBAL_EXTRA_COMMERCE", GC.getBuildingInfo(eLoopBuilding).getTextKeyWide()), L": ", L"", aiCommerces);
	}
}

// One entry of a city radius prerequisite list of a building or a unit. The names link to their pages.
void CvGameTextMgr::appendPrereqVicinityItem(CvWStringBuffer& szBuffer, const char* szKey, const CvInfoBase& kInfo, bool& bFirst)
{
	CvWString szTempBuffer;
	CvWString szItem;

	szTempBuffer.Format(L"%s%s", NEWLINE, gDLL->getText(szKey).c_str());
	szItem.Format(L"<link=literal>%s</link>", kInfo.getDescription());
	setListHelp(szBuffer, szTempBuffer, szItem, gDLL->getText("TXT_KEY_OR").c_str(), bFirst);
	bFirst = false;
}

// City radius prerequisites of buildings and units: one line per list, "Requires in the city radius: Forest or Jungle" (added by this
// mod). All of them in the Civilopedia, only the ones the city does not meet in the game.
void CvGameTextMgr::buildPrereqVicinityString(CvWStringBuffer& szBuffer, const std::vector<int>& aiOrTerrains, const std::vector<int>& aiOrFeatures, const std::vector<int>& aiRawVicinityBonuses, const std::vector<int>& aiVicinityBonuses, const std::vector<int>& aiOrImprovements, bool bCivilopediaText, const CvCity* pCity)
{
	bool bFirst;
	int iI;

	if (bCivilopediaText || pCity == NULL || !pCity->hasPrereqOrTerrains(aiOrTerrains))
	{
		bFirst = true;
		for (iI = 0; iI < (int)aiOrTerrains.size(); iI++)
		{
			appendPrereqVicinityItem(szBuffer, "TXT_KEY_BUILDING_PREREQ_VICINITY", GC.getTerrainInfo((TerrainTypes)aiOrTerrains[iI]), bFirst);
		}
		if (!bFirst)
		{
			szBuffer.append(ENDCOLR);
		}
	}

	if (bCivilopediaText || pCity == NULL || !pCity->hasPrereqOrFeatures(aiOrFeatures))
	{
		bFirst = true;
		for (iI = 0; iI < (int)aiOrFeatures.size(); iI++)
		{
			appendPrereqVicinityItem(szBuffer, "TXT_KEY_BUILDING_PREREQ_VICINITY", GC.getFeatureInfo((FeatureTypes)aiOrFeatures[iI]), bFirst);
		}
		if (!bFirst)
		{
			szBuffer.append(ENDCOLR);
		}
	}

	if (bCivilopediaText || pCity == NULL || !pCity->hasPrereqRawVicinityBonuses(aiRawVicinityBonuses))
	{
		bFirst = true;
		for (iI = 0; iI < (int)aiRawVicinityBonuses.size(); iI++)
		{
			appendPrereqVicinityItem(szBuffer, "TXT_KEY_BUILDING_PREREQ_VICINITY", GC.getBonusInfo((BonusTypes)aiRawVicinityBonuses[iI]), bFirst);
		}
		if (!bFirst)
		{
			szBuffer.append(ENDCOLR);
		}
	}

	if (bCivilopediaText || pCity == NULL || !pCity->hasPrereqVicinityBonuses(aiVicinityBonuses))
	{
		bFirst = true;
		for (iI = 0; iI < (int)aiVicinityBonuses.size(); iI++)
		{
			appendPrereqVicinityItem(szBuffer, "TXT_KEY_BUILDING_PREREQ_VICINITY_DEVELOPED", GC.getBonusInfo((BonusTypes)aiVicinityBonuses[iI]), bFirst);
		}
		if (!bFirst)
		{
			szBuffer.append(ENDCOLR);
		}
	}

	if (bCivilopediaText || pCity == NULL || !pCity->hasPrereqOrImprovements(aiOrImprovements))
	{
		bFirst = true;
		for (iI = 0; iI < (int)aiOrImprovements.size(); iI++)
		{
			appendPrereqVicinityItem(szBuffer, "TXT_KEY_BUILDING_PREREQ_VICINITY", GC.getImprovementInfo((ImprovementTypes)aiOrImprovements[iI]), bFirst);
		}
		if (!bFirst)
		{
			szBuffer.append(ENDCOLR);
		}
	}
}

// iPrereqPopulation and PrereqCultureLevel of buildings and units (added by Trait Workshop). Always in the Civilopedia, only when the
// city does not meet them in the game.
void CvGameTextMgr::buildPrereqCityLevelString(CvWStringBuffer& szBuffer, int iPrereqPopulation, int iPrereqCultureLevel, bool bCivilopediaText, const CvCity* pCity)
{
	if (iPrereqPopulation > 0)
	{
		if (bCivilopediaText || pCity == NULL || pCity->getPopulation() < iPrereqPopulation)
		{
			szBuffer.append(NEWLINE);
			szBuffer.append(gDLL->getText("TXT_KEY_BUILDING_PREREQ_POPULATION", iPrereqPopulation));
		}
	}

	if (iPrereqCultureLevel != NO_CULTURELEVEL)
	{
		if (bCivilopediaText || pCity == NULL || pCity->getCultureLevel() < iPrereqCultureLevel)
		{
			szBuffer.append(NEWLINE);
			szBuffer.append(gDLL->getText("TXT_KEY_BUILDING_PREREQ_CULTURE_LEVEL", GC.getCultureLevelInfo((CultureLevelTypes)iPrereqCultureLevel).getTextKeyWide()));
		}
	}
}

// PrereqOrBuildingClasses (bOr) / PrereqNotInCityBuildingClasses of buildings: "Requires Barracks or Granary" / "Cannot be
// built in a city with Barracks, Granary" (added by Trait Workshop). The building names are those of the player's civilization
// and link to the building pages.
void CvGameTextMgr::buildPrereqBuildingClassesString(CvWStringBuffer& szBuffer, BuildingTypes eBuilding, PlayerTypes ePlayer, bool bOr)
{
	CvBuildingInfo& kBuilding = GC.getBuildingInfo(eBuilding);
	CvWString szTempBuffer;
	CvWString szBuilding;
	bool bFirst = true;
	int iNum = (bOr ? kBuilding.getNumPrereqOrBuildingClasses() : kBuilding.getNumPrereqNotInCityBuildingClasses());
	int iI;

	for (iI = 0; iI < iNum; iI++)
	{
		int iClass = (bOr ? kBuilding.getPrereqOrBuildingClass(iI) : kBuilding.getPrereqNotInCityBuildingClass(iI));
		BuildingTypes eLoopBuilding;

		if (NO_PLAYER != ePlayer)
		{
			eLoopBuilding = (BuildingTypes)GET_PLAYER(ePlayer).getCivilizationBuilding(iClass);
		}
		else
		{
			eLoopBuilding = (BuildingTypes)GC.getBuildingClassInfo((BuildingClassTypes)iClass).getDefaultBuildingIndex();
		}

		if (eLoopBuilding != NO_BUILDING)
		{
			szTempBuffer.Format(L"%s%s", NEWLINE, gDLL->getText(bOr ? "TXT_KEY_REQUIRES" : "TXT_KEY_BUILDING_NOT_IN_CITY").c_str());
			szBuilding.Format(L"<link=literal>%s</link>", GC.getBuildingInfo(eLoopBuilding).getDescription());
			if (bOr)
			{
				setListHelp(szBuffer, szTempBuffer, szBuilding, gDLL->getText("TXT_KEY_OR").c_str(), bFirst);
			}
			else
			{
				setListHelp(szBuffer, szTempBuffer, szBuilding, L", ", bFirst);
			}
			bFirst = false;
		}
	}

	if (!bFirst)
	{
		szBuffer.append(ENDCOLR);
	}
}

// The effects of FFH2 a bonus can have (added by Trait Workshop): the city modifiers, the free promotion, the player effects through
// the capital, and whether they count once per copy (bModifierPerBonus)
void CvGameTextMgr::buildBonusEffectsString(CvWStringBuffer& szBuffer, BonusTypes eBonus)
{
	CvBonusInfo& kBonus = GC.getBonusInfo(eBonus);
	CvWString szTempBuffer;

	szTempBuffer.Format(L"%s%s", NEWLINE, gDLL->getText("TXT_KEY_BONUS_CITY_MODIFIERS").c_str());
	setYieldChangeHelp(szBuffer, szTempBuffer, L" ", L"", kBonus.getYieldModifierArray(), true, false);
	setCommerceChangeHelp(szBuffer, szTempBuffer, L" ", L"", kBonus.getCommerceModifierArray(), true, false);

	if (kBonus.getGreatPeopleRateModifier() != 0)
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_BONUS_GREAT_PEOPLE_RATE_MODIFIER", kBonus.getGreatPeopleRateModifier()));
	}

	if (kBonus.getMaintenanceModifier() != 0)
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_BONUS_MAINTENANCE_MODIFIER", kBonus.getMaintenanceModifier()));
	}

	if (kBonus.getFreePromotion() != NO_PROMOTION)
	{
		szTempBuffer.Format(L"<link=literal>%s</link>", GC.getPromotionInfo((PromotionTypes)kBonus.getFreePromotion()).getDescription());
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_BONUS_FREE_PROMOTION", szTempBuffer.GetCString()));
	}

	if (kBonus.getHealChange() != 0)
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_BONUS_HEAL_CHANGE", kBonus.getHealChange()));
	}

	if (kBonus.getHealChangeEnemy() != 0)
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_BONUS_HEAL_CHANGE_ENEMY", kBonus.getHealChangeEnemy()));
	}

	if (kBonus.getDiscoverRandModifier() != 0)
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_BONUS_DISCOVER_RAND_MODIFIER", kBonus.getDiscoverRandModifier()));
	}

	if (kBonus.isModifierPerBonus())
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_BONUS_MODIFIER_PER_BONUS"));
	}

	if (kBonus.getWanderTurns() > 0)
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_BONUS_WANDER", kBonus.getWanderTurns(), kBonus.getWanderRange()));

		if (kBonus.isWanderStopTerritory() || kBonus.isWanderStopUnit() || kBonus.isWanderStopImprovement())
		{
			szBuffer.append(NEWLINE);
			if (kBonus.getWanderSettleBonus() != NO_BONUS)
			{
				szTempBuffer.Format(L"<link=literal>%s</link>", GC.getBonusInfo((BonusTypes)kBonus.getWanderSettleBonus()).getDescription());
				szBuffer.append(gDLL->getText("TXT_KEY_BONUS_WANDER_SETTLE", szTempBuffer.GetCString()));
			}
			else
			{
				szBuffer.append(gDLL->getText("TXT_KEY_BONUS_WANDER_STOP"));
			}

			if (kBonus.isWanderStopTerritory())
			{
				szBuffer.append(NEWLINE);
				szBuffer.append(L"  ");
				szBuffer.append(gDLL->getText("TXT_KEY_BONUS_WANDER_STOP_TERRITORY"));
			}
			if (kBonus.isWanderStopUnit())
			{
				szBuffer.append(NEWLINE);
				szBuffer.append(L"  ");
				szBuffer.append(gDLL->getText("TXT_KEY_BONUS_WANDER_STOP_UNIT"));
			}
			if (kBonus.isWanderStopImprovement())
			{
				szBuffer.append(NEWLINE);
				szBuffer.append(L"  ");
				szBuffer.append(gDLL->getText("TXT_KEY_BONUS_WANDER_STOP_IMPROVEMENT"));
			}
		}
	}
}

// Where the base yield of the city comes from (added by Trait Workshop): worked plots, specialists, buildings, trade routes,
// corporations, and the rest (Python, etc.) if any. These are what CvCity adds to the base yield rate.
void CvGameTextMgr::setBaseYieldBreakdownHelp(CvWStringBuffer &szBuffer, CvCity& city, YieldTypes eYieldType)
{
	CvYieldInfo& info = GC.getYieldInfo(eYieldType);
	CvPlot* pLoopPlot;
	int iPlots = 0;
	int iSpecialists = 0;
	int iBuildings = 0;
	int iTraits = 0;
	int iTraitReligions;
	int iTraitWonders;
	int iTraitCityTerrain;
	int iTraitPopulation;
	int iTraitOther;
	int iTradeRoutes = 0;
	int iCorporations = 0;
	int iBonusCount;	// added by Trait Workshop
	int iAngry;
	int iUnhealthy;
	int iOther;
	int iI;

	for (iI = 0; iI < city.getNumCityPlots(); iI++)
	{
		if (city.isWorkingPlot(iI))
		{
			pLoopPlot = city.getCityIndexPlot(iI);
			if (pLoopPlot != NULL)
			{
				iPlots += pLoopPlot->getYield(eYieldType);
			}
		}
	}

	for (iI = 0; iI < GC.getNumSpecialistInfos(); iI++)
	{
		iSpecialists += (city.getSpecialistCount((SpecialistTypes)iI) + city.getFreeSpecialistCount((SpecialistTypes)iI)) * GC.getSpecialistInfo((SpecialistTypes)iI).getYieldChange(eYieldType);
	}
	iSpecialists += city.getExtraSpecialistYield(eYieldType);

	for (iI = 0; iI < GC.getNumBuildingInfos(); iI++)
	{
		if (city.getNumActiveBuilding((BuildingTypes)iI) > 0)
		{
			iBuildings += (GC.getBuildingInfo((BuildingTypes)iI).getYieldChange(eYieldType) + city.getBuildingYieldChange((BuildingClassTypes)GC.getBuildingInfo((BuildingTypes)iI).getBuildingClassType(), eYieldType)) * city.getNumActiveBuilding((BuildingTypes)iI);
		}
	}
	iBuildings += city.getDynamicBuildingYield(eYieldType);
	// The dynamic yield also holds the flat yields of the traits. Shown by where they come from: the religions, the world
	// wonders, the terrain, the population, and the rest (YieldChanges of the traits and of their CityEffects)
	iTraits = city.getTraitYield(eYieldType);
	iBuildings -= iTraits;
	iTraitReligions = GET_PLAYER(city.getOwnerINLINE()).getYieldPerReligion(eYieldType) * city.getReligionCount();
	iTraitWonders = GET_PLAYER(city.getOwnerINLINE()).getTraitWorldWonderYield(eYieldType) * city.getNumWorldWonders() + GET_PLAYER(city.getOwnerINLINE()).getTraitGlobalWorldWonderYield(eYieldType) * GET_PLAYER(city.getOwnerINLINE()).getNumWorldWonders();
	iTraitCityTerrain = city.getTraitCityTerrainYield(eYieldType);
	iTraitPopulation = city.getPopulationYield(eYieldType);
	iTraitOther = iTraits - iTraitReligions - iTraitWonders - iTraitCityTerrain - iTraitPopulation;

	iTradeRoutes = city.getTradeYield(eYieldType);
	iCorporations = city.getCorporationYield(eYieldType);
	iBonusCount = city.getBonusCountYield(eYieldType);	// BonusCountYields of the traits
	iAngry = city.getAngryYield(eYieldType);
	iUnhealthy = city.getUnhealthyYield(eYieldType);
	iOther = city.getBaseYieldRate(eYieldType) - iPlots - iSpecialists - iBuildings - iTraits - iTradeRoutes - iCorporations - iBonusCount - iAngry - iUnhealthy;

	szBuffer.append(gDLL->getText("TXT_KEY_MISC_HELP_YIELD_PLOTS", iPlots, info.getChar()));
	szBuffer.append(NEWLINE);

	if (iSpecialists != 0)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_HELP_YIELD_SPECIALISTS", iSpecialists, info.getChar()));
		szBuffer.append(NEWLINE);
	}

	if (iBuildings != 0)
	{
		// Not TXT_KEY_MISC_HELP_YIELD_BUILDINGS: BtS uses that key for the modifier of the buildings (+N%)
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_HELP_YIELD_FROM_BUILDINGS", iBuildings, info.getChar()));
		szBuffer.append(NEWLINE);
	}

	if (iTraitReligions != 0)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_HELP_YIELD_TRAIT_RELIGIONS", iTraitReligions, info.getChar()));
		szBuffer.append(NEWLINE);
	}

	if (iTraitWonders != 0)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_HELP_YIELD_TRAIT_WONDERS", iTraitWonders, info.getChar()));
		szBuffer.append(NEWLINE);
	}

	if (iTraitCityTerrain != 0)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_HELP_YIELD_TRAIT_CITY_TERRAIN", iTraitCityTerrain, info.getChar()));
		szBuffer.append(NEWLINE);
	}

	if (iTraitPopulation != 0)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_HELP_YIELD_TRAIT_POPULATION", iTraitPopulation, info.getChar()));
		szBuffer.append(NEWLINE);
	}

	if (iTraitOther != 0)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_HELP_YIELD_TRAITS", iTraitOther, info.getChar()));
		szBuffer.append(NEWLINE);
	}

	if (iAngry != 0)
	{
		// The same member keeps the change per extra happiness (HappyYieldPercents)
		szBuffer.append(gDLL->getText(((city.angryPopulation() > 0) ? "TXT_KEY_MISC_HELP_YIELD_ANGRY" : "TXT_KEY_MISC_HELP_YIELD_HAPPY"), iAngry, info.getChar()));
		szBuffer.append(NEWLINE);
	}

	if (iUnhealthy != 0)
	{
		szBuffer.append(gDLL->getText(((city.healthRate() < 0) ? "TXT_KEY_MISC_HELP_YIELD_UNHEALTHY" : "TXT_KEY_MISC_HELP_YIELD_HEALTHY"), iUnhealthy, info.getChar()));
		szBuffer.append(NEWLINE);
	}

	if (iTradeRoutes != 0)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_HELP_YIELD_TRADE_ROUTES", iTradeRoutes, info.getChar()));
		szBuffer.append(NEWLINE);
	}

	if (iCorporations != 0)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_HELP_YIELD_CORPORATIONS", iCorporations, info.getChar()));
		szBuffer.append(NEWLINE);
	}

	if (iBonusCount != 0)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_HELP_YIELD_BONUS_COUNT", iBonusCount, info.getChar()));
		szBuffer.append(NEWLINE);
	}

	if (iOther != 0)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_HELP_YIELD_OTHER", iOther, info.getChar()));
		szBuffer.append(NEWLINE);
	}
}

// The food of the city screen (the population bar; added by Trait Workshop): the base food and its breakdown, the modifiers,
// the food the population and the unhealthiness eat, and the surplus (CvCity::foodDifference)
void CvGameTextMgr::setFoodHelp(CvWStringBuffer &szBuffer, CvCity& city)
{
	CvYieldInfo& info = GC.getYieldInfo(YIELD_FOOD);
	int iEatenUnhealthy;

	setYieldHelp(szBuffer, city, YIELD_FOOD);

	if (city.getBaseYieldRateModifier(YIELD_FOOD) != 100)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_HELP_FOOD_TOTAL", city.getYieldRate(YIELD_FOOD), info.getChar()));
		szBuffer.append(NEWLINE);
	}

	szBuffer.append(gDLL->getText("TXT_KEY_MISC_HELP_FOOD_EATEN_POPULATION", city.getPopulation() * GC.getFOOD_CONSUMPTION_PER_POPULATION(), info.getChar()));

	iEatenUnhealthy = std::max(0, -city.healthRate());
	if (iEatenUnhealthy > 0)
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_HELP_FOOD_EATEN_UNHEALTHY", iEatenUnhealthy, info.getChar()));
	}

	szBuffer.append(NEWLINE);
	szBuffer.append(gDLL->getText("TXT_KEY_MISC_HELP_FOOD_SURPLUS", city.foodDifference(), info.getChar()));
}
