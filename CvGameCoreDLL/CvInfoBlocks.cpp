// CvInfoBlocks.cpp (added by Trait Workshop)
//
// The tags of the mod in the info classes of CvInfos.h: their default values, the arrays freed by the destructor, the
// reading from XML and the XML cache. The functions of BtS in CvInfos.cpp keep the text of BtS and call these at the end:
// initTraitWorkshop from the constructor, uninitTraitWorkshop from the destructor, readTraitWorkshop(pXML) before
// the return of read(CvXMLLoadUtility*), readPass2TraitWorkshop before the return of readPass2, and readTraitWorkshop(stream)
// and writeTraitWorkshop at the end of the cache functions. A mod that takes in Trait Workshop adds those calls to its
// own functions (the cache ones after its own data, readTraitWorkshop(stream) without the flag of its class).
//
// The cache: the flag of the class is SAVE_FLAG_TRAIT_WORKSHOP_BLOCK and the block has its own flag, which goes on from
// the flag of the class before 3.0. A cache of BtS (flag 0) or of Trait Workshop before 3.0 has the data of the mod right
// after that of BtS under the flag of the class, so CvInfos.cpp passes that flag and readTraitWorkshop reads the data
// with it. New data goes at the end of a block, with its flag raised and the reading under if (uiFlag > N). Civ4 does not
// seem to write the cache of the infos for a mod (docs/xml-rules.md), but read and write must still stay in step.
// A class without a block gets all its functions here when it gets its first tag.

#include "CvGameCoreDLL.h"
#include "CvInfos.h"
#include "CvGlobals.h"
#include "CvXMLLoadUtility.h"
#include "CvDLLXMLIFaceBase.h"
#include "CvGameCoreUtils.h"
#include "CvInfosReadUtils.h"


// The version of the Actions in a cache (ACTION_STREAM_VERSION): uiAIValue, uiWarConditions and uiLeader are the flags of the block since
// which the Actions have iAIValue, bOutmatched and bInvaded, and LeaderType and iMaxPopulation; uiPact: bDefensivePact, uiCombatLevel: iCombatLevel, uiBonuses: PlotCondition/Bonuses and the like
static int getActionVersion(uint uiFlag, uint uiAIValue, uint uiWarConditions, uint uiLeader, uint uiPact, uint uiCombatLevel, uint uiBonuses)
{
	return (uiFlag >= uiBonuses) ? 6 : ((uiFlag >= uiCombatLevel) ? 5 : ((uiFlag >= uiPact) ? 4 : ((uiFlag >= uiLeader) ? 3 : ((uiFlag >= uiWarConditions) ? 2 : ((uiFlag >= uiAIValue) ? 1 : 0)))));
}


// --- CvTechInfo

void CvTechInfo::readTraitWorkshop(CvXMLLoadUtility* pXML)
{
	// Python hooks and Actions (added by Trait Workshop)
	m_kEvents.read(pXML, ACTION_OWNER_TECH);

	// Traits are loaded after techs: readPass3() finds the types
	readTypeList(pXML, "FreeTraits", m_aszFreeTraitTypes);
	readTypeList(pXML, "DisableTraits", m_aszDisableTraitTypes);
}

void CvTechInfo::readTraitWorkshop(FDataStreamBase* stream, uint uiClassFlag)
{
	uint uiFlag = uiClassFlag;	// a cache of BtS or of Trait Workshop before 3.0: the flag of the class
	if (uiClassFlag >= SAVE_FLAG_TRAIT_WORKSHOP_BLOCK)
	{
		stream->Read(&uiFlag);		// flag of the block
	}

	// uiFlag 0: cache written before FreeTraits existed. The types are strings: readPass3() finds them after the traits load
	m_aszFreeTraitTypes.clear();
	m_aiFreeTraits.clear();
	if (uiFlag > 0)
	{
		int iNumTypes;
		int iType;
		CvString szType;

		stream->Read(&iNumTypes);
		for (iType = 0; iType < iNumTypes; iType++)
		{
			stream->ReadString(szType);
			m_aszFreeTraitTypes.push_back(szType);
		}
	}

	// uiFlag < 2: cache written before the Python hooks existed (added by Trait Workshop). From 4 on they are in CvInfoEvents, at the end
	if (uiFlag > 1 && uiFlag < 4)
	{
		CvString szExpression;

		stream->ReadString(szExpression);
		m_kEvents.setPython(ACTION_OWNER_TECH, TECH_EVENT_DISCOVERED, szExpression);
	}

	// uiFlag < 3: cache written before DisableTraits existed (added by Trait Workshop). Strings, as the FreeTraits
	m_aszDisableTraitTypes.clear();
	m_aiDisableTraits.clear();
	if (uiFlag > 2)
	{
		int iNumTypes;
		int iType;
		CvString szType;

		stream->Read(&iNumTypes);
		for (iType = 0; iType < iNumTypes; iType++)
		{
			stream->ReadString(szType);
			m_aszDisableTraitTypes.push_back(szType);
		}
	}

	// uiFlag < 4: cache written before CvInfoEvents existed (added by Trait Workshop)
	if (uiFlag > 3)
	{
		m_kEvents.read(stream, ACTION_OWNER_TECH, getActionVersion(uiFlag, 5, 6, 7, 8, 9, 10));
	}
}

void CvTechInfo::writeTraitWorkshop(FDataStreamBase* stream)
{
	int iType;

	uint uiFlag=10;	// 10: Description, Bonuses, iMinPlots, iMinReligions and PrereqAndTraits in the Actions, 9: iCombatLevel in the Actions, 8: bDefensivePact in the Actions, 7: LeaderType and iMaxPopulation in the Actions, 6: bOutmatched and bInvaded in the Actions, 5: iAIValue of the Actions, 4: CvInfoEvents (the Python hooks and the Actions), 1: FreeTraits, 2: PyOnDiscovered, 3: DisableTraits (added by Trait Workshop)
	stream->Write(uiFlag);		// flag of the block

	stream->Write((int)m_aszFreeTraitTypes.size());
	for (iType = 0; iType < (int)m_aszFreeTraitTypes.size(); iType++)
	{
		stream->WriteString(m_aszFreeTraitTypes[iType]);
	}
	stream->Write((int)m_aszDisableTraitTypes.size());
	for (iType = 0; iType < (int)m_aszDisableTraitTypes.size(); iType++)
	{
		stream->WriteString(m_aszDisableTraitTypes[iType]);
	}
	m_kEvents.write(stream);
}

// --- CvSpecialistInfo

void CvSpecialistInfo::initTraitWorkshop()
{
	m_iHappiness = 0;
	m_iHealth = 0;
	m_iMaintenanceModifier = 0;
	m_iEspionageDefense = 0;
	m_iGreatPeopleRateModifier = 0;
	m_iDefense = 0;
	m_iBombardDefense = 0;
	m_iDomesticGreatGeneralRateModifier = 0;
	m_bNoUnhappiness = false;
	m_bNoAnarchyDisorder = false;
	m_bExclusiveSettle = false;
	m_piYieldModifier = NULL;
	m_piExtraSpecialistCommerce = NULL;
	m_piCommerceModifier = NULL;
}

void CvSpecialistInfo::uninitTraitWorkshop()
{
	SAFE_DELETE_ARRAY(m_piYieldModifier);
	SAFE_DELETE_ARRAY(m_piExtraSpecialistCommerce);
	SAFE_DELETE_ARRAY(m_piCommerceModifier);
}

void CvSpecialistInfo::readTraitWorkshop(CvXMLLoadUtility* pXML)
{
	pXML->GetChildXmlValByName(&m_iHappiness, "iHappiness");
	pXML->GetChildXmlValByName(&m_iHealth, "iHealth");

	// City effects (added by Trait Workshop)
	readYieldChanges(pXML, "YieldModifiers", &m_piYieldModifier);
	pXML->GetChildXmlValByName(&m_iMaintenanceModifier, "iMaintenanceModifier");
	pXML->GetChildXmlValByName(&m_iEspionageDefense, "iEspionageDefense");
	pXML->GetChildXmlValByName(&m_bNoUnhappiness, "bNoUnhappiness");
	pXML->GetChildXmlValByName(&m_iGreatPeopleRateModifier, "iGreatPeopleRateModifier");
	pXML->GetChildXmlValByName(&m_iDefense, "iDefense");
	pXML->GetChildXmlValByName(&m_iBombardDefense, "iBombardDefense");
	pXML->GetChildXmlValByName(&m_iDomesticGreatGeneralRateModifier, "iDomesticGreatGeneralRateModifier");
	readTypeStringValueList(pXML, "FeatureHappinessChanges", "FeatureHappinessChange", "FeatureType", "iHappinessChange", m_aszFeatureHappinessTypes, m_aiFeatureHappinessValues);	// features are loaded later: readPass3()
	readCommerceChanges(pXML, "ExtraSpecialistCommerces", &m_piExtraSpecialistCommerce);
	readCommerceChanges(pXML, "CommerceModifiers", &m_piCommerceModifier);
	readTypeStringValueList(pXML, "FreeSpecialistCounts", "FreeSpecialistCount", "SpecialistType", "iFreeSpecialistCount", m_aszFreeSpecialistTypes, m_aiFreeSpecialistValues);	// the later specialists are not loaded yet: readPass3()
	pXML->GetChildXmlValByName(&m_bNoAnarchyDisorder, "bNoAnarchyDisorder");
	pXML->GetChildXmlValByName(&m_bExclusiveSettle, "bExclusiveSettle");
}

// --- CvPromotionInfo

void CvPromotionInfo::initTraitWorkshop()
{
	m_iAIWeight = 0;
	m_iExpireChance = 0;
	m_iPromotionVictory = NO_PROMOTION;
	m_iPromotionVictoryChance = 100;
	m_iPromotionCombatApply = NO_PROMOTION;
	m_iPromotionCombatApplyChance = 100;
	m_iFreeXPPerTurn = 0;
	m_iFreeXPCap = 100;
	m_iGoldFromCombat = 0;
	m_iFreeXPTurns = 1;
	m_aPresences.clear();
	m_iCombatCapturePercent = 0;
	m_iCombatHealPercent = 0;
	m_iBarbarianCapturePercent = 0;
	m_iCapturePrereqTech = NO_TECH;
	m_iEnslavementChance = 0;
	m_iEnslavedUnitClass = NO_UNITCLASS;
	m_iCombatGoldStealPercent = 0;
	m_iCombatGoldStealMax = 0;
	m_iCombatPromotionStealChance = 0;
	for (int iCommerce = 0; iCommerce < NUM_COMMERCE_TYPES; iCommerce++)
	{
		m_aiCombatCostCommercePercent[iCommerce] = 0;
	}
	m_iCombatExperiencePercent = 0;
	m_iCombatPromotionStealCount = 0;
	m_bUpgradeToLoser = false;
	m_iCombatPercentInBorders = 0;
	m_iCombatPercentOverseas = 0;
	m_iCombatPercentForeignTerritory = 0;
	m_iOtherReligionCombatPercent = 0;
	m_iFlatlandCombatPercent = 0;
	m_iFlatlandWithdrawal = 0;
	m_iBarbarianCombatPercent = 0;
	m_bBarbarianNoXPCap = false;
	m_bBarbarianGreatGeneral = false;
	m_iGoldenAgeAdvantageCombatPercent = 0;
	m_iStateReligionCityAttack = 0;
	m_iConqueredCityAttack = 0;
	m_bRivalTerritory = false;
	m_bRiverNavigation = false;
	m_bFreeEmbark = false;
	m_bPillageNoMoveCost = false;
	m_iPillageHealPercent = 0;
	m_iPillageExperience = 0;
	m_iBuildingCombatMaxPercent = -1;
	m_iEncirclementSidePercent = 0;
	m_iEncirclementRearPercent = 0;
	m_iEncirclementMaxUnitsPerPlot = -1;
	m_iBonusCombatMaxPercent = 0;
	m_iWarWearinessCombatPercent = 0;
	m_iWarWearinessCombatMaxPercent = 0;
	m_iStrongerEnemyCombatPercent = 0;
	m_iCombatGoldPerStrength = 0;
	m_iFormerMasterCombatPercent = 0;
	m_iRevengeCombatPercent = 0;
	m_iJustWarCombatPercent = 0;
	m_iDefenseCombatPercent = 0;
	m_iFacingFrontPercent = 0;
	m_iFacingSidePercent = 0;
	m_iFacingRearPercent = 0;
	m_iTechGapPerTech = 0;
	m_iTechGapPerTechCost = 0;
	m_iTechGapMaxPercent = 0;
	m_iAttitudeCombatMaxPercent = -1;
	m_iAnarchyCombatPercent = 0;
	m_iGoldenAgeCombatPercent = 0;
	m_bRiverAttack = false;
	m_bForcedLabor = false;
	m_iConstructionWorkRate = 0;
	m_iShipwreckRange = 0;
	m_iShipwreckHealthPercent = 0;
	m_iRiverCrossingDamagePercent = 0;
	m_bRemovedByCombat = false;
	m_bRemovedWhenHealed = false;
	m_bNoDamagePenalty = false;
	m_bAIControl = false;
	m_iCoastalCombatPercent = 0;
	m_bChooseGoody = false;
	m_bHiddenNationality = false;
}

void CvPromotionInfo::readTraitWorkshop(CvXMLLoadUtility* pXML)
{
	CvString szTextVal;

	pXML->GetChildXmlValByName(&m_iAIWeight, "iAIWeight");	// added by Trait Workshop

	// Python hooks and Actions (added by Trait Workshop)
	m_kEvents.read(pXML);

	// Tags of the mod outside the nodes
	pXML->GetChildXmlValByName(&m_bRivalTerritory, "bRivalTerritory");
	pXML->GetChildXmlValByName(&m_bNoDamagePenalty, "bNoDamagePenalty");
	pXML->GetChildXmlValByName(&m_bAIControl, "bAIControl");
	pXML->GetChildXmlValByName(&m_bChooseGoody, "bChooseGoody");
	pXML->GetChildXmlValByName(&m_bHiddenNationality, "bHiddenNationality");
	pXML->GetChildXmlValByName(&m_bForcedLabor, "bForcedLabor");
	// Construction (added by Trait Workshop): the builds are found in readConstructionBuilds(), after they are loaded
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Construction"))
	{
		readTypeList(pXML, "BuildTypes", m_aszConstructionBuildTypes);
		pXML->GetChildXmlValByName(&m_iConstructionWorkRate, "iWorkRate");
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	// BonusAffinities (added by Trait Workshop): resolved in readPass3(), after the bonuses are loaded
	readTypeStringValueList(pXML, "BonusAffinities", "BonusAffinity", "BonusType", "iAffinity", m_aszBonusAffinityTypes, m_aiBonusAffinityValues);

	// FeatureSpreads (added by Trait Workshop): the features are loaded before the promotions
	m_aiFeatureSpreadFeature.clear();
	m_aiFeatureSpreadChance.clear();
	m_aiFeatureSpreadRange.clear();
	m_aiFeatureSpreadNotOwnPlot.clear();
	m_aiFeatureSpreadForce.clear();
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "FeatureSpreads"))
	{
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "FeatureSpread"))
		{
			do
			{
				int iSpreadFeature;
				int iSpreadChance = 0;
				int iSpreadRange = 0;
				bool bNotOwnPlot = false;
				bool bForce = false;

				pXML->GetChildXmlValByName(szTextVal, "FeatureType");
				iSpreadFeature = pXML->FindInInfoClass(szTextVal);
				pXML->GetChildXmlValByName(&iSpreadChance, "iSpreadChance");
				pXML->GetChildXmlValByName(&iSpreadRange, "iSpreadRange");
				pXML->GetChildXmlValByName(&bNotOwnPlot, "bNotOwnPlot");
				pXML->GetChildXmlValByName(&bForce, "bForce");

				if (iSpreadFeature > -1 && iSpreadChance > 0)
				{
					m_aiFeatureSpreadFeature.push_back(iSpreadFeature);
					m_aiFeatureSpreadChance.push_back(iSpreadChance);
					m_aiFeatureSpreadRange.push_back(std::max(0, iSpreadRange));
					m_aiFeatureSpreadNotOwnPlot.push_back(bNotOwnPlot ? 1 : 0);
					m_aiFeatureSpreadForce.push_back(bForce ? 1 : 0);
				}
			}
			while (gDLL->getXMLIFace()->LocateNextSiblingNodeByTagName(pXML->GetXML(), "FeatureSpread"));

			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}

	// The nodes of the promotion tags (added by Trait Workshop). The defaults are set first, because a left out node reads nothing
	m_iPromotionVictoryChance = 100;
	m_iPromotionCombatApplyChance = 100;
	m_iFreeXPCap = 100;
	m_iEnslavedUnitClass = NO_UNITCLASS;
	m_iBuildingCombatMaxPercent = -1;
	m_aiAttitudeCombatPercent.clear();
	m_iAttitudeCombatMaxPercent = -1;
	m_aiEnslavementUnitClassType.clear();
	m_aiEnslavementUnitClassEnslaved.clear();
	m_aiBuildingCombatBuildingClass.clear();
	m_aiBuildingCombatSpecialBuilding.clear();
	m_aiBuildingCombatPercent.clear();
	m_aiBuildingCombatStateReligion.clear();
	m_aszBuildingCombatBuildingClassTypes.clear();
	m_aszBuildingCombatSpecialBuildingTypes.clear();
	m_aiImpassablePlotPassageTerrain.clear();
	m_aiImpassablePlotPassageFeature.clear();
	m_aiImpassablePlotPassageDamage.clear();
	m_aiImpassablePlotPassageMoveCost.clear();
	m_aiImpassablePlotPassageRemoveFeature.clear();

	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Expire"))
	{
		pXML->GetChildXmlValByName(&m_iExpireChance, "iChance");
		pXML->GetChildXmlValByName(&m_bRemovedByCombat, "bByCombat");
		pXML->GetChildXmlValByName(&m_bRemovedWhenHealed, "bWhenHealed");
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}

	// CombatPromotions: Victory and Apply name a promotion, so they are read in readPass2
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "CombatPromotions"))
	{
		pXML->GetChildXmlValByName(&m_iPromotionVictoryChance, "iVictoryChance", 100);
		pXML->GetChildXmlValByName(&m_iPromotionCombatApplyChance, "iApplyChance", 100);
		pXML->GetChildXmlValByName(&m_iCombatPromotionStealChance, "iStealChance");
		pXML->GetChildXmlValByName(&m_iCombatPromotionStealCount, "iStealCount");
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}

	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "FreeXP"))
	{
		pXML->GetChildXmlValByName(&m_iFreeXPPerTurn, "iPerTurn");
		pXML->GetChildXmlValByName(&m_iFreeXPCap, "iCap", 100);
		pXML->GetChildXmlValByName(&m_iFreeXPTurns, "iTurns", 1);
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}

	readPresences(pXML);	// Presences (CvPresences.cpp)

	// BarbarianExperience: experience from the fights with the barbarians (the animals too)
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "BarbarianExperience"))
	{
		pXML->GetChildXmlValByName(&m_bBarbarianNoXPCap, "bNoCap");
		pXML->GetChildXmlValByName(&m_bBarbarianGreatGeneral, "bGreatGeneral");
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}

	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "CombatSpoils"))
	{
		pXML->GetChildXmlValByName(&m_iGoldFromCombat, "iGold");
		pXML->GetChildXmlValByName(&m_iCombatGoldStealPercent, "iGoldStealPercent");
		pXML->GetChildXmlValByName(&m_iCombatGoldStealMax, "iGoldStealMax");
		m_iCombatGoldStealMax = std::max(0, m_iCombatGoldStealMax);	// -1: no limit, as 0. The limits are added up
		pXML->GetChildXmlValByName(&m_iCombatGoldPerStrength, "iGoldPerStrength");
		pXML->GetChildXmlValByName(&m_iCombatCapturePercent, "iCapturePercent");
		pXML->GetChildXmlValByName(&m_iBarbarianCapturePercent, "iBarbarianCapturePercent");
		// CapturePrereqTech: the techs are loaded before the promotions, as for TechPrereq
		CvString szCaptureTech;
		pXML->GetChildXmlValByName(szCaptureTech, "CapturePrereqTech");
		m_iCapturePrereqTech = pXML->FindInInfoClass(szCaptureTech);
		pXML->GetChildXmlValByName(&m_iCombatHealPercent, "iHealPercent");
		pXML->GetChildXmlValByName(&m_iCombatExperiencePercent, "iExperiencePercent");
		pXML->GetChildXmlValByName(&m_bUpgradeToLoser, "bUpgradeToLoser");
		// CostCommercePercents: <iCommerce> in the order of the commerces (gold, research, culture, espionage), as CommerceChanges;
		// the commerce infos are loaded after the promotions
		int* piCostCommerce = NULL;
		readCommerceChanges(pXML, "CostCommercePercents", &piCostCommerce);
		for (int iCommerce = 0; iCommerce < NUM_COMMERCE_TYPES; iCommerce++)
		{
			m_aiCombatCostCommercePercent[iCommerce] = piCostCommerce[iCommerce];
		}
		SAFE_DELETE_ARRAY(piCostCommerce);
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}

	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Enslavement"))
	{
		pXML->GetChildXmlValByName(&m_iEnslavementChance, "iChance");
		pXML->GetChildXmlValByName(szTextVal, "EnslavedUnitClass");
		m_iEnslavedUnitClass = pXML->FindInInfoClass(szTextVal);
		// UnitClasses: <EnslavementUnitClass> with the loser's UnitClassType and the EnslavedUnitClass it becomes
		// (NONE: not enslaved)
		m_aiEnslavementUnitClassType.clear();
		m_aiEnslavementUnitClassEnslaved.clear();
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "UnitClasses"))
		{
			if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "EnslavementUnitClass"))
			{
				do
				{
					pXML->GetChildXmlValByName(szTextVal, "UnitClassType");
					int iLoserUnitClass = pXML->FindInInfoClass(szTextVal);
					pXML->GetChildXmlValByName(szTextVal, "EnslavedUnitClass");
					int iEnslavedUnitClass = pXML->FindInInfoClass(szTextVal);
					if (iLoserUnitClass > -1)
					{
						m_aiEnslavementUnitClassType.push_back(iLoserUnitClass);
						m_aiEnslavementUnitClassEnslaved.push_back(iEnslavedUnitClass);
					}
				}
				while (gDLL->getXMLIFace()->LocateNextSiblingNodeByTagName(pXML->GetXML(), "EnslavementUnitClass"));

				gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
			}

			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}

	// ConditionalCombat: combat percents under conditions. The terrains and features are loaded before the promotions; the
	// bonuses, building classes and special buildings are resolved in readPass3()
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "ConditionalCombat"))
	{
		pXML->GetChildXmlValByName(&m_iCombatPercentInBorders, "iInBorders");
		pXML->GetChildXmlValByName(&m_iCombatPercentOverseas, "iOverseas");
		pXML->GetChildXmlValByName(&m_iCombatPercentForeignTerritory, "iForeignTerritory");
		pXML->GetChildXmlValByName(&m_iFlatlandCombatPercent, "iFlatland");
		pXML->GetChildXmlValByName(&m_iFlatlandWithdrawal, "iFlatlandWithdrawal");
		pXML->GetChildXmlValByName(&m_iCoastalCombatPercent, "iCoastal");
		pXML->GetChildXmlValByName(&m_iBarbarianCombatPercent, "iBarbarian");
		pXML->GetChildXmlValByName(&m_iOtherReligionCombatPercent, "iOtherReligion");
		pXML->GetChildXmlValByName(&m_iGoldenAgeAdvantageCombatPercent, "iGoldenAgeAdvantage");
		pXML->GetChildXmlValByName(&m_iStateReligionCityAttack, "iStateReligionCityAttack");
		pXML->GetChildXmlValByName(&m_iConqueredCityAttack, "iConqueredCityAttack");
		pXML->GetChildXmlValByName(&m_iStrongerEnemyCombatPercent, "iStrongerEnemy");
		pXML->GetChildXmlValByName(&m_iFormerMasterCombatPercent, "iFormerMaster");
		pXML->GetChildXmlValByName(&m_iRevengeCombatPercent, "iRevenge");
		pXML->GetChildXmlValByName(&m_iJustWarCombatPercent, "iJustWar");
		pXML->GetChildXmlValByName(&m_iDefenseCombatPercent, "iDefense");
		pXML->GetChildXmlValByName(&m_iAnarchyCombatPercent, "iAnarchy");
		pXML->GetChildXmlValByName(&m_iGoldenAgeCombatPercent, "iGoldenAge");
		// AttitudeCombatPercents: any number of AttitudeCombatPercent (AttitudeType, iCombatPercent), then iMaxPercent (-1 when
		// left out). The attitudes are loaded before the promotions
		readTypeValueList(pXML, "AttitudeCombatPercents", "AttitudeCombatPercent", "AttitudeType", "iCombatPercent", NUM_ATTITUDE_TYPES, m_aiAttitudeCombatPercent);
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "AttitudeCombatPercents"))
		{
			pXML->GetChildXmlValByName(&m_iAttitudeCombatMaxPercent, "iMaxPercent", -1);
			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}
		// Encirclement: iSidePercent, iRearPercent, iMaxUnitsPerPlot
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Encirclement"))
		{
			pXML->GetChildXmlValByName(&m_iEncirclementSidePercent, "iSidePercent");
			pXML->GetChildXmlValByName(&m_iEncirclementRearPercent, "iRearPercent");
			pXML->GetChildXmlValByName(&m_iEncirclementMaxUnitsPerPlot, "iMaxUnitsPerPlot", -1);
			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}
		// Facing: iFrontPercent, iSidePercent, iRearPercent
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Facing"))
		{
			pXML->GetChildXmlValByName(&m_iFacingFrontPercent, "iFrontPercent");
			pXML->GetChildXmlValByName(&m_iFacingSidePercent, "iSidePercent");
			pXML->GetChildXmlValByName(&m_iFacingRearPercent, "iRearPercent");
			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}
			// TechGap: iPerTech, iPerTechCost, iMax
			if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "TechGap"))
			{
				pXML->GetChildXmlValByName(&m_iTechGapPerTech, "iPerTech");
				pXML->GetChildXmlValByName(&m_iTechGapPerTechCost, "iPerTechCost");
				pXML->GetChildXmlValByName(&m_iTechGapMaxPercent, "iMax");
				m_iTechGapMaxPercent = std::max(0, m_iTechGapMaxPercent);	// -1: no limit, as 0. The limits are added up
				gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
			}
		readTypeValueList(pXML, "AttackFromTerrains", "AttackFromTerrain", "TerrainType", "iAttackFromTerrain", GC.getNumTerrainInfos(), m_aiAttackFromTerrainPercent);
		readTypeValueList(pXML, "AttackFromFeatures", "AttackFromFeature", "FeatureType", "iAttackFromFeature", GC.getNumFeatureInfos(), m_aiAttackFromFeaturePercent);
		// BuildingCombatPercents
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "BuildingCombatPercents"))
		{
			if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "BuildingCombatPercent"))
			{
				do
				{
					CvString szBuildingClass = "";
					CvString szSpecialBuilding = "";
					int iBuildingCombatPercent = 0;
					bool bStateReligion = false;

					pXML->GetChildXmlValByName(szBuildingClass, "BuildingClassType");
					pXML->GetChildXmlValByName(szSpecialBuilding, "SpecialBuildingType");
					pXML->GetChildXmlValByName(&iBuildingCombatPercent, "iCombatPercent");
					pXML->GetChildXmlValByName(&bStateReligion, "bStateReligion");

					if (iBuildingCombatPercent != 0 && (!szBuildingClass.empty() || !szSpecialBuilding.empty()))
					{
						m_aszBuildingCombatBuildingClassTypes.push_back(szBuildingClass);
						m_aszBuildingCombatSpecialBuildingTypes.push_back(szSpecialBuilding);
						m_aiBuildingCombatPercent.push_back(iBuildingCombatPercent);
						m_aiBuildingCombatStateReligion.push_back(bStateReligion ? 1 : 0);
					}
				}
				while (gDLL->getXMLIFace()->LocateNextSiblingNodeByTagName(pXML->GetXML(), "BuildingCombatPercent"));

				gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
			}

			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}
		pXML->GetChildXmlValByName(&m_iBuildingCombatMaxPercent, "iBuildingCombatMaxPercent", -1);
		readTypeStringValueList(pXML, "BonusCombatPercents", "BonusCombatPercent", "BonusType", "iCombatPercent", m_aszBonusCombatTypes, m_aiBonusCombatValues);
		pXML->GetChildXmlValByName(&m_iBonusCombatMaxPercent, "iBonusCombatMaxPercent");
		readCivicCombats(pXML);
		pXML->GetChildXmlValByName(&m_iWarWearinessCombatPercent, "iWarWeariness");
		pXML->GetChildXmlValByName(&m_iWarWearinessCombatMaxPercent, "iWarWearinessMax");
		m_iWarWearinessCombatMaxPercent = std::max(0, m_iWarWearinessCombatMaxPercent);	// -1: no limit, as 0. The limits are added up
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}

	// Movement. ImpassablePlotPassages: terrains and features are loaded before promotions
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Movement"))
	{
		pXML->GetChildXmlValByName(&m_bRiverNavigation, "bRiverNavigation");
		pXML->GetChildXmlValByName(&m_bFreeEmbark, "bFreeEmbark");
		pXML->GetChildXmlValByName(&m_iRiverCrossingDamagePercent, "iRiverCrossingDamagePercent");
		pXML->GetChildXmlValByName(&m_bRiverAttack, "bRiverAttack");
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "ImpassablePlotPassages"))
		{
			if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "ImpassablePlotPassage"))
			{
				do
				{
					int iTerrain;
					int iFeature;
					int iDamage;
					int iMoveCost = 0;
					bool bRemoveFeature = false;

					pXML->GetChildXmlValByName(szTextVal, "TerrainType");
					iTerrain = pXML->FindInInfoClass(szTextVal);
					pXML->GetChildXmlValByName(szTextVal, "FeatureType");
					iFeature = pXML->FindInInfoClass(szTextVal);
					pXML->GetChildXmlValByName(&iDamage, "iDamagePercent");
					pXML->GetChildXmlValByName(&iMoveCost, "iExtraMoveCost");
					pXML->GetChildXmlValByName(&bRemoveFeature, "bRemoveFeature");

					if (iTerrain > -1 || iFeature > -1)
					{
						m_aiImpassablePlotPassageTerrain.push_back(iTerrain);
						m_aiImpassablePlotPassageFeature.push_back(iFeature);
						m_aiImpassablePlotPassageDamage.push_back(std::max(0, iDamage));
						m_aiImpassablePlotPassageMoveCost.push_back(std::max(0, iMoveCost));
						m_aiImpassablePlotPassageRemoveFeature.push_back(bRemoveFeature ? 1 : 0);
					}
				}
				while (gDLL->getXMLIFace()->LocateNextSiblingNodeByTagName(pXML->GetXML(), "ImpassablePlotPassage"));

				gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
			}

			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}

	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Pillage"))
	{
		pXML->GetChildXmlValByName(&m_bPillageNoMoveCost, "bNoMoveCost");
		pXML->GetChildXmlValByName(&m_iPillageHealPercent, "iHealPercent");
		pXML->GetChildXmlValByName(&m_iPillageExperience, "iExperience");
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}

	// Shipwreck (added by Trait Workshop). Terrains are loaded before promotions
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Shipwreck"))
	{
		pXML->GetChildXmlValByName(&m_iShipwreckRange, "iRange");
		pXML->GetChildXmlValByName(&m_iShipwreckHealthPercent, "iHealthPercent");
		readTypeList(pXML, "DeadlyTerrains", m_aiShipwreckDeadlyTerrains);
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

void CvPromotionInfo::readPass2TraitWorkshop(CvXMLLoadUtility* pXML)
{
	CvString szTextVal;

	// CombatPromotions (added by Trait Workshop)
	m_iPromotionVictory = NO_PROMOTION;
	m_iPromotionCombatApply = NO_PROMOTION;
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "CombatPromotions"))
	{
		szTextVal = "";
		pXML->GetChildXmlValByName(szTextVal, "Victory");
		m_iPromotionVictory = pXML->FindInInfoClass(szTextVal);

		szTextVal = "";
		pXML->GetChildXmlValByName(szTextVal, "Apply");
		m_iPromotionCombatApply = pXML->FindInInfoClass(szTextVal);
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

void CvPromotionInfo::readTraitWorkshop(FDataStreamBase* stream, uint uiClassFlag)
{
	uint uiFlag = uiClassFlag;	// a cache of BtS or of Trait Workshop before 3.0: the flag of the class
	if (uiClassFlag >= SAVE_FLAG_TRAIT_WORKSHOP_BLOCK)
	{
		stream->Read(&uiFlag);		// flag of the block
	}

	// uiFlag 0: cache written before the status and combat result tags existed
	if (uiFlag > 0)
	{
		stream->Read(&m_iExpireChance);
		stream->Read(&m_bRemovedByCombat);
		stream->Read(&m_iPromotionVictory);
		stream->Read(&m_iPromotionVictoryChance);
	}
	else
	{
		m_iExpireChance = 0;
		m_bRemovedByCombat = false;
		m_iPromotionVictory = NO_PROMOTION;
		m_iPromotionVictoryChance = 100;
	}

	// uiFlag < 2: cache written before bRemovedWhenHealed, PromotionCombatApply and iFreeXPPerTurn existed
	if (uiFlag > 1)
	{
		stream->Read(&m_bRemovedWhenHealed);
		stream->Read(&m_iPromotionCombatApply);
		stream->Read(&m_iPromotionCombatApplyChance);
		stream->Read(&m_iFreeXPPerTurn);
		stream->Read(&m_iFreeXPCap);
	}
	else
	{
		m_bRemovedWhenHealed = false;
		m_iPromotionCombatApply = NO_PROMOTION;
		m_iPromotionCombatApplyChance = 100;
		m_iFreeXPPerTurn = 0;
		m_iFreeXPCap = 100;
	}

	// uiFlag < 3: cache written before iGoldFromCombat and iCombatCapturePercent existed
	if (uiFlag > 2)
	{
		stream->Read(&m_iGoldFromCombat);
		stream->Read(&m_iCombatCapturePercent);
	}
	else
	{
		m_iGoldFromCombat = 0;
		m_iCombatCapturePercent = 0;
	}

	// uiFlag < 4: cache written before the combat heal, enslavement and steal tags existed
	m_aiEnslavementUnitClassType.clear();
	m_aiEnslavementUnitClassEnslaved.clear();
	if (uiFlag > 3)
	{
		int iCount;
		int iElement;
		int i;

		stream->Read(&m_iCombatHealPercent);
		stream->Read(&m_iEnslavementChance);
		stream->Read(&m_iEnslavedUnitClass);
		stream->Read(&iCount);
		for (i = 0; i < iCount; i++)
		{
			stream->Read(&iElement);
			m_aiEnslavementUnitClassType.push_back(iElement);
			stream->Read(&iElement);
			m_aiEnslavementUnitClassEnslaved.push_back(iElement);
		}
		stream->Read(&m_iCombatGoldStealPercent);
		stream->Read(&m_iCombatGoldStealMax);
		stream->Read(&m_iCombatPromotionStealChance);
	}
	else
	{
		m_iCombatHealPercent = 0;
		m_iEnslavementChance = 0;
		m_iEnslavedUnitClass = NO_UNITCLASS;
		m_iCombatGoldStealPercent = 0;
		m_iCombatGoldStealMax = 0;
		m_iCombatPromotionStealChance = 0;
	}

	// uiFlag < 5: cache written before iCombatPercentInBorders existed
	m_iCombatPercentInBorders = 0;
	if (uiFlag > 4)
	{
		stream->Read(&m_iCombatPercentInBorders);
	}

	// uiFlag < 6: cache written before ImpassablePlotPassages existed
	m_aiImpassablePlotPassageTerrain.clear();
	m_aiImpassablePlotPassageFeature.clear();
	m_aiImpassablePlotPassageDamage.clear();
	m_aiImpassablePlotPassageMoveCost.clear();
	m_aiImpassablePlotPassageRemoveFeature.clear();
	if (uiFlag > 5)
	{
		int iNumPassages;
		int iValue;
		int iPassage;

		stream->Read(&iNumPassages);
		for (iPassage = 0; iPassage < iNumPassages; iPassage++)
		{
			stream->Read(&iValue);
			m_aiImpassablePlotPassageTerrain.push_back(iValue);
			stream->Read(&iValue);
			m_aiImpassablePlotPassageFeature.push_back(iValue);
			stream->Read(&iValue);
			m_aiImpassablePlotPassageDamage.push_back(iValue);

			// uiFlag < 7: cache written before iExtraMoveCost and bRemoveFeature existed
			iValue = 0;
			if (uiFlag > 6)
			{
				stream->Read(&iValue);
			}
			m_aiImpassablePlotPassageMoveCost.push_back(iValue);
			iValue = 0;
			if (uiFlag > 6)
			{
				stream->Read(&iValue);
			}
			m_aiImpassablePlotPassageRemoveFeature.push_back(iValue);
		}
	}

	// uiFlag < 7: cache written before iRiverCrossingDamagePercent existed
	m_iRiverCrossingDamagePercent = 0;
	if (uiFlag > 6)
	{
		stream->Read(&m_iRiverCrossingDamagePercent);
	}

	// uiFlag < 8: cache written before bNoDamagePenalty existed
	m_bNoDamagePenalty = false;
	if (uiFlag > 7)
	{
		stream->Read(&m_bNoDamagePenalty);
	}

	// uiFlag < 9: cache written before bChooseGoody existed
	m_bChooseGoody = false;
	if (uiFlag > 8)
	{
		stream->Read(&m_bChooseGoody);
	}

	// uiFlag < 10: cache written before FeatureSpreads existed
	m_aiFeatureSpreadFeature.clear();
	m_aiFeatureSpreadChance.clear();
	m_aiFeatureSpreadRange.clear();
	m_aiFeatureSpreadNotOwnPlot.clear();
	m_aiFeatureSpreadForce.clear();
	if (uiFlag > 9)
	{
		int iNumSpreads;
		int iSpreadValue;
		int iSpread;

		stream->Read(&iNumSpreads);
		for (iSpread = 0; iSpread < iNumSpreads; iSpread++)
		{
			stream->Read(&iSpreadValue);
			m_aiFeatureSpreadFeature.push_back(iSpreadValue);
			stream->Read(&iSpreadValue);
			m_aiFeatureSpreadChance.push_back(iSpreadValue);
			stream->Read(&iSpreadValue);
			m_aiFeatureSpreadRange.push_back(iSpreadValue);
			stream->Read(&iSpreadValue);
			m_aiFeatureSpreadNotOwnPlot.push_back(iSpreadValue);
			stream->Read(&iSpreadValue);
			m_aiFeatureSpreadForce.push_back(iSpreadValue);
		}
	}

	// uiFlag < 11: cache written before bHiddenNationality existed
	m_bHiddenNationality = false;
	if (uiFlag > 10)
	{
		stream->Read(&m_bHiddenNationality);
	}

	// uiFlag < 12: cache written before BonusAffinities existed
	m_aiBonusAffinity.clear();
	if (uiFlag > 11)
	{
		readPrereqOrTraits(stream, m_aiBonusAffinity);
	}

	// uiFlag < 13: cache written before iCombatPercentOverseas existed
	m_iCombatPercentOverseas = 0;
	if (uiFlag > 12)
	{
		stream->Read(&m_iCombatPercentOverseas);
	}

	// uiFlag < 14: cache written before iOtherReligionCombatPercent and iStateReligionCityAttack existed
	m_iOtherReligionCombatPercent = 0;
	m_iStateReligionCityAttack = 0;
	if (uiFlag > 13)
	{
		stream->Read(&m_iOtherReligionCombatPercent);
		stream->Read(&m_iStateReligionCityAttack);
	}

	// uiFlag < 15: cache written before bRivalTerritory existed
	m_bRivalTerritory = false;
	if (uiFlag > 14)
	{
		stream->Read(&m_bRivalTerritory);
	}

	// uiFlag < 16: cache written before the Python hooks existed (added by Trait Workshop). From 33 on they are in CvUnitEvents, at the
	// end
	if (uiFlag > 15 && uiFlag < 33)
	{
		CvString szExpression;

		stream->ReadString(szExpression);
		m_kEvents.setPython(UNIT_EVENT_COMBAT_WIN, szExpression);
		stream->ReadString(szExpression);
		m_kEvents.setPython(UNIT_EVENT_COMBAT_LOSS, szExpression);
		stream->ReadString(szExpression);
		m_kEvents.setPython(UNIT_EVENT_BEGIN_TURN, szExpression);
	}

	// uiFlag < 17: cache written before bRiverNavigation, bFreeEmbark, bPillageNoMoveCost and iPillageHealPercent existed
	m_bRiverNavigation = false;
	m_bFreeEmbark = false;
	m_bPillageNoMoveCost = false;
	m_iPillageHealPercent = 0;
	if (uiFlag > 16)
	{
		stream->Read(&m_bRiverNavigation);
		stream->Read(&m_bFreeEmbark);
		stream->Read(&m_bPillageNoMoveCost);
		stream->Read(&m_iPillageHealPercent);
	}

	// uiFlag < 18: cache written before iPillageExperience existed
	m_iPillageExperience = 0;
	if (uiFlag > 17)
	{
		stream->Read(&m_iPillageExperience);
	}

	// uiFlag < 19: cache written before BuildingCombatPercents existed
	m_aiBuildingCombatBuildingClass.clear();
	m_aiBuildingCombatSpecialBuilding.clear();
	m_aiBuildingCombatPercent.clear();
	m_aiBuildingCombatStateReligion.clear();
	m_iBuildingCombatMaxPercent = -1;
	if (uiFlag > 18)
	{
		int iNumBuildingCombat;
		int iBuildingCombat;
		int iBuildingCombatValue;

		stream->Read(&iNumBuildingCombat);
		for (iBuildingCombat = 0; iBuildingCombat < iNumBuildingCombat; iBuildingCombat++)
		{
			stream->Read(&iBuildingCombatValue);
			m_aiBuildingCombatBuildingClass.push_back(iBuildingCombatValue);
			stream->Read(&iBuildingCombatValue);
			m_aiBuildingCombatSpecialBuilding.push_back(iBuildingCombatValue);
			stream->Read(&iBuildingCombatValue);
			m_aiBuildingCombatPercent.push_back(iBuildingCombatValue);
			stream->Read(&iBuildingCombatValue);
			m_aiBuildingCombatStateReligion.push_back(iBuildingCombatValue);
		}
		stream->Read(&m_iBuildingCombatMaxPercent);
	}

	// uiFlag < 20: cache written before Encirclement existed
	m_iEncirclementSidePercent = 0;
	m_iEncirclementRearPercent = 0;
	m_iEncirclementMaxUnitsPerPlot = -1;
	if (uiFlag > 19)
	{
		stream->Read(&m_iEncirclementSidePercent);
		stream->Read(&m_iEncirclementRearPercent);
		stream->Read(&m_iEncirclementMaxUnitsPerPlot);
	}

	// uiFlag < 21: cache written before iGoldenAgeAdvantageCombatPercent existed
	m_iGoldenAgeAdvantageCombatPercent = 0;
	if (uiFlag > 20)
	{
		stream->Read(&m_iGoldenAgeAdvantageCombatPercent);
	}

	// uiFlag < 22: cache written before AttackFromTerrains, AttackFromFeatures, BonusCombatPercents and the war weariness and
	// stronger enemy combat tags existed
	m_aiAttackFromTerrainPercent.clear();
	m_aiAttackFromFeaturePercent.clear();
	m_aiBonusCombatPercent.clear();
	m_iBonusCombatMaxPercent = 0;
	m_iWarWearinessCombatPercent = 0;
	m_iWarWearinessCombatMaxPercent = 0;
	m_iStrongerEnemyCombatPercent = 0;
	if (uiFlag > 21)
	{
		readPrereqOrTraits(stream, m_aiAttackFromTerrainPercent);
		readPrereqOrTraits(stream, m_aiAttackFromFeaturePercent);
		readPrereqOrTraits(stream, m_aiBonusCombatPercent);
		stream->Read(&m_iBonusCombatMaxPercent);
		stream->Read(&m_iWarWearinessCombatPercent);
		stream->Read(&m_iWarWearinessCombatMaxPercent);
		stream->Read(&m_iStrongerEnemyCombatPercent);
	}

	// uiFlag < 23: cache written before iCombatGoldPerStrength and bRiverAttack existed
	m_iCombatGoldPerStrength = 0;
	m_bRiverAttack = false;
	if (uiFlag > 22)
	{
		stream->Read(&m_iCombatGoldPerStrength);
		stream->Read(&m_bRiverAttack);
	}

	// uiFlag < 24: cache written before iFormerMasterCombatPercent existed
	m_iFormerMasterCombatPercent = 0;
	if (uiFlag > 23)
	{
		stream->Read(&m_iFormerMasterCombatPercent);
	}

	// uiFlag < 25: cache written before bForcedLabor existed
	m_bForcedLabor = false;
	if (uiFlag > 24)
	{
		stream->Read(&m_bForcedLabor);
	}

	// uiFlag < 26: cache written before ConditionalCombat/iRevenge and iDefense existed
	m_iRevengeCombatPercent = 0;
	m_iDefenseCombatPercent = 0;
	if (uiFlag > 25)
	{
		stream->Read(&m_iRevengeCombatPercent);
		stream->Read(&m_iDefenseCombatPercent);
	}

	// uiFlag < 27: cache written before ConditionalCombat/AttitudeCombatPercents existed
	m_aiAttitudeCombatPercent.clear();
	m_iAttitudeCombatMaxPercent = -1;
	if (uiFlag > 26)
	{
		readPrereqOrTraits(stream, m_aiAttitudeCombatPercent);
		stream->Read(&m_iAttitudeCombatMaxPercent);
	}

	// uiFlag < 28: cache written before ConditionalCombat/iAnarchy and iGoldenAge existed
	m_iAnarchyCombatPercent = 0;
	m_iGoldenAgeCombatPercent = 0;
	if (uiFlag > 27)
	{
		stream->Read(&m_iAnarchyCombatPercent);
		stream->Read(&m_iGoldenAgeCombatPercent);
	}

	// uiFlag < 29: cache written before ConditionalCombat/iConqueredCityAttack existed
	m_iConqueredCityAttack = 0;
	if (uiFlag > 28)
	{
		stream->Read(&m_iConqueredCityAttack);
	}

	// uiFlag < 30: cache written before Construction existed. The types are strings: readConstructionBuilds() finds them
	m_aszConstructionBuildTypes.clear();
	m_iConstructionWorkRate = 0;
	if (uiFlag > 29)
	{
		CvString szBuild;
		int iNumBuilds = 0;
		int iBuild;

		stream->Read(&m_iConstructionWorkRate);
		stream->Read(&iNumBuilds);
		for (iBuild = 0; iBuild < iNumBuilds; iBuild++)
		{
			stream->ReadString(szBuild);
			m_aszConstructionBuildTypes.push_back(szBuild);
		}
	}

	// uiFlag < 31: cache written before ConditionalCombat/TechGap existed
	m_iTechGapPerTech = 0;
	m_iTechGapPerTechCost = 0;
	m_iTechGapMaxPercent = 0;
	if (uiFlag > 30)
	{
		stream->Read(&m_iTechGapPerTech);
		stream->Read(&m_iTechGapPerTechCost);
		stream->Read(&m_iTechGapMaxPercent);
	}

	// uiFlag < 32: cache written before Shipwreck existed
	m_iShipwreckRange = 0;
	m_iShipwreckHealthPercent = 0;
	m_aiShipwreckDeadlyTerrains.clear();
	if (uiFlag > 31)
	{
		stream->Read(&m_iShipwreckRange);
		stream->Read(&m_iShipwreckHealthPercent);
		readPrereqOrTraits(stream, m_aiShipwreckDeadlyTerrains);
	}

	// uiFlag < 33: cache written before CvUnitEvents existed
	if (uiFlag > 32)
	{
		m_kEvents.read(stream, getActionVersion(uiFlag, 37, 39, 41, 46, 47, 48));
	}

	// uiFlag < 34: cache written before iCombatPercentForeignTerritory existed
	m_iCombatPercentForeignTerritory = 0;
	if (uiFlag > 33)
	{
		stream->Read(&m_iCombatPercentForeignTerritory);
	}

	// uiFlag < 35: cache written before CostCommercePercents, iExperiencePercent, iStealCount and bUpgradeToLoser existed
	for (int iCommerce = 0; iCommerce < NUM_COMMERCE_TYPES; iCommerce++)
	{
		m_aiCombatCostCommercePercent[iCommerce] = 0;
	}
	m_iCombatExperiencePercent = 0;
	m_iCombatPromotionStealCount = 0;
	m_bUpgradeToLoser = false;
	if (uiFlag > 34)
	{
		stream->Read(NUM_COMMERCE_TYPES, m_aiCombatCostCommercePercent);
		stream->Read(&m_iCombatExperiencePercent);
		stream->Read(&m_iCombatPromotionStealCount);
		stream->Read(&m_bUpgradeToLoser);
	}

	// uiFlag < 36: cache written before iAIWeight existed
	m_iAIWeight = 0;
	if (uiFlag > 35)
	{
		stream->Read(&m_iAIWeight);
	}

	// uiFlag < 38: cache written before iFlatlandCombatPercent existed
	m_iFlatlandCombatPercent = 0;
	if (uiFlag > 37)
	{
		stream->Read(&m_iFlatlandCombatPercent);
	}

	// uiFlag < 39: cache written before iBarbarianCombatPercent, iBarbarianCapturePercent and CapturePrereqTech existed
	m_iBarbarianCombatPercent = 0;
	m_iBarbarianCapturePercent = 0;
	m_iCapturePrereqTech = NO_TECH;
	if (uiFlag > 38)
	{
		stream->Read(&m_iBarbarianCombatPercent);
		stream->Read(&m_iBarbarianCapturePercent);
		stream->Read(&m_iCapturePrereqTech);
	}

	// uiFlag < 40: cache written before iFlatlandWithdrawal existed
	m_iFlatlandWithdrawal = 0;
	if (uiFlag > 39)
	{
		stream->Read(&m_iFlatlandWithdrawal);
	}

	// uiFlag < 42: cache written before iCoastal and bAIControl existed
	m_iCoastalCombatPercent = 0;
	m_bAIControl = false;
	if (uiFlag > 41)
	{
		stream->Read(&m_iCoastalCombatPercent);
		stream->Read(&m_bAIControl);
	}

	// uiFlag < 43: cache written before ConditionalCombat/iJustWar existed
	m_iJustWarCombatPercent = 0;
	if (uiFlag > 42)
	{
		stream->Read(&m_iJustWarCombatPercent);
	}

	// uiFlag < 44: cache written before ConditionalCombat/Facing existed
	m_iFacingFrontPercent = 0;
	m_iFacingSidePercent = 0;
	m_iFacingRearPercent = 0;
	if (uiFlag > 43)
	{
		stream->Read(&m_iFacingFrontPercent);
		stream->Read(&m_iFacingSidePercent);
		stream->Read(&m_iFacingRearPercent);
	}

	// uiFlag < 45: cache written before BarbarianExperience existed
	m_bBarbarianNoXPCap = false;
	m_bBarbarianGreatGeneral = false;
	if (uiFlag > 44)
	{
		stream->Read(&m_bBarbarianNoXPCap);
		stream->Read(&m_bBarbarianGreatGeneral);
	}

	// uiFlag < 49: cache written before FreeXP/iTurns and Presences existed
	m_iFreeXPTurns = 1;
	m_aPresences.clear();
	if (uiFlag > 48)
	{
		stream->Read(&m_iFreeXPTurns);
		readPresences(stream);
	}

	// uiFlag < 50: cache written before ConditionalCombat/CivicCombatPercents existed. The types are strings: readCivicCombatTypes() finds them
	m_aszCivicCombatCivics.clear();
	m_aiCivicCombatPercent.clear();
	m_aiCivicCombatNotOwnCivic.clear();
	if (uiFlag > 49)
	{
		CvString szCivic;
		int iCivicCombat;

		readPrereqOrTraits(stream, m_aiCivicCombatPercent);
		readPrereqOrTraits(stream, m_aiCivicCombatNotOwnCivic);
		for (iCivicCombat = 0; iCivicCombat < (int)m_aiCivicCombatPercent.size(); iCivicCombat++)
		{
			stream->ReadString(szCivic);
			m_aszCivicCombatCivics.push_back(szCivic);
		}
	}
}

void CvPromotionInfo::writeTraitWorkshop(FDataStreamBase* stream)
{
	uint uiFlag=50;	// 50: ConditionalCombat/CivicCombatPercents, 49: FreeXP/iTurns and Presences, 48: Description, Bonuses, iMinPlots, iMinReligions and PrereqAndTraits in the Actions, 47: iCombatLevel in the Actions, 46: bDefensivePact in the Actions, 45: BarbarianExperience, 44: ConditionalCombat/Facing, 43:ConditionalCombat/iJustWar, 42: ConditionalCombat/iCoastal and bAIControl, 41: LeaderType and iMaxPopulation in the Actions, 40: iFlatlandWithdrawal, 39: iBarbarianCombatPercent, iBarbarianCapturePercent and CapturePrereqTech, bOutmatched and bInvaded in the Actions, 38: iFlatlandCombatPercent, 37: iAIValue of the Actions, 36: iAIWeight, 35: CostCommercePercents, iExperiencePercent, iStealCount, bUpgradeToLoser, 34: iCombatPercentForeignTerritory, 33: CvUnitEvents (the Python hooks and the Actions), 32: Shipwreck, 31: ConditionalCombat/TechGap, 30: Construction, 29: iConqueredCityAttack, 12: BonusAffinities, 13: iCombatPercentOverseas, 14: iOtherReligionCombatPercent, iStateReligionCityAttack, 15: bRivalTerritory, 16: Python hooks, 17: bRiverNavigation, bFreeEmbark, bPillageNoMoveCost, iPillageHealPercent, 18: iPillageExperience, 19: BuildingCombatPercents, iBuildingCombatMaxPercent, 20: Encirclement, 21: iGoldenAgeAdvantageCombatPercent, 22: AttackFromTerrains, AttackFromFeatures, BonusCombatPercents, iBonusCombatMaxPercent, iWarWearinessCombatPercent, iWarWearinessCombatMaxPercent, iStrongerEnemyCombatPercent, 23: iCombatGoldPerStrength, bRiverAttack, 24: iFormerMasterCombatPercent, 25: bForcedLabor, 26: iRevengeCombatPercent, iDefenseCombatPercent, 27: AttitudeCombatPercents, 28: iAnarchyCombatPercent, iGoldenAgeCombatPercent (added by Trait Workshop)
	stream->Write(uiFlag);		// flag of the block

	stream->Write(m_iExpireChance);
	stream->Write(m_bRemovedByCombat);
	stream->Write(m_iPromotionVictory);
	stream->Write(m_iPromotionVictoryChance);

	stream->Write(m_bRemovedWhenHealed);
	stream->Write(m_iPromotionCombatApply);
	stream->Write(m_iPromotionCombatApplyChance);
	stream->Write(m_iFreeXPPerTurn);
	stream->Write(m_iFreeXPCap);

	stream->Write(m_iGoldFromCombat);
	stream->Write(m_iCombatCapturePercent);

	stream->Write(m_iCombatHealPercent);
	stream->Write(m_iEnslavementChance);
	stream->Write(m_iEnslavedUnitClass);
	stream->Write((int)m_aiEnslavementUnitClassType.size());
	for (int i = 0; i < (int)m_aiEnslavementUnitClassType.size(); i++)
	{
		stream->Write(m_aiEnslavementUnitClassType[i]);
		stream->Write(m_aiEnslavementUnitClassEnslaved[i]);
	}
	stream->Write(m_iCombatGoldStealPercent);
	stream->Write(m_iCombatGoldStealMax);
	stream->Write(m_iCombatPromotionStealChance);
	stream->Write(m_iCombatPercentInBorders);

	int iPassage;
	stream->Write(getNumImpassablePlotPassages());
	for (iPassage = 0; iPassage < getNumImpassablePlotPassages(); iPassage++)
	{
		stream->Write(m_aiImpassablePlotPassageTerrain[iPassage]);
		stream->Write(m_aiImpassablePlotPassageFeature[iPassage]);
		stream->Write(m_aiImpassablePlotPassageDamage[iPassage]);
		stream->Write(m_aiImpassablePlotPassageMoveCost[iPassage]);
		stream->Write(m_aiImpassablePlotPassageRemoveFeature[iPassage]);
	}

	stream->Write(m_iRiverCrossingDamagePercent);
	stream->Write(m_bNoDamagePenalty);
	stream->Write(m_bChooseGoody);

	int iSpread;
	stream->Write(getNumFeatureSpreads());
	for (iSpread = 0; iSpread < getNumFeatureSpreads(); iSpread++)
	{
		stream->Write(m_aiFeatureSpreadFeature[iSpread]);
		stream->Write(m_aiFeatureSpreadChance[iSpread]);
		stream->Write(m_aiFeatureSpreadRange[iSpread]);
		stream->Write(m_aiFeatureSpreadNotOwnPlot[iSpread]);
		stream->Write(m_aiFeatureSpreadForce[iSpread]);
	}

	stream->Write(m_bHiddenNationality);
	writePrereqOrTraits(stream, m_aiBonusAffinity);
	stream->Write(m_iCombatPercentOverseas);
	stream->Write(m_iOtherReligionCombatPercent);
	stream->Write(m_iStateReligionCityAttack);
	stream->Write(m_bRivalTerritory);
	stream->Write(m_bRiverNavigation);
	stream->Write(m_bFreeEmbark);
	stream->Write(m_bPillageNoMoveCost);
	stream->Write(m_iPillageHealPercent);
	stream->Write(m_iPillageExperience);

	stream->Write(getNumBuildingCombatPercents());
	for (int iBuildingCombat = 0; iBuildingCombat < getNumBuildingCombatPercents(); iBuildingCombat++)
	{
		stream->Write(m_aiBuildingCombatBuildingClass[iBuildingCombat]);
		stream->Write(m_aiBuildingCombatSpecialBuilding[iBuildingCombat]);
		stream->Write(m_aiBuildingCombatPercent[iBuildingCombat]);
		stream->Write(m_aiBuildingCombatStateReligion[iBuildingCombat]);
	}
	stream->Write(m_iBuildingCombatMaxPercent);
	stream->Write(m_iEncirclementSidePercent);
	stream->Write(m_iEncirclementRearPercent);
	stream->Write(m_iEncirclementMaxUnitsPerPlot);
	stream->Write(m_iGoldenAgeAdvantageCombatPercent);
	writePrereqOrTraits(stream, m_aiAttackFromTerrainPercent);
	writePrereqOrTraits(stream, m_aiAttackFromFeaturePercent);
	writePrereqOrTraits(stream, m_aiBonusCombatPercent);
	stream->Write(m_iBonusCombatMaxPercent);
	stream->Write(m_iWarWearinessCombatPercent);
	stream->Write(m_iWarWearinessCombatMaxPercent);
	stream->Write(m_iStrongerEnemyCombatPercent);
	stream->Write(m_iCombatGoldPerStrength);
	stream->Write(m_bRiverAttack);
	stream->Write(m_iFormerMasterCombatPercent);
	stream->Write(m_bForcedLabor);
	stream->Write(m_iRevengeCombatPercent);
	stream->Write(m_iDefenseCombatPercent);
	writePrereqOrTraits(stream, m_aiAttitudeCombatPercent);
	stream->Write(m_iAttitudeCombatMaxPercent);
	stream->Write(m_iAnarchyCombatPercent);
	stream->Write(m_iGoldenAgeCombatPercent);
	stream->Write(m_iConqueredCityAttack);
	stream->Write(m_iConstructionWorkRate);
	stream->Write((int)m_aszConstructionBuildTypes.size());
	for (int iConstruction = 0; iConstruction < (int)m_aszConstructionBuildTypes.size(); iConstruction++)
	{
		stream->WriteString(m_aszConstructionBuildTypes[iConstruction]);
	}
	stream->Write(m_iTechGapPerTech);
	stream->Write(m_iTechGapPerTechCost);
	stream->Write(m_iTechGapMaxPercent);

	stream->Write(m_iShipwreckRange);
	stream->Write(m_iShipwreckHealthPercent);
	writePrereqOrTraits(stream, m_aiShipwreckDeadlyTerrains);

	m_kEvents.write(stream);
	stream->Write(m_iCombatPercentForeignTerritory);
	stream->Write(NUM_COMMERCE_TYPES, m_aiCombatCostCommercePercent);
	stream->Write(m_iCombatExperiencePercent);
	stream->Write(m_iCombatPromotionStealCount);
	stream->Write(m_bUpgradeToLoser);
	stream->Write(m_iAIWeight);
	stream->Write(m_iFlatlandCombatPercent);
	stream->Write(m_iBarbarianCombatPercent);
	stream->Write(m_iBarbarianCapturePercent);
	stream->Write(m_iCapturePrereqTech);
	stream->Write(m_iFlatlandWithdrawal);
	stream->Write(m_iCoastalCombatPercent);
	stream->Write(m_bAIControl);
	stream->Write(m_iJustWarCombatPercent);
	stream->Write(m_iFacingFrontPercent);
	stream->Write(m_iFacingSidePercent);
	stream->Write(m_iFacingRearPercent);
	stream->Write(m_bBarbarianNoXPCap);
	stream->Write(m_bBarbarianGreatGeneral);
	stream->Write(m_iFreeXPTurns);
	writePresences(stream);
	writePrereqOrTraits(stream, m_aiCivicCombatPercent);
	writePrereqOrTraits(stream, m_aiCivicCombatNotOwnCivic);
	for (int iCivicCombat = 0; iCivicCombat < (int)m_aszCivicCombatCivics.size(); iCivicCombat++)
	{
		stream->WriteString(m_aszCivicCombatCivics[iCivicCombat]);
	}
}

// --- CvUnitInfo

void CvUnitInfo::initTraitWorkshop()
{
	m_iPrereqPopulation = 0;
	m_iStationedAttitudeChange = 0;
	m_iUpgradeDiscount = 0;
	m_iGreatWorkOccupationTurns = 0;
	m_iCostGrowthPercent = 0;
	m_iPrereqCultureLevel = NO_CULTURELEVEL;
	m_bAttackOnlyInOwnBorders = false;
	m_bNoGrantedExperience = false;
}

void CvUnitInfo::readTraitWorkshop(CvXMLLoadUtility* pXML)
{
	CvString szTextVal;

	// Python hooks and Actions (added by Trait Workshop)
	m_kEvents.read(pXML);
	pXML->GetChildXmlValByName(&m_iStationedAttitudeChange, "iStationedAttitudeChange");
	pXML->GetChildXmlValByName(&m_iUpgradeDiscount, "iUpgradeDiscount");
	pXML->GetChildXmlValByName(&m_iGreatWorkOccupationTurns, "iGreatWorkOccupationTurns");
	pXML->GetChildXmlValByName(&m_iCostGrowthPercent, "iCostGrowthPercent");
	readTypeList(pXML, "CostGrowthUnitClasses", m_aiCostGrowthUnitClasses);

	// ReplacedBuild and UnitsFromBuild of the builds (added by Trait Workshop): a unit that can do that build can also do this one.
	// A build can only name an earlier one, so going up also follows chains.
	{
		int iBuild;

		for (iBuild = 0; iBuild < GC.getNumBuildInfos(); iBuild++)
		{
			CvBuildInfo& kBuild = GC.getBuildInfo((BuildTypes)iBuild);

			if ((kBuild.getReplacedBuild() != NO_BUILD && m_pbBuilds[kBuild.getReplacedBuild()]) || (kBuild.getUnitsFromBuild() != NO_BUILD && m_pbBuilds[kBuild.getUnitsFromBuild()]))
			{
				m_pbBuilds[iBuild] = true;
			}
		}
	}

	readPrereqOrTraits(pXML, m_aiPrereqOrTraits);

	// CityPrereqs (added by Trait Workshop; the same node as the buildings). The terrains, features, bonuses, improvements and
	// culture levels are loaded before the units
	m_iPrereqCultureLevel = NO_CULTURELEVEL;
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "CityPrereqs"))
	{
		pXML->GetChildXmlValByName(&m_iPrereqPopulation, "iPopulation");
		pXML->GetChildXmlValByName(szTextVal, "CultureLevel");
		m_iPrereqCultureLevel = pXML->FindInInfoClass(szTextVal);
		readTypeList(pXML, "OrTerrains", m_aiPrereqOrTerrains);
		readTypeList(pXML, "OrFeatures", m_aiPrereqOrFeatures);
		readTypeList(pXML, "RawVicinityBonuses", m_aiPrereqRawVicinityBonuses);
		readTypeList(pXML, "VicinityBonuses", m_aiPrereqVicinityBonuses);
		readTypeList(pXML, "OrImprovements", m_aiPrereqOrImprovements);
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	// BonusAffinities (added by Trait Workshop): the bonuses are loaded before the units
	readTypeValueList(pXML, "BonusAffinities", "BonusAffinity", "BonusType", "iAffinity", GC.getNumBonusInfos(), m_aiBonusAffinity);

	// The eras and the improvements are loaded before the units
	readTypeValueList(pXML, "EraCombats", "EraCombat", "EraType", "iCombat", GC.getNumEraInfos(), m_aiEraCombats);
	pXML->GetChildXmlValByName(&m_bAttackOnlyInOwnBorders, "bAttackOnlyInOwnBorders");
	readTypeList(pXML, "RefugeImprovements", m_aiRefugeImprovements);
	pXML->GetChildXmlValByName(&m_bNoGrantedExperience, "bNoGrantedExperience");
}

void CvUnitInfo::readTraitWorkshop(FDataStreamBase* stream, uint uiClassFlag)
{
	uint uiFlag = uiClassFlag;	// a cache of BtS or of Trait Workshop before 3.0: the flag of the class
	if (uiClassFlag >= SAVE_FLAG_TRAIT_WORKSHOP_BLOCK)
	{
		stream->Read(&uiFlag);		// flag of the block
	}

	// uiFlag 0: cache written before PrereqOrTraits existed
	if (uiFlag > 0)
	{
		readPrereqOrTraits(stream, m_aiPrereqOrTraits);
	}
	else
	{
		m_aiPrereqOrTraits.clear();
	}

	// uiFlag < 2: cache written before the city prerequisites existed
	m_iPrereqPopulation = 0;
	m_iPrereqCultureLevel = NO_CULTURELEVEL;
	m_aiPrereqOrTerrains.clear();
	m_aiPrereqOrFeatures.clear();
	m_aiPrereqRawVicinityBonuses.clear();
	m_aiPrereqVicinityBonuses.clear();
	m_aiPrereqOrImprovements.clear();
	if (uiFlag > 1)
	{
		stream->Read(&m_iPrereqPopulation);
		stream->Read(&m_iPrereqCultureLevel);
		readPrereqOrTraits(stream, m_aiPrereqOrTerrains);
		readPrereqOrTraits(stream, m_aiPrereqOrFeatures);
		readPrereqOrTraits(stream, m_aiPrereqRawVicinityBonuses);
		readPrereqOrTraits(stream, m_aiPrereqVicinityBonuses);
		readPrereqOrTraits(stream, m_aiPrereqOrImprovements);
	}

	// uiFlag < 3: cache written before BonusAffinities existed
	m_aiBonusAffinity.clear();
	if (uiFlag > 2)
	{
		readPrereqOrTraits(stream, m_aiBonusAffinity);
	}

	// uiFlag < 4: cache written before the Python hooks existed (added by Trait Workshop). From 9 on they are in CvUnitEvents, at the end
	if (uiFlag > 3 && uiFlag < 9)
	{
		CvString szExpression;

		stream->ReadString(szExpression);
		m_kEvents.setPython(UNIT_EVENT_CREATED, szExpression);
		stream->ReadString(szExpression);
		m_kEvents.setPython(UNIT_EVENT_DEATH, szExpression);
	}

	// uiFlag < 5: cache written before iStationedAttitudeChange existed (added by Trait Workshop)
	m_iStationedAttitudeChange = 0;
	if (uiFlag > 4)
	{
		stream->Read(&m_iStationedAttitudeChange);
	}

	// uiFlag < 6: cache written before iUpgradeDiscount existed (added by Trait Workshop)
	m_iUpgradeDiscount = 0;
	if (uiFlag > 5)
	{
		stream->Read(&m_iUpgradeDiscount);
	}

	// uiFlag < 7: cache written before iGreatWorkOccupationTurns existed (added by Trait Workshop)
	m_iGreatWorkOccupationTurns = 0;
	if (uiFlag > 6)
	{
		stream->Read(&m_iGreatWorkOccupationTurns);
	}

	// uiFlag < 8: cache written before iCostGrowthPercent existed (added by Trait Workshop)
	m_iCostGrowthPercent = 0;
	m_aiCostGrowthUnitClasses.clear();
	if (uiFlag > 7)
	{
		stream->Read(&m_iCostGrowthPercent);
		readPrereqOrTraits(stream, m_aiCostGrowthUnitClasses);
	}

	// uiFlag < 9: cache written before CvUnitEvents existed (added by Trait Workshop)
	if (uiFlag > 8)
	{
		m_kEvents.read(stream, getActionVersion(uiFlag, 10, 11, 12, 14, 15, 16));
	}

	// EraCombats, bAttackOnlyInOwnBorders and RefugeImprovements (added by Trait Workshop)
	if (uiFlag > 12)
	{
		readPrereqOrTraits(stream, m_aiEraCombats);
		stream->Read(&m_bAttackOnlyInOwnBorders);
		readPrereqOrTraits(stream, m_aiRefugeImprovements);
	}

	// uiFlag < 17: cache written before bNoGrantedExperience existed (added by Trait Workshop)
	m_bNoGrantedExperience = false;
	if (uiFlag > 16)
	{
		stream->Read(&m_bNoGrantedExperience);
	}
}

void CvUnitInfo::writeTraitWorkshop(FDataStreamBase* stream)
{
	uint uiFlag=17;	// 17: bNoGrantedExperience, 16: Description, Bonuses, iMinPlots, iMinReligions and PrereqAndTraits in the Actions, 15: iCombatLevel in the Actions, 14: bDefensivePact in the Actions, 13: EraCombats, bAttackOnlyInOwnBorders and RefugeImprovements, 12: LeaderType and iMaxPopulation in the Actions, 11: bOutmatched and bInvaded in the Actions, 10: iAIValue of the Actions, 9: CvUnitEvents (the Python hooks and the Actions), 8: iCostGrowthPercent and CostGrowthUnitClasses, 1: PrereqOrTraits, 2: city prerequisites, 3: BonusAffinities, 4: Python hooks, 5: iStationedAttitudeChange, 6: iUpgradeDiscount, 7: iGreatWorkOccupationTurns (added by Trait Workshop)
	stream->Write(uiFlag);		// flag of the block

	writePrereqOrTraits(stream, m_aiPrereqOrTraits);
	stream->Write(m_iPrereqPopulation);
	stream->Write(m_iPrereqCultureLevel);
	writePrereqOrTraits(stream, m_aiPrereqOrTerrains);
	writePrereqOrTraits(stream, m_aiPrereqOrFeatures);
	writePrereqOrTraits(stream, m_aiPrereqRawVicinityBonuses);
	writePrereqOrTraits(stream, m_aiPrereqVicinityBonuses);
	writePrereqOrTraits(stream, m_aiPrereqOrImprovements);
	writePrereqOrTraits(stream, m_aiBonusAffinity);
	stream->Write(m_iStationedAttitudeChange);
	stream->Write(m_iUpgradeDiscount);
	stream->Write(m_iGreatWorkOccupationTurns);
	stream->Write(m_iCostGrowthPercent);
	writePrereqOrTraits(stream, m_aiCostGrowthUnitClasses);
	m_kEvents.write(stream);
	writePrereqOrTraits(stream, m_aiEraCombats);
	stream->Write(m_bAttackOnlyInOwnBorders);
	writePrereqOrTraits(stream, m_aiRefugeImprovements);
	stream->Write(m_bNoGrantedExperience);
}

// --- CvCivicInfo

void CvCivicInfo::initTraitWorkshop()
{
	m_iReplacedCivic = NO_CIVIC;
	m_bNoForcedCivics = false;
	m_bClosedBorders = false;
	m_bHiddenTerritory = false;
	m_piAngryYieldChange = NULL;
	m_piAngryCommerceChange = NULL;
	m_piUnhealthyYieldChange = NULL;
	m_piUnhealthyCommerceChange = NULL;

	m_piUnitCombatFreeExperience = NULL;
	m_piUnitCombatProductionModifier = NULL;
	m_piUnitCombatUpgradeDiscount = NULL;
	m_pabUpgradeAnywhereUnitCombat = NULL;
	m_pabUpgradeAnywhereExcludeEnemy = NULL;
}

void CvCivicInfo::uninitTraitWorkshop()
{
	SAFE_DELETE_ARRAY(m_piAngryYieldChange);
	SAFE_DELETE_ARRAY(m_piAngryCommerceChange);
	SAFE_DELETE_ARRAY(m_piUnhealthyYieldChange);
	SAFE_DELETE_ARRAY(m_piUnhealthyCommerceChange);

	SAFE_DELETE_ARRAY(m_piUnitCombatFreeExperience);
	SAFE_DELETE_ARRAY(m_piUnitCombatProductionModifier);
	SAFE_DELETE_ARRAY(m_piUnitCombatUpgradeDiscount);
	SAFE_DELETE_ARRAY(m_pabUpgradeAnywhereUnitCombat);
	SAFE_DELETE_ARRAY(m_pabUpgradeAnywhereExcludeEnemy);
}

void CvCivicInfo::readTraitWorkshop(CvXMLLoadUtility* pXML)
{
	CvString szTextVal;

	// Python hooks and Actions (added by Trait Workshop)
	m_kEvents.read(pXML, ACTION_OWNER_CIVIC);
	pXML->GetChildXmlValByName(&m_bNoForcedCivics, "bNoForcedCivics");
	pXML->GetChildXmlValByName(&m_bClosedBorders, "bClosedBorders");
	pXML->GetChildXmlValByName(&m_bHiddenTerritory, "bHiddenTerritory");
	m_kFoodProduction.read(pXML);	// FoodProduction (added by Trait Workshop)

	pXML->SetVariableListTagPair(&m_piUnitCombatFreeExperience, "UnitCombatFreeExperiences", sizeof(GC.getUnitCombatInfo((UnitCombatTypes)0)), GC.getNumUnitCombatInfos());
	pXML->SetVariableListTagPair(&m_piUnitCombatProductionModifier, "UnitCombatProductionModifiers", sizeof(GC.getUnitCombatInfo((UnitCombatTypes)0)), GC.getNumUnitCombatInfos());
	pXML->SetVariableListTagPair(&m_piUnitCombatUpgradeDiscount, "UnitCombatUpgradeDiscounts", sizeof(GC.getUnitCombatInfo((UnitCombatTypes)0)), GC.getNumUnitCombatInfos());
	readUpgradeAnywhereUnitCombats(pXML, &m_pabUpgradeAnywhereUnitCombat, &m_pabUpgradeAnywhereExcludeEnemy);
	readPrereqOrTraits(pXML, m_aiPrereqOrTraits);
	readTypeList(pXML, "DisableTraits", m_aiDisableTraits);
	readTypeList(pXML,"FreeTraits", m_aiFreeTraits);

	readYieldChanges(pXML, "AngryYieldChanges", &m_piAngryYieldChange);
	readCommerceChanges(pXML, "AngryCommerceChanges", &m_piAngryCommerceChange);
	readYieldChanges(pXML, "UnhealthyYieldChanges", &m_piUnhealthyYieldChange);
	readCommerceChanges(pXML, "UnhealthyCommerceChanges", &m_piUnhealthyCommerceChange);
	// ReplacedCivic (added by Trait Workshop): an earlier civic of the same civic option
	pXML->GetChildXmlValByName(szTextVal, "ReplacedCivic");
	m_iReplacedCivic = pXML->FindInInfoClass(szTextVal);
	if (m_iReplacedCivic != NO_CIVIC && GC.getCivicInfo((CivicTypes)m_iReplacedCivic).getCivicOptionType() != getCivicOptionType())
	{
		char szMessage[1024];
		sprintf(szMessage, "ReplacedCivic of %s in CIV4CivicInfos.xml is of another civic option", getType());
		gDLL->MessageBox(szMessage, "XML Error");
		m_iReplacedCivic = NO_CIVIC;
	}
}

void CvCivicInfo::readTraitWorkshop(FDataStreamBase* stream, uint uiClassFlag)
{
	int i;

	uint uiFlag = uiClassFlag;	// a cache of BtS or of Trait Workshop before 3.0: the flag of the class
	if (uiClassFlag >= SAVE_FLAG_TRAIT_WORKSHOP_BLOCK)
	{
		stream->Read(&uiFlag);		// flag of the block
	}

	// uiFlag 0: cache written before UnitCombatFreeExperiences / UnitCombatProductionModifiers existed
	SAFE_DELETE_ARRAY(m_piUnitCombatFreeExperience);
	m_piUnitCombatFreeExperience = new int[GC.getNumUnitCombatInfos()];
	SAFE_DELETE_ARRAY(m_piUnitCombatProductionModifier);
	m_piUnitCombatProductionModifier = new int[GC.getNumUnitCombatInfos()];
	if (uiFlag > 0)
	{
		stream->Read(GC.getNumUnitCombatInfos(), m_piUnitCombatFreeExperience);
		stream->Read(GC.getNumUnitCombatInfos(), m_piUnitCombatProductionModifier);
	}
	else
	{
		for (i = 0; i < GC.getNumUnitCombatInfos(); i++)
		{
			m_piUnitCombatFreeExperience[i] = 0;
			m_piUnitCombatProductionModifier[i] = 0;
		}
	}

	// uiFlag < 2: cache written before UnitCombatUpgradeDiscounts existed
	SAFE_DELETE_ARRAY(m_piUnitCombatUpgradeDiscount);
	m_piUnitCombatUpgradeDiscount = new int[GC.getNumUnitCombatInfos()];
	if (uiFlag > 1)
	{
		stream->Read(GC.getNumUnitCombatInfos(), m_piUnitCombatUpgradeDiscount);
	}
	else
	{
		for (i = 0; i < GC.getNumUnitCombatInfos(); i++)
		{
			m_piUnitCombatUpgradeDiscount[i] = 0;
		}
	}

	// uiFlag < 3: cache written before UpgradeAnywhereUnitCombats existed
	SAFE_DELETE_ARRAY(m_pabUpgradeAnywhereUnitCombat);
	m_pabUpgradeAnywhereUnitCombat = new bool[GC.getNumUnitCombatInfos()];
	SAFE_DELETE_ARRAY(m_pabUpgradeAnywhereExcludeEnemy);
	m_pabUpgradeAnywhereExcludeEnemy = new bool[GC.getNumUnitCombatInfos()];
	if (uiFlag > 2)
	{
		stream->Read(GC.getNumUnitCombatInfos(), m_pabUpgradeAnywhereUnitCombat);
		stream->Read(GC.getNumUnitCombatInfos(), m_pabUpgradeAnywhereExcludeEnemy);
	}
	else
	{
		for (i = 0; i < GC.getNumUnitCombatInfos(); i++)
		{
			m_pabUpgradeAnywhereUnitCombat[i] = false;
			m_pabUpgradeAnywhereExcludeEnemy[i] = false;
		}
	}

	// uiFlag < 4: cache written before PrereqOrTraits existed
	if (uiFlag > 3)
	{
		readPrereqOrTraits(stream, m_aiPrereqOrTraits);
	}
	else
	{
		m_aiPrereqOrTraits.clear();
	}

	// uiFlag < 5: cache written before FreeTraits existed
	if (uiFlag > 4)
	{
		readPrereqOrTraits(stream, m_aiFreeTraits);
	}
	else
	{
		m_aiFreeTraits.clear();
	}

	// uiFlag < 6: cache written before the changes per angry citizen and per unhealthiness existed
	readOptionalArray(stream, &m_piAngryYieldChange, NUM_YIELD_TYPES, uiFlag > 5);
	readOptionalArray(stream, &m_piAngryCommerceChange, NUM_COMMERCE_TYPES, uiFlag > 5);
	readOptionalArray(stream, &m_piUnhealthyYieldChange, NUM_YIELD_TYPES, uiFlag > 5);
	readOptionalArray(stream, &m_piUnhealthyCommerceChange, NUM_COMMERCE_TYPES, uiFlag > 5);

	// uiFlag < 7: cache written before ReplacedCivic existed
	m_iReplacedCivic = NO_CIVIC;
	if (uiFlag > 6)
	{
		stream->Read(&m_iReplacedCivic);
	}

	// uiFlag < 8: cache written before the Python hooks existed (added by Trait Workshop). From 12 on they are in CvInfoEvents, at the end
	if (uiFlag > 7 && uiFlag < 12)
	{
		CvString szExpression;

		stream->ReadString(szExpression);
		m_kEvents.setPython(ACTION_OWNER_CIVIC, CIVIC_EVENT_ADOPT, szExpression);
		stream->ReadString(szExpression);
		m_kEvents.setPython(ACTION_OWNER_CIVIC, CIVIC_EVENT_REVOKE, szExpression);
	}

	// uiFlag < 9: cache written before bNoForcedCivics existed (added by Trait Workshop)
	m_bNoForcedCivics = false;
	if (uiFlag > 8)
	{
		stream->Read(&m_bNoForcedCivics);
	}

	// uiFlag < 10: cache written before bClosedBorders and bHiddenTerritory existed (added by Trait Workshop)
	m_bClosedBorders = false;
	m_bHiddenTerritory = false;
	if (uiFlag > 9)
	{
		stream->Read(&m_bClosedBorders);
		stream->Read(&m_bHiddenTerritory);
	}

	// uiFlag < 11: cache written before DisableTraits existed (added by Trait Workshop)
	if (uiFlag > 10)
	{
		readPrereqOrTraits(stream, m_aiDisableTraits);
	}
	else
	{
		m_aiDisableTraits.clear();
	}

	// uiFlag < 12: cache written before CvInfoEvents existed (added by Trait Workshop)
	if (uiFlag > 11)
	{
		m_kEvents.read(stream, ACTION_OWNER_CIVIC, getActionVersion(uiFlag, 13, 15, 16, 17, 18, 19));
	}

	// uiFlag < 14: cache written before FoodProduction existed (added by Trait Workshop)
	m_kFoodProduction = FoodProductionItems();
	if (uiFlag > 13)
	{
		m_kFoodProduction.read(stream);
	}
}

void CvCivicInfo::writeTraitWorkshop(FDataStreamBase* stream)
{
	uint uiFlag=19;	// 19: Description, Bonuses, iMinPlots, iMinReligions and PrereqAndTraits in the Actions, 18: iCombatLevel in the Actions, 17: bDefensivePact in the Actions, 16: LeaderType and iMaxPopulation in the Actions, 15: bOutmatched and bInvaded in the Actions, 14: FoodProduction, 13: iAIValue of the Actions, 12: CvInfoEvents (the Python hooks and the Actions), 5: FreeTraits, 6: changes per angry citizen and per unhealthiness, 7: ReplacedCivic, 8: Python hooks, 9: bNoForcedCivics, 10: bClosedBorders and bHiddenTerritory, 11: DisableTraits (added by Trait Workshop)
	stream->Write(uiFlag);		// flag of the block

	stream->Write(GC.getNumUnitCombatInfos(), m_piUnitCombatFreeExperience);
	stream->Write(GC.getNumUnitCombatInfos(), m_piUnitCombatProductionModifier);
	stream->Write(GC.getNumUnitCombatInfos(), m_piUnitCombatUpgradeDiscount);
	stream->Write(GC.getNumUnitCombatInfos(), m_pabUpgradeAnywhereUnitCombat);
	stream->Write(GC.getNumUnitCombatInfos(), m_pabUpgradeAnywhereExcludeEnemy);
	writePrereqOrTraits(stream, m_aiPrereqOrTraits);
	writePrereqOrTraits(stream, m_aiFreeTraits);
	stream->Write(NUM_YIELD_TYPES, m_piAngryYieldChange);
	stream->Write(NUM_COMMERCE_TYPES, m_piAngryCommerceChange);
	stream->Write(NUM_YIELD_TYPES, m_piUnhealthyYieldChange);
	stream->Write(NUM_COMMERCE_TYPES, m_piUnhealthyCommerceChange);
	stream->Write(m_iReplacedCivic);
	stream->Write(m_bNoForcedCivics);
	stream->Write(m_bClosedBorders);
	stream->Write(m_bHiddenTerritory);
	writePrereqOrTraits(stream, m_aiDisableTraits);
	m_kEvents.write(stream);
	m_kFoodProduction.write(stream);
}

// --- CvBuildingInfo

void CvBuildingInfo::initTraitWorkshop()
{
	m_iPrereqPopulation = 0;
	m_iPrereqCultureLevel = NO_CULTURELEVEL;
	m_iHappinessPercentPerPopulation = 0;
	m_iHealthPercentPerPopulation = 0;
	m_iPlotRadius = 0;
	m_iPlotRadiusCultureLevel = NO_CULTURELEVEL;
	m_iNewCityCultureLevel = NO_CULTURELEVEL;
	m_iNewCityPopulation = 0;
	m_iOccupationTimeModifier = 0;
	m_iOccupationTimeModifierPerCity = 0;
	m_bNewCityStateReligion = false;

	m_iBaseFreeUnits = 0;	// added by Trait Workshop
	m_bPrereqMetAllCivs = false;

	m_piWorldWonderYieldChange = NULL;
	m_piWorldWonderCommerceChange = NULL;
	m_piGlobalWorldWonderYieldChange = NULL;
	m_piGlobalWorldWonderCommerceChange = NULL;

	m_piAngryYieldChange = NULL;
	m_piAngryCommerceChange = NULL;
	m_piUnhealthyYieldChange = NULL;
	m_piUnhealthyCommerceChange = NULL;

	m_pabUpgradeAnywhereUnitCombat = NULL;
	m_pabUpgradeAnywhereExcludeEnemy = NULL;
}

void CvBuildingInfo::uninitTraitWorkshop()
{
	SAFE_DELETE_ARRAY(m_piWorldWonderYieldChange);
	SAFE_DELETE_ARRAY(m_piWorldWonderCommerceChange);
	SAFE_DELETE_ARRAY(m_piGlobalWorldWonderYieldChange);
	SAFE_DELETE_ARRAY(m_piGlobalWorldWonderCommerceChange);

	SAFE_DELETE_ARRAY(m_piAngryYieldChange);
	SAFE_DELETE_ARRAY(m_piAngryCommerceChange);
	SAFE_DELETE_ARRAY(m_piUnhealthyYieldChange);
	SAFE_DELETE_ARRAY(m_piUnhealthyCommerceChange);

	SAFE_DELETE_ARRAY(m_pabUpgradeAnywhereUnitCombat);
	SAFE_DELETE_ARRAY(m_pabUpgradeAnywhereExcludeEnemy);
}

void CvBuildingInfo::readTraitWorkshop(CvXMLLoadUtility* pXML)
{
	CvString szTextVal;

	// Python hooks and Actions (added by Trait Workshop)
	m_kEvents.read(pXML, ACTION_OWNER_BUILDING);

	readPrereqOrTraits(pXML, m_aiPrereqOrTraits);
	readTypeList(pXML,"FreeTraits", m_aiFreeTraits);
	readSettledSpecialists(pXML, "PrereqAndSettledSpecialists", "PrereqAndSettledSpecialist", m_aiPrereqAndSettledSpecialistType, m_aiPrereqAndSettledSpecialistNum);
	readSettledSpecialists(pXML, "PrereqOrSettledSpecialists", "PrereqOrSettledSpecialist", m_aiPrereqOrSettledSpecialistType, m_aiPrereqOrSettledSpecialistNum);
	readTypeList(pXML, "PrereqOrBuildingClasses", m_aiPrereqOrBuildingClasses);
	readTypeList(pXML, "PrereqNotInCityBuildingClasses", m_aiPrereqNotInCityBuildingClasses);
	// CityPrereqs (the same node as the units)
	m_iPrereqCultureLevel = NO_CULTURELEVEL;
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "CityPrereqs"))
	{
		pXML->GetChildXmlValByName(&m_iPrereqPopulation, "iPopulation");
		pXML->GetChildXmlValByName(szTextVal, "CultureLevel");
		m_iPrereqCultureLevel = pXML->FindInInfoClass(szTextVal);
		readTypeList(pXML, "OrTerrains", m_aiPrereqOrTerrains);
		readTypeList(pXML, "OrFeatures", m_aiPrereqOrFeatures);
		readTypeList(pXML, "OrImprovements", m_aiPrereqOrImprovements);
		readTypeList(pXML, "RawVicinityBonuses", m_aiPrereqRawVicinityBonuses);
		readTypeList(pXML, "VicinityBonuses", m_aiPrereqVicinityBonuses);
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	// Civics are loaded after buildings: readPass3() finds the types
	readTypeList(pXML, "PrereqAndCivics", m_aszPrereqAndCivicTypes);
	readTypeList(pXML, "PrereqOrCivics", m_aszPrereqOrCivicTypes);
	m_aBuildingChanges.clear();
	// TechChanges (added by Trait Workshop)
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "TechChanges"))
	{
		readBuildingChanges(pXML, "Commerces", "TechCommerceChange", "TechType", "CommerceChanges", BUILDINGCHANGE_SOURCE_TECH, BUILDINGCHANGE_EFFECT_COMMERCE, m_aBuildingChanges);
		readBuildingChanges(pXML, "Yields", "TechYieldChange", "TechType", "YieldChanges", BUILDINGCHANGE_SOURCE_TECH, BUILDINGCHANGE_EFFECT_YIELD, m_aBuildingChanges);
		readBuildingChanges(pXML, "Happiness", "TechHappinessChange", "TechType", "iHappiness", BUILDINGCHANGE_SOURCE_TECH, BUILDINGCHANGE_EFFECT_HAPPINESS, m_aBuildingChanges);
		readBuildingChanges(pXML, "Health", "TechHealthChange", "TechType", "iHealth", BUILDINGCHANGE_SOURCE_TECH, BUILDINGCHANGE_EFFECT_HEALTH, m_aBuildingChanges);
		readBuildingChanges(pXML, "Specialists", "TechSpecialistChange", "TechType", "iSpecialistCount", BUILDINGCHANGE_SOURCE_TECH, BUILDINGCHANGE_EFFECT_SPECIALIST, m_aBuildingChanges);
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	readBuildingChanges(pXML, "BonusCommerceChanges", "BonusCommerceChange", "BonusType", "CommerceChanges", BUILDINGCHANGE_SOURCE_BONUS, BUILDINGCHANGE_EFFECT_COMMERCE, m_aBuildingChanges);
	readBuildingChanges(pXML, "BonusYieldChanges", "BonusYieldChange", "BonusType", "YieldChanges", BUILDINGCHANGE_SOURCE_BONUS, BUILDINGCHANGE_EFFECT_YIELD, m_aBuildingChanges);
	readBuildingChanges(pXML, "VicinityBonusYieldChanges", "VicinityBonusYieldChange", "BonusType", "YieldChanges", BUILDINGCHANGE_SOURCE_VICINITY_BONUS, BUILDINGCHANGE_EFFECT_YIELD, m_aBuildingChanges);
	pXML->GetChildXmlValByName(&m_iHappinessPercentPerPopulation, "iHappinessPercentPerPopulation");
	pXML->GetChildXmlValByName(&m_iHealthPercentPerPopulation, "iHealthPercentPerPopulation");
	m_aGlobalBuildingExtraCommerces.clear();
	readBuildingChanges(pXML, "GlobalBuildingExtraCommerces", "GlobalBuildingExtraCommerce", "BuildingClassType", "CommerceChanges", BUILDINGCHANGE_SOURCE_TECH, BUILDINGCHANGE_EFFECT_COMMERCE, m_aGlobalBuildingExtraCommerces);
	m_aFeatureYieldChanges.clear();
	readBuildingChanges(pXML, "FeatureYieldChanges", "FeatureYieldChange", "FeatureType", "YieldChanges", BUILDINGCHANGE_SOURCE_TECH, BUILDINGCHANGE_EFFECT_YIELD, m_aFeatureYieldChanges);
	readYieldChanges(pXML, "AngryYieldChanges", &m_piAngryYieldChange);
	readCommerceChanges(pXML, "AngryCommerceChanges", &m_piAngryCommerceChange);
	readYieldChanges(pXML, "UnhealthyYieldChanges", &m_piUnhealthyYieldChange);
	readCommerceChanges(pXML, "UnhealthyCommerceChanges", &m_piUnhealthyCommerceChange);
	pXML->GetChildXmlValByName(&m_iPlotRadius, "iPlotRadius");
	pXML->GetChildXmlValByName(szTextVal, "PlotRadiusCultureLevel");
	m_iPlotRadiusCultureLevel = pXML->FindInInfoClass(szTextVal);
	pXML->GetChildXmlValByName(szTextVal, "NewCityCultureLevel");
	m_iNewCityCultureLevel = pXML->FindInInfoClass(szTextVal);
	pXML->GetChildXmlValByName(&m_iNewCityPopulation, "iNewCityPopulation");
	pXML->GetChildXmlValByName(&m_bNewCityStateReligion, "bNewCityStateReligion");
	pXML->GetChildXmlValByName(&m_iOccupationTimeModifier, "iOccupationTimeModifier");
	pXML->GetChildXmlValByName(&m_iOccupationTimeModifierPerCity, "iOccupationTimeModifierPerCity");
	m_kExtraTrainedUnits.read(pXML);	// ExtraTrainedUnits (CvExtraTrainedUnits.cpp)

	pXML->GetChildXmlValByName(&m_iBaseFreeUnits, "iBaseFreeUnits");	// added by Trait Workshop
	pXML->GetChildXmlValByName(&m_bPrereqMetAllCivs, "bPrereqMetAllCivs");	// added by Trait Workshop

	// Per world wonder in the city / owned by the player (added by Trait Workshop)
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(),"WorldWonderYieldChanges"))
	{
		pXML->SetYields(&m_piWorldWonderYieldChange);
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	else
	{
		pXML->InitList(&m_piWorldWonderYieldChange, NUM_YIELD_TYPES);
	}

	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(),"WorldWonderCommerceChanges"))
	{
		pXML->SetCommerce(&m_piWorldWonderCommerceChange);
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	else
	{
		pXML->InitList(&m_piWorldWonderCommerceChange, NUM_COMMERCE_TYPES);
	}

	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(),"GlobalWorldWonderYieldChanges"))
	{
		pXML->SetYields(&m_piGlobalWorldWonderYieldChange);
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	else
	{
		pXML->InitList(&m_piGlobalWorldWonderYieldChange, NUM_YIELD_TYPES);
	}

	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(),"GlobalWorldWonderCommerceChanges"))
	{
		pXML->SetCommerce(&m_piGlobalWorldWonderCommerceChange);
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	else
	{
		pXML->InitList(&m_piGlobalWorldWonderCommerceChange, NUM_COMMERCE_TYPES);
	}

	readUpgradeAnywhereUnitCombats(pXML, &m_pabUpgradeAnywhereUnitCombat, &m_pabUpgradeAnywhereExcludeEnemy);
}

void CvBuildingInfo::readTraitWorkshop(FDataStreamBase* stream, uint uiClassFlag)
{
	int i;

	uint uiFlag = uiClassFlag;	// a cache of BtS or of Trait Workshop before 3.0: the flag of the class
	if (uiClassFlag >= SAVE_FLAG_TRAIT_WORKSHOP_BLOCK)
	{
		stream->Read(&uiFlag);		// flag of the block
	}

	// uiFlag 0: cache written before UpgradeAnywhereUnitCombats existed
	SAFE_DELETE_ARRAY(m_pabUpgradeAnywhereUnitCombat);
	m_pabUpgradeAnywhereUnitCombat = new bool[GC.getNumUnitCombatInfos()];
	SAFE_DELETE_ARRAY(m_pabUpgradeAnywhereExcludeEnemy);
	m_pabUpgradeAnywhereExcludeEnemy = new bool[GC.getNumUnitCombatInfos()];
	if (uiFlag > 0)
	{
		stream->Read(GC.getNumUnitCombatInfos(), m_pabUpgradeAnywhereUnitCombat);
		stream->Read(GC.getNumUnitCombatInfos(), m_pabUpgradeAnywhereExcludeEnemy);
	}
	else
	{
		for (i = 0; i < GC.getNumUnitCombatInfos(); i++)
		{
			m_pabUpgradeAnywhereUnitCombat[i] = false;
			m_pabUpgradeAnywhereExcludeEnemy[i] = false;
		}
	}

	// uiFlag < 2: cache written before PrereqOrTraits existed
	if (uiFlag > 1)
	{
		readPrereqOrTraits(stream, m_aiPrereqOrTraits);
	}
	else
	{
		m_aiPrereqOrTraits.clear();
	}

	// uiFlag < 3: cache written before iPlotRadius existed
	m_iPlotRadius = 0;
	if (uiFlag > 2)
	{
		stream->Read(&m_iPlotRadius);
	}

	// uiFlag < 4: cache written before PlotRadiusCultureLevel existed
	m_iPlotRadiusCultureLevel = NO_CULTURELEVEL;
	if (uiFlag > 3)
	{
		stream->Read(&m_iPlotRadiusCultureLevel);
	}

	// uiFlag < 5: cache written before iNewCityPopulation, bNewCityStateReligion and iOccupationTimeModifier existed
	m_iNewCityPopulation = 0;
	m_bNewCityStateReligion = false;
	m_iOccupationTimeModifier = 0;
	if (uiFlag > 4)
	{
		stream->Read(&m_iNewCityPopulation);
		stream->Read(&m_bNewCityStateReligion);
		stream->Read(&m_iOccupationTimeModifier);
	}

	// uiFlag < 6: cache written before PrereqOrSettledSpecialists existed
	if (uiFlag > 5)
	{
		readSettledSpecialists(stream, m_aiPrereqOrSettledSpecialistType, m_aiPrereqOrSettledSpecialistNum);
	}
	else
	{
		m_aiPrereqOrSettledSpecialistType.clear();
		m_aiPrereqOrSettledSpecialistNum.clear();
	}

	// uiFlag < 7: cache written before PrereqAndSettledSpecialists existed
	if (uiFlag > 6)
	{
		readSettledSpecialists(stream, m_aiPrereqAndSettledSpecialistType, m_aiPrereqAndSettledSpecialistNum);
	}
	else
	{
		m_aiPrereqAndSettledSpecialistType.clear();
		m_aiPrereqAndSettledSpecialistNum.clear();
	}

	// uiFlag < 8: cache written before NewCityCultureLevel existed
	m_iNewCityCultureLevel = NO_CULTURELEVEL;
	if (uiFlag > 7)
	{
		stream->Read(&m_iNewCityCultureLevel);
	}

	// uiFlag < 9: cache written before FreeTraits existed
	if (uiFlag > 8)
	{
		readPrereqOrTraits(stream, m_aiFreeTraits);
	}
	else
	{
		m_aiFreeTraits.clear();
	}

	// uiFlag < 10: cache written before the world wonder changes existed
	SAFE_DELETE_ARRAY(m_piWorldWonderYieldChange);
	m_piWorldWonderYieldChange = new int[NUM_YIELD_TYPES];
	if (uiFlag > 9)
	{
		stream->Read(NUM_YIELD_TYPES, m_piWorldWonderYieldChange);
	}
	else
	{
		for (i = 0; i < NUM_YIELD_TYPES; i++)
		{
			m_piWorldWonderYieldChange[i] = 0;
		}
	}
	SAFE_DELETE_ARRAY(m_piWorldWonderCommerceChange);
	m_piWorldWonderCommerceChange = new int[NUM_COMMERCE_TYPES];
	if (uiFlag > 9)
	{
		stream->Read(NUM_COMMERCE_TYPES, m_piWorldWonderCommerceChange);
	}
	else
	{
		for (i = 0; i < NUM_COMMERCE_TYPES; i++)
		{
			m_piWorldWonderCommerceChange[i] = 0;
		}
	}
	SAFE_DELETE_ARRAY(m_piGlobalWorldWonderYieldChange);
	m_piGlobalWorldWonderYieldChange = new int[NUM_YIELD_TYPES];
	if (uiFlag > 9)
	{
		stream->Read(NUM_YIELD_TYPES, m_piGlobalWorldWonderYieldChange);
	}
	else
	{
		for (i = 0; i < NUM_YIELD_TYPES; i++)
		{
			m_piGlobalWorldWonderYieldChange[i] = 0;
		}
	}
	SAFE_DELETE_ARRAY(m_piGlobalWorldWonderCommerceChange);
	m_piGlobalWorldWonderCommerceChange = new int[NUM_COMMERCE_TYPES];
	if (uiFlag > 9)
	{
		stream->Read(NUM_COMMERCE_TYPES, m_piGlobalWorldWonderCommerceChange);
	}
	else
	{
		for (i = 0; i < NUM_COMMERCE_TYPES; i++)
		{
			m_piGlobalWorldWonderCommerceChange[i] = 0;
		}
	}

	// uiFlag < 11: cache written before PrereqOrBuildingClasses, PrereqNotInCityBuildingClasses, iPrereqPopulation and
	// PrereqCultureLevel existed
	m_iPrereqPopulation = 0;
	m_iPrereqCultureLevel = NO_CULTURELEVEL;
	if (uiFlag > 10)
	{
		readPrereqOrTraits(stream, m_aiPrereqOrBuildingClasses);
		readPrereqOrTraits(stream, m_aiPrereqNotInCityBuildingClasses);
		stream->Read(&m_iPrereqPopulation);
		stream->Read(&m_iPrereqCultureLevel);
	}
	else
	{
		m_aiPrereqOrBuildingClasses.clear();
		m_aiPrereqNotInCityBuildingClasses.clear();
	}

	// uiFlag < 12: cache written before the prerequisites in the city radius existed
	if (uiFlag > 11)
	{
		readPrereqOrTraits(stream, m_aiPrereqOrTerrains);
		readPrereqOrTraits(stream, m_aiPrereqOrFeatures);
		readPrereqOrTraits(stream, m_aiPrereqOrImprovements);
		readPrereqOrTraits(stream, m_aiPrereqRawVicinityBonuses);
		readPrereqOrTraits(stream, m_aiPrereqVicinityBonuses);
	}
	else
	{
		m_aiPrereqOrTerrains.clear();
		m_aiPrereqOrFeatures.clear();
		m_aiPrereqOrImprovements.clear();
		m_aiPrereqRawVicinityBonuses.clear();
		m_aiPrereqVicinityBonuses.clear();
	}

	// uiFlag < 13: cache written before PrereqAndCivics and PrereqOrCivics existed. The types are strings: readPass3() finds
	// them after the civics load
	m_aszPrereqAndCivicTypes.clear();
	m_aszPrereqOrCivicTypes.clear();
	m_aiPrereqAndCivics.clear();
	m_aiPrereqOrCivics.clear();
	if (uiFlag > 12)
	{
		int iNumTypes;
		int iType;
		CvString szType;

		stream->Read(&iNumTypes);
		for (iType = 0; iType < iNumTypes; iType++)
		{
			stream->ReadString(szType);
			m_aszPrereqAndCivicTypes.push_back(szType);
		}

		stream->Read(&iNumTypes);
		for (iType = 0; iType < iNumTypes; iType++)
		{
			stream->ReadString(szType);
			m_aszPrereqOrCivicTypes.push_back(szType);
		}
	}

	// uiFlag < 14: cache written before the building changes existed
	if (uiFlag > 13)
	{
		readBuildingChanges(stream, m_aBuildingChanges);
	}
	else
	{
		m_aBuildingChanges.clear();
	}

	// uiFlag < 15: cache written before the changes per population existed
	m_iHappinessPercentPerPopulation = 0;
	m_iHealthPercentPerPopulation = 0;
	if (uiFlag > 14)
	{
		stream->Read(&m_iHappinessPercentPerPopulation);
		stream->Read(&m_iHealthPercentPerPopulation);
	}

	// uiFlag < 16: cache written before GlobalBuildingExtraCommerces existed
	if (uiFlag > 15)
	{
		readBuildingChanges(stream, m_aGlobalBuildingExtraCommerces);
	}
	else
	{
		m_aGlobalBuildingExtraCommerces.clear();
	}

	// uiFlag < 17: cache written before the changes per angry citizen and per unhealthiness existed
	readOptionalArray(stream, &m_piAngryYieldChange, NUM_YIELD_TYPES, uiFlag > 16);
	readOptionalArray(stream, &m_piAngryCommerceChange, NUM_COMMERCE_TYPES, uiFlag > 16);
	readOptionalArray(stream, &m_piUnhealthyYieldChange, NUM_YIELD_TYPES, uiFlag > 16);
	readOptionalArray(stream, &m_piUnhealthyCommerceChange, NUM_COMMERCE_TYPES, uiFlag > 16);


	// uiFlag < 18: cache written before the Python hooks existed (added by Trait Workshop). From 20 on they are in CvInfoEvents, at the end
	if (uiFlag > 17 && uiFlag < 20)
	{
		CvString szExpression;

		stream->ReadString(szExpression);
		m_kEvents.setPython(ACTION_OWNER_BUILDING, BUILDING_EVENT_BUILT, szExpression);
		stream->ReadString(szExpression);
		m_kEvents.setPython(ACTION_OWNER_BUILDING, BUILDING_EVENT_BEGIN_TURN, szExpression);
	}

	// uiFlag < 19: cache written before iBaseFreeUnits existed (added by Trait Workshop)
	m_iBaseFreeUnits = 0;
	if (uiFlag > 18)
	{
		stream->Read(&m_iBaseFreeUnits);
	}

	// uiFlag < 20: cache written before CvInfoEvents existed (added by Trait Workshop)
	if (uiFlag > 19)
	{
		m_kEvents.read(stream, ACTION_OWNER_BUILDING, getActionVersion(uiFlag, 21, 23, 24, 27, 28, 29));
	}

	// uiFlag < 22: cache written before FeatureYieldChanges existed (added by Trait Workshop)
	if (uiFlag > 21)
	{
		readBuildingChanges(stream, m_aFeatureYieldChanges);
	}
	else
	{
		m_aFeatureYieldChanges.clear();
	}

	// uiFlag < 25: cache written before bPrereqMetAllCivs existed (added by Trait Workshop)
	m_bPrereqMetAllCivs = false;
	if (uiFlag > 24)
	{
		stream->Read(&m_bPrereqMetAllCivs);
	}

	// uiFlag < 26: cache written before iOccupationTimeModifierPerCity existed (added by Trait Workshop)
	m_iOccupationTimeModifierPerCity = 0;
	if (uiFlag > 25)
	{
		stream->Read(&m_iOccupationTimeModifierPerCity);
	}

	// uiFlag < 30: cache written before ExtraTrainedUnits existed (added by Trait Workshop)
	m_kExtraTrainedUnits.clear();
	if (uiFlag > 29)
	{
		m_kExtraTrainedUnits.read(stream);
	}
}

void CvBuildingInfo::writeTraitWorkshop(FDataStreamBase* stream)
{
	uint uiFlag=30;	// 30: ExtraTrainedUnits, 29: Description, Bonuses, iMinPlots, iMinReligions and PrereqAndTraits in the Actions, 28: iCombatLevel in the Actions, 27: bDefensivePact in the Actions, 26: iOccupationTimeModifierPerCity, 25: bPrereqMetAllCivs, 24: LeaderType and iMaxPopulation in the Actions, 23: bOutmatched and bInvaded in the Actions, 22: FeatureYieldChanges, 21: iAIValue of the Actions, 20: CvInfoEvents (the Python hooks and the Actions), 9: FreeTraits, 10: world wonder changes, 11: city prerequisites, 12: city radius prerequisites, 13: civic prerequisites, 14: building changes, 15: changes per population, 16: GlobalBuildingExtraCommerces, 17: changes per angry citizen and per unhealthiness, 18: Python hooks, 19: iBaseFreeUnits (added by Trait Workshop)
	stream->Write(uiFlag);		// flag of the block

	stream->Write(GC.getNumUnitCombatInfos(), m_pabUpgradeAnywhereUnitCombat);
	stream->Write(GC.getNumUnitCombatInfos(), m_pabUpgradeAnywhereExcludeEnemy);
	writePrereqOrTraits(stream, m_aiPrereqOrTraits);
	stream->Write(m_iPlotRadius);
	stream->Write(m_iPlotRadiusCultureLevel);
	stream->Write(m_iNewCityPopulation);
	stream->Write(m_bNewCityStateReligion);
	stream->Write(m_iOccupationTimeModifier);
	writeSettledSpecialists(stream, m_aiPrereqOrSettledSpecialistType, m_aiPrereqOrSettledSpecialistNum);
	writeSettledSpecialists(stream, m_aiPrereqAndSettledSpecialistType, m_aiPrereqAndSettledSpecialistNum);
	stream->Write(m_iNewCityCultureLevel);
	writePrereqOrTraits(stream, m_aiFreeTraits);
	stream->Write(NUM_YIELD_TYPES, m_piWorldWonderYieldChange);
	stream->Write(NUM_COMMERCE_TYPES, m_piWorldWonderCommerceChange);
	stream->Write(NUM_YIELD_TYPES, m_piGlobalWorldWonderYieldChange);
	stream->Write(NUM_COMMERCE_TYPES, m_piGlobalWorldWonderCommerceChange);
	writePrereqOrTraits(stream, m_aiPrereqOrBuildingClasses);
	writePrereqOrTraits(stream, m_aiPrereqNotInCityBuildingClasses);
	stream->Write(m_iPrereqPopulation);
	stream->Write(m_iPrereqCultureLevel);
	writePrereqOrTraits(stream, m_aiPrereqOrTerrains);
	writePrereqOrTraits(stream, m_aiPrereqOrFeatures);
	writePrereqOrTraits(stream, m_aiPrereqOrImprovements);
	writePrereqOrTraits(stream, m_aiPrereqRawVicinityBonuses);
	writePrereqOrTraits(stream, m_aiPrereqVicinityBonuses);

	int iType;
	stream->Write((int)m_aszPrereqAndCivicTypes.size());
	for (iType = 0; iType < (int)m_aszPrereqAndCivicTypes.size(); iType++)
	{
		stream->WriteString(m_aszPrereqAndCivicTypes[iType]);
	}
	stream->Write((int)m_aszPrereqOrCivicTypes.size());
	for (iType = 0; iType < (int)m_aszPrereqOrCivicTypes.size(); iType++)
	{
		stream->WriteString(m_aszPrereqOrCivicTypes[iType]);
	}
	writeBuildingChanges(stream, m_aBuildingChanges);
	stream->Write(m_iHappinessPercentPerPopulation);
	stream->Write(m_iHealthPercentPerPopulation);
	writeBuildingChanges(stream, m_aGlobalBuildingExtraCommerces);
	stream->Write(NUM_YIELD_TYPES, m_piAngryYieldChange);
	stream->Write(NUM_COMMERCE_TYPES, m_piAngryCommerceChange);
	stream->Write(NUM_YIELD_TYPES, m_piUnhealthyYieldChange);
	stream->Write(NUM_COMMERCE_TYPES, m_piUnhealthyCommerceChange);
	stream->Write(m_iBaseFreeUnits);
	m_kEvents.write(stream);
	writeBuildingChanges(stream, m_aFeatureYieldChanges);
	stream->Write(m_bPrereqMetAllCivs);
	stream->Write(m_iOccupationTimeModifierPerCity);
	m_kExtraTrainedUnits.write(stream);
}

// --- CvCivilizationInfo

void CvCivilizationInfo::initTraitWorkshop()
{
	m_pbTraits = NULL;
	m_pbUniqueBuilds = NULL;
	m_iStartBiasCoastal = 0;
	m_iStartBiasRiver = 0;
	m_iStartBiasLake = 0;
	m_piStartBiasTerrains = NULL;
	m_piStartBiasFeatures = NULL;
	m_piStartBiasBonuses = NULL;
}

void CvCivilizationInfo::uninitTraitWorkshop()
{
	SAFE_DELETE_ARRAY(m_pbTraits);
	SAFE_DELETE_ARRAY(m_pbUniqueBuilds);
	SAFE_DELETE_ARRAY(m_piStartBiasTerrains);
	SAFE_DELETE_ARRAY(m_piStartBiasFeatures);
	SAFE_DELETE_ARRAY(m_piStartBiasBonuses);
}

void CvCivilizationInfo::readTraitWorkshop(CvXMLLoadUtility* pXML)
{
	pXML->SetVariableListTagPair(&m_pbTraits, "Traits", sizeof(GC.getTraitInfo((TraitTypes)0)), GC.getNumTraitInfos());
	pXML->SetVariableListTagPair(&m_pbUniqueBuilds, "UniqueBuilds", sizeof(GC.getBuildInfo((BuildTypes)0)), GC.getNumBuildInfos());
	updateCivilizationUniqueBuilds();

	// Start bias (added by Trait Workshop): the terrains, features and bonuses are loaded before the civilizations
	pXML->GetChildXmlValByName(&m_iStartBiasCoastal, "iStartBiasCoastal");
	pXML->GetChildXmlValByName(&m_iStartBiasRiver, "iStartBiasRiver");
	pXML->GetChildXmlValByName(&m_iStartBiasLake, "iStartBiasLake");
	StartBiasLatitude::read(pXML, "StartBiasLatitudes", getType(), m_aStartBiasLatitudes);
	pXML->SetVariableListTagPair(&m_piStartBiasTerrains, "StartBiasTerrains", sizeof(GC.getTerrainInfo((TerrainTypes)0)), GC.getNumTerrainInfos());
	pXML->SetVariableListTagPair(&m_piStartBiasFeatures, "StartBiasFeatures", sizeof(GC.getFeatureInfo((FeatureTypes)0)), GC.getNumFeatureInfos());
	pXML->SetVariableListTagPair(&m_piStartBiasBonuses, "StartBiasBonuses", sizeof(GC.getBonusInfo((BonusTypes)0)), GC.getNumBonusInfos());
}

void CvCivilizationInfo::readTraitWorkshop(FDataStreamBase* stream, uint uiClassFlag)
{
	uint uiFlag = uiClassFlag;	// a cache of BtS or of Trait Workshop before 3.0: the flag of the class
	if (uiClassFlag >= SAVE_FLAG_TRAIT_WORKSHOP_BLOCK)
	{
		stream->Read(&uiFlag);		// flag of the block
	}

	// uiFlag 0: cache written before civilization traits existed
	SAFE_DELETE_ARRAY(m_pbTraits);
	m_pbTraits = new bool[GC.getNumTraitInfos()];
	if (uiFlag > 0)
	{
		stream->Read(GC.getNumTraitInfos(), m_pbTraits);
	}
	else
	{
		for (int iI = 0; iI < GC.getNumTraitInfos(); iI++)
		{
			m_pbTraits[iI] = false;
		}
	}

	// uiFlag < 2: cache written before UniqueBuilds existed
	SAFE_DELETE_ARRAY(m_pbUniqueBuilds);
	m_pbUniqueBuilds = new bool[GC.getNumBuildInfos()];
	if (uiFlag > 1)
	{
		stream->Read(GC.getNumBuildInfos(), m_pbUniqueBuilds);
	}
	else
	{
		for (int iI = 0; iI < GC.getNumBuildInfos(); iI++)
		{
			m_pbUniqueBuilds[iI] = false;
		}
	}
	updateCivilizationUniqueBuilds();

	// uiFlag < 3: cache written before the start bias existed
	m_iStartBiasCoastal = 0;
	m_iStartBiasRiver = 0;
	SAFE_DELETE_ARRAY(m_piStartBiasTerrains);
	SAFE_DELETE_ARRAY(m_piStartBiasFeatures);
	SAFE_DELETE_ARRAY(m_piStartBiasBonuses);
	m_piStartBiasTerrains = new int[GC.getNumTerrainInfos()];
	m_piStartBiasFeatures = new int[GC.getNumFeatureInfos()];
	m_piStartBiasBonuses = new int[GC.getNumBonusInfos()];
	if (uiFlag > 2)
	{
		stream->Read(&m_iStartBiasCoastal);
		stream->Read(&m_iStartBiasRiver);
		stream->Read(GC.getNumTerrainInfos(), m_piStartBiasTerrains);
		stream->Read(GC.getNumFeatureInfos(), m_piStartBiasFeatures);
		stream->Read(GC.getNumBonusInfos(), m_piStartBiasBonuses);
	}
	else
	{
		for (int iBias = 0; iBias < GC.getNumTerrainInfos(); iBias++)
		{
			m_piStartBiasTerrains[iBias] = 0;
		}
		for (int iBias = 0; iBias < GC.getNumFeatureInfos(); iBias++)
		{
			m_piStartBiasFeatures[iBias] = 0;
		}
		for (int iBias = 0; iBias < GC.getNumBonusInfos(); iBias++)
		{
			m_piStartBiasBonuses[iBias] = 0;
		}
	}

	// uiFlag < 4: cache written before iStartBiasLake existed
	m_iStartBiasLake = 0;
	if (uiFlag > 3)
	{
		stream->Read(&m_iStartBiasLake);
	}

	// uiFlag < 6: cache written before StartBiasLatitudes existed. 5 was never published: one number in its place
	m_aStartBiasLatitudes.clear();
	if (uiFlag > 4)
	{
		int iNum;
		stream->Read(&iNum);
		for (int iBias = 0; iBias < iNum && uiFlag > 5; iBias++)
		{
			StartBiasLatitude kLatitude;
			stream->Read(&kLatitude.iMin);
			stream->Read(&kLatitude.iMax);
			stream->Read(&kLatitude.iPercent);
			m_aStartBiasLatitudes.push_back(kLatitude);
		}
	}
}

void CvCivilizationInfo::writeTraitWorkshop(FDataStreamBase* stream)
{
	uint uiFlag=6;	// 6: StartBiasLatitudes
	stream->Write(uiFlag);		// flag of the block

	stream->Write(GC.getNumTraitInfos(), m_pbTraits);
	stream->Write(GC.getNumBuildInfos(), m_pbUniqueBuilds);
	stream->Write(m_iStartBiasCoastal);
	stream->Write(m_iStartBiasRiver);
	stream->Write(GC.getNumTerrainInfos(), m_piStartBiasTerrains);
	stream->Write(GC.getNumFeatureInfos(), m_piStartBiasFeatures);
	stream->Write(GC.getNumBonusInfos(), m_piStartBiasBonuses);
	stream->Write(m_iStartBiasLake);
	stream->Write(getNumStartBiasLatitudes());
	for (int iBias = 0; iBias < getNumStartBiasLatitudes(); iBias++)
	{
		stream->Write(m_aStartBiasLatitudes[iBias].iMin);
		stream->Write(m_aStartBiasLatitudes[iBias].iMax);
		stream->Write(m_aStartBiasLatitudes[iBias].iPercent);
	}
}

// --- CvBuildInfo

void CvBuildInfo::initTraitWorkshop()
{
	m_bFromAdjacentPlot = false;
	m_iReplacedBuild = NO_BUILD;
	m_bCivilizationUnique = false;
	m_iUnitsFromBuild = NO_BUILD;
	m_iRiverEdge = NO_DIRECTION;
	m_iRiverFeature = NO_FEATURE;
	m_iMaxPlotRiverEdges = 0;
}

void CvBuildInfo::readTraitWorkshop(CvXMLLoadUtility* pXML)
{
	CvString szTextVal;

	// PrereqOrTraits, ReplacedBuild and UnitsFromBuild (added by Trait Workshop). A build can only name an earlier one.
	readPrereqOrTraits(pXML, m_aiPrereqOrTraits);
	readTypeList(pXML, "DisableTraits", m_aiDisableTraits);
	pXML->GetChildXmlValByName(szTextVal, "ReplacedBuild");
	m_iReplacedBuild = pXML->FindInInfoClass(szTextVal);
	pXML->GetChildXmlValByName(szTextVal, "UnitsFromBuild");
	m_iUnitsFromBuild = pXML->FindInInfoClass(szTextVal);

	// RiverEdge, RiverFeature and iMaxPlotRiverEdges (added by Trait Workshop). Only the four cardinal directions are valid.
	pXML->GetChildXmlValByName(szTextVal, "RiverEdge");
	m_iRiverEdge = NO_DIRECTION;
	if (szTextVal.GetLength() > 0 && szTextVal != "NONE")
	{
		m_iRiverEdge = GC.getTypesEnum(szTextVal);
		if (m_iRiverEdge != DIRECTION_NORTH && m_iRiverEdge != DIRECTION_EAST && m_iRiverEdge != DIRECTION_SOUTH && m_iRiverEdge != DIRECTION_WEST)
		{
			FAssertMsg(false, "RiverEdge must be DIRECTION_NORTH, DIRECTION_EAST, DIRECTION_SOUTH or DIRECTION_WEST");
			m_iRiverEdge = NO_DIRECTION;
		}
	}
	pXML->GetChildXmlValByName(szTextVal, "RiverFeature");
	m_iRiverFeature = pXML->FindInInfoClass(szTextVal);
	pXML->GetChildXmlValByName(&m_iMaxPlotRiverEdges, "iMaxPlotRiverEdges");
	pXML->GetChildXmlValByName(&m_bFromAdjacentPlot, "bFromAdjacentPlot");
}

// --- CvReligionInfo

void CvReligionInfo::initTraitWorkshop()
{
	m_iAIWeight = 0;
}

void CvReligionInfo::readTraitWorkshop(CvXMLLoadUtility* pXML)
{
	pXML->GetChildXmlValByName(&m_iAIWeight, "iAIWeight");	// added by Trait Workshop
	// The symbols of another religion in the font (added by Trait Workshop)
	pXML->GetChildXmlValByName(m_szFontSymbolOf, "FontSymbolOf");
	// Python hooks and Actions (added by Trait Workshop)
	m_kEvents.read(pXML, ACTION_OWNER_RELIGION);
}

// --- CvCorporationInfo

void CvCorporationInfo::initTraitWorkshop()
{
	m_iAIWeight = 0;
}

void CvCorporationInfo::readTraitWorkshop(CvXMLLoadUtility* pXML)
{
	pXML->GetChildXmlValByName(&m_iAIWeight, "iAIWeight");	// added by Trait Workshop
	// The symbols of another corporation in the font (added by Trait Workshop)
	pXML->GetChildXmlValByName(m_szFontSymbolOf, "FontSymbolOf");
	// Python hooks and Actions (added by Trait Workshop)
	m_kEvents.read(pXML, ACTION_OWNER_CORPORATION);
}

// --- CvImprovementInfo

void CvImprovementInfo::initTraitWorkshop()
{
	m_iAIWeight = 0;
	m_iReplacedImprovement = NO_IMPROVEMENT;
	m_bMakesPassable = false;
	m_bEnemyTerritory = false;
	m_bTunnel = false;
	m_bRequiresLake = false;
	m_bClaimsPlot = false;
	m_bOutpostOutsideCityRadius = false;
	m_iOutpostMaxCityDistance = -1;
	m_iOutpostForeignCityExclusionRange = 0;
	m_iOutpostCompensationGold = 0;
	m_bUpgradeUnworked = false;
	m_iPassageMoveCost = 0;
	m_iUniqueChance = 0;
	m_bImpassable = false;
	m_iUniqueRange = 0;
	m_iMaxPerCity = 0;
	m_iMaxPerPlayer = 0;
	m_iRange = 0;
	m_iHealRateChange = 0;
	m_iRangeDefenseModifier = 0;
	m_iPlotVisibilityChange = 0;
	m_iCulture = 0;
	m_iCultureRange = 0;
	m_iTransformTurns = 0;
	m_bTransformAbsorbBonus = false;
	m_iTransformImprovement = NO_IMPROVEMENT;

	m_piAdjacentPeakYieldChange = NULL;
}

void CvImprovementInfo::uninitTraitWorkshop()
{
	SAFE_DELETE_ARRAY(m_piAdjacentPeakYieldChange);
}

void CvImprovementInfo::readTraitWorkshop(CvXMLLoadUtility* pXML)
{
	pXML->GetChildXmlValByName(&m_iAIWeight, "iAIWeight");	// added by Trait Workshop
	pXML->GetChildXmlValByName(&m_bRequiresLake, "bRequiresLake");	// added by Trait Workshop
	// bClaimsPlot, Outpost, bUpgradeUnworked (added by Trait Workshop)
	pXML->GetChildXmlValByName(&m_bClaimsPlot, "bClaimsPlot");
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Outpost"))
	{
		pXML->GetChildXmlValByName(&m_bOutpostOutsideCityRadius, "bOutsideCityRadius");
		pXML->GetChildXmlValByName(&m_iOutpostMaxCityDistance, "iMaxCityDistance", -1);
		pXML->GetChildXmlValByName(&m_iOutpostForeignCityExclusionRange, "iForeignCityExclusionRange");
		pXML->GetChildXmlValByName(&m_iOutpostCompensationGold, "iCompensationGold");
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	pXML->GetChildXmlValByName(&m_bUpgradeUnworked, "bUpgradeUnworked");
	// Python hooks and Actions (added by Trait Workshop)
	m_kEvents.read(pXML, ACTION_OWNER_IMPROVEMENT);

	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(),"AdjacentPeakYieldChanges"))
	{
		pXML->SetYields(&m_piAdjacentPeakYieldChange);
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	else
	{
		pXML->InitList(&m_piAdjacentPeakYieldChange, NUM_YIELD_TYPES);
	}
}

void CvImprovementInfo::readPass2TraitWorkshop(CvXMLLoadUtility* pXML)
{
	CvString szTextVal;

	// ReplacedImprovement (added by Trait Workshop)
	pXML->GetChildXmlValByName(szTextVal, "ReplacedImprovement");
	m_iReplacedImprovement = pXML->FindInInfoClass(szTextVal);
	pXML->GetChildXmlValByName(&m_bMakesPassable, "bMakesPassable");
	pXML->GetChildXmlValByName(&m_bEnemyTerritory, "bEnemyTerritory");
	pXML->GetChildXmlValByName(&m_bTunnel, "bTunnel");
	pXML->GetChildXmlValByName(&m_iPassageMoveCost, "iPassageMoveCost");
	pXML->GetChildXmlValByName(&m_iUniqueChance, "iUniqueChance");
	readPrereqOrTraits(pXML, m_aiPrereqOrTraits);
	pXML->GetChildXmlValByName(&m_bImpassable, "bImpassable");

	// AdjacentImprovementYieldChanges (here, because it can name improvements later in the file), AdjacentFeatureYieldChanges,
	// iUniqueRange, iMaxPerCity, iMaxPerPlayer (added by Trait Workshop)
	std::vector<CvString> aszAdjacentTypes;
	std::vector< std::vector<int> > aaiAdjacentYields;
	readYieldChanges(pXML, "AdjacentImprovementYieldChanges", "AdjacentImprovementYieldChange", "ImprovementType", "Yields", aszAdjacentTypes, aaiAdjacentYields);
	resolveYieldChanges("AdjacentImprovementYieldChanges", aszAdjacentTypes, aaiAdjacentYields, GC.getNumImprovementInfos(), m_aaiAdjacentImprovementYieldChange, NUM_YIELD_TYPES, "CIV4ImprovementInfos.xml");
	readYieldChanges(pXML, "AdjacentFeatureYieldChanges", "AdjacentFeatureYieldChange", "FeatureType", "Yields", aszAdjacentTypes, aaiAdjacentYields);
	resolveYieldChanges("AdjacentFeatureYieldChanges", aszAdjacentTypes, aaiAdjacentYields, GC.getNumFeatureInfos(), m_aaiAdjacentFeatureYieldChange, NUM_YIELD_TYPES, "CIV4ImprovementInfos.xml");
	readYieldChanges(pXML, "AdjacentPlotYieldChanges", "AdjacentPlotYieldChange", "TerrainType", "Yields", aszAdjacentTypes, aaiAdjacentYields);
	resolveYieldChanges("AdjacentPlotYieldChanges", aszAdjacentTypes, aaiAdjacentYields, GC.getNumTerrainInfos(), m_aaiAdjacentPlotYieldChange, NUM_YIELD_TYPES, "CIV4ImprovementInfos.xml");
	pXML->GetChildXmlValByName(&m_iUniqueRange, "iUniqueRange");
	pXML->GetChildXmlValByName(&m_iMaxPerCity, "iMaxPerCity");
	pXML->GetChildXmlValByName(&m_iMaxPerPlayer, "iMaxPerPlayer");
	pXML->GetChildXmlValByName(&m_iRange, "iRange");
	pXML->GetChildXmlValByName(&m_iHealRateChange, "iHealRateChange");
	pXML->GetChildXmlValByName(&m_iRangeDefenseModifier, "iRangeDefenseModifier");
	pXML->GetChildXmlValByName(&m_iPlotVisibilityChange, "iPlotVisibilityChange");
	pXML->GetChildXmlValByName(&m_iCulture, "iCulture");
	pXML->GetChildXmlValByName(&m_iCultureRange, "iCultureRange");

	// Transform (added by Trait Workshop)
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Transform"))
	{
		pXML->GetChildXmlValByName(&m_iTransformTurns, "iTurns");
		pXML->GetChildXmlValByName(&m_bTransformAbsorbBonus, "bAbsorbBonus");
		// NewImprovementType: NONE removes the improvement (readPass2: it can name an improvement later in the file)
		szTextVal.clear();
		pXML->GetChildXmlValByName(szTextVal, "NewImprovementType");
		m_iTransformImprovement = pXML->FindInInfoClass(szTextVal);
		readTransformChanges(pXML, "PlotChanges", "PlotChange", "PlotType", "NewPlotType", 0, m_aTransformPlotChanges);
		readTransformChanges(pXML, "TerrainChanges", "TerrainChange", "TerrainType", "NewTerrainType", 1, m_aTransformTerrainChanges);
		readTransformChanges(pXML, "FeatureChanges", "FeatureChange", "FeatureType", "NewFeatureType", 2, m_aTransformFeatureChanges);
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

void CvImprovementInfo::readTraitWorkshop(FDataStreamBase* stream, uint uiClassFlag)
{
	int i;

	uint uiFlag = uiClassFlag;	// a cache of BtS or of Trait Workshop before 3.0: the flag of the class
	if (uiClassFlag >= SAVE_FLAG_TRAIT_WORKSHOP_BLOCK)
	{
		stream->Read(&uiFlag);		// flag of the block
	}

	// uiFlag 0: cache written before AdjacentPeakYieldChanges existed
	SAFE_DELETE_ARRAY(m_piAdjacentPeakYieldChange);
	m_piAdjacentPeakYieldChange = new int[NUM_YIELD_TYPES];
	if (uiFlag > 0)
	{
		stream->Read(NUM_YIELD_TYPES, m_piAdjacentPeakYieldChange);
	}
	else
	{
		for (i = 0; i < NUM_YIELD_TYPES; i++)
		{
			m_piAdjacentPeakYieldChange[i] = 0;
		}
	}

	// uiFlag < 2: cache written before ReplacedImprovement existed
	m_iReplacedImprovement = NO_IMPROVEMENT;
	if (uiFlag > 1)
	{
		stream->Read(&m_iReplacedImprovement);
	}

	// uiFlag < 3: cache written before bMakesPassable and iPassageMoveCost existed
	m_bMakesPassable = false;
	m_iPassageMoveCost = 0;
	if (uiFlag > 2)
	{
		stream->Read(&m_bMakesPassable);
		stream->Read(&m_iPassageMoveCost);
	}

	// uiFlag < 4: cache written before iUniqueChance and bImpassable existed
	m_iUniqueChance = 0;
	m_bImpassable = false;
	if (uiFlag > 3)
	{
		stream->Read(&m_iUniqueChance);
		stream->Read(&m_bImpassable);
	}

	// uiFlag < 5: cache written before the adjacent yields and the limits existed
	m_aaiAdjacentImprovementYieldChange.clear();
	m_aaiAdjacentFeatureYieldChange.clear();
	m_iUniqueRange = 0;
	m_iMaxPerCity = 0;
	m_iMaxPerPlayer = 0;
	if (uiFlag > 4)
	{
		readIntTable(stream, m_aaiAdjacentImprovementYieldChange, NUM_YIELD_TYPES);
		readIntTable(stream, m_aaiAdjacentFeatureYieldChange, NUM_YIELD_TYPES);
		stream->Read(&m_iUniqueRange);
		stream->Read(&m_iMaxPerCity);
		stream->Read(&m_iMaxPerPlayer);
	}

	// uiFlag < 6: cache written before iRange, iHealRateChange, iRangeDefenseModifier and iPlotVisibilityChange existed
	m_iRange = 0;
	m_iHealRateChange = 0;
	m_iRangeDefenseModifier = 0;
	m_iPlotVisibilityChange = 0;
	if (uiFlag > 5)
	{
		stream->Read(&m_iRange);
		stream->Read(&m_iHealRateChange);
		stream->Read(&m_iRangeDefenseModifier);
		stream->Read(&m_iPlotVisibilityChange);
	}

	// uiFlag < 7: cache written before iCulture and iCultureRange existed
	m_iCulture = 0;
	m_iCultureRange = 0;
	if (uiFlag > 6)
	{
		stream->Read(&m_iCulture);
		stream->Read(&m_iCultureRange);
	}

	// uiFlag < 8: cache written before PrereqOrTraits existed
	m_aiPrereqOrTraits.clear();
	if (uiFlag > 7)
	{
		readPrereqOrTraits(stream, m_aiPrereqOrTraits);
	}

	// uiFlag < 9: cache written before Transform existed
	m_iTransformTurns = 0;
	m_bTransformAbsorbBonus = false;
	m_iTransformImprovement = NO_IMPROVEMENT;
	m_aTransformPlotChanges.clear();
	m_aTransformTerrainChanges.clear();
	m_aTransformFeatureChanges.clear();
	if (uiFlag > 8)
	{
		stream->Read(&m_iTransformTurns);
		stream->Read(&m_bTransformAbsorbBonus);
		stream->Read(&m_iTransformImprovement);
		readTransformChanges(stream, m_aTransformPlotChanges);
		readTransformChanges(stream, m_aTransformTerrainChanges);
		readTransformChanges(stream, m_aTransformFeatureChanges);
	}

	// uiFlag < 10: cache written before bEnemyTerritory existed
	m_bEnemyTerritory = false;
	if (uiFlag > 9)
	{
		stream->Read(&m_bEnemyTerritory);
	}

	// uiFlag < 11: cache written before AdjacentPlotYieldChanges existed
	m_aaiAdjacentPlotYieldChange.clear();
	if (uiFlag > 10)
	{
		readIntTable(stream, m_aaiAdjacentPlotYieldChange, NUM_YIELD_TYPES);
	}

	// uiFlag < 12: cache written before bTunnel existed
	m_bTunnel = false;
	if (uiFlag > 11)
	{
		stream->Read(&m_bTunnel);
	}

	// uiFlag < 13: cache written before CvInfoEvents existed (added by Trait Workshop)
	if (uiFlag > 12)
	{
		m_kEvents.read(stream, ACTION_OWNER_IMPROVEMENT, getActionVersion(uiFlag, 15, 16, 17, 20, 21, 22));
	}

	// uiFlag < 14: cache written before iAIWeight existed
	m_iAIWeight = 0;
	if (uiFlag > 13)
	{
		stream->Read(&m_iAIWeight);
	}

	// uiFlag < 18: cache written before bRequiresLake existed
	m_bRequiresLake = false;
	if (uiFlag > 17)
	{
		stream->Read(&m_bRequiresLake);
	}

	// uiFlag < 19: cache written before Outpost and bUpgradeUnworked existed
	m_bClaimsPlot = false;
	m_bOutpostOutsideCityRadius = false;
	m_iOutpostMaxCityDistance = -1;
	m_iOutpostForeignCityExclusionRange = 0;
	m_iOutpostCompensationGold = 0;
	m_bUpgradeUnworked = false;
	if (uiFlag > 18)
	{
		stream->Read(&m_iOutpostMaxCityDistance);
		stream->Read(&m_iOutpostForeignCityExclusionRange);
		stream->Read(&m_iOutpostCompensationGold);
		stream->Read(&m_bUpgradeUnworked);
	}

	// uiFlag < 21: cache written before bClaimsPlot and bOutsideCityRadius existed
	if (uiFlag > 20)
	{
		stream->Read(&m_bClaimsPlot);
		stream->Read(&m_bOutpostOutsideCityRadius);
	}
}

void CvImprovementInfo::writeTraitWorkshop(FDataStreamBase* stream)
{
	uint uiFlag=22;	// 22: Description, Bonuses, iMinPlots, iMinReligions and PrereqAndTraits in the Actions, 21: bClaimsPlot, Outpost/bOutsideCityRadius and iCombatLevel in the Actions, 20: bDefensivePact in the Actions, 19: Outpost and bUpgradeUnworked, 18: bRequiresLake, 17: LeaderType and iMaxPopulation in the Actions, 16: bOutmatched and bInvaded in the Actions, 15: iAIValue of the Actions, 14: iAIWeight, 13: CvInfoEvents (the Python hooks and the Actions), 12: bTunnel, 11: AdjacentPlotYieldChanges, 10: bEnemyTerritory, 9: Transform, 8: PrereqOrTraits, 1: AdjacentPeakYieldChanges, 2: ReplacedImprovement, 3: bMakesPassable, iPassageMoveCost, 4: iUniqueChance, bImpassable, 5: adjacent yields, iUniqueRange, iMaxPerCity, iMaxPerPlayer, 6: iRange, iHealRateChange, iRangeDefenseModifier, iPlotVisibilityChange, 7: iCulture, iCultureRange (added by Trait Workshop)
	stream->Write(uiFlag);		// flag of the block

	stream->Write(NUM_YIELD_TYPES, m_piAdjacentPeakYieldChange);
	stream->Write(m_iReplacedImprovement);
	stream->Write(m_bMakesPassable);
	stream->Write(m_iPassageMoveCost);
	stream->Write(m_iUniqueChance);
	stream->Write(m_bImpassable);
	writeIntTable(stream, m_aaiAdjacentImprovementYieldChange, NUM_YIELD_TYPES);
	writeIntTable(stream, m_aaiAdjacentFeatureYieldChange, NUM_YIELD_TYPES);
	stream->Write(m_iUniqueRange);
	stream->Write(m_iMaxPerCity);
	stream->Write(m_iMaxPerPlayer);
	stream->Write(m_iRange);
	stream->Write(m_iHealRateChange);
	stream->Write(m_iRangeDefenseModifier);
	stream->Write(m_iPlotVisibilityChange);
	stream->Write(m_iCulture);
	stream->Write(m_iCultureRange);
	writePrereqOrTraits(stream, m_aiPrereqOrTraits);
	stream->Write(m_iTransformTurns);
	stream->Write(m_bTransformAbsorbBonus);
	stream->Write(m_iTransformImprovement);
	writeTransformChanges(stream, m_aTransformPlotChanges);
	writeTransformChanges(stream, m_aTransformTerrainChanges);
	writeTransformChanges(stream, m_aTransformFeatureChanges);
	stream->Write(m_bEnemyTerritory);
	writeIntTable(stream, m_aaiAdjacentPlotYieldChange, NUM_YIELD_TYPES);
	stream->Write(m_bTunnel);
	m_kEvents.write(stream);
	stream->Write(m_iAIWeight);
	stream->Write(m_bRequiresLake);
	stream->Write(m_iOutpostMaxCityDistance);
	stream->Write(m_iOutpostForeignCityExclusionRange);
	stream->Write(m_iOutpostCompensationGold);
	stream->Write(m_bUpgradeUnworked);
	stream->Write(m_bClaimsPlot);
	stream->Write(m_bOutpostOutsideCityRadius);
}

// --- CvLeaderHeadInfo

// DislikedCivics, DislikedReligions or BonusPreferences: any number of szItemTag with szTypeTag, iAttitude and iValuePercent. A
// value under 0 would make the AI avoid the item, so it counts as 0
static void readLeaderPreferences(CvXMLLoadUtility* pXML, const TCHAR* szListTag, const TCHAR* szItemTag, const TCHAR* szTypeTag, std::vector<LeaderPreference>& aPreferences)
{
	CvString szTextVal;
	LeaderPreference kPreference;

	aPreferences.clear();

	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), szListTag))
	{
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), szItemTag))
		{
			do
			{
				pXML->GetChildXmlValByName(szTextVal, szTypeTag);
				kPreference.iType = pXML->FindInInfoClass(szTextVal);
				pXML->GetChildXmlValByName(&kPreference.iAttitude, "iAttitude", 0);
				pXML->GetChildXmlValByName(&kPreference.iValuePercent, "iValuePercent", 100);
				kPreference.iValuePercent = std::max(0, kPreference.iValuePercent);
				if (kPreference.iType > -1)
				{
					aPreferences.push_back(kPreference);
				}
			}
			while (gDLL->getXMLIFace()->LocateNextSiblingNodeByTagName(pXML->GetXML(), const_cast<TCHAR*>(szItemTag)));

			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

// Agendas: any number of Agenda with AgendaType, iAttitudeChange, iMaxAttitudeChange, AttitudeText and PediaText, one for each type
static void readAgendas(CvXMLLoadUtility* pXML, const char* szLeader, LeaderAgenda* paAgendas)
{
	CvString szTextVal;
	char szMessage[1024];

	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Agendas"))
	{
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Agenda"))
		{
			do
			{
				pXML->GetChildXmlValByName(szTextVal, "AgendaType");
				AgendaTypes eAgenda = CvLeaderHeadInfo::getAgendaType(szTextVal.GetCString());

				if (eAgenda == NO_AGENDA || paAgendas[eAgenda].iAttitudeChange != 0)
				{
					sprintf(szMessage, "AgendaType %s of %s in CIV4LeaderHeadInfos.xml %s", szTextVal.GetCString(), szLeader,
						(eAgenda == NO_AGENDA) ? "does not exist" : "is there twice");
					gDLL->MessageBox(szMessage, "XML Error");
					continue;
				}

				pXML->GetChildXmlValByName(&paAgendas[eAgenda].iAttitudeChange, "iAttitudeChange");
				pXML->GetChildXmlValByName(&paAgendas[eAgenda].iMaxAttitudeChange, "iMaxAttitudeChange", -1);
				pXML->GetChildXmlValByName(paAgendas[eAgenda].szAttitudeText, "AttitudeText");
				pXML->GetChildXmlValByName(paAgendas[eAgenda].szPediaText, "PediaText");
			}
			while (gDLL->getXMLIFace()->LocateNextSiblingNodeByTagName(pXML->GetXML(), "Agenda"));

			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

void CvLeaderHeadInfo::initTraitWorkshop()
{
	int iI;

	for (iI = 0; iI < NUM_AGENDA_TYPES; iI++)
	{
		m_aAgendas[iI].iAttitudeChange = 0;
		m_aAgendas[iI].iMaxAttitudeChange = -1;
		m_aAgendas[iI].szAttitudeText = "";
		m_aAgendas[iI].szPediaText = "";
	}
	m_iLiberateAttitudeThreshold = NO_ATTITUDE;
}

void CvLeaderHeadInfo::readTraitWorkshop(CvXMLLoadUtility* pXML)
{
	CvString szAttitude;

	readAgendas(pXML, getType(), m_aAgendas);
	// The attitudes are loaded before the leaders
	pXML->GetChildXmlValByName(szAttitude, "LiberateAttitudeThreshold");
	m_iLiberateAttitudeThreshold = szAttitude.empty() ? NO_ATTITUDE : pXML->FindInInfoClass(szAttitude);
	// The civics, religions and bonuses are loaded before the leaders
	readLeaderPreferences(pXML, "DislikedCivics", "DislikedCivic", "CivicType", m_aPreferences[LEADER_PREFERENCE_CIVIC]);
	readLeaderPreferences(pXML, "DislikedReligions", "DislikedReligion", "ReligionType", m_aPreferences[LEADER_PREFERENCE_RELIGION]);
	readLeaderPreferences(pXML, "BonusPreferences", "BonusPreference", "BonusType", m_aPreferences[LEADER_PREFERENCE_BONUS]);
	pXML->GetChildXmlValByName(m_szStartLeader, "StartLeader");
	if (m_szStartLeader == "NONE")
	{
		m_szStartLeader = "";
	}
}

void CvLeaderHeadInfo::readTraitWorkshop(FDataStreamBase* stream, uint uiClassFlag)
{
	uint uiFlag = uiClassFlag;	// a cache of BtS or of Trait Workshop before 3.0: the flag of the class
	LeaderPreference kPreference;
	int iCount;
	int iI, iJ;

	if (uiClassFlag >= SAVE_FLAG_TRAIT_WORKSHOP_BLOCK)
	{
		stream->Read(&uiFlag);		// flag of the block
	}

	// uiFlag 0: cache written before the preferences existed
	for (iI = 0; iI < NUM_LEADER_PREFERENCE_TYPES; iI++)
	{
		m_aPreferences[iI].clear();
		if (uiFlag > 0)
		{
			stream->Read(&iCount);
			for (iJ = 0; iJ < iCount; iJ++)
			{
				stream->Read(&kPreference.iType);
				stream->Read(&kPreference.iAttitude);
				stream->Read(&kPreference.iValuePercent);
				m_aPreferences[iI].push_back(kPreference);
			}
		}
	}

	// uiFlag < 2: cache written before StartLeader existed
	m_szStartLeader = "";
	if (uiFlag > 1)
	{
		stream->ReadString(m_szStartLeader);
	}

	// uiFlag < 3: cache written before Agendas existed
	initTraitWorkshop();
	if (uiFlag > 2)
	{
		for (iI = 0; iI < NUM_AGENDA_TYPES; iI++)
		{
			stream->Read(&m_aAgendas[iI].iAttitudeChange);
			stream->Read(&m_aAgendas[iI].iMaxAttitudeChange);
			stream->ReadString(m_aAgendas[iI].szAttitudeText);
			stream->ReadString(m_aAgendas[iI].szPediaText);
		}
		stream->Read(&m_iLiberateAttitudeThreshold);
	}
}

void CvLeaderHeadInfo::writeTraitWorkshop(FDataStreamBase* stream)
{
	int iI, iJ;

	uint uiFlag=3;	// 3: Agendas and LiberateAttitudeThreshold, 2: StartLeader, 1: DislikedCivics, DislikedReligions and BonusPreferences (added by Trait Workshop)
	stream->Write(uiFlag);		// flag of the block

	for (iI = 0; iI < NUM_LEADER_PREFERENCE_TYPES; iI++)
	{
		stream->Write((int)m_aPreferences[iI].size());
		for (iJ = 0; iJ < (int)m_aPreferences[iI].size(); iJ++)
		{
			stream->Write(m_aPreferences[iI][iJ].iType);
			stream->Write(m_aPreferences[iI][iJ].iAttitude);
			stream->Write(m_aPreferences[iI][iJ].iValuePercent);
		}
	}

	stream->WriteString(m_szStartLeader);
	for (iI = 0; iI < NUM_AGENDA_TYPES; iI++)
	{
		stream->Write(m_aAgendas[iI].iAttitudeChange);
		stream->Write(m_aAgendas[iI].iMaxAttitudeChange);
		stream->WriteString(m_aAgendas[iI].szAttitudeText);
		stream->WriteString(m_aAgendas[iI].szPediaText);
	}
	stream->Write(m_iLiberateAttitudeThreshold);
}

// --- CvBonusInfo

void CvBonusInfo::initTraitWorkshop()
{
	m_bModifierPerBonus = false;
	m_iGreatPeopleRateModifier = 0;
	m_iMaintenanceModifier = 0;
	m_iHealChange = 0;
	m_iHealChangeEnemy = 0;
	m_iDiscoverRandModifier = 0;
	m_iFreePromotion = NO_PROMOTION;
	m_iWanderTurns = 0;
	m_iWanderRange = 0;
	m_iWanderSettleBonus = NO_BONUS;
	m_bWanderStopTerritory = false;
	m_bWanderStopUnit = false;
	m_bWanderStopImprovement = false;
	m_piYieldModifier = NULL;
	m_piCommerceModifier = NULL;
}

void CvBonusInfo::uninitTraitWorkshop()
{
	SAFE_DELETE_ARRAY(m_piYieldModifier);
	SAFE_DELETE_ARRAY(m_piCommerceModifier);
}

void CvBonusInfo::readTraitWorkshop(CvXMLLoadUtility* pXML)
{
	CvString szTextVal;

	// PrereqOrTraits (added by Trait Workshop): the traits are loaded before the bonuses
	readPrereqOrTraits(pXML, m_aiPrereqOrTraits);

	// The effects of FFH2 (added by Trait Workshop). The promotions are loaded before the bonuses
	pXML->GetChildXmlValByName(&m_bModifierPerBonus, "bModifierPerBonus");
	pXML->GetChildXmlValByName(&m_iGreatPeopleRateModifier, "iGreatPeopleRateModifier");
	pXML->GetChildXmlValByName(&m_iMaintenanceModifier, "iMaintenanceModifier");
	pXML->GetChildXmlValByName(&m_iHealChange, "iHealChange");
	pXML->GetChildXmlValByName(&m_iHealChangeEnemy, "iHealChangeEnemy");
	pXML->GetChildXmlValByName(&m_iDiscoverRandModifier, "iDiscoverRandModifier");
	pXML->GetChildXmlValByName(szTextVal, "FreePromotion");
	m_iFreePromotion = pXML->FindInInfoClass(szTextVal);
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "YieldModifiers"))
	{
		pXML->SetYields(&m_piYieldModifier);
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	else
	{
		pXML->InitList(&m_piYieldModifier, NUM_YIELD_TYPES);
	}
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "CommerceModifiers"))
	{
		pXML->SetCommerce(&m_piCommerceModifier);
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	else
	{
		pXML->InitList(&m_piCommerceModifier, NUM_COMMERCE_TYPES);
	}

	// Wandering bonuses (added by Trait Workshop). SettleBonus must come earlier in the file than this bonus
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Wander"))
	{
		pXML->GetChildXmlValByName(&m_iWanderTurns, "iTurns");
		pXML->GetChildXmlValByName(&m_iWanderRange, "iRange");
		pXML->GetChildXmlValByName(szTextVal, "SettleBonus");
		m_iWanderSettleBonus = pXML->FindInInfoClass(szTextVal);
		pXML->GetChildXmlValByName(&m_bWanderStopTerritory, "bStopTerritory");
		pXML->GetChildXmlValByName(&m_bWanderStopUnit, "bStopUnit");
		pXML->GetChildXmlValByName(&m_bWanderStopImprovement, "bStopImprovement");
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

void CvBonusInfo::readTraitWorkshop(FDataStreamBase* stream, uint uiClassFlag)
{
	uint uiFlag = uiClassFlag;	// a cache of BtS or of Trait Workshop before 3.0: the flag of the class
	if (uiClassFlag >= SAVE_FLAG_TRAIT_WORKSHOP_BLOCK)
	{
		stream->Read(&uiFlag);		// flag of the block
	}

	// uiFlag 0: cache written before PrereqOrTraits existed
	if (uiFlag > 0)
	{
		readPrereqOrTraits(stream, m_aiPrereqOrTraits);
	}
	else
	{
		m_aiPrereqOrTraits.clear();
	}

	// uiFlag < 2: cache written before the effects of FFH2 existed
	m_bModifierPerBonus = false;
	m_iGreatPeopleRateModifier = 0;
	m_iMaintenanceModifier = 0;
	m_iHealChange = 0;
	m_iHealChangeEnemy = 0;
	m_iDiscoverRandModifier = 0;
	m_iFreePromotion = NO_PROMOTION;
	SAFE_DELETE_ARRAY(m_piYieldModifier);
	m_piYieldModifier = new int[NUM_YIELD_TYPES];
	SAFE_DELETE_ARRAY(m_piCommerceModifier);
	m_piCommerceModifier = new int[NUM_COMMERCE_TYPES];
	if (uiFlag > 1)
	{
		stream->Read(&m_bModifierPerBonus);
		stream->Read(&m_iGreatPeopleRateModifier);
		stream->Read(&m_iMaintenanceModifier);
		stream->Read(&m_iHealChange);
		stream->Read(&m_iHealChangeEnemy);
		stream->Read(&m_iDiscoverRandModifier);
		stream->Read(&m_iFreePromotion);
		stream->Read(NUM_YIELD_TYPES, m_piYieldModifier);
		stream->Read(NUM_COMMERCE_TYPES, m_piCommerceModifier);
	}
	else
	{
		int iI;
		for (iI = 0; iI < NUM_YIELD_TYPES; iI++)
		{
			m_piYieldModifier[iI] = 0;
		}
		for (iI = 0; iI < NUM_COMMERCE_TYPES; iI++)
		{
			m_piCommerceModifier[iI] = 0;
		}
	}
	if (uiFlag > 2)
	{
		stream->Read(&m_iWanderTurns);
		stream->Read(&m_iWanderRange);
		stream->Read(&m_iWanderSettleBonus);
		stream->Read(&m_bWanderStopTerritory);
		stream->Read(&m_bWanderStopUnit);
		stream->Read(&m_bWanderStopImprovement);
	}
}

void CvBonusInfo::writeTraitWorkshop(FDataStreamBase* stream)
{
	uint uiFlag=3;	// 1: PrereqOrTraits, 2: the effects of FFH2, 3: wandering (added by Trait Workshop)
	stream->Write(uiFlag);		// flag of the block

	writePrereqOrTraits(stream, m_aiPrereqOrTraits);
	stream->Write(m_bModifierPerBonus);
	stream->Write(m_iGreatPeopleRateModifier);
	stream->Write(m_iMaintenanceModifier);
	stream->Write(m_iHealChange);
	stream->Write(m_iHealChangeEnemy);
	stream->Write(m_iDiscoverRandModifier);
	stream->Write(m_iFreePromotion);
	stream->Write(NUM_YIELD_TYPES, m_piYieldModifier);
	stream->Write(NUM_COMMERCE_TYPES, m_piCommerceModifier);
	stream->Write(m_iWanderTurns);
	stream->Write(m_iWanderRange);
	stream->Write(m_iWanderSettleBonus);
	stream->Write(m_bWanderStopTerritory);
	stream->Write(m_bWanderStopUnit);
	stream->Write(m_bWanderStopImprovement);
}

// --- CvVoteInfo

void CvVoteInfo::initTraitWorkshop()
{
	m_bExcommunicate = false;
	m_iExcommunicationAnarchyTurns = 0;
	m_iExcommunicationUnhappiness = 0;
	m_iExcommunicationAttitudeChange = 0;
	m_iExcommunicationDecayTurns = 0;
	m_bExcommunicationStopTrading = false;
	m_bCrusade = false;
	m_bCrusadeNoStateReligion = false;
	m_iCrusadeTurns = 0;
	m_bCrusadeNoPeace = false;
	m_iCrusadePromotion = NO_PROMOTION;
	m_iCrusadeAttitudeChange = 0;
	m_iCrusadeAttitudeThreshold = ATTITUDE_CAUTIOUS;
	m_iCrusadeDefyMemoryCount = 0;
	m_bCrusadeSecretaryGeneralNoWar = false;
	m_iCrusadeCooldownTurns = 0;
	m_bCrusadeEndOnConversion = false;
	m_bLaw = false;
	m_iLawRepealThreshold = 0;
	m_bLawFreeSeas = false;
	m_bLawNoNewWars = false;
	m_bLawNoNewVassals = false;
	m_bLawNoSpyMissions = false;
	m_bLawNoHiddenNationality = false;
}

void CvVoteInfo::readTraitWorkshop(CvXMLLoadUtility* pXML)
{
	// Excommunication (added by Trait Workshop): iAnarchyTurns, iUnhappiness, iAttitudeChange, iDecayTurns, bStopTrading
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Excommunication"))
	{
		m_bExcommunicate = true;
		pXML->GetChildXmlValByName(&m_iExcommunicationAnarchyTurns, "iAnarchyTurns");
		pXML->GetChildXmlValByName(&m_iExcommunicationUnhappiness, "iUnhappiness");
		pXML->GetChildXmlValByName(&m_iExcommunicationAttitudeChange, "iAttitudeChange");
		pXML->GetChildXmlValByName(&m_iExcommunicationDecayTurns, "iDecayTurns");
		pXML->GetChildXmlValByName(&m_bExcommunicationStopTrading, "bStopTrading");
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	// Crusade (added by Trait Workshop; the promotions, the attitudes and the traits are loaded before the votes)
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Crusade"))
	{
		CvString szTextVal;

		m_bCrusade = true;
		pXML->GetChildXmlValByName(&m_bCrusadeNoStateReligion, "bNoStateReligion");
		pXML->GetChildXmlValByName(&m_iCrusadeTurns, "iTurns");
		pXML->GetChildXmlValByName(&m_bCrusadeNoPeace, "bNoPeace");
		pXML->GetChildXmlValByName(szTextVal, "PromotionType");
		m_iCrusadePromotion = szTextVal.empty() ? NO_PROMOTION : pXML->FindInInfoClass(szTextVal);
		pXML->GetChildXmlValByName(&m_iCrusadeAttitudeChange, "iAttitudeChange");
		szTextVal.clear();
		pXML->GetChildXmlValByName(szTextVal, "AttitudeThreshold");
		m_iCrusadeAttitudeThreshold = szTextVal.empty() ? ATTITUDE_CAUTIOUS : pXML->FindInInfoClass(szTextVal);
		pXML->GetChildXmlValByName(&m_iCrusadeDefyMemoryCount, "iDefyMemoryCount");
		pXML->GetChildXmlValByName(&m_bCrusadeSecretaryGeneralNoWar, "bSecretaryGeneralNoWar");
		pXML->GetChildXmlValByName(&m_iCrusadeCooldownTurns, "iCooldownTurns");
		readTypeList(pXML, "CrusaderTraits", m_aiCrusaderTraits);
		readTypeList(pXML, "TargetTraits", m_aiCrusadeTargetTraits);
		pXML->GetChildXmlValByName(&m_bCrusadeEndOnConversion, "bEndOnConversion");
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	// Law (added by Trait Workshop; the game options are loaded before the votes). Without iRepealThreshold, as many votes repeal
	// the law as make it
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Law"))
	{
		m_bLaw = true;
		pXML->GetChildXmlValByName(&m_iLawRepealThreshold, "iRepealThreshold", m_iPopulationThreshold);
		readTypeList(pXML, "GameOptions", m_aiLawGameOptions);
		pXML->GetChildXmlValByName(&m_bLawFreeSeas, "bFreeSeas");
		pXML->GetChildXmlValByName(&m_bLawNoNewWars, "bNoNewWars");
		pXML->GetChildXmlValByName(&m_bLawNoNewVassals, "bNoNewVassals");
		pXML->GetChildXmlValByName(&m_bLawNoSpyMissions, "bNoSpyMissions");
		pXML->GetChildXmlValByName(&m_bLawNoHiddenNationality, "bNoHiddenNationality");
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	// PrereqOrTraits (added by Trait Workshop; the traits are loaded before the votes)
	readPrereqOrTraits(pXML, m_aiPrereqOrTraits);
}

// --- CvProjectInfo

void CvProjectInfo::initTraitWorkshop()
{
	m_iAIWeight = 0;
	m_iRelocateDirection = NO_DIRECTION;
	m_bPrereqHolyCity = false;
	m_iStockPerEra = 0;
	m_iCostGrowthPercent = 0;
}

void CvProjectInfo::readTraitWorkshop(CvXMLLoadUtility* pXML)
{
	CvString szTextVal;

	// Python hooks and Actions (added by Trait Workshop)
	m_kEvents.read(pXML, ACTION_OWNER_PROJECT);
	pXML->GetChildXmlValByName(&m_iAIWeight, "iAIWeight");	// added by Trait Workshop

	// PrereqOrTechs and PrereqOrTraits (added by Trait Workshop): the techs and the traits are loaded before the projects
	readTypeList(pXML, "PrereqOrTechs", m_aiPrereqOrTechs);
	readPrereqOrTraits(pXML, m_aiPrereqOrTraits);

	pXML->GetChildXmlValByName(&m_bPrereqHolyCity, "bPrereqHolyCity");	// added by Trait Workshop
	pXML->GetChildXmlValByName(&m_iStockPerEra, "iStockPerEra");	// added by Trait Workshop
	pXML->GetChildXmlValByName(&m_iCostGrowthPercent, "iCostGrowthPercent");	// added by Trait Workshop

	// RelocateDirection (added by Trait Workshop): one of the eight DIRECTION_* of GlobalTypes.xml
	pXML->GetChildXmlValByName(szTextVal, "RelocateDirection");
	m_iRelocateDirection = NO_DIRECTION;
	if (szTextVal.GetLength() > 0 && szTextVal != "NONE")
	{
		m_iRelocateDirection = GC.getTypesEnum(szTextVal);
		if (m_iRelocateDirection < 0 || m_iRelocateDirection >= NUM_DIRECTION_TYPES)
		{
			FAssertMsg(false, "RelocateDirection must be one of the DIRECTION_* types");
			m_iRelocateDirection = NO_DIRECTION;
		}
	}
}

// --- CvEventTriggerInfo

void CvEventTriggerInfo::initTraitWorkshop()
{
	m_bNoIgnore = false;
}

void CvEventTriggerInfo::readTraitWorkshop(CvXMLLoadUtility* pXML)
{
	// PrereqOrTraits, bNoIgnore (added by Trait Workshop)
	readPrereqOrTraits(pXML, m_aiPrereqOrTraits);
	pXML->GetChildXmlValByName(&m_bNoIgnore, "bNoIgnore");
}

void CvEventTriggerInfo::readTraitWorkshop(FDataStreamBase* stream, uint uiClassFlag)
{
	uint uiFlag = uiClassFlag;	// a cache of BtS or of Trait Workshop before 3.0: the flag of the class
	if (uiClassFlag >= SAVE_FLAG_TRAIT_WORKSHOP_BLOCK)
	{
		stream->Read(&uiFlag);		// flag of the block
	}

	// uiFlag 0: cache written before PrereqOrTraits existed
	if (uiFlag > 0)
	{
		readPrereqOrTraits(stream, m_aiPrereqOrTraits);
	}
	else
	{
		m_aiPrereqOrTraits.clear();
	}

	// uiFlag < 2: cache written before bNoIgnore existed (added by Trait Workshop)
	m_bNoIgnore = false;
	if (uiFlag > 1)
	{
		stream->Read(&m_bNoIgnore);
	}
}

void CvEventTriggerInfo::writeTraitWorkshop(FDataStreamBase* stream)
{
	uint uiFlag=2;	// 1: PrereqOrTraits, 2: bNoIgnore (added by Trait Workshop)
	stream->Write(uiFlag);		// flag of the block

	writePrereqOrTraits(stream, m_aiPrereqOrTraits);
	stream->Write(m_bNoIgnore);
}

// --- CvEspionageMissionInfo

void CvEspionageMissionInfo::initTraitWorkshop()
{
	m_bKillGreatPerson = false;
	m_bKidnapGreatPerson = false;
	m_bSwitchAnyCivic = false;
	m_bSwitchAnyReligion = false;
	m_bSwitchNoReligion = false;
	m_bSeeWonderProduction = false;
	m_bSeeWarPlans = false;
	m_bSeeHiddenAttitude = false;
	m_bBuyCityNoCapital = false;
	m_bBuyCityArmy = false;
	m_iBuyCityCostPerPopulation = 0;
	m_iBuyCityCostPerDefender = 0;
}

void CvEspionageMissionInfo::readTraitWorkshop(CvXMLLoadUtility* pXML)
{
	// Added by Trait Workshop. The traits and the resources are loaded before the espionage missions
	readPrereqOrTraits(pXML, m_aiPrereqOrTraits);
	readTypeList(pXML, "DisableTraits", m_aiDisableTraits);
	pXML->GetChildXmlValByName(&m_bKillGreatPerson, "bKillGreatPerson");
	pXML->GetChildXmlValByName(&m_bKidnapGreatPerson, "bKidnapGreatPerson");
	pXML->GetChildXmlValByName(&m_bSwitchAnyCivic, "bSwitchAnyCivic");
	pXML->GetChildXmlValByName(&m_bSwitchAnyReligion, "bSwitchAnyReligion");
	pXML->GetChildXmlValByName(&m_bSwitchNoReligion, "bSwitchNoReligion");
	pXML->GetChildXmlValByName(&m_bSeeWonderProduction, "bSeeWonderProduction");
	pXML->GetChildXmlValByName(&m_bSeeWarPlans, "bSeeWarPlans");
	pXML->GetChildXmlValByName(&m_bSeeHiddenAttitude, "bSeeHiddenAttitude");
	readTypeList(pXML, "SmuggleBonuses", m_aiSmuggleBonuses);

	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "BuyCity"))
	{
		pXML->GetChildXmlValByName(&m_bBuyCityNoCapital, "bNoCapital");
		pXML->GetChildXmlValByName(&m_bBuyCityArmy, "bArmy");
		pXML->GetChildXmlValByName(&m_iBuyCityCostPerPopulation, "iCostPerPopulation");
		pXML->GetChildXmlValByName(&m_iBuyCityCostPerDefender, "iCostPerDefender");

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}


// --- CvProcessInfo

void CvProcessInfo::initTraitWorkshop()
{
	m_iProductionTransferPercent = 0;
	m_bProductionTransferTradeNetwork = false;
}

void CvProcessInfo::readTraitWorkshop(CvXMLLoadUtility* pXML)
{
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "ProductionTransfer"))
	{
		pXML->GetChildXmlValByName(&m_iProductionTransferPercent, "iPercent");
		readTypeValueList(pXML, "TechPercents", "TechPercent", "TechType", "iPercent", GC.getNumTechInfos(), m_aiProductionTransferTechPercent);
		pXML->GetChildXmlValByName(&m_bProductionTransferTradeNetwork, "bTradeNetwork");
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}
