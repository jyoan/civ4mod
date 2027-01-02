// CvInfoTags.cpp (added by Trait Workshop)
//
// The getters and the XML helpers of the tags Trait Workshop added to the info classes of CvInfos.h, moved out of
// CvInfos.cpp. Their default values, the reading from XML and the cache are in CvInfoBlocks.cpp; CvTraitInfo is in
// CvTraitInfo.cpp and CvSpellInfo in CvSpellInfo.cpp.

#include "CvGameCoreDLL.h"
#include "CvInfos.h"
#include "CvGlobals.h"
#include "CvArtFileMgr.h"
#include "CvXMLLoadUtility.h"
#include "CvDLLXMLIFaceBase.h"
#include "CvGameTextMgr.h"
#include "CvGameCoreUtils.h"
#include "CvInfosReadUtils.h"

// iHappiness (added by Trait Workshop): happiness (unhappiness when negative) of the city for each specialist of this type,
// assigned or free (settled great people too). See CvCity::getSpecialistGoodHappiness
int CvSpecialistInfo::getHappiness() const
{
	return m_iHappiness;
}

// iHealth (added by Trait Workshop): health (unhealthiness when negative) of the city for each specialist of this type
int CvSpecialistInfo::getHealth() const
{
	return m_iHealth;
}

// City effects of each specialist of this type in the city, assigned or free (added by Trait Workshop). The values with the
// same names as the building tags work like those of a building (CvCity::processSpecialist)
int CvSpecialistInfo::getYieldModifier(int i) const
{
	FAssertMsg(i < NUM_YIELD_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_piYieldModifier ? m_piYieldModifier[i] : 0;
}

int CvSpecialistInfo::getMaintenanceModifier() const
{
	return m_iMaintenanceModifier;
}

int CvSpecialistInfo::getEspionageDefense() const
{
	return m_iEspionageDefense;
}

int CvSpecialistInfo::getGreatPeopleRateModifier() const
{
	return m_iGreatPeopleRateModifier;
}

int CvSpecialistInfo::getDefense() const
{
	return m_iDefense;
}

int CvSpecialistInfo::getBombardDefense() const
{
	return m_iBombardDefense;
}

// iDomesticGreatGeneralRateModifier: great general points % of the combat in the city radius (CvPlayer::getCityRadiusGreatGeneralRateModifier)
int CvSpecialistInfo::getDomesticGreatGeneralRateModifier() const
{
	return m_iDomesticGreatGeneralRateModifier;
}

// FeatureHappinessChanges: happiness for each plot of the city radius with the feature (CvCity::updateFeatureHappiness)
int CvSpecialistInfo::getFeatureHappinessChange(int i) const
{
	FAssertMsg(i < GC.getNumFeatureInfos(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_aiFeatureHappinessChange.empty() ? 0 : m_aiFeatureHappinessChange[i];
}

// ExtraSpecialistCommerces: commerce for each specialist of the city, assigned or free (CvCity::getSpecialistTypeExtraCommerce)
int CvSpecialistInfo::getExtraSpecialistCommerce(int i) const
{
	FAssertMsg(i < NUM_COMMERCE_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_piExtraSpecialistCommerce ? m_piExtraSpecialistCommerce[i] : 0;
}

// CommerceModifiers: commerce % of the city, like the building tag (CvCity::processSpecialistCityEffects)
int CvSpecialistInfo::getCommerceModifier(int i) const
{
	FAssertMsg(i < NUM_COMMERCE_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_piCommerceModifier ? m_piCommerceModifier[i] : 0;
}

// FreeSpecialistCounts: free specialists in the city, like the building tag. They are not great people: they cannot be
// unsettled, killed or kidnapped (CvCity::getAddedFreeSpecialistCount)
int CvSpecialistInfo::getFreeSpecialistCount(int i) const
{
	FAssertMsg(i < GC.getNumSpecialistInfos(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_aiFreeSpecialistCount.empty() ? 0 : m_aiFreeSpecialistCount[i];
}

bool CvSpecialistInfo::isNoUnhappiness() const
{
	return m_bNoUnhappiness;
}

// bNoAnarchyDisorder: the city keeps working during the anarchy of its owner (CvCity::isDisorder)
bool CvSpecialistInfo::isNoAnarchyDisorder() const
{
	return m_bNoAnarchyDisorder;
}

// bExclusiveSettle: a city can have only one great person settled as a specialist with this flag (CvUnit::canJoin)
bool CvSpecialistInfo::isExclusiveSettle() const
{
	return m_bExclusiveSettle;
}

bool CvSpecialistInfo::isAnyFeatureHappiness() const
{
	return !m_aiFeatureHappinessChange.empty();
}

bool CvSpecialistInfo::isAnyExtraSpecialistCommerce() const
{
	int iI;

	for (iI = 0; iI < NUM_COMMERCE_TYPES; iI++)
	{
		if (getExtraSpecialistCommerce(iI) != 0)
		{
			return true;
		}
	}

	return false;
}

// FeatureHappinessChanges (added by Trait Workshop): the features are loaded after the specialists
bool CvSpecialistInfo::readPass3()
{
	char szMessage[1024];
	int iFeature;
	int i;

	m_aiFeatureHappinessChange.clear();

	for (i = 0; i < (int)m_aszFeatureHappinessTypes.size(); i++)
	{
		iFeature = GC.getInfoTypeForString(m_aszFeatureHappinessTypes[i].GetCString(), true);
		if (iFeature < 0 || iFeature >= GC.getNumFeatureInfos())
		{
			sprintf(szMessage, "Tag: %s in FeatureHappinessChanges of CIV4SpecialistInfos.xml was incorrect", m_aszFeatureHappinessTypes[i].GetCString());
			gDLL->MessageBox(szMessage, "XML Error");
			continue;
		}

		if (m_aiFeatureHappinessChange.empty())
		{
			m_aiFeatureHappinessChange.resize(GC.getNumFeatureInfos(), 0);
		}
		m_aiFeatureHappinessChange[iFeature] += m_aiFeatureHappinessValues[i];
	}

	m_aszFeatureHappinessTypes.clear();
	m_aiFeatureHappinessValues.clear();

	// FreeSpecialistCounts: all the specialists are loaded now. A specialist cannot give itself
	m_aiFreeSpecialistCount.clear();
	for (i = 0; i < (int)m_aszFreeSpecialistTypes.size(); i++)
	{
		int iSpecialist = GC.getInfoTypeForString(m_aszFreeSpecialistTypes[i].GetCString(), true);
		if (iSpecialist < 0 || iSpecialist >= GC.getNumSpecialistInfos() || iSpecialist == GC.getInfoTypeForString(getType(), true))
		{
			sprintf(szMessage, "Tag: %s in FreeSpecialistCounts of CIV4SpecialistInfos.xml was incorrect", m_aszFreeSpecialistTypes[i].GetCString());
			gDLL->MessageBox(szMessage, "XML Error");
			continue;
		}

		if (m_aiFreeSpecialistCount.empty())
		{
			m_aiFreeSpecialistCount.resize(GC.getNumSpecialistInfos(), 0);
		}
		m_aiFreeSpecialistCount[iSpecialist] += m_aiFreeSpecialistValues[i];
	}

	m_aszFreeSpecialistTypes.clear();
	m_aiFreeSpecialistValues.clear();

	return true;
}

// FreeTraits (added by Trait Workshop): the players of the team have the traits while the team has the tech
int CvTechInfo::getNumFreeTraits() const
{
	return (int)m_aiFreeTraits.size();
}

int CvTechInfo::getFreeTraits(int i) const
{
	FAssertMsg(i < getNumFreeTraits(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return (i > -1 && i < getNumFreeTraits()) ? m_aiFreeTraits[i] : -1;
}

const std::vector<int>& CvTechInfo::getFreeTraitsVector() const
{
	return m_aiFreeTraits;
}

// DisableTraits (added by Trait Workshop): for a team with a player of these traits the tech does not exist
int CvTechInfo::getNumDisableTraits() const
{
	return (int)m_aiDisableTraits.size();
}

int CvTechInfo::getDisableTraits(int i) const
{
	FAssertMsg(i < getNumDisableTraits(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return (i > -1 && i < getNumDisableTraits()) ? m_aiDisableTraits[i] : -1;
}

const std::vector<int>& CvTechInfo::getDisableTraitsVector() const
{
	return m_aiDisableTraits;
}

// The Python hooks and the Actions (added by Trait Workshop): CvInfoEvents.h has the events, CvTeam::setHasTech runs them
const CvInfoEvents& CvTechInfo::getEvents() const
{
	return m_kEvents;
}

void CvTechInfo::resolveActions(int iInfo)
{
	m_kEvents.resolveTypes(ACTION_OWNER_TECH, iInfo, getType());
}

const TCHAR* CvTechInfo::getPythonHookByTag(const char* szTag) const
{
	return m_kEvents.getPythonByTag(szTag);
}

int CvTechInfo::getNumActions() const
{
	return m_kEvents.getActions().getNumActions();
}

const TCHAR* CvTechInfo::getActionWhen(int i) const
{
	return m_kEvents.getActions().getWhen(i);
}

const TCHAR* CvTechInfo::getActionPython(int i) const
{
	return m_kEvents.getActions().getPython(i);
}

const TCHAR* CvTechInfo::getActionPyCondition(int i) const
{
	return m_kEvents.getActions().getPyCondition(i);
}

// The traits of a list of the techs (added by Trait Workshop)
static void resolveTechTraitTypes(const std::vector<CvString>& aszTypes, const char* szListTag, std::vector<int>& aiTraits)
{
	char szMessage[1024];
	int iTrait;
	int i;

	aiTraits.clear();

	for (i = 0; i < (int)aszTypes.size(); i++)
	{
		if (aszTypes[i].empty() || aszTypes[i] == "NONE")
		{
			continue;
		}

		iTrait = GC.getInfoTypeForString(aszTypes[i].GetCString(), true);
		if (iTrait < 0 || iTrait >= GC.getNumTraitInfos())
		{
			sprintf(szMessage, "Tag: %s in %s of CIV4TechInfos.xml was incorrect", aszTypes[i].GetCString(), szListTag);
			gDLL->MessageBox(szMessage, "XML Error");
			continue;
		}

		aiTraits.push_back(iTrait);
	}
}

// Traits are loaded after techs (CvXMLLoadUtility::LoadPreMenuGlobals calls this after them, also when the techs come
// from the cache)
bool CvTechInfo::readPass3()
{
	resolveTechTraitTypes(m_aszFreeTraitTypes, "FreeTraits", m_aiFreeTraits);
	resolveTechTraitTypes(m_aszDisableTraitTypes, "DisableTraits", m_aiDisableTraits);

	return true;
}

int CvPromotionInfo::getExpireChance() const
{
	return m_iExpireChance;
}

bool CvPromotionInfo::isRemovedByCombat() const
{
	return m_bRemovedByCombat;
}

int CvPromotionInfo::getPromotionVictory() const
{
	return m_iPromotionVictory;
}

int CvPromotionInfo::getPromotionVictoryChance() const
{
	return m_iPromotionVictoryChance;
}

bool CvPromotionInfo::isRemovedWhenHealed() const
{
	return m_bRemovedWhenHealed;
}

int CvPromotionInfo::getPromotionCombatApply() const
{
	return m_iPromotionCombatApply;
}

int CvPromotionInfo::getPromotionCombatApplyChance() const
{
	return m_iPromotionCombatApplyChance;
}

int CvPromotionInfo::getFreeXPPerTurn() const
{
	return m_iFreeXPPerTurn;
}

int CvPromotionInfo::getFreeXPCap() const
{
	return m_iFreeXPCap;
}

// FreeXP/iTurns (added by Trait Workshop): iPerTurn comes every so many turns (of the normal speed)
int CvPromotionInfo::getFreeXPTurns() const
{
	return m_iFreeXPTurns;
}

int CvPromotionInfo::getGoldFromCombat() const
{
	return m_iGoldFromCombat;
}

int CvPromotionInfo::getCombatCapturePercent() const
{
	return m_iCombatCapturePercent;
}

// CombatSpoils/iBarbarianCapturePercent (added by Trait Workshop): added to iCapturePercent when the defeated unit is a barbarian
int CvPromotionInfo::getBarbarianCapturePercent() const
{
	return m_iBarbarianCapturePercent;
}

// CombatSpoils/CapturePrereqTech (added by Trait Workshop): iCapturePercent works once the team of the unit has the tech
int CvPromotionInfo::getCapturePrereqTech() const
{
	return m_iCapturePrereqTech;
}

// Damage healed when the unit wins a combat (FFH2)
int CvPromotionInfo::getCombatHealPercent() const
{
	return m_iCombatHealPercent;
}

// Chance to enslave the defeated unit, as EnslavedUnitClass or as given for its unit class by EnslavementUnitClasses
int CvPromotionInfo::getEnslavementChance() const
{
	return m_iEnslavementChance;
}

int CvPromotionInfo::getEnslavedUnitClass() const
{
	return m_iEnslavedUnitClass;
}

int CvPromotionInfo::getNumEnslavementUnitClasses() const
{
	return (int)m_aiEnslavementUnitClassType.size();
}

int CvPromotionInfo::getEnslavementUnitClassType(int i) const
{
	FAssertMsg(i < getNumEnslavementUnitClasses(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return (i > -1 && i < getNumEnslavementUnitClasses()) ? m_aiEnslavementUnitClassType[i] : NO_UNITCLASS;
}

int CvPromotionInfo::getEnslavementUnitClassEnslaved(int i) const
{
	FAssertMsg(i < getNumEnslavementUnitClasses(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return (i > -1 && i < getNumEnslavementUnitClasses()) ? m_aiEnslavementUnitClassEnslaved[i] : NO_UNITCLASS;
}

// The unit class a defeated unit of iUnitClass becomes: its entry in EnslavementUnitClasses, or EnslavedUnitClass
int CvPromotionInfo::getEnslavedUnitClassFor(int iUnitClass) const
{
	int iI;

	for (iI = 0; iI < getNumEnslavementUnitClasses(); iI++)
	{
		if (m_aiEnslavementUnitClassType[iI] == iUnitClass)
		{
			return m_aiEnslavementUnitClassEnslaved[iI];
		}
	}

	return m_iEnslavedUnitClass;
}

// Percent of the treasury of the defeated unit's owner taken when the unit wins a combat, up to iCombatGoldStealMax
// (0: no limit)
int CvPromotionInfo::getCombatGoldStealPercent() const
{
	return m_iCombatGoldStealPercent;
}

int CvPromotionInfo::getCombatGoldStealMax() const
{
	return m_iCombatGoldStealMax;
}

// Chance to take one promotion of the defeated unit
int CvPromotionInfo::getCombatPromotionStealChance() const
{
	return m_iCombatPromotionStealChance;
}

// Strength % of the unit on the plots of its owner (FFH2)
int CvPromotionInfo::getNumImpassablePlotPassages() const
{
	return (int)m_aiImpassablePlotPassageDamage.size();
}

int CvPromotionInfo::getImpassablePlotPassageTerrain(int i) const
{
	return (i > -1 && i < getNumImpassablePlotPassages()) ? m_aiImpassablePlotPassageTerrain[i] : -1;
}

int CvPromotionInfo::getImpassablePlotPassageFeature(int i) const
{
	return (i > -1 && i < getNumImpassablePlotPassages()) ? m_aiImpassablePlotPassageFeature[i] : -1;
}

int CvPromotionInfo::getImpassablePlotPassageDamage(int i) const
{
	return (i > -1 && i < getNumImpassablePlotPassages()) ? m_aiImpassablePlotPassageDamage[i] : 0;
}

// Extra moves to enter the plot (added by Trait Workshop)
int CvPromotionInfo::getImpassablePlotPassageMoveCost(int i) const
{
	return (i > -1 && i < getNumImpassablePlotPassages()) ? m_aiImpassablePlotPassageMoveCost[i] : 0;
}

// The unit removes the feature when it enters the plot, as an icebreaker (added by Trait Workshop)
bool CvPromotionInfo::isImpassablePlotPassageRemoveFeature(int i) const
{
	return (i > -1 && i < getNumImpassablePlotPassages()) ? (m_aiImpassablePlotPassageRemoveFeature[i] != 0) : false;
}

// Damage (% of the maximum hit points) each time the unit crosses a river (added by Trait Workshop)
int CvPromotionInfo::getRiverCrossingDamagePercent() const
{
	return m_iRiverCrossingDamagePercent;
}

// The unit keeps its full strength when it is damaged (added by Trait Workshop)
bool CvPromotionInfo::isNoDamagePenalty() const
{
	return m_bNoDamagePenalty;
}

// bAIControl (added by Trait Workshop, as FFH2): the AI moves the unit, also for a human player (CvAIControl.cpp)
bool CvPromotionInfo::isAIControl() const
{
	return m_bAIControl;
}

// The human player picks the reward of the goody huts the unit enters (added by Trait Workshop)
bool CvPromotionInfo::isChooseGoody() const
{
	return m_bChooseGoody;
}

// FeatureSpreads (added by Trait Workshop): at the end of the turn of the unit, each plot in range gets the feature with the chance
int CvPromotionInfo::getNumFeatureSpreads() const
{
	return (int)m_aiFeatureSpreadFeature.size();
}

int CvPromotionInfo::getFeatureSpreadFeature(int i) const
{
	return (i > -1 && i < getNumFeatureSpreads()) ? m_aiFeatureSpreadFeature[i] : -1;
}

int CvPromotionInfo::getFeatureSpreadChance(int i) const
{
	return (i > -1 && i < getNumFeatureSpreads()) ? m_aiFeatureSpreadChance[i] : 0;
}

int CvPromotionInfo::getFeatureSpreadRange(int i) const
{
	return (i > -1 && i < getNumFeatureSpreads()) ? m_aiFeatureSpreadRange[i] : 0;
}

bool CvPromotionInfo::isFeatureSpreadNotOwnPlot(int i) const
{
	return (i > -1 && i < getNumFeatureSpreads()) ? (m_aiFeatureSpreadNotOwnPlot[i] != 0) : false;
}

bool CvPromotionInfo::isFeatureSpreadForce(int i) const
{
	return (i > -1 && i < getNumFeatureSpreads()) ? (m_aiFeatureSpreadForce[i] != 0) : false;
}

// As bHiddenNationality of the units, and always hostile, entering every territory, capturing nothing (added by Trait Workshop,
// as FFH2)
bool CvPromotionInfo::isHiddenNationality() const
{
	return m_bHiddenNationality;
}

int CvPromotionInfo::getBonusAffinity(int iBonus) const
{
	return ((iBonus > -1) && (iBonus < (int)m_aiBonusAffinity.size())) ? m_aiBonusAffinity[iBonus] : 0;
}

// BuildingCombatPercents (added by Trait Workshop)
int CvPromotionInfo::getNumBuildingCombatPercents() const
{
	return (int)m_aiBuildingCombatPercent.size();
}

int CvPromotionInfo::getBuildingCombatBuildingClass(int i) const
{
	return (i > -1 && i < getNumBuildingCombatPercents()) ? m_aiBuildingCombatBuildingClass[i] : NO_BUILDINGCLASS;
}

int CvPromotionInfo::getBuildingCombatSpecialBuilding(int i) const
{
	return (i > -1 && i < getNumBuildingCombatPercents()) ? m_aiBuildingCombatSpecialBuilding[i] : NO_SPECIALBUILDING;
}

int CvPromotionInfo::getBuildingCombatPercent(int i) const
{
	return (i > -1 && i < getNumBuildingCombatPercents()) ? m_aiBuildingCombatPercent[i] : 0;
}

// Only the buildings of the state religion of the owner count
bool CvPromotionInfo::isBuildingCombatStateReligion(int i) const
{
	return (i > -1 && i < getNumBuildingCombatPercents()) ? (m_aiBuildingCombatStateReligion[i] != 0) : false;
}

// The cap of the total of BuildingCombatPercents of this promotion (-1: no cap)
int CvPromotionInfo::getBuildingCombatMaxPercent() const
{
	return m_iBuildingCombatMaxPercent;
}

bool CvPromotionInfo::isBuildingCombat() const
{
	return !m_aiBuildingCombatPercent.empty();
}

// Encirclement/iSidePercent (added by Trait Workshop): combat % for each unit of the team on the 4 side plots
int CvPromotionInfo::getEncirclementSidePercent() const
{
	return m_iEncirclementSidePercent;
}

// Encirclement/iRearPercent (added by Trait Workshop): combat % for each unit of the team on the 3 rear plots
int CvPromotionInfo::getEncirclementRearPercent() const
{
	return m_iEncirclementRearPercent;
}

// Encirclement/iMaxUnitsPerPlot (added by Trait Workshop): the units counted on each plot (-1: no limit)
int CvPromotionInfo::getEncirclementMaxUnitsPerPlot() const
{
	return m_iEncirclementMaxUnitsPerPlot;
}

bool CvPromotionInfo::isEncirclement() const
{
	return (m_iEncirclementSidePercent != 0 || m_iEncirclementRearPercent != 0);
}

// ConditionalCombat/Facing (added by Trait Workshop): see CvUnit::getFacingCombatPercent (CvFacing.cpp)
int CvPromotionInfo::getFacingFrontPercent() const
{
	return m_iFacingFrontPercent;
}

int CvPromotionInfo::getFacingSidePercent() const
{
	return m_iFacingSidePercent;
}

int CvPromotionInfo::getFacingRearPercent() const
{
	return m_iFacingRearPercent;
}

bool CvPromotionInfo::isFacing() const
{
	return (m_iFacingFrontPercent != 0 || m_iFacingSidePercent != 0 || m_iFacingRearPercent != 0);
}

// AttackFromTerrains (added by Trait Workshop): TERRAIN_HILL and TERRAIN_PEAK stand for hills and peaks (see CvUnit)
int CvPromotionInfo::getAttackFromTerrainPercent(int iTerrain) const
{
	return ((iTerrain > -1) && (iTerrain < (int)m_aiAttackFromTerrainPercent.size())) ? m_aiAttackFromTerrainPercent[iTerrain] : 0;
}

// AttackFromFeatures (added by Trait Workshop)
int CvPromotionInfo::getAttackFromFeaturePercent(int iFeature) const
{
	return ((iFeature > -1) && (iFeature < (int)m_aiAttackFromFeaturePercent.size())) ? m_aiAttackFromFeaturePercent[iFeature] : 0;
}

bool CvPromotionInfo::isAttackFromPlot() const
{
	return (!m_aiAttackFromTerrainPercent.empty() || !m_aiAttackFromFeaturePercent.empty());
}

// BonusCombatPercents (added by Trait Workshop)
int CvPromotionInfo::getBonusCombatPercent(int iBonus) const
{
	return ((iBonus > -1) && (iBonus < (int)m_aiBonusCombatPercent.size())) ? m_aiBonusCombatPercent[iBonus] : 0;
}

// iBonusCombatMaxPercent (added by Trait Workshop): the cap of the total of BonusCombatPercents (0: no cap)
int CvPromotionInfo::getBonusCombatMaxPercent() const
{
	return m_iBonusCombatMaxPercent;
}

bool CvPromotionInfo::isBonusCombat() const
{
	return !m_aiBonusCombatPercent.empty();
}

// ConditionalCombat/CivicCombatPercents (added by Trait Workshop): see CvUnit::getCivicCombatModifier. The civics are loaded after the
// promotions (and after their readPass3()), so their names wait for readCivicCombatTypes()
void CvPromotionInfo::readCivicCombats(CvXMLLoadUtility* pXML)
{
	if (!gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "CivicCombatPercents"))
	{
		return;
	}

	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "CivicCombatPercent"))
	{
		do
		{
			CvString szCivic = "";
			int iPercent = 0;
			bool bNotOwnCivic = false;

			pXML->GetChildXmlValByName(szCivic, "CivicType");
			pXML->GetChildXmlValByName(&iPercent, "iCombatPercent");
			pXML->GetChildXmlValByName(&bNotOwnCivic, "bNotOwnCivic");

			if (iPercent != 0 && !szCivic.empty() && szCivic != "NONE")
			{
				m_aszCivicCombatCivics.push_back(szCivic);
				m_aiCivicCombatPercent.push_back(iPercent);
				m_aiCivicCombatNotOwnCivic.push_back(bNotOwnCivic ? 1 : 0);
			}
		}
		while (gDLL->getXMLIFace()->LocateNextSiblingNodeByTagName(pXML->GetXML(), "CivicCombatPercent"));

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}

	gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
}

// An item with a civic that is not found is dropped
void CvPromotionInfo::readCivicCombatTypes()
{
	char szMessage[1024];
	int iCivic;
	int i = 0;

	m_aiCivicCombatCivic.clear();

	while (i < (int)m_aszCivicCombatCivics.size())
	{
		iCivic = GC.getInfoTypeForString(m_aszCivicCombatCivics[i].GetCString(), true);
		if (iCivic < 0)
		{
			sprintf(szMessage, "Tag: %s in CivicCombatPercents of CIV4PromotionInfos.xml was incorrect", m_aszCivicCombatCivics[i].GetCString());
			gDLL->MessageBox(szMessage, "XML Error");
			m_aszCivicCombatCivics.erase(m_aszCivicCombatCivics.begin() + i);
			m_aiCivicCombatPercent.erase(m_aiCivicCombatPercent.begin() + i);
			m_aiCivicCombatNotOwnCivic.erase(m_aiCivicCombatNotOwnCivic.begin() + i);
			continue;
		}

		m_aiCivicCombatCivic.push_back(iCivic);
		i++;
	}
}

int CvPromotionInfo::getNumCivicCombats() const
{
	return (int)m_aiCivicCombatCivic.size();
}

int CvPromotionInfo::getCivicCombatCivic(int iIndex) const
{
	return (iIndex >= 0 && iIndex < getNumCivicCombats()) ? m_aiCivicCombatCivic[iIndex] : NO_CIVIC;
}

int CvPromotionInfo::getCivicCombatPercent(int iIndex) const
{
	return (iIndex >= 0 && iIndex < getNumCivicCombats()) ? m_aiCivicCombatPercent[iIndex] : 0;
}

bool CvPromotionInfo::isCivicCombatNotOwnCivic(int iIndex) const
{
	return (iIndex >= 0 && iIndex < getNumCivicCombats()) ? (m_aiCivicCombatNotOwnCivic[iIndex] != 0) : false;
}

bool CvPromotionInfo::isCivicCombat() const
{
	return !m_aiCivicCombatCivic.empty();
}

// iWarWearinessCombatPercent (added by Trait Workshop): see CvUnit::getWarWearinessCombatModifier
int CvPromotionInfo::getWarWearinessCombatPercent() const
{
	return m_iWarWearinessCombatPercent;
}

// iWarWearinessCombatMaxPercent (added by Trait Workshop): 0 = no cap
int CvPromotionInfo::getWarWearinessCombatMaxPercent() const
{
	return m_iWarWearinessCombatMaxPercent;
}

// iStrongerEnemyCombatPercent (added by Trait Workshop): see CvUnit::getStrongerEnemyCombatModifier
int CvPromotionInfo::getStrongerEnemyCombatPercent() const
{
	return m_iStrongerEnemyCombatPercent;
}

// iFormerMasterCombatPercent (added by Trait Workshop): see CvUnit::getFormerMasterCombatModifier
int CvPromotionInfo::getFormerMasterCombatPercent() const
{
	return m_iFormerMasterCombatPercent;
}

// ConditionalCombat/iRevenge (added by Trait Workshop): see CvUnit::getRevengeCombatModifier
int CvPromotionInfo::getRevengeCombatPercent() const
{
	return m_iRevengeCombatPercent;
}

// ConditionalCombat/iJustWar (added by Trait Workshop): see CvUnit::getJustWarCombatModifier (CvJustWar.cpp)
int CvPromotionInfo::getJustWarCombatPercent() const
{
	return m_iJustWarCombatPercent;
}

// ConditionalCombat/TechGap (added by Trait Workshop): see CvUnit::getTechGapCombatModifier
int CvPromotionInfo::getTechGapPerTech() const
{
	return m_iTechGapPerTech;
}

int CvPromotionInfo::getTechGapPerTechCost() const
{
	return m_iTechGapPerTechCost;
}

int CvPromotionInfo::getTechGapMaxPercent() const
{
	return m_iTechGapMaxPercent;
}

// ConditionalCombat/iDefense (added by Trait Workshop): see CvUnit::maxCombatStr
int CvPromotionInfo::getDefenseCombatPercent() const
{
	return m_iDefenseCombatPercent;
}

// ConditionalCombat/AttitudeCombatPercents (added by Trait Workshop): see CvUnit::getAttitudeCombatPercent
int CvPromotionInfo::getAttitudeCombatPercent(int eAttitude) const
{
	return (eAttitude >= 0 && eAttitude < (int)m_aiAttitudeCombatPercent.size()) ? m_aiAttitudeCombatPercent[eAttitude] : 0;
}

// ConditionalCombat/AttitudeCombatPercents/iMaxPercent (added by Trait Workshop): the cap of the total of the promotion (-1: no cap)
int CvPromotionInfo::getAttitudeCombatMaxPercent() const
{
	return m_iAttitudeCombatMaxPercent;
}

bool CvPromotionInfo::isAttitudeCombat() const
{
	return !m_aiAttitudeCombatPercent.empty();
}

// ConditionalCombat/iAnarchy (added by Trait Workshop): see CvUnit::getExtraCombatPercent
int CvPromotionInfo::getAnarchyCombatPercent() const
{
	return m_iAnarchyCombatPercent;
}

// ConditionalCombat/iGoldenAge (added by Trait Workshop): see CvUnit::getExtraCombatPercent
int CvPromotionInfo::getGoldenAgeCombatPercent() const
{
	return m_iGoldenAgeCombatPercent;
}

// iCombatGoldPerStrength (added by Trait Workshop): see CvUnit::doCombatResultPromotions
int CvPromotionInfo::getCombatGoldPerStrength() const
{
	return m_iCombatGoldPerStrength;
}

// bRiverAttack (added by Trait Workshop): see CvUnit::canMoveInto
bool CvPromotionInfo::isRiverAttack() const
{
	return m_bRiverAttack;
}

// bForcedLabor (added by Trait Workshop): see CvUnit::build
bool CvPromotionInfo::isForcedLabor() const
{
	return m_bForcedLabor;
}

// Construction (added by Trait Workshop): see CvUnit::hasBuild and CvUnit::workRate
bool CvPromotionInfo::isConstruction() const
{
	return !m_aiConstructionBuilds.empty();
}

int CvPromotionInfo::getConstructionWorkRate() const
{
	return m_iConstructionWorkRate;
}

int CvPromotionInfo::getNumConstructionBuilds() const
{
	return (int)m_aiConstructionBuilds.size();
}

int CvPromotionInfo::getConstructionBuild(int i) const
{
	return ((i >= 0 && i < getNumConstructionBuilds()) ? m_aiConstructionBuilds[i] : NO_BUILD);
}

// A listed build, or one that takes its units from a listed build (ReplacedBuild, UnitsFromBuild), as the builds of the units
bool CvPromotionInfo::isConstructionBuild(int iBuild) const
{
	CvBuildInfo& kBuild = GC.getBuildInfo((BuildTypes)iBuild);
	int i;

	for (i = 0; i < getNumConstructionBuilds(); i++)
	{
		if (m_aiConstructionBuilds[i] == iBuild || m_aiConstructionBuilds[i] == kBuild.getReplacedBuild() || m_aiConstructionBuilds[i] == kBuild.getUnitsFromBuild())
		{
			return true;
		}
	}

	return false;
}

// Construction/BuildTypes: the builds are loaded long after the promotions and their readPass3()
void CvPromotionInfo::readConstructionBuilds()
{
	char szMessage[1024];
	int iBuild;
	int i;

	m_aiConstructionBuilds.clear();

	for (i = 0; i < (int)m_aszConstructionBuildTypes.size(); i++)
	{
		if (m_aszConstructionBuildTypes[i].empty() || m_aszConstructionBuildTypes[i] == "NONE")
		{
			continue;
		}

		iBuild = GC.getInfoTypeForString(m_aszConstructionBuildTypes[i].GetCString(), true);
		if (iBuild < 0)
		{
			sprintf(szMessage, "Tag: %s in Construction of CIV4PromotionInfos.xml was incorrect", m_aszConstructionBuildTypes[i].GetCString());
			gDLL->MessageBox(szMessage, "XML Error");
			continue;
		}

		m_aiConstructionBuilds.push_back(iBuild);
	}
}

// Shipwreck (added by Trait Workshop): see CvUnit::shipwreckCargo
int CvPromotionInfo::getShipwreckRange() const
{
	return m_iShipwreckRange;
}

int CvPromotionInfo::getShipwreckHealthPercent() const
{
	return m_iShipwreckHealthPercent;
}

int CvPromotionInfo::getNumShipwreckDeadlyTerrains() const
{
	return (int)m_aiShipwreckDeadlyTerrains.size();
}

int CvPromotionInfo::getShipwreckDeadlyTerrain(int i) const
{
	return ((i > -1) && (i < getNumShipwreckDeadlyTerrains())) ? m_aiShipwreckDeadlyTerrains[i] : NO_TERRAIN;
}

bool CvPromotionInfo::isShipwreckDeadlyTerrain(int iTerrain) const
{
	int i;

	for (i = 0; i < getNumShipwreckDeadlyTerrains(); i++)
	{
		if (m_aiShipwreckDeadlyTerrains[i] == iTerrain)
		{
			return true;
		}
	}

	return false;
}

// BonusAffinities and BuildingCombatPercents: the bonuses, special buildings and building classes are loaded after the
// promotions (added by Trait Workshop). Nothing to do for infos from the cache
bool CvPromotionInfo::readPass3()
{
	char szMessage[1024];
	int iBonus;
	int i;

	// BuildingCombatPercents: an item with a building class or a special building that is not found is dropped
	if (!m_aszBuildingCombatBuildingClassTypes.empty())
	{
		std::vector<int> aiPercent = m_aiBuildingCombatPercent;
		std::vector<int> aiStateReligion = m_aiBuildingCombatStateReligion;
		int iBuildingClass;
		int iSpecialBuilding;

		m_aiBuildingCombatBuildingClass.clear();
		m_aiBuildingCombatSpecialBuilding.clear();
		m_aiBuildingCombatPercent.clear();
		m_aiBuildingCombatStateReligion.clear();

		for (i = 0; i < (int)m_aszBuildingCombatBuildingClassTypes.size(); i++)
		{
			iBuildingClass = NO_BUILDINGCLASS;
			iSpecialBuilding = NO_SPECIALBUILDING;

			if (!m_aszBuildingCombatBuildingClassTypes[i].empty() && m_aszBuildingCombatBuildingClassTypes[i] != "NONE")
			{
				iBuildingClass = GC.getInfoTypeForString(m_aszBuildingCombatBuildingClassTypes[i].GetCString(), true);
				if (iBuildingClass < 0)
				{
					sprintf(szMessage, "Tag: %s in BuildingCombatPercents of CIV4PromotionInfos.xml was incorrect", m_aszBuildingCombatBuildingClassTypes[i].GetCString());
					gDLL->MessageBox(szMessage, "XML Error");
					continue;
				}
			}
			else if (!m_aszBuildingCombatSpecialBuildingTypes[i].empty() && m_aszBuildingCombatSpecialBuildingTypes[i] != "NONE")
			{
				iSpecialBuilding = GC.getInfoTypeForString(m_aszBuildingCombatSpecialBuildingTypes[i].GetCString(), true);
				if (iSpecialBuilding < 0)
				{
					sprintf(szMessage, "Tag: %s in BuildingCombatPercents of CIV4PromotionInfos.xml was incorrect", m_aszBuildingCombatSpecialBuildingTypes[i].GetCString());
					gDLL->MessageBox(szMessage, "XML Error");
					continue;
				}
			}
			else
			{
				continue;
			}

			m_aiBuildingCombatBuildingClass.push_back(iBuildingClass);
			m_aiBuildingCombatSpecialBuilding.push_back(iSpecialBuilding);
			m_aiBuildingCombatPercent.push_back(aiPercent[i]);
			m_aiBuildingCombatStateReligion.push_back(aiStateReligion[i]);
		}

		m_aszBuildingCombatBuildingClassTypes.clear();
		m_aszBuildingCombatSpecialBuildingTypes.clear();
	}

	// BonusCombatPercents (added by Trait Workshop)
	if (!m_aszBonusCombatTypes.empty())
	{
		m_aiBonusCombatPercent.clear();
		for (i = 0; i < (int)m_aszBonusCombatTypes.size(); i++)
		{
			iBonus = GC.getInfoTypeForString(m_aszBonusCombatTypes[i].GetCString(), true);
			if (iBonus < 0)
			{
				if (m_aszBonusCombatTypes[i] != "NONE")
				{
					sprintf(szMessage, "Tag: %s in BonusCombatPercents of CIV4PromotionInfos.xml was incorrect", m_aszBonusCombatTypes[i].GetCString());
					gDLL->MessageBox(szMessage, "XML Error");
				}
				continue;
			}

			if (m_aiBonusCombatPercent.empty())
			{
				m_aiBonusCombatPercent.resize(GC.getNumBonusInfos(), 0);
			}
			m_aiBonusCombatPercent[iBonus] += m_aiBonusCombatValues[i];
		}
		m_aszBonusCombatTypes.clear();
		m_aiBonusCombatValues.clear();
	}

	if (m_aszBonusAffinityTypes.empty())
	{
		return true;
	}

	m_aiBonusAffinity.clear();

	for (i = 0; i < (int)m_aszBonusAffinityTypes.size(); i++)
	{
		iBonus = GC.getInfoTypeForString(m_aszBonusAffinityTypes[i].GetCString(), true);

		if (iBonus < 0)
		{
			if (m_aszBonusAffinityTypes[i] != "NONE")
			{
				sprintf(szMessage, "Tag: %s in BonusAffinities of CIV4PromotionInfos.xml was incorrect", m_aszBonusAffinityTypes[i].GetCString());
				gDLL->MessageBox(szMessage, "XML Error");
			}
			continue;
		}

		if (m_aiBonusAffinity.empty())
		{
			m_aiBonusAffinity.resize(GC.getNumBonusInfos(), 0);
		}
		m_aiBonusAffinity[iBonus] += m_aiBonusAffinityValues[i];
	}

	m_aszBonusAffinityTypes.clear();
	m_aiBonusAffinityValues.clear();

	return true;
}

int CvPromotionInfo::getCombatPercentInBorders() const
{
	return m_iCombatPercentInBorders;
}

// iCombatPercentOverseas (added by Trait Workshop): combat strength % in another region than the capital of the owner
int CvPromotionInfo::getCombatPercentOverseas() const
{
	return m_iCombatPercentOverseas;
}

// iCombatPercentForeignTerritory (added by Trait Workshop): combat strength % on the plots of another team
int CvPromotionInfo::getCombatPercentForeignTerritory() const
{
	return m_iCombatPercentForeignTerritory;
}

// ConditionalCombat/iCoastal (added by Trait Workshop): combat strength % on land beside the sea, and for ships in shallow water
int CvPromotionInfo::getCoastalCombatPercent() const
{
	return m_iCoastalCombatPercent;
}

// iFlatlandCombatPercent (added by Trait Workshop): combat strength % in the battles on open flat land (CvPlot::isOpenFlatland)
int CvPromotionInfo::getFlatlandCombatPercent() const
{
	return m_iFlatlandCombatPercent;
}

// ConditionalCombat/iFlatlandWithdrawal (added by Trait Workshop): withdrawal chance % when the unit attacks a plot of open flat land
// (CvUnit::getWithdrawalProbabilityAgainst)
int CvPromotionInfo::getFlatlandWithdrawal() const
{
	return m_iFlatlandWithdrawal;
}

// iBarbarianCombatPercent (added by Trait Workshop): combat strength % against the barbarians (CvUnit::getBarbarianCombatModifier)
int CvPromotionInfo::getBarbarianCombatPercent() const
{
	return m_iBarbarianCombatPercent;
}

// BarbarianExperience/bNoCap (added by Trait Workshop): the experience from the barbarians has no limit (CvUnit::maxXPValueAgainst)
bool CvPromotionInfo::isBarbarianNoXPCap() const
{
	return m_bBarbarianNoXPCap;
}

// BarbarianExperience/bGreatGeneral (added by Trait Workshop): the fights with the barbarians give great general points
// (CvUnit::isGreatGeneralCombatAgainst)
bool CvPromotionInfo::isBarbarianGreatGeneral() const
{
	return m_bBarbarianGreatGeneral;
}

// CombatSpoils/CostCommercePercents (added by Trait Workshop): % of the production cost of the defeated unit's type for each
// commerce, see CvUnit::doCombatCostCommerces
int CvPromotionInfo::getCombatCostCommercePercent(int i) const
{
	FAssertMsg(i < NUM_COMMERCE_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_aiCombatCostCommercePercent[i];
}

// CombatSpoils/iExperiencePercent (added by Trait Workshop): % of the experience of the defeated unit
int CvPromotionInfo::getCombatExperiencePercent() const
{
	return m_iCombatExperiencePercent;
}

// CombatPromotions/iStealCount (added by Trait Workshop): promotions taken from the defeated unit, -1 all
int CvPromotionInfo::getCombatPromotionStealCount() const
{
	return m_iCombatPromotionStealCount;
}

// CombatSpoils/bUpgradeToLoser (added by Trait Workshop): become the defeated unit's class when it is on the upgrade line
bool CvPromotionInfo::isUpgradeToLoser() const
{
	return m_bUpgradeToLoser;
}

// iOtherReligionCombatPercent (added by Trait Workshop): combat % against the units of players without the state religion of the
// owner (CvUnit::getOtherReligionCombatModifier)
int CvPromotionInfo::getOtherReligionCombatPercent() const
{
	return m_iOtherReligionCombatPercent;
}

// iGoldenAgeAdvantageCombatPercent (added by Trait Workshop): combat % while the owner is in a golden age, against the units of
// players not in one (CvUnit::getGoldenAgeAdvantageCombatModifier)
int CvPromotionInfo::getGoldenAgeAdvantageCombatPercent() const
{
	return m_iGoldenAgeAdvantageCombatPercent;
}

// iStateReligionCityAttack (added by Trait Workshop): city attack % against cities with the state religion of the owner
// (CvUnit::getStateReligionCityAttackModifier)
int CvPromotionInfo::getStateReligionCityAttack() const
{
	return m_iStateReligionCityAttack;
}

// ConditionalCombat/iConqueredCityAttack (added by Trait Workshop): city attack % against cities whose owner is not the original
// owner (CvUnit::getConqueredCityAttackModifier)
int CvPromotionInfo::getConqueredCityAttack() const
{
	return m_iConqueredCityAttack;
}

// bRivalTerritory (added by Trait Workshop, as the tag of the units): the unit can enter the territory of other players without
// open borders
bool CvPromotionInfo::isRivalTerritory() const
{
	return m_bRivalTerritory;
}

// bRiverNavigation (added by Trait Workshop): a ship sails up rivers: into a land plot by a river from the sea, then along the
// river or across it (CvUnit::canSailOnRiver, CvPlot::isRiverPassage)
bool CvPromotionInfo::isRiverNavigation() const
{
	return m_bRiverNavigation;
}

// bFreeEmbark (added by Trait Workshop): a land unit boards a ship at sea without spending moves, and leaves it like an ordinary
// move (CvPlot::movementCost)
bool CvPromotionInfo::isFreeEmbark() const
{
	return m_bFreeEmbark;
}

// bPillageNoMoveCost (added by Trait Workshop): pillaging spends no moves (CvUnit::pillage)
bool CvPromotionInfo::isPillageNoMoveCost() const
{
	return m_bPillageNoMoveCost;
}

// iPillageHealPercent (added by Trait Workshop): each pillage heals this % of the maximum hit points (added up over the promotions)
int CvPromotionInfo::getPillageHealPercent() const
{
	return m_iPillageHealPercent;
}

// iPillageExperience (added by Trait Workshop): each pillage of an improvement gives this experience (added up over the promotions)
int CvPromotionInfo::getPillageExperience() const
{
	return m_iPillageExperience;
}

// The Python hooks and the Actions (added by Trait Workshop): CvUnitEvents.h has the events, CvUnit::doUnitEvent runs them
const CvUnitEvents& CvPromotionInfo::getEvents() const
{
	return m_kEvents;
}

// An Action of OnMove with bFinishMoves that is known beforehand: the unit stops where its conditions hold (CvUnit::isMoveStopAt)
bool CvPromotionInfo::hasMoveStop() const
{
	return m_kEvents.hasMoveStop();
}

// CvXMLLoadUtility::LoadPreMenuGlobals calls this after the other infos
void CvPromotionInfo::resolveActions(int iInfo)
{
	m_kEvents.resolveTypes(ACTION_OWNER_PROMOTION, iInfo, getType());
}

const TCHAR* CvPromotionInfo::getPythonHookByTag(const char* szTag) const
{
	return m_kEvents.getPythonByTag(szTag);
}

int CvPromotionInfo::getNumActions() const
{
	return m_kEvents.getActions().getNumActions();
}

const TCHAR* CvPromotionInfo::getActionWhen(int i) const
{
	return m_kEvents.getActions().getWhen(i);
}

const TCHAR* CvPromotionInfo::getActionPython(int i) const
{
	return m_kEvents.getActions().getPython(i);
}

const TCHAR* CvPromotionInfo::getActionPyCondition(int i) const
{
	return m_kEvents.getActions().getPyCondition(i);
}

// Reads a list like <BonusAffinities> (szListTag): any number of szItemTag with szTypeTag and the number szValueTag. The
// types are kept as strings, for infos loaded later (added by Trait Workshop)
void readTypeStringValueList(CvXMLLoadUtility* pXML, const TCHAR* szListTag, const TCHAR* szItemTag, const TCHAR* szTypeTag, const TCHAR* szValueTag, std::vector<CvString>& aszTypes, std::vector<int>& aiValues)
{
	CvString szTextVal;
	int iValue;

	aszTypes.clear();
	aiValues.clear();

	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), szListTag))
	{
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), szItemTag))
		{
			do
			{
				szTextVal = "";
				pXML->GetChildXmlValByName(szTextVal, szTypeTag);
				pXML->GetChildXmlValByName(&iValue, szValueTag, 0);
				if (!szTextVal.empty() && iValue != 0)
				{
					aszTypes.push_back(szTextVal);
					aiValues.push_back(iValue);
				}
			}
			while (gDLL->getXMLIFace()->LocateNextSiblingNodeByTagName(pXML->GetXML(), const_cast<TCHAR*>(szItemTag)));

			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

int CvUnitInfo::getNumPrereqOrTraits() const
{
	return (int)m_aiPrereqOrTraits.size();
}

int CvUnitInfo::getPrereqOrTraits(int i) const
{
	FAssertMsg(i < getNumPrereqOrTraits(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return (i > -1 && i < getNumPrereqOrTraits()) ? m_aiPrereqOrTraits[i] : -1;
}

const std::vector<int>& CvUnitInfo::getPrereqOrTraitsVector() const
{
	return m_aiPrereqOrTraits;
}

int CvUnitInfo::getPrereqPopulation() const
{
	return m_iPrereqPopulation;
}

// iStationedAttitudeChange (added by Trait Workshop): while the unit is on a city plot of another player, the attitude of that
// player toward the owner of the unit (CvPlayerAI::AI_getStationedUnitAttitude)
int CvUnitInfo::getStationedAttitudeChange() const
{
	return m_iStationedAttitudeChange;
}

// iUpgradeDiscount (added by Trait Workshop): percent taken off the gold cost of upgrading a unit of this type (100 = free),
// added to the promotion and UnitCombatUpgradeDiscounts discounts (CvUnit::upgradePrice). Unlike UnitCombatUpgradeDiscounts
// it also works for units without a unit combat type, such as great people
int CvUnitInfo::getUpgradeDiscount() const
{
	return m_iUpgradeDiscount;
}

// iGreatWorkOccupationTurns (added by Trait Workshop): 0 = the great work ends the revolt (occupation) of the city as in BtS,
// N > 0 = it only shortens the revolt by N turns (CvUnit::greatWork)
int CvUnitInfo::getGreatWorkOccupationTurns() const
{
	return m_iGreatWorkOccupationTurns;
}

// iCostGrowthPercent and CostGrowthUnitClasses (added by Trait Workshop): the production cost grows by the percent (compound) for
// every unit of the listed unit classes the player has completed (CvPlayer::getProductionNeeded)
int CvUnitInfo::getCostGrowthPercent() const
{
	return m_iCostGrowthPercent;
}

const std::vector<int>& CvUnitInfo::getCostGrowthUnitClassesVector() const
{
	return m_aiCostGrowthUnitClasses;
}

int CvUnitInfo::getPrereqCultureLevel() const
{
	return m_iPrereqCultureLevel;
}

int CvUnitInfo::getNumPrereqOrTerrains() const
{
	return (int)m_aiPrereqOrTerrains.size();
}

int CvUnitInfo::getPrereqOrTerrain(int i) const
{
	FAssertMsg(i < getNumPrereqOrTerrains(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return (i > -1 && i < getNumPrereqOrTerrains()) ? m_aiPrereqOrTerrains[i] : -1;
}

const std::vector<int>& CvUnitInfo::getPrereqOrTerrainsVector() const
{
	return m_aiPrereqOrTerrains;
}

int CvUnitInfo::getNumPrereqOrFeatures() const
{
	return (int)m_aiPrereqOrFeatures.size();
}

int CvUnitInfo::getPrereqOrFeature(int i) const
{
	FAssertMsg(i < getNumPrereqOrFeatures(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return (i > -1 && i < getNumPrereqOrFeatures()) ? m_aiPrereqOrFeatures[i] : -1;
}

const std::vector<int>& CvUnitInfo::getPrereqOrFeaturesVector() const
{
	return m_aiPrereqOrFeatures;
}

int CvUnitInfo::getNumPrereqRawVicinityBonuses() const
{
	return (int)m_aiPrereqRawVicinityBonuses.size();
}

int CvUnitInfo::getPrereqRawVicinityBonus(int i) const
{
	FAssertMsg(i < getNumPrereqRawVicinityBonuses(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return (i > -1 && i < getNumPrereqRawVicinityBonuses()) ? m_aiPrereqRawVicinityBonuses[i] : -1;
}

const std::vector<int>& CvUnitInfo::getPrereqRawVicinityBonusesVector() const
{
	return m_aiPrereqRawVicinityBonuses;
}

int CvUnitInfo::getNumPrereqVicinityBonuses() const
{
	return (int)m_aiPrereqVicinityBonuses.size();
}

int CvUnitInfo::getPrereqVicinityBonus(int i) const
{
	FAssertMsg(i < getNumPrereqVicinityBonuses(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return (i > -1 && i < getNumPrereqVicinityBonuses()) ? m_aiPrereqVicinityBonuses[i] : -1;
}

const std::vector<int>& CvUnitInfo::getPrereqVicinityBonusesVector() const
{
	return m_aiPrereqVicinityBonuses;
}

int CvUnitInfo::getNumPrereqOrImprovements() const
{
	return (int)m_aiPrereqOrImprovements.size();
}

int CvUnitInfo::getPrereqOrImprovement(int i) const
{
	FAssertMsg(i < getNumPrereqOrImprovements(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return (i > -1 && i < getNumPrereqOrImprovements()) ? m_aiPrereqOrImprovements[i] : -1;
}

const std::vector<int>& CvUnitInfo::getPrereqOrImprovementsVector() const
{
	return m_aiPrereqOrImprovements;
}

int CvUnitInfo::getBonusAffinity(int iBonus) const
{
	return ((iBonus > -1) && (iBonus < (int)m_aiBonusAffinity.size())) ? m_aiBonusAffinity[iBonus] : 0;
}

// EraCombats (added by Trait Workshop): the strength in each era of the owner
int CvUnitInfo::getEraCombat(int iEra) const
{
	return ((iEra > -1) && (iEra < (int)m_aiEraCombats.size())) ? m_aiEraCombats[iEra] : 0;
}

bool CvUnitInfo::isAnyEraCombat() const
{
	return !m_aiEraCombats.empty();
}

bool CvUnitInfo::isAttackOnlyInOwnBorders() const
{
	return m_bAttackOnlyInOwnBorders;
}

// bNoGrantedExperience (added by Trait Workshop): see CvUnit::canBeGivenExperience
bool CvUnitInfo::isNoGrantedExperience() const
{
	return m_bNoGrantedExperience;
}

// RefugeImprovements (added by Trait Workshop): where the AI takes the worker when enemies come (CvUnitAI::AI_workerRefuge)
bool CvUnitInfo::isRefugeImprovement(int iImprovement) const
{
	return (std::find(m_aiRefugeImprovements.begin(), m_aiRefugeImprovements.end(), iImprovement) != m_aiRefugeImprovements.end());
}

int CvUnitInfo::getNumRefugeImprovements() const
{
	return (int)m_aiRefugeImprovements.size();
}

int CvUnitInfo::getRefugeImprovement(int i) const
{
	return m_aiRefugeImprovements[i];
}

// PrereqOrTraits (units, buildings and civics): the player needs at least one of the traits. The same functions read and
// write the other lists of info types (FreeTraits, the city prerequisites of buildings).
// An empty list means no trait is needed.
void readPrereqOrTraits(FDataStreamBase* stream, std::vector<int>& aiPrereqOrTraits)
{
	int iNumElements;
	int iElement;
	int i;

	aiPrereqOrTraits.clear();
	stream->Read(&iNumElements);
	for (i = 0; i < iNumElements; i++)
	{
		stream->Read(&iElement);
		aiPrereqOrTraits.push_back(iElement);
	}
}

void writePrereqOrTraits(FDataStreamBase* stream, const std::vector<int>& aiPrereqOrTraits)
{
	int i;

	stream->Write((int)aiPrereqOrTraits.size());
	for (i = 0; i < (int)aiPrereqOrTraits.size(); i++)
	{
		stream->Write(aiPrereqOrTraits[i]);
	}
}

// PrereqAndSettledSpecialists / PrereqOrSettledSpecialists of buildings (added by Trait Workshop): pairs of a specialist type
// and a number
void readSettledSpecialists(FDataStreamBase* stream, std::vector<int>& aiTypes, std::vector<int>& aiNums)
{
	int iCount;
	int iElement;
	int i;

	aiTypes.clear();
	aiNums.clear();
	stream->Read(&iCount);
	for (i = 0; i < iCount; i++)
	{
		stream->Read(&iElement);
		aiTypes.push_back(iElement);
		stream->Read(&iElement);
		aiNums.push_back(iElement);
	}
}

void writeSettledSpecialists(FDataStreamBase* stream, const std::vector<int>& aiTypes, const std::vector<int>& aiNums)
{
	int i;

	stream->Write((int)aiTypes.size());
	for (i = 0; i < (int)aiTypes.size(); i++)
	{
		stream->Write(aiTypes[i]);
		stream->Write(aiNums[i]);
	}
}

// The changes of a building that depend on something its owner has (added by Trait Workshop)
void readBuildingChanges(FDataStreamBase* stream, std::vector<BuildingChange>& aChanges)
{
	BuildingChange kChange;
	int iCount;
	int i;

	aChanges.clear();
	stream->Read(&iCount);
	for (i = 0; i < iCount; i++)
	{
		stream->Read(&kChange.iSourceType);
		stream->Read(&kChange.iSource);
		stream->Read(&kChange.iEffect);
		stream->Read(&kChange.iIndex);
		stream->Read(&kChange.iChange);
		aChanges.push_back(kChange);
	}
}

void writeBuildingChanges(FDataStreamBase* stream, const std::vector<BuildingChange>& aChanges)
{
	int i;

	stream->Write((int)aChanges.size());
	for (i = 0; i < (int)aChanges.size(); i++)
	{
		stream->Write(aChanges[i].iSourceType);
		stream->Write(aChanges[i].iSource);
		stream->Write(aChanges[i].iEffect);
		stream->Write(aChanges[i].iIndex);
		stream->Write(aChanges[i].iChange);
	}
}

// Reads a list like <TechCommerceChanges> (szListTag): any number of szItemTag with a szSourceTag (loaded before buildings)
// and szValueTag: a <CommerceChanges> or <YieldChanges> array, or a number. A specialist change also has a <SpecialistType>.
void readBuildingChanges(CvXMLLoadUtility* pXML, const TCHAR* szListTag, const TCHAR* szItemTag, const TCHAR* szSourceTag, const TCHAR* szValueTag, int iSourceType, int iEffect, std::vector<BuildingChange>& aChanges)
{
	BuildingChange kChange;
	CvString szTextVal;
	int* piValues;
	int iNumValues;
	int i;

	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), szListTag))
	{
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), szItemTag))
		{
			do
			{
				pXML->GetChildXmlValByName(szTextVal, szSourceTag);
				kChange.iSourceType = iSourceType;
				kChange.iSource = pXML->FindInInfoClass(szTextVal);
				kChange.iEffect = iEffect;
				kChange.iIndex = 0;
				kChange.iChange = 0;

				if (kChange.iSource > -1)
				{
					if (iEffect == BUILDINGCHANGE_EFFECT_COMMERCE || iEffect == BUILDINGCHANGE_EFFECT_YIELD)
					{
						piValues = NULL;
						iNumValues = (iEffect == BUILDINGCHANGE_EFFECT_COMMERCE) ? NUM_COMMERCE_TYPES : NUM_YIELD_TYPES;

						if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), szValueTag))
						{
							if (iEffect == BUILDINGCHANGE_EFFECT_COMMERCE)
							{
								pXML->SetCommerce(&piValues);
							}
							else
							{
								pXML->SetYields(&piValues);
							}
							gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
						}

						if (piValues != NULL)
						{
							for (i = 0; i < iNumValues; i++)
							{
								if (piValues[i] != 0)
								{
									kChange.iIndex = i;
									kChange.iChange = piValues[i];
									aChanges.push_back(kChange);
								}
							}
							SAFE_DELETE_ARRAY(piValues);
						}
					}
					else
					{
						if (iEffect == BUILDINGCHANGE_EFFECT_SPECIALIST)
						{
							pXML->GetChildXmlValByName(szTextVal, "SpecialistType");
							kChange.iIndex = pXML->FindInInfoClass(szTextVal);
						}
						pXML->GetChildXmlValByName(&kChange.iChange, szValueTag);

						if (kChange.iIndex > -1 && kChange.iChange != 0)
						{
							aChanges.push_back(kChange);
						}
					}
				}
			}
			while (gDLL->getXMLIFace()->LocateNextSiblingNodeByTagName(pXML->GetXML(), const_cast<TCHAR*>(szItemTag)));

			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

// Reads <PrereqAndSettledSpecialists> / <PrereqOrSettledSpecialists> (szListTag): any number of szItemTag with a
// SpecialistType and iNumSettled (1 if omitted)
void readSettledSpecialists(CvXMLLoadUtility* pXML, const TCHAR* szListTag, const TCHAR* szItemTag, std::vector<int>& aiTypes, std::vector<int>& aiNums)
{
	CvString szTextVal;
	int iSpecialist;
	int iNum;

	aiTypes.clear();
	aiNums.clear();

	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), szListTag))
	{
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), szItemTag))
		{
			do
			{
				pXML->GetChildXmlValByName(szTextVal, "SpecialistType");
				iSpecialist = pXML->FindInInfoClass(szTextVal);
				pXML->GetChildXmlValByName(&iNum, "iNumSettled", 1);
				if (iSpecialist > -1)
				{
					aiTypes.push_back(iSpecialist);
					aiNums.push_back(iNum);
				}
			}
			while (gDLL->getXMLIFace()->LocateNextSiblingNodeByTagName(pXML->GetXML(), const_cast<TCHAR*>(szItemTag)));

			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

// Reads a list like <FeatureHealthChanges> (szListTag): any number of szItemTag with szTypeTag (an info type already loaded)
// and the number szValueTag. aiValues gets one entry for each info of the class (iNumInfos), the values of the same type added
// up, or stays empty when the list is missing or has no value. Added by Trait Workshop
void readTypeValueList(CvXMLLoadUtility* pXML, const TCHAR* szListTag, const TCHAR* szItemTag, const TCHAR* szTypeTag, const TCHAR* szValueTag, int iNumInfos, std::vector<int>& aiValues)
{
	CvString szTextVal;
	int iType;
	int iValue;

	aiValues.clear();

	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), szListTag))
	{
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), szItemTag))
		{
			do
			{
				pXML->GetChildXmlValByName(szTextVal, szTypeTag);
				iType = pXML->FindInInfoClass(szTextVal);
				pXML->GetChildXmlValByName(&iValue, szValueTag, 0);
				if ((iType > -1) && (iType < iNumInfos) && (iValue != 0))
				{
					if (aiValues.empty())
					{
						aiValues.resize(iNumInfos, 0);
					}
					aiValues[iType] += iValue;
				}
			}
			while (gDLL->getXMLIFace()->LocateNextSiblingNodeByTagName(pXML->GetXML(), const_cast<TCHAR*>(szItemTag)));

			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

// Reads a list of info types such as <PrereqOrTraits> (any number of <TraitType>) or <PrereqOrBuildingClasses> (any number
// of <BuildingClassType>). The info class must already be loaded. NONE is skipped.
void readTypeList(CvXMLLoadUtility* pXML, const TCHAR* szListTag, std::vector<int>& aiTypes)
{
	CvString szTextVal;
	int iNumSibs;
	int iType;
	int j;

	aiTypes.clear();

	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), szListTag))
	{
		if (pXML->SkipToNextVal())
		{
			iNumSibs = gDLL->getXMLIFace()->GetNumChildren(pXML->GetXML());

			if (0 < iNumSibs)
			{
				if (pXML->GetChildXmlVal(szTextVal))
				{
					for (j = 0; j < iNumSibs; j++)
					{
						iType = pXML->FindInInfoClass(szTextVal);
						if (iType > -1)
						{
							aiTypes.push_back(iType);
						}

						if (!pXML->GetNextXmlVal(szTextVal))
						{
							break;
						}
					}

					gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
				}
			}
		}

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

void readPrereqOrTraits(CvXMLLoadUtility* pXML, std::vector<int>& aiPrereqOrTraits)
{
	readTypeList(pXML,"PrereqOrTraits", aiPrereqOrTraits);
}

// The Python hooks and the Actions (added by Trait Workshop): CvUnitEvents.h has the events, CvUnit::doUnitEvent runs them
const CvUnitEvents& CvUnitInfo::getEvents() const
{
	return m_kEvents;
}

// CvXMLLoadUtility::LoadPreMenuGlobals calls this after the other infos
void CvUnitInfo::resolveActions(int iInfo)
{
	m_kEvents.resolveTypes(ACTION_OWNER_UNIT, iInfo, getType());
}

const TCHAR* CvUnitInfo::getPythonHookByTag(const char* szTag) const
{
	return m_kEvents.getPythonByTag(szTag);
}

int CvUnitInfo::getNumActions() const
{
	return m_kEvents.getActions().getNumActions();
}

const TCHAR* CvUnitInfo::getActionWhen(int i) const
{
	return m_kEvents.getActions().getWhen(i);
}

const TCHAR* CvUnitInfo::getActionPython(int i) const
{
	return m_kEvents.getActions().getPython(i);
}

const TCHAR* CvUnitInfo::getActionPyCondition(int i) const
{
	return m_kEvents.getActions().getPyCondition(i);
}

// The lists of the changes per angry citizen and per unhealthiness of civics, buildings and traits (added by Trait Workshop)
void readYieldChanges(CvXMLLoadUtility* pXML, const TCHAR* szTag, int** ppiChanges)
{
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), szTag))
	{
		pXML->SetYields(ppiChanges);
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	else
	{
		pXML->InitList(ppiChanges, NUM_YIELD_TYPES);
	}
}

void readCommerceChanges(CvXMLLoadUtility* pXML, const TCHAR* szTag, int** ppiChanges)
{
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), szTag))
	{
		pXML->SetCommerce(ppiChanges);
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	else
	{
		pXML->InitList(ppiChanges, NUM_COMMERCE_TYPES);
	}
}

void readOptionalArray(FDataStreamBase* stream, int** ppiArray, int iNum, bool bInStream)
{
	int iI;

	SAFE_DELETE_ARRAY(*ppiArray);
	*ppiArray = new int[iNum];
	if (bInStream)
	{
		stream->Read(iNum, *ppiArray);
	}
	else
	{
		for (iI = 0; iI < iNum; iI++)
		{
			(*ppiArray)[iI] = 0;
		}
	}
}

// A player who can adopt this civic cannot adopt the replaced one (added by Trait Workshop): see CvPlayer::isCivicReplaced()
int CvCivicInfo::getReplacedCivic() const
{
	return m_iReplacedCivic;
}

int CvCivicInfo::getAngryYieldChange(int i) const
{
	FAssertMsg(i < NUM_YIELD_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_piAngryYieldChange ? m_piAngryYieldChange[i] : 0;
}

int* CvCivicInfo::getAngryYieldChangeArray() const
{
	return m_piAngryYieldChange;
}

int CvCivicInfo::getAngryCommerceChange(int i) const
{
	FAssertMsg(i < NUM_COMMERCE_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_piAngryCommerceChange ? m_piAngryCommerceChange[i] : 0;
}

int* CvCivicInfo::getAngryCommerceChangeArray() const
{
	return m_piAngryCommerceChange;
}

int CvCivicInfo::getUnhealthyYieldChange(int i) const
{
	FAssertMsg(i < NUM_YIELD_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_piUnhealthyYieldChange ? m_piUnhealthyYieldChange[i] : 0;
}

int* CvCivicInfo::getUnhealthyYieldChangeArray() const
{
	return m_piUnhealthyYieldChange;
}

int CvCivicInfo::getUnhealthyCommerceChange(int i) const
{
	FAssertMsg(i < NUM_COMMERCE_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_piUnhealthyCommerceChange ? m_piUnhealthyCommerceChange[i] : 0;
}

int* CvCivicInfo::getUnhealthyCommerceChangeArray() const
{
	return m_piUnhealthyCommerceChange;
}

int CvCivicInfo::getUnitCombatFreeExperience(int i) const
{
	FAssertMsg(i < GC.getNumUnitCombatInfos(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_piUnitCombatFreeExperience ? m_piUnitCombatFreeExperience[i] : 0;
}

int CvCivicInfo::getUnitCombatProductionModifier(int i) const
{
	FAssertMsg(i < GC.getNumUnitCombatInfos(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_piUnitCombatProductionModifier ? m_piUnitCombatProductionModifier[i] : 0;
}

int CvCivicInfo::getUnitCombatUpgradeDiscount(int i) const
{
	FAssertMsg(i < GC.getNumUnitCombatInfos(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_piUnitCombatUpgradeDiscount ? m_piUnitCombatUpgradeDiscount[i] : 0;
}

bool CvCivicInfo::isUpgradeAnywhereUnitCombat(int i) const
{
	FAssertMsg(i < GC.getNumUnitCombatInfos(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_pabUpgradeAnywhereUnitCombat ? m_pabUpgradeAnywhereUnitCombat[i] : false;
}

bool CvCivicInfo::isUpgradeAnywhereExcludeEnemy(int i) const
{
	FAssertMsg(i < GC.getNumUnitCombatInfos(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_pabUpgradeAnywhereExcludeEnemy ? m_pabUpgradeAnywhereExcludeEnemy[i] : false;
}

int CvCivicInfo::getNumPrereqOrTraits() const
{
	return (int)m_aiPrereqOrTraits.size();
}

int CvCivicInfo::getPrereqOrTraits(int i) const
{
	FAssertMsg(i < getNumPrereqOrTraits(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return (i > -1 && i < getNumPrereqOrTraits()) ? m_aiPrereqOrTraits[i] : -1;
}

const std::vector<int>& CvCivicInfo::getPrereqOrTraitsVector() const
{
	return m_aiPrereqOrTraits;
}

int CvCivicInfo::getNumDisableTraits() const
{
	return (int)m_aiDisableTraits.size();
}

int CvCivicInfo::getDisableTraits(int i) const
{
	FAssertMsg(i < getNumDisableTraits(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return (i > -1 && i < getNumDisableTraits()) ? m_aiDisableTraits[i] : -1;
}

const std::vector<int>& CvCivicInfo::getDisableTraitsVector() const
{
	return m_aiDisableTraits;
}

int CvCivicInfo::getNumFreeTraits() const
{
	return (int)m_aiFreeTraits.size();
}

int CvCivicInfo::getFreeTraits(int i) const
{
	FAssertMsg(i < getNumFreeTraits(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return (i > -1 && i < getNumFreeTraits()) ? m_aiFreeTraits[i] : -1;
}

const std::vector<int>& CvCivicInfo::getFreeTraitsVector() const
{
	return m_aiFreeTraits;
}

// The Python hooks and the Actions (added by Trait Workshop): CvInfoEvents.h has the events, CvPlayer::setCivics and CvPlayer::doTurn runs them
const CvInfoEvents& CvCivicInfo::getEvents() const
{
	return m_kEvents;
}

void CvCivicInfo::resolveActions(int iInfo)
{
	m_kEvents.resolveTypes(ACTION_OWNER_CIVIC, iInfo, getType());
}

const TCHAR* CvCivicInfo::getPythonHookByTag(const char* szTag) const
{
	return m_kEvents.getPythonByTag(szTag);
}

int CvCivicInfo::getNumActions() const
{
	return m_kEvents.getActions().getNumActions();
}

const TCHAR* CvCivicInfo::getActionWhen(int i) const
{
	return m_kEvents.getActions().getWhen(i);
}

const TCHAR* CvCivicInfo::getActionPython(int i) const
{
	return m_kEvents.getActions().getPython(i);
}

const TCHAR* CvCivicInfo::getActionPyCondition(int i) const
{
	return m_kEvents.getActions().getPyCondition(i);
}

// bNoForcedCivics (added by Trait Workshop): a player running the civic is not forced to change civics, in any civic option, by
// the resolutions (CvPlayer::isForcedCivicOption) or the espionage missions (CvPlayer::canForceCivics)
bool CvCivicInfo::isNoForcedCivics() const
{
	return m_bNoForcedCivics;
}

// bClosedBorders (added by Trait Workshop): the units of other teams cannot enter the territory of the team of a player running
// the civic, even with open borders, unless at war, invisible (spies) or of hidden nationality (CvUnit::canEnterTerritory)
bool CvCivicInfo::isClosedBorders() const
{
	return m_bClosedBorders;
}

// bHiddenTerritory (added by Trait Workshop): each turn the plots of a player running the civic that another team does not see
// become unrevealed for that team, unless that team knows a tech with bMapVisible (CvPlayer::doHiddenTerritory)
bool CvCivicInfo::isHiddenTerritory() const
{
	return m_bHiddenTerritory;
}

// FoodProduction (added by Trait Workshop): what the cities build with the surplus food, too (CvPlayer::isFoodProductionUnits and the
// functions after it). Used by traits and civics
FoodProductionItems::FoodProductionItems() :
bUnits(false),
bBuildings(false),
bWorldWonders(false),
bNationalWonders(false),
bProjects(false)
{
}

bool FoodProductionItems::isAny() const
{
	return (bUnits || bBuildings || bWorldWonders || bNationalWonders || bProjects);
}

void FoodProductionItems::read(CvXMLLoadUtility* pXML)
{
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "FoodProduction"))
	{
		pXML->GetChildXmlValByName(&bUnits, "bUnits");
		pXML->GetChildXmlValByName(&bBuildings, "bBuildings");
		pXML->GetChildXmlValByName(&bWorldWonders, "bWorldWonders");
		pXML->GetChildXmlValByName(&bNationalWonders, "bNationalWonders");
		pXML->GetChildXmlValByName(&bProjects, "bProjects");
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

void FoodProductionItems::read(FDataStreamBase* pStream)
{
	pStream->Read(&bUnits);
	pStream->Read(&bBuildings);
	pStream->Read(&bWorldWonders);
	pStream->Read(&bNationalWonders);
	pStream->Read(&bProjects);
}

void FoodProductionItems::write(FDataStreamBase* pStream) const
{
	pStream->Write(bUnits);
	pStream->Write(bBuildings);
	pStream->Write(bWorldWonders);
	pStream->Write(bNationalWonders);
	pStream->Write(bProjects);
}

const FoodProductionItems& CvCivicInfo::getFoodProductionItems() const
{
	return m_kFoodProduction;
}

bool CvCivicInfo::isFoodProductionUnits() const
{
	return m_kFoodProduction.bUnits;
}

bool CvCivicInfo::isFoodProductionBuildings() const
{
	return m_kFoodProduction.bBuildings;
}

bool CvCivicInfo::isFoodProductionWorldWonders() const
{
	return m_kFoodProduction.bWorldWonders;
}

bool CvCivicInfo::isFoodProductionNationalWonders() const
{
	return m_kFoodProduction.bNationalWonders;
}

bool CvCivicInfo::isFoodProductionProjects() const
{
	return m_kFoodProduction.bProjects;
}

// Reads <UpgradeAnywhereUnitCombats> (used by traits, civics and buildings). Each <UpgradeAnywhereUnitCombat>
// has UnitCombatType, bUpgradeAnywhere and the optional bExcludeEnemyTerritory (default 0).
void readUpgradeAnywhereUnitCombats(CvXMLLoadUtility* pXML, bool** ppabUpgradeAnywhere, bool** ppabExcludeEnemy)
{
	CvString szTextVal;

	pXML->InitList(ppabUpgradeAnywhere, GC.getNumUnitCombatInfos(), false);
	pXML->InitList(ppabExcludeEnemy, GC.getNumUnitCombatInfos(), false);

	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "UpgradeAnywhereUnitCombats"))
	{
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "UpgradeAnywhereUnitCombat"))
		{
			do
			{
				pXML->GetChildXmlValByName(szTextVal, "UnitCombatType");
				int iUnitCombat = pXML->FindInInfoClass(szTextVal);
				if (iUnitCombat > -1)
				{
					bool bUpgradeAnywhere = false;
					bool bExcludeEnemy = false;
					pXML->GetChildXmlValByName(&bUpgradeAnywhere, "bUpgradeAnywhere");
					pXML->GetChildXmlValByName(&bExcludeEnemy, "bExcludeEnemyTerritory");
					(*ppabUpgradeAnywhere)[iUnitCombat] = bUpgradeAnywhere;
					(*ppabExcludeEnemy)[iUnitCombat] = bExcludeEnemy;
				}
			}
			while (gDLL->getXMLIFace()->LocateNextSiblingNodeByTagName(pXML->GetXML(), "UpgradeAnywhereUnitCombat"));

			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

// iBaseFreeUnits (added by Trait Workshop): as the civics and traits, units the owner supports for free, per building
int CvBuildingInfo::getBaseFreeUnits() const
{
	return m_iBaseFreeUnits;
}

// bPrereqMetAllCivs (added by Trait Workshop): the owner has met every other living civilization (CvPlayer::canConstruct)
bool CvBuildingInfo::isPrereqMetAllCivs() const
{
	return m_bPrereqMetAllCivs;
}

int CvBuildingInfo::getWorldWonderYieldChange(int i) const
{
	FAssertMsg(i < NUM_YIELD_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_piWorldWonderYieldChange ? m_piWorldWonderYieldChange[i] : 0;
}

int* CvBuildingInfo::getWorldWonderYieldChangeArray() const
{
	return m_piWorldWonderYieldChange;
}

int CvBuildingInfo::getWorldWonderCommerceChange(int i) const
{
	FAssertMsg(i < NUM_COMMERCE_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_piWorldWonderCommerceChange ? m_piWorldWonderCommerceChange[i] : 0;
}

int* CvBuildingInfo::getWorldWonderCommerceChangeArray() const
{
	return m_piWorldWonderCommerceChange;
}

int CvBuildingInfo::getGlobalWorldWonderYieldChange(int i) const
{
	FAssertMsg(i < NUM_YIELD_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_piGlobalWorldWonderYieldChange ? m_piGlobalWorldWonderYieldChange[i] : 0;
}

int* CvBuildingInfo::getGlobalWorldWonderYieldChangeArray() const
{
	return m_piGlobalWorldWonderYieldChange;
}

int CvBuildingInfo::getGlobalWorldWonderCommerceChange(int i) const
{
	FAssertMsg(i < NUM_COMMERCE_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_piGlobalWorldWonderCommerceChange ? m_piGlobalWorldWonderCommerceChange[i] : 0;
}

int* CvBuildingInfo::getGlobalWorldWonderCommerceChangeArray() const
{
	return m_piGlobalWorldWonderCommerceChange;
}

// The building has one of the world wonder changes (added by Trait Workshop)
bool CvBuildingInfo::isAnyWorldWonderChange() const
{
	int iI;

	for (iI = 0; iI < NUM_YIELD_TYPES; iI++)
	{
		if (getWorldWonderYieldChange(iI) != 0 || getGlobalWorldWonderYieldChange(iI) != 0)
		{
			return true;
		}
	}

	for (iI = 0; iI < NUM_COMMERCE_TYPES; iI++)
	{
		if (getWorldWonderCommerceChange(iI) != 0 || getGlobalWorldWonderCommerceChange(iI) != 0)
		{
			return true;
		}
	}

	return false;
}

int CvBuildingInfo::getAngryYieldChange(int i) const
{
	FAssertMsg(i < NUM_YIELD_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_piAngryYieldChange ? m_piAngryYieldChange[i] : 0;
}

int* CvBuildingInfo::getAngryYieldChangeArray() const
{
	return m_piAngryYieldChange;
}

int CvBuildingInfo::getAngryCommerceChange(int i) const
{
	FAssertMsg(i < NUM_COMMERCE_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_piAngryCommerceChange ? m_piAngryCommerceChange[i] : 0;
}

int* CvBuildingInfo::getAngryCommerceChangeArray() const
{
	return m_piAngryCommerceChange;
}

int CvBuildingInfo::getUnhealthyYieldChange(int i) const
{
	FAssertMsg(i < NUM_YIELD_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_piUnhealthyYieldChange ? m_piUnhealthyYieldChange[i] : 0;
}

int* CvBuildingInfo::getUnhealthyYieldChangeArray() const
{
	return m_piUnhealthyYieldChange;
}

int CvBuildingInfo::getUnhealthyCommerceChange(int i) const
{
	FAssertMsg(i < NUM_COMMERCE_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_piUnhealthyCommerceChange ? m_piUnhealthyCommerceChange[i] : 0;
}

int* CvBuildingInfo::getUnhealthyCommerceChangeArray() const
{
	return m_piUnhealthyCommerceChange;
}

bool CvBuildingInfo::isUpgradeAnywhereUnitCombat(int i) const
{
	FAssertMsg(i < GC.getNumUnitCombatInfos(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_pabUpgradeAnywhereUnitCombat ? m_pabUpgradeAnywhereUnitCombat[i] : false;
}

bool CvBuildingInfo::isUpgradeAnywhereExcludeEnemy(int i) const
{
	FAssertMsg(i < GC.getNumUnitCombatInfos(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_pabUpgradeAnywhereExcludeEnemy ? m_pabUpgradeAnywhereExcludeEnemy[i] : false;
}

int CvBuildingInfo::getNumPrereqOrTraits() const
{
	return (int)m_aiPrereqOrTraits.size();
}

int CvBuildingInfo::getPrereqOrTraits(int i) const
{
	FAssertMsg(i < getNumPrereqOrTraits(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return (i > -1 && i < getNumPrereqOrTraits()) ? m_aiPrereqOrTraits[i] : -1;
}

const std::vector<int>& CvBuildingInfo::getPrereqOrTraitsVector() const
{
	return m_aiPrereqOrTraits;
}

int CvBuildingInfo::getNumFreeTraits() const
{
	return (int)m_aiFreeTraits.size();
}

int CvBuildingInfo::getFreeTraits(int i) const
{
	FAssertMsg(i < getNumFreeTraits(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return (i > -1 && i < getNumFreeTraits()) ? m_aiFreeTraits[i] : -1;
}

const std::vector<int>& CvBuildingInfo::getFreeTraitsVector() const
{
	return m_aiFreeTraits;
}

int CvBuildingInfo::getNumPrereqAndSettledSpecialists() const
{
	return (int)m_aiPrereqAndSettledSpecialistType.size();
}

int CvBuildingInfo::getPrereqAndSettledSpecialistType(int i) const
{
	FAssertMsg(i < getNumPrereqAndSettledSpecialists(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return (i > -1 && i < getNumPrereqAndSettledSpecialists()) ? m_aiPrereqAndSettledSpecialistType[i] : -1;
}

int CvBuildingInfo::getPrereqAndSettledSpecialistNum(int i) const
{
	FAssertMsg(i < getNumPrereqAndSettledSpecialists(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return (i > -1 && i < getNumPrereqAndSettledSpecialists()) ? m_aiPrereqAndSettledSpecialistNum[i] : 0;
}

int CvBuildingInfo::getNumPrereqOrSettledSpecialists() const
{
	return (int)m_aiPrereqOrSettledSpecialistType.size();
}

int CvBuildingInfo::getPrereqOrSettledSpecialistType(int i) const
{
	FAssertMsg(i < getNumPrereqOrSettledSpecialists(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return (i > -1 && i < getNumPrereqOrSettledSpecialists()) ? m_aiPrereqOrSettledSpecialistType[i] : -1;
}

int CvBuildingInfo::getPrereqOrSettledSpecialistNum(int i) const
{
	FAssertMsg(i < getNumPrereqOrSettledSpecialists(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return (i > -1 && i < getNumPrereqOrSettledSpecialists()) ? m_aiPrereqOrSettledSpecialistNum[i] : 0;
}

int CvBuildingInfo::getNumPrereqOrBuildingClasses() const
{
	return (int)m_aiPrereqOrBuildingClasses.size();
}

int CvBuildingInfo::getPrereqOrBuildingClass(int i) const
{
	FAssertMsg(i < getNumPrereqOrBuildingClasses(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return (i > -1 && i < getNumPrereqOrBuildingClasses()) ? m_aiPrereqOrBuildingClasses[i] : -1;
}

int CvBuildingInfo::getNumPrereqNotInCityBuildingClasses() const
{
	return (int)m_aiPrereqNotInCityBuildingClasses.size();
}

int CvBuildingInfo::getPrereqNotInCityBuildingClass(int i) const
{
	FAssertMsg(i < getNumPrereqNotInCityBuildingClasses(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return (i > -1 && i < getNumPrereqNotInCityBuildingClasses()) ? m_aiPrereqNotInCityBuildingClasses[i] : -1;
}

int CvBuildingInfo::getNumPrereqOrTerrains() const
{
	return (int)m_aiPrereqOrTerrains.size();
}

int CvBuildingInfo::getPrereqOrTerrain(int i) const
{
	FAssertMsg(i < getNumPrereqOrTerrains(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return (i > -1 && i < getNumPrereqOrTerrains()) ? m_aiPrereqOrTerrains[i] : -1;
}

int CvBuildingInfo::getNumPrereqOrFeatures() const
{
	return (int)m_aiPrereqOrFeatures.size();
}

int CvBuildingInfo::getPrereqOrFeature(int i) const
{
	FAssertMsg(i < getNumPrereqOrFeatures(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return (i > -1 && i < getNumPrereqOrFeatures()) ? m_aiPrereqOrFeatures[i] : -1;
}

int CvBuildingInfo::getNumPrereqOrImprovements() const
{
	return (int)m_aiPrereqOrImprovements.size();
}

int CvBuildingInfo::getPrereqOrImprovement(int i) const
{
	FAssertMsg(i < getNumPrereqOrImprovements(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return (i > -1 && i < getNumPrereqOrImprovements()) ? m_aiPrereqOrImprovements[i] : -1;
}

int CvBuildingInfo::getNumPrereqRawVicinityBonuses() const
{
	return (int)m_aiPrereqRawVicinityBonuses.size();
}

int CvBuildingInfo::getPrereqRawVicinityBonus(int i) const
{
	FAssertMsg(i < getNumPrereqRawVicinityBonuses(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return (i > -1 && i < getNumPrereqRawVicinityBonuses()) ? m_aiPrereqRawVicinityBonuses[i] : -1;
}

int CvBuildingInfo::getNumPrereqVicinityBonuses() const
{
	return (int)m_aiPrereqVicinityBonuses.size();
}

int CvBuildingInfo::getPrereqVicinityBonus(int i) const
{
	FAssertMsg(i < getNumPrereqVicinityBonuses(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return (i > -1 && i < getNumPrereqVicinityBonuses()) ? m_aiPrereqVicinityBonuses[i] : -1;
}

const std::vector<int>& CvBuildingInfo::getPrereqOrTerrainsVector() const
{
	return m_aiPrereqOrTerrains;
}

const std::vector<int>& CvBuildingInfo::getPrereqOrFeaturesVector() const
{
	return m_aiPrereqOrFeatures;
}

const std::vector<int>& CvBuildingInfo::getPrereqRawVicinityBonusesVector() const
{
	return m_aiPrereqRawVicinityBonuses;
}

const std::vector<int>& CvBuildingInfo::getPrereqVicinityBonusesVector() const
{
	return m_aiPrereqVicinityBonuses;
}

const std::vector<int>& CvBuildingInfo::getPrereqOrImprovementsVector() const
{
	return m_aiPrereqOrImprovements;
}

int CvBuildingInfo::getNumPrereqAndCivics() const
{
	return (int)m_aiPrereqAndCivics.size();
}

int CvBuildingInfo::getPrereqAndCivic(int i) const
{
	FAssertMsg(i < getNumPrereqAndCivics(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return (i > -1 && i < getNumPrereqAndCivics()) ? m_aiPrereqAndCivics[i] : -1;
}

int CvBuildingInfo::getNumPrereqOrCivics() const
{
	return (int)m_aiPrereqOrCivics.size();
}

int CvBuildingInfo::getPrereqOrCivic(int i) const
{
	FAssertMsg(i < getNumPrereqOrCivics(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return (i > -1 && i < getNumPrereqOrCivics()) ? m_aiPrereqOrCivics[i] : -1;
}

int CvBuildingInfo::getNumBuildingChanges() const
{
	return (int)m_aBuildingChanges.size();
}

const BuildingChange& CvBuildingInfo::getBuildingChange(int i) const
{
	FAssertMsg(i < getNumBuildingChanges(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_aBuildingChanges[i];
}

int CvBuildingInfo::getBuildingChangeSourceType(int i) const
{
	return (i > -1 && i < getNumBuildingChanges()) ? m_aBuildingChanges[i].iSourceType : -1;
}

int CvBuildingInfo::getBuildingChangeSource(int i) const
{
	return (i > -1 && i < getNumBuildingChanges()) ? m_aBuildingChanges[i].iSource : -1;
}

int CvBuildingInfo::getBuildingChangeEffect(int i) const
{
	return (i > -1 && i < getNumBuildingChanges()) ? m_aBuildingChanges[i].iEffect : -1;
}

int CvBuildingInfo::getBuildingChangeIndex(int i) const
{
	return (i > -1 && i < getNumBuildingChanges()) ? m_aBuildingChanges[i].iIndex : -1;
}

int CvBuildingInfo::getBuildingChangeValue(int i) const
{
	return (i > -1 && i < getNumBuildingChanges()) ? m_aBuildingChanges[i].iChange : 0;
}

// Happiness and health per 100 population of the city, rounded towards 0 (added by Trait Workshop)
int CvBuildingInfo::getHappinessPercentPerPopulation() const
{
	return m_iHappinessPercentPerPopulation;
}

int CvBuildingInfo::getHealthPercentPerPopulation() const
{
	return m_iHealthPercentPerPopulation;
}

int CvBuildingInfo::getNumGlobalBuildingExtraCommerces() const
{
	return (int)m_aGlobalBuildingExtraCommerces.size();
}

const BuildingChange& CvBuildingInfo::getGlobalBuildingExtraCommerce(int i) const
{
	FAssertMsg(i < getNumGlobalBuildingExtraCommerces(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_aGlobalBuildingExtraCommerces[i];
}

int CvBuildingInfo::getGlobalBuildingExtraCommerceClass(int i) const
{
	return (i > -1 && i < getNumGlobalBuildingExtraCommerces()) ? m_aGlobalBuildingExtraCommerces[i].iSource : -1;
}

int CvBuildingInfo::getGlobalBuildingExtraCommerceType(int i) const
{
	return (i > -1 && i < getNumGlobalBuildingExtraCommerces()) ? m_aGlobalBuildingExtraCommerces[i].iIndex : -1;
}

int CvBuildingInfo::getGlobalBuildingExtraCommerceValue(int i) const
{
	return (i > -1 && i < getNumGlobalBuildingExtraCommerces()) ? m_aGlobalBuildingExtraCommerces[i].iChange : 0;
}

// FeatureYieldChanges (added by Trait Workshop): the change of the yield of the plots with a feature that the city of the building
// works (CvCity::getFeaturePlotYield)
bool CvBuildingInfo::isFeatureYieldChange() const
{
	return !m_aFeatureYieldChanges.empty();
}

int CvBuildingInfo::getFeatureYieldChange(int iFeature, int iYield) const
{
	int iChange = 0;
	int iI;

	for (iI = 0; iI < (int)m_aFeatureYieldChanges.size(); iI++)
	{
		if (m_aFeatureYieldChanges[iI].iSource == iFeature && m_aFeatureYieldChanges[iI].iIndex == iYield)
		{
			iChange += m_aFeatureYieldChanges[iI].iChange;
		}
	}

	return iChange;
}

// The population the city needs to start the building (added by Trait Workshop; 0: any city)
int CvBuildingInfo::getPrereqPopulation() const
{
	return m_iPrereqPopulation;
}

// The culture level the city needs (added by Trait Workshop; NO_CULTURELEVEL: any city)
int CvBuildingInfo::getPrereqCultureLevel() const
{
	return m_iPrereqCultureLevel;
}

// City plot radius of a city with this building (added by Trait Workshop; 0: no change)
int CvBuildingInfo::getPlotRadius() const
{
	return m_iPlotRadius;
}

// The culture level the city needs for iPlotRadius (added by Trait Workshop; NO_CULTURELEVEL: any city)
int CvBuildingInfo::getPlotRadiusCultureLevel() const
{
	return m_iPlotRadiusCultureLevel;
}

// The same as the trait tags, for a player with the building in any city (added by Trait Workshop)
int CvBuildingInfo::getNewCityPopulation() const
{
	return m_iNewCityPopulation;
}

bool CvBuildingInfo::isNewCityStateReligion() const
{
	return m_bNewCityStateReligion;
}

int CvBuildingInfo::getOccupationTimeModifier() const
{
	return m_iOccupationTimeModifier;
}

// iOccupationTimeModifierPerCity (added by Trait Workshop): the same, added up for each city with the building
int CvBuildingInfo::getOccupationTimeModifierPerCity() const
{
	return m_iOccupationTimeModifierPerCity;
}

// The same as the trait tag, for a player with the building in any city (added by Trait Workshop)
int CvBuildingInfo::getNewCityCultureLevel() const
{
	return m_iNewCityCultureLevel;
}

// The Python hooks and the Actions (added by Trait Workshop): CvInfoEvents.h has the events, CvCity and CvPlayer::acquireCity runs them
const CvInfoEvents& CvBuildingInfo::getEvents() const
{
	return m_kEvents;
}

void CvBuildingInfo::resolveActions(int iInfo)
{
	m_kEvents.resolveTypes(ACTION_OWNER_BUILDING, iInfo, getType());
}

const TCHAR* CvBuildingInfo::getPythonHookByTag(const char* szTag) const
{
	return m_kEvents.getPythonByTag(szTag);
}

int CvBuildingInfo::getNumActions() const
{
	return m_kEvents.getActions().getNumActions();
}

const TCHAR* CvBuildingInfo::getActionWhen(int i) const
{
	return m_kEvents.getActions().getWhen(i);
}

const TCHAR* CvBuildingInfo::getActionPython(int i) const
{
	return m_kEvents.getActions().getPython(i);
}

const TCHAR* CvBuildingInfo::getActionPyCondition(int i) const
{
	return m_kEvents.getActions().getPyCondition(i);
}

// Turns the civic types of a building list into numbers. A wrong name shows an XML Error message.
static void resolveBuildingCivicTypes(const std::vector<CvString>& aszTypes, std::vector<int>& aiCivics, const char* szListTag)
{
	char szMessage[1024];
	int iCivic;
	int i;

	aiCivics.clear();

	for (i = 0; i < (int)aszTypes.size(); i++)
	{
		if (aszTypes[i].empty() || aszTypes[i] == "NONE")
		{
			continue;
		}

		iCivic = GC.getInfoTypeForString(aszTypes[i].GetCString(), true);
		if (iCivic < 0 || iCivic >= GC.getNumCivicInfos())
		{
			sprintf(szMessage, "Tag: %s in %s of CIV4BuildingInfos.xml was incorrect", aszTypes[i].GetCString(), szListTag);
			gDLL->MessageBox(szMessage, "XML Error");
			continue;
		}

		aiCivics.push_back(iCivic);
	}
}

// PrereqAndCivics and PrereqOrCivics (added by Trait Workshop): civics are loaded after buildings
bool CvBuildingInfo::readPass3()
{
	resolveBuildingCivicTypes(m_aszPrereqAndCivicTypes, m_aiPrereqAndCivics, "PrereqAndCivics");
	resolveBuildingCivicTypes(m_aszPrereqOrCivicTypes, m_aiPrereqOrCivics, "PrereqOrCivics");

	return true;
}

// Start bias (added by Trait Workshop): iStartBiasCoastal and iStartBiasRiver (% of the found value), StartBiasTerrains,
// StartBiasFeatures and StartBiasBonuses (% for each plot of the city radius)
int CvCivilizationInfo::getStartBiasCoastal() const
{
	return m_iStartBiasCoastal;
}

int CvCivilizationInfo::getStartBiasRiver() const
{
	return m_iStartBiasRiver;
}

int CvCivilizationInfo::getStartBiasLake() const
{
	return m_iStartBiasLake;
}

const std::vector<StartBiasLatitude>& CvCivilizationInfo::getStartBiasLatitudes() const
{
	return m_aStartBiasLatitudes;
}

int CvCivilizationInfo::getNumStartBiasLatitudes() const
{
	return (int)m_aStartBiasLatitudes.size();
}

int CvCivilizationInfo::getStartBiasLatitudeMin(int i) const
{
	return (i > -1 && i < getNumStartBiasLatitudes()) ? m_aStartBiasLatitudes[i].iMin : 0;
}

int CvCivilizationInfo::getStartBiasLatitudeMax(int i) const
{
	return (i > -1 && i < getNumStartBiasLatitudes()) ? m_aStartBiasLatitudes[i].iMax : 0;
}

int CvCivilizationInfo::getStartBiasLatitudePercent(int i) const
{
	return (i > -1 && i < getNumStartBiasLatitudes()) ? m_aStartBiasLatitudes[i].iPercent : 0;
}

int CvCivilizationInfo::getStartBiasTerrain(int i) const
{
	return (m_piStartBiasTerrains != NULL && i > -1 && i < GC.getNumTerrainInfos()) ? m_piStartBiasTerrains[i] : 0;
}

int CvCivilizationInfo::getStartBiasFeature(int i) const
{
	return (m_piStartBiasFeatures != NULL && i > -1 && i < GC.getNumFeatureInfos()) ? m_piStartBiasFeatures[i] : 0;
}

int CvCivilizationInfo::getStartBiasBonus(int i) const
{
	return (m_piStartBiasBonuses != NULL && i > -1 && i < GC.getNumBonusInfos()) ? m_piStartBiasBonuses[i] : 0;
}

// UniqueBuilds (added by Trait Workshop): the players of this civilization can do this build, as with PrereqOrTraits
bool CvCivilizationInfo::isUniqueBuild(int i) const
{
	FAssertMsg(i < GC.getNumBuildInfos(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_pbUniqueBuilds ? m_pbUniqueBuilds[i] : false;
}

// For the help and the Civilopedia: UniqueBuilds, or PrereqOrTraits of the build with a trait of the civilization
bool CvCivilizationInfo::isBuildOfCivilization(int i) const
{
	const std::vector<int>& aiTraits = GC.getBuildInfo((BuildTypes)i).getPrereqOrTraitsVector();
	int iJ;

	if (isUniqueBuild(i))
	{
		return true;
	}

	for (iJ = 0; iJ < (int)aiTraits.size(); iJ++)
	{
		if (hasTrait(aiTraits[iJ]))
		{
			return true;
		}
	}

	return false;
}

// A build in UniqueBuilds is only for the civilizations that list it, even without PrereqOrTraits. The builds are loaded
// before the civilizations
void CvCivilizationInfo::updateCivilizationUniqueBuilds()
{
	int iI;

	for (iI = 0; iI < GC.getNumBuildInfos(); iI++)
	{
		if (isUniqueBuild(iI))
		{
			GC.getBuildInfo((BuildTypes)iI).setCivilizationUnique(true);
		}
	}
}

bool CvCivilizationInfo::hasTrait(int i) const
{
	FAssertMsg(i < GC.getNumTraitInfos(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_pbTraits ? m_pbTraits[i] : false;
}

int CvBuildInfo::getNumPrereqOrTraits() const
{
	return (int)m_aiPrereqOrTraits.size();
}

int CvBuildInfo::getPrereqOrTraits(int i) const
{
	FAssertMsg(i < getNumPrereqOrTraits(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return (i > -1 && i < getNumPrereqOrTraits()) ? m_aiPrereqOrTraits[i] : -1;
}

const std::vector<int>& CvBuildInfo::getPrereqOrTraitsVector() const
{
	return m_aiPrereqOrTraits;
}

int CvBuildInfo::getNumDisableTraits() const
{
	return (int)m_aiDisableTraits.size();
}

int CvBuildInfo::getDisableTraits(int i) const
{
	FAssertMsg(i < getNumDisableTraits(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return (i > -1 && i < getNumDisableTraits()) ? m_aiDisableTraits[i] : -1;
}

const std::vector<int>& CvBuildInfo::getDisableTraitsVector() const
{
	return m_aiDisableTraits;
}

bool CvBuildInfo::isCivilizationUnique() const
{
	return m_bCivilizationUnique;
}

void CvBuildInfo::setCivilizationUnique(bool bNewValue)
{
	m_bCivilizationUnique = bNewValue;
}

int CvBuildInfo::getReplacedBuild() const
{
	return m_iReplacedBuild;
}

int CvBuildInfo::getUnitsFromBuild() const
{
	return m_iUnitsFromBuild;
}

// The edge of the worker's plot (DIRECTION_NORTH, _EAST, _SOUTH or _WEST) where the build digs a river, or NO_DIRECTION
int CvBuildInfo::getRiverEdge() const
{
	return m_iRiverEdge;
}

int CvBuildInfo::getRiverFeature() const
{
	return m_iRiverFeature;
}

// No plot gets more river edges than this from the build (0: no limit)
// bFromAdjacentPlot (added by Trait Workshop): the human player picks the plot, the one of the units or an adjacent one
// (CvGame::handleAction), and the human workers do not walk onto impassable plots to build it (CvUnit::canEnterImpassablePlot)
bool CvBuildInfo::isFromAdjacentPlot() const
{
	return m_bFromAdjacentPlot;
}

int CvBuildInfo::getMaxPlotRiverEdges() const
{
	return m_iMaxPlotRiverEdges;
}

int CvImprovementInfo::getReplacedImprovement() const
{
	return m_iReplacedImprovement;
}

// Land units can enter the impassable plot with this improvement (added by Trait Workshop): see CvPlot::isImprovementPassable()
bool CvImprovementInfo::isMakesPassable() const
{
	return m_bMakesPassable;
}

// bEnemyTerritory (added by Trait Workshop): see CvPlot::isEnemyTerritoryImprovement
bool CvImprovementInfo::isEnemyTerritory() const
{
	return m_bEnemyTerritory;
}

// bTunnel (added by Trait Workshop): an entrance of a tunnel through the mountain range (CvPlot::isTunnelActive)
bool CvImprovementInfo::isTunnel() const
{
	return m_bTunnel;
}

// bRequiresLake (added by Trait Workshop): only on the plots of a lake (CvPlot::canHaveImprovement), for improvements with bWater:
// lakes and the coast of the sea have the same terrain
bool CvImprovementInfo::isRequiresLake() const
{
	return m_bRequiresLake;
}

int CvImprovementInfo::getPassageMoveCost() const
{
	return m_iPassageMoveCost;
}

// bClaimsPlot (added by Trait Workshop): the plot belongs to the player that built the improvement, without a city near (CvOutposts.cpp)
bool CvImprovementInfo::isClaimsPlot() const
{
	return m_bClaimsPlot;
}

// Outpost (added by Trait Workshop): where the improvement can be built, by the cities, and the gold for one that is lost (CvOutposts.cpp)
bool CvImprovementInfo::isOutpostOutsideCityRadius() const
{
	return m_bOutpostOutsideCityRadius;
}

int CvImprovementInfo::getOutpostMaxCityDistance() const
{
	return m_iOutpostMaxCityDistance;
}

int CvImprovementInfo::getOutpostForeignCityExclusionRange() const
{
	return m_iOutpostForeignCityExclusionRange;
}

int CvImprovementInfo::getOutpostCompensationGold() const
{
	return m_iOutpostCompensationGold;
}

// bUpgradeUnworked (added by Trait Workshop): the improvement also grows when no citizen works the plot
bool CvImprovementInfo::isUpgradeUnworked() const
{
	return m_bUpgradeUnworked;
}

// The chance in % that one such improvement is placed in the world when the map is made (added by Trait Workshop): see
// CvMapGenerator::addUniqueImprovements()
int CvImprovementInfo::getUniqueChance() const
{
	return m_iUniqueChance;
}

// PrereqOrTraits (added by Trait Workshop): with iUniqueChance, the improvement is placed only if a civilization or leader in the
// game has one of the traits (CvGame::isTraitListInGame). Test data use it so that the games without the test civilization
// do not get them
int CvImprovementInfo::getNumPrereqOrTraits() const
{
	return (int)m_aiPrereqOrTraits.size();
}

int CvImprovementInfo::getPrereqOrTraits(int i) const
{
	return (i > -1 && i < getNumPrereqOrTraits()) ? m_aiPrereqOrTraits[i] : -1;
}

const std::vector<int>& CvImprovementInfo::getPrereqOrTraitsVector() const
{
	return m_aiPrereqOrTraits;
}

// The plot is impassable while it has this improvement (added by Trait Workshop): see CvPlot::isImpassable()
bool CvImprovementInfo::isImpassable() const
{
	return m_bImpassable;
}

// AdjacentImprovementYieldChanges (added by Trait Workshop): the yields for each adjacent plot with the improvement, or with an
// improvement it upgrades into (CvPlot::getImprovementAdjacentYieldChange)
int CvImprovementInfo::getAdjacentImprovementYieldChange(int iImprovement, int iYield) const
{
	if (iImprovement < 0 || iImprovement >= (int)m_aaiAdjacentImprovementYieldChange.size() || iYield < 0 || iYield >= NUM_YIELD_TYPES)
	{
		return 0;
	}
	return m_aaiAdjacentImprovementYieldChange[iImprovement][iYield];
}

const int* CvImprovementInfo::getAdjacentImprovementYieldChangeArray(int iImprovement) const
{
	if (iImprovement < 0 || iImprovement >= (int)m_aaiAdjacentImprovementYieldChange.size())
	{
		return NULL;
	}
	return &m_aaiAdjacentImprovementYieldChange[iImprovement][0];
}

// AdjacentFeatureYieldChanges (added by Trait Workshop): the yields for each adjacent plot with the feature
int CvImprovementInfo::getAdjacentFeatureYieldChange(int iFeature, int iYield) const
{
	if (iFeature < 0 || iFeature >= (int)m_aaiAdjacentFeatureYieldChange.size() || iYield < 0 || iYield >= NUM_YIELD_TYPES)
	{
		return 0;
	}
	return m_aaiAdjacentFeatureYieldChange[iFeature][iYield];
}

const int* CvImprovementInfo::getAdjacentFeatureYieldChangeArray(int iFeature) const
{
	if (iFeature < 0 || iFeature >= (int)m_aaiAdjacentFeatureYieldChange.size())
	{
		return NULL;
	}
	return &m_aaiAdjacentFeatureYieldChange[iFeature][0];
}

bool CvImprovementInfo::isAdjacentYieldChanges() const
{
	return (!m_aaiAdjacentImprovementYieldChange.empty() || !m_aaiAdjacentFeatureYieldChange.empty());
}

// AdjacentPlotYieldChanges (added by Trait Workshop): the yields given to each adjacent plot of the terrain, whatever is on it
// (CvPlot::getAdjacentPlotYieldChange). TERRAIN_HILL and TERRAIN_PEAK stand for hill and peak plots.
int CvImprovementInfo::getAdjacentPlotYieldChange(int iTerrain, int iYield) const
{
	if (iTerrain < 0 || iTerrain >= (int)m_aaiAdjacentPlotYieldChange.size() || iYield < 0 || iYield >= NUM_YIELD_TYPES)
	{
		return 0;
	}
	return m_aaiAdjacentPlotYieldChange[iTerrain][iYield];
}

const int* CvImprovementInfo::getAdjacentPlotYieldChangeArray(int iTerrain) const
{
	if (iTerrain < 0 || iTerrain >= (int)m_aaiAdjacentPlotYieldChange.size())
	{
		return NULL;
	}
	return &m_aaiAdjacentPlotYieldChange[iTerrain][0];
}

bool CvImprovementInfo::isAdjacentPlotYieldChanges() const
{
	return !m_aaiAdjacentPlotYieldChange.empty();
}

// iUniqueRange (added by Trait Workshop, as C2C): no improvement of the same line within this distance (CvPlot::getImprovementLimit)
int CvImprovementInfo::getUniqueRange() const
{
	return m_iUniqueRange;
}

// iMaxPerCity (added by Trait Workshop): at most this many of the same line in the radius of each city of the builder
int CvImprovementInfo::getMaxPerCity() const
{
	return m_iMaxPerCity;
}

// iMaxPerPlayer (added by Trait Workshop): at most this many of the same line in the territory of the builder
int CvImprovementInfo::getMaxPerPlayer() const
{
	return m_iMaxPerPlayer;
}

// iRange (added by Trait Workshop): the distance of iHealRateChange and iRangeDefenseModifier (0: the plot of the improvement only)
int CvImprovementInfo::getRange() const
{
	return m_iRange;
}

// iHealRateChange (added by Trait Workshop): heal per turn for the units of the team within iRange
int CvImprovementInfo::getHealRateChange() const
{
	return m_iHealRateChange;
}

// iRangeDefenseModifier (added by Trait Workshop): defense for the units of the team within iRange
int CvImprovementInfo::getRangeDefenseModifier() const
{
	return m_iRangeDefenseModifier;
}

// iPlotVisibilityChange (added by Trait Workshop): sight range from the plot for its owner, added to PLOT_VISIBILITY_RANGE
int CvImprovementInfo::getPlotVisibilityChange() const
{
	return m_iPlotVisibilityChange;
}

// iCulture (added by Trait Workshop): culture per turn for the owner of the plot on each plot within iCultureRange
int CvImprovementInfo::getCulture() const
{
	return m_iCulture;
}

// iCultureRange (added by Trait Workshop): the plots within this distance get iCulture and count as within the culture range of the owner
int CvImprovementInfo::getCultureRange() const
{
	return m_iCultureRange;
}

// Transform (added by Trait Workshop): turns of work before the improvement transforms (0: never; CvGame::getImprovementTransformTurns
// scales it with the game speed)
int CvImprovementInfo::getTransformTurns() const
{
	return m_iTransformTurns;
}

// The bonus the improvement uses goes to the city that worked the plot
bool CvImprovementInfo::isTransformAbsorbBonus() const
{
	return m_bTransformAbsorbBonus;
}

// NewImprovementType: what the improvement becomes. NO_IMPROVEMENT: it goes; itself: it stays and counts again
int CvImprovementInfo::getTransformImprovement() const
{
	return m_iTransformImprovement;
}

// PlotChanges: the plot type (PLOT_LAND, PLOT_HILLS, PLOT_PEAK before; not PLOT_PEAK after) changes
int CvImprovementInfo::getNumTransformPlotChanges() const
{
	return (int)m_aTransformPlotChanges.size();
}

int CvImprovementInfo::getTransformPlotChangeFrom(int i) const
{
	FAssertMsg(i > -1 && i < getNumTransformPlotChanges(), "Index out of bounds");
	return (i > -1 && i < getNumTransformPlotChanges()) ? m_aTransformPlotChanges[i].first : NO_PLOT;
}

int CvImprovementInfo::getTransformPlotChangeTo(int i) const
{
	FAssertMsg(i > -1 && i < getNumTransformPlotChanges(), "Index out of bounds");
	return (i > -1 && i < getNumTransformPlotChanges()) ? m_aTransformPlotChanges[i].second : NO_PLOT;
}

// TerrainChanges: the land terrain changes
int CvImprovementInfo::getNumTransformTerrainChanges() const
{
	return (int)m_aTransformTerrainChanges.size();
}

int CvImprovementInfo::getTransformTerrainChangeFrom(int i) const
{
	FAssertMsg(i > -1 && i < getNumTransformTerrainChanges(), "Index out of bounds");
	return (i > -1 && i < getNumTransformTerrainChanges()) ? m_aTransformTerrainChanges[i].first : NO_TERRAIN;
}

int CvImprovementInfo::getTransformTerrainChangeTo(int i) const
{
	FAssertMsg(i > -1 && i < getNumTransformTerrainChanges(), "Index out of bounds");
	return (i > -1 && i < getNumTransformTerrainChanges()) ? m_aTransformTerrainChanges[i].second : NO_TERRAIN;
}

// FeatureChanges: the feature changes (NO_FEATURE before: a plot without feature; after: the feature goes)
int CvImprovementInfo::getNumTransformFeatureChanges() const
{
	return (int)m_aTransformFeatureChanges.size();
}

int CvImprovementInfo::getTransformFeatureChangeFrom(int i) const
{
	FAssertMsg(i > -1 && i < getNumTransformFeatureChanges(), "Index out of bounds");
	return (i > -1 && i < getNumTransformFeatureChanges()) ? m_aTransformFeatureChanges[i].first : NO_FEATURE;
}

int CvImprovementInfo::getTransformFeatureChangeTo(int i) const
{
	FAssertMsg(i > -1 && i < getNumTransformFeatureChanges(), "Index out of bounds");
	return (i > -1 && i < getNumTransformFeatureChanges()) ? m_aTransformFeatureChanges[i].second : NO_FEATURE;
}

// Transform/PlotChanges, TerrainChanges, FeatureChanges (added by Trait Workshop): the pairs in the cache
void readTransformChanges(FDataStreamBase* stream, std::vector< std::pair<int, int> >& aChanges)
{
	int iNum;
	int iFrom;
	int iTo;
	int iI;

	aChanges.clear();
	stream->Read(&iNum);
	for (iI = 0; iI < iNum; iI++)
	{
		stream->Read(&iFrom);
		stream->Read(&iTo);
		aChanges.push_back(std::make_pair(iFrom, iTo));
	}
}

void writeTransformChanges(FDataStreamBase* stream, const std::vector< std::pair<int, int> >& aChanges)
{
	int iI;

	stream->Write((int)aChanges.size());
	for (iI = 0; iI < (int)aChanges.size(); iI++)
	{
		stream->Write(aChanges[iI].first);
		stream->Write(aChanges[iI].second);
	}
}

// Transform (added by Trait Workshop): a type of a pair. Plot types are PLOT_LAND, PLOT_HILLS and PLOT_PEAK, never water; terrains
// are land terrains (not water, not graphical only like hills and peaks); features may be NONE. Returns false for a wrong
// type, after the XML Error message
static bool findTransformChangeType(const CvString& szType, const char* szListTag, int iKind, bool bAfter, int& iType)
{
	char szMessage[1024];
	bool bValid = true;

	iType = -1;
	if (iKind == 0)
	{
		if (szType == "PLOT_LAND")
		{
			iType = PLOT_LAND;
		}
		else if (szType == "PLOT_HILLS")
		{
			iType = PLOT_HILLS;
		}
		else if (szType == "PLOT_PEAK" && !bAfter)
		{
			iType = PLOT_PEAK;
		}
		else
		{
			bValid = false;
		}
	}
	else if (szType.empty() || szType == "NONE")
	{
		bValid = (iKind == 2);
	}
	else
	{
		iType = GC.getInfoTypeForString(szType.GetCString(), true);
		if (iType < 0)
		{
			bValid = false;
		}
		else if (iKind == 1 && (GC.getTerrainInfo((TerrainTypes)iType).isWater() || GC.getTerrainInfo((TerrainTypes)iType).isGraphicalOnly()))
		{
			bValid = false;
		}
	}

	if (!bValid)
	{
		sprintf(szMessage, "Tag: %s in Transform/%s of CIV4ImprovementInfos.xml was incorrect", szType.GetCString(), szListTag);
		gDLL->MessageBox(szMessage, "XML Error");
	}
	return bValid;
}

// Transform (added by Trait Workshop): <szListTag><szItemTag><szFromTag/><szToTag/></szItemTag>...</szListTag>. iKind 0 plot types,
// 1 terrains, 2 features. Terrains and features are loaded before the improvements
void readTransformChanges(CvXMLLoadUtility* pXML, const char* szListTag, const char* szItemTag, const char* szFromTag, const char* szToTag, int iKind, std::vector< std::pair<int, int> >& aChanges)
{
	CvString szFrom;
	CvString szTo;
	int iFrom;
	int iTo;

	aChanges.clear();
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), szListTag))
	{
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), szItemTag))
		{
			do
			{
				szFrom.clear();
				szTo.clear();
				pXML->GetChildXmlValByName(szFrom, szFromTag);
				pXML->GetChildXmlValByName(szTo, szToTag);
				if (findTransformChangeType(szFrom, szListTag, iKind, false, iFrom) && findTransformChangeType(szTo, szListTag, iKind, true, iTo) && iFrom != iTo)
				{
					aChanges.push_back(std::make_pair(iFrom, iTo));
				}
			}
			while (gDLL->getXMLIFace()->LocateNextSiblingNodeByTagName(pXML->GetXML(), const_cast<TCHAR*>(szItemTag)));

			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

// Yields per adjacent peak (added by Trait Workshop, as the terrace farm of Civ5)
int CvImprovementInfo::getAdjacentPeakYieldChange(int i) const
{
	FAssertMsg(i < NUM_YIELD_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_piAdjacentPeakYieldChange ? m_piAdjacentPeakYieldChange[i] : 0;
}

int* CvImprovementInfo::getAdjacentPeakYieldChangeArray()
{
	return m_piAdjacentPeakYieldChange;
}

// A table such as [improvement][yield] (added by Trait Workshop): the number of rows (0 when empty), then each row
void readIntTable(FDataStreamBase* stream, std::vector< std::vector<int> >& aaiTable, int iNumColumns)
{
	int iNumRows;
	int i;

	aaiTable.clear();
	stream->Read(&iNumRows);
	if (iNumRows > 0)
	{
		aaiTable.resize(iNumRows, std::vector<int>(iNumColumns, 0));
		for (i = 0; i < iNumRows; i++)
		{
			stream->Read(iNumColumns, &aaiTable[i][0]);
		}
	}
}

void writeIntTable(FDataStreamBase* stream, const std::vector< std::vector<int> >& aaiTable, int iNumColumns)
{
	int i;

	stream->Write((int)aaiTable.size());
	for (i = 0; i < (int)aaiTable.size(); i++)
	{
		stream->Write(iNumColumns, &aaiTable[i][0]);
	}
}

// Only teams with a player with one of these traits have the bonus on their plots, and it is only placed on the map for them
// (added by Trait Workshop): see CvPlot::getBonusType() and CvGame::isTraitBonusInGame()
int CvBonusInfo::getNumPrereqOrTraits() const
{
	return (int)m_aiPrereqOrTraits.size();
}

int CvBonusInfo::getPrereqOrTraits(int i) const
{
	return m_aiPrereqOrTraits[i];
}

const std::vector<int>& CvBonusInfo::getPrereqOrTraitsVector() const
{
	return m_aiPrereqOrTraits;
}

bool CvBonusInfo::isModifierPerBonus() const
{
	return m_bModifierPerBonus;
}

int CvBonusInfo::getGreatPeopleRateModifier() const
{
	return m_iGreatPeopleRateModifier;
}

int CvBonusInfo::getMaintenanceModifier() const
{
	return m_iMaintenanceModifier;
}

int CvBonusInfo::getHealChange() const
{
	return m_iHealChange;
}

int CvBonusInfo::getHealChangeEnemy() const
{
	return m_iHealChangeEnemy;
}

int CvBonusInfo::getDiscoverRandModifier() const
{
	return m_iDiscoverRandModifier;
}

int CvBonusInfo::getYieldModifier(int i) const
{
	FAssertMsg(i < NUM_YIELD_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_piYieldModifier ? m_piYieldModifier[i] : 0;
}

int* CvBonusInfo::getYieldModifierArray() const
{
	return m_piYieldModifier;
}

int CvBonusInfo::getCommerceModifier(int i) const
{
	FAssertMsg(i < NUM_COMMERCE_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_piCommerceModifier ? m_piCommerceModifier[i] : 0;
}

int* CvBonusInfo::getCommerceModifierArray() const
{
	return m_piCommerceModifier;
}

int CvBonusInfo::getFreePromotion() const
{
	return m_iFreePromotion;
}

int CvBonusInfo::getWanderTurns() const
{
	return m_iWanderTurns;
}

int CvBonusInfo::getWanderRange() const
{
	return m_iWanderRange;
}

int CvBonusInfo::getWanderSettleBonus() const
{
	return m_iWanderSettleBonus;
}

bool CvBonusInfo::isWanderStopTerritory() const
{
	return m_bWanderStopTerritory;
}

bool CvBonusInfo::isWanderStopUnit() const
{
	return m_bWanderStopUnit;
}

bool CvBonusInfo::isWanderStopImprovement() const
{
	return m_bWanderStopImprovement;
}

// PrereqOrTraits (added by Trait Workshop): only the players with one of the traits can use the process (CvPlayer::canMaintain).
// Empty: everyone
const std::vector<int>& CvProcessInfo::getPrereqOrTraitsVector() const
{
	return m_aiPrereqOrTraits;
}

// Excommunication (added by Trait Workshop): the vote is against a full member (VoteSelectionSubData::ePlayer) that a player of
// the team of the secretary general can excommunicate (CvPlayer::canExcommunicate). Passed: CvPlayer::excommunicate
bool CvVoteInfo::isExcommunicate() const
{
	return m_bExcommunicate;
}

// Excommunication/iAnarchyTurns: anarchy of the excommunicated player, times iAnarchyPercent of the game speed
int CvVoteInfo::getExcommunicationAnarchyTurns() const
{
	return m_iExcommunicationAnarchyTurns;
}

// Excommunication/iUnhappiness: unhappiness in its cities with the religion of the vote source
int CvVoteInfo::getExcommunicationUnhappiness() const
{
	return m_iExcommunicationUnhappiness;
}

// Excommunication/iAttitudeChange: attitude of the players with that state religion toward it (negative)
int CvVoteInfo::getExcommunicationAttitudeChange() const
{
	return m_iExcommunicationAttitudeChange;
}

// Excommunication/iDecayTurns: every this many turns (times iAnarchyPercent of the game speed) the unhappiness and the
// attitude move 1 toward 0. 0: they last
int CvVoteInfo::getExcommunicationDecayTurns() const
{
	return m_iExcommunicationDecayTurns;
}

// Excommunication/bStopTrading: the voting members stop trading with it (as bForceNoTrade)
bool CvVoteInfo::isExcommunicationStopTrading() const
{
	return m_bExcommunicationStopTrading;
}

// Crusade (added by Trait Workshop): the vote is against a heathen (a player met by a full member, not a full member, not a
// vassal, with another state religion than the religion of the vote source). Passed: CvPlayer::startCrusade
bool CvVoteInfo::isCrusade() const
{
	return m_bCrusade;
}

// Crusade/bNoStateReligion: the players without a state religion are heathens too
bool CvVoteInfo::isCrusadeNoStateReligion() const
{
	return m_bCrusadeNoStateReligion;
}

// Crusade/iTurns: length of the crusade, times iAnarchyPercent of the game speed
int CvVoteInfo::getCrusadeTurns() const
{
	return m_iCrusadeTurns;
}

// Crusade/bNoPeace: the crusaders and the heathen cannot make peace during the crusade
bool CvVoteInfo::isCrusadeNoPeace() const
{
	return m_bCrusadeNoPeace;
}

// Crusade/PromotionType: the units of the crusaders have it during the crusade
int CvVoteInfo::getCrusadePromotion() const
{
	return m_iCrusadePromotion;
}

// Crusade/iAttitudeChange: attitude of the crusaders toward the heathen during the crusade
int CvVoteInfo::getCrusadeAttitudeChange() const
{
	return m_iCrusadeAttitudeChange;
}

// Crusade/AttitudeThreshold: an AI with the religion of the vote source as state religion votes yes when its attitude
// toward the heathen is this or worse (default ATTITUDE_CAUTIOUS)
int CvVoteInfo::getCrusadeAttitudeThreshold() const
{
	return m_iCrusadeAttitudeThreshold;
}

// Crusade/iDefyMemoryCount: the other voting members remember a player that defies the crusade as MEMORY_DENIED_JOIN_WAR
// this many times (humans too, for the excommunication)
int CvVoteInfo::getCrusadeDefyMemoryCount() const
{
	return m_iCrusadeDefyMemoryCount;
}

// Crusade/bSecretaryGeneralNoWar: the team of the secretary general does not declare war on the heathen (it is a crusader
// only if already at war with it)
bool CvVoteInfo::isCrusadeSecretaryGeneralNoWar() const
{
	return m_bCrusadeSecretaryGeneralNoWar;
}

// Crusade/iCooldownTurns: after a crusade ends, no new crusade against the same player for that many turns (times
// iAnarchyPercent of the game speed)
int CvVoteInfo::getCrusadeCooldownTurns() const
{
	return m_iCrusadeCooldownTurns;
}

// Crusade/CrusaderTraits: each crusader has these traits while it is on the crusade (CvPlayer::changeCrusadeTraits)
int CvVoteInfo::getNumCrusaderTraits() const
{
	return (int)m_aiCrusaderTraits.size();
}

int CvVoteInfo::getCrusaderTraits(int i) const
{
	return (i > -1 && i < getNumCrusaderTraits()) ? m_aiCrusaderTraits[i] : -1;
}

// Crusade/TargetTraits: the player the crusade is against has these traits while the crusade lasts
int CvVoteInfo::getNumCrusadeTargetTraits() const
{
	return (int)m_aiCrusadeTargetTraits.size();
}

int CvVoteInfo::getCrusadeTargetTraits(int i) const
{
	return (i > -1 && i < getNumCrusadeTargetTraits()) ? m_aiCrusadeTargetTraits[i] : -1;
}

// Crusade/bEndOnConversion: the crusade ends when the player it is against has the religion of the crusade as its state
// religion (CvPlayer::doCrusade)
bool CvVoteInfo::isCrusadeEndOnConversion() const
{
	return m_bCrusadeEndOnConversion;
}

// Law (added by Trait Workshop): the vote is a law, in force for everybody until a vote repeals it (CvLaws.cpp)
bool CvVoteInfo::isLaw() const
{
	return m_bLaw;
}

// Law/iRepealThreshold: the percent of the votes that repeals the law
int CvVoteInfo::getLawRepealThreshold() const
{
	return m_iLawRepealThreshold;
}

// Law/GameOptions: the game options that are on while the law is in force (CvGame::isOption)
int CvVoteInfo::getNumLawGameOptions() const
{
	return (int)m_aiLawGameOptions.size();
}

int CvVoteInfo::getLawGameOption(int i) const
{
	return (i > -1 && i < getNumLawGameOptions()) ? m_aiLawGameOptions[i] : -1;
}

// Law/bFreeSeas: the ships enter the waters of every civilization, not the ports (CvUnit::canEnterTerritory)
bool CvVoteInfo::isLawFreeSeas() const
{
	return m_bLawFreeSeas;
}

// Law/bNoNewWars: nobody can declare war on a civilization; the wars that are on go on (CvTeam::canDeclareWar)
bool CvVoteInfo::isLawNoNewWars() const
{
	return m_bLawNoNewWars;
}

// Law/bNoNewVassals: nobody can become a vassal, nor free colonies; the vassals stay (CvTeam::isVassalStateTrading)
bool CvVoteInfo::isLawNoNewVassals() const
{
	return m_bLawNoNewVassals;
}

// Law/bNoSpyMissions: the spies do no missions (CvUnit::canEspionage)
bool CvVoteInfo::isLawNoSpyMissions() const
{
	return m_bLawNoSpyMissions;
}

// Law/bNoHiddenNationality: no unit hides its nationality (CvUnit::isHiddenNationality)
bool CvVoteInfo::isLawNoHiddenNationality() const
{
	return m_bLawNoHiddenNationality;
}

int CvVoteInfo::getNumPrereqOrTraits() const
{
	return (int)m_aiPrereqOrTraits.size();
}

int CvVoteInfo::getPrereqOrTraits(int i) const
{
	return (i > -1 && i < getNumPrereqOrTraits()) ? m_aiPrereqOrTraits[i] : -1;
}

const std::vector<int>& CvVoteInfo::getPrereqOrTraitsVector() const
{
	return m_aiPrereqOrTraits;
}

// PrereqOrTechs (added by Trait Workshop): the team needs one of the techs (and TechPrereq if it has one). Empty: no tech of
// this list is needed
int CvProjectInfo::getNumPrereqOrTechs() const
{
	return (int)m_aiPrereqOrTechs.size();
}

int CvProjectInfo::getPrereqOrTechs(int i) const
{
	FAssertMsg(i < getNumPrereqOrTechs(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_aiPrereqOrTechs[i];
}

// PrereqOrTraits (added by Trait Workshop): only the players with one of the traits can create the project
// (CvPlayer::canCreate). Empty: everyone
int CvProjectInfo::getNumPrereqOrTraits() const
{
	return (int)m_aiPrereqOrTraits.size();
}

int CvProjectInfo::getPrereqOrTraits(int i) const
{
	FAssertMsg(i < getNumPrereqOrTraits(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_aiPrereqOrTraits[i];
}

const std::vector<int>& CvProjectInfo::getPrereqOrTraitsVector() const
{
	return m_aiPrereqOrTraits;
}

// RelocateDirection (added by Trait Workshop): the project moves the city that creates it one plot that way
// (CvCity::canRelocate, CvCity::relocate). NO_DIRECTION: an ordinary project
int CvProjectInfo::getRelocateDirection() const
{
	return m_iRelocateDirection;
}

// bPrereqHolyCity (added by Trait Workshop): only the holy city of a religion can create the project (CvCity::canCreate)
bool CvProjectInfo::isPrereqHolyCity() const
{
	return m_bPrereqHolyCity;
}

// iStockPerEra (added by Trait Workshop): each era of a player allows the project this many times more, and what was not used stays
// for later (CvPlayer::getProjectStock). 0: no such limit
int CvProjectInfo::getStockPerEra() const
{
	return m_iStockPerEra;
}

// iCostGrowthPercent (added by Trait Workshop): the cost grows by this percent, compounding, for every time that the player has
// created the project (CvPlayer::growProjectCost), as the tag of the units with the same name does
int CvProjectInfo::getCostGrowthPercent() const
{
	return m_iCostGrowthPercent;
}

// PrereqOrTraits (added by Trait Workshop): CvCity::canConstruct of the headquarters
int CvCorporationInfo::getNumPrereqOrTraits() const
{
	return (int)m_aiPrereqOrTraits.size();
}

int CvCorporationInfo::getPrereqOrTraits(int i) const
{
	return (i > -1 && i < (int)m_aiPrereqOrTraits.size()) ? m_aiPrereqOrTraits[i] : NO_TRAIT;
}

const std::vector<int>& CvCorporationInfo::getPrereqOrTraitsVector() const
{
	return m_aiPrereqOrTraits;
}

// Reads a list of yield changes such as <TerrainYieldChanges>: each item has the type tag (TerrainType) and
// the yields tag (Yields). The types are kept as strings, because some (improvements) are loaded after traits.
void readYieldChanges(CvXMLLoadUtility* pXML, const TCHAR* szListTag, const TCHAR* szItemTag, const TCHAR* szTypeTag, const TCHAR* szYieldsTag, std::vector<CvString>& aszTypes, std::vector< std::vector<int> >& aaiYields, bool bCommerce)
{
	CvString szTextVal;
	int* paiYields;

	aszTypes.clear();
	aaiYields.clear();

	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), szListTag))
	{
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), szItemTag))
		{
			do
			{
				szTextVal = "";
				pXML->GetChildXmlValByName(szTextVal, szTypeTag);
				if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), szYieldsTag))
				{
					paiYields = NULL;
					// bCommerce: a list of commerce (<CommerceChanges>) instead of yields (added by Trait Workshop)
					if (bCommerce)
					{
						pXML->SetCommerce(&paiYields);
					}
					else
					{
						pXML->SetYields(&paiYields);
					}
					if (paiYields != NULL)
					{
						aszTypes.push_back(szTextVal);
						aaiYields.push_back(std::vector<int>(paiYields, paiYields + (bCommerce ? NUM_COMMERCE_TYPES : NUM_YIELD_TYPES)));
						SAFE_DELETE_ARRAY(paiYields);
					}

					gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
				}
			}
			while (gDLL->getXMLIFace()->LocateNextSiblingNodeByTagName(pXML->GetXML(), const_cast<TCHAR*>(szItemTag)));

			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

// Turns the types and yields from readYieldChanges() into one row per info (iNumInfos), or an empty result when
// nothing is set. An unknown type shows the same message as FindInInfoClass (szFile: the file for the message).
void resolveYieldChanges(const TCHAR* szListTag, const std::vector<CvString>& aszTypes, const std::vector< std::vector<int> >& aaiYields, int iNumInfos, std::vector< std::vector<int> >& aaiYieldChanges, int iNumValues, const TCHAR* szFile)
{
	char szMessage[1024];
	int iIndex;
	int i;

	aaiYieldChanges.clear();

	for (i = 0; i < (int)aszTypes.size(); i++)
	{
		iIndex = GC.getInfoTypeForString(aszTypes[i].GetCString(), true);
		if (iIndex < 0)
		{
			if (aszTypes[i] != "NONE" && !aszTypes[i].empty())
			{
				sprintf(szMessage, "Tag: %s in %s of %s was incorrect", aszTypes[i].GetCString(), szListTag, szFile);
				gDLL->MessageBox(szMessage, "XML Error");
			}
			continue;
		}

		if (aaiYieldChanges.empty())
		{
			aaiYieldChanges.resize(iNumInfos, std::vector<int>(iNumValues, 0));
		}
		aaiYieldChanges[iIndex] = aaiYields[i];
	}
}

// Reads a list of types such as <NoObsolescence><BuildingClasses>, which holds any number of type tags (BuildingClassType).
// The types are kept as strings, because some (building classes) are loaded after traits.
void readTypeList(CvXMLLoadUtility* pXML, const TCHAR* szListTag, std::vector<CvString>& aszTypes)
{
	CvString szTextVal;
	int iNumSibs;
	int j;

	aszTypes.clear();

	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), szListTag))
	{
		if (pXML->SkipToNextVal())
		{
			iNumSibs = gDLL->getXMLIFace()->GetNumChildren(pXML->GetXML());

			if (0 < iNumSibs)
			{
				if (pXML->GetChildXmlVal(szTextVal))
				{
					for (j = 0; j < iNumSibs; j++)
					{
						aszTypes.push_back(szTextVal);

						if (!pXML->GetNextXmlVal(szTextVal))
						{
							break;
						}
					}

					gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
				}
			}
		}

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

int CvEventTriggerInfo::getNumPrereqOrTraits() const
{
	return (int)m_aiPrereqOrTraits.size();
}

int CvEventTriggerInfo::getPrereqOrTraits(int i) const
{
	FAssertMsg(i < getNumPrereqOrTraits(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return (i > -1 && i < getNumPrereqOrTraits()) ? m_aiPrereqOrTraits[i] : -1;
}

const std::vector<int>& CvEventTriggerInfo::getPrereqOrTraitsVector() const
{
	return m_aiPrereqOrTraits;
}

// bNoIgnore (added by Trait Workshop): the choice of Events/bIgnore of the traits is not in the popup of this trigger, the AI with
// bIgnore does not ignore it, and Events/bAvoidBad does not leave it out. For the parts of the chains (stories), which
// would stop there
bool CvEventTriggerInfo::isNoIgnore() const
{
	return m_bNoIgnore;
}

// PrereqOrTraits (added by Trait Workshop): only the players with one of the traits can do the mission
// (CvPlayer::isEspionageMissionAllowed). Empty: everyone
const std::vector<int>& CvEspionageMissionInfo::getPrereqOrTraitsVector() const
{
	return m_aiPrereqOrTraits;
}

// DisableTraits (added by Trait Workshop): the players with one of the traits cannot do the mission. With PrereqOrTraits on a
// stronger copy of a mission, a trait replaces the mission (CvPlayer::isEspionageMissionAllowed)
const std::vector<int>& CvEspionageMissionInfo::getDisableTraitsVector() const
{
	return m_aiDisableTraits;
}

// bKillGreatPerson (added by Trait Workshop): removes a settled great person (a free specialist of a great person) of the
// city. Two phases: the player chooses the type, as the buildings of ESPIONAGEMISSION_DESTROY_BUILDING
bool CvEspionageMissionInfo::isKillGreatPerson() const
{
	return m_bKillGreatPerson;
}

// bKidnapGreatPerson (added by Trait Workshop): as bKillGreatPerson, and the great person unit appears in the capital of the
// player who does the mission
bool CvEspionageMissionInfo::isKidnapGreatPerson() const
{
	return m_bKidnapGreatPerson;
}

// bSwitchAnyCivic (added by Trait Workshop): with iSwitchCivicCostFactor, the player can force any civic the target can adopt
// and does not run, not only the civics the player runs
bool CvEspionageMissionInfo::isSwitchAnyCivic() const
{
	return m_bSwitchAnyCivic;
}

// bSwitchAnyReligion (added by Trait Workshop): with iSwitchReligionCostFactor, the player can force any religion the target can
// adopt as state religion and does not have as state religion, not only the state religion of the player
bool CvEspionageMissionInfo::isSwitchAnyReligion() const
{
	return m_bSwitchAnyReligion;
}

// bSwitchNoReligion (added by Trait Workshop): with iSwitchReligionCostFactor, the player can also abolish the state religion of
// the target. The extra data of the mission is then GC.getNumReligionInfos()
bool CvEspionageMissionInfo::isSwitchNoReligion() const
{
	return m_bSwitchNoReligion;
}

// bSeeWonderProduction, bSeeWarPlans and bSeeHiddenAttitude (added by Trait Workshop), for passive missions: while the player has the
// espionage points, the player sees what Reveal of the traits shows, for this target only (CvPlayer::canSeeWonderProduction ...)
bool CvEspionageMissionInfo::isSeeWonderProduction() const
{
	return m_bSeeWonderProduction;
}

bool CvEspionageMissionInfo::isSeeWarPlans() const
{
	return m_bSeeWarPlans;
}

bool CvEspionageMissionInfo::isSeeHiddenAttitude() const
{
	return m_bSeeHiddenAttitude;
}

// SmuggleBonuses (added by Trait Workshop): on a plot of another civilization with one of the resources, the mission adds the
// resource to the capital of the player (CvSmuggling.cpp). Empty: the mission does not smuggle
const std::vector<int>& CvEspionageMissionInfo::getSmuggleBonusesVector() const
{
	return m_aiSmuggleBonuses;
}

// BuyCity (added by Trait Workshop, CvBuyCity.cpp), for a mission with iBuyCityCostFactor. bNoCapital: not the capitals
bool CvEspionageMissionInfo::isBuyCityNoCapital() const
{
	return m_bBuyCityNoCapital;
}

// BuyCity/bArmy: only in a war and with a land unit of the player next to the city. The strongest one marches in, and the enemies in
// the city have to leave
bool CvEspionageMissionInfo::isBuyCityArmy() const
{
	return m_bBuyCityArmy;
}

// BuyCity/iCostPerPopulation: % of the price for each citizen after the first
int CvEspionageMissionInfo::getBuyCityCostPerPopulation() const
{
	return m_iBuyCityCostPerPopulation;
}

// BuyCity/iCostPerDefender: % of the price for each unit that defends the city
int CvEspionageMissionInfo::getBuyCityCostPerDefender() const
{
	return m_iBuyCityCostPerDefender;
}

// The Python hooks and the Actions (added by Trait Workshop): CvInfoEvents.h has the events, CvCity::setHasReligion and CvPlayer::foundReligion run them
const TCHAR* CvReligionInfo::getFontSymbolOf() const
{
	return m_szFontSymbolOf;
}

const CvInfoEvents& CvReligionInfo::getEvents() const
{
	return m_kEvents;
}

void CvReligionInfo::resolveActions(int iInfo)
{
	m_kEvents.resolveTypes(ACTION_OWNER_RELIGION, iInfo, getType());
}

const TCHAR* CvReligionInfo::getPythonHookByTag(const char* szTag) const
{
	return m_kEvents.getPythonByTag(szTag);
}

int CvReligionInfo::getNumActions() const
{
	return m_kEvents.getActions().getNumActions();
}

const TCHAR* CvReligionInfo::getActionWhen(int i) const
{
	return m_kEvents.getActions().getWhen(i);
}

const TCHAR* CvReligionInfo::getActionPython(int i) const
{
	return m_kEvents.getActions().getPython(i);
}

const TCHAR* CvReligionInfo::getActionPyCondition(int i) const
{
	return m_kEvents.getActions().getPyCondition(i);
}

// The Python hooks and the Actions (added by Trait Workshop): CvInfoEvents.h has the events, CvGame::makeCorporationFounded and CvCity::setHasCorporation run them
const TCHAR* CvCorporationInfo::getFontSymbolOf() const
{
	return m_szFontSymbolOf;
}

const CvInfoEvents& CvCorporationInfo::getEvents() const
{
	return m_kEvents;
}

void CvCorporationInfo::resolveActions(int iInfo)
{
	m_kEvents.resolveTypes(ACTION_OWNER_CORPORATION, iInfo, getType());
}

const TCHAR* CvCorporationInfo::getPythonHookByTag(const char* szTag) const
{
	return m_kEvents.getPythonByTag(szTag);
}

int CvCorporationInfo::getNumActions() const
{
	return m_kEvents.getActions().getNumActions();
}

const TCHAR* CvCorporationInfo::getActionWhen(int i) const
{
	return m_kEvents.getActions().getWhen(i);
}

const TCHAR* CvCorporationInfo::getActionPython(int i) const
{
	return m_kEvents.getActions().getPython(i);
}

const TCHAR* CvCorporationInfo::getActionPyCondition(int i) const
{
	return m_kEvents.getActions().getPyCondition(i);
}

// The Python hooks and the Actions (added by Trait Workshop): CvInfoEvents.h has the events, CvCity::popOrder runs them
const CvInfoEvents& CvProjectInfo::getEvents() const
{
	return m_kEvents;
}

void CvProjectInfo::resolveActions(int iInfo)
{
	m_kEvents.resolveTypes(ACTION_OWNER_PROJECT, iInfo, getType());
}

const TCHAR* CvProjectInfo::getPythonHookByTag(const char* szTag) const
{
	return m_kEvents.getPythonByTag(szTag);
}

int CvProjectInfo::getNumActions() const
{
	return m_kEvents.getActions().getNumActions();
}

const TCHAR* CvProjectInfo::getActionWhen(int i) const
{
	return m_kEvents.getActions().getWhen(i);
}

const TCHAR* CvProjectInfo::getActionPython(int i) const
{
	return m_kEvents.getActions().getPython(i);
}

const TCHAR* CvProjectInfo::getActionPyCondition(int i) const
{
	return m_kEvents.getActions().getPyCondition(i);
}

// The Python hooks and the Actions (added by Trait Workshop): CvInfoEvents.h has the events, CvUnit::doImprovementBuiltEvent and CvUnit::pillage run them
const CvInfoEvents& CvImprovementInfo::getEvents() const
{
	return m_kEvents;
}

void CvImprovementInfo::resolveActions(int iInfo)
{
	m_kEvents.resolveTypes(ACTION_OWNER_IMPROVEMENT, iInfo, getType());
}

const TCHAR* CvImprovementInfo::getPythonHookByTag(const char* szTag) const
{
	return m_kEvents.getPythonByTag(szTag);
}

int CvImprovementInfo::getNumActions() const
{
	return m_kEvents.getActions().getNumActions();
}

const TCHAR* CvImprovementInfo::getActionWhen(int i) const
{
	return m_kEvents.getActions().getWhen(i);
}

const TCHAR* CvImprovementInfo::getActionPython(int i) const
{
	return m_kEvents.getActions().getPython(i);
}

const TCHAR* CvImprovementInfo::getActionPyCondition(int i) const
{
	return m_kEvents.getActions().getPyCondition(i);
}

// iAIWeight of the infos that had none (added by Trait Workshop): added to the value of the AI evaluation

int CvPromotionInfo::getAIWeight() const
{
	return m_iAIWeight;
}

int CvImprovementInfo::getAIWeight() const
{
	return m_iAIWeight;
}

int CvProjectInfo::getAIWeight() const
{
	return m_iAIWeight;
}

int CvReligionInfo::getAIWeight() const
{
	return m_iAIWeight;
}

int CvCorporationInfo::getAIWeight() const
{
	return m_iAIWeight;
}

// DislikedCivics, DislikedReligions and BonusPreferences of the leaders (added by Trait Workshop): what the leader likes and
// dislikes, for the AI only (CvPlayerAI::AI_getPreferenceAttitude, AI_preferenceValue)

// StartLeader (added by Trait Workshop): the leader a game begins with instead of this one (CvPlayer::replaceByStartLeader). A string,
// as it may be a leader further down in the file
const char* CvLeaderHeadInfo::getStartLeader() const
{
	return m_szStartLeader;
}

AgendaTypes CvLeaderHeadInfo::getAgendaType(const char* szType)
{
	static const char* const aszTypes[NUM_AGENDA_TYPES] = { "AGENDA_LIBERATED_CITIES", "AGENDA_OCCUPIED_CITIES" };
	int iI;

	for (iI = 0; iI < NUM_AGENDA_TYPES; iI++)
	{
		if (strcmp(szType, aszTypes[iI]) == 0)
		{
			return (AgendaTypes)iI;
		}
	}

	return NO_AGENDA;
}

int CvLeaderHeadInfo::getAgendaAttitudeChange(int iAgenda) const
{
	FAssertMsg(iAgenda >= 0 && iAgenda < NUM_AGENDA_TYPES, "Index out of bounds");
	return m_aAgendas[iAgenda].iAttitudeChange;
}

int CvLeaderHeadInfo::getAgendaMaxAttitudeChange(int iAgenda) const
{
	FAssertMsg(iAgenda >= 0 && iAgenda < NUM_AGENDA_TYPES, "Index out of bounds");
	return m_aAgendas[iAgenda].iMaxAttitudeChange;
}

const char* CvLeaderHeadInfo::getAgendaAttitudeText(int iAgenda) const
{
	FAssertMsg(iAgenda >= 0 && iAgenda < NUM_AGENDA_TYPES, "Index out of bounds");
	return m_aAgendas[iAgenda].szAttitudeText;
}

const char* CvLeaderHeadInfo::getAgendaPediaText(int iAgenda) const
{
	FAssertMsg(iAgenda >= 0 && iAgenda < NUM_AGENDA_TYPES, "Index out of bounds");
	return m_aAgendas[iAgenda].szPediaText;
}

int CvLeaderHeadInfo::getLiberateAttitudeThreshold() const
{
	return m_iLiberateAttitudeThreshold;
}

int CvLeaderHeadInfo::getNumPreferences(int iList) const
{
	FAssertMsg(iList >= 0 && iList < NUM_LEADER_PREFERENCE_TYPES, "Index out of bounds");
	return (iList >= 0 && iList < NUM_LEADER_PREFERENCE_TYPES) ? (int)m_aPreferences[iList].size() : 0;
}

int CvLeaderHeadInfo::getPreferenceType(int iList, int i) const
{
	FAssertMsg(i >= 0 && i < getNumPreferences(iList), "Index out of bounds");
	return (i >= 0 && i < getNumPreferences(iList)) ? m_aPreferences[iList][i].iType : -1;
}

int CvLeaderHeadInfo::getPreferenceAttitude(int iList, int i) const
{
	FAssertMsg(i >= 0 && i < getNumPreferences(iList), "Index out of bounds");
	return (i >= 0 && i < getNumPreferences(iList)) ? m_aPreferences[iList][i].iAttitude : 0;
}

int CvLeaderHeadInfo::getPreferenceValuePercent(int iList, int iType) const
{
	int iNumPreferences = getNumPreferences(iList);
	int iI;

	for (iI = 0; iI < iNumPreferences; iI++)
	{
		if (m_aPreferences[iList][iI].iType == iType)
		{
			return m_aPreferences[iList][iI].iValuePercent;
		}
	}

	return 100;
}
