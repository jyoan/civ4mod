// CvGameTextMgrTags.cpp (added by Trait Workshop)
//
// The other functions of CvGameTextMgr added by Trait Workshop, moved out of CvGameTextMgr.cpp (the help of the traits
// is in CvGameTextMgrTrait.cpp): the effects of the promotions and the specialists, the prereqs and the changes of the
// buildings, the bonus effects, the builds, the Long Count date and where the base yields of a city come from. At the end:
// the larger blocks of the mod in the help text functions of BtS, which call each of them from one line.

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

// FontSymbolOf: an item that takes the symbols of another item takes no place in the font, so the symbols after it stay where the
// font has them (the font is one sheet: a religion more moves the symbols of all the corporations). The other item has to be
// a different one with symbols of its own, or the item keeps its own place. Both functions of CvGameTextMgr have to skip such an
// item: assignFontIds gives out the characters, getFontSymbols lists them in the order of the cells of the sheet. A borrowed
// character in that list gives the symbol of the other item the picture of a later cell.
ReligionTypes getFontSymbolReligion(ReligionTypes eReligion)
{
	const TCHAR* szType = GC.getReligionInfo(eReligion).getFontSymbolOf();
	ReligionTypes eOther;

	if (szType == NULL || szType[0] == '\0')
	{
		return NO_RELIGION;
	}

	eOther = (ReligionTypes)GC.getInfoTypeForString(szType, true);
	if (eOther == NO_RELIGION || eOther == eReligion)
	{
		return NO_RELIGION;
	}

	if (GC.getReligionInfo(eOther).getFontSymbolOf()[0] != '\0')
	{
		return NO_RELIGION;
	}

	return eOther;
}

CorporationTypes getFontSymbolCorporation(CorporationTypes eCorporation)
{
	const TCHAR* szType = GC.getCorporationInfo(eCorporation).getFontSymbolOf();
	CorporationTypes eOther;

	if (szType == NULL || szType[0] == '\0')
	{
		return NO_CORPORATION;
	}

	eOther = (CorporationTypes)GC.getInfoTypeForString(szType, true);
	if (eOther == NO_CORPORATION || eOther == eCorporation)
	{
		return NO_CORPORATION;
	}

	if (GC.getCorporationInfo(eOther).getFontSymbolOf()[0] != '\0')
	{
		return NO_CORPORATION;
	}

	return eOther;
}

void assignAliasedFontIds()
{
	int iI;

	for (iI = 0; iI < GC.getNumReligionInfos(); iI++)
	{
		ReligionTypes eOther = getFontSymbolReligion((ReligionTypes)iI);

		if (eOther != NO_RELIGION)
		{
			GC.getReligionInfo((ReligionTypes)iI).setChar(GC.getReligionInfo(eOther).getChar());
			GC.getReligionInfo((ReligionTypes)iI).setHolyCityChar(GC.getReligionInfo(eOther).getHolyCityChar());
		}
	}

	for (iI = 0; iI < GC.getNumCorporationInfos(); iI++)
	{
		CorporationTypes eOther = getFontSymbolCorporation((CorporationTypes)iI);

		if (eOther != NO_CORPORATION)
		{
			GC.getCorporationInfo((CorporationTypes)iI).setChar(GC.getCorporationInfo(eOther).getChar());
			GC.getCorporationInfo((CorporationTypes)iI).setHeadquarterChar(GC.getCorporationInfo(eOther).getHeadquarterChar());
		}
	}
}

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

// setTechHelp: RivalTechCosts of the traits (added by Trait Workshop): why the tech costs the active team more for now. A civilization
// that the team has not met is not named
void CvGameTextMgr::parseRivalTechCostHelp(CvWStringBuffer &szBuffer, TechTypes eTech)
{
	TeamTypes eTeam = GC.getGameINLINE().getActiveTeam();
	PlayerTypes eHolder = NO_PLAYER;
	CvWString szHolder;
	int iModifier;

	if (eTeam == NO_TEAM || GET_TEAM(eTeam).isHasTech(eTech))
	{
		return;
	}

	iModifier = GET_TEAM(eTeam).getRivalTechCostModifier(eTech, &eHolder);
	if (iModifier != 0)
	{
		if (GET_TEAM(eTeam).isHasMet(GET_PLAYER(eHolder).getTeam()))
		{
			szHolder = GET_PLAYER(eHolder).getCivilizationShortDescription();
		}
		else
		{
			szHolder = gDLL->getText("TXT_KEY_TOPCIVS_UNKNOWN");
		}
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_TECH_RIVAL_COST", iModifier, szHolder.GetCString()));
	}
}

// parseSpecialistHelp: SpecialistGreatPeoplePoints of the traits of the owner of the city, or of the active player (added by Trait
// Workshop)
void CvGameTextMgr::parseSpecialistTraitPointsHelp(CvWStringBuffer &szHelpString, SpecialistTypes eSpecialist, const CvCity* pCity)
{
	PlayerTypes ePlayer = (pCity != NULL) ? pCity->getOwnerINLINE() : GC.getGameINLINE().getActivePlayer();
	int iI, iJ;

	if (ePlayer == NO_PLAYER)
	{
		return;
	}

	const std::vector<TraitTypes>& aeTraits = GET_PLAYER(ePlayer).getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);
		for (iJ = 0; iJ < kTrait.getNumSpecialistGreatPeoplePoints(); iJ++)
		{
			const SpecialistGreatPeoplePoint& kPoint = kTrait.getSpecialistGreatPeoplePoint(iJ);
			if (kPoint.iSpecialist == eSpecialist)
			{
				szHelpString.append(NEWLINE);
				szHelpString.append(gDLL->getText("TXT_KEY_SPECIALIST_TRAIT_BIRTH_RATE", kPoint.iPoints, GC.getUnitClassInfo((UnitClassTypes)kPoint.iUnitClass).getTextKeyWide(), kTrait.getTextKeyWide()));
			}
		}
	}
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
		if (GC.getPromotionInfo(ePromotion).getFreeXPTurns() > 1)
		{
			szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_FREE_XP_TURNS", GC.getPromotionInfo(ePromotion).getFreeXPPerTurn(), GC.getPromotionInfo(ePromotion).getFreeXPCap(), getPresenceTurns(GC.getPromotionInfo(ePromotion).getFreeXPTurns())));
		}
		else
		{
			szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_FREE_XP_PER_TURN", GC.getPromotionInfo(ePromotion).getFreeXPPerTurn(), GC.getPromotionInfo(ePromotion).getFreeXPCap()));
		}
	}

	parsePresencesHelp(szBuffer, ePromotion, pcNewline);	// Presences (CvPresences.cpp)

	// BarbarianExperience (added by Trait Workshop)
	if (GC.getPromotionInfo(ePromotion).isBarbarianNoXPCap())
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_BARBARIAN_NO_XP_CAP"));
	}
	if (GC.getPromotionInfo(ePromotion).isBarbarianGreatGeneral())
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_BARBARIAN_GREAT_GENERAL"));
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

	// CapturePrereqTech and iBarbarianCapturePercent (added by Trait Workshop)
	if (GC.getPromotionInfo(ePromotion).getBarbarianCapturePercent() != 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_BARBARIAN_CAPTURE", GC.getPromotionInfo(ePromotion).getBarbarianCapturePercent()));
	}

	if (GC.getPromotionInfo(ePromotion).getCombatCapturePercent() != 0)
	{
		szBuffer.append(pcNewline);
		if (GC.getPromotionInfo(ePromotion).getCapturePrereqTech() != NO_TECH)
		{
			szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_COMBAT_CAPTURE_TECH", GC.getPromotionInfo(ePromotion).getCombatCapturePercent(), GC.getTechInfo((TechTypes)GC.getPromotionInfo(ePromotion).getCapturePrereqTech()).getTextKeyWide()));
		}
		else
		{
			szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_COMBAT_CAPTURE", GC.getPromotionInfo(ePromotion).getCombatCapturePercent()));
		}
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

	// CostCommercePercents, iExperiencePercent, iStealCount, bUpgradeToLoser (added by Trait Workshop)
	for (int iCommerce = 0; iCommerce < NUM_COMMERCE_TYPES; iCommerce++)
	{
		if (GC.getPromotionInfo(ePromotion).getCombatCostCommercePercent(iCommerce) > 0)
		{
			szBuffer.append(pcNewline);
			szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_COMBAT_COST_COMMERCE", GC.getPromotionInfo(ePromotion).getCombatCostCommercePercent(iCommerce), GC.getCommerceInfo((CommerceTypes)iCommerce).getChar()));
		}
	}

	if (GC.getPromotionInfo(ePromotion).getCombatExperiencePercent() > 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_COMBAT_EXPERIENCE_PERCENT", GC.getPromotionInfo(ePromotion).getCombatExperiencePercent()));
	}

	if (GC.getPromotionInfo(ePromotion).getCombatPromotionStealCount() < 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_COMBAT_PROMOTION_STEAL_ALL"));
	}
	else if (GC.getPromotionInfo(ePromotion).getCombatPromotionStealCount() > 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_COMBAT_PROMOTION_STEAL_COUNT", GC.getPromotionInfo(ePromotion).getCombatPromotionStealCount()));
	}

	if (GC.getPromotionInfo(ePromotion).isUpgradeToLoser())
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_UPGRADE_TO_LOSER"));
	}
}

// Actions of a unit, a promotion, a building, a tech or a civic: "When the unit moves (Forest): +1 moves this turn", one line for each Action. Those of the traits:
// parseTraitActions
void CvGameTextMgr::parseActions(CvWStringBuffer& szBuffer, const CvActionList& kActions, const wchar* pcNewline)
{
	int iI;

	for (iI = 0; iI < kActions.getNumActions(); iI++)
	{
		CvWString szText = kActions.getHelpText(iI, false);

		if (!szText.empty())
		{
			szBuffer.append(pcNewline);
			szBuffer.append(szText);
		}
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

	// ConditionalCombat/CivicCombatPercents (added by Trait Workshop)
	for (int iCivicCombat = 0; iCivicCombat < GC.getPromotionInfo(ePromotion).getNumCivicCombats(); ++iCivicCombat)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText(GC.getPromotionInfo(ePromotion).isCivicCombatNotOwnCivic(iCivicCombat) ? "TXT_KEY_PROMOTION_CIVIC_COMBAT_NOT_OWN" : "TXT_KEY_PROMOTION_CIVIC_COMBAT",
			GC.getPromotionInfo(ePromotion).getCivicCombatPercent(iCivicCombat), getLinkText(GC.getCivicInfo((CivicTypes)GC.getPromotionInfo(ePromotion).getCivicCombatCivic(iCivicCombat)).getDescription()).GetCString()));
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

	// ConditionalCombat/iJustWar (added by Trait Workshop)
	if (GC.getPromotionInfo(ePromotion).getJustWarCombatPercent() != 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_JUST_WAR_COMBAT", GC.getPromotionInfo(ePromotion).getJustWarCombatPercent()));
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

	setPromotionHelpFacing(szBuffer, ePromotion, pcNewline);	// ConditionalCombat/Facing (added by Trait Workshop; CvFacing.cpp)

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

	// bAIControl (added by Trait Workshop)
	if (GC.getPromotionInfo(ePromotion).isAIControl())
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_AI_CONTROL"));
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

	// iCombatPercentForeignTerritory (added by Trait Workshop)
	if (GC.getPromotionInfo(ePromotion).getCombatPercentForeignTerritory() != 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_COMBAT_PERCENT_FOREIGN_TERRITORY", GC.getPromotionInfo(ePromotion).getCombatPercentForeignTerritory()));
	}

	// ConditionalCombat/iCoastal (added by Trait Workshop)
	if (GC.getPromotionInfo(ePromotion).getCoastalCombatPercent() != 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_COASTAL_COMBAT_PERCENT", GC.getPromotionInfo(ePromotion).getCoastalCombatPercent()));
	}

	// iFlatlandCombatPercent (added by Trait Workshop)
	if (GC.getPromotionInfo(ePromotion).getFlatlandCombatPercent() != 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_FLATLAND_COMBAT", GC.getPromotionInfo(ePromotion).getFlatlandCombatPercent()));
	}

	// iFlatlandWithdrawal (added by Trait Workshop)
	if (GC.getPromotionInfo(ePromotion).getFlatlandWithdrawal() != 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_FLATLAND_WITHDRAWAL", GC.getPromotionInfo(ePromotion).getFlatlandWithdrawal()));
	}

	// iBarbarianCombatPercent (added by Trait Workshop)
	if (GC.getPromotionInfo(ePromotion).getBarbarianCombatPercent() != 0)
	{
		szBuffer.append(pcNewline);
		szBuffer.append(gDLL->getText("TXT_KEY_PROMOTION_BARBARIAN_COMBAT", GC.getPromotionInfo(ePromotion).getBarbarianCombatPercent()));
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
	int iTraitMasters;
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
	iTraitMasters = city.getMasterTradeYield(eYieldType);
	iTraitOther = iTraits - iTraitReligions - iTraitWonders - iTraitCityTerrain - iTraitPopulation - iTraitMasters;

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

	if (iTraitMasters != 0)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_HELP_YIELD_TRAIT_MASTERS", iTraitMasters, info.getChar()));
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

	szBuffer.append(gDLL->getText("TXT_KEY_MISC_HELP_FOOD_EATEN_POPULATION", city.getPopulation() * city.getRuleValue(TRAIT_RULE_FOOD_CONSUMPTION_PER_POPULATION), info.getChar()));	// RuleChanges of the traits (changed by Trait Workshop)

	iEatenUnhealthy = std::max(0, -city.healthRate());
	if (iEatenUnhealthy > 0)
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_HELP_FOOD_EATEN_UNHEALTHY", iEatenUnhealthy, info.getChar()));
	}

	// FoodSharing of the traits. Nothing is shared in a city in disorder
	if (!city.isDisorder() && city.getSharedFood() != 0)
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText((city.getSharedFood() > 0) ? "TXT_KEY_MISC_HELP_FOOD_SHARED_GET" : "TXT_KEY_MISC_HELP_FOOD_SHARED_GIVE", city.getSharedFood(), info.getChar()));
	}

	szBuffer.append(NEWLINE);
	szBuffer.append(gDLL->getText("TXT_KEY_MISC_HELP_FOOD_SURPLUS", city.foodDifference(), info.getChar()));
}

// Transform/PlotChanges of the improvements (added by Trait Workshop): the name of a plot type
static const char* getTransformPlotTypeKey(PlotTypes ePlotType)
{
	switch (ePlotType)
	{
	case PLOT_PEAK:
		return "TXT_KEY_TRANSFORM_PLOT_PEAK";
	case PLOT_HILLS:
		return "TXT_KEY_TRANSFORM_PLOT_HILLS";
	default:
		return "TXT_KEY_TRANSFORM_PLOT_LAND";
	}
}

// --- Parts of the help texts of BtS: the larger blocks of the mod, each called from one line of the function of BtS

// setUnitHelp: casting, delayed spells and the duration of the unit
void CvGameTextMgr::setUnitHelpSpellStatus(CvWStringBuffer& szString, const CvUnit* pUnit)
{
	// Spells (added by Trait Workshop)
	if (pUnit->isHasCasted())
	{
		szString.append(L", ");
		szString.append(gDLL->getText("TXT_KEY_UNIT_HAS_CASTED"));
	}

	if (pUnit->getDelayedSpell() != NO_SPELL)
	{
		szString.append(L", ");
		szString.append(gDLL->getText("TXT_KEY_UNIT_HELP_DELAYED_CASTING", GC.getSpellInfo((SpellTypes)pUnit->getDelayedSpell()).getTextKeyWide(), pUnit->getImmobileTimer()));
	}
	else if (pUnit->getImmobileTimer() > 0)
	{
		szString.append(L", ");
		szString.append(gDLL->getText("TXT_KEY_UNIT_IMMOBILE"));
	}

	if (pUnit->getDuration() > 0)
	{
		szString.append(L", ");
		szString.append(CvWString::format(SETCOLR, TEXT_COLOR("COLOR_NEGATIVE_TEXT")));
		szString.append(gDLL->getText("TXT_KEY_UNIT_DURATION", pUnit->getDuration()));
		szString.append(CvWString::format(ENDCOLR));
	}
}

// setUnitHelp: the Actions of the type of the unit and of its promotions, but not those that are over (OnCreated, and OnPromoted of
// a promotion, which is about getting that promotion)
void CvGameTextMgr::setUnitHelpActions(CvWStringBuffer& szString, const CvUnit* pUnit)
{
	int iI;
	int iJ;

	for (iI = -1; iI < GC.getNumPromotionInfos(); iI++)
	{
		if (iI != -1 && !pUnit->isHasPromotion((PromotionTypes)iI))
		{
			continue;
		}

		const CvActionList& kActions = (iI == -1) ? pUnit->getUnitInfo().getEvents().getActions() : GC.getPromotionInfo((PromotionTypes)iI).getEvents().getActions();

		for (iJ = 0; iJ < kActions.getNumActions(); iJ++)
		{
			CvString szWhen(kActions.getWhen(iJ));
			CvWString szText;

			if (szWhen != "OnCreated" && (iI == -1 || szWhen != "OnPromoted"))
			{
				szText = kActions.getHelpText(iJ, false);
			}
			if (!szText.empty())
			{
				szString.append(NEWLINE);
				szString.append(szText);
			}
		}
	}
}

// setCombatPlotHelp: the combat modifiers of the attacker
void CvGameTextMgr::setCombatPlotHelpAttackerMods(CvWStringBuffer& szString, CvUnit* pAttacker, CvUnit* pDefender)
{
	int iModifier;
	int iEncircleSide;
	int iEncircleRear;

	// iOtherReligionCombatPercent (added by Trait Workshop)
	iModifier = pAttacker->getOtherReligionCombatModifier(pDefender->getOwnerINLINE());

	if (iModifier != 0)
	{
		szString.append(NEWLINE);
		szString.append(gDLL->getText("TXT_KEY_COMBAT_PLOT_OTHER_RELIGION_MOD", iModifier));
	}

	// iGoldenAgeAdvantageCombatPercent (added by Trait Workshop)
	iModifier = pAttacker->getGoldenAgeAdvantageCombatModifier(pDefender->getOwnerINLINE());

	if (iModifier != 0)
	{
		szString.append(NEWLINE);
		szString.append(gDLL->getText("TXT_KEY_COMBAT_PLOT_GOLDEN_AGE_ADVANTAGE_MOD", iModifier));
	}

	// ConditionalCombat/iRevenge of the promotions of the attacker (added by Trait Workshop)
	iModifier = pAttacker->getRevengeCombatModifier(pDefender->getOwnerINLINE());

	if (iModifier != 0)
	{
		szString.append(NEWLINE);
		szString.append(gDLL->getText("TXT_KEY_COMBAT_PLOT_REVENGE_MOD", iModifier));
	}

	// ConditionalCombat/iJustWar of the promotions of the attacker (added by Trait Workshop)
	iModifier = pAttacker->getJustWarCombatModifier(pDefender->getCombatOwner(pAttacker->getTeam(), pDefender->plot()));

	if (iModifier != 0)
	{
		szString.append(NEWLINE);
		szString.append(gDLL->getText("TXT_KEY_COMBAT_PLOT_JUST_WAR_MOD", iModifier));
	}

	// iWarWearinessCombatPercent and iStrongerEnemyCombatPercent of the promotions of the attacker (added by Trait Workshop)
	iModifier = pAttacker->getWarWearinessCombatModifier(pDefender->getOwnerINLINE());

	if (iModifier != 0)
	{
		szString.append(NEWLINE);
		szString.append(gDLL->getText("TXT_KEY_COMBAT_PLOT_WAR_WEARINESS_MOD", iModifier));
	}

	iModifier = pAttacker->getStrongerEnemyCombatModifier(pDefender->getOwnerINLINE());

	if (iModifier != 0)
	{
		szString.append(NEWLINE);
		szString.append(gDLL->getText("TXT_KEY_COMBAT_PLOT_STRONGER_ENEMY_MOD", iModifier));
	}

	// iFormerMasterCombatPercent of the promotions of the attacker (added by Trait Workshop)
	iModifier = pAttacker->getFormerMasterCombatModifier(pDefender->getOwnerINLINE());

	if (iModifier != 0)
	{
		szString.append(NEWLINE);
		szString.append(gDLL->getText("TXT_KEY_COMBAT_PLOT_FORMER_MASTER_MOD", iModifier));
	}

	// ConditionalCombat/TechGap of the promotions of the attacker (added by Trait Workshop)
	iModifier = pAttacker->getTechGapCombatModifier(pDefender->getOwnerINLINE());

	if (iModifier != 0)
	{
		szString.append(NEWLINE);
		szString.append(gDLL->getText("TXT_KEY_COMBAT_PLOT_TECH_GAP_MOD", iModifier));
	}

	// ConditionalCombat/CivicCombatPercents of the promotions of the attacker (added by Trait Workshop)
	iModifier = pAttacker->getCivicCombatModifier(pDefender->getCombatOwner(pAttacker->getTeam(), pDefender->plot()));

	if (iModifier != 0)
	{
		szString.append(NEWLINE);
		szString.append(gDLL->getText("TXT_KEY_COMBAT_PLOT_CIVIC_MOD", iModifier));
	}

	// AttackFromTerrains / AttackFromFeatures of the promotions of the attacker (added by Trait Workshop)
	iModifier = pAttacker->getAttackFromPlotPercent(pAttacker->plot());

	if (iModifier != 0)
	{
		szString.append(NEWLINE);
		szString.append(gDLL->getText("TXT_KEY_COMBAT_PLOT_ATTACK_FROM_MOD", iModifier));
	}

	// ConditionalCombat/iBarbarian of the promotions of the attacker (added by Trait Workshop)
	iModifier = pAttacker->getBarbarianCombatModifier(pDefender->getOwnerINLINE());

	if (iModifier != 0)
	{
		szString.append(NEWLINE);
		szString.append(gDLL->getText("TXT_KEY_COMBAT_PLOT_BARBARIAN_MOD", iModifier));
	}

	// ConditionalCombat/iFlatland of the promotions of the attacker (added by Trait Workshop)
	iModifier = pAttacker->getFlatlandCombatModifier(pDefender->plot());

	if (iModifier != 0)
	{
		szString.append(NEWLINE);
		szString.append(gDLL->getText("TXT_KEY_COMBAT_PLOT_FLATLAND_MOD", iModifier));
	}

	// Encirclement of the promotions of the attacker (added by Trait Workshop)
	iModifier = pAttacker->getEncirclementPercent(pDefender->plot(), pAttacker->plot(), &iEncircleSide, &iEncircleRear);

	if (iModifier != 0)
	{
		szString.append(NEWLINE);
		szString.append(gDLL->getText("TXT_KEY_COMBAT_PLOT_ENCIRCLEMENT_MOD", iModifier, iEncircleSide, iEncircleRear));
	}
}

// setCombatPlotHelp: the combat modifiers of the defender
void CvGameTextMgr::setCombatPlotHelpDefenderMods(CvWStringBuffer& szString, CvUnit* pAttacker, CvUnit* pDefender)
{
	int iModifier;
	int iEncircleSide;
	int iEncircleRear;

	// iOtherReligionCombatPercent (added by Trait Workshop)
	iModifier = pDefender->getOtherReligionCombatModifier(pAttacker->getOwnerINLINE());

	if (iModifier != 0)
	{
		szString.append(NEWLINE);
		szString.append(gDLL->getText("TXT_KEY_COMBAT_PLOT_OTHER_RELIGION_MOD", iModifier));
	}

	// iGoldenAgeAdvantageCombatPercent (added by Trait Workshop)
	iModifier = pDefender->getGoldenAgeAdvantageCombatModifier(pAttacker->getOwnerINLINE());

	if (iModifier != 0)
	{
		szString.append(NEWLINE);
		szString.append(gDLL->getText("TXT_KEY_COMBAT_PLOT_GOLDEN_AGE_ADVANTAGE_MOD", iModifier));
	}

	// ConditionalCombat/iBarbarian of the promotions of the defender (added by Trait Workshop)
	iModifier = pDefender->getBarbarianCombatModifier(pAttacker->getOwnerINLINE());

	if (iModifier != 0)
	{
		szString.append(NEWLINE);
		szString.append(gDLL->getText("TXT_KEY_COMBAT_PLOT_BARBARIAN_MOD", iModifier));
	}

	// ConditionalCombat/iFlatland of the promotions of the defender (added by Trait Workshop)
	iModifier = pDefender->getFlatlandCombatModifier(pDefender->plot());

	if (iModifier != 0)
	{
		szString.append(NEWLINE);
		szString.append(gDLL->getText("TXT_KEY_COMBAT_PLOT_FLATLAND_MOD", iModifier));
	}

	// ConditionalCombat/iDefense of the promotions of the defender (added by Trait Workshop)
	iModifier = pDefender->getDefenseCombatPercent();

	if (iModifier != 0)
	{
		szString.append(NEWLINE);
		szString.append(gDLL->getText("TXT_KEY_COMBAT_PLOT_DEFENSE_COMBAT_MOD", iModifier));
	}

	// Encirclement of the promotions of the defender (added by Trait Workshop)
	iModifier = pDefender->getEncirclementPercent(pDefender->plot(), pAttacker->plot(), &iEncircleSide, &iEncircleRear);

	if (iModifier != 0)
	{
		szString.append(NEWLINE);
		szString.append(gDLL->getText("TXT_KEY_COMBAT_PLOT_SUPPORT_MOD", iModifier, iEncircleSide, iEncircleRear));
	}

	setCombatPlotHelpFacing(szString, pAttacker, pDefender);	// ConditionalCombat/Facing of the promotions of the defender (added by Trait Workshop; CvFacing.cpp)

	// ConditionalCombat/iRevenge of the promotions of the defender (added by Trait Workshop)
	iModifier = pDefender->getRevengeCombatModifier(pAttacker->getOwnerINLINE());

	if (iModifier != 0)
	{
		szString.append(NEWLINE);
		szString.append(gDLL->getText("TXT_KEY_COMBAT_PLOT_REVENGE_MOD", iModifier));
	}

	// ConditionalCombat/iJustWar of the promotions of the defender (added by Trait Workshop)
	iModifier = pDefender->getJustWarCombatModifier(pAttacker->getCombatOwner(pDefender->getTeam(), pDefender->plot()));

	if (iModifier != 0)
	{
		szString.append(NEWLINE);
		szString.append(gDLL->getText("TXT_KEY_COMBAT_PLOT_JUST_WAR_MOD", iModifier));
	}

	// iWarWearinessCombatPercent and iStrongerEnemyCombatPercent of the promotions of the defender (added by Trait Workshop)
	iModifier = pDefender->getWarWearinessCombatModifier(pAttacker->getOwnerINLINE());

	if (iModifier != 0)
	{
		szString.append(NEWLINE);
		szString.append(gDLL->getText("TXT_KEY_COMBAT_PLOT_WAR_WEARINESS_MOD", iModifier));
	}

	iModifier = pDefender->getStrongerEnemyCombatModifier(pAttacker->getOwnerINLINE());

	if (iModifier != 0)
	{
		szString.append(NEWLINE);
		szString.append(gDLL->getText("TXT_KEY_COMBAT_PLOT_STRONGER_ENEMY_MOD", iModifier));
	}

	// iFormerMasterCombatPercent of the promotions of the defender (added by Trait Workshop)
	iModifier = pDefender->getFormerMasterCombatModifier(pAttacker->getOwnerINLINE());

	if (iModifier != 0)
	{
		szString.append(NEWLINE);
		szString.append(gDLL->getText("TXT_KEY_COMBAT_PLOT_FORMER_MASTER_MOD", iModifier));
	}

	// ConditionalCombat/TechGap of the promotions of the defender (added by Trait Workshop)
	iModifier = pDefender->getTechGapCombatModifier(pAttacker->getOwnerINLINE());

	if (iModifier != 0)
	{
		szString.append(NEWLINE);
		szString.append(gDLL->getText("TXT_KEY_COMBAT_PLOT_TECH_GAP_MOD", iModifier));
	}

	// ConditionalCombat/CivicCombatPercents of the promotions of the defender (added by Trait Workshop)
	iModifier = pDefender->getCivicCombatModifier(pAttacker->getCombatOwner(pDefender->getTeam(), pDefender->plot()));

	if (iModifier != 0)
	{
		szString.append(NEWLINE);
		szString.append(gDLL->getText("TXT_KEY_COMBAT_PLOT_CIVIC_MOD", iModifier));
	}
}

// setPlotHelp: long aqueducts
void CvGameTextMgr::setPlotHelpAqueduct(CvWStringBuffer& szString, CvPlot* pPlot)
{
	// LongAqueduct of the traits (added by Trait Workshop): an aqueduct crosses the plot or ends there, and the source for a city here while a
	// settler is selected
	if (pPlot->isAqueduct())
	{
		szString.append(NEWLINE);
		szString.append(gDLL->getText("TXT_KEY_PLOT_AQUEDUCT"));
	}

	if (GC.getGameINLINE().getActivePlayer() != NO_PLAYER && GET_PLAYER(GC.getGameINLINE().getActivePlayer()).getLongAqueductRange() > 0)
	{
		if (gDLL->getInterfaceIFace()->getHeadSelectedUnit() != NULL && gDLL->getInterfaceIFace()->canSelectionListFound() && GET_PLAYER(GC.getGameINLINE().getActivePlayer()).canFound(pPlot->getX_INLINE(), pPlot->getY_INLINE()))
		{
			CvPlot* pSource = pPlot->getLongAqueductSource(GC.getGameINLINE().getActivePlayer(), GC.getGameINLINE().getActiveTeam());
			szString.append(NEWLINE);
			if (pSource != NULL)
			{
				szString.append(gDLL->getText("TXT_KEY_PLOT_AQUEDUCT_SOURCE", stepDistance(pPlot->getX_INLINE(), pPlot->getY_INLINE(), pSource->getX_INLINE(), pSource->getY_INLINE())));
			}
			else
			{
				szString.append(gDLL->getText("TXT_KEY_PLOT_AQUEDUCT_NO_SOURCE", GET_PLAYER(GC.getGameINLINE().getActivePlayer()).getLongAqueductRange()));
			}
		}
	}
}

// getPlotHelp, in the city screen: the plots of the free citizens
void CvGameTextMgr::setPlotHelpFreeCitizen(CvWStringBuffer& szString, CvPlot* pPlot, CvCity* pCity)
{
	// iFreeCitizen of the CityEffects of the traits (added by Trait Workshop)
	if (pPlot != pCity->plot() && pCity->getFreeCitizens() > 0 && pCity->isFreeCitizenPlot(pPlot))
	{
		szString.append(NEWLINE);
		szString.append(gDLL->getText("TXT_KEY_PLOT_FREE_CITIZEN", pCity->getWorkingFreeCitizens(), pCity->getFreeCitizens()));
	}
}

// setPlotHelp: the regions
void CvGameTextMgr::setPlotHelpRegions(CvWStringBuffer& szString, CvPlot* pPlot)
{
	// Regions (added by Trait Workshop): New World, overseas and distant for the active player. The regions are known
	// once the game has started
	if (GC.getGameINLINE().isFinalInitialized())
	{
		if (pPlot->isNewWorld())
		{
			szString.append(NEWLINE);
			szString.append(gDLL->getText("TXT_KEY_PLOT_NEW_WORLD"));
		}

		if (pPlot->isOverseas(GC.getGameINLINE().getActivePlayer()))
		{
			szString.append(NEWLINE);
			szString.append(gDLL->getText("TXT_KEY_PLOT_OVERSEAS"));
		}

		if (pPlot->isDistant(GC.getGameINLINE().getActivePlayer()))
		{
			szString.append(NEWLINE);
			szString.append(gDLL->getText("TXT_KEY_PLOT_DISTANT"));
		}

		setPlotHelpTimeZone(szString, pPlot);	// TimeZones of the traits
		setPlotHelpEdgeWall(szString, pPlot);	// the labyrinth, and Borders/Wall of the traits
		setPlotHelpOccupation(szString, pPlot);	// Borders/Occupation of the traits

		if (GC.getGameINLINE().isDebugMode() && pPlot->getRegion() != -1)
		{
			szString.append(NEWLINE);
			szString.append(CvWString::format(L"Region %d", pPlot->getRegion()));
		}
	}
}

// parseCivInfos: unique improvements and the start bias
void CvGameTextMgr::parseCivInfosImprovementsAndStartBias(CvWStringBuffer& szInfoText, CivilizationTypes eCivilization, bool bDawnOfMan, bool bLinks)
{
	CvWString szBuffer;
	CvWString szTempString;
	CvWString szText;
	bool bFound;

	// Unique improvements (added by Trait Workshop): UniqueBuilds and the traits of the civilization. No heading without any
	bFound = false;
	for (int iUniqueBuild = 0; iUniqueBuild < GC.getNumBuildInfos(); ++iUniqueBuild)
	{
		CvBuildInfo& kUniqueBuild = GC.getBuildInfo((BuildTypes)iUniqueBuild);
		if (kUniqueBuild.getImprovement() != NO_IMPROVEMENT && GC.getCivilizationInfo(eCivilization).isBuildOfCivilization(iUniqueBuild))
		{
			if (!bFound)
			{
				szText = gDLL->getText("TXT_KEY_UNIQUE_IMPROVEMENTS");
				if (bDawnOfMan)
				{
					szInfoText.append(NEWLINE);
					szTempString.Format(L"%s: ", szText.GetCString());
				}
				else
				{
					szTempString.Format(NEWLINE SETCOLR L"%s" ENDCOLR , TEXT_COLOR("COLOR_ALT_HIGHLIGHT_TEXT"), szText.GetCString());
				}
				szInfoText.append(szTempString);
			}
			else if (bDawnOfMan)
			{
				szInfoText.append(L", ");
			}

			if (!bDawnOfMan)
			{
				szBuffer.Format(L"\n  %c%s", gDLL->getSymbolID(BULLET_CHAR), getBuildResultDescription(kUniqueBuild));
			}
			else if (bLinks)
			{
				szBuffer = getLinkText(getBuildResultDescription(kUniqueBuild));
			}
			else
			{
				szBuffer = getBuildResultDescription(kUniqueBuild);
			}
			if (kUniqueBuild.getReplacedBuild() != NO_BUILD)
			{
				szBuffer += L" - (";
				szBuffer += ((bLinks && bDawnOfMan) ? getLinkText(getBuildResultDescription(GC.getBuildInfo((BuildTypes)kUniqueBuild.getReplacedBuild()))) : CvWString(getBuildResultDescription(GC.getBuildInfo((BuildTypes)kUniqueBuild.getReplacedBuild()))));
				szBuffer += L")";
			}
			szInfoText.append(szBuffer);
			bFound = true;
		}
	}

	// Start bias (added by Trait Workshop): not on the screen at the start of the game
	CvWString szCivStartBias = getStartBiasText(GC.getCivilizationInfo(eCivilization));
	if (!bDawnOfMan && !szCivStartBias.empty())
	{
		szTempString.Format(NEWLINE SETCOLR L"%s" ENDCOLR , TEXT_COLOR("COLOR_ALT_HIGHLIGHT_TEXT"), gDLL->getText("TXT_KEY_START_BIAS_HEADING").GetCString());
		szInfoText.append(szTempString);
		szTempString.Format(L"\n  %c%s", gDLL->getSymbolID(BULLET_CHAR), szCivStartBias.GetCString());
		szInfoText.append(szTempString);
	}
}

// parseCivicInfo: the trait tags of the civic and the traits for it
void CvGameTextMgr::parseCivicInfoTraitRules(CvWStringBuffer& szHelpText, CivicTypes eCivic, bool bCivilopediaText, bool bPlayerContext)
{
	int iI;
	int iJ;

	if (bCivilopediaText || !bPlayerContext || !(GET_PLAYER(GC.getGameINLINE().getActivePlayer()).hasPrereqOrTrait(GC.getCivicInfo(eCivic).getPrereqOrTraitsVector())))
	{
		buildPrereqOrTraitsString(szHelpText, GC.getCivicInfo(eCivic).getPrereqOrTraitsVector());
	}

	// ReplacedCivic (added by Trait Workshop)
	if (GC.getCivicInfo(eCivic).getReplacedCivic() != NO_CIVIC)
	{
		szHelpText.append(NEWLINE);
		szHelpText.append(gDLL->getText("TXT_KEY_CIVIC_REPLACES", GC.getCivicInfo((CivicTypes)GC.getCivicInfo(eCivic).getReplacedCivic()).getTextKeyWide()));
	}

	// bNoForcedCivics (added by Trait Workshop)
	if (GC.getCivicInfo(eCivic).isNoForcedCivics())
	{
		szHelpText.append(NEWLINE);
		szHelpText.append(gDLL->getText("TXT_KEY_CIVIC_NO_FORCED_CIVICS"));
	}

	// bClosedBorders and bHiddenTerritory (added by Trait Workshop)
	if (GC.getCivicInfo(eCivic).isClosedBorders())
	{
		szHelpText.append(NEWLINE);
		szHelpText.append(gDLL->getText("TXT_KEY_CIVIC_CLOSED_BORDERS"));
	}
	if (GC.getCivicInfo(eCivic).isHiddenTerritory())
	{
		szHelpText.append(NEWLINE);
		szHelpText.append(gDLL->getText("TXT_KEY_CIVIC_HIDDEN_TERRITORY"));
	}

	// bFavoriteCivic of ConditionalFreeTraits (added by Trait Workshop): in the game, for the active player
	if (bPlayerContext && !bCivilopediaText && GC.getGameINLINE().getActivePlayer() != NO_PLAYER)
	{
		std::vector<TraitTypes> aeFavoriteTraits;
		GET_PLAYER(GC.getGameINLINE().getActivePlayer()).getFavoriteCivicTraits(eCivic, aeFavoriteTraits);
		for (iI = 0; iI < (int)aeFavoriteTraits.size(); iI++)
		{
			szHelpText.append(NEWLINE);
			szHelpText.append(gDLL->getText("TXT_KEY_CIVIC_FAVORITE_GIVES_TRAIT", GC.getTraitInfo(aeFavoriteTraits[iI]).getTextKeyWide()));
		}
	}

	// ConditionalFreeTraits with this civic, or a civic it replaces, as PrereqCivic (added by Trait Workshop): "With Test Trait: gains
	// Test Trait (Barbarians) (at peace)". In the game, for the traits of the active player
	{
		bool bOnlyActive = (bPlayerContext && !bCivilopediaText && GC.getGameINLINE().isFinalInitialized() && GC.getGameINLINE().getActivePlayer() != NO_PLAYER);
		for (iI = 0; iI < GC.getNumTraitInfos(); iI++)
		{
			if (bOnlyActive && !GET_PLAYER(GC.getGameINLINE().getActivePlayer()).hasTrait((TraitTypes)iI))
			{
				continue;
			}

			for (iJ = 0; iJ < GC.getTraitInfo((TraitTypes)iI).getNumConditionalFreeTraits(); iJ++)
			{
				const ConditionalFreeTrait& kCondition = GC.getTraitInfo((TraitTypes)iI).getConditionalFreeTrait(iJ);
				if (kCondition.iPrereqCivic == NO_CIVIC)
				{
					continue;
				}

				// A civic can only replace an earlier one, so this ends
				int iLoopCivic = eCivic;
				while (iLoopCivic != NO_CIVIC && iLoopCivic != kCondition.iPrereqCivic)
				{
					iLoopCivic = GC.getCivicInfo((CivicTypes)iLoopCivic).getReplacedCivic();
				}
				if (iLoopCivic == NO_CIVIC)
				{
					continue;
				}

				CvWString szConditions = getConditionalFreeTraitConditions(kCondition, false, NO_PLAYER, kCondition.iPrereqCivic);
				CvWString szSource = getLinkText(GC.getTraitInfo((TraitTypes)iI).getDescription());
				CvWString szGained = getLinkText(GC.getTraitInfo((TraitTypes)kCondition.iTrait).getDescription());
				szHelpText.append(NEWLINE);
				if (szConditions.empty())
				{
					szHelpText.append(gDLL->getText("TXT_KEY_CIVIC_CONDITIONAL_FREE_TRAIT", szSource.GetCString(), szGained.GetCString()));
				}
				else
				{
					szHelpText.append(gDLL->getText("TXT_KEY_CIVIC_CONDITIONAL_FREE_TRAIT_IF", szSource.GetCString(), szGained.GetCString(), szConditions.GetCString()));
				}
			}
		}
	}

	buildFreeTraitsString(szHelpText, GC.getCivicInfo(eCivic).getFreeTraitsVector());

	// DisableTraits of the civic (added by Trait Workshop): in the game, those of the active player
	bool bFirstDisableTrait = true;
	for (iI = 0; iI < GC.getCivicInfo(eCivic).getNumDisableTraits(); ++iI)
	{
		TraitTypes eDisableTrait = (TraitTypes)GC.getCivicInfo(eCivic).getDisableTraits(iI);
		if (bCivilopediaText || !bPlayerContext || GC.getGameINLINE().getActivePlayer() == NO_PLAYER || GET_PLAYER(GC.getGameINLINE().getActivePlayer()).hasTrait(eDisableTrait))
		{
			CvWString szDisableStart;
			CvWString szDisableTrait;
			szDisableStart.Format(L"%s%s", NEWLINE, gDLL->getText("TXT_KEY_CIVIC_DISABLE_TRAITS").c_str());
			szDisableTrait.Format(L"<link=literal>%s</link>", GC.getTraitInfo(eDisableTrait).getDescription());
			setListHelp(szHelpText, szDisableStart, szDisableTrait, L", ", bFirstDisableTrait);
			bFirstDisableTrait = false;
		}
	}

	// The traits that need no tech for the civic (NoTechCivics; added by Trait Workshop): in the game, those of the active player
	bool bFirstNoTechTrait = true;
	for (iI = 0; iI < GC.getNumTraitInfos(); ++iI)
	{
		if (GC.getTraitInfo((TraitTypes)iI).isNoTechCivic(eCivic))
		{
			if (bCivilopediaText || !bPlayerContext || GC.getGameINLINE().getActivePlayer() == NO_PLAYER || GET_PLAYER(GC.getGameINLINE().getActivePlayer()).hasTrait((TraitTypes)iI))
			{
				CvWString szNoTechStart;
				CvWString szNoTechTrait;
				szNoTechStart.Format(L"%s%s", NEWLINE, gDLL->getText("TXT_KEY_CIVIC_NO_TECH_TRAITS").c_str());
				szNoTechTrait.Format(L"<link=literal>%s</link>", GC.getTraitInfo((TraitTypes)iI).getDescription());
				setListHelp(szHelpText, szNoTechStart, szNoTechTrait, L", ", bFirstNoTechTrait);
				bFirstNoTechTrait = false;
			}
		}
	}

	// The traits that change to the civic without anarchy (NoAnarchyCivics; added by Trait Workshop): in the game, those of the active player
	bool bFirstNoAnarchyTrait = true;
	for (iI = 0; iI < GC.getNumTraitInfos(); ++iI)
	{
		if (GC.getTraitInfo((TraitTypes)iI).isNoAnarchyCivic(eCivic))
		{
			if (bCivilopediaText || !bPlayerContext || GC.getGameINLINE().getActivePlayer() == NO_PLAYER || GET_PLAYER(GC.getGameINLINE().getActivePlayer()).hasTrait((TraitTypes)iI))
			{
				CvWString szNoAnarchyStart;
				CvWString szNoAnarchyTrait;
				szNoAnarchyStart.Format(L"%s%s", NEWLINE, gDLL->getText("TXT_KEY_CIVIC_NO_ANARCHY_TRAITS").c_str());
				szNoAnarchyTrait.Format(L"<link=literal>%s</link>", GC.getTraitInfo((TraitTypes)iI).getDescription());
				setListHelp(szHelpText, szNoAnarchyStart, szNoAnarchyTrait, L", ", bFirstNoAnarchyTrait);
				bFirstNoAnarchyTrait = false;
			}
		}
	}
}

// The line of FoodProduction of a trait or a civic (added by Trait Workshop): "Surplus food also goes into units, World Wonders". The
// names of the items are those of Hurrys. Empty without the tag
CvWString getFoodProductionText(const FoodProductionItems& kItems)
{
	CvWString szItems;

	if (!kItems.isAny())
	{
		return szItems;
	}

	if (kItems.bUnits)
	{
		szItems += gDLL->getText("TXT_KEY_TRAIT_HURRY_TARGET_UNITS");
	}
	if (kItems.bBuildings)
	{
		szItems += (szItems.empty() ? L"" : L", ") + gDLL->getText("TXT_KEY_TRAIT_HURRY_TARGET_BUILDINGS");
	}
	if (kItems.bWorldWonders)
	{
		szItems += (szItems.empty() ? L"" : L", ") + gDLL->getText("TXT_KEY_TRAIT_HURRY_TARGET_WORLD_WONDERS");
	}
	if (kItems.bNationalWonders)
	{
		szItems += (szItems.empty() ? L"" : L", ") + gDLL->getText("TXT_KEY_TRAIT_HURRY_TARGET_NATIONAL_WONDERS");
	}
	if (kItems.bProjects)
	{
		szItems += (szItems.empty() ? L"" : L", ") + gDLL->getText("TXT_KEY_FOOD_PRODUCTION_PROJECTS");
	}

	return gDLL->getText("TXT_KEY_FOOD_PRODUCTION", szItems.GetCString());
}

// parseCivicInfo: the unit combat tags, the misery changes and FoodProduction of the civic
void CvGameTextMgr::parseCivicInfoUnitCombats(CvWStringBuffer& szHelpText, CivicTypes eCivic)
{
	CvWString szFoodProduction;
	int iI;

	//	UnitCombatFreeExperiences / UnitCombatProductionModifiers (building text keys)
	for (iI = 0; iI < GC.getNumUnitCombatInfos(); ++iI)
	{
		if (GC.getCivicInfo(eCivic).getUnitCombatFreeExperience(iI) != 0)
		{
			szHelpText.append(NEWLINE);
			szHelpText.append(gDLL->getText("TXT_KEY_BUILDING_FREE_XP", GC.getUnitCombatInfo((UnitCombatTypes)iI).getTextKeyWide(), GC.getCivicInfo(eCivic).getUnitCombatFreeExperience(iI)));
		}
	}

	for (iI = 0; iI < GC.getNumUnitCombatInfos(); ++iI)
	{
		if (GC.getCivicInfo(eCivic).getUnitCombatProductionModifier(iI) != 0)
		{
			szHelpText.append(NEWLINE);
			szHelpText.append(gDLL->getText("TXT_KEY_BUILDING_BUILDS_FASTER_DOMAIN", GC.getUnitCombatInfo((UnitCombatTypes)iI).getTextKeyWide(), GC.getCivicInfo(eCivic).getUnitCombatProductionModifier(iI)));
		}
	}

	//	UnitCombatUpgradeDiscounts: shown as a cost change, so a 50% discount reads "-50%"
	for (iI = 0; iI < GC.getNumUnitCombatInfos(); ++iI)
	{
		if (GC.getCivicInfo(eCivic).getUnitCombatUpgradeDiscount(iI) != 0)
		{
			szHelpText.append(NEWLINE);
			szHelpText.append(gDLL->getText("TXT_KEY_UNITCOMBAT_UPGRADE_COST_MODIFIER", GC.getUnitCombatInfo((UnitCombatTypes)iI).getTextKeyWide(), -GC.getCivicInfo(eCivic).getUnitCombatUpgradeDiscount(iI)));
		}
	}

	//	AngryYieldChanges and the like (added by Trait Workshop)
	buildMiseryChangesString(szHelpText, GC.getCivicInfo(eCivic).getAngryYieldChangeArray(), GC.getCivicInfo(eCivic).getAngryCommerceChangeArray(), GC.getCivicInfo(eCivic).getUnhealthyYieldChangeArray(), GC.getCivicInfo(eCivic).getUnhealthyCommerceChangeArray(), false);

	//	FoodProduction (added by Trait Workshop)
	szFoodProduction = getFoodProductionText(GC.getCivicInfo(eCivic).getFoodProductionItems());
	if (!szFoodProduction.empty())
	{
		szHelpText.append(NEWLINE);
		szHelpText.append(szFoodProduction);
	}

	//	UpgradeAnywhereUnitCombats
	for (iI = 0; iI < GC.getNumUnitCombatInfos(); ++iI)
	{
		if (GC.getCivicInfo(eCivic).isUpgradeAnywhereUnitCombat(iI))
		{
			szHelpText.append(NEWLINE);
			szHelpText.append(gDLL->getText(GC.getCivicInfo(eCivic).isUpgradeAnywhereExcludeEnemy(iI) ? "TXT_KEY_UNITCOMBAT_UPGRADE_ANYWHERE_NOT_ENEMY" : "TXT_KEY_UNITCOMBAT_UPGRADE_ANYWHERE", GC.getUnitCombatInfo((UnitCombatTypes)iI).getTextKeyWide()));
		}
	}
}

// BuildingEraChanges of the traits of the active player (added by Trait Workshop), in the help of a building
void CvGameTextMgr::buildTraitEraChangesString(CvWStringBuffer& szBuffer, BuildingTypes eBuilding)
{
	PlayerTypes ePlayer = GC.getGameINLINE().getActivePlayer();
	int iI;

	if (ePlayer == NO_PLAYER)
	{
		return;
	}

	const std::vector<TraitTypes>& aeTraits = GET_PLAYER(ePlayer).getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);
		int* paiYields = kTrait.getBuildingEraYieldChangeArray(GC.getBuildingInfo(eBuilding).getBuildingClassType());
		int* paiCommerces = kTrait.getBuildingEraCommerceChangeArray(GC.getBuildingInfo(eBuilding).getBuildingClassType());
		if (paiYields != NULL)
		{
			setYieldChangeHelp(szBuffer, gDLL->getText("TXT_KEY_BUILDING_ERA_CHANGE", kTrait.getTextKeyWide()).c_str(), L": ", L"", paiYields);
		}
		if (paiCommerces != NULL)
		{
			setCommerceChangeHelp(szBuffer, gDLL->getText("TXT_KEY_BUILDING_ERA_CHANGE", kTrait.getTextKeyWide()).c_str(), L": ", L"", paiCommerces);
		}
	}
}

// BuildingCosts of the traits (added by Trait Workshop), in the help of a building without a cost of its own: which traits construct it
void CvGameTextMgr::buildTraitBuildingCostString(CvWStringBuffer& szBuffer, BuildingTypes eBuilding)
{
	int iI;

	if (GC.getBuildingInfo(eBuilding).getProductionCost() > 0)
	{
		return;
	}

	for (iI = 0; iI < GC.getNumTraitInfos(); iI++)
	{
		int iCost = GC.getTraitInfo((TraitTypes)iI).getBuildingProductionCost(eBuilding);
		if (iCost > 0)
		{
			szBuffer.append(NEWLINE);
			szBuffer.append(gDLL->getText("TXT_KEY_BUILDING_TRAIT_COST", GC.getTraitInfo((TraitTypes)iI).getTextKeyWide(), iCost));
		}
	}
}

// setBuildingHelp: the effects of the tags of the building
void CvGameTextMgr::setBuildingHelpModEffects(CvWStringBuffer& szBuffer, BuildingTypes eBuilding, CvBuildingInfo& kBuilding)
{
	int iI;

	// FreeTraits (added by Trait Workshop)
	buildFreeTraitsString(szBuffer, kBuilding.getFreeTraitsVector());

	// Per world wonder in the city / owned (added by Trait Workshop)
	setYieldChangeHelp(szBuffer, gDLL->getText("TXT_KEY_BUILDING_PER_CITY_WORLD_WONDER").c_str(), L": ", L"", kBuilding.getWorldWonderYieldChangeArray());
	setCommerceChangeHelp(szBuffer, gDLL->getText("TXT_KEY_BUILDING_PER_CITY_WORLD_WONDER").c_str(), L": ", L"", kBuilding.getWorldWonderCommerceChangeArray());
	setYieldChangeHelp(szBuffer, gDLL->getText("TXT_KEY_BUILDING_PER_WORLD_WONDER").c_str(), L": ", L"", kBuilding.getGlobalWorldWonderYieldChangeArray());
	setCommerceChangeHelp(szBuffer, gDLL->getText("TXT_KEY_BUILDING_PER_WORLD_WONDER").c_str(), L": ", L"", kBuilding.getGlobalWorldWonderCommerceChangeArray());

	// Tech changes (added by Trait Workshop)
	buildBuildingChangesString(szBuffer, eBuilding);

	// Changes per population (added by Trait Workshop)
	buildPerPopulationString(szBuffer, kBuilding.getHappinessPercentPerPopulation(), HAPPY_CHAR, UNHAPPY_CHAR);
	buildPerPopulationString(szBuffer, kBuilding.getHealthPercentPerPopulation(), HEALTHY_CHAR, UNHEALTHY_CHAR);

	// FeatureYieldChanges (added by Trait Workshop): "Forest Tiles: +1 production"
	if (kBuilding.isFeatureYieldChange())
	{
		int aiYields[NUM_YIELD_TYPES];
		int iJ;

		for (iI = 0; iI < GC.getNumFeatureInfos(); iI++)
		{
			for (iJ = 0; iJ < NUM_YIELD_TYPES; iJ++)
			{
				aiYields[iJ] = kBuilding.getFeatureYieldChange(iI, iJ);
			}
			setYieldChangeHelp(szBuffer, gDLL->getText("TXT_KEY_BUILDING_FEATURE_PLOTS", GC.getFeatureInfo((FeatureTypes)iI).getTextKeyWide()).c_str(), L": ", L"", aiYields);
		}
	}

	// GlobalBuildingExtraCommerces (added by Trait Workshop)
	buildGlobalBuildingExtraCommercesString(szBuffer, eBuilding);

	// BuildingEraChanges of the traits (added by Trait Workshop)
	buildTraitEraChangesString(szBuffer, eBuilding);

	// BuildingCosts of the traits (added by Trait Workshop)
	buildTraitBuildingCostString(szBuffer, eBuilding);

	// AngryYieldChanges and the like (added by Trait Workshop)
	buildMiseryChangesString(szBuffer, kBuilding.getAngryYieldChangeArray(), kBuilding.getAngryCommerceChangeArray(), kBuilding.getUnhealthyYieldChangeArray(), kBuilding.getUnhealthyCommerceChangeArray(), false);

	// iPlotRadius (added by Trait Workshop)
	if (kBuilding.getPlotRadius() > 0)
	{
		szBuffer.append(NEWLINE);
		if (kBuilding.getPlotRadiusCultureLevel() == NO_CULTURELEVEL)
		{
			szBuffer.append(gDLL->getText("TXT_KEY_BUILDING_PLOT_RADIUS", kBuilding.getPlotRadius()));
		}
		else
		{
			szBuffer.append(gDLL->getText("TXT_KEY_BUILDING_PLOT_RADIUS_CULTURE", kBuilding.getPlotRadius(), GC.getCultureLevelInfo((CultureLevelTypes)kBuilding.getPlotRadiusCultureLevel()).getTextKeyWide()));
		}
	}

	// New and conquered cities of the owner (added by Trait Workshop)
	if (kBuilding.getNewCityPopulation() != 0)
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_NEW_CITY_POPULATION", kBuilding.getNewCityPopulation()));
	}

	if (kBuilding.isNewCityStateReligion())
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_NEW_CITY_STATE_RELIGION"));
	}

	if (kBuilding.getOccupationTimeModifier() != 0)
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_OCCUPATION_TIME_MODIFIER", kBuilding.getOccupationTimeModifier()));
	}

	if (kBuilding.getOccupationTimeModifierPerCity() != 0)
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_OCCUPATION_TIME_MODIFIER_PER_CITY", kBuilding.getOccupationTimeModifierPerCity()));
	}

	if (kBuilding.getNewCityCultureLevel() != NO_CULTURELEVEL)
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_NEW_CITY_CULTURE_LEVEL", GC.getCultureLevelInfo((CultureLevelTypes)kBuilding.getNewCityCultureLevel()).getTextKeyWide()));
	}

	// UpgradeAnywhereUnitCombats (effective while any of the player's cities has the building)
	for (iI = 0; iI < GC.getNumUnitCombatInfos(); ++iI)
	{
		if (kBuilding.isUpgradeAnywhereUnitCombat(iI))
		{
			szBuffer.append(NEWLINE);
			szBuffer.append(gDLL->getText(kBuilding.isUpgradeAnywhereExcludeEnemy(iI) ? "TXT_KEY_UNITCOMBAT_UPGRADE_ANYWHERE_NOT_ENEMY" : "TXT_KEY_UNITCOMBAT_UPGRADE_ANYWHERE", GC.getUnitCombatInfo((UnitCombatTypes)iI).getTextKeyWide()));
		}
	}
}

// buildBuildingRequiresString: the prerequisites of the tags of the building
void CvGameTextMgr::buildBuildingPrereqsString(CvWStringBuffer& szBuffer, BuildingTypes eBuilding, CvBuildingInfo& kBuilding, const CvCity* pCity, PlayerTypes ePlayer, bool bCivilopediaText)
{
	if (bCivilopediaText || (ePlayer == NO_PLAYER) || !(GET_PLAYER(ePlayer).hasPrereqOrTrait(kBuilding.getPrereqOrTraitsVector())))
	{
		buildPrereqOrTraitsString(szBuffer, kBuilding.getPrereqOrTraitsVector());
	}

	// bPrereqMetAllCivs (added by Trait Workshop)
	if (kBuilding.isPrereqMetAllCivs())
	{
		if (bCivilopediaText || ePlayer == NO_PLAYER)
		{
			szBuffer.append(NEWLINE);
			szBuffer.append(gDLL->getText("TXT_KEY_BUILDING_REQUIRES_MET_ALL_CIVS"));
		}
		else if (!GET_TEAM(GET_PLAYER(ePlayer).getTeam()).hasMetAllCivs())
		{
			szBuffer.append(NEWLINE);
			szBuffer.append(gDLL->getText("TXT_KEY_BUILDING_HAVENT_MET_ALL_CIVS"));
		}
	}

	if (bCivilopediaText || pCity == NULL || !pCity->hasPrereqAndSettledSpecialists(eBuilding))
	{
		buildPrereqSettledSpecialistsString(szBuffer, eBuilding, true);
	}

	if (bCivilopediaText || pCity == NULL || !pCity->hasPrereqOrSettledSpecialists(eBuilding))
	{
		buildPrereqSettledSpecialistsString(szBuffer, eBuilding, false);
	}

	if (bCivilopediaText || pCity == NULL || !pCity->hasPrereqOrBuildingClasses(eBuilding))
	{
		buildPrereqBuildingClassesString(szBuffer, eBuilding, ePlayer, true);
	}

	if (bCivilopediaText || pCity == NULL || !pCity->hasPrereqNotInCityBuildingClasses(eBuilding))
	{
		buildPrereqBuildingClassesString(szBuffer, eBuilding, ePlayer, false);
	}

	buildPrereqVicinityString(szBuffer, kBuilding.getPrereqOrTerrainsVector(), kBuilding.getPrereqOrFeaturesVector(), kBuilding.getPrereqRawVicinityBonusesVector(), kBuilding.getPrereqVicinityBonusesVector(), kBuilding.getPrereqOrImprovementsVector(), bCivilopediaText, pCity);

	if (bCivilopediaText || ePlayer == NO_PLAYER || !GET_PLAYER(ePlayer).hasPrereqAndCivics(eBuilding))
	{
		buildPrereqCivicsString(szBuffer, eBuilding, true);
	}

	if (bCivilopediaText || ePlayer == NO_PLAYER || !GET_PLAYER(ePlayer).hasPrereqOrCivics(eBuilding))
	{
		buildPrereqCivicsString(szBuffer, eBuilding, false);
	}

	buildPrereqCityLevelString(szBuffer, kBuilding.getPrereqPopulation(), kBuilding.getPrereqCultureLevel(), bCivilopediaText, pCity);
}

// setProjectHelp: RelocateDirection
void CvGameTextMgr::setProjectHelpRelocate(CvWStringBuffer& szBuffer, CvProjectInfo& kProject, CvCity* pCity)
{
	CvWString szTempBuffer;

	// RelocateDirection (added by Trait Workshop): "Moves this city one tile north" (or across the water, RelocateWaterRanges of
	// the traits). In a city, the terrain of the new plot and what the city removes there (the feature, as
	// citiesDestroyFeatures returns True in Trait Workshop, and the improvement)
	if (kProject.getRelocateDirection() != NO_DIRECTION)
	{
		CvPlot* pRelocatePlot = ((pCity != NULL) ? pCity->getRelocatePlot((DirectionTypes)kProject.getRelocateDirection()) : NULL);
		int iWaterPlots = ((pRelocatePlot != NULL) ? (stepDistance(pCity->getX_INLINE(), pCity->getY_INLINE(), pRelocatePlot->getX_INLINE(), pRelocatePlot->getY_INLINE()) - 1) : 0);

		szBuffer.append(NEWLINE);
		if (iWaterPlots > 0)
		{
			szBuffer.append(gDLL->getText("TXT_KEY_PROJECT_RELOCATE_ACROSS", CvCity::getRelocateDirectionTextKey((DirectionTypes)kProject.getRelocateDirection()), iWaterPlots));
		}
		else
		{
			szBuffer.append(gDLL->getText("TXT_KEY_PROJECT_RELOCATE_CITY", CvCity::getRelocateDirectionTextKey((DirectionTypes)kProject.getRelocateDirection())));
		}

		if (pRelocatePlot != NULL)
		{
			szBuffer.append(NEWLINE);
			szBuffer.append(gDLL->getText("TXT_KEY_PROJECT_RELOCATE_PLOT", GC.getTerrainInfo(pRelocatePlot->getTerrainType()).getTextKeyWide()));

			szTempBuffer.clear();
			if (pRelocatePlot->getFeatureType() != NO_FEATURE)
			{
				szTempBuffer.append(GC.getFeatureInfo(pRelocatePlot->getFeatureType()).getDescription());
			}
			if (pRelocatePlot->getImprovementType() != NO_IMPROVEMENT)
			{
				if (!szTempBuffer.empty())
				{
					szTempBuffer.append(L", ");
				}
				szTempBuffer.append(GC.getImprovementInfo(pRelocatePlot->getImprovementType()).getDescription());
			}
			if (!szTempBuffer.empty())
			{
				szBuffer.append(NEWLINE);
				szBuffer.append(gDLL->getText("TXT_KEY_PROJECT_RELOCATE_LOSES", szTempBuffer.GetCString()));
			}
		}
	}
}

// setProjectHelp: PrereqOrTechs, PrereqOrTraits, bPrereqHolyCity, iStockPerEra and iCostGrowthPercent
void CvGameTextMgr::setProjectHelpPrereqOrs(CvWStringBuffer& szBuffer, ProjectTypes eProject, CvCity* pCity, PlayerTypes ePlayer)
{
	CvProjectInfo& kProject = GC.getProjectInfo(eProject);
	CvWString szTempBuffer;
	CvWString szFirstBuffer;
	bool bFirst;
	int iI;

	// PrereqOrTechs and PrereqOrTraits (added by Trait Workshop): "Requires Optics or Paper", "Requires Trait A"
	if (kProject.getNumPrereqOrTechs() > 0)
	{
		bool bOrTech = false;
		if (pCity != NULL)
		{
			for (iI = 0; iI < kProject.getNumPrereqOrTechs(); ++iI)
			{
				if (GET_TEAM(GET_PLAYER(ePlayer).getTeam()).isHasTech((TechTypes)kProject.getPrereqOrTechs(iI)))
				{
					bOrTech = true;
					break;
				}
			}
		}

		if (!bOrTech)
		{
			bFirst = true;
			for (iI = 0; iI < kProject.getNumPrereqOrTechs(); ++iI)
			{
				szFirstBuffer.Format(L"%s%s", NEWLINE, gDLL->getText("TXT_KEY_REQUIRES").c_str());
				szTempBuffer.Format(L"<link=literal>%s</link>", GC.getTechInfo((TechTypes)kProject.getPrereqOrTechs(iI)).getDescription());
				setListHelp(szBuffer, szFirstBuffer, szTempBuffer, gDLL->getText("TXT_KEY_OR").c_str(), bFirst);
				bFirst = false;
			}
			szBuffer.append(ENDCOLR);
		}
	}

	if (kProject.getNumPrereqOrTraits() > 0)
	{
		if (pCity == NULL || !GET_PLAYER(ePlayer).hasPrereqOrTrait(kProject.getPrereqOrTraitsVector()))
		{
			buildPrereqOrTraitsString(szBuffer, kProject.getPrereqOrTraitsVector());
		}
	}

	// bPrereqHolyCity (added by Trait Workshop)
	if (kProject.isPrereqHolyCity() && (pCity == NULL || !pCity->isHolyCity()))
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_PROJECT_REQUIRES_HOLY_CITY"));
	}

	// iStockPerEra (added by Trait Workshop): in a city also how many are left
	if (kProject.getStockPerEra() > 0)
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_PROJECT_STOCK_PER_ERA", kProject.getStockPerEra()));
		if (pCity != NULL)
		{
			szBuffer.append(gDLL->getText("TXT_KEY_PROJECT_STOCK_LEFT", GET_PLAYER(ePlayer).getProjectStock(eProject)));
		}
	}

	// iCostGrowthPercent (added by Trait Workshop)
	if (kProject.getCostGrowthPercent() != 0)
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_UNIT_COST_GROWTH", kProject.getCostGrowthPercent()));
	}
}

// setBadHealthHelp: specialists, traits, city effects and aqueducts
void CvGameTextMgr::setBadHealthHelpModSources(CvWStringBuffer& szBuffer, CvCity& city)
{
	int iHealth;

	// iHealth of the specialists (added by Trait Workshop)
	iHealth = -(city.getSpecialistBadHealth());
	if (iHealth > 0)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_HEALTH_FROM_SPECIALISTS", iHealth));
		szBuffer.append(NEWLINE);
	}

	// iStateReligionHealth of the traits (added by Trait Workshop)
	iHealth = -(city.getStateReligionTraitHealth());
	if (iHealth > 0)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_HEALTH_FROM_STATE_RELIGION_TRAIT", iHealth));
		szBuffer.append(NEWLINE);
	}

	// iHealthPerReligion and BonusHealthChanges of the traits (added by Trait Workshop)
	iHealth = -(city.getTraitReligionHealth());
	if (iHealth > 0)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_HEALTH_FROM_TRAIT_RELIGIONS", iHealth));
		szBuffer.append(NEWLINE);
	}

	iHealth = -(city.getTraitBonusHealth(false));
	if (iHealth > 0)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_HEALTH_FROM_TRAIT_BONUSES", iHealth));
		szBuffer.append(NEWLINE);
	}

	// CommerceHealths of the traits (added by Trait Workshop)
	iHealth = -(city.getTraitCommerceHealth());
	if (iHealth > 0)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_HEALTH_FROM_TRAIT_COMMERCE", iHealth));
		szBuffer.append(NEWLINE);
	}

	// iHealth of the CityEffects of the traits (added by Trait Workshop)
	iHealth = -(city.getCityEffectHealth());
	if (iHealth > 0)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_HEALTH_FROM_CITY_EFFECTS", iHealth));
		szBuffer.append(NEWLINE);
	}

	// LongAqueduct/iHealthPerPlot of the traits (added by Trait Workshop)
	iHealth = -(city.getAqueductHealth());
	if (iHealth > 0)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_HEALTH_FROM_AQUEDUCT", iHealth));
		szBuffer.append(NEWLINE);
	}
}

// setGoodHealthHelp: specialists, traits, city effects and aqueducts
void CvGameTextMgr::setGoodHealthHelpModSources(CvWStringBuffer& szBuffer, CvCity& city)
{
	int iHealth;

	// iHealth of the specialists (added by Trait Workshop)
	iHealth = city.getSpecialistGoodHealth();
	if (iHealth > 0)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_GOOD_HEALTH_FROM_SPECIALISTS", iHealth));
		szBuffer.append(NEWLINE);
	}

	// iStateReligionHealth of the traits (added by Trait Workshop)
	iHealth = city.getStateReligionTraitHealth();
	if (iHealth > 0)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_GOOD_HEALTH_FROM_STATE_RELIGION_TRAIT", iHealth));
		szBuffer.append(NEWLINE);
	}

	// iHealthPerReligion and BonusHealthChanges of the traits (added by Trait Workshop)
	iHealth = city.getTraitReligionHealth();
	if (iHealth > 0)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_GOOD_HEALTH_FROM_TRAIT_RELIGIONS", iHealth));
		szBuffer.append(NEWLINE);
	}

	iHealth = city.getTraitBonusHealth(true);
	if (iHealth > 0)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_GOOD_HEALTH_FROM_TRAIT_BONUSES", iHealth));
		szBuffer.append(NEWLINE);
	}

	// CommerceHealths of the traits (added by Trait Workshop)
	iHealth = city.getTraitCommerceHealth();
	if (iHealth > 0)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_GOOD_HEALTH_FROM_TRAIT_COMMERCE", iHealth));
		szBuffer.append(NEWLINE);
	}

	// iHealth of the CityEffects of the traits (added by Trait Workshop)
	iHealth = city.getCityEffectHealth();
	if (iHealth > 0)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_GOOD_HEALTH_FROM_CITY_EFFECTS", iHealth));
		szBuffer.append(NEWLINE);
	}

	// MultipleMasters and CapitalBuildingEffects of the traits (added by Trait Workshop)
	iHealth = GET_PLAYER(city.getOwnerINLINE()).getMasterHealth();
	if (iHealth > 0)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_GOOD_HEALTH_FROM_MASTERS", iHealth));
		szBuffer.append(NEWLINE);
	}
	iHealth = city.getCapitalBuildingHealth();
	if (iHealth > 0)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_GOOD_HEALTH_FROM_CAPITAL_BUILDINGS", iHealth));
		szBuffer.append(NEWLINE);
	}

	// LongAqueduct/iHealthPerPlot of the traits (added by Trait Workshop)
	iHealth = city.getAqueductHealth();
	if (iHealth > 0)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_GOOD_HEALTH_FROM_AQUEDUCT", iHealth));
		szBuffer.append(NEWLINE);
	}
}

// setAngerHelp: specialists, traits and city effects
void CvGameTextMgr::setAngerHelpModSources(CvWStringBuffer& szBuffer, CvCity& city, int& iOldAnger, int& iNewAnger)
{
	int iAnger;

	// iHappiness of the specialists (added by Trait Workshop)
	iNewAnger -= std::min(0, city.getSpecialistBadHappiness());
	iAnger = ((iNewAnger - iOldAnger) + std::min(0, iOldAnger));
	if (iAnger > 0)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_ANGER_SPECIALISTS", iAnger));
		szBuffer.append(NEWLINE);
	}
	iOldAnger = iNewAnger;

	// iHappinessPerReligion of the traits (added by Trait Workshop)
	iNewAnger -= std::min(0, city.getTraitReligionHappiness());
	iAnger = ((iNewAnger - iOldAnger) + std::min(0, iOldAnger));
	if (iAnger > 0)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_ANGER_TRAIT_RELIGIONS", iAnger));
		szBuffer.append(NEWLINE);
	}
	iOldAnger = iNewAnger;

	// BonusHappinessChanges of the traits (added by Trait Workshop)
	iNewAnger -= city.getTraitBonusHappiness(false);
	iAnger = ((iNewAnger - iOldAnger) + std::min(0, iOldAnger));
	if (iAnger > 0)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_ANGER_TRAIT_BONUSES", iAnger));
		szBuffer.append(NEWLINE);
	}
	iOldAnger = iNewAnger;

	// iHappiness of the CityEffects of the traits (added by Trait Workshop)
	iNewAnger -= std::min(0, city.getCityEffectHappiness());
	iAnger = ((iNewAnger - iOldAnger) + std::min(0, iOldAnger));
	if (iAnger > 0)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_ANGER_CITY_EFFECTS", iAnger));
		szBuffer.append(NEWLINE);
	}
	iOldAnger = iNewAnger;
}

// setHappyHelp: specialists, traits and city effects
void CvGameTextMgr::setHappyHelpModSources(CvWStringBuffer& szBuffer, CvCity& city, int& iTotalHappy)
{
	int iHappy;

	// iHappiness of the specialists (added by Trait Workshop)
	iHappy = city.getSpecialistGoodHappiness();
	if (iHappy > 0)
	{
		iTotalHappy += iHappy;
		szBuffer.append(gDLL->getText("TXT_KEY_HAPPY_SPECIALISTS", iHappy));
		szBuffer.append(NEWLINE);
	}

	// iHappinessPerReligion of the traits (added by Trait Workshop)
	iHappy = city.getTraitReligionHappiness();
	if (iHappy > 0)
	{
		iTotalHappy += iHappy;
		szBuffer.append(gDLL->getText("TXT_KEY_HAPPY_TRAIT_RELIGIONS", iHappy));
		szBuffer.append(NEWLINE);
	}

	// BonusHappinessChanges of the traits (added by Trait Workshop)
	iHappy = city.getTraitBonusHappiness(true);
	if (iHappy > 0)
	{
		iTotalHappy += iHappy;
		szBuffer.append(gDLL->getText("TXT_KEY_HAPPY_TRAIT_BONUSES", iHappy));
		szBuffer.append(NEWLINE);
	}

	// iHappiness of the CityEffects of the traits (added by Trait Workshop)
	iHappy = city.getCityEffectHappiness();
	if (iHappy > 0)
	{
		iTotalHappy += iHappy;
		szBuffer.append(gDLL->getText("TXT_KEY_HAPPY_CITY_EFFECTS", iHappy));
		szBuffer.append(NEWLINE);
	}

	// MultipleMasters and CapitalBuildingEffects of the traits (added by Trait Workshop)
	iHappy = GET_PLAYER(city.getOwnerINLINE()).getMasterHappiness();
	if (iHappy > 0)
	{
		iTotalHappy += iHappy;
		szBuffer.append(gDLL->getText("TXT_KEY_HAPPY_MASTERS", iHappy));
		szBuffer.append(NEWLINE);
	}
	iHappy = city.getCapitalBuildingHappiness();
	if (iHappy > 0)
	{
		iTotalHappy += iHappy;
		szBuffer.append(gDLL->getText("TXT_KEY_HAPPY_CAPITAL_BUILDINGS", iHappy));
		szBuffer.append(NEWLINE);
	}
}

// setReligionHelpCity: the effects per religion of the traits of the owner
void CvGameTextMgr::setReligionHelpCityPerReligion(CvWStringBuffer& szBuffer, CvCity* pCity, bool& bHandled)
{
	CvWString szTempBuffer;
	int iHappiness;
	int i;

	// iHappinessPerReligion and iHealthPerReligion of the traits of the owner (added by Trait Workshop): for every religion in the
	// city. The happiness of the state religion follows separately, as before
	iHappiness = GET_PLAYER(pCity->getOwnerINLINE()).getHappinessPerReligion();
	if (iHappiness != 0)
	{
		if (bHandled)
		{
			szBuffer.append(L", ");
		}

		szTempBuffer.Format(L"+%d%c", abs(iHappiness), ((iHappiness > 0) ? gDLL->getSymbolID(HAPPY_CHAR) : gDLL->getSymbolID(UNHAPPY_CHAR)));
		szBuffer.append(szTempBuffer);
		bHandled = true;
	}

	int iHealth = GET_PLAYER(pCity->getOwnerINLINE()).getHealthPerReligion();
	if (iHealth != 0)
	{
		if (bHandled)
		{
			szBuffer.append(L", ");
		}

		szTempBuffer.Format(L"+%d%c", abs(iHealth), ((iHealth > 0) ? gDLL->getSymbolID(HEALTHY_CHAR) : gDLL->getSymbolID(UNHEALTHY_CHAR)));
		szBuffer.append(szTempBuffer);
		bHandled = true;
	}

	// CommercePercentPerReligion, iGreatPeopleRatePerReligion and iExperiencePerReligion of the traits of the owner (added by
	// Trait Workshop): for every religion in the city
	for (i = 0; i < NUM_COMMERCE_TYPES; i++)
	{
		int iCommercePercent = GET_PLAYER(pCity->getOwnerINLINE()).getCommercePercentPerReligion((CommerceTypes)i);
		if (iCommercePercent != 0)
		{
			if (bHandled)
			{
				szBuffer.append(L", ");
			}

			szTempBuffer.Format(L"%s%d%%%c", iCommercePercent > 0 ? "+" : "", iCommercePercent, GC.getCommerceInfo((CommerceTypes)i).getChar());
			szBuffer.append(szTempBuffer);
			bHandled = true;
		}
	}

	int iReligionGreatPeople = GET_PLAYER(pCity->getOwnerINLINE()).getGreatPeopleRatePerReligion();
	if (iReligionGreatPeople != 0)
	{
		if (bHandled)
		{
			szBuffer.append(L", ");
		}

		szBuffer.append(gDLL->getText("TXT_KEY_RELIGION_BIRTH_RATE_MOD", iReligionGreatPeople));
		bHandled = true;
	}

	int iReligionExperience = GET_PLAYER(pCity->getOwnerINLINE()).getExperiencePerReligion();
	if (iReligionExperience != 0)
	{
		if (bHandled)
		{
			szBuffer.append(L", ");
		}

		szBuffer.append(gDLL->getText("TXT_KEY_RELIGION_FREE_XP", iReligionExperience));
		bHandled = true;
	}
}

// setImprovementHelp: the effects of the tags of the improvement
void CvGameTextMgr::setImprovementHelpModEffects(CvWStringBuffer& szBuffer, ImprovementTypes eImprovement, CvImprovementInfo& info)
{
	// AdjacentImprovementYieldChanges, AdjacentFeatureYieldChanges (added by Trait Workshop), also in the Civilopedia
	int iAdjacent;
	for (iAdjacent = 0; iAdjacent < GC.getNumImprovementInfos(); iAdjacent++)
	{
		if (info.getAdjacentImprovementYieldChangeArray(iAdjacent) != NULL)
		{
			setYieldChangeHelp(szBuffer, L"", L"", gDLL->getText(((GC.getImprovementInfo((ImprovementTypes)iAdjacent).getImprovementUpgrade() != NO_IMPROVEMENT) ? "TXT_KEY_MISC_PER_ADJACENT_TYPE_LINE" : "TXT_KEY_MISC_PER_ADJACENT_TYPE"), GC.getImprovementInfo((ImprovementTypes)iAdjacent).getTextKeyWide()), info.getAdjacentImprovementYieldChangeArray(iAdjacent));
		}
	}

	for (iAdjacent = 0; iAdjacent < GC.getNumFeatureInfos(); iAdjacent++)
	{
		if (info.getAdjacentFeatureYieldChangeArray(iAdjacent) != NULL)
		{
			setYieldChangeHelp(szBuffer, L"", L"", gDLL->getText("TXT_KEY_MISC_PER_ADJACENT_TYPE", GC.getFeatureInfo((FeatureTypes)iAdjacent).getTextKeyWide()), info.getAdjacentFeatureYieldChangeArray(iAdjacent));
		}
	}

	// AdjacentPlotYieldChanges (added by Trait Workshop)
	for (iAdjacent = 0; iAdjacent < GC.getNumTerrainInfos(); iAdjacent++)
	{
		if (info.getAdjacentPlotYieldChangeArray(iAdjacent) != NULL)
		{
			setYieldChangeHelp(szBuffer, L"", L"", gDLL->getText("TXT_KEY_MISC_TO_ADJACENT_TYPE", GC.getTerrainInfo((TerrainTypes)iAdjacent).getTextKeyWide()), info.getAdjacentPlotYieldChangeArray(iAdjacent));
		}
	}

	// iUniqueRange, iMaxPerCity, iMaxPerPlayer (added by Trait Workshop)
	if (info.getUniqueRange() > 0)
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_IMPROVEMENT_UNIQUE_RANGE", info.getUniqueRange()));
	}

	if (info.getMaxPerCity() > 0)
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_IMPROVEMENT_MAX_PER_CITY", info.getMaxPerCity()));
	}

	if (info.getMaxPerPlayer() > 0)
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_IMPROVEMENT_MAX_PER_PLAYER", info.getMaxPerPlayer()));
	}

	// iRange, iHealRateChange, iRangeDefenseModifier, iPlotVisibilityChange (added by Trait Workshop)
	if (info.getHealRateChange() > 0)
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText(((info.getRange() > 0) ? "TXT_KEY_IMPROVEMENT_RANGE_HEAL" : "TXT_KEY_IMPROVEMENT_PLOT_HEAL"), info.getHealRateChange(), info.getRange()));
	}

	if (info.getRangeDefenseModifier() > 0)
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText(((info.getRange() > 0) ? "TXT_KEY_IMPROVEMENT_RANGE_DEFENSE" : "TXT_KEY_IMPROVEMENT_PLOT_DEFENSE"), info.getRangeDefenseModifier(), info.getRange()));
	}

	// bEnemyTerritory on its own plot only: TXT_KEY_IMPROVEMENT_ENEMY_TERRITORY says where it works
	if ((info.getHealRateChange() > 0 || info.getRangeDefenseModifier() > 0) && !(info.isEnemyTerritory() && info.getRange() <= 0))
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_IMPROVEMENT_RANGE_NOTE"));
	}

	if (info.getPlotVisibilityChange() != 0)
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_IMPROVEMENT_PLOT_VISIBILITY", info.getPlotVisibilityChange()));
	}

	// iCulture, iCultureRange (added by Trait Workshop)
	if (info.getCulture() > 0)
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText(((info.getCultureRange() > 0) ? "TXT_KEY_IMPROVEMENT_CULTURE" : "TXT_KEY_IMPROVEMENT_CULTURE_PLOT"), info.getCulture(), info.getCultureRange()));
	}

	setOutpostHelp(szBuffer, eImprovement);	// Outpost and bUpgradeUnworked (added by Trait Workshop)

	// Transform (added by Trait Workshop): the turns with the game speed in a game, the XML value before it (the game speed is unknown)
	if (info.getTransformTurns() > 0)
	{
		int iTransformTurns = GC.getGameINLINE().isFinalInitialized() ? GC.getGameINLINE().getImprovementTransformTurns(eImprovement) : info.getTransformTurns();
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_IMPROVEMENT_TRANSFORM", iTransformTurns));
		if (info.isTransformAbsorbBonus())
		{
			szBuffer.append(NEWLINE);
			szBuffer.append(gDLL->getText("TXT_KEY_IMPROVEMENT_TRANSFORM_ABSORB_BONUS"));
		}
		// "When it transforms, Hills become Flat land", one line per pair
		for (int iPlotChange = 0; iPlotChange < info.getNumTransformPlotChanges(); iPlotChange++)
		{
			szBuffer.append(NEWLINE);
			szBuffer.append(gDLL->getText("TXT_KEY_IMPROVEMENT_TRANSFORM_CHANGE", gDLL->getText(getTransformPlotTypeKey((PlotTypes)info.getTransformPlotChangeFrom(iPlotChange))).GetCString(), gDLL->getText(getTransformPlotTypeKey((PlotTypes)info.getTransformPlotChangeTo(iPlotChange))).GetCString()));
		}
		for (int iTerrainChange = 0; iTerrainChange < info.getNumTransformTerrainChanges(); iTerrainChange++)
		{
			szBuffer.append(NEWLINE);
			szBuffer.append(gDLL->getText("TXT_KEY_IMPROVEMENT_TRANSFORM_CHANGE", getLinkText(GC.getTerrainInfo((TerrainTypes)info.getTransformTerrainChangeFrom(iTerrainChange)).getDescription()).GetCString(), getLinkText(GC.getTerrainInfo((TerrainTypes)info.getTransformTerrainChangeTo(iTerrainChange)).getDescription()).GetCString()));
		}
		for (int iFeatureChange = 0; iFeatureChange < info.getNumTransformFeatureChanges(); iFeatureChange++)
		{
			FeatureTypes eFrom = (FeatureTypes)info.getTransformFeatureChangeFrom(iFeatureChange);
			FeatureTypes eTo = (FeatureTypes)info.getTransformFeatureChangeTo(iFeatureChange);
			szBuffer.append(NEWLINE);
			if (eFrom == NO_FEATURE)
			{
				szBuffer.append(gDLL->getText("TXT_KEY_IMPROVEMENT_TRANSFORM_ADD", getLinkText(GC.getFeatureInfo(eTo).getDescription()).GetCString()));
			}
			else if (eTo == NO_FEATURE)
			{
				szBuffer.append(gDLL->getText("TXT_KEY_IMPROVEMENT_TRANSFORM_REMOVE", getLinkText(GC.getFeatureInfo(eFrom).getDescription()).GetCString()));
			}
			else
			{
				szBuffer.append(gDLL->getText("TXT_KEY_IMPROVEMENT_TRANSFORM_CHANGE", getLinkText(GC.getFeatureInfo(eFrom).getDescription()).GetCString(), getLinkText(GC.getFeatureInfo(eTo).getDescription()).GetCString()));
			}
		}
		// NewImprovementType: NONE removes the improvement, the improvement itself stays for another round
		szBuffer.append(NEWLINE);
		if (info.getTransformImprovement() == NO_IMPROVEMENT)
		{
			szBuffer.append(gDLL->getText("TXT_KEY_IMPROVEMENT_TRANSFORM_REMOVE_SELF"));
		}
		else if (info.getTransformImprovement() == eImprovement)
		{
			szBuffer.append(gDLL->getText("TXT_KEY_IMPROVEMENT_TRANSFORM_REPEAT"));
		}
		else
		{
			szBuffer.append(gDLL->getText("TXT_KEY_IMPROVEMENT_TRANSFORM_NEW_IMPROVEMENT", getLinkText(GC.getImprovementInfo((ImprovementTypes)info.getTransformImprovement()).getDescription()).GetCString()));
		}
	}

	// ReplacedImprovement and the PrereqOrTraits of its build (added by Trait Workshop)
	// iUniqueChance, bImpassable (added by Trait Workshop)
	if (info.getUniqueChance() > 0)
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_IMPROVEMENT_UNIQUE"));
	}

	if (info.isImpassable())
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_IMPROVEMENT_IMPASSABLE"));
	}

	// bRequiresLake (added by Trait Workshop)
	if (info.isRequiresLake())
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_IMPROVEMENT_REQUIRES_LAKE"));
	}

	// bMakesPassable, iPassageMoveCost (added by Trait Workshop)
	if (info.isMakesPassable())
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_IMPROVEMENT_MAKES_PASSABLE"));

		if (info.getPassageMoveCost() > 0)
		{
			szBuffer.append(NEWLINE);
			szBuffer.append(gDLL->getText("TXT_KEY_IMPROVEMENT_PASSAGE_MOVE_COST", info.getPassageMoveCost()));
		}
	}

	if (info.getReplacedImprovement() != NO_IMPROVEMENT)
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_IMPROVEMENT_REPLACES", GC.getImprovementInfo((ImprovementTypes)info.getReplacedImprovement()).getTextKeyWide()));
	}

	for (int iBuild = 0; iBuild < GC.getNumBuildInfos(); iBuild++)
	{
		if (GC.getBuildInfo((BuildTypes)iBuild).getImprovement() == eImprovement && GC.getBuildInfo((BuildTypes)iBuild).getNumPrereqOrTraits() > 0)
		{
			buildPrereqOrTraitsString(szBuffer, GC.getBuildInfo((BuildTypes)iBuild).getPrereqOrTraitsVector());
			break;
		}
	}

	// DisableTraits of the builds (added by Trait Workshop): "Cannot be built with: Nomad"
	for (int iDisabledBuild = 0; iDisabledBuild < GC.getNumBuildInfos(); iDisabledBuild++)
	{
		const CvBuildInfo& kDisabledBuild = GC.getBuildInfo((BuildTypes)iDisabledBuild);
		if (kDisabledBuild.getImprovement() == eImprovement && kDisabledBuild.getNumDisableTraits() > 0)
		{
			CvWString szDisableTraits;
			for (int iDisableTrait = 0; iDisableTrait < kDisabledBuild.getNumDisableTraits(); iDisableTrait++)
			{
				if (!szDisableTraits.empty())
				{
					szDisableTraits += L", ";
				}
				szDisableTraits += getLinkText(GC.getTraitInfo((TraitTypes)kDisabledBuild.getDisableTraits(iDisableTrait)).getDescription());
			}
			szBuffer.append(NEWLINE);
			szBuffer.append(gDLL->getText("TXT_KEY_BUILD_DISABLE_TRAITS"));
			szBuffer.append(szDisableTraits);
			break;
		}
	}

	// UniqueBuilds of the civilizations (added by Trait Workshop)
	CvWString szUniqueCivs;
	for (int iUniqueCiv = 0; iUniqueCiv < GC.getNumCivilizationInfos(); iUniqueCiv++)
	{
		for (int iUniqueBuild = 0; iUniqueBuild < GC.getNumBuildInfos(); iUniqueBuild++)
		{
			if (GC.getBuildInfo((BuildTypes)iUniqueBuild).getImprovement() == eImprovement && GC.getCivilizationInfo((CivilizationTypes)iUniqueCiv).isUniqueBuild(iUniqueBuild))
			{
				if (!szUniqueCivs.empty())
				{
					szUniqueCivs += L", ";
				}
				szUniqueCivs += getLinkText(GC.getCivilizationInfo((CivilizationTypes)iUniqueCiv).getDescription());
				break;
			}
		}
	}
	if (!szUniqueCivs.empty())
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_IMPROVEMENT_CIVILIZATIONS", szUniqueCivs.GetCString()));
	}
}

// getAttitudeString: the attitudes of the tags
void CvGameTextMgr::getAttitudeStringModParts(CvWStringBuffer& szBuffer, PlayerTypes ePlayer, PlayerTypes eTargetPlayer, CvPlayerAI& kPlayer, int iPass)
{
	CvWString szTempBuffer;
	int iAttitudeChange;

	// iAttitudeChange of the traits of eTargetPlayer (added by Trait Workshop)
	iAttitudeChange = GET_PLAYER(eTargetPlayer).getAttitudeChange();
	if ((iPass == 0) ? (iAttitudeChange > 0) : (iAttitudeChange < 0))
	{
		szTempBuffer.Format(SETCOLR L"%s" ENDCOLR, TEXT_COLOR((iAttitudeChange > 0) ? "COLOR_POSITIVE_TEXT" : "COLOR_NEGATIVE_TEXT"), gDLL->getText("TXT_KEY_MISC_ATTITUDE_TRAITS", iAttitudeChange).GetCString());
		szBuffer.append(NEWLINE);
		szBuffer.append(szTempBuffer);
	}

	// iStationedAttitudeChange of the units of eTargetPlayer in the cities of the player (added by Trait Workshop)
	iAttitudeChange = kPlayer.AI_getStationedUnitAttitude(eTargetPlayer);
	if ((iPass == 0) ? (iAttitudeChange > 0) : (iAttitudeChange < 0))
	{
		szTempBuffer.Format(SETCOLR L"%s" ENDCOLR, TEXT_COLOR((iAttitudeChange > 0) ? "COLOR_POSITIVE_TEXT" : "COLOR_NEGATIVE_TEXT"), gDLL->getText("TXT_KEY_MISC_ATTITUDE_STATIONED_UNITS", iAttitudeChange).GetCString());
		szBuffer.append(NEWLINE);
		szBuffer.append(szTempBuffer);
	}

	// Liberation/iAttitudeChange of the traits of eTargetPlayer, for the cities it liberated to this player (added by Trait Workshop)
	iAttitudeChange = kPlayer.getLiberationAttitude(eTargetPlayer);
	if ((iPass == 0) ? (iAttitudeChange > 0) : (iAttitudeChange < 0))
	{
		szTempBuffer.Format(SETCOLR L"%s" ENDCOLR, TEXT_COLOR((iAttitudeChange > 0) ? "COLOR_POSITIVE_TEXT" : "COLOR_NEGATIVE_TEXT"), gDLL->getText("TXT_KEY_MISC_ATTITUDE_LIBERATOR", iAttitudeChange).GetCString());
		szBuffer.append(NEWLINE);
		szBuffer.append(szTempBuffer);
	}

	// Marriage/iAttitudeChange of the traits (added by Trait Workshop)
	iAttitudeChange = kPlayer.getMarriageAttitude(eTargetPlayer);
	if ((iPass == 0) ? (iAttitudeChange > 0) : (iAttitudeChange < 0))
	{
		szTempBuffer.Format(SETCOLR L"%s" ENDCOLR, TEXT_COLOR((iAttitudeChange > 0) ? "COLOR_POSITIVE_TEXT" : "COLOR_NEGATIVE_TEXT"), gDLL->getText("TXT_KEY_MISC_ATTITUDE_MARRIAGE", iAttitudeChange).GetCString());
		szBuffer.append(NEWLINE);
		szBuffer.append(szTempBuffer);
	}

	// VassalLoyalty/iAttitude of the traits of eTargetPlayer, the master of this player (added by Trait Workshop)
	iAttitudeChange = kPlayer.getVassalLoyaltyAttitude(eTargetPlayer);
	if ((iPass == 0) ? (iAttitudeChange > 0) : (iAttitudeChange < 0))
	{
		szTempBuffer.Format(SETCOLR L"%s" ENDCOLR, TEXT_COLOR((iAttitudeChange > 0) ? "COLOR_POSITIVE_TEXT" : "COLOR_NEGATIVE_TEXT"), gDLL->getText((iAttitudeChange > 0) ? "TXT_KEY_MISC_ATTITUDE_VASSAL_LOYALTY" : "TXT_KEY_MISC_ATTITUDE_VASSAL_DISLOYALTY", iAttitudeChange).GetCString());
		szBuffer.append(NEWLINE);
		szBuffer.append(szTempBuffer);
	}

	// Excommunication: eTargetPlayer is excommunicated from the state religion of this player (added by Trait Workshop)
	iAttitudeChange = GET_PLAYER(eTargetPlayer).getExcommunicatedAttitude(ePlayer);
	if ((iPass == 0) ? (iAttitudeChange > 0) : (iAttitudeChange < 0))
	{
		if (GET_PLAYER(eTargetPlayer).getExcommunicationTurnsLeft() > 0)
		{
			szTempBuffer.Format(SETCOLR L"%s" ENDCOLR, TEXT_COLOR((iAttitudeChange > 0) ? "COLOR_POSITIVE_TEXT" : "COLOR_NEGATIVE_TEXT"), gDLL->getText("TXT_KEY_MISC_ATTITUDE_EXCOMMUNICATED_TURNS", iAttitudeChange, GET_PLAYER(eTargetPlayer).getExcommunicationTurnsLeft()).GetCString());
		}
		else
		{
			szTempBuffer.Format(SETCOLR L"%s" ENDCOLR, TEXT_COLOR((iAttitudeChange > 0) ? "COLOR_POSITIVE_TEXT" : "COLOR_NEGATIVE_TEXT"), gDLL->getText("TXT_KEY_MISC_ATTITUDE_EXCOMMUNICATED", iAttitudeChange).GetCString());
		}
		szBuffer.append(NEWLINE);
		szBuffer.append(szTempBuffer);
	}

	// Crusade: this player is on a crusade against eTargetPlayer (added by Trait Workshop)
	iAttitudeChange = GET_PLAYER(eTargetPlayer).getCrusadeAttitude(ePlayer);
	if ((iPass == 0) ? (iAttitudeChange > 0) : (iAttitudeChange < 0))
	{
		szTempBuffer.Format(SETCOLR L"%s" ENDCOLR, TEXT_COLOR((iAttitudeChange > 0) ? "COLOR_POSITIVE_TEXT" : "COLOR_NEGATIVE_TEXT"), gDLL->getText("TXT_KEY_MISC_ATTITUDE_CRUSADE", iAttitudeChange).GetCString());
		szBuffer.append(NEWLINE);
		szBuffer.append(szTempBuffer);
	}

	// iDenounceAttitudeChange of the traits of the players eTargetPlayer declared war on (added by Trait Workshop)
	iAttitudeChange = kPlayer.AI_getDenounceAttitude(eTargetPlayer);
	if ((iPass == 0) ? (iAttitudeChange > 0) : (iAttitudeChange < 0))
	{
		szTempBuffer.Format(SETCOLR L"%s" ENDCOLR, TEXT_COLOR((iAttitudeChange > 0) ? "COLOR_POSITIVE_TEXT" : "COLOR_NEGATIVE_TEXT"), gDLL->getText("TXT_KEY_MISC_ATTITUDE_DENOUNCED", iAttitudeChange).GetCString());
		szBuffer.append(NEWLINE);
		szBuffer.append(szTempBuffer);
	}

	// Presences/iAttitudeTurns of the units of eTargetPlayer in the cities of this player (added by Trait Workshop)
	iAttitudeChange = kPlayer.getPresenceAttitude(eTargetPlayer);
	if (iPass == 0 && iAttitudeChange > 0)
	{
		szTempBuffer.Format(SETCOLR L"%s" ENDCOLR, TEXT_COLOR("COLOR_POSITIVE_TEXT"), gDLL->getText("TXT_KEY_MISC_ATTITUDE_PRESENCE", iAttitudeChange).GetCString());
		szBuffer.append(NEWLINE);
		szBuffer.append(szTempBuffer);
	}

	// Agendas of the leader of this player (added by Trait Workshop): the value and the cities it comes from
	for (int iAgenda = 0; iAgenda < NUM_AGENDA_TYPES; iAgenda++)
	{
		// the text for a value above 0 and the one below
		static const char* const aszAgendaTexts[NUM_AGENDA_TYPES][2] =
		{
			{ "TXT_KEY_MISC_ATTITUDE_AGENDA_LIBERATOR", "TXT_KEY_MISC_ATTITUDE_AGENDA_LIBERATOR_BAD" },
			{ "TXT_KEY_MISC_ATTITUDE_AGENDA_OCCUPIER_GOOD", "TXT_KEY_MISC_ATTITUDE_AGENDA_OCCUPIER" },
		};

		iAttitudeChange = kPlayer.AI_getAgendaAttitude(eTargetPlayer, (AgendaTypes)iAgenda);
		if ((iPass == 0) ? (iAttitudeChange > 0) : (iAttitudeChange < 0))
		{
			std::vector<CvWString> aszNames;
			CvWString szNames;
			CvString szKey = GC.getLeaderHeadInfo(kPlayer.getPersonalityType()).getAgendaAttitudeText(iAgenda);

			GET_PLAYER(eTargetPlayer).getAgendaCityNames((AgendaTypes)iAgenda, aszNames);
			for (int iName = 0; iName < (int)aszNames.size(); iName++)
			{
				CvWString szName = gDLL->getText(aszNames[iName]);
				szNames = ((iName == 0) ? szName : gDLL->getText("TXT_KEY_MISC_AGENDA_NAMES", szNames.GetCString(), szName.GetCString()));
			}
			if (szKey.empty())
			{
				szKey = aszAgendaTexts[iAgenda][(iAttitudeChange > 0) ? 0 : 1];
			}

			szTempBuffer.Format(SETCOLR L"%s" ENDCOLR, TEXT_COLOR((iAttitudeChange > 0) ? "COLOR_POSITIVE_TEXT" : "COLOR_NEGATIVE_TEXT"), gDLL->getText(szKey.GetCString(), iAttitudeChange, szNames.GetCString()).GetCString());
			szBuffer.append(NEWLINE);
			szBuffer.append(szTempBuffer);
		}
	}

	// DislikedCivics, DislikedReligions and BonusPreferences of the leader of this player (added by Trait Workshop): a line for each
	const CvLeaderHeadInfo& kLeader = GC.getLeaderHeadInfo(kPlayer.getPersonalityType());
	const wchar* szName;
	const char* szKey;
	int iType;
	int iI, iJ;
	for (iI = 0; iI < NUM_LEADER_PREFERENCE_TYPES; iI++)
	{
		for (iJ = 0; iJ < kLeader.getNumPreferences(iI); iJ++)
		{
			iAttitudeChange = kPlayer.AI_getPreferenceAttitude(eTargetPlayer, (LeaderPreferenceTypes)iI, iJ);
			if ((iPass == 0) ? (iAttitudeChange > 0) : (iAttitudeChange < 0))
			{
				iType = kLeader.getPreferenceType(iI, iJ);
				switch (iI)
				{
				case LEADER_PREFERENCE_CIVIC:
					szKey = "TXT_KEY_MISC_ATTITUDE_DISLIKED_CIVIC";
					szName = GC.getCivicInfo((CivicTypes)iType).getTextKeyWide();
					break;
				case LEADER_PREFERENCE_RELIGION:
					szKey = "TXT_KEY_MISC_ATTITUDE_DISLIKED_RELIGION";
					szName = GC.getReligionInfo((ReligionTypes)iType).getTextKeyWide();
					break;
				default:
					szKey = ((iAttitudeChange > 0) ? "TXT_KEY_MISC_ATTITUDE_LIKED_BONUS" : "TXT_KEY_MISC_ATTITUDE_DISLIKED_BONUS");
					szName = GC.getBonusInfo((BonusTypes)iType).getTextKeyWide();
					break;
				}
				szTempBuffer.Format(SETCOLR L"%s" ENDCOLR, TEXT_COLOR((iAttitudeChange > 0) ? "COLOR_POSITIVE_TEXT" : "COLOR_NEGATIVE_TEXT"), gDLL->getText(szKey, iAttitudeChange, szName).GetCString());
				szBuffer.append(NEWLINE);
				szBuffer.append(szTempBuffer);
			}
		}
	}
}

// setProductionHelp: the building production modifiers of the traits
void CvGameTextMgr::setProductionHelpBuildingMods(CvWStringBuffer& szBuffer, CvCity& city, BuildingTypes eBuilding, int& iBaseModifier)
{
	// CityPlotBuildingProductionModifiers of the traits (added by Trait Workshop)
	int iCityPlotBuildingMod = city.getCityPlotBuildingProductionModifier(eBuilding);
	if (0 != iCityPlotBuildingMod)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_HELP_PROD_CITY_PLOTS", iCityPlotBuildingMod));
		szBuffer.append(NEWLINE);
		iBaseModifier += iCityPlotBuildingMod;
	}

	// BuildingProductionModifiers of the CityEffects of the traits (added by Trait Workshop)
	int iCityEffectMod = city.getCityEffectBuildingProductionModifier(eBuilding);
	if (0 != iCityEffectMod)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_HELP_PROD_CITY_EFFECTS", iCityEffectMod));
		szBuffer.append(NEWLINE);
		iBaseModifier += iCityEffectMod;
	}

	// Buildings the capital has (iCapitalBuildingProductionModifier of traits, added by Trait Workshop)
	int iCapitalBuildingMod = city.getCapitalBuildingProductionModifier(eBuilding);
	if (0 != iCapitalBuildingMod)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_HELP_PROD_CAPITAL_BUILDING", iCapitalBuildingMod));
		szBuffer.append(NEWLINE);
		iBaseModifier += iCapitalBuildingMod;
	}
}

// setCommerceHelp: traits, city effects, misery and population
void CvGameTextMgr::setCommerceHelpModSources(CvWStringBuffer& szBuffer, CvCity& city, CommerceTypes eCommerceType, CvCommerceInfo& info, int& iBaseCommerceRate)
{
	// WorldWonderCommerceChanges and GlobalWorldWonderCommerceChanges of the traits (added by Trait Workshop)
	int iWonderCommerce = city.getTraitWorldWonderCommerce(eCommerceType);
	if (0 != iWonderCommerce)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_HELP_TRAIT_WONDER_COMMERCE", iWonderCommerce, info.getChar()));
		szBuffer.append(NEWLINE);
		iBaseCommerceRate += 100 * iWonderCommerce;
	}

	// NearbyCityCommerce of the traits (added by Trait Workshop)
	int iNearbyCityCommerce = city.getNearbyCityCommerce(eCommerceType);
	if (0 != iNearbyCityCommerce)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_HELP_NEARBY_CITY_COMMERCE", iNearbyCityCommerce, info.getChar()));
		szBuffer.append(NEWLINE);
		iBaseCommerceRate += 100 * iNearbyCityCommerce;
	}

	// CommerceChanges and PopulationCommercePercents of the CityEffects of the traits (added by Trait Workshop)
	int iCityEffectCommerce = city.getCityEffectCommerce(eCommerceType);
	if (0 != iCityEffectCommerce)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_HELP_CITY_EFFECT_COMMERCE", iCityEffectCommerce, info.getChar()));
		szBuffer.append(NEWLINE);
		iBaseCommerceRate += 100 * iCityEffectCommerce;
	}

	// CapitalBuildingEffects of the traits (added by Trait Workshop)
	int iCapitalBuildingCommerce = city.getCapitalBuildingCommerce(eCommerceType);
	if (0 != iCapitalBuildingCommerce)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_HELP_CAPITAL_BUILDING_COMMERCE", iCapitalBuildingCommerce, info.getChar()));
		szBuffer.append(NEWLINE);
		iBaseCommerceRate += 100 * iCapitalBuildingCommerce;
	}

	int iPopulationCommerce = city.getPopulationCommerceTimes100(eCommerceType);
	if (0 != iPopulationCommerce)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_HELP_POPULATION_COMMERCE", formatHundredths(iPopulationCommerce).GetCString(), info.getChar()));
		szBuffer.append(NEWLINE);
		iBaseCommerceRate += iPopulationCommerce;
	}

	// AngryCommerceChanges and UnhealthyCommerceChanges (added by Trait Workshop)
	int iAngryCommerce = city.getAngryCommerce(eCommerceType);
	if (0 != iAngryCommerce)
	{
		// The same member keeps the change per extra happiness (HappyCommercePercents)
		szBuffer.append(gDLL->getText(((city.angryPopulation() > 0) ? "TXT_KEY_MISC_HELP_ANGRY_COMMERCE" : "TXT_KEY_MISC_HELP_HAPPY_COMMERCE"), iAngryCommerce, info.getChar()));
		szBuffer.append(NEWLINE);
		iBaseCommerceRate += 100 * iAngryCommerce;
	}

	int iUnhealthyCommerce = city.getUnhealthyCommerce(eCommerceType);
	if (0 != iUnhealthyCommerce)
	{
		szBuffer.append(gDLL->getText(((city.healthRate() < 0) ? "TXT_KEY_MISC_HELP_UNHEALTHY_COMMERCE" : "TXT_KEY_MISC_HELP_HEALTHY_COMMERCE"), iUnhealthyCommerce, info.getChar()));
		szBuffer.append(NEWLINE);
		iBaseCommerceRate += 100 * iUnhealthyCommerce;
	}
}

// setEspionageCostHelp: killing and kidnapping great people
void CvGameTextMgr::setEspionageCostHelpGreatPerson(CvWStringBuffer& szBuffer, CvEspionageMissionInfo& kMission, CvPlayer& kPlayer, const CvPlot* pPlot, int iExtraData)
{
	// bKillGreatPerson and bKidnapGreatPerson (added by Trait Workshop)
	if (kMission.isKillGreatPerson() || kMission.isKidnapGreatPerson())
	{
		if (NULL != pPlot)
		{
			CvCity* pCity = pPlot->getPlotCity();
			SpecialistTypes eSpecialist = kPlayer.getSpyGreatPersonTarget(pCity, iExtraData);

			if (NULL != pCity && NO_SPECIALIST != eSpecialist)
			{
				if (kMission.isKidnapGreatPerson())
				{
					CvCity* pCapital = kPlayer.getCapitalCity();
					if (NULL != pCapital)
					{
						szBuffer.append(gDLL->getText("TXT_KEY_ESPIONAGE_HELP_KIDNAP_GREAT_PERSON", GC.getSpecialistInfo(eSpecialist).getTextKeyWide(), pCity->getNameKey(), pCapital->getNameKey()));
						szBuffer.append(NEWLINE);
					}
				}
				else
				{
					szBuffer.append(gDLL->getText("TXT_KEY_ESPIONAGE_HELP_KILL_GREAT_PERSON", GC.getSpecialistInfo(eSpecialist).getTextKeyWide(), pCity->getNameKey()));
					szBuffer.append(NEWLINE);
				}
			}
		}
	}
}

// iDistantCityPlotHelp of the traits (added by Trait Workshop): with a unit that can found a city selected, whether a city on
// this plot would be distant: on another landmass than the capital, or on its coast and that far from it
void CvGameTextMgr::setPlotHelpDistantCity(CvWStringBuffer& szString, CvPlot* pPlot)
{
	if (!GC.getGameINLINE().isFinalInitialized())
	{
		return;
	}

	CvUnit* pUnit = gDLL->getInterfaceIFace()->getHeadSelectedUnit();
	if (pUnit == NULL || !pUnit->isFound() || pUnit->getOwnerINLINE() != GC.getGameINLINE().getActivePlayer() || pPlot->isWater() || pPlot->isImpassable())
	{
		return;
	}

	CvPlayer& kPlayer = GET_PLAYER(pUnit->getOwnerINLINE());
	int iMinDistance = kPlayer.sumTraitValues(&CvTraitInfo::getDistantCityPlotHelp);
	CvCity* pCapital = kPlayer.getCapitalCity();
	if (iMinDistance <= 0 || pCapital == NULL)
	{
		return;
	}

	int iDistance = plotDistance(pPlot->getX_INLINE(), pPlot->getY_INLINE(), pCapital->getX_INLINE(), pCapital->getY_INLINE());

	szString.append(NEWLINE);
	if (pPlot->getArea() != pCapital->getArea())
	{
		szString.append(gDLL->getText("TXT_KEY_PLOT_DISTANT_CITY_LANDMASS", iDistance));
	}
	else if (iDistance >= iMinDistance && pPlot->isCoastalLand(GC.getMIN_WATER_SIZE_FOR_OCEAN()))
	{
		szString.append(gDLL->getText("TXT_KEY_PLOT_DISTANT_CITY_YES", iDistance));
	}
	else
	{
		szString.append(gDLL->getText("TXT_KEY_PLOT_DISTANT_CITY_NO", iDistance, iMinDistance));
	}
}

// PrereqOrTraits and ReplacedBuild of the builds (added by Trait Workshop): the help lists the builds of the active player. Without
// one (the pedia from the main menu) it lists them all.
bool isBuildForActivePlayer(BuildTypes eBuild)
{
	PlayerTypes ePlayer = GC.getGameINLINE().getActivePlayer();

	return (ePlayer == NO_PLAYER || GET_PLAYER(ePlayer).canBuildByTraits(eBuild));
}

// AttitudeCombatPercents of the promotions (added by Trait Workshop): for the combat odds, a line for each attitude with AI players
// ("<attitude> civs: +X%"), and a line for the part over the caps of the promotions
static void appendAttitudeCombatLines(CvWStringBuffer& szString, const CvUnit* pUnit)
{
	int iTotal = pUnit->getAttitudeCombatPercent();
	int iRaw = 0;
	int iPercent;
	int iI;

	if (iTotal == 0)
	{
		return;
	}

	for (iI = 0; iI < NUM_ATTITUDE_TYPES; iI++)
	{
		iPercent = pUnit->getAttitudeCombatPercentOf((AttitudeTypes)iI);
		if (iPercent != 0)
		{
			iRaw += iPercent;
			szString.append(NEWLINE);
			szString.append(gDLL->getText("TXT_KEY_COMBAT_PLOT_ATTITUDE_STRENGTH", GC.getAttitudeInfo((AttitudeTypes)iI).getTextKeyWide(), iPercent));
		}
	}

	if (iTotal != iRaw)
	{
		szString.append(NEWLINE);
		szString.append(gDLL->getText("TXT_KEY_COMBAT_PLOT_ATTITUDE_CAP", iTotal - iRaw));
	}
}

// All the civilizations of the leader have the trait (added by Trait Workshop). The screens that list the leaders give no civilization
bool isTraitOfLeaderCivilizations(LeaderHeadTypes eLeader, int iTrait)
{
	bool bFound = false;
	int iI;

	for (iI = 0; iI < GC.getNumCivilizationInfos(); ++iI)
	{
		if (GC.getCivilizationInfo((CivilizationTypes)iI).isLeaders(eLeader))
		{
			if (!GC.getCivilizationInfo((CivilizationTypes)iI).hasTrait(iTrait))
			{
				return false;
			}
			bFound = true;
		}
	}

	return bFound;
}

// AttitudeCombatPercents, iAnarchy and iGoldenAge of the promotions, and CombatLevel of the traits (added by Trait
// Workshop), for the combat odds
void appendPromotionCombatLines(CvWStringBuffer& szString, const CvUnit* pUnit)
{
	int iModifier;

	appendAttitudeCombatLines(szString, pUnit);

	iModifier = pUnit->getAnarchyCombatModifier();
	if (iModifier != 0)
	{
		szString.append(NEWLINE);
		szString.append(gDLL->getText("TXT_KEY_COMBAT_PLOT_ANARCHY_MOD", iModifier));
	}

	iModifier = pUnit->getGoldenAgeCombatModifier();
	if (iModifier != 0)
	{
		szString.append(NEWLINE);
		szString.append(gDLL->getText("TXT_KEY_COMBAT_PLOT_GOLDEN_AGE_MOD", iModifier));
	}

	iModifier = pUnit->getPresenceCombatPercent();	// Presences
	if (iModifier != 0)
	{
		szString.append(NEWLINE);
		szString.append(gDLL->getText("TXT_KEY_COMBAT_PLOT_PRESENCE_MOD", iModifier));
	}

	iModifier = GET_PLAYER(pUnit->getOwnerINLINE()).getCombatLevelPercent();
	if (iModifier != 0)
	{
		szString.append(NEWLINE);
		szString.append(gDLL->getText("TXT_KEY_COMBAT_PLOT_COMBAT_LEVEL_MOD", iModifier));
	}
}

// Tunnel entrances of the mountain range (bTunnel, added by Trait Workshop). All the entrances count, seen or not
void appendTunnelHelp(CvWStringBuffer& szString, const CvPlot* pPlot)
{
	if (pPlot->isPeak() && pPlot->getPeakRangeTunnels() > 0)
	{
		szString.append(NEWLINE);
		if (pPlot->getPeakRangeTunnels() == 1)
		{
			szString.append(gDLL->getText("TXT_KEY_PLOT_TUNNEL_ONE_ENTRANCE"));
		}
		else
		{
			szString.append(gDLL->getText("TXT_KEY_PLOT_TUNNEL_ENTRANCES", pPlot->getPeakRangeTunnels()));
		}
	}
}

//	DisableTraits (added by Trait Workshop): "Cannot be obtained with: Nomad"; in the game, the traits of the active player
void appendTechDisableTraits(CvWStringBuffer& szBuffer, TechTypes eTech, bool bCivilopediaText, bool bPlayerContext)
{
	if (GC.getTechInfo(eTech).getNumDisableTraits() > 0)
	{
		bool bFirstDisableTrait = true;
		int iDisableTrait;
		for (iDisableTrait = 0; iDisableTrait < GC.getTechInfo(eTech).getNumDisableTraits(); iDisableTrait++)
		{
			TraitTypes eDisableTrait = (TraitTypes)GC.getTechInfo(eTech).getDisableTraits(iDisableTrait);
			if (bCivilopediaText || !bPlayerContext || GC.getGameINLINE().getActivePlayer() == NO_PLAYER || GET_PLAYER(GC.getGameINLINE().getActivePlayer()).hasTrait(eDisableTrait))
			{
				CvWString szDisableStart;
				CvWString szDisableTrait;
				szDisableStart.Format(L"%s%s", NEWLINE, gDLL->getText("TXT_KEY_TECH_DISABLE_TRAITS").c_str());
				szDisableTrait.Format(L"<link=literal>%s</link>", GC.getTraitInfo(eDisableTrait).getDescription());
				setListHelp(szBuffer, szDisableStart, szDisableTrait, L", ", bFirstDisableTrait);
				bFirstDisableTrait = false;
			}
		}
	}
}

// Excommunication of the traits of eTargetPlayer (added by Trait Workshop): its own attitude toward ePlayer, which decides
// whether it can have ePlayer excommunicated (CvPlayer::canExcommunicate)
void appendExcommunicationAttitude(CvWStringBuffer& szBuffer, PlayerTypes ePlayer, PlayerTypes eTargetPlayer)
{
	const CvPlayerAI& kPlayer = GET_PLAYER(ePlayer);
	CvWString szTempBuffer;

	const CvPlayerAI& kJudge = GET_PLAYER(eTargetPlayer);
	if (kJudge.getExcommunicationAttitude() != NO_ATTITUDE && kJudge.getTeam() != kPlayer.getTeam())
	{
		AttitudeTypes eJudgeAttitude = kJudge.getExcommunicationJudgeAttitude(ePlayer);
		bool bCan = kJudge.canExcommunicate(ePlayer);
		const char* szKey = "TXT_KEY_MISC_EXCOMMUNICATION_ATTITUDE";
		if (bCan)
		{
			szKey = "TXT_KEY_MISC_EXCOMMUNICATION_TARGET";
		}
		else if (eJudgeAttitude <= kJudge.getExcommunicationAttitude())
		{
			// the attitude is low enough, but not the same state religion
			szKey = "TXT_KEY_MISC_EXCOMMUNICATION_OTHER_RELIGION";
		}
		szTempBuffer.Format(SETCOLR L"%s" ENDCOLR, TEXT_COLOR(bCan ? "COLOR_NEGATIVE_TEXT" : "COLOR_HIGHLIGHT_TEXT"), gDLL->getText(szKey, kJudge.getNameKey(), GC.getAttitudeInfo(eJudgeAttitude).getTextKeyWide()).GetCString());
		szBuffer.append(NEWLINE);
		szBuffer.append(szTempBuffer);
	}
}

// CommerceModifiers of the specialists of the city (added by Trait Workshop)
int appendCommerceModifiers(CvWStringBuffer& szBuffer, const CvCity& city, CommerceTypes eCommerceType)
{
	CvCommerceInfo& info = GC.getCommerceInfo(eCommerceType);
	int iModifier = 0;

	int iSpecialistCommerceMod = 0;
	for (int iSpecialist = 0; iSpecialist < GC.getNumSpecialistInfos(); iSpecialist++)
	{
		int iSpecialistCount = city.getSpecialistCount((SpecialistTypes)iSpecialist) + city.getFreeSpecialistCount((SpecialistTypes)iSpecialist);
		iSpecialistCommerceMod += iSpecialistCount * GC.getSpecialistInfo((SpecialistTypes)iSpecialist).getCommerceModifier(eCommerceType);
	}
	if (0 != iSpecialistCommerceMod)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_HELP_YIELD_SPECIALIST_MODIFIER", iSpecialistCommerceMod, info.getChar()));
		szBuffer.append(NEWLINE);
		iModifier += iSpecialistCommerceMod;
	}


	// Resources: CommerceModifiers of the bonuses (added by Trait Workshop)
	int iBonusCommerceMod = city.getBonusCommerceRateModifier(eCommerceType);
	if (0 != iBonusCommerceMod)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_HELP_YIELD_BONUS", iBonusCommerceMod, info.getChar()));
		szBuffer.append(NEWLINE);
		iModifier += iBonusCommerceMod;
	}

	return iModifier;
}

// YieldModifiers of the specialists of the city (added by Trait Workshop)
int appendSpecialistYieldModifiers(CvWStringBuffer& szBuffer, const CvCity& city, YieldTypes eYieldType)
{
	CvYieldInfo& info = GC.getYieldInfo(eYieldType);
	int iBaseModifier = 0;

	int iSpecialistMod = 0;
	for (int iSpecialist = 0; iSpecialist < GC.getNumSpecialistInfos(); iSpecialist++)
	{
		int iSpecialistCount = city.getSpecialistCount((SpecialistTypes)iSpecialist) + city.getFreeSpecialistCount((SpecialistTypes)iSpecialist);
		iSpecialistMod += iSpecialistCount * GC.getSpecialistInfo((SpecialistTypes)iSpecialist).getYieldModifier(eYieldType);
	}
	if (0 != iSpecialistMod)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_HELP_YIELD_SPECIALIST_MODIFIER", iSpecialistMod, info.getChar()));
		szBuffer.append(NEWLINE);
		iBaseModifier += iSpecialistMod;
	}

	return iBaseModifier;
}

// iStateReligionGreatPeopleRateModifier of the traits, in a city with the state religion (added by Trait Workshop)
int appendReligionGreatPeopleModifiers(CvWStringBuffer& szBuffer, const CvCity& city, CvTraitInfo& trait)
{
	CvPlayer& owner = GET_PLAYER(city.getOwnerINLINE());
	int iModifier = 0;
	int iTraitMod;

	iTraitMod = trait.getStateReligionGreatPeopleRateModifier();
	if (0 != iTraitMod && owner.getStateReligion() != NO_RELIGION && city.isHasReligion(owner.getStateReligion()))
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_HELP_GREATPEOPLE_TRAIT_STATE_RELIGION", iTraitMod, trait.getTextKeyWide()));
		szBuffer.append(NEWLINE);
		iModifier += iTraitMod;
	}

	// iGreatPeopleRatePerReligion of the traits, for each religion in the city (added by Trait Workshop)
	iTraitMod = trait.getGreatPeopleRatePerReligion() * city.getReligionCount();
	if (0 != iTraitMod)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_HELP_GREATPEOPLE_TRAIT_RELIGIONS", iTraitMod, trait.getTextKeyWide()));
		szBuffer.append(NEWLINE);
		iModifier += iTraitMod;
	}

	return iModifier;
}

// iTradeRouteCultureToCapitalPercent of the traits: what the capital gets from the other city of a trade route
void appendTradeRouteCultureToCapital(CvWStringBuffer& szBuffer, const CvCity* pCity, const CvCity* pOtherCity)
{
	int iPercent = GET_PLAYER(pCity->getOwnerINLINE()).sumTraitValues(&CvTraitInfo::getTradeRouteCultureToCapitalPercent);
	int iCultureTimes100 = std::max(0, pOtherCity->getCommerceRateTimes100(COMMERCE_CULTURE)) * iPercent / 100;

	if (iCultureTimes100 > 0 && pOtherCity->getOwnerINLINE() != pCity->getOwnerINLINE())
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_TRADE_ROUTE_CULTURE_TO_CAPITAL", formatHundredths(iCultureTimes100).GetCString()));
	}
}

// IncomingTradeRoutes/bPreferred of the traits of the owner of the other city of a trade route
void appendPreferredTradeRoute(CvWStringBuffer& szBuffer, const CvCity* pCity, const CvCity* pOtherCity)
{
	const CvPlayer& kOther = GET_PLAYER(pOtherCity->getOwnerINLINE());
	TraitTypes eTrait;

	if (GET_PLAYER(pCity->getOwnerINLINE()).isPreferredTradePartner(pOtherCity->getOwnerINLINE()))
	{
		eTrait = kOther.findTraitWithFlag(&CvTraitInfo::isIncomingTradeRoutesPreferred);
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_TRADE_ROUTE_PREFERRED", GC.getTraitInfo(eTrait).getTextKeyWide(), kOther.getCivilizationShortDescriptionKey()));
	}
}

// The sum of these, in the help of the culture of the capital
void appendTradeRouteCultureIncome(CvWStringBuffer& szBuffer, const CvCity* pCity)
{
	if (pCity->getTradeRouteCultureIncomeTimes100() > 0)
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_TRADE_ROUTE_CULTURE_INCOME", formatHundredths(pCity->getTradeRouteCultureIncomeTimes100()).GetCString()));
	}
}
