// CvSpellInfo.cpp (added by Trait Workshop)
//
// CvSpellInfo, the spells of the units (CIV4SpellInfos.xml, as the spells of FFH2, with the same tag names), moved out of
// CvInfos.cpp. What the spells do is in CvSpells.cpp.

#include "CvGameCoreDLL.h"
#include "CvInfos.h"
#include "CvGlobals.h"
#include "CvArtFileMgr.h"
#include "CvXMLLoadUtility.h"
#include "CvDLLXMLIFaceBase.h"
#include "CvGameTextMgr.h"
#include "CvGameCoreUtils.h"
#include "CvInfosReadUtils.h"

CvSpellInfo::~CvSpellInfo()
{
}

CvSpellInfo::CvSpellInfo() :
m_iPromotionPrereq1(NO_PROMOTION),
m_iPromotionPrereq2(NO_PROMOTION),
m_iUnitPrereq(NO_UNIT),
m_iUnitClassPrereq(NO_UNITCLASS),
m_iUnitCombatPrereq(NO_UNITCOMBAT),
m_iTechPrereq(NO_TECH),
m_iCivilizationPrereq(NO_CIVILIZATION),
m_iCasterMinLevel(0),
m_iUnitInStackPrereq(NO_UNIT),
m_iBuildingPrereq(NO_BUILDING),
m_iBuildingClassOwnedPrereq(NO_BUILDINGCLASS),
m_iCorporationPrereq(NO_CORPORATION),
m_iFeatureOrPrereq1(NO_FEATURE),
m_iFeatureOrPrereq2(NO_FEATURE),
m_iImprovementPrereq(NO_IMPROVEMENT),
m_iPromotionInStackPrereq(NO_PROMOTION),
m_iStateReligionPrereq(NO_RELIGION),
m_iCost(0),
m_iAddPromotionType1(NO_PROMOTION),
m_iAddPromotionType2(NO_PROMOTION),
m_iAddPromotionType3(NO_PROMOTION),
m_iRemovePromotionType1(NO_PROMOTION),
m_iRemovePromotionType2(NO_PROMOTION),
m_iRemovePromotionType3(NO_PROMOTION),
m_iConvertUnitType(NO_UNIT),
m_iCreateBuildingType(NO_BUILDING),
m_iCreateFeatureType(NO_FEATURE),
m_iCreateImprovementType(NO_IMPROVEMENT),
m_iSpreadReligion(NO_RELIGION),
m_iChangePopulation(0),
m_iEffect(NO_EFFECT),
m_iRange(0),
m_iDamage(0),
m_iDamageLimit(100),
m_iImmobileTurns(0),
m_iCreateUnitType(NO_UNIT),
m_iCreateUnitNum(1),
m_iCreateUnitPromotion(NO_PROMOTION),
m_iDelay(0),
m_iMiscastChance(0),
m_iAIWeight(0),
m_bImmuneTeam(false),
m_bImmuneEnemy(false),
m_bImmuneFlying(false),
m_bPermanentUnitCreate(false),
m_bCopyCastersPromotions(false),
m_bCasterNoDuration(false),
m_bGlobal(false),
m_bAllowAI(false),
m_bAdjacentToWaterOnly(false),
m_bBuffCasterOnly(false),
m_bSacrificeCaster(false),
m_bRemoveHasCasted(false),
m_iCommandType(NO_COMMAND),
m_bInCityOnly(false),
m_bInBordersOnly(false),
m_bHasCasted(false),
m_bIgnoreHasCasted(false),
m_bDisplayWhenDisabled(false)
{
}

int CvSpellInfo::getPromotionPrereq1() const
{
	return m_iPromotionPrereq1;
}

int CvSpellInfo::getPromotionPrereq2() const
{
	return m_iPromotionPrereq2;
}

int CvSpellInfo::getUnitPrereq() const
{
	return m_iUnitPrereq;
}

int CvSpellInfo::getUnitClassPrereq() const
{
	return m_iUnitClassPrereq;
}

int CvSpellInfo::getUnitCombatPrereq() const
{
	return m_iUnitCombatPrereq;
}

int CvSpellInfo::getTechPrereq() const
{
	return m_iTechPrereq;
}

int CvSpellInfo::getCivilizationPrereq() const
{
	return m_iCivilizationPrereq;
}

int CvSpellInfo::getCasterMinLevel() const
{
	return m_iCasterMinLevel;
}

int CvSpellInfo::getUnitInStackPrereq() const
{
	return m_iUnitInStackPrereq;
}

int CvSpellInfo::getBuildingPrereq() const
{
	return m_iBuildingPrereq;
}

int CvSpellInfo::getBuildingClassOwnedPrereq() const
{
	return m_iBuildingClassOwnedPrereq;
}

int CvSpellInfo::getCorporationPrereq() const
{
	return m_iCorporationPrereq;
}

int CvSpellInfo::getFeatureOrPrereq1() const
{
	return m_iFeatureOrPrereq1;
}

int CvSpellInfo::getFeatureOrPrereq2() const
{
	return m_iFeatureOrPrereq2;
}

int CvSpellInfo::getImprovementPrereq() const
{
	return m_iImprovementPrereq;
}

int CvSpellInfo::getPromotionInStackPrereq() const
{
	return m_iPromotionInStackPrereq;
}

int CvSpellInfo::getStateReligionPrereq() const
{
	return m_iStateReligionPrereq;
}

bool CvSpellInfo::isInCityOnly() const
{
	return m_bInCityOnly;
}

bool CvSpellInfo::isInBordersOnly() const
{
	return m_bInBordersOnly;
}

bool CvSpellInfo::isHasCasted() const
{
	return m_bHasCasted;
}

bool CvSpellInfo::isIgnoreHasCasted() const
{
	return m_bIgnoreHasCasted;
}

bool CvSpellInfo::isDisplayWhenDisabled() const
{
	return m_bDisplayWhenDisabled;
}

bool CvSpellInfo::isAdjacentToWaterOnly() const
{
	return m_bAdjacentToWaterOnly;
}

bool CvSpellInfo::isBuffCasterOnly() const
{
	return m_bBuffCasterOnly;
}

bool CvSpellInfo::isSacrificeCaster() const
{
	return m_bSacrificeCaster;
}

bool CvSpellInfo::isRemoveHasCasted() const
{
	return m_bRemoveHasCasted;
}

int CvSpellInfo::getCost() const
{
	return m_iCost;
}

int CvSpellInfo::getAddPromotionType1() const
{
	return m_iAddPromotionType1;
}

int CvSpellInfo::getAddPromotionType2() const
{
	return m_iAddPromotionType2;
}

int CvSpellInfo::getAddPromotionType3() const
{
	return m_iAddPromotionType3;
}

int CvSpellInfo::getRemovePromotionType1() const
{
	return m_iRemovePromotionType1;
}

int CvSpellInfo::getRemovePromotionType2() const
{
	return m_iRemovePromotionType2;
}

int CvSpellInfo::getRemovePromotionType3() const
{
	return m_iRemovePromotionType3;
}

int CvSpellInfo::getConvertUnitType() const
{
	return m_iConvertUnitType;
}

int CvSpellInfo::getCreateBuildingType() const
{
	return m_iCreateBuildingType;
}

int CvSpellInfo::getCreateFeatureType() const
{
	return m_iCreateFeatureType;
}

int CvSpellInfo::getCreateImprovementType() const
{
	return m_iCreateImprovementType;
}

int CvSpellInfo::getSpreadReligion() const
{
	return m_iSpreadReligion;
}

int CvSpellInfo::getChangePopulation() const
{
	return m_iChangePopulation;
}

int CvSpellInfo::getEffect() const
{
	return m_iEffect;
}

const TCHAR* CvSpellInfo::getSound() const
{
	return m_szSound;
}

int CvSpellInfo::getRange() const
{
	return m_iRange;
}

int CvSpellInfo::getDamage() const
{
	return m_iDamage;
}

int CvSpellInfo::getDamageLimit() const
{
	return m_iDamageLimit;
}

int CvSpellInfo::getImmobileTurns() const
{
	return m_iImmobileTurns;
}

bool CvSpellInfo::isImmuneTeam() const
{
	return m_bImmuneTeam;
}

bool CvSpellInfo::isImmuneEnemy() const
{
	return m_bImmuneEnemy;
}

bool CvSpellInfo::isImmuneFlying() const
{
	return m_bImmuneFlying;
}

int CvSpellInfo::getCreateUnitType() const
{
	return m_iCreateUnitType;
}

int CvSpellInfo::getCreateUnitNum() const
{
	return m_iCreateUnitNum;
}

int CvSpellInfo::getCreateUnitPromotion() const
{
	return m_iCreateUnitPromotion;
}

int CvSpellInfo::getDelay() const
{
	return m_iDelay;
}

int CvSpellInfo::getMiscastChance() const
{
	return m_iMiscastChance;
}

bool CvSpellInfo::isPermanentUnitCreate() const
{
	return m_bPermanentUnitCreate;
}

bool CvSpellInfo::isCopyCastersPromotions() const
{
	return m_bCopyCastersPromotions;
}

bool CvSpellInfo::isCasterNoDuration() const
{
	return m_bCasterNoDuration;
}

bool CvSpellInfo::isGlobal() const
{
	return m_bGlobal;
}

const TCHAR* CvSpellInfo::getPyMiscast() const
{
	return m_szPyMiscast;
}

int CvSpellInfo::getAIWeight() const
{
	return m_iAIWeight;
}

bool CvSpellInfo::isAllowAI() const
{
	return m_bAllowAI;
}

const TCHAR* CvSpellInfo::getPyRequirement() const
{
	return m_szPyRequirement;
}

const TCHAR* CvSpellInfo::getPyResult() const
{
	return m_szPyResult;
}

int CvSpellInfo::getCommandType() const
{
	return m_iCommandType;
}

void CvSpellInfo::setCommandType(int iNewType)
{
	m_iCommandType = iNewType;
}

bool CvSpellInfo::read(CvXMLLoadUtility* pXML)
{
	CvString szTextVal;

	if (!CvHotkeyInfo::read(pXML))
	{
		return false;
	}

	pXML->GetChildXmlValByName(szTextVal, "PromotionPrereq1");
	m_iPromotionPrereq1 = pXML->FindInInfoClass(szTextVal);

	pXML->GetChildXmlValByName(szTextVal, "PromotionPrereq2");
	m_iPromotionPrereq2 = pXML->FindInInfoClass(szTextVal);

	pXML->GetChildXmlValByName(szTextVal, "UnitPrereq");
	m_iUnitPrereq = pXML->FindInInfoClass(szTextVal);

	pXML->GetChildXmlValByName(szTextVal, "UnitClassPrereq");
	m_iUnitClassPrereq = pXML->FindInInfoClass(szTextVal);

	pXML->GetChildXmlValByName(szTextVal, "UnitCombatPrereq");
	m_iUnitCombatPrereq = pXML->FindInInfoClass(szTextVal);

	pXML->GetChildXmlValByName(szTextVal, "TechPrereq");
	m_iTechPrereq = pXML->FindInInfoClass(szTextVal);

	pXML->GetChildXmlValByName(szTextVal, "CivilizationPrereq");
	m_iCivilizationPrereq = pXML->FindInInfoClass(szTextVal);

	pXML->GetChildXmlValByName(&m_iCasterMinLevel, "iCasterMinLevel");
	pXML->GetChildXmlValByName(&m_bInCityOnly, "bInCityOnly");
	pXML->GetChildXmlValByName(&m_bInBordersOnly, "bInBordersOnly");
	pXML->GetChildXmlValByName(&m_bHasCasted, "bHasCasted");
	pXML->GetChildXmlValByName(&m_bIgnoreHasCasted, "bIgnoreHasCasted");
	pXML->GetChildXmlValByName(&m_bDisplayWhenDisabled, "bDisplayWhenDisabled");

	pXML->GetChildXmlValByName(szTextVal, "UnitInStackPrereq");
	m_iUnitInStackPrereq = pXML->FindInInfoClass(szTextVal);

	pXML->GetChildXmlValByName(szTextVal, "BuildingPrereq");
	m_iBuildingPrereq = pXML->FindInInfoClass(szTextVal);

	pXML->GetChildXmlValByName(szTextVal, "BuildingClassOwnedPrereq");
	m_iBuildingClassOwnedPrereq = pXML->FindInInfoClass(szTextVal);

	pXML->GetChildXmlValByName(szTextVal, "CorporationPrereq");
	m_iCorporationPrereq = pXML->FindInInfoClass(szTextVal);

	pXML->GetChildXmlValByName(szTextVal, "FeatureOrPrereq1");
	m_iFeatureOrPrereq1 = pXML->FindInInfoClass(szTextVal);

	pXML->GetChildXmlValByName(szTextVal, "FeatureOrPrereq2");
	m_iFeatureOrPrereq2 = pXML->FindInInfoClass(szTextVal);

	pXML->GetChildXmlValByName(szTextVal, "ImprovementPrereq");
	m_iImprovementPrereq = pXML->FindInInfoClass(szTextVal);

	pXML->GetChildXmlValByName(szTextVal, "PromotionInStackPrereq");
	m_iPromotionInStackPrereq = pXML->FindInInfoClass(szTextVal);

	pXML->GetChildXmlValByName(szTextVal, "StateReligionPrereq");
	m_iStateReligionPrereq = pXML->FindInInfoClass(szTextVal);

	pXML->GetChildXmlValByName(szTextVal, "AddPromotionType1");
	m_iAddPromotionType1 = pXML->FindInInfoClass(szTextVal);

	pXML->GetChildXmlValByName(szTextVal, "AddPromotionType2");
	m_iAddPromotionType2 = pXML->FindInInfoClass(szTextVal);

	pXML->GetChildXmlValByName(szTextVal, "AddPromotionType3");
	m_iAddPromotionType3 = pXML->FindInInfoClass(szTextVal);

	pXML->GetChildXmlValByName(szTextVal, "RemovePromotionType1");
	m_iRemovePromotionType1 = pXML->FindInInfoClass(szTextVal);

	pXML->GetChildXmlValByName(szTextVal, "RemovePromotionType2");
	m_iRemovePromotionType2 = pXML->FindInInfoClass(szTextVal);

	pXML->GetChildXmlValByName(szTextVal, "RemovePromotionType3");
	m_iRemovePromotionType3 = pXML->FindInInfoClass(szTextVal);

	pXML->GetChildXmlValByName(szTextVal, "ConvertUnitType");
	m_iConvertUnitType = pXML->FindInInfoClass(szTextVal);

	pXML->GetChildXmlValByName(szTextVal, "CreateBuildingType");
	m_iCreateBuildingType = pXML->FindInInfoClass(szTextVal);

	pXML->GetChildXmlValByName(szTextVal, "CreateFeatureType");
	m_iCreateFeatureType = pXML->FindInInfoClass(szTextVal);

	pXML->GetChildXmlValByName(szTextVal, "CreateImprovementType");
	m_iCreateImprovementType = pXML->FindInInfoClass(szTextVal);

	pXML->GetChildXmlValByName(szTextVal, "SpreadReligion");
	m_iSpreadReligion = pXML->FindInInfoClass(szTextVal);

	pXML->GetChildXmlValByName(szTextVal, "Effect");
	m_iEffect = pXML->FindInInfoClass(szTextVal);

	pXML->GetChildXmlValByName(&m_iCost, "iCost");
	pXML->GetChildXmlValByName(&m_iChangePopulation, "iChangePopulation");
	pXML->GetChildXmlValByName(&m_bAdjacentToWaterOnly, "bAdjacentToWaterOnly");
	pXML->GetChildXmlValByName(&m_bBuffCasterOnly, "bBuffCasterOnly");
	pXML->GetChildXmlValByName(&m_bSacrificeCaster, "bSacrificeCaster");
	pXML->GetChildXmlValByName(&m_bRemoveHasCasted, "bRemoveHasCasted");
	pXML->GetChildXmlValByName(m_szSound, "Sound");

	pXML->GetChildXmlValByName(&m_iRange, "iRange");
	pXML->GetChildXmlValByName(&m_iDamage, "iDamage");
	pXML->GetChildXmlValByName(&m_iDamageLimit, "iDamageLimit", 100);
	pXML->GetChildXmlValByName(&m_iImmobileTurns, "iImmobileTurns");
	pXML->GetChildXmlValByName(&m_bImmuneTeam, "bImmuneTeam");
	pXML->GetChildXmlValByName(&m_bImmuneEnemy, "bImmuneEnemy");
	pXML->GetChildXmlValByName(&m_bImmuneFlying, "bImmuneFlying");

	pXML->GetChildXmlValByName(szTextVal, "CreateUnitType");
	m_iCreateUnitType = pXML->FindInInfoClass(szTextVal);

	pXML->GetChildXmlValByName(szTextVal, "CreateUnitPromotion");
	m_iCreateUnitPromotion = pXML->FindInInfoClass(szTextVal);

	// 1 if omitted (Trait Workshop; 0 in FFH2, where every summon writes it)
	pXML->GetChildXmlValByName(&m_iCreateUnitNum, "iCreateUnitNum", 1);
	pXML->GetChildXmlValByName(&m_bPermanentUnitCreate, "bPermanentUnitCreate");
	pXML->GetChildXmlValByName(&m_bCopyCastersPromotions, "bCopyCastersPromotions");
	pXML->GetChildXmlValByName(&m_bCasterNoDuration, "bCasterNoDuration");
	pXML->GetChildXmlValByName(&m_bGlobal, "bGlobal");
	pXML->GetChildXmlValByName(&m_iDelay, "iDelay");
	pXML->GetChildXmlValByName(&m_iMiscastChance, "iMiscastChance");

	pXML->GetChildXmlValByName(m_szPyRequirement, "PyRequirement");
	pXML->GetChildXmlValByName(m_szPyResult, "PyResult");
	pXML->GetChildXmlValByName(m_szPyMiscast, "PyMiscast");

	pXML->GetChildXmlValByName(&m_bAllowAI, "bAllowAI");
	pXML->GetChildXmlValByName(&m_iAIWeight, "iAIWeight");

	return true;
}
