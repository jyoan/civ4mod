#pragma once

//  $Header:
//------------------------------------------------------------------------------------------------
//
//  FILE:    CvInfos.h
//
//  PURPOSE: All Civ4 info classes and the base class for them
//
//------------------------------------------------------------------------------------------------
//  Copyright (c) 2003 Firaxis Games, Inc. All rights reserved.
//------------------------------------------------------------------------------------------------
#ifndef CV_INFO_H
#define CV_INFO_H

#pragma warning( disable: 4251 )		// needs to have dll-interface to be used by clients of class
#pragma warning( disable: 4127 )

#include "CvActions.h"	// added by Trait Workshop
#include "CvExtraTrainedUnits.h"	// added by Trait Workshop
#include "CvUnitEvents.h"	// added by Trait Workshop
#include "CvInfoEvents.h"	// added by Trait Workshop

class CvXMLLoadUtility;

// StartBiasLatitudes of the civilizations and StartBias/Latitudes of the traits (added by Trait Workshop, CvStartBias.cpp): the % for a
// start between the two latitudes, both included. South of the equator is negative
struct StartBiasLatitude
{
	int iMin;
	int iMax;
	int iPercent;

	static void read(CvXMLLoadUtility* pXML, const char* szList, const char* szOwner, std::vector<StartBiasLatitude>& aLatitudes);
};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvInfoBase
//
//  DESC:   The base class for all info classes to inherit from.  This gives us
//			the base description and type strings
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvInfoBase
{
//---------------------------------------PUBLIC INTERFACE---------------------------------
public:
	DllExport CvInfoBase();
	DllExport virtual ~CvInfoBase();

	virtual void reset();

	DllExport bool isGraphicalOnly() const;										// Exposed to Python

	DllExport const TCHAR* getType() const;										// Exposed to Python
	virtual const TCHAR* getButton() const;					// Exposed to Python

	// for python wide string handling
	std::wstring pyGetTextKey() { return getTextKeyWide(); }						// Exposed to Python
	std::wstring pyGetDescription() { return getDescription(0); }					// Exposed to Python
	std::wstring pyGetDescriptionForm(uint uiForm) { return getDescription(uiForm); }	// Exposed to Python
	std::wstring pyGetText() { return getText(); }									// Exposed to Python
	std::wstring pyGetCivilopedia() { return getCivilopedia(); }					// Exposed to Python
	std::wstring pyGetHelp() { return getHelp(); }									// Exposed to Python
	std::wstring pyGetStrategy() { return getStrategy(); }							// Exposed to Python

	DllExport const wchar* getTextKeyWide() const;
	DllExport const wchar* getDescription(uint uiForm = 0) const;
	DllExport const wchar* getText() const;
	const wchar* getCivilopedia() const;
	DllExport const wchar* getHelp() const;		
	const wchar* getStrategy() const;	

	bool isMatchForLink(std::wstring szLink, bool bKeysOnly) const;

	virtual void read(FDataStreamBase* pStream);
	virtual void write(FDataStreamBase* pStream);

	virtual bool read(CvXMLLoadUtility* pXML);
	virtual bool readPass2(CvXMLLoadUtility* pXML) { pXML; FAssertMsg(false, "Override this"); return false; }
	virtual bool readPass3() { FAssertMsg(false, "Override this"); return false; }

protected:

	bool doneReadingXML(CvXMLLoadUtility* pXML);

	bool m_bGraphicalOnly;

	CvString m_szType;
	CvString m_szButton;				// Used for Infos that don't require an ArtAssetInfo
	CvWString m_szTextKey;
	CvWString m_szCivilopediaKey;
	CvWString m_szHelpKey;
	CvWString m_szStrategyKey;

	// translated text
	std::vector<CvString> m_aszExtraXMLforPass3;
	mutable std::vector<CvWString> m_aCachedDescriptions;
	mutable CvWString m_szCachedText;
	mutable CvWString m_szCachedHelp;
	mutable CvWString m_szCachedStrategy;
	mutable CvWString m_szCachedCivilopedia;
};

//
// holds the scale for scalable objects
//
class CvScalableInfo
{
public:

	DllExport CvScalableInfo() : m_fScale(1.0f), m_fInterfaceScale(1.0f) { }

	DllExport float getScale() const;
	DllExport void setScale(float fScale);

	DllExport float getInterfaceScale() const;
	DllExport void setInterfaceScale(float fInterfaceScale);

	bool read(CvXMLLoadUtility* pXML);

protected:

	float m_fScale;			// Exposed to Python
	float m_fInterfaceScale;	//!< the scale of the unit appearing in the interface screens
};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//  CLASS:      CvHotkeyInfo
//!  \brief			holds the hotkey info for an info class
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvHotkeyInfo : public CvInfoBase
{
public:
	//constructor
	DllExport CvHotkeyInfo();
	//destructor
	DllExport virtual ~CvHotkeyInfo();

	bool read(CvXMLLoadUtility* pXML);

	DllExport virtual void read(FDataStreamBase* pStream);
	DllExport virtual void write(FDataStreamBase* pStream);

	DllExport int getActionInfoIndex() const;
	DllExport void setActionInfoIndex(int i);

	DllExport int getHotKeyVal() const;
	DllExport void setHotKeyVal(int i);
	DllExport int getHotKeyPriority() const;
	DllExport void setHotKeyPriority(int i);
	DllExport int getHotKeyValAlt() const;
	DllExport void setHotKeyValAlt(int i);
	DllExport int getHotKeyPriorityAlt() const;
	DllExport void setHotKeyPriorityAlt(int i);
	DllExport int getOrderPriority() const;
	DllExport void setOrderPriority(int i);

	DllExport bool isAltDown() const;
	DllExport void setAltDown(bool b);
	DllExport bool isShiftDown() const;
	DllExport void setShiftDown(bool b);
	DllExport bool isCtrlDown() const;
	DllExport void setCtrlDown(bool b);
	DllExport bool isAltDownAlt() const;
	DllExport void setAltDownAlt(bool b);
	DllExport bool isShiftDownAlt() const;
	DllExport void setShiftDownAlt(bool b);
	DllExport bool isCtrlDownAlt() const;
	DllExport void setCtrlDownAlt(bool b);

	DllExport const TCHAR* getHotKey() const;			// Exposed to Python
	DllExport void setHotKey(const TCHAR* szVal);

	DllExport std::wstring getHotKeyDescription() const;
	DllExport void setHotKeyDescription(const wchar* szHotKeyDescKey, const wchar* szHotKeyAltDescKey, const wchar* szHotKeyString);

protected:

	int m_iActionInfoIndex;

	int m_iHotKeyVal;
	int m_iHotKeyPriority;
	int m_iHotKeyValAlt;
	int m_iHotKeyPriorityAlt;
	int m_iOrderPriority;

	bool m_bAltDown;
	bool m_bShiftDown;
	bool m_bCtrlDown;
	bool m_bAltDownAlt;
	bool m_bShiftDownAlt;
	bool m_bCtrlDownAlt;

	CvString m_szHotKey;
	CvWString m_szHotKeyDescriptionKey;
	CvWString m_szHotKeyAltDescriptionKey;
	CvWString m_szHotKeyString;

};

class CvDiplomacyResponse
{
//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	DllExport CvDiplomacyResponse();
	DllExport virtual ~CvDiplomacyResponse();

	DllExport int getNumDiplomacyText();
	DllExport void setNumDiplomacyText(int i);

	DllExport bool getCivilizationTypes(int i);
	DllExport bool* getCivilizationTypes() const;
	DllExport void setCivilizationTypes(int i, bool bVal);

	DllExport bool getLeaderHeadTypes(int i);
	DllExport bool* getLeaderHeadTypes() const;
	DllExport void setLeaderHeadTypes(int i, bool bVal);

	DllExport bool getAttitudeTypes(int i) const;
	DllExport bool* getAttitudeTypes() const;
	DllExport void setAttitudeTypes(int i, bool bVal);

	DllExport bool getDiplomacyPowerTypes(int i);
	DllExport bool* getDiplomacyPowerTypes() const;
	DllExport void setDiplomacyPowerTypes(int i, bool bVal);

	DllExport const TCHAR* getDiplomacyText(int i) const;
	DllExport const CvString* getDiplomacyText() const;
	DllExport void setDiplomacyText(int i, CvString szText);

	DllExport void read(FDataStreamBase* stream);
	DllExport void write(FDataStreamBase* stream);
	bool read(CvXMLLoadUtility* pXML);

protected:
	int m_iNumDiplomacyText;
	bool* m_pbCivilizationTypes;
	bool* m_pbLeaderHeadTypes;
	bool* m_pbAttitudeTypes;
	bool* m_pbDiplomacyPowerTypes;
	CvString* m_paszDiplomacyText;
};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvSpecialistInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvSpecialistInfo : public CvHotkeyInfo
{
//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	CvSpecialistInfo();
	virtual ~CvSpecialistInfo();

	int getGreatPeopleUnitClass() const;		// Exposed to Python
	int getGreatPeopleRateChange() const;		// Exposed to Python
	int getMissionType() const;							// Exposed to Python
	void setMissionType(int iNewType);
	int getExperience() const;				// Exposed to Python
	int getHappiness() const;				// Exposed to Python (added by Trait Workshop)
	int getHealth() const;				// Exposed to Python (added by Trait Workshop)

	// City effects of each specialist of this type in the city (added by Trait Workshop): see CvCity::processSpecialist
	int getYieldModifier(int i) const;				// Exposed to Python
	int getMaintenanceModifier() const;				// Exposed to Python
	int getEspionageDefense() const;				// Exposed to Python
	int getGreatPeopleRateModifier() const;				// Exposed to Python
	int getDefense() const;				// Exposed to Python
	int getBombardDefense() const;				// Exposed to Python
	int getDomesticGreatGeneralRateModifier() const;				// Exposed to Python
	int getFeatureHappinessChange(int i) const;				// Exposed to Python
	int getExtraSpecialistCommerce(int i) const;				// Exposed to Python
	int getCommerceModifier(int i) const;				// Exposed to Python
	int getFreeSpecialistCount(int i) const;				// Exposed to Python
	bool isNoUnhappiness() const;				// Exposed to Python
	bool isNoAnarchyDisorder() const;				// Exposed to Python
	bool isExclusiveSettle() const;				// Exposed to Python
	bool isAnyFeatureHappiness() const;
	bool isAnyExtraSpecialistCommerce() const;

	bool isVisible() const;				// Exposed to Python

	// Arrays

	int getYieldChange(int i) const;		// Exposed to Python
	const int* getYieldChangeArray() const;		// Exposed to Python - For Moose - CvWidgetData
	int getCommerceChange(int i) const;		// Exposed to Python
	int getFlavorValue(int i) const;		// Exposed to Python

	const TCHAR* getTexture() const;				// Exposed to Python
	void setTexture(const TCHAR* szVal);

	bool read(CvXMLLoadUtility* pXML);

	// added by Trait Workshop: the tags of the mod (CvInfoBlocks.cpp)
	void initTraitWorkshop();
	void uninitTraitWorkshop();
	void readTraitWorkshop(CvXMLLoadUtility* pXML);
	bool readPass3();		// added by Trait Workshop: the features are loaded after the specialists

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------

protected:

	int m_iGreatPeopleUnitClass;		// Exposed to Python
	int m_iGreatPeopleRateChange;		// Exposed to Python
	int m_iMissionType;
	int m_iExperience;
	int m_iHappiness;	// added by Trait Workshop
	int m_iHealth;	// added by Trait Workshop
	int m_iMaintenanceModifier;	// added by Trait Workshop
	int m_iEspionageDefense;	// added by Trait Workshop
	int m_iGreatPeopleRateModifier;	// added by Trait Workshop
	int m_iDefense;	// added by Trait Workshop
	int m_iBombardDefense;	// added by Trait Workshop
	int m_iDomesticGreatGeneralRateModifier;	// added by Trait Workshop
	bool m_bNoUnhappiness;	// added by Trait Workshop
	bool m_bNoAnarchyDisorder;	// added by Trait Workshop
	bool m_bExclusiveSettle;	// added by Trait Workshop

	int* m_piYieldModifier;	// added by Trait Workshop
	int* m_piExtraSpecialistCommerce;	// added by Trait Workshop
	int* m_piCommerceModifier;	// added by Trait Workshop
	std::vector<int> m_aiFreeSpecialistCount;	// added by Trait Workshop, empty when not set (indexed by specialist after readPass3)
	std::vector<CvString> m_aszFreeSpecialistTypes;	// read() keeps the types as strings until readPass3()
	std::vector<int> m_aiFreeSpecialistValues;
	std::vector<int> m_aiFeatureHappinessChange;	// added by Trait Workshop, empty when not set (indexed by feature after readPass3)
	std::vector<CvString> m_aszFeatureHappinessTypes;	// read() keeps the types as strings until readPass3()
	std::vector<int> m_aiFeatureHappinessValues;

	bool m_bVisible;				// Exposed to Python

	CvString m_szTexture;

	// Arrays

	int* m_piYieldChange;
	int* m_piCommerceChange;
	int* m_piFlavorValue;

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvTechInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvTechInfo : public CvInfoBase
{

friend class CvXMLLoadUtility;

//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	CvTechInfo();
	virtual ~CvTechInfo();

	int getAdvisorType() const;						// Exposed to Python
	int getAIWeight() const;							// Exposed to Python
	int getAITradeModifier() const;				// Exposed to Python
	int getResearchCost() const;					// Exposed to Python
	int getAdvancedStartCost() const;				// Exposed to Python
	int getAdvancedStartCostIncrease() const;				// Exposed to Python
	int getEra() const;										// Exposed to Python
	int getTradeRoutes() const;						// Exposed to Python
	int getFeatureProductionModifier() const;	// Exposed to Python
	int getWorkerSpeedModifier() const;		// Exposed to Python
	int getFirstFreeUnitClass() const;		// Exposed to Python
	int getHealth() const;								// Exposed to Python
	int getHappiness() const;							// Exposed to Python
	int getFirstFreeTechs() const;				// Exposed to Python
	int getAssetValue() const;						// Exposed to Python
	int getPowerValue() const;						// Exposed to Python

	int getGridX() const;									// Exposed to Python
	int getGridY() const;									// Exposed to Python

	bool isRepeat() const;								// Exposed to Python
	bool isTrade() const;									// Exposed to Python
	bool isDisable() const;								// Exposed to Python
	bool isGoodyTech() const;							// Exposed to Python
	bool isExtraWaterSeeFrom() const;			// Exposed to Python
	bool isMapCentering() const;					// Exposed to Python
	bool isMapVisible() const;						// Exposed to Python
	bool isMapTrading() const;						// Exposed to Python
	bool isTechTrading() const;						// Exposed to Python
	bool isGoldTrading() const;						// Exposed to Python
	bool isOpenBordersTrading() const;		// Exposed to Python
	bool isDefensivePactTrading() const;	// Exposed to Python
	bool isPermanentAllianceTrading() const;	// Exposed to Python
	bool isVassalStateTrading() const;	// Exposed to Python
	bool isBridgeBuilding() const;				// Exposed to Python
	bool isIrrigation() const;						// Exposed to Python
	bool isIgnoreIrrigation() const;			// Exposed to Python
	bool isWaterWork() const;							// Exposed to Python
	bool isRiverTrade() const;							// Exposed to Python

	std::wstring getQuote() const;	// Exposed to Python
	void setQuoteKey(const TCHAR* szVal);
	const TCHAR* getSound() const;				// Exposed to Python
	void setSound(const TCHAR* szVal);
	const TCHAR* getSoundMP() const;			// Exposed to Python
	void setSoundMP(const TCHAR* szVal);

	// Arrays

	int getDomainExtraMoves(int i) const;	// Exposed to Python
	int getFlavorValue(int i) const;			// Exposed to Python
	int getPrereqOrTechs(int i) const;		// Exposed to Python
	int getPrereqAndTechs(int i) const;		// Exposed to Python

	bool isCommerceFlexible(int i) const;	// Exposed to Python
	bool isTerrainTrade(int i) const;			// Exposed to Python
	// FreeTraits (added by Trait Workshop): the players of the team have the traits while the team has the tech
	int getNumFreeTraits() const;				// Exposed to Python
	int getFreeTraits(int i) const;				// Exposed to Python
	const std::vector<int>& getFreeTraitsVector() const;
	// DisableTraits (added by Trait Workshop): for a team with a player of these traits the tech does not exist (CvTeam::isTechDisabled)
	int getNumDisableTraits() const;				// Exposed to Python
	int getDisableTraits(int i) const;				// Exposed to Python
	const std::vector<int>& getDisableTraitsVector() const;
	// The Python hooks and the Actions (added by Trait Workshop, CvInfoEvents.h)
	const CvInfoEvents& getEvents() const;
	void resolveActions(int iInfo);			// after all the infos are loaded
	const TCHAR* getPythonHookByTag(const char* szTag) const;	// Exposed to Python: the expression of PyOnDiscovered etc.
	int getNumActions() const;					// Exposed to Python
	const TCHAR* getActionWhen(int i) const;			// Exposed to Python
	const TCHAR* getActionPython(int i) const;		// Exposed to Python
	const TCHAR* getActionPyCondition(int i) const;	// Exposed to Python

	void read(FDataStreamBase* );
	void write(FDataStreamBase* );

	bool read(CvXMLLoadUtility* pXML);
	bool readPass2(CvXMLLoadUtility* pXML);

	// added by Trait Workshop: the tags of the mod (CvInfoBlocks.cpp)
	void readTraitWorkshop(CvXMLLoadUtility* pXML);
	void readTraitWorkshop(FDataStreamBase* stream, uint uiClassFlag = SAVE_FLAG_TRAIT_WORKSHOP_BLOCK);
	void writeTraitWorkshop(FDataStreamBase* stream);
	bool readPass3();

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------

protected:

	int m_iAdvisorType;
	int m_iAIWeight;
	int m_iAITradeModifier;
	int m_iResearchCost;
	int m_iAdvancedStartCost;
	int m_iAdvancedStartCostIncrease;
	int m_iEra;
	int m_iTradeRoutes;
	int m_iFeatureProductionModifier;
	int m_iWorkerSpeedModifier;
	int m_iFirstFreeUnitClass;
	int m_iHealth;
	int m_iHappiness;
	int m_iFirstFreeTechs;
	int m_iAssetValue;
	int m_iPowerValue;

	int m_iGridX;
	int m_iGridY;

	bool m_bRepeat;
	bool m_bTrade;
	bool m_bDisable;
	bool m_bGoodyTech;
	bool m_bExtraWaterSeeFrom;
	bool m_bMapCentering;
	bool m_bMapVisible;
	bool m_bMapTrading;
	bool m_bTechTrading;
	bool m_bGoldTrading;
	bool m_bOpenBordersTrading;
	bool m_bDefensivePactTrading;
	bool m_bPermanentAllianceTrading;
	bool m_bVassalStateTrading;
	bool m_bBridgeBuilding;
	bool m_bIrrigation;
	bool m_bIgnoreIrrigation;
	bool m_bWaterWork;
	bool m_bRiverTrade;

	CvString m_szQuoteKey;
	CvString m_szSound;
	CvString m_szSoundMP;

	// Arrays

	int* m_piDomainExtraMoves;
	int* m_piFlavorValue;

	int* m_piPrereqOrTechs;
	int* m_piPrereqAndTechs;

	bool* m_pbCommerceFlexible;
	bool* m_pbTerrainTrade;

	std::vector<int> m_aiFreeTraits;
	std::vector<CvString> m_aszFreeTraitTypes;		// read() keeps the types as strings until readPass3(), because traits
													// are loaded after techs (also in the cache, written before that)
	std::vector<int> m_aiDisableTraits;			// added by Trait Workshop
	std::vector<CvString> m_aszDisableTraitTypes;	// as strings until readPass3(), as the FreeTraits
	CvInfoEvents m_kEvents;	// added by Trait Workshop
};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvPromotionInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
struct CvPresence;	// below, after CityCondition (added by Trait Workshop)

class CvPromotionInfo :	public CvHotkeyInfo
{
//---------------------------------------PUBLIC INTERFACE---------------------------------
public:
	CvPromotionInfo();
	virtual ~CvPromotionInfo();

	int getLayerAnimationPath() const;
	int getPrereqPromotion() const;				// Exposed to Python
	void setPrereqPromotion(int i);				// Exposed to Python
	int getPrereqOrPromotion1() const;				// Exposed to Python
	void setPrereqOrPromotion1(int i);				// Exposed to Python
	int getPrereqOrPromotion2() const;				// Exposed to Python
	void setPrereqOrPromotion2(int i);				// Exposed to Python

	int getTechPrereq() const;				// Exposed to Python
	int getStateReligionPrereq() const;				// Exposed to Python
	int getVisibilityChange() const;				// Exposed to Python
	int getMovesChange() const;				// Exposed to Python
	int getMoveDiscountChange() const;				// Exposed to Python
	int getAirRangeChange() const;				// Exposed to Python
	int getInterceptChange() const;				// Exposed to Python
	int getEvasionChange() const;				// Exposed to Python
	int getWithdrawalChange() const;				// Exposed to Python
	int getCargoChange() const;				// Exposed to Python
	int getCollateralDamageChange() const;				// Exposed to Python
	int getBombardRateChange() const;				// Exposed to Python
	int getFirstStrikesChange() const;				// Exposed to Python
	int getChanceFirstStrikesChange() const;				// Exposed to Python
	int getEnemyHealChange() const;				// Exposed to Python
	int getNeutralHealChange() const;				// Exposed to Python
	int getFriendlyHealChange() const;				// Exposed to Python
	int getSameTileHealChange() const;				// Exposed to Python
	int getAdjacentTileHealChange() const;				// Exposed to Python
	int getCombatPercent() const;				// Exposed to Python
	int getCityAttackPercent() const;				// Exposed to Python
	int getCityDefensePercent() const;				// Exposed to Python
	int getHillsAttackPercent() const;				// Exposed to Python
	int getHillsDefensePercent() const;				// Exposed to Python
	int getCommandType() const;									// Exposed to Python
	void setCommandType(int iNewType);

	int getRevoltProtection() const;				// Exposed to Python
	int getCollateralDamageProtection() const;				// Exposed to Python
	int getPillageChange() const;				// Exposed to Python
	int getUpgradeDiscount() const;				// Exposed to Python
	int getExperiencePercent() const;				// Exposed to Python
	int getKamikazePercent() const;				// Exposed to Python

	bool isLeader() const;				// Exposed to Python
	bool isBlitz() const;				// Exposed to Python
	bool isAmphib() const;				// Exposed to Python
	bool isRiver() const;				// Exposed to Python
	bool isEnemyRoute() const;				// Exposed to Python
	bool isAlwaysHeal() const;				// Exposed to Python
	bool isHillsDoubleMove() const;				// Exposed to Python
	bool isImmuneToFirstStrikes() const;				// Exposed to Python

	// Status and combat result tags (added by Trait Workshop)
	int getExpireChance() const;				// Exposed to Python
	bool isRemovedByCombat() const;				// Exposed to Python
	int getPromotionVictory() const;				// Exposed to Python
	int getPromotionVictoryChance() const;				// Exposed to Python
	bool isRemovedWhenHealed() const;				// Exposed to Python
	int getPromotionCombatApply() const;				// Exposed to Python
	int getPromotionCombatApplyChance() const;				// Exposed to Python
	int getFreeXPPerTurn() const;				// Exposed to Python
	int getFreeXPCap() const;				// Exposed to Python
	int getFreeXPTurns() const;				// Exposed to Python: FreeXP/iTurns, every so many turns (added by Trait Workshop)
	// Presences (added by Trait Workshop, CvPresences.cpp): what the unit does while it is in a city
	int getNumPresences() const;			// Exposed to Python
	const CvPresence& getPresence(int iIndex) const;
	bool isPresence() const;
	void readPresences(CvXMLLoadUtility* pXML);
	void readPresences(FDataStreamBase* pStream);
	void writePresences(FDataStreamBase* pStream);
	int getGoldFromCombat() const;				// Exposed to Python
	int getCombatCapturePercent() const;				// Exposed to Python
	int getBarbarianCapturePercent() const;				// Exposed to Python (added by Trait Workshop)
	int getCapturePrereqTech() const;					// Exposed to Python (added by Trait Workshop)
	// Combat results (added by Trait Workshop)
	int getCombatHealPercent() const;				// Exposed to Python
	int getEnslavementChance() const;				// Exposed to Python
	int getEnslavedUnitClass() const;				// Exposed to Python
	int getNumEnslavementUnitClasses() const;			// Exposed to Python
	int getEnslavementUnitClassType(int i) const;		// Exposed to Python
	int getEnslavementUnitClassEnslaved(int i) const;	// Exposed to Python
	int getEnslavedUnitClassFor(int iUnitClass) const;	// Exposed to Python
	int getCombatGoldStealPercent() const;			// Exposed to Python
	int getCombatGoldStealMax() const;				// Exposed to Python
	int getCombatPromotionStealChance() const;		// Exposed to Python
	// CombatSpoils/CostCommercePercents, iExperiencePercent, bUpgradeToLoser, CombatPromotions/iStealCount (added by Trait Workshop)
	int getCombatCostCommercePercent(int i) const;	// Exposed to Python
	int getCombatExperiencePercent() const;		// Exposed to Python
	int getCombatPromotionStealCount() const;		// Exposed to Python
	bool isUpgradeToLoser() const;				// Exposed to Python
	int getCombatPercentInBorders() const;			// Exposed to Python
	int getCombatPercentOverseas() const;			// Exposed to Python (added by Trait Workshop)
	int getCombatPercentForeignTerritory() const;	// Exposed to Python (added by Trait Workshop)
	int getFlatlandCombatPercent() const;			// Exposed to Python (added by Trait Workshop)
	int getFlatlandWithdrawal() const;				// Exposed to Python (added by Trait Workshop)
	int getCoastalCombatPercent() const;			// Exposed to Python (added by Trait Workshop)
	int getBarbarianCombatPercent() const;			// Exposed to Python (added by Trait Workshop)
	bool isBarbarianNoXPCap() const;				// Exposed to Python (added by Trait Workshop)
	bool isBarbarianGreatGeneral() const;			// Exposed to Python (added by Trait Workshop)
	int getOtherReligionCombatPercent() const;			// Exposed to Python (added by Trait Workshop)
	int getGoldenAgeAdvantageCombatPercent() const;	// Exposed to Python (added by Trait Workshop)
	int getStateReligionCityAttack() const;			// Exposed to Python (added by Trait Workshop)
	int getConqueredCityAttack() const;			// Exposed to Python (added by Trait Workshop)
	bool isRivalTerritory() const;			// Exposed to Python (added by Trait Workshop)
	bool isRiverNavigation() const;			// Exposed to Python (added by Trait Workshop)
	bool isFreeEmbark() const;			// Exposed to Python (added by Trait Workshop)
	bool isPillageNoMoveCost() const;			// Exposed to Python (added by Trait Workshop)
	int getPillageHealPercent() const;			// Exposed to Python (added by Trait Workshop)
	int getPillageExperience() const;			// Exposed to Python (added by Trait Workshop)
	// The Python hooks and the Actions (added by Trait Workshop, CvUnitEvents.h)
	const CvUnitEvents& getEvents() const;
	bool hasMoveStop() const;				// an Action of OnMove with bFinishMoves that is known beforehand (CvUnit::isMoveStopAt)
	void resolveActions(int iInfo);			// after all the infos are loaded
	const TCHAR* getPythonHookByTag(const char* szTag) const;	// Exposed to Python: the expression of PyOnCreated etc.
	int getNumActions() const;					// Exposed to Python
	const TCHAR* getActionWhen(int i) const;			// Exposed to Python
	const TCHAR* getActionPython(int i) const;		// Exposed to Python
	const TCHAR* getActionPyCondition(int i) const;	// Exposed to Python
	// ImpassablePlotPassages (added by Trait Workshop): the impassable terrain or feature the unit can enter (the other is -1) and
	// the damage percent at the start of its turn there
	int getNumImpassablePlotPassages() const;		// Exposed to Python
	int getImpassablePlotPassageTerrain(int i) const;	// Exposed to Python
	int getImpassablePlotPassageFeature(int i) const;	// Exposed to Python
	int getImpassablePlotPassageDamage(int i) const;	// Exposed to Python
	int getImpassablePlotPassageMoveCost(int i) const;	// Exposed to Python
	bool isImpassablePlotPassageRemoveFeature(int i) const;	// Exposed to Python
	int getRiverCrossingDamagePercent() const;		// Exposed to Python
	bool isNoDamagePenalty() const;				// Exposed to Python
	bool isAIControl() const;					// Exposed to Python (added by Trait Workshop)
	bool isChooseGoody() const;					// Exposed to Python
	int getNumFeatureSpreads() const;			// Exposed to Python
	int getFeatureSpreadFeature(int i) const;	// Exposed to Python
	int getFeatureSpreadChance(int i) const;	// Exposed to Python
	int getFeatureSpreadRange(int i) const;		// Exposed to Python
	bool isFeatureSpreadNotOwnPlot(int i) const;	// Exposed to Python
	bool isFeatureSpreadForce(int i) const;		// Exposed to Python
	bool isHiddenNationality() const;			// Exposed to Python
	// BonusAffinities (added by Trait Workshop, FFH2): strength for each copy of the bonus the owner has
	int getBonusAffinity(int iBonus) const;			// Exposed to Python
	// BuildingCombatPercents (added by Trait Workshop): combat % for each building of the class (or of the special building) in the
	// cities of the owner; the other type is -1. iBuildingCombatMaxPercent caps their total (-1: no cap)
	int getNumBuildingCombatPercents() const;			// Exposed to Python
	int getBuildingCombatBuildingClass(int i) const;	// Exposed to Python
	int getBuildingCombatSpecialBuilding(int i) const;	// Exposed to Python
	int getBuildingCombatPercent(int i) const;			// Exposed to Python
	bool isBuildingCombatStateReligion(int i) const;	// Exposed to Python
	int getBuildingCombatMaxPercent() const;			// Exposed to Python
	bool isBuildingCombat() const;						// has BuildingCombatPercents
	// Encirclement (added by Trait Workshop): combat % for each unit of the team around the enemy unit (attacking) or around
	// this unit (defending), iSidePercent on the 4 side plots and iRearPercent on the 3 rear plots, counting up to
	// iMaxUnitsPerPlot units on each plot (-1: no limit)
	int getEncirclementSidePercent() const;			// Exposed to Python
	int getEncirclementRearPercent() const;			// Exposed to Python
	int getEncirclementMaxUnitsPerPlot() const;		// Exposed to Python
	bool isEncirclement() const;						// has iSidePercent or iRearPercent
	// ConditionalCombat/Facing (added by Trait Workshop): combat % when the unit is attacked on its front, side and back (CvFacing.cpp)
	int getFacingFrontPercent() const;				// Exposed to Python
	int getFacingSidePercent() const;				// Exposed to Python
	int getFacingRearPercent() const;				// Exposed to Python
	bool isFacing() const;							// has one of them
	// AttackFromTerrains / AttackFromFeatures (added by Trait Workshop): attack % when the unit attacks from a plot of the terrain
	// (TERRAIN_HILL also for hills, TERRAIN_PEAK for peaks) or with the feature
	int getAttackFromTerrainPercent(int iTerrain) const;	// Exposed to Python
	int getAttackFromFeaturePercent(int iFeature) const;	// Exposed to Python
	bool isAttackFromPlot() const;							// has AttackFromTerrains or AttackFromFeatures
	// BonusCombatPercents (added by Trait Workshop): combat % for each copy of the bonus the owner has; iBonusCombatMaxPercent caps
	// the total of the unit (0: no cap)
	int getBonusCombatPercent(int iBonus) const;			// Exposed to Python
	int getBonusCombatMaxPercent() const;					// Exposed to Python
	bool isBonusCombat() const;								// has BonusCombatPercents
	// ConditionalCombat/CivicCombatPercents (added by Trait Workshop): combat % against the players with the civic (or one that replaces
	// it). bNotOwnCivic: not while the owner of the unit has the civic too
	int getNumCivicCombats() const;							// Exposed to Python
	int getCivicCombatCivic(int iIndex) const;				// Exposed to Python
	int getCivicCombatPercent(int iIndex) const;			// Exposed to Python
	bool isCivicCombatNotOwnCivic(int iIndex) const;		// Exposed to Python
	bool isCivicCombat() const;								// has CivicCombatPercents
	void readCivicCombatTypes();							// after the civics are loaded
	// iWarWearinessCombatPercent (added by Trait Workshop): combat % against a player, as a % of the percent of unhappiness the war
	// weariness against it would cause; iWarWearinessCombatMaxPercent caps it (0: no cap)
	int getWarWearinessCombatPercent() const;				// Exposed to Python
	int getWarWearinessCombatMaxPercent() const;			// Exposed to Python
	// iStrongerEnemyCombatPercent (added by Trait Workshop): combat % against the players with more power (CvPlayer::getPower)
	int getStrongerEnemyCombatPercent() const;				// Exposed to Python
	// iFormerMasterCombatPercent (added by Trait Workshop): combat % against the current and former masters of the team
	int getFormerMasterCombatPercent() const;				// Exposed to Python
	// ConditionalCombat/iRevenge (added by Trait Workshop): combat % against the players that have conquered a city of the owner
	int getRevengeCombatPercent() const;					// Exposed to Python
	// ConditionalCombat/iJustWar (added by Trait Workshop): combat % for each cause of the owner against the enemy (JustWar of the traits)
	int getJustWarCombatPercent() const;					// Exposed to Python
	// ConditionalCombat/iDefense (added by Trait Workshop): combat % when the unit defends
	int getDefenseCombatPercent() const;					// Exposed to Python
	// ConditionalCombat/TechGap (added by Trait Workshop): combat % against the players whose team knows more technologies than the
	// team of the owner. PerTech: % for each technology of the difference. PerTechCost: % for each average technology of the
	// difference of the research costs. MaxPercent caps the total of the unit (0: no cap)
	int getTechGapPerTech() const;							// Exposed to Python
	int getTechGapPerTechCost() const;						// Exposed to Python
	int getTechGapMaxPercent() const;						// Exposed to Python
	// ConditionalCombat/AttitudeCombatPercents (added by Trait Workshop): combat % for each AI player with the attitude toward the
	// owner (CvPlayer::getAttitudeCombatCount); iMaxPercent caps the total of the promotion (-1: no cap)
	int getAttitudeCombatPercent(int eAttitude) const;		// Exposed to Python
	int getAttitudeCombatMaxPercent() const;				// Exposed to Python
	bool isAttitudeCombat() const;							// has AttitudeCombatPercents
	// ConditionalCombat/iAnarchy, iGoldenAge (added by Trait Workshop): combat % while the owner is in anarchy / a golden age
	int getAnarchyCombatPercent() const;					// Exposed to Python
	int getGoldenAgeCombatPercent() const;					// Exposed to Python
	// iCombatGoldPerStrength (added by Trait Workshop): gold for a win, a % of the base strength of the loser's unit type
	int getCombatGoldPerStrength() const;					// Exposed to Python
	// bRiverAttack (added by Trait Workshop): a ship with bRiverNavigation may attack (and capture) land units on river plots
	bool isRiverAttack() const;								// Exposed to Python
	// bForcedLabor (added by Trait Workshop): a build finishes at once, and the workers stay immobile for the turns it would have taken
	bool isForcedLabor() const;								// Exposed to Python
	// Construction (added by Trait Workshop): the builds the unit can do besides those of its type, and the work rate added to it
	bool isConstruction() const;							// Exposed to Python
	int getConstructionWorkRate() const;					// Exposed to Python
	int getNumConstructionBuilds() const;					// Exposed to Python
	int getConstructionBuild(int i) const;					// Exposed to Python
	bool isConstructionBuild(int iBuild) const;				// Exposed to Python
	void readConstructionBuilds();		// after the builds are loaded
	// Shipwreck (added by Trait Workshop): when the ship is lost, its cargo goes to the nearest plot within iRange plots instead of
	// dying (CvUnit::shipwreckCargo), unless the ship is lost on one of DeadlyTerrains. iHealthPercent: the hit points it
	// keeps (0 and 100: all)
	int getShipwreckRange() const;							// Exposed to Python
	int getShipwreckHealthPercent() const;					// Exposed to Python
	int getNumShipwreckDeadlyTerrains() const;				// Exposed to Python
	int getShipwreckDeadlyTerrain(int i) const;				// Exposed to Python
	bool isShipwreckDeadlyTerrain(int iTerrain) const;
	bool readPass3();					// added by Trait Workshop: the bonuses and building classes are loaded after the promotions

	const TCHAR* getSound() const;				// Exposed to Python
	void setSound(const TCHAR* szVal);

	// Arrays

	int getTerrainAttackPercent(int i) const;				// Exposed to Python
	int getTerrainDefensePercent(int i) const;				// Exposed to Python
	int getFeatureAttackPercent(int i) const;				// Exposed to Python
	int getFeatureDefensePercent(int i) const;				// Exposed to Python
	int getUnitCombatModifierPercent(int i) const;				// Exposed to Python
	int getDomainModifierPercent(int i) const;				// Exposed to Python

	bool getTerrainDoubleMove(int i) const;				// Exposed to Python
	bool getFeatureDoubleMove(int i) const;				// Exposed to Python
	bool getUnitCombat(int i) const;				// Exposed to Python

	void read(FDataStreamBase* stream);
	void write(FDataStreamBase* stream);

	bool read(CvXMLLoadUtility* pXML);
	bool readPass2(CvXMLLoadUtility* pXML);

	// added by Trait Workshop: the tags of the mod (CvInfoBlocks.cpp)
	void initTraitWorkshop();
	void readTraitWorkshop(CvXMLLoadUtility* pXML);
	int getAIWeight() const;	// added by Trait Workshop: iAIWeight (CvInfoTags.cpp)
	void readPass2TraitWorkshop(CvXMLLoadUtility* pXML);
	void readTraitWorkshop(FDataStreamBase* stream, uint uiClassFlag = SAVE_FLAG_TRAIT_WORKSHOP_BLOCK);
	void writeTraitWorkshop(FDataStreamBase* stream);

//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------

protected:

	int m_iLayerAnimationPath;
	int m_iPrereqPromotion;
	int m_iPrereqOrPromotion1;
	int m_iPrereqOrPromotion2;

	int m_iTechPrereq;							
	int m_iStateReligionPrereq;							
	int m_iVisibilityChange;					
	int m_iMovesChange;						
	int m_iMoveDiscountChange;
	int m_iAirRangeChange;
	int m_iInterceptChange;
	int m_iEvasionChange;
	int m_iWithdrawalChange;				
	int m_iCargoChange;				
	int m_iCollateralDamageChange;	
	int m_iBombardRateChange;			
	int m_iFirstStrikesChange;				
	int m_iChanceFirstStrikesChange;	
	int m_iEnemyHealChange;				
	int m_iNeutralHealChange;				
	int m_iFriendlyHealChange;				
	int m_iSameTileHealChange;			
	int m_iAdjacentTileHealChange;		
	int m_iCombatPercent;
	int m_iCityAttackPercent;
	int m_iCityDefensePercent;
	int m_iHillsAttackPercent;
	int m_iHillsDefensePercent;
	int m_iCommandType;
	int m_iRevoltProtection;
	int m_iCollateralDamageProtection;
	int m_iPillageChange;
	int m_iUpgradeDiscount;
	int m_iExperiencePercent;
	int m_iKamikazePercent;

	// Status and combat result tags (added by Trait Workshop)
	int m_iExpireChance;
	int m_iPromotionVictory;
	int m_iPromotionVictoryChance;
	int m_iPromotionCombatApply;
	int m_iPromotionCombatApplyChance;
	int m_iFreeXPPerTurn;
	int m_iFreeXPCap;
	int m_iFreeXPTurns;		// added by Trait Workshop
	std::vector<CvPresence> m_aPresences;	// added by Trait Workshop: Presences
	int m_iGoldFromCombat;
	int m_iCombatCapturePercent;
	int m_iBarbarianCapturePercent;	// added by Trait Workshop
	int m_iCapturePrereqTech;		// added by Trait Workshop
	int m_iCombatHealPercent;
	int m_iEnslavementChance;
	int m_iEnslavedUnitClass;
	int m_iCombatGoldStealPercent;
	int m_iCombatGoldStealMax;
	int m_iCombatPromotionStealChance;
	int m_aiCombatCostCommercePercent[NUM_COMMERCE_TYPES];	// added by Trait Workshop
	int m_iCombatExperiencePercent;	// added by Trait Workshop
	int m_iCombatPromotionStealCount;	// added by Trait Workshop
	bool m_bUpgradeToLoser;	// added by Trait Workshop
	int m_iCombatPercentInBorders;
	int m_iCombatPercentOverseas;	// added by Trait Workshop
	int m_iCombatPercentForeignTerritory;	// added by Trait Workshop
	int m_iFlatlandCombatPercent;	// added by Trait Workshop
	int m_iFlatlandWithdrawal;	// added by Trait Workshop
	int m_iCoastalCombatPercent;	// added by Trait Workshop
	int m_iBarbarianCombatPercent;	// added by Trait Workshop
	bool m_bBarbarianNoXPCap;		// added by Trait Workshop
	bool m_bBarbarianGreatGeneral;	// added by Trait Workshop
	int m_iOtherReligionCombatPercent;	// added by Trait Workshop
	int m_iGoldenAgeAdvantageCombatPercent;	// added by Trait Workshop
	int m_iStateReligionCityAttack;	// added by Trait Workshop
	int m_iConqueredCityAttack;	// added by Trait Workshop
	bool m_bRivalTerritory;	// added by Trait Workshop
	bool m_bRiverNavigation;	// added by Trait Workshop
	bool m_bFreeEmbark;	// added by Trait Workshop
	bool m_bPillageNoMoveCost;	// added by Trait Workshop
	int m_iPillageHealPercent;	// added by Trait Workshop
	int m_iPillageExperience;	// added by Trait Workshop
	CvUnitEvents m_kEvents;	// added by Trait Workshop
	int m_iAIWeight;	// added by Trait Workshop
	std::vector<int> m_aiImpassablePlotPassageTerrain;
	std::vector<int> m_aiImpassablePlotPassageFeature;
	std::vector<int> m_aiImpassablePlotPassageDamage;
	std::vector<int> m_aiImpassablePlotPassageMoveCost;
	std::vector<int> m_aiImpassablePlotPassageRemoveFeature;	// 0 or 1
	int m_iRiverCrossingDamagePercent;
	std::vector<int> m_aiEnslavementUnitClassType;		// EnslavementUnitClasses: the loser's unit class
	std::vector<int> m_aiEnslavementUnitClassEnslaved;	// and the unit class it becomes (NO_UNITCLASS: not enslaved)
	bool m_bRemovedByCombat;
	bool m_bRemovedWhenHealed;
	bool m_bNoDamagePenalty;
	bool m_bAIControl;	// added by Trait Workshop
	bool m_bChooseGoody;
	std::vector<int> m_aiFeatureSpreadFeature;		// FeatureSpreads (added by Trait Workshop)
	std::vector<int> m_aiFeatureSpreadChance;
	std::vector<int> m_aiFeatureSpreadRange;
	std::vector<int> m_aiFeatureSpreadNotOwnPlot;	// 0 or 1
	std::vector<int> m_aiFeatureSpreadForce;		// 0 or 1
	bool m_bHiddenNationality;					// added by Trait Workshop (FFH2)
	std::vector<int> m_aiBonusAffinity;		// BonusAffinities, [bonus], empty when not set (added by Trait Workshop)
	std::vector<CvString> m_aszBonusAffinityTypes;	// as strings until readPass3()
	std::vector<int> m_aiBonusAffinityValues;
	std::vector<int> m_aiBuildingCombatBuildingClass;	// BuildingCombatPercents (added by Trait Workshop)
	std::vector<int> m_aiBuildingCombatSpecialBuilding;
	std::vector<int> m_aiBuildingCombatPercent;
	std::vector<int> m_aiBuildingCombatStateReligion;	// 0 or 1
	std::vector<CvString> m_aszBuildingCombatBuildingClassTypes;	// as strings until readPass3()
	std::vector<CvString> m_aszBuildingCombatSpecialBuildingTypes;
	int m_iBuildingCombatMaxPercent;
	int m_iEncirclementSidePercent;		// Encirclement (added by Trait Workshop)
	int m_iEncirclementRearPercent;
	int m_iEncirclementMaxUnitsPerPlot;
	int m_iFacingFrontPercent;	// added by Trait Workshop
	int m_iFacingSidePercent;	// added by Trait Workshop
	int m_iFacingRearPercent;	// added by Trait Workshop
	std::vector<int> m_aiAttackFromTerrainPercent;	// AttackFromTerrains, [terrain], empty when not set (added by Trait Workshop)
	std::vector<int> m_aiAttackFromFeaturePercent;	// AttackFromFeatures, [feature], empty when not set (added by Trait Workshop)
	std::vector<int> m_aiBonusCombatPercent;		// BonusCombatPercents, [bonus], empty when not set (added by Trait Workshop)
	std::vector<CvString> m_aszBonusCombatTypes;	// as strings until readPass3()
	std::vector<int> m_aiBonusCombatValues;
	int m_iBonusCombatMaxPercent;
	void readCivicCombats(CvXMLLoadUtility* pXML);	// added by Trait Workshop
	std::vector<CvString> m_aszCivicCombatCivics;	// CivicCombatPercents (added by Trait Workshop): kept as strings, also in the cache
	std::vector<int> m_aiCivicCombatCivic;	// from readCivicCombatTypes()
	std::vector<int> m_aiCivicCombatPercent;
	std::vector<int> m_aiCivicCombatNotOwnCivic;
	int m_iWarWearinessCombatPercent;		// added by Trait Workshop
	int m_iWarWearinessCombatMaxPercent;	// added by Trait Workshop
	int m_iStrongerEnemyCombatPercent;		// added by Trait Workshop
	int m_iCombatGoldPerStrength;			// added by Trait Workshop
	int m_iFormerMasterCombatPercent;		// added by Trait Workshop
	int m_iRevengeCombatPercent;			// added by Trait Workshop
	int m_iJustWarCombatPercent;			// added by Trait Workshop
	int m_iDefenseCombatPercent;			// added by Trait Workshop
	int m_iTechGapPerTech;				// added by Trait Workshop: ConditionalCombat/TechGap
	int m_iTechGapPerTechCost;			// added by Trait Workshop
	int m_iTechGapMaxPercent;			// added by Trait Workshop: 0 = no cap
	std::vector<int> m_aiAttitudeCombatPercent;	// added by Trait Workshop: [attitude], empty when not set
	int m_iAttitudeCombatMaxPercent;		// added by Trait Workshop: -1 = no cap
	int m_iAnarchyCombatPercent;			// added by Trait Workshop
	int m_iGoldenAgeCombatPercent;			// added by Trait Workshop
	bool m_bRiverAttack;					// added by Trait Workshop
	bool m_bForcedLabor;					// added by Trait Workshop
	std::vector<CvString> m_aszConstructionBuildTypes;	// added by Trait Workshop: kept as strings, also in the cache
	std::vector<int> m_aiConstructionBuilds;	// added by Trait Workshop: from readConstructionBuilds()
	int m_iConstructionWorkRate;			// added by Trait Workshop
	int m_iShipwreckRange;					// added by Trait Workshop: Shipwreck
	int m_iShipwreckHealthPercent;			// added by Trait Workshop
	std::vector<int> m_aiShipwreckDeadlyTerrains;	// added by Trait Workshop

	bool m_bLeader;
	bool m_bBlitz;									
	bool m_bAmphib;								
	bool m_bRiver;									
	bool m_bEnemyRoute;						
	bool m_bAlwaysHeal;						
	bool m_bHillsDoubleMove;				
	bool m_bImmuneToFirstStrikes;				

	CvString m_szSound;

	// Arrays

	int* m_piTerrainAttackPercent;
	int* m_piTerrainDefensePercent;
	int* m_piFeatureAttackPercent;
	int* m_piFeatureDefensePercent;
	int* m_piUnitCombatModifierPercent;
	int* m_piDomainModifierPercent;

	bool* m_pbTerrainDoubleMove;
	bool* m_pbFeatureDoubleMove;
	bool* m_pbUnitCombat;

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvSpellInfo
//
//  DESC:   An action that units can perform (added by Trait Workshop; the tag names are the same as FFH2).
//          It is shown as a unit action button (ACTIONSUBTYPE_SPELL, COMMAND_CAST) and is cast by CvUnit::cast.
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvSpellInfo :	public CvHotkeyInfo
{
//---------------------------------------PUBLIC INTERFACE---------------------------------
public:
	CvSpellInfo();
	virtual ~CvSpellInfo();

	int getPromotionPrereq1() const;				// Exposed to Python
	int getPromotionPrereq2() const;				// Exposed to Python
	int getUnitPrereq() const;						// Exposed to Python
	int getUnitClassPrereq() const;					// Exposed to Python
	int getUnitCombatPrereq() const;				// Exposed to Python
	int getTechPrereq() const;						// Exposed to Python
	int getCivilizationPrereq() const;				// Exposed to Python
	int getCasterMinLevel() const;					// Exposed to Python
	int getUnitInStackPrereq() const;				// Exposed to Python
	int getBuildingPrereq() const;					// Exposed to Python
	int getBuildingClassOwnedPrereq() const;		// Exposed to Python
	int getCorporationPrereq() const;				// Exposed to Python
	int getFeatureOrPrereq1() const;				// Exposed to Python
	int getFeatureOrPrereq2() const;				// Exposed to Python
	int getImprovementPrereq() const;				// Exposed to Python
	int getPromotionInStackPrereq() const;			// Exposed to Python
	int getStateReligionPrereq() const;				// Exposed to Python

	bool isInCityOnly() const;						// Exposed to Python
	bool isInBordersOnly() const;					// Exposed to Python
	bool isAdjacentToWaterOnly() const;				// Exposed to Python
	bool isHasCasted() const;						// Exposed to Python
	bool isIgnoreHasCasted() const;					// Exposed to Python
	bool isDisplayWhenDisabled() const;				// Exposed to Python

	// Effects (spell stage 2a)
	int getCost() const;							// Exposed to Python
	int getAddPromotionType1() const;				// Exposed to Python
	int getAddPromotionType2() const;				// Exposed to Python
	int getAddPromotionType3() const;				// Exposed to Python
	int getRemovePromotionType1() const;			// Exposed to Python
	int getRemovePromotionType2() const;			// Exposed to Python
	int getRemovePromotionType3() const;			// Exposed to Python
	int getConvertUnitType() const;					// Exposed to Python
	int getCreateBuildingType() const;				// Exposed to Python
	int getCreateFeatureType() const;				// Exposed to Python
	int getCreateImprovementType() const;			// Exposed to Python
	int getSpreadReligion() const;					// Exposed to Python
	int getChangePopulation() const;				// Exposed to Python
	int getEffect() const;							// Exposed to Python
	bool isBuffCasterOnly() const;					// Exposed to Python
	bool isSacrificeCaster() const;					// Exposed to Python
	bool isRemoveHasCasted() const;					// Exposed to Python
	const TCHAR* getSound() const;					// Exposed to Python
	bool isAddHiddenNationality() const;			// one of its promotions has bHiddenNationality (CvLaws.cpp)

	// Effects on the units in range (spell stage 2b)
	int getRange() const;							// Exposed to Python
	int getDamage() const;							// Exposed to Python
	int getDamageLimit() const;						// Exposed to Python
	int getImmobileTurns() const;					// Exposed to Python
	bool isImmuneTeam() const;						// Exposed to Python
	bool isImmuneEnemy() const;						// Exposed to Python
	bool isImmuneFlying() const;					// Exposed to Python

	// Summons, miscasts, world spells and delays (spell stage 2c)
	int getCreateUnitType() const;					// Exposed to Python
	int getCreateUnitNum() const;					// Exposed to Python
	int getCreateUnitPromotion() const;				// Exposed to Python
	int getDelay() const;							// Exposed to Python
	int getMiscastChance() const;					// Exposed to Python
	bool isPermanentUnitCreate() const;				// Exposed to Python
	bool isCopyCastersPromotions() const;			// Exposed to Python
	bool isCasterNoDuration() const;				// Exposed to Python
	bool isGlobal() const;							// Exposed to Python
	const TCHAR* getPyMiscast() const;				// Exposed to Python

	// AI (spell stage 3)
	int getAIWeight() const;						// Exposed to Python
	bool isAllowAI() const;							// Exposed to Python

	const TCHAR* getPyRequirement() const;			// Exposed to Python
	const TCHAR* getPyResult() const;				// Exposed to Python

	int getCommandType() const;						// Exposed to Python
	void setCommandType(int iNewType);

	bool read(CvXMLLoadUtility* pXML);

//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------
protected:

	int m_iPromotionPrereq1;
	int m_iPromotionPrereq2;
	int m_iUnitPrereq;
	int m_iUnitClassPrereq;
	int m_iUnitCombatPrereq;
	int m_iTechPrereq;
	int m_iCivilizationPrereq;
	int m_iCasterMinLevel;
	int m_iUnitInStackPrereq;
	int m_iBuildingPrereq;
	int m_iBuildingClassOwnedPrereq;
	int m_iCorporationPrereq;
	int m_iFeatureOrPrereq1;
	int m_iFeatureOrPrereq2;
	int m_iImprovementPrereq;
	int m_iPromotionInStackPrereq;
	int m_iStateReligionPrereq;
	int m_iCommandType;

	int m_iCost;
	int m_iAddPromotionType1;
	int m_iAddPromotionType2;
	int m_iAddPromotionType3;
	int m_iRemovePromotionType1;
	int m_iRemovePromotionType2;
	int m_iRemovePromotionType3;
	int m_iConvertUnitType;
	int m_iCreateBuildingType;
	int m_iCreateFeatureType;
	int m_iCreateImprovementType;
	int m_iSpreadReligion;
	int m_iChangePopulation;
	int m_iEffect;
	int m_iRange;
	int m_iDamage;
	int m_iDamageLimit;
	int m_iImmobileTurns;
	int m_iCreateUnitType;
	int m_iCreateUnitNum;
	int m_iCreateUnitPromotion;
	int m_iDelay;
	int m_iMiscastChance;
	int m_iAIWeight;

	bool m_bInCityOnly;
	bool m_bInBordersOnly;
	bool m_bAdjacentToWaterOnly;
	bool m_bHasCasted;
	bool m_bIgnoreHasCasted;
	bool m_bDisplayWhenDisabled;
	bool m_bBuffCasterOnly;
	bool m_bSacrificeCaster;
	bool m_bRemoveHasCasted;
	bool m_bImmuneTeam;
	bool m_bImmuneEnemy;
	bool m_bImmuneFlying;
	bool m_bPermanentUnitCreate;
	bool m_bCopyCastersPromotions;
	bool m_bCasterNoDuration;
	bool m_bGlobal;
	bool m_bAllowAI;

	CvString m_szSound;
	CvString m_szPyRequirement;
	CvString m_szPyResult;
	CvString m_szPyMiscast;

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvMissionInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvMissionInfo : public CvHotkeyInfo
{
//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	DllExport CvMissionInfo();
	DllExport virtual ~CvMissionInfo();

	DllExport int getTime() const;								// Exposed to Python

	DllExport bool isSound() const;								// Exposed to Python
	DllExport bool isTarget() const;							// Exposed to Python
	DllExport bool isBuild() const;								// Exposed to Python
	DllExport bool getVisible() const;						// Exposed to Python
	DllExport EntityEventTypes getEntityEvent() const;

	DllExport const TCHAR* getWaypoint() const;		// effect type, Exposed to Python

	bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------

protected:

	int m_iTime;

	bool m_bSound;
	bool m_bTarget;
	bool m_bBuild;
	bool m_bVisible;
	EntityEventTypes m_eEntityEvent;

	CvString m_szWaypoint;

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvControlInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvControlInfo : public CvHotkeyInfo
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	DllExport CvControlInfo();
	DllExport virtual ~CvControlInfo();

	bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------

protected:
};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvCommandInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvCommandInfo : public CvHotkeyInfo
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	DllExport CvCommandInfo();
	DllExport virtual ~CvCommandInfo();

	DllExport int getAutomate() const;
	DllExport void setAutomate(int i);

	DllExport bool getConfirmCommand() const;
	DllExport bool getVisible() const;
	DllExport bool getAll() const;

	bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------

protected:
	int m_iAutomate;

	bool m_bConfirmCommand;
	bool m_bVisible;
	bool m_bAll;
};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvAutomateInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvAutomateInfo : public CvHotkeyInfo
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	DllExport CvAutomateInfo();
	DllExport virtual ~CvAutomateInfo();

	DllExport int getCommand() const;
	DllExport void setCommand(int i);
	DllExport int getAutomate() const;
	DllExport void setAutomate(int i);

	DllExport bool getConfirmCommand() const;
	DllExport void setConfirmCommand(bool bVal);
	DllExport bool getVisible() const;
	DllExport void setVisible(bool bVal);

	bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------

protected:
	int m_iCommand;
	int m_iAutomate;

	bool m_bConfirmCommand;
	bool m_bVisible;
};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvActionInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvActionInfo
{
//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	DllExport CvActionInfo();
	DllExport virtual ~CvActionInfo();

	DllExport int getMissionData() const;				// Exposed to Python
	DllExport int getCommandData() const;				// Exposed to Python

	DllExport int getAutomateType() const;
	DllExport int getInterfaceModeType() const;				// Exposed to Python
	DllExport int getMissionType() const;				// Exposed to Python
	DllExport int getCommandType() const;				// Exposed to Python
	DllExport int getControlType() const;				// Exposed to Python
	DllExport int getOriginalIndex() const;
	DllExport void setOriginalIndex(int i);

	DllExport bool isConfirmCommand() const;				// Exposed to Python
	DllExport bool isVisible() const;				// Exposed to Python
	DllExport ActionSubTypes getSubType() const;
	DllExport void setSubType(ActionSubTypes eSubType);

	// functions to replace the CvInfoBase calls
	DllExport const TCHAR* getType() const;
	DllExport const wchar* getDescription() const;
	DllExport const wchar* getCivilopedia() const;
	DllExport const wchar* getHelp() const;
	DllExport const wchar* getStrategy() const;
	DllExport virtual const TCHAR* getButton() const;
	DllExport const wchar* getTextKeyWide() const;

	// functions to replace the CvHotkey calls
	DllExport int getActionInfoIndex() const;
	DllExport int getHotKeyVal() const;
	DllExport int getHotKeyPriority() const;
	DllExport int getHotKeyValAlt() const;
	DllExport int getHotKeyPriorityAlt() const;
	DllExport int getOrderPriority() const;

	DllExport bool isAltDown() const;
	DllExport bool isShiftDown() const;
	DllExport bool isCtrlDown() const;
	DllExport bool isAltDownAlt() const;
	DllExport bool isShiftDownAlt() const;
	DllExport bool isCtrlDownAlt() const;

	DllExport const TCHAR* getHotKey() const;			// Exposed to Python

	DllExport std::wstring getHotKeyDescription() const;	// Exposed to Python

//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------

protected:

	int m_iOriginalIndex;
	ActionSubTypes m_eSubType;

private:
	CvHotkeyInfo* getHotkeyInfo() const;

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvUnitInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvArtInfoUnit;
class CvUnitInfo : public CvHotkeyInfo
{
//---------------------------------------PUBLIC INTERFACE---------------------------------
public:
	CvUnitInfo();
	virtual ~CvUnitInfo();

	int getAIWeight() const;				// Exposed to Python
	int getProductionCost() const;				// Exposed to Python
	int getHurryCostModifier() const;				// Exposed to Python
	int getAdvancedStartCost() const;				// Exposed to Python
	int getAdvancedStartCostIncrease() const;				// Exposed to Python
	int getMinAreaSize() const;				// Exposed to Python
	int getMoves() const;				// Exposed to Python
	int getAirRange() const;				// Exposed to Python
	int getAirUnitCap() const;				// Exposed to Python
	int getDropRange() const;				// Exposed to Python
	int getNukeRange() const;				// Exposed to Python
	int getWorkRate() const;				// Exposed to Python
	int getBaseDiscover() const;		// Exposed to Python
	int getDiscoverMultiplier() const;		// Exposed to Python
	int getBaseHurry() const;				// Exposed to Python
	int getHurryMultiplier() const;				// Exposed to Python
	int getBaseTrade() const;				// Exposed to Python
	int getTradeMultiplier() const;				// Exposed to Python
	int getGreatWorkCulture() const;				// Exposed to Python
	int getEspionagePoints() const;				// Exposed to Python
	int getCombat() const;				// Exposed to Python
	void setCombat(int iNum);				// Exposed to Python
	int getCombatLimit() const;				// Exposed to Python
	int getAirCombat() const;				// Exposed to Python
	int getAirCombatLimit() const;				// Exposed to Python
	int getXPValueAttack() const;				// Exposed to Python
	int getXPValueDefense() const;				// Exposed to Python
	int getFirstStrikes() const;				// Exposed to Python
	int getChanceFirstStrikes() const;				// Exposed to Python
	int getInterceptionProbability() const;		// Exposed to Python
	int getEvasionProbability() const;				// Exposed to Python
	int getWithdrawalProbability() const;			// Exposed to Python
	int getCollateralDamage() const;					// Exposed to Python
	int getCollateralDamageLimit() const;			// Exposed to Python
	int getCollateralDamageMaxUnits() const;	// Exposed to Python
	int getCityAttackModifier() const;				// Exposed to Python
	int getCityDefenseModifier() const;				// Exposed to Python
	int getAnimalCombatModifier() const;			// Exposed to Python
	int getHillsAttackModifier() const;			// Exposed to Python
	int getHillsDefenseModifier() const;			// Exposed to Python
	int getBombRate() const;									// Exposed to Python
	int getBombardRate() const;								// Exposed to Python
	int getSpecialCargo() const;							// Exposed to Python
	int getDomainCargo() const;								// Exposed to Python

	int getCargoSpace() const;								// Exposed to Python
	int getConscriptionValue() const;					// Exposed to Python
	int getCultureGarrisonValue() const;			// Exposed to Python
	int getExtraCost() const;									// Exposed to Python
	int getAssetValue() const;								// Exposed to Python
	int getPowerValue() const;								// Exposed to Python
	int getUnitClassType() const;							// Exposed to Python
	int getSpecialUnitType() const;						// Exposed to Python
	int getUnitCaptureClassType() const;			// Exposed to Python
	int getUnitCombatType() const;						// Exposed to Python
	int getDomainType() const;								// Exposed to Python
	int getDefaultUnitAIType() const;					// Exposed to Python
	int getInvisibleType() const;							// Exposed to Python
	int getSeeInvisibleType(int i) const;					// Exposed to Python
	int getNumSeeInvisibleTypes() const;					// Exposed to Python
	int getAdvisorType() const;								// Exposed to Python
	int getHolyCity() const;									// Exposed to Python
	int getReligionType() const;							// Exposed to Python
	int getStateReligion() const;							// Exposed to Python
	int getPrereqReligion() const;						// Exposed to Python
	int getPrereqCorporation() const;						// Exposed to Python
	int getPrereqBuilding() const;						// Exposed to Python
	int getPrereqAndTech() const;							// Exposed to Python
	int getPrereqAndBonus() const;						// Exposed to Python
	int getGroupSize() const;									// Exposed to Python - the initial number of individuals in the unit group
	int getGroupDefinitions() const;					// Exposed to Python - the number of UnitMeshGroups for this unit
	int getMeleeWaveSize() const;							// Exposed to Python
	int getRangedWaveSize() const;						// Exposed to Python
	int getNumUnitNames() const;							// Exposed to Python
	int getCommandType() const;								// Exposed to Python
	void setCommandType(int iNewType);

	bool isAnimal() const;				// Exposed to Python
	bool isFoodProduction() const;				// Exposed to Python
	bool isNoBadGoodies() const;				// Exposed to Python
	bool isOnlyDefensive() const;				// Exposed to Python
	bool isNoCapture() const;				// Exposed to Python
	bool isQuickCombat() const;				// Exposed to Python
	bool isRivalTerritory() const;				// Exposed to Python
	bool isMilitaryHappiness() const;				// Exposed to Python
	bool isMilitarySupport() const;				// Exposed to Python
	bool isMilitaryProduction() const;				// Exposed to Python
	bool isPillage() const;				// Exposed to Python
	bool isSpy() const;				// Exposed to Python
	bool isSabotage() const;				// Exposed to Python
	bool isDestroy() const;				// Exposed to Python
	bool isStealPlans() const;				// Exposed to Python
	bool isInvestigate() const;				// Exposed to Python
	bool isCounterSpy() const;				// Exposed to Python
	bool isFound() const;				// Exposed to Python
	bool isGoldenAge() const;				// Exposed to Python
	bool isInvisible() const;				// Exposed to Python
	void setInvisible(bool bEnable) ;			// Exposed to Python
	bool isFirstStrikeImmune() const;				// Exposed to Python
	bool isNoDefensiveBonus() const;				// Exposed to Python
	bool isIgnoreBuildingDefense() const;				// Exposed to Python
	bool isCanMoveImpassable() const;				// Exposed to Python
	bool isCanMoveAllTerrain() const;				// Exposed to Python
	bool isFlatMovementCost() const;				// Exposed to Python
	bool isIgnoreTerrainCost() const;				// Exposed to Python
	bool isNukeImmune() const;				// Exposed to Python
	bool isPrereqBonuses() const;				// Exposed to Python
	bool isPrereqReligion() const;				// Exposed to Python
	bool isMechUnit() const;							// Exposed to Python
	bool isRenderBelowWater() const;			// Exposed to Python
	bool isRenderAlways() const;			// Exposed to Python
	bool isSuicide() const;			// Exposed to Python
	bool isLineOfSight() const;			// Exposed to Python
	bool isHiddenNationality() const;			// Exposed to Python
	bool isAlwaysHostile() const;			// Exposed to Python
	bool isNoRevealMap() const;			// Exposed to Python

	float getUnitMaxSpeed() const;					// Exposed to Python
	float getUnitPadTime() const;					// Exposed to Python

	// Arrays

	int getPrereqAndTechs(int i) const;				// Exposed to Python
	int getPrereqOrBonuses(int i) const;				// Exposed to Python
	int getNumPrereqOrTraits() const;				// Exposed to Python
	int getPrereqOrTraits(int i) const;				// Exposed to Python
	const std::vector<int>& getPrereqOrTraitsVector() const;
	// City prerequisites (added by Trait Workshop, the same as those of the buildings): iPrereqPopulation, PrereqCultureLevel and
	// the city radius lists PrereqOrTerrains, PrereqOrFeatures, PrereqRawVicinityBonuses, PrereqVicinityBonuses and
	// PrereqOrImprovements
	int getStationedAttitudeChange() const;				// Exposed to Python (iStationedAttitudeChange, added by Trait Workshop)
	int getUpgradeDiscount() const;				// Exposed to Python (iUpgradeDiscount, added by Trait Workshop)
	int getGreatWorkOccupationTurns() const;	// Exposed to Python (iGreatWorkOccupationTurns, added by Trait Workshop)
	int getCostGrowthPercent() const;	// Exposed to Python (iCostGrowthPercent, added by Trait Workshop)
	const std::vector<int>& getCostGrowthUnitClassesVector() const;
	int getPrereqPopulation() const;				// Exposed to Python
	int getPrereqCultureLevel() const;				// Exposed to Python
	int getNumPrereqOrTerrains() const;				// Exposed to Python
	int getPrereqOrTerrain(int i) const;				// Exposed to Python
	const std::vector<int>& getPrereqOrTerrainsVector() const;
	int getNumPrereqOrFeatures() const;				// Exposed to Python
	int getPrereqOrFeature(int i) const;				// Exposed to Python
	const std::vector<int>& getPrereqOrFeaturesVector() const;
	int getNumPrereqRawVicinityBonuses() const;				// Exposed to Python
	int getPrereqRawVicinityBonus(int i) const;				// Exposed to Python
	const std::vector<int>& getPrereqRawVicinityBonusesVector() const;
	int getNumPrereqVicinityBonuses() const;				// Exposed to Python
	int getPrereqVicinityBonus(int i) const;				// Exposed to Python
	const std::vector<int>& getPrereqVicinityBonusesVector() const;
	int getNumPrereqOrImprovements() const;				// Exposed to Python
	int getPrereqOrImprovement(int i) const;				// Exposed to Python
	const std::vector<int>& getPrereqOrImprovementsVector() const;
	// BonusAffinities (added by Trait Workshop, FFH2): strength for each copy of the bonus the owner has
	int getBonusAffinity(int iBonus) const;			// Exposed to Python
	// EraCombats, bAttackOnlyInOwnBorders and RefugeImprovements (added by Trait Workshop)
	int getEraCombat(int iEra) const;		// the strength in the era of the owner, 0: iCombat
	bool isAnyEraCombat() const;
	bool isAttackOnlyInOwnBorders() const;
	bool isRefugeImprovement(int iImprovement) const;
	int getNumRefugeImprovements() const;
	int getRefugeImprovement(int i) const;
	bool isNoGrantedExperience() const;	// bNoGrantedExperience (added by Trait Workshop)
	// The Python hooks and the Actions (added by Trait Workshop, CvUnitEvents.h)
	const CvUnitEvents& getEvents() const;
	void resolveActions(int iInfo);			// after all the infos are loaded
	const TCHAR* getPythonHookByTag(const char* szTag) const;	// Exposed to Python: the expression of PyOnCreated etc.
	int getNumActions() const;					// Exposed to Python
	const TCHAR* getActionWhen(int i) const;			// Exposed to Python
	const TCHAR* getActionPython(int i) const;		// Exposed to Python
	const TCHAR* getActionPyCondition(int i) const;	// Exposed to Python
	int getProductionTraits(int i) const;				// Exposed to Python
	int getFlavorValue(int i) const;				// Exposed to Python
	int getTerrainAttackModifier(int i) const;				// Exposed to Python
	int getTerrainDefenseModifier(int i) const;				// Exposed to Python
	int getFeatureAttackModifier(int i) const;				// Exposed to Python
	int getFeatureDefenseModifier(int i) const;				// Exposed to Python
	int getUnitClassAttackModifier(int i) const;				// Exposed to Python
	int getUnitClassDefenseModifier(int i) const;				// Exposed to Python
	int getUnitCombatModifier(int i) const;				// Exposed to Python
	int getUnitCombatCollateralImmune(int i) const;				// Exposed to Python
	int getDomainModifier(int i) const;				// Exposed to Python
	int getBonusProductionModifier(int i) const;				// Exposed to Python
	int getUnitGroupRequired(int i) const;				// Exposed to Python
	int getReligionSpreads(int i) const;		// Exposed to Python
	int getCorporationSpreads(int i) const;		// Exposed to Python
	int getTerrainPassableTech(int i) const;		// Exposed to Python
	int getFeaturePassableTech(int i) const;		// Exposed to Python
	int getFlankingStrikeUnitClass(int i) const;	// Exposed to Python

	bool getUpgradeUnitClass(int i) const;	// Exposed to Python
	bool getTargetUnitClass(int i) const;	// Exposed to Python
	bool getTargetUnitCombat(int i) const;	// Exposed to Python
	bool getDefenderUnitClass(int i) const;	// Exposed to Python
	bool getDefenderUnitCombat(int i) const;	// Exposed to Python
	bool getUnitAIType(int i) const;				// Exposed to Python
	bool getNotUnitAIType(int i) const;			// Exposed to Python
	bool getBuilds(int i) const;						// Exposed to Python
	bool getGreatPeoples(int i) const;			// Exposed to Python
	bool getBuildings(int i) const;					// Exposed to Python
	bool getForceBuildings(int i) const;		// Exposed to Python
	bool getTerrainImpassable(int i) const;				// Exposed to Python
	bool getFeatureImpassable(int i) const;				// Exposed to Python
	bool getTerrainNative(int i) const;			// Exposed to Python
	bool getFeatureNative(int i) const;			// Exposed to Python
	bool getFreePromotions(int i) const;		// Exposed to Python
	int getLeaderPromotion() const;   // Exposed to Python
	int getLeaderExperience() const;				// Exposed to Python

	const TCHAR* getEarlyArtDefineTag(int i, UnitArtStyleTypes eStyle) const;				// Exposed to Python
	void setEarlyArtDefineTag(int i, const TCHAR* szVal);
	const TCHAR* getLateArtDefineTag(int i, UnitArtStyleTypes eStyle) const;				// Exposed to Python
	void setLateArtDefineTag(int i, const TCHAR* szVal);
	const TCHAR* getMiddleArtDefineTag(int i, UnitArtStyleTypes eStyle) const;				// Exposed to Python
	void setMiddleArtDefineTag(int i, const TCHAR* szVal);
	const TCHAR* getUnitNames(int i) const;
	const TCHAR* getFormationType() const;

	const TCHAR* getButton() const;
	void updateArtDefineButton();

	const CvArtInfoUnit* getArtInfo(int i, EraTypes eEra, UnitArtStyleTypes eStyle) const;

	void read(FDataStreamBase* );
	void write(FDataStreamBase* );

	bool read(CvXMLLoadUtility* pXML);

	// added by Trait Workshop: the tags of the mod (CvInfoBlocks.cpp)
	void initTraitWorkshop();
	void readTraitWorkshop(CvXMLLoadUtility* pXML);
	void readTraitWorkshop(FDataStreamBase* stream, uint uiClassFlag = SAVE_FLAG_TRAIT_WORKSHOP_BLOCK);
	void writeTraitWorkshop(FDataStreamBase* stream);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------

protected:

	int m_iAIWeight;
	int m_iProductionCost;
	int m_iHurryCostModifier;
	int m_iAdvancedStartCost;
	int m_iAdvancedStartCostIncrease;
	int m_iMinAreaSize;
	int m_iMoves;
	int m_iAirRange;
	int m_iAirUnitCap;
	int m_iDropRange;
	int m_iNukeRange;
	int m_iWorkRate;
	int m_iBaseDiscover;
	int m_iDiscoverMultiplier;
	int m_iBaseHurry;
	int m_iHurryMultiplier;
	int m_iBaseTrade;
	int m_iTradeMultiplier;
	int m_iGreatWorkCulture;
	int m_iEspionagePoints;
	int m_iCombat;
	int m_iCombatLimit;
	int m_iAirCombat;
	int m_iAirCombatLimit;
	int m_iXPValueAttack;
	int m_iXPValueDefense;
	int m_iFirstStrikes;
	int m_iChanceFirstStrikes;
	int m_iInterceptionProbability;
	int m_iEvasionProbability;
	int m_iWithdrawalProbability;
	int m_iCollateralDamage;
	int m_iCollateralDamageLimit;
	int m_iCollateralDamageMaxUnits;
	int m_iCityAttackModifier;
	int m_iCityDefenseModifier;
	int m_iAnimalCombatModifier;
	int m_iHillsAttackModifier;
	int m_iHillsDefenseModifier;
	int m_iBombRate;
	int m_iBombardRate;
	int m_iSpecialCargo;

	int m_iDomainCargo;					
	int m_iCargoSpace;						
	int m_iConscriptionValue;
	int m_iCultureGarrisonValue;
	int m_iExtraCost;							
	int m_iAssetValue;						
	int m_iPowerValue;						
	int m_iUnitClassType;
	int m_iSpecialUnitType;				
	int m_iUnitCaptureClassType;		
	int m_iUnitCombatType;				
	int m_iDomainType;
	int m_iDefaultUnitAIType;
	int m_iInvisibleType;					
	int m_iAdvisorType;
	int m_iHolyCity;							
	int m_iReligionType;					
	int m_iStateReligion;					
	int m_iPrereqReligion;					
	int m_iPrereqCorporation;					
	int m_iPrereqBuilding;					
	int m_iPrereqAndTech;					
	int m_iPrereqAndBonus;				
	int m_iGroupSize;
	int m_iGroupDefinitions;
	int m_iUnitMeleeWaveSize;
	int m_iUnitRangedWaveSize;
	int m_iNumUnitNames;
	int m_iCommandType;
	int m_iLeaderExperience;

	bool m_bAnimal;
	bool m_bFoodProduction;
	bool m_bNoBadGoodies;
	bool m_bOnlyDefensive;
	bool m_bNoCapture;
	bool m_bQuickCombat;
	bool m_bRivalTerritory;
	bool m_bMilitaryHappiness;
	bool m_bMilitarySupport;
	bool m_bMilitaryProduction;
	bool m_bPillage;
	bool m_bSpy;
	bool m_bSabotage;
	bool m_bDestroy;
	bool m_bStealPlans;
	bool m_bInvestigate;
	bool m_bCounterSpy;
	bool m_bFound;
	bool m_bGoldenAge;
	bool m_bInvisible;
	bool m_bFirstStrikeImmune;
	bool m_bNoDefensiveBonus;
	bool m_bIgnoreBuildingDefense;
	bool m_bCanMoveImpassable;
	bool m_bCanMoveAllTerrain;
	bool m_bFlatMovementCost;
	bool m_bIgnoreTerrainCost;
	bool m_bNukeImmune;
	bool m_bPrereqBonuses;
	bool m_bPrereqReligion;
	bool m_bMechanized;
	bool m_bRenderBelowWater;
	bool m_bRenderAlways;
	bool m_bSuicide;
	bool m_bLineOfSight;
	bool m_bHiddenNationality;
	bool m_bAlwaysHostile;
	bool m_bNoRevealMap;
	int m_iLeaderPromotion;

	float m_fUnitMaxSpeed;
	float m_fUnitPadTime;

	// Arrays

	int* m_piPrereqAndTechs;
	int* m_piPrereqOrBonuses;
	std::vector<int> m_aiPrereqOrTraits;
	std::vector<int> m_aiPrereqOrTerrains;	// added by Trait Workshop
	std::vector<int> m_aiPrereqOrFeatures;	// added by Trait Workshop
	std::vector<int> m_aiPrereqRawVicinityBonuses;	// added by Trait Workshop
	std::vector<int> m_aiPrereqVicinityBonuses;	// added by Trait Workshop
	std::vector<int> m_aiPrereqOrImprovements;	// added by Trait Workshop
	int m_iPrereqPopulation;	// added by Trait Workshop
	int m_iStationedAttitudeChange;	// added by Trait Workshop
	int m_iUpgradeDiscount;	// added by Trait Workshop
	int m_iGreatWorkOccupationTurns;	// added by Trait Workshop
	int m_iCostGrowthPercent;	// added by Trait Workshop
	std::vector<int> m_aiCostGrowthUnitClasses;	// [unit class], added by Trait Workshop
	int m_iPrereqCultureLevel;	// added by Trait Workshop
	std::vector<int> m_aiBonusAffinity;	// [bonus], empty when not set (added by Trait Workshop)
	std::vector<int> m_aiEraCombats;	// [era], empty when not set (added by Trait Workshop)
	bool m_bAttackOnlyInOwnBorders;	// added by Trait Workshop
	bool m_bNoGrantedExperience;	// added by Trait Workshop
	std::vector<int> m_aiRefugeImprovements;	// added by Trait Workshop
	CvUnitEvents m_kEvents;	// added by Trait Workshop
	int* m_piProductionTraits;
	int* m_piFlavorValue;
	int* m_piTerrainAttackModifier;
	int* m_piTerrainDefenseModifier;
	int* m_piFeatureAttackModifier;
	int* m_piFeatureDefenseModifier;
	int* m_piUnitClassAttackModifier;
	int* m_piUnitClassDefenseModifier;
	int* m_piUnitCombatModifier;
	int* m_piUnitCombatCollateralImmune;
	int* m_piDomainModifier;
	int* m_piBonusProductionModifier;
	int* m_piUnitGroupRequired;
	int* m_piReligionSpreads;
	int* m_piCorporationSpreads;
	int* m_piTerrainPassableTech;
	int* m_piFeaturePassableTech;
	int* m_piFlankingStrikeUnitClass;

	bool* m_pbUpgradeUnitClass;
	bool* m_pbTargetUnitClass;
	bool* m_pbTargetUnitCombat;
	bool* m_pbDefenderUnitClass;
	bool* m_pbDefenderUnitCombat;
	bool* m_pbUnitAIType;
	bool* m_pbNotUnitAIType;
	bool* m_pbBuilds;
	bool* m_pbGreatPeoples;
	bool* m_pbBuildings;
	bool* m_pbForceBuildings;
	bool* m_pbTerrainNative;
	bool* m_pbFeatureNative;
	bool* m_pbTerrainImpassable;
	bool* m_pbFeatureImpassable;
	bool* m_pbFreePromotions;

	CvString* m_paszEarlyArtDefineTags;
	CvString* m_paszLateArtDefineTags;
	CvString* m_paszMiddleArtDefineTags;
	CvString* m_paszUnitNames;
	CvString m_szFormationType;
	CvString m_szArtDefineButton;

	std::vector<int> m_aiSeeInvisibleTypes;
};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// 
// class	: CvUnitFormationInfo
//
// \brief	: Holds information relating to the formation of sub-units within a unit
// 
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

class CvUnitEntry
{
public:
	CvUnitEntry()
	{
	}

	CvUnitEntry(const NiPoint2 &position, float radius, float facingDirection, float facingVariance) :
	m_position(position),
	m_fRadius(radius),
	m_fFacingDirection(facingDirection),
	m_fFacingVariance(facingVariance)
	{
	}

	NiPoint2 m_position;
	float m_fRadius;
	float m_fFacingDirection;
	float m_fFacingVariance;
};

class CvUnitFormationInfo : public CvInfoBase
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	DllExport CvUnitFormationInfo();
	DllExport virtual ~CvUnitFormationInfo();

	DllExport const TCHAR* getFormationType() const;
	DllExport const std::vector<EntityEventTypes> & getEventTypes() const;
	
	DllExport int getNumUnitEntries() const;
	DllExport const CvUnitEntry &getUnitEntry(int index) const;
	DllExport void addUnitEntry(const CvUnitEntry &unitEntry);
	DllExport int getNumGreatUnitEntries() const;
	DllExport const CvUnitEntry &getGreatUnitEntry(int index) const;
	DllExport int getNumSiegeUnitEntries() const;
	DllExport const CvUnitEntry &getSiegeUnitEntry(int index) const;

	bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PUBLIC MEMBER VARIABLES---------------------------------

protected:
	
	CvString m_szFormationType;
	std::vector<EntityEventTypes>	m_vctEventTypes;		//!< The list of EntityEventTypes that this formation is intended for

	std::vector<CvUnitEntry> m_vctUnitEntries;
	std::vector<CvUnitEntry> m_vctGreatUnitEntries;
	std::vector<CvUnitEntry> m_vctSiegeUnitEntries;
};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvSpecialUnitInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvSpecialUnitInfo :
	public CvInfoBase
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	CvSpecialUnitInfo();
	virtual ~CvSpecialUnitInfo();

	bool isValid() const;
	bool isCityLoad() const;

	// Arrays

	bool isCarrierUnitAIType(int i) const; 		// Exposed to Python
	int getProductionTraits(int i) const;				// Exposed to Python

	bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------

protected:

	bool m_bValid;
	bool m_bCityLoad;

	// Arrays
	bool* m_pbCarrierUnitAITypes;
	int* m_piProductionTraits;

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvCivicOptionInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvCivicOptionInfo :
	public CvInfoBase
{
//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	CvCivicOptionInfo();
	virtual ~CvCivicOptionInfo();

	bool getTraitNoUpkeep(int i) const;				// Exposed to Python

	bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------
protected:

	bool* m_pabTraitNoUpkeep;

};

// FoodProduction of a trait or a civic (added by Trait Workshop): what the cities build with their surplus food, too, as BtS does with
// the units with bFood (settlers and workers). bMilitaryFoodProduction is the same for the military units
struct FoodProductionItems
{
	bool bUnits;
	bool bBuildings;			// the wonders, too
	bool bWorldWonders;
	bool bNationalWonders;
	bool bProjects;

	FoodProductionItems();		// nothing
	bool isAny() const;
	void read(CvXMLLoadUtility* pXML);
	void read(FDataStreamBase* pStream);
	void write(FDataStreamBase* pStream) const;
};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvCivicInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvCivicInfo :
	public CvInfoBase
{
//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	CvCivicInfo();
	virtual ~CvCivicInfo();

	int getCivicOptionType() const;				// Exposed to Python					
	int getAnarchyLength() const;				// Exposed to Python
	int getUpkeep() const;				// Exposed to Python
	int getAIWeight() const;				// Exposed to Python
	int getGreatPeopleRateModifier() const;				// Exposed to Python
	int getGreatGeneralRateModifier() const;				// Exposed to Python
	int getDomesticGreatGeneralRateModifier() const;				// Exposed to Python
	int getStateReligionGreatPeopleRateModifier() const;				// Exposed to Python
	int getDistanceMaintenanceModifier() const;				// Exposed to Python
	int getNumCitiesMaintenanceModifier() const;				// Exposed to Python
	int getCorporationMaintenanceModifier() const;				// Exposed to Python
	int getExtraHealth() const;						// Exposed to Python
	int getFreeExperience() const;				// Exposed to Python
	int getWorkerSpeedModifier() const;				// Exposed to Python
	int getImprovementUpgradeRateModifier() const;				// Exposed to Python
	int getMilitaryProductionModifier() const;				// Exposed to Python
	int getBaseFreeUnits() const;				// Exposed to Python
	int getBaseFreeMilitaryUnits() const;				// Exposed to Python
	int getFreeUnitsPopulationPercent() const;				// Exposed to Python
	int getFreeMilitaryUnitsPopulationPercent() const;				// Exposed to Python
	int getGoldPerUnit() const;				// Exposed to Python
	int getGoldPerMilitaryUnit() const;				// Exposed to Python
	int getHappyPerMilitaryUnit() const;				// Exposed to Python
	int getLargestCityHappiness() const;					// Exposed to Python
	int getWarWearinessModifier() const;					// Exposed to Python
	int getFreeSpecialist() const;				// Exposed to Python
	int getTradeRoutes() const;				// Exposed to Python
	int getTechPrereq() const;				// Exposed to Python
	int getCivicPercentAnger() const;				// Exposed to Python
	int getMaxConscript() const;				// Exposed to Python
	int getStateReligionHappiness() const;				// Exposed to Python
	int getNonStateReligionHappiness() const;				// Exposed to Python
	int getStateReligionUnitProductionModifier() const;				// Exposed to Python
	int getStateReligionBuildingProductionModifier() const;				// Exposed to Python
	int getStateReligionFreeExperience() const;								// Exposed to Python
	int getExpInBorderModifier() const;				// Exposed to Python

	bool isMilitaryFoodProduction() const;				// Exposed to Python
	bool isNoUnhealthyPopulation() const;				// Exposed to Python
	bool isBuildingOnlyHealthy() const;				// Exposed to Python
	bool isNoForeignTrade() const;				// Exposed to Python
	bool isNoCorporations() const;				// Exposed to Python
	bool isNoForeignCorporations() const;				// Exposed to Python
	bool isStateReligion() const;				// Exposed to Python
	bool isNoNonStateReligionSpread() const;				// Exposed to Python

	std::wstring pyGetWeLoveTheKing() { return getWeLoveTheKing(); }			// Exposed to Python
	const wchar* getWeLoveTheKing();
	void setWeLoveTheKingKey(const TCHAR* szVal);

	// Arrays

	int getYieldModifier(int i) const;				// Exposed to Python
	int* getYieldModifierArray() const;
	int getCapitalYieldModifier(int i) const;				// Exposed to Python
	int* getCapitalYieldModifierArray() const;
	int getTradeYieldModifier(int i) const;				// Exposed to Python
	int* getTradeYieldModifierArray() const;
	int getCommerceModifier(int i) const;				// Exposed to Python
	int* getCommerceModifierArray() const;
	int getCapitalCommerceModifier(int i) const;				// Exposed to Python
	int getReplacedCivic() const;					// Exposed to Python: ReplacedCivic (added by Trait Workshop)
	int* getCapitalCommerceModifierArray() const;
	int getAngryYieldChange(int i) const;				// Exposed to Python
	int* getAngryYieldChangeArray() const;
	int getAngryCommerceChange(int i) const;				// Exposed to Python
	int* getAngryCommerceChangeArray() const;
	int getUnhealthyYieldChange(int i) const;				// Exposed to Python
	int* getUnhealthyYieldChangeArray() const;
	int getUnhealthyCommerceChange(int i) const;				// Exposed to Python
	int* getUnhealthyCommerceChangeArray() const;
	int getSpecialistExtraCommerce(int i) const;				// Exposed to Python
	int* getSpecialistExtraCommerceArray() const;
	int getUnitCombatFreeExperience(int i) const;				// Exposed to Python
	int getUnitCombatProductionModifier(int i) const;				// Exposed to Python
	int getUnitCombatUpgradeDiscount(int i) const;				// Exposed to Python
	bool isUpgradeAnywhereUnitCombat(int i) const;				// Exposed to Python
	bool isUpgradeAnywhereExcludeEnemy(int i) const;				// Exposed to Python
	int getNumPrereqOrTraits() const;				// Exposed to Python
	int getPrereqOrTraits(int i) const;				// Exposed to Python
	const std::vector<int>& getPrereqOrTraitsVector() const;
	// DisableTraits (added by Trait Workshop): the players with one of the traits cannot adopt the civic
	int getNumDisableTraits() const;				// Exposed to Python
	int getDisableTraits(int i) const;				// Exposed to Python
	const std::vector<int>& getDisableTraitsVector() const;
	// FreeTraits (added by Trait Workshop): the player has the traits while the civic is adopted
	int getNumFreeTraits() const;				// Exposed to Python
	int getFreeTraits(int i) const;				// Exposed to Python
	const std::vector<int>& getFreeTraitsVector() const;
	// The Python hooks and the Actions (added by Trait Workshop, CvInfoEvents.h)
	const CvInfoEvents& getEvents() const;
	void resolveActions(int iInfo);			// after all the infos are loaded
	const TCHAR* getPythonHookByTag(const char* szTag) const;	// Exposed to Python: the expression of PyOnAdopt etc.
	int getNumActions() const;					// Exposed to Python
	const TCHAR* getActionWhen(int i) const;			// Exposed to Python
	const TCHAR* getActionPython(int i) const;		// Exposed to Python
	const TCHAR* getActionPyCondition(int i) const;	// Exposed to Python
	bool isNoForcedCivics() const;	// Exposed to Python: bNoForcedCivics (added by Trait Workshop)
	bool isClosedBorders() const;	// Exposed to Python: bClosedBorders (added by Trait Workshop)
	bool isHiddenTerritory() const;	// Exposed to Python: bHiddenTerritory (added by Trait Workshop)
	// FoodProduction (added by Trait Workshop): what the cities build with the surplus food, too
	const FoodProductionItems& getFoodProductionItems() const;
	bool isFoodProductionUnits() const;	// Exposed to Python
	bool isFoodProductionBuildings() const;	// Exposed to Python
	bool isFoodProductionWorldWonders() const;	// Exposed to Python
	bool isFoodProductionNationalWonders() const;	// Exposed to Python
	bool isFoodProductionProjects() const;	// Exposed to Python
	int getBuildingHappinessChanges(int i) const;				// Exposed to Python
	int getBuildingHealthChanges(int i) const;				// Exposed to Python
	int getFeatureHappinessChanges(int i) const;				// Exposed to Python

	bool isHurry(int i) const;													// Exposed to Python
	bool isSpecialBuildingNotRequired(int i) const;			// Exposed to Python
	bool isSpecialistValid(int i) const;								// Exposed to Python

	int getImprovementYieldChanges(int i, int j) const;				// Exposed to Python

	void read(FDataStreamBase* stream);
	void write(FDataStreamBase* stream);

	bool read(CvXMLLoadUtility* pXML);

	// added by Trait Workshop: the tags of the mod (CvInfoBlocks.cpp)
	void initTraitWorkshop();
	void uninitTraitWorkshop();
	void readTraitWorkshop(CvXMLLoadUtility* pXML);
	void readTraitWorkshop(FDataStreamBase* stream, uint uiClassFlag = SAVE_FLAG_TRAIT_WORKSHOP_BLOCK);
	void writeTraitWorkshop(FDataStreamBase* stream);

//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------
protected:

	int m_iCivicOptionType;
	int m_iAnarchyLength;
	int m_iUpkeep;
	int m_iAIWeight;
	int m_iGreatPeopleRateModifier;					
	int m_iGreatGeneralRateModifier;					
	int m_iDomesticGreatGeneralRateModifier;					
	int m_iStateReligionGreatPeopleRateModifier;					
	int m_iDistanceMaintenanceModifier;					
	int m_iNumCitiesMaintenanceModifier;					
	int m_iCorporationMaintenanceModifier;					
	int m_iExtraHealth;
	int m_iFreeExperience;
	int m_iWorkerSpeedModifier;
	int m_iImprovementUpgradeRateModifier;
	int m_iMilitaryProductionModifier;
	int m_iBaseFreeUnits;											
	int m_iBaseFreeMilitaryUnits;								
	int m_iFreeUnitsPopulationPercent;						
	int m_iFreeMilitaryUnitsPopulationPercent;			
	int m_iGoldPerUnit;												
	int m_iGoldPerMilitaryUnit;									
	int m_iHappyPerMilitaryUnit;
	int m_iLargestCityHappiness;
	int m_iWarWearinessModifier;
	int m_iFreeSpecialist;
	int m_iTradeRoutes;												
	int m_iTechPrereq;												
	int m_iCivicPercentAnger;									
	int m_iMaxConscript;											
	int m_iStateReligionHappiness;							
	int m_iNonStateReligionHappiness;						
	int m_iStateReligionUnitProductionModifier;			
	int m_iStateReligionBuildingProductionModifier;	
	int m_iStateReligionFreeExperience;	
	int m_iExpInBorderModifier;

	bool m_bMilitaryFoodProduction;
	bool m_bNoUnhealthyPopulation;
	bool m_bBuildingOnlyHealthy;
	bool m_bNoForeignTrade;
	bool m_bNoCorporations;
	bool m_bNoForeignCorporations;
	bool m_bStateReligion;
	bool m_bNoNonStateReligionSpread;

	CvWString m_szWeLoveTheKingKey;

	// Arrays

	int* m_piYieldModifier;
	int* m_piCapitalYieldModifier;
	int* m_piTradeYieldModifier;
	int* m_piCommerceModifier;
	int m_iReplacedCivic;
	CvInfoEvents m_kEvents;	// added by Trait Workshop
	bool m_bNoForcedCivics;	// added by Trait Workshop
	bool m_bClosedBorders;	// added by Trait Workshop
	bool m_bHiddenTerritory;	// added by Trait Workshop
	FoodProductionItems m_kFoodProduction;	// added by Trait Workshop
	int* m_piCapitalCommerceModifier;
	int* m_piAngryYieldChange;
	int* m_piAngryCommerceChange;
	int* m_piUnhealthyYieldChange;
	int* m_piUnhealthyCommerceChange;
	int* m_piSpecialistExtraCommerce;
	int* m_piUnitCombatFreeExperience;
	int* m_piUnitCombatProductionModifier;
	int* m_piUnitCombatUpgradeDiscount;
	bool* m_pabUpgradeAnywhereUnitCombat;
	bool* m_pabUpgradeAnywhereExcludeEnemy;
	std::vector<int> m_aiPrereqOrTraits;
	std::vector<int> m_aiDisableTraits;
	std::vector<int> m_aiFreeTraits;
	int* m_paiBuildingHappinessChanges;
	int* m_paiBuildingHealthChanges;
	int* m_paiFeatureHappinessChanges;

	bool* m_pabHurry;
	bool* m_pabSpecialBuildingNotRequired;
	bool* m_pabSpecialistValid;

	int** m_ppiImprovementYieldChanges;
	
};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvDiplomacyInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvDiplomacyInfo :
	public CvInfoBase
{

	friend class CvXMLLoadUtility;		// so it can access private vars to initialize the class
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	DllExport CvDiplomacyInfo();
	DllExport virtual ~CvDiplomacyInfo();

	DllExport void uninit();			

	DllExport const CvDiplomacyResponse& getResponse(int iNum) const;	// Exposed to Python
	DllExport int getNumResponses() const;															// Exposed to Python

	DllExport bool getCivilizationTypes(int i, int j) const;						// Exposed to Python
	DllExport bool getLeaderHeadTypes(int i, int j) const;							// Exposed to Python
	DllExport bool getAttitudeTypes(int i, int j) const;								// Exposed to Python
	DllExport bool getDiplomacyPowerTypes(int i, int j) const;					// Exposed to Python

	DllExport int getNumDiplomacyText(int i) const;											// Exposed to Python

	DllExport const TCHAR* getDiplomacyText(int i, int j) const;				// Exposed to Python

	DllExport void read(FDataStreamBase* stream);
	DllExport void write(FDataStreamBase* stream);
	bool read(CvXMLLoadUtility* pXML);

private:
	std::vector<CvDiplomacyResponse*> m_pResponses;
};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvUnitClassInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvUnitClassInfo :
	public CvInfoBase
{
//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	CvUnitClassInfo();
	virtual ~CvUnitClassInfo();

	int getMaxGlobalInstances() const;				// Exposed to Python
	int getMaxTeamInstances() const;				// Exposed to Python
	int getMaxPlayerInstances() const;				// Exposed to Python
	int getInstanceCostModifier() const;				// Exposed to Python
	int getDefaultUnitIndex() const;				// Exposed to Python
	void setDefaultUnitIndex(int i);

	bool read(CvXMLLoadUtility* pXML);
	bool readPass3();

//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------
protected:

	int m_iMaxGlobalInstances;	
	int m_iMaxTeamInstances;	
	int m_iMaxPlayerInstances;	
	int m_iInstanceCostModifier;
	int m_iDefaultUnitIndex;		


};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvBuildingInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvArtInfoBuilding;
class CvArtInfoMovie;
// An effect of a building that depends on something its owner has (added by Trait Workshop): TechCommerceChanges etc.
enum BuildingChangeSourceTypes
{
	BUILDINGCHANGE_SOURCE_TECH,
	BUILDINGCHANGE_SOURCE_BONUS,
	BUILDINGCHANGE_SOURCE_VICINITY_BONUS,
};

enum BuildingChangeEffectTypes
{
	BUILDINGCHANGE_EFFECT_COMMERCE,		// iIndex: the commerce
	BUILDINGCHANGE_EFFECT_YIELD,		// iIndex: the yield
	BUILDINGCHANGE_EFFECT_HAPPINESS,
	BUILDINGCHANGE_EFFECT_HEALTH,
	BUILDINGCHANGE_EFFECT_SPECIALIST,	// iIndex: the specialist
};

struct BuildingChange
{
	int iSourceType;	// BuildingChangeSourceTypes
	int iSource;		// the tech or the resource
	int iEffect;		// BuildingChangeEffectTypes
	int iIndex;
	int iChange;
};

class CvBuildingInfo : public CvHotkeyInfo
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	CvBuildingInfo();
	virtual ~CvBuildingInfo();

	int getBuildingClassType() const;				// Exposed to Python
	int getVictoryPrereq() const;				// Exposed to Python
	int getFreeStartEra() const;						// Exposed to Python
	int getMaxStartEra() const;				// Exposed to Python
	int getObsoleteTech() const;				// Exposed to Python
	int getPrereqAndTech() const;				// Exposed to Python
	int getNoBonus() const;				// Exposed to Python
	int getPowerBonus() const;				// Exposed to Python
	int getFreeBonus() const;				// Exposed to Python
	int getNumFreeBonuses() const;				// Exposed to Python
	int getFreeBuildingClass() const;				// Exposed to Python
	void setNumFreeBuildingClass(int i);
	int getFreePromotion() const;				// Exposed to Python
	int getCivicOption() const;				// Exposed to Python
	int getAIWeight() const;				// Exposed to Python
	int getProductionCost() const;				// Exposed to Python
	int getHurryCostModifier() const;				// Exposed to Python
	int getHurryAngerModifier() const;				// Exposed to Python
	int getAdvancedStartCost() const;				// Exposed to Python
	int getAdvancedStartCostIncrease() const;				// Exposed to Python
	int getMinAreaSize() const;				// Exposed to Python
	int getNumCitiesPrereq() const;				// Exposed to Python
	int getNumTeamsPrereq() const;				// Exposed to Python
	int getUnitLevelPrereq() const;				// Exposed to Python
	int getMinLatitude() const;				// Exposed to Python
	int getMaxLatitude() const;				// Exposed to Python
	int getGreatPeopleRateModifier() const;				// Exposed to Python
	int getGreatGeneralRateModifier() const;				// Exposed to Python
	int getDomesticGreatGeneralRateModifier() const;				// Exposed to Python
	int getGlobalGreatPeopleRateModifier() const;				// Exposed to Python
	int getAnarchyModifier() const;				// Exposed to Python
	int getGoldenAgeModifier() const;				// Exposed to Python
	int getGlobalHurryModifier() const;				// Exposed to Python
	int getFreeExperience() const;				// Exposed to Python
	int getBaseFreeUnits() const;				// Exposed to Python (added by Trait Workshop)
	bool isPrereqMetAllCivs() const;			// Exposed to Python: bPrereqMetAllCivs (added by Trait Workshop)
	int getGlobalFreeExperience() const;				// Exposed to Python
	int getFoodKept() const;				// Exposed to Python
	int getAirlift() const;				// Exposed to Python
	int getAirModifier() const;				// Exposed to Python
	int getAirUnitCapacity() const;				// Exposed to Python
	int getNukeModifier() const;				// Exposed to Python
	int getNukeExplosionRand() const;				// Exposed to Python
	int getFreeSpecialist() const;				// Exposed to Python
	int getAreaFreeSpecialist() const;				// Exposed to Python
	int getGlobalFreeSpecialist() const;				// Exposed to Python
	int getHappiness() const;				// Exposed to Python
	int getAreaHappiness() const;				// Exposed to Python
	int getGlobalHappiness() const;				// Exposed to Python
	int getStateReligionHappiness() const;				// Exposed to Python
	int getWorkerSpeedModifier() const;				// Exposed to Python
	int getMilitaryProductionModifier() const;				// Exposed to Python
	int getSpaceProductionModifier() const;				// Exposed to Python
	int getGlobalSpaceProductionModifier() const;				// Exposed to Python
	int getTradeRoutes() const;				// Exposed to Python
	int getCoastalTradeRoutes() const;				// Exposed to Python
	int getGlobalTradeRoutes() const;				// Exposed to Python
	int getTradeRouteModifier() const;				// Exposed to Python
	int getForeignTradeRouteModifier() const;				// Exposed to Python
	int getAssetValue() const;				// Exposed to Python
	int getPowerValue() const;				// Exposed to Python
	int getSpecialBuildingType() const;				// Exposed to Python
	int getAdvisorType() const;				// Exposed to Python
	int getHolyCity() const;				// Exposed to Python
	int getReligionType() const;				// Exposed to Python
	int getStateReligion() const;				// Exposed to Python
	int getPrereqReligion() const;				// Exposed to Python
	int getPrereqCorporation() const;				// Exposed to Python
	int getFoundsCorporation() const;				// Exposed to Python
	int getGlobalReligionCommerce() const;				// Exposed to Python
	int getGlobalCorporationCommerce() const;				// Exposed to Python
	int getPrereqAndBonus() const;				// Exposed to Python
	int getGreatPeopleUnitClass() const;				// Exposed to Python
	int getGreatPeopleRateChange() const;				// Exposed to Python
	int getConquestProbability() const;				// Exposed to Python
	int getMaintenanceModifier() const;				// Exposed to Python
	int getWarWearinessModifier() const;				// Exposed to Python
	int getGlobalWarWearinessModifier() const;				// Exposed to Python
	int getEnemyWarWearinessModifier() const;				// Exposed to Python
	int getHealRateChange() const;				// Exposed to Python
	int getHealth() const;				// Exposed to Python
	int getAreaHealth() const;				// Exposed to Python
	int getGlobalHealth() const;				// Exposed to Python
	int getGlobalPopulationChange() const;				// Exposed to Python
	int getFreeTechs() const;				// Exposed to Python
	int getDefenseModifier() const;					// Exposed to Python
	int getBombardDefenseModifier() const;					// Exposed to Python
	int getAllCityDefenseModifier() const;				// Exposed to Python
	int getEspionageDefenseModifier() const;					// Exposed to Python
	int getMissionType() const;											// Exposed to Python
	void setMissionType(int iNewType);
	int getVoteSourceType() const;				// Exposed to Python

	float getVisibilityPriority() const;

	bool isTeamShare() const;				// Exposed to Python
	bool isWater() const;				// Exposed to Python
	bool isRiver() const;				// Exposed to Python
	bool isPower() const;				// Exposed to Python
	bool isDirtyPower() const;				// Exposed to Python
	bool isAreaCleanPower() const;		// Exposed to Python
	bool isAreaBorderObstacle() const;		// Exposed to Python
	bool isForceTeamVoteEligible() const;				// Exposed to Python
	bool isCapital() const;				// Exposed to Python
	bool isGovernmentCenter() const;				// Exposed to Python
	bool isGoldenAge() const;				// Exposed to Python
	bool isMapCentering() const;				// Exposed to Python
	bool isNoUnhappiness() const;				// Exposed to Python
	bool isNoUnhealthyPopulation() const;				// Exposed to Python
	bool isBuildingOnlyHealthy() const;				// Exposed to Python
	bool isNeverCapture() const;				// Exposed to Python
	bool isNukeImmune() const;				// Exposed to Python
	bool isPrereqReligion() const;				// Exposed to Python
	bool isCenterInCity() const;				// Exposed to Python
	bool isStateReligion() const;				// Exposed to Python
	bool isAllowsNukes() const;				// Exposed to Python

	const TCHAR* getConstructSound() const;				// Exposed to Python
	void setConstructSound(const TCHAR* szVal);
	const TCHAR* getArtDefineTag() const;				// Exposed to Python
	void setArtDefineTag(const TCHAR* szVal);
	const TCHAR* getMovieDefineTag() const;				// Exposed to Python
	void setMovieDefineTag(const TCHAR* szVal);

	// Arrays

	int getYieldChange(int i) const;				// Exposed to Python
	int* getYieldChangeArray() const;
	int getYieldModifier(int i) const;;				// Exposed to Python
	int* getYieldModifierArray() const;
	int getPowerYieldModifier(int i) const;				// Exposed to Python
	int* getPowerYieldModifierArray() const;
	int getAreaYieldModifier(int i) const;				// Exposed to Python
	int* getAreaYieldModifierArray() const;
	int getGlobalYieldModifier(int i) const;				// Exposed to Python
	int* getGlobalYieldModifierArray() const;
	int getSeaPlotYieldChange(int i) const;				// Exposed to Python
	int* getSeaPlotYieldChangeArray() const;
	int getRiverPlotYieldChange(int i) const;				// Exposed to Python
	int* getRiverPlotYieldChangeArray() const;
	// Per world wonder in the city / owned by the player (added by Trait Workshop)
	int getWorldWonderYieldChange(int i) const;				// Exposed to Python
	int* getWorldWonderYieldChangeArray() const;
	int getWorldWonderCommerceChange(int i) const;				// Exposed to Python
	int* getWorldWonderCommerceChangeArray() const;
	int getGlobalWorldWonderYieldChange(int i) const;				// Exposed to Python
	int* getGlobalWorldWonderYieldChangeArray() const;
	int getGlobalWorldWonderCommerceChange(int i) const;				// Exposed to Python
	int* getGlobalWorldWonderCommerceChangeArray() const;
	bool isAnyWorldWonderChange() const;
	int getGlobalSeaPlotYieldChange(int i) const;				// Exposed to Python
	int* getGlobalSeaPlotYieldChangeArray() const;

	int getCommerceChange(int i) const;				// Exposed to Python
	int* getCommerceChangeArray() const;
	int getObsoleteSafeCommerceChange(int i) const;				// Exposed to Python
	int* getObsoleteSafeCommerceChangeArray() const;
	int getAngryYieldChange(int i) const;				// Exposed to Python
	int* getAngryYieldChangeArray() const;
	int getAngryCommerceChange(int i) const;				// Exposed to Python
	int* getAngryCommerceChangeArray() const;
	int getUnhealthyYieldChange(int i) const;				// Exposed to Python
	int* getUnhealthyYieldChangeArray() const;
	int getUnhealthyCommerceChange(int i) const;				// Exposed to Python
	int* getUnhealthyCommerceChangeArray() const;
	int getCommerceChangeDoubleTime(int i) const;				// Exposed to Python
	int getCommerceModifier(int i) const;				// Exposed to Python
	int* getCommerceModifierArray() const;
	int getGlobalCommerceModifier(int i) const;				// Exposed to Python
	int* getGlobalCommerceModifierArray() const;
	int getSpecialistExtraCommerce(int i) const;	// Exposed to Python
	int* getSpecialistExtraCommerceArray() const;
	int getStateReligionCommerce(int i) const;				// Exposed to Python
	int* getStateReligionCommerceArray() const;
	int getCommerceHappiness(int i) const;				// Exposed to Python
	int getReligionChange(int i) const;				// Exposed to Python
	int getSpecialistCount(int i) const;				// Exposed to Python
	int getFreeSpecialistCount(int i) const;				// Exposed to Python
	int getBonusHealthChanges(int i) const;				// Exposed to Python
	int getBonusHappinessChanges(int i) const;				// Exposed to Python
	int getBonusProductionModifier(int i) const;				// Exposed to Python
	int getUnitCombatFreeExperience(int i) const;				// Exposed to Python
	bool isUpgradeAnywhereUnitCombat(int i) const;				// Exposed to Python
	bool isUpgradeAnywhereExcludeEnemy(int i) const;				// Exposed to Python
	int getDomainFreeExperience(int i) const;						// Exposed to Python
	int getDomainProductionModifier(int i) const;				// Exposed to Python
	int getPrereqAndTechs(int i) const;				// Exposed to Python
	int getPrereqOrBonuses(int i) const;				// Exposed to Python
	int getPlotRadius() const;				// Exposed to Python
	int getPlotRadiusCultureLevel() const;			// Exposed to Python
	int getNewCityCultureLevel() const;				// Exposed to Python
	int getNewCityPopulation() const;				// Exposed to Python
	bool isNewCityStateReligion() const;			// Exposed to Python
	int getOccupationTimeModifier() const;			// Exposed to Python
	int getOccupationTimeModifierPerCity() const;	// Exposed to Python (added by Trait Workshop)
	// ExtraTrainedUnits (added by Trait Workshop, CvExtraTrainedUnits.cpp): units that come with a unit trained in the city of the building
	const CvExtraTrainedUnitList& getExtraTrainedUnits() const;
	void resolveExtraTrainedUnits();
	int getExtraTrainedUnitsPercent(int iUnit) const;		// Exposed to Python: how many for 100 trained units of the type
	int getExtraTrainedUnitsCostPercent(int iUnit) const;	// Exposed to Python: % to the cost of the unit
	int getNumPrereqOrTraits() const;				// Exposed to Python
	int getPrereqOrTraits(int i) const;				// Exposed to Python
	const std::vector<int>& getPrereqOrTraitsVector() const;
	// FreeTraits (added by Trait Workshop): the owner has the traits while the building (not obsolete) is in one of its cities
	int getNumFreeTraits() const;				// Exposed to Python
	int getFreeTraits(int i) const;				// Exposed to Python
	const std::vector<int>& getFreeTraitsVector() const;
	// The Python hooks and the Actions (added by Trait Workshop, CvInfoEvents.h)
	const CvInfoEvents& getEvents() const;
	void resolveActions(int iInfo);			// after all the infos are loaded
	const TCHAR* getPythonHookByTag(const char* szTag) const;	// Exposed to Python: the expression of PyOnBuilt etc.
	int getNumActions() const;					// Exposed to Python
	const TCHAR* getActionWhen(int i) const;			// Exposed to Python
	const TCHAR* getActionPython(int i) const;		// Exposed to Python
	const TCHAR* getActionPyCondition(int i) const;	// Exposed to Python
	// PrereqAndSettledSpecialists (added by Trait Workshop): every entry is needed
	int getNumPrereqAndSettledSpecialists() const;			// Exposed to Python
	int getPrereqAndSettledSpecialistType(int i) const;		// Exposed to Python
	int getPrereqAndSettledSpecialistNum(int i) const;		// Exposed to Python
	// PrereqOrSettledSpecialists (added by Trait Workshop): one of the entries is enough
	int getNumPrereqOrSettledSpecialists() const;			// Exposed to Python
	int getPrereqOrSettledSpecialistType(int i) const;		// Exposed to Python
	int getPrereqOrSettledSpecialistNum(int i) const;		// Exposed to Python
	// PrereqOrBuildingClasses (added by Trait Workshop): the city needs one of the building classes
	int getNumPrereqOrBuildingClasses() const;			// Exposed to Python
	int getPrereqOrBuildingClass(int i) const;			// Exposed to Python
	// PrereqNotInCityBuildingClasses (added by Trait Workshop): the city must have none of the building classes
	int getNumPrereqNotInCityBuildingClasses() const;		// Exposed to Python
	int getPrereqNotInCityBuildingClass(int i) const;		// Exposed to Python
	int getPrereqPopulation() const;				// Exposed to Python
	int getPrereqCultureLevel() const;				// Exposed to Python
	// PrereqOrTerrains, PrereqOrFeatures, PrereqOrImprovements, PrereqRawVicinityBonuses and PrereqVicinityBonuses (added by
	// Trait Workshop): the city radius needs one of the entries of each list
	int getNumPrereqOrTerrains() const;				// Exposed to Python
	int getPrereqOrTerrain(int i) const;				// Exposed to Python
	int getNumPrereqOrFeatures() const;				// Exposed to Python
	int getPrereqOrFeature(int i) const;				// Exposed to Python
	int getNumPrereqOrImprovements() const;				// Exposed to Python
	int getPrereqOrImprovement(int i) const;			// Exposed to Python
	int getNumPrereqRawVicinityBonuses() const;			// Exposed to Python
	int getPrereqRawVicinityBonus(int i) const;			// Exposed to Python
	int getNumPrereqVicinityBonuses() const;			// Exposed to Python
	int getPrereqVicinityBonus(int i) const;			// Exposed to Python
	const std::vector<int>& getPrereqOrTerrainsVector() const;
	const std::vector<int>& getPrereqOrFeaturesVector() const;
	const std::vector<int>& getPrereqRawVicinityBonusesVector() const;
	const std::vector<int>& getPrereqVicinityBonusesVector() const;
	const std::vector<int>& getPrereqOrImprovementsVector() const;
	// PrereqAndCivics and PrereqOrCivics (added by Trait Workshop): the player needs every civic / one of the civics
	int getNumPrereqAndCivics() const;				// Exposed to Python
	int getPrereqAndCivic(int i) const;				// Exposed to Python
	int getNumPrereqOrCivics() const;				// Exposed to Python
	int getPrereqOrCivic(int i) const;				// Exposed to Python
	// TechCommerceChanges, TechYieldChanges, TechHappinessChanges, TechHealthChanges, TechSpecialistChanges,
	// BonusCommerceChanges, BonusYieldChanges and VicinityBonusYieldChanges (added by Trait Workshop)
	int getNumBuildingChanges() const;				// Exposed to Python
	const BuildingChange& getBuildingChange(int i) const;
	int getBuildingChangeSourceType(int i) const;	// Exposed to Python
	int getBuildingChangeSource(int i) const;		// Exposed to Python
	int getBuildingChangeEffect(int i) const;		// Exposed to Python
	int getBuildingChangeIndex(int i) const;		// Exposed to Python
	int getBuildingChangeValue(int i) const;		// Exposed to Python
	int getHappinessPercentPerPopulation() const;	// Exposed to Python
	int getHealthPercentPerPopulation() const;		// Exposed to Python
	// GlobalBuildingExtraCommerces (added by Trait Workshop): iSource is the building class, iIndex the commerce
	int getNumGlobalBuildingExtraCommerces() const;				// Exposed to Python
	const BuildingChange& getGlobalBuildingExtraCommerce(int i) const;
	int getGlobalBuildingExtraCommerceClass(int i) const;		// Exposed to Python
	int getGlobalBuildingExtraCommerceType(int i) const;		// Exposed to Python
	int getGlobalBuildingExtraCommerceValue(int i) const;		// Exposed to Python
	// FeatureYieldChanges (added by Trait Workshop): iSource is the feature, iIndex the yield
	bool isFeatureYieldChange() const;							// Exposed to Python: the building has the tag
	int getFeatureYieldChange(int iFeature, int iYield) const;	// Exposed to Python
	int getProductionTraits(int i) const;				// Exposed to Python
	int getHappinessTraits(int i) const;				// Exposed to Python
	int getBuildingHappinessChanges(int i) const;				// Exposed to Python
	int getPrereqNumOfBuildingClass(int i) const;				// Exposed to Python
	int getFlavorValue(int i) const;				// Exposed to Python
	int getImprovementFreeSpecialist(int i) const;				// Exposed to Python

	bool isCommerceFlexible(int i) const;				// Exposed to Python
	bool isCommerceChangeOriginalOwner(int i) const;				// Exposed to Python
	bool isBuildingClassNeededInCity(int i) const;				// Exposed to Python

	int getSpecialistYieldChange(int i, int j) const;			// Exposed to Python
	int* getSpecialistYieldChangeArray(int i) const;

	int getBonusYieldModifier(int i, int j) const;				// Exposed to Python
	int* getBonusYieldModifierArray(int i) const;

/************************************************************************************************/
/* UNOFFICIAL_PATCH                       06/27/10                    Afforess & jdog5000       */
/*                                                                                              */
/* Efficiency                                                                                   */
/************************************************************************************************/
	bool isAnySpecialistYieldChange() const;
	bool isAnyBonusYieldModifier() const;
/************************************************************************************************/
/* UNOFFICIAL_PATCH                        END                                                  */
/************************************************************************************************/

	// Other

	const CvArtInfoBuilding* getArtInfo() const;
	const CvArtInfoMovie* getMovieInfo() const;
	const TCHAR* getButton() const;
	const TCHAR* getMovie() const;

	// serialization
	void read(FDataStreamBase*);
	void write(FDataStreamBase*);
	bool read(CvXMLLoadUtility* pXML);

	// added by Trait Workshop: the tags of the mod (CvInfoBlocks.cpp)
	void initTraitWorkshop();
	void uninitTraitWorkshop();
	void readTraitWorkshop(CvXMLLoadUtility* pXML);
	void readTraitWorkshop(FDataStreamBase* stream, uint uiClassFlag = SAVE_FLAG_TRAIT_WORKSHOP_BLOCK);
	void writeTraitWorkshop(FDataStreamBase* stream);
	bool readPass3();

	//---------------------------------------PUBLIC MEMBER VARIABLES---------------------------------
protected:

	int m_iBuildingClassType;						
	int m_iVictoryPrereq;
	int m_iFreeStartEra;
	int m_iMaxStartEra;
	int m_iObsoleteTech;								
	int m_iPrereqAndTech;								
	int m_iNoBonus;									
	int m_iPowerBonus;									
	int m_iFreeBonus;									
	int m_iNumFreeBonuses;							
	int m_iFreeBuildingClass;									
	int m_iFreePromotion;								
	int m_iCivicOption;									
	int m_iAIWeight;
	int m_iProductionCost;
	int m_iHurryCostModifier;
	int m_iHurryAngerModifier;
	int m_iAdvancedStartCost;
	int m_iAdvancedStartCostIncrease;
	int m_iMinAreaSize;									
	int m_iNumCitiesPrereq;							
	int m_iNumTeamsPrereq;							
	int m_iUnitLevelPrereq;							
	int m_iMinLatitude;									
	int m_iMaxLatitude;									
	int m_iGreatPeopleRateModifier;				
	int m_iGreatGeneralRateModifier;				
	int m_iDomesticGreatGeneralRateModifier;						
	int m_iGlobalGreatPeopleRateModifier;	
	int m_iAnarchyModifier;							
	int m_iGoldenAgeModifier;							
	int m_iGlobalHurryModifier;						
	int m_iFreeExperience;
	int m_iBaseFreeUnits;	// added by Trait Workshop
	int m_iGlobalFreeExperience;						
	bool m_bPrereqMetAllCivs;	// added by Trait Workshop
	int m_iFoodKept;
	int m_iAirlift;
	int m_iAirModifier;									
	int m_iAirUnitCapacity;									
	int m_iNukeModifier;
	int m_iNukeExplosionRand;
	int m_iFreeSpecialist;								
	int m_iAreaFreeSpecialist;						
	int m_iGlobalFreeSpecialist;						
	int m_iHappiness;									
	int m_iAreaHappiness;								
	int m_iGlobalHappiness;							
	int m_iStateReligionHappiness;				
	int m_iWorkerSpeedModifier;					
	int m_iMilitaryProductionModifier;				
	int m_iSpaceProductionModifier;				
	int m_iGlobalSpaceProductionModifier;	
	int m_iTradeRoutes;									
	int m_iCoastalTradeRoutes;						
	int m_iGlobalTradeRoutes;						
	int m_iTradeRouteModifier;						
	int m_iForeignTradeRouteModifier;						
	int m_iAssetValue;									
	int m_iPowerValue;									
	int m_iSpecialBuildingType;						
	int m_iAdvisorType;
	int m_iHolyCity;										
	int m_iReligionType;								
	int m_iStateReligion;								
	int m_iPrereqReligion;								
	int m_iPrereqCorporation;								
	int m_iFoundsCorporation;					
	int m_iGlobalReligionCommerce;
	int m_iGlobalCorporationCommerce;
	int m_iPrereqAndBonus;							
	int m_iGreatPeopleUnitClass;					
	int m_iGreatPeopleRateChange;				
	int m_iConquestProbability;						
	int m_iMaintenanceModifier;					
	int m_iWarWearinessModifier;					
	int m_iGlobalWarWearinessModifier;
	int m_iEnemyWarWearinessModifier;					
	int m_iHealRateChange;
	int m_iHealth;
	int m_iAreaHealth;
	int m_iGlobalHealth;
	int m_iGlobalPopulationChange;
	int m_iFreeTechs;
	int m_iDefenseModifier;
	int m_iBombardDefenseModifier;
	int m_iAllCityDefenseModifier;
	int m_iEspionageDefenseModifier;
	int m_iMissionType;
	int m_iVoteSourceType;

	float m_fVisibilityPriority;

	bool m_bTeamShare;
	bool m_bWater;								
	bool m_bRiver;									
	bool m_bPower;								
	bool m_bDirtyPower;
	bool m_bAreaCleanPower;
	bool m_bAreaBorderObstacle;
	bool m_bForceTeamVoteEligible;
	bool m_bCapital;
	bool m_bGovernmentCenter;
	bool m_bGoldenAge;
	bool m_bMapCentering;
	bool m_bNoUnhappiness;
	bool m_bNoUnhealthyPopulation;
	bool m_bBuildingOnlyHealthy;			
	bool m_bNeverCapture;					
	bool m_bNukeImmune;					
	bool m_bPrereqReligion;					
	bool m_bCenterInCity;
	bool m_bStateReligion;
	bool m_bAllowsNukes;

	CvString m_szConstructSound;
	CvString m_szArtDefineTag;
	CvString m_szMovieDefineTag;

	// Arrays

	int* m_piPrereqAndTechs;
	int* m_piPrereqOrBonuses;
	std::vector<int> m_aiPrereqOrTraits;
	std::vector<int> m_aiFreeTraits;
	std::vector<int> m_aiPrereqAndSettledSpecialistType;
	std::vector<int> m_aiPrereqAndSettledSpecialistNum;
	std::vector<int> m_aiPrereqOrSettledSpecialistType;
	std::vector<int> m_aiPrereqOrSettledSpecialistNum;
	std::vector<int> m_aiPrereqOrBuildingClasses;
	std::vector<int> m_aiPrereqNotInCityBuildingClasses;
	std::vector<int> m_aiPrereqOrTerrains;
	std::vector<int> m_aiPrereqOrFeatures;
	std::vector<int> m_aiPrereqOrImprovements;
	std::vector<int> m_aiPrereqRawVicinityBonuses;
	std::vector<int> m_aiPrereqVicinityBonuses;
	std::vector<int> m_aiPrereqAndCivics;
	std::vector<int> m_aiPrereqOrCivics;
	std::vector<CvString> m_aszPrereqAndCivicTypes;	// read() keeps the types as strings until readPass3() (civics are loaded later)
	std::vector<CvString> m_aszPrereqOrCivicTypes;
	std::vector<BuildingChange> m_aBuildingChanges;
	int m_iHappinessPercentPerPopulation;
	int m_iHealthPercentPerPopulation;
	std::vector<BuildingChange> m_aGlobalBuildingExtraCommerces;
	std::vector<BuildingChange> m_aFeatureYieldChanges;	// added by Trait Workshop
	int m_iPrereqPopulation;
	int m_iPrereqCultureLevel;
	int m_iPlotRadius;
	int m_iPlotRadiusCultureLevel;
	int m_iNewCityCultureLevel;
	int m_iNewCityPopulation;
	int m_iOccupationTimeModifier;
	int m_iOccupationTimeModifierPerCity;	// added by Trait Workshop
	CvExtraTrainedUnitList m_kExtraTrainedUnits;	// added by Trait Workshop
	bool m_bNewCityStateReligion;
	int* m_piProductionTraits;
	int* m_piHappinessTraits;
	int* m_piSeaPlotYieldChange;
	int* m_piRiverPlotYieldChange;
	int* m_piWorldWonderYieldChange;
	int* m_piWorldWonderCommerceChange;
	int* m_piGlobalWorldWonderYieldChange;
	int* m_piGlobalWorldWonderCommerceChange;
	int* m_piGlobalSeaPlotYieldChange;
	int* m_piYieldChange;
	int* m_piYieldModifier;
	int* m_piPowerYieldModifier;
	int* m_piAreaYieldModifier;
	int* m_piGlobalYieldModifier;
	int* m_piCommerceChange;
	int* m_piObsoleteSafeCommerceChange;
	int* m_piAngryYieldChange;
	int* m_piAngryCommerceChange;
	int* m_piUnhealthyYieldChange;
	int* m_piUnhealthyCommerceChange;
	CvInfoEvents m_kEvents;	// added by Trait Workshop
	int* m_piCommerceChangeDoubleTime;
	int* m_piCommerceModifier;
	int* m_piGlobalCommerceModifier;
	int* m_piSpecialistExtraCommerce;
	int* m_piStateReligionCommerce;
	int* m_piCommerceHappiness;
	int* m_piReligionChange;
	int* m_piSpecialistCount;
	int* m_piFreeSpecialistCount;
	int* m_piBonusHealthChanges;
	int* m_piBonusHappinessChanges;
	int* m_piBonusProductionModifier;
	int* m_piUnitCombatFreeExperience;
	bool* m_pabUpgradeAnywhereUnitCombat;
	bool* m_pabUpgradeAnywhereExcludeEnemy;
	int* m_piDomainFreeExperience;
	int* m_piDomainProductionModifier;
	int* m_piBuildingHappinessChanges;
	int* m_piPrereqNumOfBuildingClass;
	int* m_piFlavorValue;
	int* m_piImprovementFreeSpecialist;

	bool* m_pbCommerceFlexible;
	bool* m_pbCommerceChangeOriginalOwner;
	bool* m_pbBuildingClassNeededInCity;

	int** m_ppaiSpecialistYieldChange;
	int** m_ppaiBonusYieldModifier;
/************************************************************************************************/
/* UNOFFICIAL_PATCH                       06/27/10                    Afforess & jdog5000       */
/*                                                                                              */
/* Efficiency                                                                                   */
/************************************************************************************************/
	bool m_bAnySpecialistYieldChange;
	bool m_bAnyBonusYieldModifier;
/************************************************************************************************/
/* UNOFFICIAL_PATCH                        END                                                  */
/************************************************************************************************/
};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvSpecialBuildingInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvSpecialBuildingInfo :
	public CvInfoBase
{

	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	CvSpecialBuildingInfo();
	virtual ~CvSpecialBuildingInfo();

	int getObsoleteTech( void ) const;					// Exposed to Python
	int getTechPrereq( void ) const;						// Exposed to Python
	int getTechPrereqAnyone( void ) const;						// Exposed to Python

	bool isValid( void ) const;									// Exposed to Python

	// Arrays

	int getProductionTraits(int i) const;				// Exposed to Python

	bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------
protected:

	int m_iObsoleteTech;
	int m_iTechPrereq;
	int m_iTechPrereqAnyone;

	bool m_bValid;

	// Arrays

	int* m_piProductionTraits;

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvBuildingClassInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvBuildingClassInfo :
	public CvInfoBase
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	CvBuildingClassInfo();
	virtual ~CvBuildingClassInfo();

	int getMaxGlobalInstances() const;				// Exposed to Python
	int getMaxTeamInstances() const;				// Exposed to Python
	int getMaxPlayerInstances() const;				// Exposed to Python
	int getExtraPlayerInstances() const;				// Exposed to Python
	int getDefaultBuildingIndex() const;				// Exposed to Python
	void setDefaultBuildingIndex(int i);

	bool isNoLimit() const;				// Exposed to Python
	bool isMonument() const;				// Exposed to Python

	// Arrays

	int getVictoryThreshold(int i) const;				// Exposed to Python

	bool read(CvXMLLoadUtility* pXML);
	bool readPass3();

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------
protected:

	int m_iMaxGlobalInstances;
	int m_iMaxTeamInstances;
	int m_iMaxPlayerInstances;
	int m_iExtraPlayerInstances;
	int m_iDefaultBuildingIndex;

	bool m_bNoLimit;
	bool m_bMonument;

	// Arrays

	int* m_piVictoryThreshold;

};


//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvRiverInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvRiverInfo :
	public CvInfoBase
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	CvRiverInfo();
	virtual ~CvRiverInfo();

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------
protected:
	
};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvRiverModelInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvRiverModelInfo :
	public CvInfoBase
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	DllExport CvRiverModelInfo();
	DllExport virtual ~CvRiverModelInfo();

	DllExport const TCHAR* getModelFile() const;				// Exposed to Python
	DllExport void setModelFile(const TCHAR* szVal);				// The model filename
	DllExport const TCHAR* getBorderFile() const;				// Exposed to Python
	DllExport void setBorderFile(const TCHAR* szVal);				// The model filename

	DllExport int getTextureIndex() const;
	DllExport const TCHAR* getDeltaString() const;				//Exposed to Python
	DllExport const TCHAR* getConnectString() const;				// Exposed to Python
	DllExport const TCHAR* getRotateString() const;				// Exposed to Python

	bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------

protected:

	CvString m_szModelFile;					// The model filename
	CvString m_szBorderFile;				// The border filename

	TCHAR		m_szDeltaString[32];		// The delta type
	TCHAR		m_szConnectString[32];		// The connections this cell makes ( N S E W NE NW SE SW )
	TCHAR		m_szRotateString[32];		// The possible rotations for this cell ( 0 90 180 270 )
	int			m_iTextureIndex;
};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvRouteModelInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvRouteModelInfo :
	public CvInfoBase
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	DllExport CvRouteModelInfo();
	DllExport virtual ~CvRouteModelInfo();

	DllExport RouteTypes getRouteType() const;				// The route type

	DllExport const TCHAR* getModelFile() const;				// Exposed to Python
	DllExport void setModelFile(const TCHAR* szVal);				// The model filename
	DllExport const TCHAR* getLateModelFile() const;				// Exposed to Python
	DllExport void setLateModelFile(const TCHAR* szVal);				// The model filename
	DllExport const TCHAR* getModelFileKey() const;				// Exposed to Python
	DllExport void setModelFileKey(const TCHAR* szVal);				// The model filename Key

	DllExport bool isAnimated() const;

	DllExport const TCHAR* getConnectString() const;				// Exposed to Python
	DllExport const TCHAR* getModelConnectString() const;			// Exposed to Python
	DllExport const TCHAR* getRotateString() const;				// Exposed to Python

	bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------

protected:

	RouteTypes	m_eRouteType;			// The route type

	CvString m_szModelFile;				// The model filename
	CvString m_szLateModelFile;				// The model filename
	CvString m_szModelFileKey;			// The model file key reference 
	bool m_bAnimated;

	TCHAR		m_szConnectString[32];	// The connections this cell makes ( N S E W NE NW SE SW )
	TCHAR		m_szModelConnectString[32];	// The connections this model makes ( N S E W NE NW SE SW )
	TCHAR		m_szRotateString[32];	// The possible rotations for this cell ( 0 90 180 270 )
};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvCivilizationInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvArtInfoCivilization;
class CvCivilizationInfo :
	public CvInfoBase
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	DllExport CvCivilizationInfo();
	DllExport virtual ~CvCivilizationInfo();
	DllExport virtual void reset();

	DllExport int getDefaultPlayerColor() const;				// Expose to Python
	DllExport int getArtStyleType() const;				// Expose to Python
	DllExport int getUnitArtStyleType() const;         // Expose to Python
	DllExport int getNumCityNames() const;				// Expose to Python
	DllExport int getNumLeaders() const;				// Exposed to Python - the number of leaders the Civ has, this is needed so that random leaders can be generated easily
	DllExport int getSelectionSoundScriptId() const;				// Expose to Python
	DllExport int getActionSoundScriptId() const;				// Expose to Python

	DllExport bool isAIPlayable() const;				// Expose to Python
	DllExport bool isPlayable() const;				// Expose to Python

	std::wstring pyGetShortDescription(uint uiForm) { return getShortDescription(uiForm); }				// Exposed to Python
	DllExport const wchar* getShortDescription(uint uiForm = 0);
	DllExport const wchar* getShortDescriptionKey() const;				// Exposed to Python
	std::wstring pyGetShortDescriptionKey() { return getShortDescriptionKey(); }				// Exposed to Python
	
	std::wstring pyGetAdjective(uint uiForm) { return getAdjective(uiForm);  }	// Exposed to Python
	DllExport const wchar* getAdjective(uint uiForm = 0);				
	DllExport const wchar* getAdjectiveKey() const;				// Exposed to Python
	std::wstring pyGetAdjectiveKey() { return getAdjectiveKey(); }				// Exposed to Python

	DllExport const TCHAR* getFlagTexture() const;
	DllExport const TCHAR* getArtDefineTag() const;
	DllExport void setArtDefineTag(const TCHAR* szVal);
	// Arrays

	DllExport int getCivilizationBuildings(int i) const;				// Exposed to Python
	DllExport int getCivilizationUnits(int i) const;				// Exposed to Python
	DllExport int getCivilizationFreeUnitsClass(int i) const;				// Exposed to Python
	DllExport int getCivilizationInitialCivics(int i) const;				// Exposed to Python

	DllExport bool isLeaders(int i) const;				// Exposed to Python
	DllExport bool isCivilizationFreeBuildingClass(int i) const;				// Exposed to Python
	DllExport bool isCivilizationFreeTechs(int i) const;				// Exposed to Python
	DllExport bool isCivilizationDisableTechs(int i) const;				// Exposed to Python
	bool hasTrait(int i) const;				// Exposed to Python
	bool isUniqueBuild(int i) const;			// Exposed to Python: UniqueBuilds (added by Trait Workshop)
	bool isBuildOfCivilization(int i) const;	// Exposed to Python: UniqueBuilds or PrereqOrTraits with a trait of the civilization
	void updateCivilizationUniqueBuilds();
	int getStartBiasCoastal() const;				// Exposed to Python: start bias (added by Trait Workshop)
	int getStartBiasRiver() const;					// Exposed to Python
	int getStartBiasLake() const;					// Exposed to Python
	const std::vector<StartBiasLatitude>& getStartBiasLatitudes() const;
	int getNumStartBiasLatitudes() const;			// Exposed to Python
	int getStartBiasLatitudeMin(int i) const;		// Exposed to Python
	int getStartBiasLatitudeMax(int i) const;		// Exposed to Python
	int getStartBiasLatitudePercent(int i) const;	// Exposed to Python
	int getStartBiasTerrain(int i) const;			// Exposed to Python
	int getStartBiasFeature(int i) const;			// Exposed to Python
	int getStartBiasBonus(int i) const;				// Exposed to Python

	DllExport std::string getCityNames(int i) const;				// Exposed to Python

	DllExport const CvArtInfoCivilization* getArtInfo() const;
	DllExport const TCHAR* getButton() const;

	DllExport int getDerivativeCiv() const;																// Exposed to Python
	void setDerivativeCiv(int iCiv);

	bool read(CvXMLLoadUtility* pXML);
	DllExport bool readPass2(CvXMLLoadUtility* pXML);
	DllExport void read(FDataStreamBase* stream);
	DllExport void write(FDataStreamBase* stream);

	// added by Trait Workshop: the tags of the mod (CvInfoBlocks.cpp)
	void initTraitWorkshop();
	void uninitTraitWorkshop();
	void readTraitWorkshop(CvXMLLoadUtility* pXML);
	void readTraitWorkshop(FDataStreamBase* stream, uint uiClassFlag = SAVE_FLAG_TRAIT_WORKSHOP_BLOCK);
	void writeTraitWorkshop(FDataStreamBase* stream);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------

protected:

	int m_iDefaultPlayerColor;	
	int m_iArtStyleType;				
	int m_iUnitArtStyleType;  // FlavorUnits by Impaler[WrG]
	int m_iNumCityNames;			
	int m_iNumLeaders;				 // the number of leaders the Civ has, this is needed so that random leaders can be generated easily
	int m_iSelectionSoundScriptId;
	int m_iActionSoundScriptId;
	int m_iDerivativeCiv;

	bool m_bAIPlayable;			
	bool m_bPlayable;				

	CvString m_szArtDefineTag;
	CvWString m_szShortDescriptionKey;
	CvWString m_szAdjectiveKey;
	// Arrays

	int* m_piCivilizationBuildings;
	int* m_piCivilizationUnits;
	int* m_piCivilizationFreeUnitsClass;
	int* m_piCivilizationInitialCivics;

	bool* m_pbLeaders;
	bool* m_pbCivilizationFreeBuildingClass;
	bool* m_pbCivilizationFreeTechs;
	bool* m_pbCivilizationDisableTechs;
	bool* m_pbTraits;
	bool* m_pbUniqueBuilds;
	int m_iStartBiasCoastal;				// start bias (added by Trait Workshop)
	int m_iStartBiasRiver;
	int m_iStartBiasLake;
	std::vector<StartBiasLatitude> m_aStartBiasLatitudes;
	int* m_piStartBiasTerrains;
	int* m_piStartBiasFeatures;
	int* m_piStartBiasBonuses;

	CvString* m_paszCityNames;

	mutable std::vector<CvWString> m_aszShortDescription;
	mutable std::vector<CvWString> m_aszAdjective;
};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvVictoryInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvVictoryInfo :
	public CvInfoBase
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	CvVictoryInfo();
	virtual ~CvVictoryInfo();

	int getPopulationPercentLead() const;				// Exposed to Python
	int getLandPercent() const;				// Exposed to Python
	int getMinLandPercent() const;				// Exposed to Python
	int getReligionPercent() const;				// Exposed to Python
	int getCityCulture() const;				// Exposed to Python
	int getNumCultureCities() const;				// Exposed to Python
	int getTotalCultureRatio() const;				// Exposed to Python
	int getVictoryDelayTurns() const;				// Exposed to Python

	bool isTargetScore() const;				// Exposed to Python
	bool isEndScore() const;					// Exposed to Python
	bool isConquest() const;					// Exposed to Python
	bool isDiploVote() const;					// Exposed to Python
	DllExport bool isPermanent() const;					// Exposed to Python

	const char* getMovie() const;

	bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------

protected:

	int m_iPopulationPercentLead;
	int m_iLandPercent;
	int m_iMinLandPercent;
	int m_iReligionPercent;
	int m_iCityCulture;
	int m_iNumCultureCities;
	int m_iTotalCultureRatio;
	int m_iVictoryDelayTurns;

	bool m_bTargetScore;
	bool m_bEndScore;
	bool m_bConquest;
	bool m_bDiploVote;
	bool m_bPermanent;

	CvString m_szMovie;

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvHurryInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvHurryInfo :
	public CvInfoBase
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
	public:

		CvHurryInfo();
		virtual ~CvHurryInfo();

		int getGoldPerProduction() const;					// Exposed to Python
		int getProductionPerPopulation() const;		// Exposed to Python

		bool isAnger() const;											// Exposed to Python

		bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PUBLIC MEMBER VARIABLES---------------------------------
	protected:

		int m_iGoldPerProduction;
		int m_iProductionPerPopulation;

		bool m_bAnger;

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvHandicapInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvHandicapInfo :
	public CvInfoBase
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	CvHandicapInfo();
	virtual ~CvHandicapInfo();

	int getFreeWinsVsBarbs() const;				// Exposed to Python
	int getAnimalAttackProb() const;				// Exposed to Python
	int getStartingLocationPercent() const;				// Exposed to Python
	int getAdvancedStartPointsMod() const;				// Exposed to Python
	int getStartingGold() const;				// Exposed to Python
	int getFreeUnits() const;				// Exposed to Python
	int getUnitCostPercent() const;				// Exposed to Python
	int getResearchPercent() const;				// Exposed to Python
	int getDistanceMaintenancePercent() const;				// Exposed to Python
	int getNumCitiesMaintenancePercent() const;				// Exposed to Python
	int getMaxNumCitiesMaintenance() const;				// Exposed to Python
	int getColonyMaintenancePercent() const;				// Exposed to Python
	int getMaxColonyMaintenance() const;				// Exposed to Python
	int getCorporationMaintenancePercent() const;				// Exposed to Python
	int getCivicUpkeepPercent() const;				// Exposed to Python
	int getInflationPercent() const;				// Exposed to Python
	int getHealthBonus() const;				// Exposed to Python
	int getHappyBonus() const;				// Exposed to Python
	int getAttitudeChange() const;				// Exposed to Python
	int getNoTechTradeModifier() const;				// Exposed to Python
	int getTechTradeKnownModifier() const;				// Exposed to Python
	int getUnownedTilesPerGameAnimal() const;				// Exposed to Python
	int getUnownedTilesPerBarbarianUnit() const;				// Exposed to Python
	int getUnownedWaterTilesPerBarbarianUnit() const;				// Exposed to Python
	int getUnownedTilesPerBarbarianCity() const;				// Exposed to Python
	int getBarbarianCreationTurnsElapsed() const;				// Exposed to Python
	int getBarbarianCityCreationTurnsElapsed() const;				// Exposed to Python
	int getBarbarianCityCreationProb() const;				// Exposed to Python
	int getAnimalCombatModifier() const;				// Exposed to Python
	int getBarbarianCombatModifier() const;				// Exposed to Python
	int getAIAnimalCombatModifier() const;				// Exposed to Python
	int getAIBarbarianCombatModifier() const;				// Exposed to Python

	int getStartingDefenseUnits() const;						// Exposed to Python
	int getStartingWorkerUnits() const;							// Exposed to Python
	int getStartingExploreUnits() const;						// Exposed to Python
	int getAIStartingUnitMultiplier() const;				// Exposed to Python
	int getAIStartingDefenseUnits() const;				// Exposed to Python
	int getAIStartingWorkerUnits() const;				// Exposed to Python
	int getAIStartingExploreUnits() const;				// Exposed to Python
	int getBarbarianInitialDefenders() const;				// Exposed to Python
	int getAIDeclareWarProb() const;								// Exposed to Python
	int getAIWorkRateModifier() const;				// Exposed to Python
	int getAIGrowthPercent() const;				// Exposed to Python
	int getAITrainPercent() const;				// Exposed to Python
	int getAIWorldTrainPercent() const;				// Exposed to Python
	int getAIConstructPercent() const;				// Exposed to Python
	int getAIWorldConstructPercent() const;				// Exposed to Python
	int getAICreatePercent() const;				// Exposed to Python
	int getAIWorldCreatePercent() const;				// Exposed to Python
	int getAICivicUpkeepPercent() const;				// Exposed to Python
	int getAIUnitCostPercent() const;				// Exposed to Python
	int getAIUnitSupplyPercent() const;				// Exposed to Python
	int getAIUnitUpgradePercent() const;				// Exposed to Python
	int getAIInflationPercent() const;				// Exposed to Python
	int getAIWarWearinessPercent() const;				// Exposed to Python
	int getAIPerEraModifier() const;						// Exposed to Python
	int getAIAdvancedStartPercent() const;						// Exposed to Python
	int getNumGoodies() const;				// Exposed to Python

	// Arrays

	int getGoodies(int i) const;				// Exposed to Python
	int isFreeTechs(int i) const;				// Exposed to Python
	int isAIFreeTechs(int i) const;				// Exposed to Python

	void read(FDataStreamBase* stream);
	void write(FDataStreamBase* stream);

	bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------
protected:

	int m_iFreeWinsVsBarbs;
	int m_iAnimalAttackProb;
	int m_iStartingLocationPercent;						
	int m_iAdvancedStartPointsMod;											
	int m_iStartingGold;											
	int m_iFreeUnits;												
	int m_iUnitCostPercent;									
	int m_iResearchPercent;									
	int m_iDistanceMaintenancePercent;				
	int m_iNumCitiesMaintenancePercent;				
	int m_iMaxNumCitiesMaintenance;					
	int m_iColonyMaintenancePercent;				
	int m_iMaxColonyMaintenance;					
	int m_iCorporationMaintenancePercent;				
	int m_iCivicUpkeepPercent;								
	int m_iInflationPercent;									
	int m_iHealthBonus;									
	int m_iHappyBonus;										
	int m_iAttitudeChange;
	int m_iNoTechTradeModifier;
	int m_iTechTradeKnownModifier;
	int m_iUnownedTilesPerGameAnimal;				
	int m_iUnownedTilesPerBarbarianUnit;			
	int m_iUnownedWaterTilesPerBarbarianUnit;	
	int m_iUnownedTilesPerBarbarianCity;			
	int m_iBarbarianCreationTurnsElapsed;			
	int m_iBarbarianCityCreationTurnsElapsed;	
	int m_iBarbarianCityCreationProb;					
	int m_iAnimalCombatModifier;
	int m_iBarbarianCombatModifier;
	int m_iAIAnimalCombatModifier;
	int m_iAIBarbarianCombatModifier;

	int m_iStartingDefenseUnits;
	int m_iStartingWorkerUnits;
	int m_iStartingExploreUnits;
	int m_iAIStartingUnitMultiplier;					
	int m_iAIStartingDefenseUnits;				
	int m_iAIStartingWorkerUnits;					
	int m_iAIStartingExploreUnits;					
	int m_iBarbarianInitialDefenders;			
	int m_iAIDeclareWarProb;
	int m_iAIWorkRateModifier;
	int m_iAIGrowthPercent;
	int m_iAITrainPercent;
	int m_iAIWorldTrainPercent;
	int m_iAIConstructPercent;
	int m_iAIWorldConstructPercent;
	int m_iAICreatePercent;
	int m_iAIWorldCreatePercent;
	int m_iAICivicUpkeepPercent;
	int m_iAIUnitCostPercent;
	int m_iAIUnitSupplyPercent;
	int m_iAIUnitUpgradePercent;
	int m_iAIInflationPercent;
	int m_iAIWarWearinessPercent;
	int m_iAIPerEraModifier;
	int m_iAIAdvancedStartPercent;
	int m_iNumGoodies;

	CvString m_szHandicapName;

	// Arrays

	int* m_piGoodies;

	bool* m_pbFreeTechs;
	bool* m_pbAIFreeTechs;

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvGameSpeedInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvGameSpeedInfo :
	public CvInfoBase
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	CvGameSpeedInfo();
	virtual ~CvGameSpeedInfo();

	int getGrowthPercent() const;						// Exposed to Python
	int getTrainPercent() const;						// Exposed to Python
	int getConstructPercent() const;				// Exposed to Python
	int getCreatePercent() const;						// Exposed to Python
	int getResearchPercent() const;					// Exposed to Python
	int getBuildPercent() const;						// Exposed to Python
	int getImprovementPercent() const;			// Exposed to Python
	int getGreatPeoplePercent() const;			// Exposed to Python
	int getAnarchyPercent() const;					// Exposed to Python
	int getBarbPercent() const;							// Exposed to Python
	int getFeatureProductionPercent() const;				// Exposed to Python
	int getUnitDiscoverPercent() const;			// Exposed to Python
	int getUnitHurryPercent() const;				// Exposed to Python
	int getUnitTradePercent() const;				// Exposed to Python
	int getUnitGreatWorkPercent() const;		// Exposed to Python
	int getGoldenAgePercent() const;				// Exposed to Python
	int getHurryPercent() const;						// Exposed to Python
	int getHurryConscriptAngerPercent() const;	// Exposed to Python
	int getInflationOffset() const;					// Exposed to Python
	int getInflationPercent() const;				// Exposed to Python
	int getVictoryDelayPercent() const;				// Exposed to Python
	int getNumTurnIncrements() const;				// Exposed to Python

	GameTurnInfo& getGameTurnInfo(int iIndex) const;				// Exposed to Python
	void allocateGameTurnInfos(const int iSize);

	bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------
protected:

	int m_iGrowthPercent;
	int m_iTrainPercent;
	int m_iConstructPercent;
	int m_iCreatePercent;
	int m_iResearchPercent;
	int m_iBuildPercent;
	int m_iImprovementPercent;
	int m_iGreatPeoplePercent;
	int m_iAnarchyPercent;
	int m_iBarbPercent;
	int m_iFeatureProductionPercent;
	int m_iUnitDiscoverPercent;
	int m_iUnitHurryPercent;
	int m_iUnitTradePercent;
	int m_iUnitGreatWorkPercent;
	int m_iGoldenAgePercent;
	int m_iHurryPercent;
	int m_iHurryConscriptAngerPercent;
	int m_iInflationOffset;
	int m_iInflationPercent;
	int m_iVictoryDelayPercent;
	int m_iNumTurnIncrements;

	CvString m_szGameSpeedName;
	GameTurnInfo* m_pGameTurnInfo;
};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvTurnTimerInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvTurnTimerInfo :
	public CvInfoBase
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	CvTurnTimerInfo();
	virtual ~CvTurnTimerInfo();

	int getBaseTime() const;				// Exposed to Python
	int getCityBonus() const;				// Exposed to Python
	int getUnitBonus() const;				// Exposed to Python
	int getFirstTurnMultiplier() const;				// Exposed to Python

	bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------
protected:

	int m_iBaseTime;
	int m_iCityBonus;
	int m_iUnitBonus;
	int m_iFirstTurnMultiplier;
};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvBuildInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvBuildInfo : public CvHotkeyInfo
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	CvBuildInfo();
	virtual ~CvBuildInfo();

	int getTime() const;				// Exposed to Python
	int getCost() const;				// Exposed to Python
	int getTechPrereq() const;				// Exposed to Python
	int getImprovement() const;				// Exposed to Python
	int getRoute() const;				// Exposed to Python
	DllExport int getEntityEvent() const;				// Exposed to Python
	DllExport int getMissionType() const;				// Exposed to Python
	void setMissionType(int iNewType);

	bool isKill() const;				// Exposed to Python

	// PrereqOrTraits, ReplacedBuild and UnitsFromBuild (added by Trait Workshop)
	int getNumPrereqOrTraits() const;				// Exposed to Python
	int getPrereqOrTraits(int i) const;				// Exposed to Python
	const std::vector<int>& getPrereqOrTraitsVector() const;
	// DisableTraits (added by Trait Workshop): the players with one of the traits cannot do the build
	int getNumDisableTraits() const;				// Exposed to Python
	int getDisableTraits(int i) const;				// Exposed to Python
	const std::vector<int>& getDisableTraitsVector() const;
	int getReplacedBuild() const;				// Exposed to Python
	int getUnitsFromBuild() const;				// Exposed to Python
	bool isCivilizationUnique() const;			// a civilization has it in UniqueBuilds (added by Trait Workshop)
	void setCivilizationUnique(bool bNewValue);
	// RiverEdge, RiverFeature and iMaxPlotRiverEdges (added by Trait Workshop): the build digs a river (canal)
	int getRiverEdge() const;				// Exposed to Python
	int getRiverFeature() const;				// Exposed to Python
	int getMaxPlotRiverEdges() const;				// Exposed to Python
	bool isFromAdjacentPlot() const;				// Exposed to Python: bFromAdjacentPlot (added by Trait Workshop)

	// Arrays

	int getFeatureTech(int i) const;				// Exposed to Python
	int getFeatureTime(int i) const;				// Exposed to Python
	int getFeatureProduction(int i) const;				// Exposed to Python

	bool isFeatureRemove(int i) const;				// Exposed to Python

	bool read(CvXMLLoadUtility* pXML);

	// added by Trait Workshop: the tags of the mod (CvInfoBlocks.cpp)
	void initTraitWorkshop();
	void readTraitWorkshop(CvXMLLoadUtility* pXML);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------

protected:

	int m_iTime;					
	int m_iCost;					
	int m_iTechPrereq;		
	int m_iImprovement;	
	int m_iRoute;				
	int m_iEntityEvent;		
	int m_iMissionType;

	bool m_bKill;
	bool m_bFromAdjacentPlot;	// added by Trait Workshop

	int m_iReplacedBuild;
	int m_iUnitsFromBuild;
	bool m_bCivilizationUnique;
	std::vector<int> m_aiPrereqOrTraits;
	std::vector<int> m_aiDisableTraits;
	int m_iRiverEdge;
	int m_iRiverFeature;
	int m_iMaxPlotRiverEdges;

	// Arrays

	int* m_paiFeatureTech;
	int* m_paiFeatureTime;
	int* m_paiFeatureProduction;

	bool* m_pabFeatureRemove;

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvGoodyInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvGoodyInfo :
	public CvInfoBase
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	CvGoodyInfo();
	virtual ~CvGoodyInfo();

	int getGold() const;				// Exposed to Python
	int getGoldRand1() const;				// Exposed to Python
	int getGoldRand2() const;				// Exposed to Python
	int getMapOffset() const;				// Exposed to Python
	int getMapRange() const;				// Exposed to Python
	int getMapProb() const;				// Exposed to Python
	int getExperience() const;				// Exposed to Python
	int getHealing() const;				// Exposed to Python
	int getDamagePrereq() const;				// Exposed to Python
	int getBarbarianUnitProb() const;				// Exposed to Python
	int getMinBarbarians() const;				// Exposed to Python
	int getUnitClassType() const;				// Exposed to Python
	int getBarbarianUnitClass() const;				// Exposed to Python

	bool isTech() const;				// Exposed to Python
	bool isBad() const;				// Exposed to Python

	const TCHAR* getSound() const;				// Exposed to Python
	void setSound(const TCHAR* szVal);

	bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------

protected:

	int m_iGold;							
	int m_iGoldRand1;				
	int m_iGoldRand2;				
	int m_iMapOffset;					
	int m_iMapRange;				
	int m_iMapProb;					
	int m_iExperience;				
	int m_iHealing;						
	int m_iDamagePrereq;			
	int m_iBarbarianUnitProb;	
	int m_iMinBarbarians;			
	int m_iUnitClassType;			
	int m_iBarbarianUnitClass;	

	bool m_bTech;						
	bool m_bBad;						

	CvString m_szSound;

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvRouteInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvRouteInfo :
	public CvInfoBase
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	CvRouteInfo();
	virtual ~CvRouteInfo();

	int getAdvancedStartCost() const;				// Exposed to Python
	int getAdvancedStartCostIncrease() const;				// Exposed to Python

	int getValue() const;								// Exposed to Python
	int getMovementCost() const;				// Exposed to Python
	int getFlatMovementCost() const;		// Exposed to Python
	int getPrereqBonus() const;					// Exposed to Python

	// Arrays

	int getYieldChange(int i) const;				// Exposed to Python
	int getTechMovementChange(int i) const;				// Exposed to Python
	int getPrereqOrBonus(int i) const;				// Exposed to Python

	bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------
protected:

	int m_iAdvancedStartCost;
	int m_iAdvancedStartCostIncrease;

	int m_iValue;
	int m_iMovementCost;
	int m_iFlatMovementCost;	
	int m_iPrereqBonus;

	// Arrays

	int* m_piYieldChange;
	int* m_piTechMovementChange;
	int* m_piPrereqOrBonuses;

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvImprovementBonusInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvImprovementBonusInfo :
	public CvInfoBase
{

friend class CvImprovementInfo;
friend class CvXMLLoadUtility;

	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	CvImprovementBonusInfo();
	virtual ~CvImprovementBonusInfo();

	int getDiscoverRand() const;				// Exposed to Python

	bool isBonusMakesValid() const;				// Exposed to Python
	bool isBonusTrade() const;				// Exposed to Python

	int getYieldChange(int i) const;				// Exposed to Python
	
	// Serialize

	void read(FDataStreamBase* stream);
	void write(FDataStreamBase* stream);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------
protected:

	int m_iDiscoverRand;

	bool m_bBonusMakesValid;
	bool m_bBonusTrade;

	// Arrays

	int* m_piYieldChange;

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvImprovementInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvArtInfoImprovement;
class CvImprovementInfo :
	public CvInfoBase
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	CvImprovementInfo();
	virtual ~CvImprovementInfo();

	int getAdvancedStartCost() const;				// Exposed to Python
	int getAdvancedStartCostIncrease() const;				// Exposed to Python

	int getTilesPerGoody() const;				// Exposed to Python
	int getGoodyUniqueRange() const;				// Exposed to Python
	int getFeatureGrowthProbability() const;				// Exposed to Python
	int getUpgradeTime() const;				// Exposed to Python
	int getAirBombDefense() const;				// Exposed to Python
	int getDefenseModifier() const;				// Exposed to Python
	int getHappiness() const;				// Exposed to Python
	int getPillageGold() const;				// Exposed to Python
	int getImprovementPillage() const;				// Exposed to Python
	void setImprovementPillage(int i);
	int getImprovementUpgrade() const;				// Exposed to Python
	int getUniqueChance() const;					// Exposed to Python: iUniqueChance (added by Trait Workshop)
	int getNumPrereqOrTraits() const;				// Exposed to Python: PrereqOrTraits (added by Trait Workshop)
	int getPrereqOrTraits(int i) const;				// Exposed to Python
	const std::vector<int>& getPrereqOrTraitsVector() const;
	bool isImpassable() const;					// Exposed to Python: bImpassable (added by Trait Workshop)
	// AdjacentImprovementYieldChanges, AdjacentFeatureYieldChanges, iUniqueRange, iMaxPerCity, iMaxPerPlayer (added by Trait Workshop)
	int getAdjacentImprovementYieldChange(int iImprovement, int iYield) const;	// Exposed to Python
	const int* getAdjacentImprovementYieldChangeArray(int iImprovement) const;	// NULL when not set
	int getAdjacentFeatureYieldChange(int iFeature, int iYield) const;	// Exposed to Python
	const int* getAdjacentFeatureYieldChangeArray(int iFeature) const;	// NULL when not set
	bool isAdjacentYieldChanges() const;
	// AdjacentPlotYieldChanges (added by Trait Workshop): yields given to the adjacent plots of the terrain
	int getAdjacentPlotYieldChange(int iTerrain, int iYield) const;	// Exposed to Python
	const int* getAdjacentPlotYieldChangeArray(int iTerrain) const;	// NULL when not set
	bool isAdjacentPlotYieldChanges() const;
	int getUniqueRange() const;	// Exposed to Python
	int getMaxPerCity() const;	// Exposed to Python
	int getMaxPerPlayer() const;	// Exposed to Python
	// iRange, iHealRateChange, iRangeDefenseModifier (as FFH2), iPlotVisibilityChange (added by Trait Workshop)
	int getRange() const;	// Exposed to Python
	int getHealRateChange() const;	// Exposed to Python
	int getRangeDefenseModifier() const;	// Exposed to Python
	int getPlotVisibilityChange() const;	// Exposed to Python
	// iCulture, iCultureRange (added by Trait Workshop, names as C2C)
	int getCulture() const;	// Exposed to Python
	int getCultureRange() const;	// Exposed to Python
	// Transform (added by Trait Workshop): the improvement transforms after the citizens worked the plot for iTurns turns
	int getTransformTurns() const;	// Exposed to Python
	bool isTransformAbsorbBonus() const;	// Exposed to Python
	int getTransformImprovement() const;	// Exposed to Python: NewImprovementType (NO_IMPROVEMENT: it goes; itself: it stays)
	// Transform/PlotChanges, TerrainChanges, FeatureChanges: pairs of the type before and after (NO_FEATURE allowed for features)
	int getNumTransformPlotChanges() const;	// Exposed to Python
	int getTransformPlotChangeFrom(int i) const;	// Exposed to Python: PlotTypes
	int getTransformPlotChangeTo(int i) const;	// Exposed to Python
	int getNumTransformTerrainChanges() const;	// Exposed to Python
	int getTransformTerrainChangeFrom(int i) const;	// Exposed to Python
	int getTransformTerrainChangeTo(int i) const;	// Exposed to Python
	int getNumTransformFeatureChanges() const;	// Exposed to Python
	int getTransformFeatureChangeFrom(int i) const;	// Exposed to Python
	int getTransformFeatureChangeTo(int i) const;	// Exposed to Python
	bool isMakesPassable() const;					// Exposed to Python: bMakesPassable (added by Trait Workshop)
	bool isEnemyTerritory() const;					// Exposed to Python: bEnemyTerritory (added by Trait Workshop)
	bool isTunnel() const;					// Exposed to Python: bTunnel (added by Trait Workshop)
	bool isRequiresLake() const;			// Exposed to Python: bRequiresLake (added by Trait Workshop)
	int getPassageMoveCost() const;				// Exposed to Python: iPassageMoveCost (added by Trait Workshop)
	bool isClaimsPlot() const;				// Exposed to Python: bClaimsPlot (added by Trait Workshop)
	bool isOutpostOutsideCityRadius() const;	// Exposed to Python: Outpost/bOutsideCityRadius (added by Trait Workshop)
	int getOutpostMaxCityDistance() const;		// Exposed to Python: Outpost/iMaxCityDistance (added by Trait Workshop)
	int getOutpostForeignCityExclusionRange() const;	// Exposed to Python: Outpost/iForeignCityExclusionRange (added by Trait Workshop)
	int getOutpostCompensationGold() const;			// Exposed to Python: Outpost/iCompensationGold (added by Trait Workshop)
	bool isUpgradeUnworked() const;			// Exposed to Python: bUpgradeUnworked (added by Trait Workshop)
	int getReplacedImprovement() const;				// Exposed to Python: ReplacedImprovement (added by Trait Workshop)
	void setImprovementUpgrade(int i);

	bool isActsAsCity() const;				// Exposed to Python
	bool isHillsMakesValid() const;				// Exposed to Python
	bool isFreshWaterMakesValid() const;				// Exposed to Python
	bool isRiverSideMakesValid() const;				// Exposed to Python
	bool isNoFreshWater() const;				// Exposed to Python
	bool isRequiresFlatlands() const;				// Exposed to Python
	DllExport bool isRequiresRiverSide() const;				// Exposed to Python
	bool isRequiresIrrigation() const;				// Exposed to Python
	bool isCarriesIrrigation() const;				// Exposed to Python
	bool isRequiresFeature() const;				// Exposed to Python
	bool isWater() const;				// Exposed to Python
	DllExport bool isGoody() const;				// Exposed to Python
	bool isPermanent() const;				// Exposed to Python
	bool isOutsideBorders() const;				// Exposed to Python

	const TCHAR* getArtDefineTag() const;
	void setArtDefineTag(const TCHAR* szVal);

	int getWorldSoundscapeScriptId() const;

	// Arrays

	int getPrereqNatureYield(int i) const;				// Exposed to Python
	int* getPrereqNatureYieldArray();			
	int getYieldChange(int i) const;				// Exposed to Python
	int* getYieldChangeArray();			
	int getAdjacentPeakYieldChange(int i) const;			// Exposed to Python: per adjacent peak (added by Trait Workshop)
	int* getAdjacentPeakYieldChangeArray();
	int getRiverSideYieldChange(int i) const;				// Exposed to Python
	int* getRiverSideYieldChangeArray();			
	int getHillsYieldChange(int i) const;				// Exposed to Python
	int* getHillsYieldChangeArray();			
	int getIrrigatedYieldChange(int i) const;				// Exposed to Python
	int* getIrrigatedYieldChangeArray();				// For Moose - CvWidgetData XXX

	bool getTerrainMakesValid(int i) const;				// Exposed to Python
	bool getFeatureMakesValid(int i) const;				// Exposed to Python

	int getTechYieldChanges(int i, int j) const;				// Exposed to Python
	int* getTechYieldChangesArray(int i);
	int getRouteYieldChanges(int i, int j) const;				// Exposed to Python
	int* getRouteYieldChangesArray(int i);				// For Moose - CvWidgetData XXX

	int getImprovementBonusYield(int i, int j) const;				// Exposed to Python
	bool isImprovementBonusMakesValid(int i) const;				// Exposed to Python
	bool isImprovementBonusTrade(int i) const;				// Exposed to Python
	int getImprovementBonusDiscoverRand(int i) const;				// Exposed to Python
	
	// Other

	const TCHAR* getButton() const;
	DllExport const CvArtInfoImprovement* getArtInfo() const;

	void read(FDataStreamBase* stream);
	void write(FDataStreamBase* stream);

	bool read(CvXMLLoadUtility* pXML);
	bool readPass2(CvXMLLoadUtility* pXML);

	// The Python hooks and the Actions (added by Trait Workshop, CvInfoEvents.h)
	const CvInfoEvents& getEvents() const;
	void resolveActions(int iInfo);			// after all the infos are loaded
	const TCHAR* getPythonHookByTag(const char* szTag) const;	// Exposed to Python: the expression of PyOnBuilt etc.
	int getNumActions() const;					// Exposed to Python
	const TCHAR* getActionWhen(int i) const;			// Exposed to Python
	const TCHAR* getActionPython(int i) const;		// Exposed to Python
	const TCHAR* getActionPyCondition(int i) const;	// Exposed to Python

	// added by Trait Workshop: the tags of the mod (CvInfoBlocks.cpp)
	void initTraitWorkshop();
	void uninitTraitWorkshop();
	void readTraitWorkshop(CvXMLLoadUtility* pXML);
	int getAIWeight() const;	// added by Trait Workshop: iAIWeight (CvInfoTags.cpp)
	void readPass2TraitWorkshop(CvXMLLoadUtility* pXML);
	void readTraitWorkshop(FDataStreamBase* stream, uint uiClassFlag = SAVE_FLAG_TRAIT_WORKSHOP_BLOCK);
	void writeTraitWorkshop(FDataStreamBase* stream);




	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------

protected:

	int m_iAdvancedStartCost;
	int m_iAdvancedStartCostIncrease;

	int m_iTilesPerGoody;
	int m_iGoodyUniqueRange;
	int m_iFeatureGrowthProbability;
	int m_iUpgradeTime;
	int m_iAirBombDefense;
	int m_iDefenseModifier;
	int m_iHappiness;
	int m_iPillageGold;
	int m_iImprovementPillage;
	int m_iImprovementUpgrade;
	int m_iReplacedImprovement;
	bool m_bMakesPassable;
	bool m_bEnemyTerritory;	// added by Trait Workshop
	bool m_bTunnel;	// added by Trait Workshop
	bool m_bRequiresLake;	// added by Trait Workshop
	bool m_bClaimsPlot;	// added by Trait Workshop
	bool m_bOutpostOutsideCityRadius;	// added by Trait Workshop
	int m_iOutpostMaxCityDistance;	// added by Trait Workshop
	int m_iOutpostForeignCityExclusionRange;	// added by Trait Workshop
	int m_iOutpostCompensationGold;	// added by Trait Workshop
	bool m_bUpgradeUnworked;	// added by Trait Workshop
	int m_iPassageMoveCost;
	int m_iUniqueChance;
	std::vector<int> m_aiPrereqOrTraits;	// added by Trait Workshop
	bool m_bImpassable;
	std::vector< std::vector<int> > m_aaiAdjacentImprovementYieldChange;	// [improvement][yield], empty when not set (added by Trait Workshop)
	std::vector< std::vector<int> > m_aaiAdjacentFeatureYieldChange;	// [feature][yield], empty when not set (added by Trait Workshop)
	std::vector< std::vector<int> > m_aaiAdjacentPlotYieldChange;	// [terrain][yield], empty when not set (added by Trait Workshop)
	int m_iUniqueRange;	// added by Trait Workshop
	int m_iMaxPerCity;	// added by Trait Workshop
	int m_iMaxPerPlayer;	// added by Trait Workshop
	int m_iRange;	// added by Trait Workshop
	int m_iHealRateChange;	// added by Trait Workshop
	int m_iRangeDefenseModifier;	// added by Trait Workshop
	int m_iPlotVisibilityChange;	// added by Trait Workshop
	int m_iCulture;	// added by Trait Workshop
	int m_iCultureRange;	// added by Trait Workshop
	int m_iTransformTurns;	// added by Trait Workshop
	bool m_bTransformAbsorbBonus;	// added by Trait Workshop
	int m_iTransformImprovement;	// added by Trait Workshop
	std::vector< std::pair<int, int> > m_aTransformPlotChanges;	// added by Trait Workshop
	std::vector< std::pair<int, int> > m_aTransformTerrainChanges;	// added by Trait Workshop
	std::vector< std::pair<int, int> > m_aTransformFeatureChanges;	// added by Trait Workshop

	bool m_bActsAsCity;				
	bool m_bHillsMakesValid;				
	bool m_bFreshWaterMakesValid;	
	bool m_bRiverSideMakesValid;	
	bool m_bNoFreshWater;				
	bool m_bRequiresFlatlands;							
	bool m_bRequiresRiverSide;		
	bool m_bRequiresIrrigation;		
	bool m_bCarriesIrrigation;			
	bool m_bRequiresFeature;
	bool m_bWater;							
	bool m_bGoody;
	bool m_bPermanent;
	bool m_bOutsideBorders;

	CvString m_szArtDefineTag;


	int m_iWorldSoundscapeScriptId;

	// Arrays

	int* m_piPrereqNatureYield;
	int* m_piYieldChange;
	int* m_piRiverSideYieldChange;
	int* m_piAdjacentPeakYieldChange;
	int* m_piHillsYieldChange;
	int* m_piIrrigatedChange;

	bool* m_pbTerrainMakesValid;
	bool* m_pbFeatureMakesValid;

	int** m_ppiTechYieldChanges;
	int** m_ppiRouteYieldChanges;

	CvImprovementBonusInfo* m_paImprovementBonus;
	CvInfoEvents m_kEvents;	// added by Trait Workshop
	int m_iAIWeight;	// added by Trait Workshop

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvBonusClassInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvBonusClassInfo :
	public CvInfoBase
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	CvBonusClassInfo();
	virtual ~CvBonusClassInfo();

	int getUniqueRange() const;				// Exposed to Python

	bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------

protected:

	int m_iUniqueRange; 

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvBonusInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvArtInfoBonus;
class CvBonusInfo :
	public CvInfoBase
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	CvBonusInfo();
	virtual ~CvBonusInfo();

	int getBonusClassType() const;			// Exposed to Python
	int getChar() const;								// Exposed to Python
	void setChar(int i);								// Exposed to Python
	int getTechReveal() const;					// Exposed to Python
	int getNumPrereqOrTraits() const;			// Exposed to Python: PrereqOrTraits (added by Trait Workshop)
	int getPrereqOrTraits(int i) const;			// Exposed to Python
	const std::vector<int>& getPrereqOrTraitsVector() const;
	// Effects of FFH2 (added by Trait Workshop): bModifierPerBonus makes the effects of the bonus (also happiness and health)
	// count once per copy the city has. The city effects apply in each city with the bonus, the player effects
	// (heal, discovery) through the capital
	bool isModifierPerBonus() const;				// Exposed to Python
	int getGreatPeopleRateModifier() const;				// Exposed to Python
	int getMaintenanceModifier() const;				// Exposed to Python
	int getHealChange() const;				// Exposed to Python
	int getHealChangeEnemy() const;				// Exposed to Python
	int getDiscoverRandModifier() const;				// Exposed to Python
	int getYieldModifier(int i) const;			// Exposed to Python
	int* getYieldModifierArray() const;
	int getCommerceModifier(int i) const;			// Exposed to Python
	int* getCommerceModifierArray() const;
	int getFreePromotion() const;				// Exposed to Python
	// Wandering bonuses (added by Trait Workshop): every iWanderTurns turns the bonus moves to a random plot within
	// iWanderRange in the same area; the stop flags keep it in place, and a stopped bonus turns into WanderSettleBonus
	int getWanderTurns() const;				// Exposed to Python
	int getWanderRange() const;				// Exposed to Python
	int getWanderSettleBonus() const;				// Exposed to Python
	bool isWanderStopTerritory() const;				// Exposed to Python
	bool isWanderStopUnit() const;				// Exposed to Python
	bool isWanderStopImprovement() const;				// Exposed to Python
	int getTechCityTrade() const;				// Exposed to Python
	int getTechObsolete() const;				// Exposed to Python
	int getAITradeModifier() const;			// Exposed to Python
	int getAIObjective() const;			// Exposed to Python
	int getHealth() const;							// Exposed to Python
	int getHappiness() const;						// Exposed to Python
	int getMinAreaSize() const;					// Exposed to Python
	int getMinLatitude() const;					// Exposed to Python
	int getMaxLatitude() const;					// Exposed to Python
	int getPlacementOrder() const;			// Exposed to Python
	int getConstAppearance() const;			// Exposed to Python
	int getRandAppearance1() const;			// Exposed to Python
	int getRandAppearance2() const;			// Exposed to Python
	int getRandAppearance3() const;			// Exposed to Python
	int getRandAppearance4() const;			// Exposed to Python
	int getPercentPerPlayer() const;		// Exposed to Python
	int getTilesPer() const;						// Exposed to Python
	int getMinLandPercent() const;			// Exposed to Python
	int getUniqueRange() const;					// Exposed to Python
	int getGroupRange() const;					// Exposed to Python
	int getGroupRand() const;						// Exposed to Python

	bool isOneArea() const;							// Exposed to Python
	bool isHills() const;								// Exposed to Python
	bool isFlatlands() const;						// Exposed to Python
	bool isNoRiverSide() const;					// Exposed to Python
	bool isNormalize() const;						// Exposed to Python

	const TCHAR* getArtDefineTag() const;
	void setArtDefineTag(const TCHAR* szVal);

	// Arrays

	int getYieldChange(int i) const;				// Exposed to Python
	int* getYieldChangeArray();				// Exposed to Python
	int getImprovementChange(int i) const;

	bool isTerrain(int i) const;				// Exposed to Python
	bool isFeature(int i) const;				// Exposed to Python
	bool isFeatureTerrain(int i) const;				// Exposed to Python

	// Other

	const TCHAR* getButton() const; // Exposed to Python
	DllExport const CvArtInfoBonus* getArtInfo() const; // Exposed to Python

	void read(FDataStreamBase* stream);
	void write(FDataStreamBase* stream);

	bool read(CvXMLLoadUtility* pXML);

	// added by Trait Workshop: the tags of the mod (CvInfoBlocks.cpp)
	void initTraitWorkshop();
	void uninitTraitWorkshop();
	void readTraitWorkshop(CvXMLLoadUtility* pXML);
	void readTraitWorkshop(FDataStreamBase* stream, uint uiClassFlag = SAVE_FLAG_TRAIT_WORKSHOP_BLOCK);
	void writeTraitWorkshop(FDataStreamBase* stream);

	//---------------------------------------PUBLIC MEMBER VARIABLES---------------------------------

protected:

	int m_iBonusClassType;
	int m_iChar;
	int m_iTechReveal;
	std::vector<int> m_aiPrereqOrTraits;
	bool m_bModifierPerBonus;	// added by Trait Workshop
	int m_iGreatPeopleRateModifier;	// added by Trait Workshop
	int m_iMaintenanceModifier;	// added by Trait Workshop
	int m_iHealChange;	// added by Trait Workshop
	int m_iHealChangeEnemy;	// added by Trait Workshop
	int m_iDiscoverRandModifier;	// added by Trait Workshop
	int m_iFreePromotion;	// added by Trait Workshop
	int m_iWanderTurns;	// added by Trait Workshop
	int m_iWanderRange;	// added by Trait Workshop
	int m_iWanderSettleBonus;	// added by Trait Workshop
	bool m_bWanderStopTerritory;	// added by Trait Workshop
	bool m_bWanderStopUnit;	// added by Trait Workshop
	bool m_bWanderStopImprovement;	// added by Trait Workshop
	int* m_piYieldModifier;	// added by Trait Workshop
	int* m_piCommerceModifier;	// added by Trait Workshop
	int m_iTechCityTrade;
	int m_iTechObsolete;
	int m_iAITradeModifier;
	int m_iAIObjective;
	int m_iHealth;
	int m_iHappiness;
	int m_iMinAreaSize;
	int m_iMinLatitude;
	int m_iMaxLatitude;
	int m_iPlacementOrder;
	int m_iConstAppearance;
	int m_iRandAppearance1;
	int m_iRandAppearance2;
	int m_iRandAppearance3;
	int m_iRandAppearance4;
	int m_iPercentPerPlayer;
	int m_iTilesPer;
	int m_iMinLandPercent;
	int m_iUniqueRange;
	int m_iGroupRange;
	int m_iGroupRand;

	bool m_bOneArea;
	bool m_bHills;
	bool m_bFlatlands;
	bool m_bNoRiverSide;
	bool m_bNormalize;

	CvString m_szArtDefineTag;

	// Arrays

	int* m_piYieldChange;
	int* m_piImprovementChange;

	bool* m_pbTerrain;
	bool* m_pbFeature;
	bool* m_pbFeatureTerrain;

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvFeatureInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvArtInfoFeature;
class CvFeatureInfo :
	public CvInfoBase
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	CvFeatureInfo();
	virtual ~CvFeatureInfo();

	int getMovementCost() const;							// Exposed to Python
	int getSeeThroughChange() const;					// Exposed to Python
	int getHealthPercent() const;							// Exposed to Python
	int getAppearanceProbability() const;			// Exposed to Python
	int getDisappearanceProbability() const;	// Exposed to Python
	int getGrowthProbability() const;					// Exposed to Python
	int getDefenseModifier() const;						// Exposed to Python
	int getAdvancedStartRemoveCost() const;						// Exposed to Python
	int getTurnDamage() const;						// Exposed to Python
	
	bool isNoCoast() const;						// Exposed to Python
	bool isNoRiver() const;						// Exposed to Python
	bool isNoAdjacent() const;				// Exposed to Python
	bool isRequiresFlatlands() const;	// Exposed to Python
	bool isRequiresRiver() const;			// Exposed to Python
	bool isAddsFreshWater() const;		// Exposed to Python
	bool isImpassable() const;				// Exposed to Python
	bool isNoCity() const;						// Exposed to Python
	bool isNoImprovement() const;			// Exposed to Python
	bool isVisibleAlways() const;			// Exposed to Python
	bool isNukeImmune() const;			// Exposed to Python
	const TCHAR* getOnUnitChangeTo() const;

	const TCHAR* getArtDefineTag() const;			
	void setArtDefineTag(const TCHAR* szTag);			

	int getWorldSoundscapeScriptId() const;

	const TCHAR* getEffectType() const;
	int getEffectProbability() const;

	// Arrays

	int getYieldChange(int i) const;						// Exposed to Python
	int getRiverYieldChange(int i) const;				// Exposed to Python
	int getHillsYieldChange(int i) const;				// Exposed to Python
	int get3DAudioScriptFootstepIndex(int i) const;

	bool isTerrain(int i) const;								// Exposed to Python
	int getNumVarieties() const;

	// Other

	DllExport const CvArtInfoFeature* getArtInfo() const;
	const TCHAR* getButton() const;

	bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------
protected:

	int m_iMovementCost;
	int m_iSeeThroughChange;
	int m_iHealthPercent;
	int m_iAppearanceProbability;
	int m_iDisappearanceProbability;
	int m_iGrowthProbability;
	int m_iDefenseModifier;
	int m_iAdvancedStartRemoveCost;
	int m_iTurnDamage;
	
	bool m_bNoCoast;				
	bool m_bNoRiver;					
	bool m_bNoAdjacent;			
	bool m_bRequiresFlatlands;
	bool m_bRequiresRiver;
	bool m_bAddsFreshWater;	
	bool m_bImpassable;			
	bool m_bNoCity;					
	bool m_bNoImprovement;	
	bool m_bVisibleAlways;	
	bool m_bNukeImmune;	
	CvString m_szOnUnitChangeTo;

	int m_iWorldSoundscapeScriptId;

	CvString m_szEffectType;
	int m_iEffectProbability;

	// Arrays

	int* m_piYieldChange;
	int* m_piRiverYieldChange;
	int* m_piHillsYieldChange;
	int* m_pi3DAudioScriptFootstepIndex;

	bool* m_pbTerrain;

private:

	CvString m_szArtDefineTag;

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvCommerceInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvCommerceInfo :
	public CvInfoBase
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	CvCommerceInfo();
	virtual ~CvCommerceInfo();

	int getChar() const;				// Exposed to Python
	void setChar(int i);			
	int getInitialPercent() const;				// Exposed to Python
	int getInitialHappiness() const;				// Exposed to Python
	int getAIWeightPercent() const;				// Exposed to Python

	bool isFlexiblePercent() const;				// Exposed to Python

	bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------
protected:

	int m_iChar;												
	int m_iInitialPercent;								
	int m_iInitialHappiness;							
	int m_iAIWeightPercent;							

	bool m_bFlexiblePercent;							

};


//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvYieldInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvYieldInfo :
	public CvInfoBase
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	CvYieldInfo();
	virtual ~CvYieldInfo();

	int getChar() const;				// Exposed to Python
	void setChar(int i);			
	int getHillsChange() const;				// Exposed to Python
	int getPeakChange() const;				// Exposed to Python
	int getLakeChange() const;				// Exposed to Python
	int getCityChange() const;				// Exposed to Python
	int getPopulationChangeOffset() const;				// Exposed to Python
	int getPopulationChangeDivisor() const;				// Exposed to Python
	int getMinCity() const;				// Exposed to Python
	int getTradeModifier() const;				// Exposed to Python
	int getGoldenAgeYield() const;				// Exposed to Python
	int getGoldenAgeYieldThreshold() const;				// Exposed to Python
	int getAIWeightPercent() const;				// Exposed to Python
	int getColorType() const;				// Exposed to Python

	// Arrays

	const TCHAR* getSymbolPath(int i) const;			

	bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------
protected:

	int m_iChar;										
	int m_iHillsChange;							
	int m_iPeakChange;
	int m_iLakeChange;
	int m_iCityChange;							
	int m_iPopulationChangeOffset;		
	int m_iPopulationChangeDivisor;		
	int m_iMinCity;									
	int m_iTradeModifier;						
	int m_iGoldenAgeYield;					
	int m_iGoldenAgeYieldThreshold;		
	int m_iAIWeightPercent;
	int m_iColorType;

	CvString* m_paszSymbolPath;

};


//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvTerrainInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvArtInfoTerrain;
class CvTerrainInfo :
	public CvInfoBase
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	CvTerrainInfo();
	virtual ~CvTerrainInfo();

	int getMovementCost() const;				// Exposed to Python
	int getSeeFromLevel() const;				// Exposed to Python
	int getSeeThroughLevel() const;			// Exposed to Python
	int getBuildModifier() const;				// Exposed to Python
	int getDefenseModifier() const;			// Exposed to Python

	bool isWater() const;								// Exposed to Python
	bool isImpassable() const;					// Exposed to Python
	bool isFound() const;								// Exposed to Python
	bool isFoundCoast() const;					// Exposed to Python
	bool isFoundFreshWater() const;			// Exposed to Python

	DllExport const TCHAR* getArtDefineTag() const;			
	void setArtDefineTag(const TCHAR* szTag);			

	int getWorldSoundscapeScriptId() const;

	// Arrays

	int getYield(int i) const;				// Exposed to Python
	int getRiverYieldChange(int i) const;				// Exposed to Python
	int getHillsYieldChange(int i) const;				// Exposed to Python
	int get3DAudioScriptFootstepIndex(int i) const;

	// Other

	const CvArtInfoTerrain* getArtInfo() const;
	const TCHAR* getButton() const;

	bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------
protected:

	int m_iMovementCost;			
	int m_iSeeFromLevel;			
	int m_iSeeThroughLevel;		
	int m_iBuildModifier;				
	int m_iDefenseModifier;	

	bool m_bWater;					
	bool m_bImpassable;
	bool m_bFound;
	bool m_bFoundCoast;
	bool m_bFoundFreshWater;

	int m_iWorldSoundscapeScriptId;

	// Arrays

	int* m_piYields;
	int* m_piRiverYieldChange;
	int* m_piHillsYieldChange;
	int* m_pi3DAudioScriptFootstepIndex;

private:

	CvString m_szArtDefineTag;

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvInterfaceModeInfo (ADD to Python)
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvInterfaceModeInfo :
	public CvHotkeyInfo
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	DllExport CvInterfaceModeInfo();
	DllExport virtual ~CvInterfaceModeInfo();

	DllExport int getCursorIndex() const;
	DllExport int getMissionType() const;

	DllExport bool getVisible() const;
	DllExport bool getGotoPlot() const;
	DllExport bool getHighlightPlot() const;
	DllExport bool getSelectType() const;
	DllExport bool getSelectAll() const;

	bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------
protected:

	int m_iCursorIndex;
	int m_iMissionType;

	bool m_bVisible;
	bool m_bGotoPlot;
	bool m_bHighlightPlot;
	bool m_bSelectType;
	bool m_bSelectAll;
};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvAdvisorInfo (ADD to Python)
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvAdvisorInfo :
	public CvInfoBase
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	CvAdvisorInfo();
	virtual ~CvAdvisorInfo();

	const TCHAR* getTexture() const;				// Exposed to Python
	void setTexture(const TCHAR* szVal);			
	int getNumCodes() const;
	int getEnableCode(uint uiCode) const;
	int getDisableCode(uint uiCode) const;

	bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------
protected:
	CvString m_szTexture;
	std::vector< std::pair< int, int > > m_vctEnableDisableCodes;
};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvLeaderHeadInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvArtInfoLeaderhead;
// An item of DislikedCivics, DislikedReligions or BonusPreferences of a leader (added by Trait Workshop)
struct LeaderPreference
{
	int iType;			// the civic, religion or bonus
	int iAttitude;		// the attitude of the AI leader toward a player with it
	int iValuePercent;	// the value it has for the AI leader; 100: no change
};

// An entry of Agendas of a leader (added by Trait Workshop)
struct LeaderAgenda
{
	int iAttitudeChange;		// for each city
	int iMaxAttitudeChange;		// no further from 0 than this in all; 0: no limit
	CvString szAttitudeText;	// a text key for the line of the attitude, empty for the usual one
	CvString szPediaText;		// the same for the page of the leader
};

class CvLeaderHeadInfo :
	public CvInfoBase
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	CvLeaderHeadInfo();
	virtual ~CvLeaderHeadInfo();

	int getWonderConstructRand() const;				// Exposed to Python
	int getBaseAttitude() const;				// Exposed to Python
	int getBasePeaceWeight() const;				// Exposed to Python
	int getPeaceWeightRand() const;				// Exposed to Python
	int getWarmongerRespect() const;				// Exposed to Python
	int getEspionageWeight() const;				// Exposed to Python
	int getRefuseToTalkWarThreshold() const;				// Exposed to Python
	int getNoTechTradeThreshold() const;				// Exposed to Python
	int getTechTradeKnownPercent() const;				// Exposed to Python
	int getMaxGoldTradePercent() const;				// Exposed to Python
	int getMaxGoldPerTurnTradePercent() const;				// Exposed to Python
	int getMaxWarRand() const;				// Exposed to Python
	int getMaxWarNearbyPowerRatio() const;				// Exposed to Python
	int getMaxWarDistantPowerRatio() const;				// Exposed to Python
	int getMaxWarMinAdjacentLandPercent() const;				// Exposed to Python
	int getLimitedWarRand() const;				// Exposed to Python
	int getLimitedWarPowerRatio() const;				// Exposed to Python
	int getDogpileWarRand() const;				// Exposed to Python
	int getMakePeaceRand() const;				// Exposed to Python
	int getDeclareWarTradeRand() const;				// Exposed to Python
	int getDemandRebukedSneakProb() const;				// Exposed to Python
	int getDemandRebukedWarProb() const;				// Exposed to Python
	int getRazeCityProb() const;				// Exposed to Python
	int getBuildUnitProb() const;				// Exposed to Python
	int getBaseAttackOddsChange() const;				// Exposed to Python
	int getAttackOddsChangeRand() const;				// Exposed to Python
	int getWorseRankDifferenceAttitudeChange() const;				// Exposed to Python
	int getBetterRankDifferenceAttitudeChange() const;				// Exposed to Python
	int getCloseBordersAttitudeChange() const;				// Exposed to Python
	int getLostWarAttitudeChange() const;				// Exposed to Python
	int getAtWarAttitudeDivisor() const;				// Exposed to Python
	int getAtWarAttitudeChangeLimit() const;				// Exposed to Python
	int getAtPeaceAttitudeDivisor() const;				// Exposed to Python
	int getAtPeaceAttitudeChangeLimit() const;				// Exposed to Python
	int getSameReligionAttitudeChange() const;				// Exposed to Python
	int getSameReligionAttitudeDivisor() const;				// Exposed to Python
	int getSameReligionAttitudeChangeLimit() const;				// Exposed to Python
	int getDifferentReligionAttitudeChange() const;				// Exposed to Python
	int getDifferentReligionAttitudeDivisor() const;				// Exposed to Python
	int getDifferentReligionAttitudeChangeLimit() const;				// Exposed to Python
	int getBonusTradeAttitudeDivisor() const;				// Exposed to Python
	int getBonusTradeAttitudeChangeLimit() const;				// Exposed to Python
	int getOpenBordersAttitudeDivisor() const;				// Exposed to Python
	int getOpenBordersAttitudeChangeLimit() const;				// Exposed to Python
	int getDefensivePactAttitudeDivisor() const;				// Exposed to Python
	int getDefensivePactAttitudeChangeLimit() const;				// Exposed to Python
	int getShareWarAttitudeChange() const;				// Exposed to Python
	int getShareWarAttitudeDivisor() const;				// Exposed to Python
	int getShareWarAttitudeChangeLimit() const;				// Exposed to Python
	int getFavoriteCivicAttitudeChange() const;				// Exposed to Python
	int getFavoriteCivicAttitudeDivisor() const;				// Exposed to Python
	int getFavoriteCivicAttitudeChangeLimit() const;				// Exposed to Python
	int getDemandTributeAttitudeThreshold() const;				// Exposed to Python
	int getNoGiveHelpAttitudeThreshold() const;				// Exposed to Python
	int getTechRefuseAttitudeThreshold() const;				// Exposed to Python
	int getStrategicBonusRefuseAttitudeThreshold() const;				// Exposed to Python
	int getHappinessBonusRefuseAttitudeThreshold() const;				// Exposed to Python
	int getHealthBonusRefuseAttitudeThreshold() const;					// Exposed to Python
	int getMapRefuseAttitudeThreshold() const;									// Exposed to Python
	int getDeclareWarRefuseAttitudeThreshold() const;						// Exposed to Python
	int getDeclareWarThemRefuseAttitudeThreshold() const;				// Exposed to Python
	int getStopTradingRefuseAttitudeThreshold() const;					// Exposed to Python
	int getStopTradingThemRefuseAttitudeThreshold() const;			// Exposed to Python
	int getAdoptCivicRefuseAttitudeThreshold() const;						// Exposed to Python
	int getConvertReligionRefuseAttitudeThreshold() const;			// Exposed to Python
	int getOpenBordersRefuseAttitudeThreshold() const;					// Exposed to Python
	int getDefensivePactRefuseAttitudeThreshold() const;				// Exposed to Python
	int getPermanentAllianceRefuseAttitudeThreshold() const;		// Exposed to Python
	int getVassalRefuseAttitudeThreshold() const;				// Exposed to Python
	int getVassalPowerModifier() const;				// Exposed to Python
	int getFavoriteCivic() const;																// Exposed to Python
	int getFavoriteReligion() const;																// Exposed to Python
	int getFreedomAppreciation() const;																// Exposed to Python

	const TCHAR* getArtDefineTag() const;				// Exposed to Python
	void setArtDefineTag(const TCHAR* szVal);
	
	// Arrays

	bool hasTrait(int i) const;				// Exposed to Python

	int getFlavorValue(int i) const;				// Exposed to Python
	int getContactRand(int i) const;				// Exposed to Python
	int getContactDelay(int i) const;				// Exposed to Python
	int getMemoryDecayRand(int i) const;				// Exposed to Python
	int getMemoryAttitudePercent(int i) const;				// Exposed to Python
	int getNoWarAttitudeProb(int i) const;				// Exposed to Python
	int getUnitAIWeightModifier(int i) const;				// Exposed to Python
	int getImprovementWeightModifier(int i) const;				// Exposed to Python
	int getDiploPeaceIntroMusicScriptIds(int i) const;
	int getDiploPeaceMusicScriptIds(int i) const;
	int getDiploWarIntroMusicScriptIds(int i) const;
	int getDiploWarMusicScriptIds(int i) const;

	// Other

	DllExport const CvArtInfoLeaderhead* getArtInfo() const;
	const TCHAR* getLeaderHead() const;
	const TCHAR* getButton() const;

	// DislikedCivics, DislikedReligions and BonusPreferences (added by Trait Workshop): iList is a LeaderPreferenceTypes
	int getNumPreferences(int iList) const;				// Exposed to Python
	int getPreferenceType(int iList, int i) const;				// Exposed to Python
	int getPreferenceAttitude(int iList, int i) const;				// Exposed to Python
	int getPreferenceValuePercent(int iList, int iType) const;				// Exposed to Python: 100 if iType is not in the list
	const char* getStartLeader() const;		// added by Trait Workshop: StartLeader, a leader type or empty
	// Agendas (added by Trait Workshop): iAgenda is an AgendaTypes
	int getAgendaAttitudeChange(int iAgenda) const;				// Exposed to Python
	int getAgendaMaxAttitudeChange(int iAgenda) const;			// Exposed to Python
	const char* getAgendaAttitudeText(int iAgenda) const;		// Exposed to Python
	const char* getAgendaPediaText(int iAgenda) const;			// Exposed to Python
	static AgendaTypes getAgendaType(const char* szType);		// AGENDA_...; NO_AGENDA for another name
	int getLiberateAttitudeThreshold() const;					// Exposed to Python: an AttitudeTypes, NO_ATTITUDE without it

	void write(FDataStreamBase* stream);
	void read(FDataStreamBase* stream);
	bool read(CvXMLLoadUtility* pXML);

	// added by Trait Workshop: the tags of the mod (CvInfoBlocks.cpp)
	void initTraitWorkshop();
	void readTraitWorkshop(CvXMLLoadUtility* pXML);
	void readTraitWorkshop(FDataStreamBase* stream, uint uiClassFlag = SAVE_FLAG_TRAIT_WORKSHOP_BLOCK);
	void writeTraitWorkshop(FDataStreamBase* stream);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------
protected:

	int m_iWonderConstructRand;
	int m_iBaseAttitude;
	int m_iBasePeaceWeight;
	int m_iPeaceWeightRand;
	int m_iWarmongerRespect;
	int m_iEspionageWeight;
	int m_iRefuseToTalkWarThreshold;
	int m_iNoTechTradeThreshold;
	int m_iTechTradeKnownPercent;
	int m_iMaxGoldTradePercent;
	int m_iMaxGoldPerTurnTradePercent;
	int m_iMaxWarRand;
	int m_iMaxWarNearbyPowerRatio;
	int m_iMaxWarDistantPowerRatio;
	int m_iMaxWarMinAdjacentLandPercent;
	int m_iLimitedWarRand;
	int m_iLimitedWarPowerRatio;
	int m_iDogpileWarRand;
	int m_iMakePeaceRand;
	int m_iDeclareWarTradeRand;
	int m_iDemandRebukedSneakProb;
	int m_iDemandRebukedWarProb;
	int m_iRazeCityProb;
	int m_iBuildUnitProb;
	int m_iBaseAttackOddsChange;
	int m_iAttackOddsChangeRand;
	int m_iWorseRankDifferenceAttitudeChange;
	int m_iBetterRankDifferenceAttitudeChange;
	int m_iCloseBordersAttitudeChange;
	int m_iLostWarAttitudeChange;
	int m_iAtWarAttitudeDivisor;
	int m_iAtWarAttitudeChangeLimit;
	int m_iAtPeaceAttitudeDivisor;
	int m_iAtPeaceAttitudeChangeLimit;
	int m_iSameReligionAttitudeChange;
	int m_iSameReligionAttitudeDivisor;
	int m_iSameReligionAttitudeChangeLimit;
	int m_iDifferentReligionAttitudeChange;
	int m_iDifferentReligionAttitudeDivisor;
	int m_iDifferentReligionAttitudeChangeLimit;
	int m_iBonusTradeAttitudeDivisor;
	int m_iBonusTradeAttitudeChangeLimit;
	int m_iOpenBordersAttitudeDivisor;
	int m_iOpenBordersAttitudeChangeLimit;
	int m_iDefensivePactAttitudeDivisor;
	int m_iDefensivePactAttitudeChangeLimit;
	int m_iShareWarAttitudeChange;
	int m_iShareWarAttitudeDivisor;
	int m_iShareWarAttitudeChangeLimit;
	int m_iFavoriteCivicAttitudeChange;
	int m_iFavoriteCivicAttitudeDivisor;
	int m_iFavoriteCivicAttitudeChangeLimit;
	int m_iDemandTributeAttitudeThreshold;
	int m_iNoGiveHelpAttitudeThreshold;
	int m_iTechRefuseAttitudeThreshold;
	int m_iStrategicBonusRefuseAttitudeThreshold;
	int m_iHappinessBonusRefuseAttitudeThreshold;
	int m_iHealthBonusRefuseAttitudeThreshold;
	int m_iMapRefuseAttitudeThreshold;
	int m_iDeclareWarRefuseAttitudeThreshold;
	int m_iDeclareWarThemRefuseAttitudeThreshold;
	int m_iStopTradingRefuseAttitudeThreshold;
	int m_iStopTradingThemRefuseAttitudeThreshold;
	int m_iAdoptCivicRefuseAttitudeThreshold;
	int m_iConvertReligionRefuseAttitudeThreshold;
	int m_iOpenBordersRefuseAttitudeThreshold;
	int m_iDefensivePactRefuseAttitudeThreshold;
	int m_iPermanentAllianceRefuseAttitudeThreshold;
	int m_iVassalRefuseAttitudeThreshold;
	int m_iVassalPowerModifier;
	int m_iFreedomAppreciation;
	int m_iFavoriteCivic;
	int m_iFavoriteReligion;

	CvString m_szArtDefineTag;

	// Arrays

	bool* m_pbTraits;

	int* m_piFlavorValue;
	int* m_piContactRand;
	int* m_piContactDelay;
	int* m_piMemoryDecayRand;
	int* m_piMemoryAttitudePercent;
	int* m_piNoWarAttitudeProb;
	int* m_piUnitAIWeightModifier;
	int* m_piImprovementWeightModifier;
	int* m_piDiploPeaceIntroMusicScriptIds;
	int* m_piDiploPeaceMusicScriptIds;
	int* m_piDiploWarIntroMusicScriptIds;
	int* m_piDiploWarMusicScriptIds;

	std::vector<LeaderPreference> m_aPreferences[NUM_LEADER_PREFERENCE_TYPES];	// added by Trait Workshop
	CvString m_szStartLeader;	// added by Trait Workshop
	LeaderAgenda m_aAgendas[NUM_AGENDA_TYPES];	// added by Trait Workshop
	int m_iLiberateAttitudeThreshold;	// added by Trait Workshop

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvWorldInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvWorldInfo :
	public CvInfoBase
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	CvWorldInfo();
	virtual ~CvWorldInfo();

	DllExport int getDefaultPlayers() const;				// Exposed to Python
	int getUnitNameModifier() const;				// Exposed to Python
	int getTargetNumCities() const;				// Exposed to Python
	int getNumFreeBuildingBonuses() const;				// Exposed to Python
	int getBuildingClassPrereqModifier() const;				// Exposed to Python
	int getMaxConscriptModifier() const;				// Exposed to Python
	int getWarWearinessModifier() const;				// Exposed to Python
	int getGridWidth() const;				// Exposed to Python
	int getGridHeight() const;				// Exposed to Python
	int getTerrainGrainChange() const;				// Exposed to Python
	int getFeatureGrainChange() const;				// Exposed to Python
	int getResearchPercent() const;				// Exposed to Python
	int getTradeProfitPercent() const;				// Exposed to Python
	int getDistanceMaintenancePercent() const;				// Exposed to Python
	int getNumCitiesMaintenancePercent() const;				// Exposed to Python
	int getColonyMaintenancePercent() const;				// Exposed to Python
	int getCorporationMaintenancePercent() const;				// Exposed to Python
	int getNumCitiesAnarchyPercent() const;				// Exposed to Python
	int getAdvancedStartPointsMod() const;				// Exposed to Python

	bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------
protected:

	int m_iDefaultPlayers;
	int m_iUnitNameModifier;
	int m_iTargetNumCities;
	int m_iNumFreeBuildingBonuses;
	int m_iBuildingClassPrereqModifier;
	int m_iMaxConscriptModifier;
	int m_iWarWearinessModifier;
	int m_iGridWidth;
	int m_iGridHeight;
	int m_iTerrainGrainChange;
	int m_iFeatureGrainChange;
	int m_iResearchPercent;
	int m_iTradeProfitPercent;
	int m_iDistanceMaintenancePercent;
	int m_iNumCitiesMaintenancePercent;
	int m_iColonyMaintenancePercent;
	int m_iCorporationMaintenancePercent;
	int m_iNumCitiesAnarchyPercent;
	int m_iAdvancedStartPointsMod;

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//  class : CvClimateInfo
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvClimateInfo :	public CvInfoBase
{
public:

	CvClimateInfo();
	virtual ~CvClimateInfo();

	int getDesertPercentChange() const;							// Exposed to Python
	int getJungleLatitude() const;									// Exposed to Python
	int getHillRange() const;												// Exposed to Python
	int getPeakPercent() const;											// Exposed to Python

	float getSnowLatitudeChange() const;						// Exposed to Python
	float getTundraLatitudeChange() const;					// Exposed to Python
	float getGrassLatitudeChange() const;						// Exposed to Python
	float getDesertBottomLatitudeChange() const;		// Exposed to Python
	float getDesertTopLatitudeChange() const;				// Exposed to Python
	float getIceLatitude() const;										// Exposed to Python
	float getRandIceLatitude() const;								// Exposed to Python

	bool read(CvXMLLoadUtility* pXML);

protected:

	int m_iDesertPercentChange;
	int m_iJungleLatitude;
	int m_iHillRange;
	int m_iPeakPercent;

	float m_fSnowLatitudeChange;
	float m_fTundraLatitudeChange;
	float m_fGrassLatitudeChange;
	float m_fDesertBottomLatitudeChange;
	float m_fDesertTopLatitudeChange;
	float m_fIceLatitude;
	float m_fRandIceLatitude;

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//  class : CvSeaLevelInfo
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvSeaLevelInfo :	public CvInfoBase
{
public:

	CvSeaLevelInfo();
	virtual ~CvSeaLevelInfo();

	int getSeaLevelChange() const;		// Exposed to Python

	bool read(CvXMLLoadUtility* pXML);

protected:

	int m_iSeaLevelChange;

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvProcessInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvProcessInfo :
	public CvInfoBase
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	CvProcessInfo();
	virtual ~CvProcessInfo();

	int getTechPrereq() const;				// Exposed to Python
	const std::vector<int>& getPrereqOrTraitsVector() const;	// added by Trait Workshop
	int getProductionTransferPercent() const;		// Exposed to Python (added by Trait Workshop): ProductionTransfer (CvProductionTransfer.cpp)
	int getProductionTransferTechPercent(int iTech) const;	// Exposed to Python (added by Trait Workshop)
	bool isProductionTransfer() const;				// added by Trait Workshop
	bool isProductionTransferTradeNetwork() const;	// Exposed to Python (added by Trait Workshop)

	// Arrays

	int getProductionToCommerceModifier(int i) const;				// Exposed to Python

	bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------
protected:

	int m_iTechPrereq;
	std::vector<int> m_aiPrereqOrTraits;	// added by Trait Workshop
	int m_iProductionTransferPercent;		// added by Trait Workshop
	std::vector<int> m_aiProductionTransferTechPercent;	// added by Trait Workshop: TechPercents, [tech], empty when not set
	bool m_bProductionTransferTradeNetwork;	// added by Trait Workshop

	void initTraitWorkshop();							// added by Trait Workshop (CvInfoBlocks.cpp)
	void readTraitWorkshop(CvXMLLoadUtility* pXML);		// added by Trait Workshop (CvInfoBlocks.cpp)

	// Arrays

	int* m_paiProductionToCommerceModifier;

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvVoteInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvVoteInfo :	public CvInfoBase
{
public:
	CvVoteInfo();
	virtual ~CvVoteInfo();

	int getPopulationThreshold() const;	// Exposed to Python
	int getStateReligionVotePercent() const;	// Exposed to Python
	int getTradeRoutes() const;					// Exposed to Python
	int getMinVoters() const;					// Exposed to Python

	bool isSecretaryGeneral() const;		// Exposed to Python
	bool isVictory() const;							// Exposed to Python
	bool isFreeTrade() const;						// Exposed to Python
	bool isNoNukes() const;							// Exposed to Python
	bool isCityVoting() const;	// Exposed to Python
	bool isCivVoting() const;	// Exposed to Python
	bool isDefensivePact() const;	// Exposed to Python
	bool isOpenBorders() const;	// Exposed to Python
	bool isForcePeace() const;	// Exposed to Python
	bool isForceNoTrade() const;	// Exposed to Python
	bool isForceWar() const;	// Exposed to Python
	bool isAssignCity() const;	// Exposed to Python
	// Excommunication (added by Trait Workshop): a vote against a full member that the secretary general can excommunicate
	bool isExcommunicate() const;
	int getExcommunicationAnarchyTurns() const;
	int getExcommunicationUnhappiness() const;
	int getExcommunicationAttitudeChange() const;
	int getExcommunicationDecayTurns() const;
	bool isExcommunicationStopTrading() const;
	// Crusade (added by Trait Workshop): the voting members declare war on a heathen (CvPlayer::startCrusade)
	bool isCrusade() const;
	bool isCrusadeNoStateReligion() const;
	int getCrusadeTurns() const;
	bool isCrusadeNoPeace() const;
	int getCrusadePromotion() const;
	int getCrusadeAttitudeChange() const;
	int getCrusadeAttitudeThreshold() const;
	int getCrusadeDefyMemoryCount() const;
	bool isCrusadeSecretaryGeneralNoWar() const;
	int getCrusadeCooldownTurns() const;
	int getNumCrusaderTraits() const;
	int getCrusaderTraits(int i) const;
	int getNumCrusadeTargetTraits() const;
	int getCrusadeTargetTraits(int i) const;
	bool isCrusadeEndOnConversion() const;
	// Law (added by Trait Workshop, CvLaws.cpp): the vote stays in force for everybody until a vote repeals it
	bool isLaw() const;
	int getLawRepealThreshold() const;
	int getNumLawGameOptions() const;
	int getLawGameOption(int i) const;
	bool isLawFreeSeas() const;
	bool isLawNoNewWars() const;
	bool isLawNoNewVassals() const;
	bool isLawNoSpyMissions() const;
	bool isLawNoHiddenNationality() const;
	// PrereqOrTraits (added by Trait Workshop): the secretary general can choose the vote only if a player of its team has one
	int getNumPrereqOrTraits() const;
	int getPrereqOrTraits(int i) const;
	const std::vector<int>& getPrereqOrTraitsVector() const;

	// Arrays

	bool isForceCivic(int i) const;			// Exposed to Python
	bool isVoteSourceType(int i) const;			// Exposed to Python

	bool read(CvXMLLoadUtility* pXML);

	// added by Trait Workshop: the tags of the mod (CvInfoBlocks.cpp)
	void initTraitWorkshop();
	void readTraitWorkshop(CvXMLLoadUtility* pXML);

protected:

	int m_iPopulationThreshold;
	int m_iStateReligionVotePercent;
	int m_iTradeRoutes;
	int m_iMinVoters;

	bool m_bSecretaryGeneral;
	bool m_bVictory;
	bool m_bFreeTrade;
	bool m_bNoNukes;
	bool m_bCityVoting;
	bool m_bCivVoting;
	bool m_bDefensivePact;
	bool m_bOpenBorders;
	bool m_bForcePeace;
	bool m_bForceNoTrade;
	bool m_bForceWar;
	bool m_bAssignCity;
	bool m_bExcommunicate;	// added by Trait Workshop
	int m_iExcommunicationAnarchyTurns;	// added by Trait Workshop
	int m_iExcommunicationUnhappiness;	// added by Trait Workshop
	int m_iExcommunicationAttitudeChange;	// added by Trait Workshop
	int m_iExcommunicationDecayTurns;	// added by Trait Workshop
	bool m_bExcommunicationStopTrading;	// added by Trait Workshop
	bool m_bCrusade;	// added by Trait Workshop
	bool m_bCrusadeNoStateReligion;	// added by Trait Workshop
	int m_iCrusadeTurns;	// added by Trait Workshop
	bool m_bCrusadeNoPeace;	// added by Trait Workshop
	int m_iCrusadePromotion;	// added by Trait Workshop
	int m_iCrusadeAttitudeChange;	// added by Trait Workshop
	int m_iCrusadeAttitudeThreshold;	// added by Trait Workshop
	int m_iCrusadeDefyMemoryCount;	// added by Trait Workshop
	bool m_bCrusadeSecretaryGeneralNoWar;	// added by Trait Workshop
	int m_iCrusadeCooldownTurns;	// added by Trait Workshop
	std::vector<int> m_aiCrusaderTraits;	// added by Trait Workshop
	std::vector<int> m_aiCrusadeTargetTraits;	// added by Trait Workshop
	bool m_bCrusadeEndOnConversion;	// added by Trait Workshop
	bool m_bLaw;	// added by Trait Workshop
	int m_iLawRepealThreshold;	// added by Trait Workshop
	std::vector<int> m_aiLawGameOptions;	// added by Trait Workshop
	bool m_bLawFreeSeas;	// added by Trait Workshop
	bool m_bLawNoNewWars;	// added by Trait Workshop
	bool m_bLawNoNewVassals;	// added by Trait Workshop
	bool m_bLawNoSpyMissions;	// added by Trait Workshop
	bool m_bLawNoHiddenNationality;	// added by Trait Workshop
	std::vector<int> m_aiPrereqOrTraits;	// added by Trait Workshop

	// Arrays

	bool* m_pbForceCivic;
	bool* m_abVoteSourceTypes;

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvProjectInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvProjectInfo :
	public CvInfoBase
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	CvProjectInfo();
	virtual ~CvProjectInfo();

	int getVictoryPrereq() const;									// Exposed to Python
	int getTechPrereq() const;										// Exposed to Python
	int getAnyoneProjectPrereq() const;						// Exposed to Python
	void setAnyoneProjectPrereq(int i);
	int getMaxGlobalInstances() const;						// Exposed to Python
	int getMaxTeamInstances() const;							// Exposed to Python
	int getProductionCost() const;								// Exposed to Python
	int getNukeInterception() const;							// Exposed to Python
	int getTechShare() const;											// Exposed to Python
	int getEveryoneSpecialUnit() const;						// Exposed to Python
	int getEveryoneSpecialBuilding() const;				// Exposed to Python
	int getVictoryDelayPercent() const;				// Exposed to Python
	int getSuccessRate() const;				// Exposed to Python

	bool isSpaceship() const;											// Exposed to Python
	bool isAllowsNukes() const;											// Exposed to Python
	const char* getMovieArtDef() const;						// Exposed to Python

	const TCHAR* getCreateSound() const;					// Exposed to Python
	void setCreateSound(const TCHAR* szVal);

	// Arrays

	int getBonusProductionModifier(int i) const;	// Exposed to Python
	int getVictoryThreshold(int i) const;					// Exposed to Python
	int getVictoryMinThreshold(int i) const;					// Exposed to Python
	int getProjectsNeeded(int i) const;						// Exposed to Python

	// PrereqOrTechs and PrereqOrTraits (added by Trait Workshop)
	int getNumPrereqOrTechs() const;						// Exposed to Python
	int getPrereqOrTechs(int i) const;						// Exposed to Python
	int getNumPrereqOrTraits() const;						// Exposed to Python
	int getPrereqOrTraits(int i) const;						// Exposed to Python
	const std::vector<int>& getPrereqOrTraitsVector() const;

	int getRelocateDirection() const;						// Exposed to Python: RelocateDirection (added by Trait Workshop)
	bool isPrereqHolyCity() const;							// Exposed to Python: bPrereqHolyCity (added by Trait Workshop)
	int getStockPerEra() const;								// Exposed to Python: iStockPerEra (added by Trait Workshop)
	int getCostGrowthPercent() const;						// Exposed to Python: iCostGrowthPercent (added by Trait Workshop)
	// The Python hooks and the Actions (added by Trait Workshop, CvInfoEvents.h)
	const CvInfoEvents& getEvents() const;
	void resolveActions(int iInfo);			// after all the infos are loaded
	const TCHAR* getPythonHookByTag(const char* szTag) const;	// Exposed to Python: the expression of PyOnBuilt etc.
	int getNumActions() const;					// Exposed to Python
	const TCHAR* getActionWhen(int i) const;			// Exposed to Python
	const TCHAR* getActionPython(int i) const;		// Exposed to Python
	const TCHAR* getActionPyCondition(int i) const;	// Exposed to Python

	bool read(CvXMLLoadUtility* pXML);
	bool readPass2(CvXMLLoadUtility* pXML);

	// added by Trait Workshop: the tags of the mod (CvInfoBlocks.cpp)
	void initTraitWorkshop();
	void readTraitWorkshop(CvXMLLoadUtility* pXML);
	int getAIWeight() const;	// added by Trait Workshop: iAIWeight (CvInfoTags.cpp)

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------
protected:

	int m_iVictoryPrereq;
	int m_iTechPrereq;
	int m_iAnyoneProjectPrereq;
	int m_iMaxGlobalInstances;
	int m_iMaxTeamInstances;
	int m_iProductionCost;
	int m_iNukeInterception;
	int m_iTechShare;
	int m_iEveryoneSpecialUnit;
	int m_iEveryoneSpecialBuilding;
	int m_iVictoryDelayPercent;
	int m_iSuccessRate;

	bool m_bSpaceship;
	bool m_bAllowsNukes;

	CvString m_szCreateSound;
	CvString m_szMovieArtDef;

	// Arrays

	int* m_piBonusProductionModifier;
	int* m_piVictoryThreshold;
	int* m_piVictoryMinThreshold;
	int* m_piProjectsNeeded;

	std::vector<int> m_aiPrereqOrTechs;	// added by Trait Workshop
	std::vector<int> m_aiPrereqOrTraits;	// added by Trait Workshop
	int m_iRelocateDirection;	// added by Trait Workshop
	bool m_bPrereqHolyCity;	// added by Trait Workshop
	int m_iStockPerEra;	// added by Trait Workshop
	int m_iCostGrowthPercent;	// added by Trait Workshop
	CvInfoEvents m_kEvents;	// added by Trait Workshop
	int m_iAIWeight;	// added by Trait Workshop

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvReligionInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvReligionInfo : public CvHotkeyInfo
{
	//---------------------------------------PUBLIC INTERFACE----------------------------------------
public:

	CvReligionInfo();
	virtual ~CvReligionInfo();

	int getChar() const;								// Exposed to Python
	void setChar(int i);			
	int getHolyCityChar() const;				// Exposed to Python
	void setHolyCityChar(int i);			
	int getTechPrereq() const;					// Exposed to Python
	int getFreeUnitClass() const;				// Exposed to Python
	int getNumFreeUnits() const;				// Exposed to Python
	int getSpreadFactor() const;				// Exposed to Python
	int getMissionType() const;					// Exposed to Python
	void setMissionType(int iNewType);

	const TCHAR* getFontSymbolOf() const;			// added by Trait Workshop: the religion whose symbols this one uses (empty: its own)

	const TCHAR* getTechButton() const;				// Exposed to Python
	void setTechButton(const TCHAR* szVal);	
	const TCHAR* getGenericTechButton() const;				// Exposed to Python
	void setGenericTechButton(const TCHAR* szVal);	
	const TCHAR* getMovieFile() const;				// Exposed to Python
	void setMovieFile(const TCHAR* szVal);	
	const TCHAR* getMovieSound() const;				// Exposed to Python
	void setMovieSound(const TCHAR* szVal);	
	const TCHAR* getSound() const;						// Exposed to Python
	void setSound(const TCHAR* szVal);			

	const TCHAR* getButtonDisabled() const;		//	Exposed to Python

	void setAdjectiveKey(const TCHAR* szVal);
	const wchar* getAdjectiveKey() const;				// Exposed to Python
	std::wstring pyGetAdjectiveKey() { return getAdjectiveKey(); }				// Exposed to Python

	// Arrays

	int getGlobalReligionCommerce(int i) const;		// Exposed to Python
	int* getGlobalReligionCommerceArray() const;			
	int getHolyCityCommerce(int i) const;					// Exposed to Python
	int* getHolyCityCommerceArray() const;
	int getStateReligionCommerce(int i) const;		// Exposed to Python
	int* getStateReligionCommerceArray() const;

	// The Python hooks and the Actions (added by Trait Workshop, CvInfoEvents.h)
	const CvInfoEvents& getEvents() const;
	void resolveActions(int iInfo);			// after all the infos are loaded
	const TCHAR* getPythonHookByTag(const char* szTag) const;	// Exposed to Python: the expression of PyOnFounded etc.
	int getNumActions() const;					// Exposed to Python
	const TCHAR* getActionWhen(int i) const;			// Exposed to Python
	const TCHAR* getActionPython(int i) const;		// Exposed to Python
	const TCHAR* getActionPyCondition(int i) const;	// Exposed to Python

	bool read(CvXMLLoadUtility* pXML);
	void initTraitWorkshop();		// added by Trait Workshop: the tags of the mod (CvInfoBlocks.cpp)
	void readTraitWorkshop(CvXMLLoadUtility* pXML);		// added by Trait Workshop: the tags of the mod (CvInfoBlocks.cpp)
	int getAIWeight() const;	// added by Trait Workshop: iAIWeight (CvInfoTags.cpp)

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------
protected:

	int m_iChar;					
	int m_iHolyCityChar;	
	int m_iTechPrereq;
	int m_iFreeUnitClass;
	int m_iNumFreeUnits;
	int m_iSpreadFactor;
	int m_iMissionType;

	CvString m_szTechButton;
	CvString m_szGenericTechButton;
	CvString m_szMovieFile;
	CvString m_szMovieSound;
	CvString m_szSound;
	CvWString m_szAdjectiveKey;

	// Arrays

	int* m_paiGlobalReligionCommerce;		
	int* m_paiHolyCityCommerce;
	int* m_paiStateReligionCommerce;

	CvString m_szFontSymbolOf;	// added by Trait Workshop
	CvInfoEvents m_kEvents;	// added by Trait Workshop
	int m_iAIWeight;	// added by Trait Workshop
};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvCorporationInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvCorporationInfo : public CvHotkeyInfo
{
	//---------------------------------------PUBLIC INTERFACE----------------------------------------
public:

	CvCorporationInfo();
	virtual ~CvCorporationInfo();

	int getChar() const;								// Exposed to Python
	void setChar(int i);			
	int getHeadquarterChar() const;				// Exposed to Python
	void setHeadquarterChar(int i);			
	int getTechPrereq() const;					// Exposed to Python
	int getFreeUnitClass() const;				// Exposed to Python
	int getSpreadFactor() const;				// Exposed to Python
	int getSpreadCost() const;				// Exposed to Python
	int getMaintenance() const;				// Exposed to Python
	int getMissionType() const;					// Exposed to Python
	void setMissionType(int iNewType);

	int getBonusProduced() const;					// Exposed to Python

	const TCHAR* getFontSymbolOf() const;			// added by Trait Workshop: the corporation whose symbols this one uses (empty: its own)

	const TCHAR* getMovieFile() const;				// Exposed to Python
	void setMovieFile(const TCHAR* szVal);	
	const TCHAR* getMovieSound() const;				// Exposed to Python
	void setMovieSound(const TCHAR* szVal);	
	const TCHAR* getSound() const;						// Exposed to Python
	void setSound(const TCHAR* szVal);			

	// Arrays

	int getPrereqBonus(int i) const;					// Exposed to Python
	int getHeadquarterCommerce(int i) const;					// Exposed to Python
	int* getHeadquarterCommerceArray() const;
	int getCommerceProduced(int i) const;					// Exposed to Python
	int* getCommerceProducedArray() const;
	int getYieldProduced(int i) const;					// Exposed to Python
	int* getYieldProducedArray() const;

	// PrereqOrTraits (added by Trait Workshop): only the players with one of the traits found the corporation
	int getNumPrereqOrTraits() const;
	int getPrereqOrTraits(int i) const;
	const std::vector<int>& getPrereqOrTraitsVector() const;

	// The Python hooks and the Actions (added by Trait Workshop, CvInfoEvents.h)
	const CvInfoEvents& getEvents() const;
	void resolveActions(int iInfo);			// after all the infos are loaded
	const TCHAR* getPythonHookByTag(const char* szTag) const;	// Exposed to Python: the expression of PyOnFounded etc.
	int getNumActions() const;					// Exposed to Python
	const TCHAR* getActionWhen(int i) const;			// Exposed to Python
	const TCHAR* getActionPython(int i) const;		// Exposed to Python
	const TCHAR* getActionPyCondition(int i) const;	// Exposed to Python

	bool read(CvXMLLoadUtility* pXML);
	void initTraitWorkshop();		// added by Trait Workshop: the tags of the mod (CvInfoBlocks.cpp)
	void readTraitWorkshop(CvXMLLoadUtility* pXML);		// added by Trait Workshop: the tags of the mod (CvInfoBlocks.cpp)
	int getAIWeight() const;	// added by Trait Workshop: iAIWeight (CvInfoTags.cpp)

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------
protected:
	std::vector<int> m_aiPrereqOrTraits;	// added by Trait Workshop
	CvString m_szFontSymbolOf;	// added by Trait Workshop
	CvInfoEvents m_kEvents;	// added by Trait Workshop
	int m_iAIWeight;	// added by Trait Workshop

	int m_iChar;					
	int m_iHeadquarterChar;	
	int m_iTechPrereq;
	int m_iFreeUnitClass;
	int m_iSpreadFactor;
	int m_iSpreadCost;
	int m_iMaintenance;
	int m_iMissionType;
	int m_iBonusProduced;

	CvString m_szMovieFile;
	CvString m_szMovieSound;
	CvString m_szSound;

	// Arrays

	int* m_paiPrereqBonuses;
	int* m_paiHeadquarterCommerce;
	int* m_paiCommerceProduced;
	int* m_paiYieldProduced;

};

// ConditionalFreeTraits of traits (added by Trait Workshop): the player has iTrait while all the conditions hold
struct ConditionalFreeTrait
{
	int iTrait;
	bool bAtWar;				// at war with a team that is not a minor civilization or the barbarians
	bool bAtPeace;			// not at war (as bAtWar)
	bool bDefensiveWar;		// at war with a team that declared that war on the team of the player (as bAtWar, added by Trait Workshop)
	bool bOutmatched;		// at war, and the enemies together have more power than the team and its vassals (added by Trait Workshop)
	bool bInvaded;			// at war, with a land combat unit of an enemy in the territory of the team (added by Trait Workshop)
	int iStateReligion;		// NO_RELIGION: any
	bool bNoStateReligion;
	int iEraMin;			// NO_ERA: no limit (the current era of the player)
	int iEraMax;
	int iPrereqCivic;		// NO_CIVIC: any
	bool bFavoriteCivic;		// the leader of the player has adopted its FavoriteCivic
	int iMinUnitsKilled;		// 0: no limit. Enemy units the player has killed in the whole game
	int iMinCitiesConquered;	// 0: no limit. Cities the player has conquered in the whole game
	int iPrereqTech;			// NO_TECH: any. The team of the player has the tech (added by Trait Workshop)
	bool bGoldenAge;			// in a golden age (added by Trait Workshop)
	bool bNoGoldenAge;
	bool bAnarchy;			// in anarchy (added by Trait Workshop)
	bool bNoAnarchy;
	int iMinCities;			// 0: no limit. The number of cities of the player (added by Trait Workshop)
	int iMaxCities;			// 0: no limit
	int iPrereqBonus;			// NO_BONUS: any. The player has the bonus (the plot group of the capital) (added by Trait Workshop)
	int iPrereqBuildingClass;	// NO_BUILDINGCLASS: any. A city of the player has a building of the class (added by Trait Workshop)
	bool bVassal;				// the team of the player is a vassal (added by Trait Workshop)
	bool bHasVassal;			// the team of the player has a vassal
	int iMinScoreRank;		// 0: no limit. The score rank of the player is this or lower (1: the top) (added by Trait Workshop)
	CvString szPyCondition;	// empty: any. A Python expression of EntryPoints/CvHookInterface.py, true or false (added by Trait Workshop)
	std::vector<int> aiPrereqAndTraits;	// the player has all of them (added by Trait Workshop)
	std::vector<CvString> aszPrereqAndTraitTypes;	// as strings until resolveConditions()
	CvString szPyConditionText;	// the text key that describes PyCondition in the help (empty: a generic text)

	// The conditions are also those of If of the Actions (CvActions.cpp)
	ConditionalFreeTrait();		// no condition
	void readConditions(CvXMLLoadUtility* pXML, std::vector<CvString>& aszTypes);	// appends NUM_CONDITION_TYPES types as strings
	void resolveConditions(const std::vector<CvString>& aszTypes, int iFirst, const char* szWhere);	// the types from iFirst on. szWhere: for the message of a mistake
};

const int NUM_CONDITION_TYPES = 6;		// ConditionalFreeTrait::readConditions

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvTraitInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// An item of SpecialistGreatPeoplePoints of the traits (added by Trait Workshop): each specialist gives the city points for the great
// person of the unit class. BtS has these points in the specialist (GreatPeopleUnitClass), and none for the settled great people
struct SpecialistGreatPeoplePoint
{
	int iSpecialist;
	int iUnitClass;
	int iPoints;
};

// An item of CapitalBuildingEffects of the traits (added by Trait Workshop): what the capital gets for each building of the class in the
// other cities of the player
struct CapitalBuildingEffect
{
	int iBuildingClass;
	int iFreeSpecialist;
	int iHappiness;
	int iHealth;
	std::vector<int> aiYieldChanges;	// [yield], empty when not set
	std::vector<int> aiCommerceChanges;	// [commerce], empty when not set

	int getFreeSpecialist() const;
	int getHappiness() const;
	int getHealth() const;
	int getYieldChange(int iYield) const;
	int getCommerceChange(int iCommerce) const;
};

// An item of Hurrys of the traits (added by Trait Workshop): the player can hurry this way without the civic that allows it, for
// the items the flags name (no flag: units and buildings; several flags: any of them), with the cost modifier and the
// experience of a hurried unit
struct TraitHurry
{
	int iHurry;
	bool bUnitsOnly;
	bool bBuildingsOnly;
	bool bWondersOnly;			// world, team and national wonders
	bool bWorldWondersOnly;
	bool bNationalWondersOnly;
	int iCostModifier;			// % of the hurry cost
	bool bIgnoreCostModifier;	// no extra cost of the item (iHurryCostModifier above 0, as the wonders)
	int iExperience;			// a hurried unit; nothing for buildings

	bool isTarget(UnitTypes eUnit, BuildingTypes eBuilding) const;
};

// One set of StackPromotions of a trait (added by Trait Workshop)
struct StackPromotionSet
{
	std::vector<int> aiUnitClasses;		// a unit of one of these classes on the plot
	std::vector<int> aiPromotions;		// the promotions the other units get
	std::vector<int> aiUnitCombats;		// the units that get them; all units with a unit combat when empty
	bool bStackUnitsToo;				// the units of aiUnitClasses get them too while a unit that gets them is on the plot
	bool bStackHeldOnly;				// only the promotions that the unit of aiUnitClasses has itself, which keeps them

	StackPromotionSet() : bStackUnitsToo(false), bStackHeldOnly(false) {}
};

// CityCondition of a CityEffect or a CityFoundedUnit (added by Trait Workshop): a city meets it when it meets every condition that
// is set (nothing set: every city). Checked whenever an effect is counted (CvCity::isCityConditionMet), so a new capital or a
// captured city follows at once; CvCity::updateCityEffects counts the values the game keeps again. Shared by the infos that
// get CityEffects (traits for now)
struct CityCondition
{
	bool bCapital;			// the capital of its owner
	bool bCoastal;			// next to the sea: CvCity::isCoastal with MIN_WATER_SIZE_FOR_OCEAN (a small lake is not enough)
	bool bFreshWater;		// the city plot has fresh water (CvPlot::isFreshWater: a river, a lake or an oasis)
	bool bRiver;			// the city plot is next to a river (CvPlot::isRiver)
	bool bFormerCapital;	// the city was the capital of another player (CvCity::isFormerForeignCapital)
	bool bHills;			// the city plot is hills (CvPlot::isHills)
	bool bOverseas;			// in another region than the capital (CvPlot::isOverseas)
	bool bConquered;		// the owner conquered it from another player who founded it (CvCity::isConqueredForeignCity)
	bool bStateReligion;	// the city has the state religion of its owner
	int iMinPopulation;		// the population is this or more, 0 when not set
	int iMaxPopulation;		// the population is this or less, 0 when not set
	int iMinReligions;		// the city has this many religions or more, 0 when not set

	CityCondition() : bCapital(false), bCoastal(false), bFreshWater(false), bRiver(false), bFormerCapital(false), bHills(false), bOverseas(false), bConquered(false), bStateReligion(false), iMinPopulation(0), iMaxPopulation(0), iMinReligions(0) {}
	bool isEmpty() const;
	int getNumSet() const;
	void read(CvXMLLoadUtility* pXML);
};

// One Presence of the node Presences of a promotion (added by Trait Workshop, CvPresences.cpp): effects while the unit is on the plot
// of a city of this kind that meets kCityCondition
enum PresenceOwnerTypes
{
	NO_PRESENCE_OWNER = -1,

	PRESENCE_OWN,			// a city of the team of the unit
	PRESENCE_FOREIGN,		// a city of another team, not at war
	PRESENCE_ENEMY,			// a city of a team at war

	NUM_PRESENCE_OWNER_TYPES
};

struct CvPresence
{
	int iCityOwner;			// CityOwner: PresenceOwnerTypes
	CityCondition kCityCondition;
	int iMilitaryProductionModifier;	// % to the military units the city builds
	int iCombatPercent;		// strength % of the units of our team up to iRange plots away
	int iRange;
	int iCityAttackPercent;	// strength % of the units of our team that attack the city
	int iAttitudeTurns;		// every so many turns +1 to the attitude of the owner of the city, 0 for none
	int iMaxAttitude;		// up to this much, -1 for no limit
	int iAttitudeDecayTurns;	// when the unit is gone, every so many turns -1, 0 for never
	bool bRevealWarPlans;	// of the owner of the city
	bool bRevealHiddenAttitude;
	bool bAlwaysTalks;		// the owner of the city never refuses to talk

	CvPresence();
	bool read(CvXMLLoadUtility* pXML, const char* szPromotion);
	void stream(FDataStreamBase* pStream, bool bWrite);
	bool isActive(TeamTypes eTeam, const CvCity* pCity) const;
};

// One CityEffect of the node CityEffects of a trait (added by Trait Workshop): effects in each city of the player that meets
// kCondition. The arrays are empty when not set
struct CityEffect
{
	CityCondition kCondition;
	int iHappiness;									// iHappiness: happiness of the city, unhappiness when negative
	int iHealth;									// iHealth: health of the city, unhealthiness when negative
	int iFreeSpecialist;							// iFreeSpecialist: free specialists of the city, of any type
	int iTradeRoutes;								// iTradeRoutes: trade routes of the city
	bool bFreshWater;								// bFreshWater: the city plot has fresh water (CvPlot::isFreshWater)
	bool bAddsFreshWater;							// bAddsFreshWater: so have the plots around it, as around an oasis
	int iFreeCitizen;								// iFreeCitizen: citizens beyond the population (CvCity::getFreeCitizens), for the plots of FreeCitizenPlots
	bool bFreeCitizenUnimproved;					// FreeCitizenPlots/bUnimproved: the plots without an improvement
	std::vector<int> aiFreeCitizenImprovements;		// FreeCitizenPlots/Improvements: the plots with these improvements. Neither of the two: any plot
	std::vector<int> aiYieldChanges;				// YieldChanges: yield of the city [yield]
	std::vector<int> aiCommerceChanges;				// CommerceChanges: commerce of the city [commerce]
	std::vector<int> aiPopulationYieldPercents;		// PopulationYieldPercents: yield of the city in 1/100 for each population [yield]
	std::vector<int> aiPopulationCommercePercents;	// PopulationCommercePercents: commerce of the city in 1/100 for each population [commerce]
	std::vector<int> aiYieldModifiers;				// YieldModifiers: % of the yield rates of the city [yield]
	std::vector<int> aiCommerceModifiers;			// CommerceModifiers: % of the commerce rates of the city [commerce]
	std::vector< std::vector<int> > aaiTerrainYieldPercents;	// TerrainYieldPercents [terrain][yield]: yield of the city in 1/100 for each plot of the terrain in its city radius
	std::vector<int> aiBuildingProductionModifiers;	// BuildingProductionModifiers: % of the production [building class]
	int iNearbyCityRange;							// NearbyCityCommerce/iRange, 0 when not set
	std::vector<int> aiNearbyCityCommerce;			// NearbyCityCommerce/CommerceChanges: for each other city of the player within the range [commerce]
	std::vector<CvString> aszBuildingProductionTypes;	// BuildingProductionModifiers as strings until CvTraitInfo::readPass3()
	std::vector<int> aiBuildingProductionValues;
	std::vector<CvString> aszFreeCitizenImprovementTypes;	// FreeCitizenPlots/Improvements as strings until CvTraitInfo::readPass3()

	CityEffect() : iHappiness(0), iHealth(0), iFreeSpecialist(0), iTradeRoutes(0), bFreshWater(false), bAddsFreshWater(false), iFreeCitizen(0), bFreeCitizenUnimproved(false), iNearbyCityRange(0) {}
	int getHappiness() const;
	int getHealth() const;
	int getFreeSpecialist() const;
	int getTradeRoutes() const;
	int getFreshWater() const;						// 1 with bFreshWater, for CvPlayer::sumCityEffectValues
	int getAddsFreshWater() const;					// 1 with bAddsFreshWater
	int getFreeCitizen() const;
	int getYieldChange(int iYield) const;
	int getCommerceChange(int iCommerce) const;
	int getPopulationYieldPercent(int iYield) const;
	int getPopulationCommercePercent(int iCommerce) const;
	int getYieldModifier(int iYield) const;
	int getCommerceModifier(int iCommerce) const;
	int getTerrainYieldPercent(int iTerrain, int iYield) const;
	int getBuildingProductionModifier(int iBuildingClass) const;
	int getNearbyCityCommerce(int iCommerce) const;	// 0 without a range
	bool isNearbyCityCommerce() const;				// a range and a commerce
	bool isEmpty() const;
};

// The XML tag of a trait hook ("PyOnGameStart"); the table is TRAIT_PYHOOK_LIST in CvEnums.h (added by Trait Workshop)
const char* getTraitPythonHookTag(TraitPythonHookTypes eHook);
// The XML tag and the text key (NULL if none) of a trait ability; the table is TRAIT_ABILITY_LIST in CvEnums.h (added by Trait Workshop)
const char* getTraitAbilityTag(TraitAbilityTypes eAbility);
const char* getTraitAbilityTextKey(TraitAbilityTypes eAbility);
// The XML tag and the text key of a rule of the civics that a trait gives; the table is TRAIT_CIVIC_RULE_LIST in CvEnums.h (added by Trait Workshop)
const char* getTraitCivicRuleTag(TraitCivicRuleTypes eRule);
const char* getTraitCivicRuleTextKey(TraitCivicRuleTypes eRule);
// The constants of GlobalDefines.xml that a trait can change; the table is TRAIT_RULE_LIST in CvEnums.h (added by Trait Workshop,
// CvRuleChanges.cpp)
const char* getTraitRuleName(TraitRuleTypes eRule);
const char* getTraitRuleTextKey(TraitRuleTypes eRule);
TraitRuleTypes findTraitRule(const char* szName);
void cacheTraitRuleBases();
int getTraitRuleBase(TraitRuleTypes eRule);
int limitTraitRule(TraitRuleTypes eRule, int iValue);
int getActivePlayerRuleValue(TraitRuleTypes eRule);

class CvTraitInfo :
	public CvInfoBase
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	CvTraitInfo();
	virtual ~CvTraitInfo();

	int getHealth() const;				// Exposed to Python
	int getHappiness() const;				// Exposed to Python
	int getMaxAnarchy() const;				// Exposed to Python
	int getUpkeepModifier() const;				// Exposed to Python
	int getLevelExperienceModifier() const;				// Exposed to Python
	int getGreatPeopleRateModifier() const;				// Exposed to Python
	int getGreatGeneralRateModifier() const;				// Exposed to Python
	int getDomesticGreatGeneralRateModifier() const;				// Exposed to Python
	int getMaxGlobalBuildingProductionModifier() const;				// Exposed to Python
	int getMaxTeamBuildingProductionModifier() const;				// Exposed to Python
	int getMaxPlayerBuildingProductionModifier() const;				// Exposed to Python
	int getWorkerSpeedModifier() const;				// Exposed to Python
	// Player-wide modifiers that civics also have (applied once in CvPlayer::init)
	int getFreeExperience() const;				// Exposed to Python
	int getMilitaryProductionModifier() const;				// Exposed to Python
	int getImprovementUpgradeRateModifier() const;				// Exposed to Python
	int getDistanceMaintenanceModifier() const;				// Exposed to Python
	int getNumCitiesMaintenanceModifier() const;				// Exposed to Python
	int getWarWearinessModifier() const;				// Exposed to Python
	int getFreeSpecialist() const;				// Exposed to Python
	int getTradeRoutes() const;				// Exposed to Python
	int getExpInBorderModifier() const;				// Exposed to Python
	int getCityRadiusChange() const;				// Exposed to Python
	int getCityRadiusCultureLevel() const;			// Exposed to Python
	int getMaxCities() const;					// Exposed to Python
	int getMaxCitiesPercent() const;			// Exposed to Python
	int getMaxCitiesLimit(WorldSizeTypes eWorldSize) const;	// Exposed to Python
	bool isOneCityChallenge() const;	// Exposed to Python (added by Trait Workshop)
	int getSummonDuration() const;				// Exposed to Python
	// Civ5 abilities (added by Trait Workshop)
	int getGoldenAgeModifier() const;				// Exposed to Python
	int getGoldenAgeGreatPeopleRateModifier() const;	// Exposed to Python
	int getBonusYieldChange(int iBonus, int iYield) const;	// Exposed to Python
	int getCapitalBuildingProductionModifier() const;	// Exposed to Python
	int getPillageGoldModifier() const;				// Exposed to Python
	int getCityCaptureGoldModifier() const;			// Exposed to Python
	int getUnitCostModifier() const;				// Exposed to Python
	int getBuildingCostModifier() const;			// Exposed to Python
	bool isNoPillageInBorders() const;				// Exposed to Python
	int getMinCityRangeChange() const;			// Exposed to Python
	bool isFoundInForeignTerritory() const;		// Exposed to Python
	bool isNoGlobalWarmingInBorders() const;		// Exposed to Python
	int getReligionSpreadChange() const;			// Exposed to Python
	int getCorporationSpreadChange() const;		// Exposed to Python
	int getLandMovesChange() const;					// Exposed to Python (added by Trait Workshop)
	int getSeaMovesChange() const;					// Exposed to Python (added by Trait Workshop)
	int getGoldenAgeLandMovesChange() const;		// Exposed to Python
	int getGoldenAgeSeaMovesChange() const;		// Exposed to Python
	int getGoldenAgeUnitsChange() const;			// Exposed to Python (added by Trait Workshop)
	int getNumGoldenAgeUnitClasses() const;		// Exposed to Python (added by Trait Workshop)
	int getGoldenAgeUnitClass(int i) const;		// Exposed to Python (added by Trait Workshop)
	bool isGoldenAgeUnitClass(int iUnitClass) const;	// Exposed to Python (added by Trait Workshop)
	int getInflationModifier() const;				// Exposed to Python (added by Trait Workshop)
	bool isInlandCanals() const;					// Exposed to Python
	bool isBarbarianAlly() const;				// Exposed to Python
	bool isBarbarianVision() const;				// Exposed to Python (added by Trait Workshop)
	bool isBarbarianPermanentAlliance() const;	// Exposed to Python (added by Trait Workshop)
	bool isBarbarianNoAIBonus() const;			// Exposed to Python (added by Trait Workshop)
	bool isBarbarianNoCityFlip() const;			// Exposed to Python (added by Trait Workshop)
	bool isBarbarianHeal() const;				// Exposed to Python (added by Trait Workshop)
	bool isBarbarianHandOverCities() const;		// Exposed to Python (added by Trait Workshop)
	bool isBarbarianCityView() const;			// Exposed to Python (added by Trait Workshop)
	bool isBarbarianUnitsJoin() const;			// Exposed to Python (added by Trait Workshop)
	int getBarbarianGatherRange() const;		// Exposed to Python (added by Trait Workshop)
	bool isBarbarianShareMilitaryTech() const;	// Exposed to Python (added by Trait Workshop)
	bool isBarbarianTrade() const;				// Exposed to Python (added by Trait Workshop)
	bool isBarbarianUseBonuses() const;			// Exposed to Python (added by Trait Workshop)
	bool isBarbarianSpawnInSight() const;		// Exposed to Python (added by Trait Workshop)
	bool isPassableTerrainInBorders(int iTerrain) const;	// Exposed to Python (added by Trait Workshop)
	bool isPassableFeatureInBorders(int iFeature) const;	// Exposed to Python (added by Trait Workshop)
	int getFeatureHealChange(int iFeature) const;			// Exposed to Python (added by Trait Workshop)
	int getLakePlotYieldChangePerEra(int i) const;			// Exposed to Python (added by Trait Workshop)
	int* getLakePlotYieldChangePerEraArray() const;
	int getStartBiasCoastal() const;				// Exposed to Python: start bias (added by Trait Workshop)
	int getStartBiasRiver() const;					// Exposed to Python
	int getStartBiasLake() const;					// Exposed to Python
	const std::vector<StartBiasLatitude>& getStartBiasLatitudes() const;
	int getNumStartBiasLatitudes() const;			// Exposed to Python
	int getStartBiasLatitudeMin(int i) const;		// Exposed to Python
	int getStartBiasLatitudeMax(int i) const;		// Exposed to Python
	int getStartBiasLatitudePercent(int i) const;	// Exposed to Python
	int getStartBiasTerrain(int i) const;			// Exposed to Python
	int getStartBiasFeature(int i) const;			// Exposed to Python
	int getStartBiasBonus(int i) const;				// Exposed to Python
	bool isSeaStart() const;						// Exposed to Python: SeaStart (added by Trait Workshop)
	int getSeaStartUnitClass() const;				// Exposed to Python
	int getSeaStartMinLandDistance() const;			// Exposed to Python
	int getSeaStartMaxLandDistance() const;			// Exposed to Python
	bool isWrapX() const;							// MapWrap/bWrapX (added by Trait Workshop)
	bool isWrapY() const;							// MapWrap/bWrapY (added by Trait Workshop)
	bool isMeltIce() const;							// MapWrap/bMeltIce (added by Trait Workshop)
	bool isMeltIceX() const;						// bMeltIce with bWrapX
	bool isMeltIceY() const;						// bMeltIce with bWrapY
	bool isUnitsWrapX() const;						// MapWrap/bOwnerWrapX (added by Trait Workshop)
	bool isUnitsWrapY() const;						// MapWrap/bOwnerWrapY (added by Trait Workshop)
	bool isNoWrapX() const;							// MapWrap/bNoWrapX (added by Trait Workshop)
	bool isNoWrapY() const;							// MapWrap/bNoWrapY (added by Trait Workshop)
	bool isAnyMapWrap() const;						// any edge in MapWrap (added by Trait Workshop)
	int getNumCityFoundedUnits() const;			// Exposed to Python: CityFoundedUnits (added by Trait Workshop)
	int getCityFoundedUnitClass(int i) const;		// Exposed to Python
	int getCityFoundedUnitNum(int i) const;			// Exposed to Python
	const CityCondition& getCityFoundedUnitCondition(int i) const;
	int getCityFoundedTerrainRange() const;		// Exposed to Python: CityFoundedTerrains (added by Trait Workshop)
	int getDistantCityPlotHelp() const;			// Exposed to Python (added by Trait Workshop)
	int getNumCityFoundedTerrains() const;			// Exposed to Python
	int getCityFoundedTerrainFrom(int i) const;		// Exposed to Python
	int getCityFoundedTerrainTo(int i) const;		// Exposed to Python
	bool isAnyCityFoundedTerrain() const;
	int getCityFoundedTerrainChange(int iTerrain) const;	// the new terrain, NO_TERRAIN if it stays
	bool isFoundingVassal() const;					// Exposed to Python: FoundingVassal (added by Trait Workshop)
	int getFoundingVassalCivilization() const;		// Exposed to Python: NO_CIVILIZATION = chosen by the game
	int getFoundingVassalLeader() const;			// Exposed to Python: NO_LEADER = chosen by the game
	int getFoundingVassalHandicap() const;			// Exposed to Python: NO_HANDICAP = the difficulty of the game
	int getFoundingVassalRange() const;				// Exposed to Python
	bool isFoundingVassalTechCostMember() const;	// Exposed to Python: FoundingVassal/bTechCostMember
	bool isFoundingVassalState() const;			// Exposed to Python: FoundingVassal/bVassalState
	int getNumFoundingVassalCivilizations() const;	// Exposed to Python: FoundingVassal/CivilizationTypes, the candidates
	int getFoundingVassalCivilizations(int i) const;	// Exposed to Python
	const std::vector<int>& getFoundingVassalCivilizationsVector() const;	// added by Trait Workshop
	bool isFoundingOverlord() const;				// Exposed to Python: FoundingOverlord (added by Trait Workshop)
	int getFoundingOverlordCivilization() const;	// Exposed to Python: NO_CIVILIZATION = chosen by the game
	int getFoundingOverlordLeader() const;			// Exposed to Python: NO_LEADER = chosen by the game
	int getFoundingOverlordHandicap() const;		// Exposed to Python: NO_HANDICAP = the difficulty of the game
	int getNumFoundingOverlordCivilizations() const;	// Exposed to Python: FoundingOverlord/CivilizationTypes, the candidates
	int getFoundingOverlordCivilizations(int i) const;	// Exposed to Python
	const std::vector<int>& getFoundingOverlordCivilizationsVector() const;	// added by Trait Workshop
	int getFoundingOverlordMinAreaPlots() const;	// Exposed to Python: FoundingOverlord/iMinAreaPlots (added by Trait Workshop)
	int getIndependencePeaceGoldenAgePercent() const;		// Exposed to Python: FoundingOverlord/iPeaceGoldenAgePercent
	int getIndependenceCityGoldenAgePercent() const;		// Exposed to Python: FoundingOverlord/iCityGoldenAgePercent
	int getIndependenceEliminateGoldenAgePercent() const;	// Exposed to Python: FoundingOverlord/iEliminateGoldenAgePercent
	bool isPersonalUnion() const;					// Exposed to Python: PersonalUnion (added by Trait Workshop)
	int getPersonalUnionCivilization() const;		// Exposed to Python: NO_CIVILIZATION = chosen by the game
	int getPersonalUnionLeader() const;				// Exposed to Python: NO_LEADER = chosen by the game
	int getPersonalUnionRange() const;				// Exposed to Python
	int getPersonalUnionMinRange() const;			// Exposed to Python
	bool isPersonalUnionPlayBoth() const;			// Exposed to Python
	bool isPersonalUnionShareGold() const;			// Exposed to Python
	bool isPersonalUnionShareBonuses() const;		// Exposed to Python
	bool isSplitEmpire() const;						// Exposed to Python: SplitEmpire is there (added by Trait Workshop)
	bool isSplitSameArea() const;					// Exposed to Python: SplitEmpire/bSameArea
	bool isSplitColonyArea() const;					// Exposed to Python: SplitEmpire/bColonyArea
	int getSplitRange() const;						// Exposed to Python: SplitEmpire/iRange
	int getSplitMinCities() const;					// Exposed to Python: SplitEmpire/iMinCities, 0 when not set
	int getSplitMaxColonies() const;				// Exposed to Python: SplitEmpire/iMaxColonies, -1 for no limit
	const std::vector<int>& getSplitCivilizationsVector() const;	// SplitEmpire/CivilizationTypes, empty when not set
	int getNumSplitCivilizations() const;			// Exposed to Python
	int getSplitCivilization(int i) const;			// Exposed to Python
	bool isVassalLoyaltyAll() const;				// Exposed to Python: VassalLoyalty/bAllVassals (added by Trait Workshop)
	bool isVassalNoIndependence() const;			// Exposed to Python: VassalLoyalty/bNoIndependence
	int getVassalLoyaltyAttitude() const;			// Exposed to Python: VassalLoyalty/iAttitude
	bool isMultipleMasters() const;					// Exposed to Python: MultipleMasters is there (added by Trait Workshop)
	int getMaxMasters() const;						// Exposed to Python: MultipleMasters/iMaxMasters, -1 for no limit
	int getMastersTech() const;						// Exposed to Python: MultipleMasters/TechType, NO_TECH when not set
	int getMasterTradePercent() const;				// Exposed to Python: MultipleMasters/iTradeCommercePercent
	bool isNoMasterUnhappiness() const;				// Exposed to Python: MultipleMasters/bNoUnhappiness
	int getMasterHappiness() const;					// Exposed to Python: MultipleMasters/iHappiness
	int getMasterHealth() const;					// Exposed to Python: MultipleMasters/iHealth
	int getMaxBonusMasters() const;					// Exposed to Python: MultipleMasters/iMaxBonusMasters, -1 for no limit
	int getNumCapitalBuildingEffects() const;		// Exposed to Python: CapitalBuildingEffects (added by Trait Workshop)
	const CapitalBuildingEffect& getCapitalBuildingEffect(int i) const;
	int getCapitalBuildingEffectClass(int i) const;			// Exposed to Python
	int getCapitalBuildingEffectSpecialist(int i) const;	// Exposed to Python
	int getCapitalBuildingEffectHappiness(int i) const;		// Exposed to Python
	int getCapitalBuildingEffectHealth(int i) const;		// Exposed to Python
	int getCapitalBuildingEffectYield(int i, int iYield) const;		// Exposed to Python
	int getCapitalBuildingEffectCommerce(int i, int iCommerce) const;	// Exposed to Python
	bool isAnyCapitalBuildingEffect() const;
	bool isSubmissionBeforeWar() const;				// Exposed to Python: Submission/bBeforeWar (added by Trait Workshop)
	int getSubmissionPowerModifier() const;			// Exposed to Python: Submission/iPowerModifier
	bool isWonderReplica() const;					// Exposed to Python: WonderReplica is there (added by Trait Workshop)
	int getWonderReplicaCostModifier() const;		// Exposed to Python: WonderReplica/iCostModifier
	bool isWonderReplicaDefeatedOnly() const;		// Exposed to Python: WonderReplica/bDefeatedOnly
	int getGreatPeoplePoolPercent() const;			// Exposed to Python: iGreatPeopleToCapitalPercent (added by Trait Workshop)
	int getTechShare() const;						// Exposed to Python: TechShare/iTeams, 0 without the node (added by Trait Workshop)
	int getTechShareAttitude() const;				// Exposed to Python: TechShare/AttitudeThreshold, NO_ATTITUDE when not set
	int getTechShareMaxPerTurn() const;				// Exposed to Python: TechShare/iMaxPerTurn, 0 for no limit
	bool isTechShareTurn() const;					// TechShare with one of the two: at the start of a turn, not at once
	int getTributeDemandTurns() const;				// Exposed to Python: iTributeDemandTurns (added by Trait Workshop)
	int getNonAggressionTurns() const;				// Exposed to Python: iNonAggressionTurns (added by Trait Workshop)
	bool isProvokeWar() const;						// Exposed to Python: ProvokeWar is there (added by Trait Workshop)
	const TCHAR* getProvokeWarOptionText() const;	// Exposed to Python: ProvokeWar/OptionText (added by Trait Workshop)
	const TCHAR* getProvokeWarMessageText() const;	// Exposed to Python: ProvokeWar/MessageText (added by Trait Workshop)
	bool isHireWarIgnoreAttitude() const;			// Exposed to Python: HireWar/bIgnoreAttitude (added by Trait Workshop)
	int getHireWarPriceModifier() const;			// Exposed to Python: HireWar/iPriceModifier (added by Trait Workshop)
	int getHireWarMaxCities() const;				// Exposed to Python: HireWar/iMaxCities (added by Trait Workshop)
	const CityCondition& getHireWarCityCondition() const;	// HireWar/CityCondition (added by Trait Workshop)
	int getHireWarGarrison() const;					// Exposed to Python: HireWar/iGarrison (added by Trait Workshop)
	int getHireWarTurns() const;					// Exposed to Python: HireWar/iTurns (added by Trait Workshop)
	bool isHireWarTotal() const;					// Exposed to Python: HireWar/bTotalWar (added by Trait Workshop)
	int getMarriageTurns() const;					// Exposed to Python: Marriage/iTurns (added by Trait Workshop)
	int getMarriageAttitudeThreshold() const;		// Exposed to Python: Marriage/AttitudeThreshold (added by Trait Workshop)
	int getMarriageAttitudeChange() const;			// Exposed to Python: Marriage/iAttitudeChange (added by Trait Workshop)
	int getMarriageMinCities() const;				// Exposed to Python: Marriage/iMinCities (added by Trait Workshop)
	int getMarriageMaxCities() const;				// Exposed to Python: Marriage/iMaxCities (added by Trait Workshop)
	bool isMarriageExtinction() const;				// Exposed to Python: Marriage/bExtinction (added by Trait Workshop)
	int getMarriageGarrison() const;				// Exposed to Python: Marriage/iGarrison (added by Trait Workshop)
	int getPeaceTributeTurns() const;				// Exposed to Python: PeaceTribute/iTurns (added by Trait Workshop)
	int getPeaceTributePayments() const;			// Exposed to Python: PeaceTribute/iPayments (added by Trait Workshop)
	int getPeaceTributePopulation() const;			// Exposed to Python: PeaceTribute/iPopulation (added by Trait Workshop)
	int getPeaceTributeMinWarSuccess() const;		// Exposed to Python: PeaceTribute/iMinWarSuccess (added by Trait Workshop)
	bool isJustWar() const;							// Exposed to Python: JustWar with a cause (added by Trait Workshop)
	bool isJustWarDefense() const;					// Exposed to Python: JustWar/bDefense (added by Trait Workshop)
	bool isJustWarRecovery() const;					// Exposed to Python: JustWar/bRecovery (added by Trait Workshop)
	bool isJustWarPunishment() const;				// Exposed to Python: JustWar/bPunishment (added by Trait Workshop)
	bool isJustWarNoWarWeariness() const;			// Exposed to Python: JustWar/bNoWarWeariness (added by Trait Workshop)
	bool isJustWarNoAttitudePenalty() const;		// Exposed to Python: JustWar/bNoAttitudePenalty (added by Trait Workshop)
	int getGoldInterestPercent() const;				// Exposed to Python
	int getGoldInterestMax() const;					// Exposed to Python
	int getDebtTurns() const;						// Exposed to Python: iDebtTurns (added by Trait Workshop)
	int getPeaceAngerPerTurn() const;				// Exposed to Python
	int getPeaceAngerDecayPerTurn() const;			// Exposed to Python
	int getPeaceAngerMax() const;					// Exposed to Python
	int getCultureRangeChange() const;				// Exposed to Python
	int getCultureVictoryCities() const;			// Exposed to Python: CultureVictory/iNumCities (added by Trait Workshop)
	int getCultureVictoryPercent() const;			// Exposed to Python: CultureVictory/iCulturePercent (added by Trait Workshop)
	int getVictoryLandPercentChange() const;		// Exposed to Python (added by Trait Workshop)
	int getNumExtraCultureLevels() const;			// Exposed to Python: ExtraCultureLevels (added by Trait Workshop)
	int getExtraCultureLevelPercent(int i) const;	// Exposed to Python (added by Trait Workshop)
	int getNewCityCultureLevel() const;				// Exposed to Python
	int getNewCityPopulation() const;				// Exposed to Python
	bool isNewCityStateReligion() const;			// Exposed to Python
	int getOccupationTimeModifier() const;			// Exposed to Python
	// iConquestCulturePercent, iConquestBuildingSurviveModifier and bNoConquestPopulationLoss (added by Trait Workshop): conquered cities
	int getConquestCulturePercent() const;			// Exposed to Python
	int getConquestBuildingSurviveModifier() const;		// Exposed to Python
	bool isNoConquestPopulationLoss() const;			// Exposed to Python
	bool isNoAutoRaze() const;				// Exposed to Python (added by Trait Workshop)
	bool isConquestLearnUniqueUnits() const;		// Exposed to Python (added by Trait Workshop): see CvPlayer::learnConquestUniques
	bool isConquestLearnUniqueBuildings() const;	// Exposed to Python (added by Trait Workshop)
	bool isLearnFromVassals() const;	// Exposed to Python: Conquest/bLearnFromVassals (added by Trait Workshop)
	bool isStackUniques() const;	// Exposed to Python: Conquest/bStackUniques (added by Trait Workshop)
	// Conquest/Knowledge (added by Trait Workshop): see CvConquestKnowledge.cpp
	bool isConquestKnowledge() const;				// Exposed to Python: Conquest/Knowledge is there
	bool isConquestTech() const;					// Exposed to Python: bTech
	bool isConquestTechFromBarbarians() const;		// Exposed to Python: bTechFromBarbarians
	int getConquestResearchPerPopulation() const;	// Exposed to Python: iResearchPerPopulation
	int getConquestScaledResearchPerPopulation() const;
	int getConquestResearchBuildingCostPercent() const;	// Exposed to Python: iResearchBuildingCostPercent
	int getConquestResearchCulturePercent() const;	// Exposed to Python: iResearchCulturePercent
	// Batch of 2026-11-17 (added by Trait Workshop)
	int getStateReligionHappiness() const;			// Exposed to Python: as the civics
	int getStateReligionHealth() const;				// Exposed to Python
	int getStateReligionGreatPeopleRateModifier() const;	// Exposed to Python (added by Trait Workshop)
	int getStateReligionUnitProductionModifier() const;	// Exposed to Python (added by Trait Workshop)
	int getStateReligionBuildingProductionModifier() const;	// Exposed to Python (added by Trait Workshop)
	int getStateReligionFreeExperience() const;	// Exposed to Python (added by Trait Workshop)
	int getGreatPeopleClassRateModifier(int iUnitClass) const;	// Exposed to Python
	bool isAnyGreatPeopleClassRateModifier() const;
	int getEnemyMoveCostInBorders() const;			// Exposed to Python
	int getSpecialBuildingProductionModifier(int iSpecialBuilding) const;	// Exposed to Python
	int getKnownTechCostModifier() const;			// Exposed to Python
	int getKnownTechCostLimit() const;				// Exposed to Python
	int getKnownTechCostUnknownModifier() const;	// Exposed to Python (added by Trait Workshop)
	int getIgnoreTechPrereqEras() const;			// Exposed to Python (added by Trait Workshop)
	bool isIgnoreTechPrereq(int iTech) const;		// Exposed to Python: IgnoreTechPrereqs/Techs (added by Trait Workshop)
	const std::vector<int>& getIgnoreTechPrereqTechs() const;	// added by Trait Workshop
	int getRivalTechCostModifier(int iTech) const;	// Exposed to Python: RivalTechCosts, 0 = none (added by Trait Workshop)
	bool isAnyRivalTechCostModifier() const;	// added by Trait Workshop
	bool isConquestHeal() const;					// Exposed to Python
	bool isStackCityDefense() const;				// Exposed to Python
	bool isRevealWonderProduction() const;			// Exposed to Python
	bool isRevealWarPlans() const;					// Exposed to Python
	bool isRevealHiddenAttitude() const;			// Exposed to Python
	bool isLongCountCalendar() const;				// Exposed to Python
	bool isImprovementUpgradeUnworked() const;		// Exposed to Python
	bool isUnsettleGreatPeople() const;				// Exposed to Python
	bool isClaimLastReligion() const;				// Exposed to Python
	bool isUnsettleSpecialist(int iSpecialist) const;				// Exposed to Python (UnsettleSpecialists, added by Trait Workshop)
	const std::vector<int>& getUnsettleSpecialists() const;
	int getNumStackPromotionSets() const;				// Exposed to Python (StackPromotions, added by Trait Workshop)
	const StackPromotionSet& getStackPromotionSet(int i) const;
	int getStackPromotionSetNumUnitClasses(int i) const;				// Exposed to Python
	int getStackPromotionSetUnitClass(int i, int j) const;				// Exposed to Python
	bool isStackPromotionSetStackUnitsToo(int i) const;				// Exposed to Python
	int getStackPromotionSetNumPromotions(int i) const;				// Exposed to Python
	int getStackPromotionSetPromotion(int i, int j) const;				// Exposed to Python
	int getStackPromotionSetNumUnitCombats(int i) const;				// Exposed to Python
	int getStackPromotionSetUnitCombat(int i, int j) const;				// Exposed to Python
	bool isIgnoreEvents() const;					// Exposed to Python
	bool isAvoidBadEvents() const;					// Exposed to Python
	int getEventChanceChange() const;				// Exposed to Python
	bool isNoFirstEventDelay() const;				// Exposed to Python
	int getEventChancePercent() const;				// Exposed to Python
	const TCHAR* getIgnoreEventButton() const;		// Exposed to Python
	int getNumIgnoreEventMessages() const;			// Exposed to Python
	const TCHAR* getIgnoreEventMessage(int i) const;	// Exposed to Python
	bool isBuyCities() const;						// Exposed to Python
	int getDealCityValueModifier() const;			// Exposed to Python
	int getDealGoldLimitModifier() const;			// Exposed to Python
	int getDealGoldValueModifier() const;			// Exposed to Python
	bool isReexport() const;						// Exposed to Python: Deals/bReexport (added by Trait Workshop)
	bool isLendLease() const;						// Exposed to Python
	int getLendLeaseResearchPercent() const;		// Exposed to Python
	int getLendLeaseGoldPercent() const;			// Exposed to Python
	int getLendLeaseAttitudeChange() const;			// Exposed to Python
	int getLendLeaseAttitudeLimit() const;			// Exposed to Python
	bool isLendLeaseOpenBordersOnly() const;		// Exposed to Python
	bool isLendLeaseMilitaryOnly() const;			// Exposed to Python
	int getGreatPeopleHurryGold() const;			// Exposed to Python
	int getGreatPeopleHurryUnitClass() const;		// Exposed to Python
	bool isNoCultureFlip() const;					// Exposed to Python
	bool isNoRevoltAndNoCultureFlip() const;		// Exposed to Python
	bool isInstantCultureFlip() const;				// Exposed to Python
	int getCultureRevoltChance() const;				// Exposed to Python
	// Regions (added by Trait Workshop): see CvMap::calculateRegions
	int getNewWorldCityPopulation() const;			// Exposed to Python
	int getOverseasCityPopulation() const;			// Exposed to Python
	int getOverseasMaintenanceModifier() const;			// Exposed to Python
	int getDistantTradeRouteModifier() const;			// Exposed to Python
	int getEnemyAttritionInBorders() const;			// Exposed to Python (added by Trait Workshop)
	int getEnemyAttritionLimit() const;			// Exposed to Python (added by Trait Workshop)
	bool isBorderWall() const;					// Exposed to Python (added by Trait Workshop): Borders/Wall
	int getBorderWallGateEdges() const;			// Exposed to Python (added by Trait Workshop): Borders/Wall/iGateEdges
	bool isOccupation() const;					// Exposed to Python (added by Trait Workshop): Borders/Occupation is there
	int getOccupationKeepTurns() const;			// Exposed to Python (added by Trait Workshop): Borders/Occupation/iTurnsAfterPeace
	int getOccupationUnheldTurns() const;		// Exposed to Python (added by Trait Workshop): Borders/Occupation/iTurnsWithoutUnit
	bool isOccupationRetakeOnEnter() const;		// Exposed to Python (added by Trait Workshop): Borders/Occupation/bRetakeOnEnter
	bool isFollowBorders() const;				// added by Trait Workshop: Borders/ExtendAlong has a feature or a route
	bool isFollowedBorderFeature(int iFeature) const;	// added by Trait Workshop: Borders/ExtendAlong/Features
	bool isFollowedBorderRoute(int iRoute) const;		// added by Trait Workshop: Borders/ExtendAlong/Routes
	int getFollowBorderRange() const;			// added by Trait Workshop: Borders/ExtendAlong/iRange, 0 the culture range of the city
	bool isCommander() const;					// Exposed to Python (added by Trait Workshop): Commander has a unit class
	int getCommanderUnitClass() const;			// Exposed to Python: Commander/UnitClassType
	int getCommanderMaxExperiencePerCombat() const;	// Exposed to Python: Commander/iMaxExperiencePerCombat, -1 without a cap
	int getNumCommanderTactics() const;			// Exposed to Python: Commander/TacticTraits
	int getCommanderTactic(int i) const;		// Exposed to Python: a trait
	int getCombatLevelPercent() const;	// Exposed to Python (added by Trait Workshop): CombatLevel/iCombatPercent
	int getMaxCombatLevel() const;			// Exposed to Python: CombatLevel/iMaxLevel, -1 without a cap
	bool isCombatLevelGreatGenerals() const;	// Exposed to Python: CombatLevel/bGreatGenerals
	bool isCombatLevelNoGreatGeneralUnit() const;	// Exposed to Python: CombatLevel/bNoGreatGeneralUnit
	bool isCombatLevelAfterTactics() const;	// Exposed to Python: CombatLevel/bAfterTactics
	bool isSiege() const;						// Exposed to Python (added by Trait Workshop): Siege is there
	int getSiegeMaxGap() const;					// Exposed to Python: Siege/iMaxOpenPlots
	int getSiegeFoodPercent() const;			// Exposed to Python: Siege/iFoodPercent
	int getSiegeSurrenderTurns() const;			// Exposed to Python: Siege/iSurrenderTurns
	int getSiegeScaledSurrenderTurns() const;	// iSurrenderTurns by the game speed (CvSiege.cpp)
	int getSiegeGarrisonDamage() const;			// Exposed to Python: Siege/iGarrisonDamage
	int getSiegeGarrisonDamageLimit() const;	// Exposed to Python: Siege/iGarrisonDamageLimit
	int getAnarchyGoldenAgePercent() const;			// Exposed to Python (added by Trait Workshop)
	int getTechCostModifier() const;			// Exposed to Python (added by Trait Workshop)
	int getAttitudeChange() const;			// Exposed to Python (added by Trait Workshop)
	int getDenounceAttitudeChange() const;	// Exposed to Python (added by Trait Workshop)
	// Liberation (added by Trait Workshop): when the player liberates a city it took by conquest (CvPlayer::doLiberationTraits)
	int getLiberationGreatGenerals() const;	// Exposed to Python
	int getLiberationAttitudeChange() const;	// Exposed to Python
	int getExcommunicationAttitude() const;	// Exposed to Python (added by Trait Workshop): Excommunication/AttitudeThreshold
	bool isAlwaysSecretaryGeneral(int iVoteSource) const;	// Exposed to Python (added by Trait Workshop): VoteSources
	int getVoteSourceExtraVotesPercent(int iVoteSource) const;	// Exposed to Python (added by Trait Workshop)
	int getVoteSourceIntervalPercent(int iVoteSource) const;	// Exposed to Python (added by Trait Workshop)
	int getNationalWonderMaxChange(int iBuildingClass) const;	// Exposed to Python (added by Trait Workshop)
	int getRouteMovementModifierInBorders() const;	// Exposed to Python (added by Trait Workshop)
	int getHappinessPerReligion() const;		// Exposed to Python (added by Trait Workshop)
	int getCommercePerReligion(int i) const;	// Exposed to Python (added by Trait Workshop)
	int getCommercePercentPerReligion(int i) const;	// Exposed to Python (added by Trait Workshop)
	int getExperiencePerReligion() const;		// Exposed to Python (added by Trait Workshop)
	int getGreatPeopleRatePerReligion() const;	// Exposed to Python (added by Trait Workshop)
	bool isSpecialBuildingNotRequired(int i) const;	// Exposed to Python (added by Trait Workshop), as the civics
	bool isNoCorporationCompetition() const;		// Exposed to Python (added by Trait Workshop)
	bool isOtherReligionsToCapital() const;		// Exposed to Python (added by Trait Workshop)
	bool isNoForeignCultureAnger() const;		// Exposed to Python (added by Trait Workshop)
	bool isNoStateReligion() const;				// Exposed to Python: Religion/bNoStateReligion (added by Trait Workshop)
	bool isNaturalSpreadIntoOwnCities() const;	// Exposed to Python: Religion/NaturalSpread/bIntoOwnCities (added by Trait Workshop)
	bool isNaturalSpreadStateReligion() const;	// Exposed to Python: Religion/NaturalSpread/bStateReligion (added by Trait Workshop)
	int getNaturalSpreadMaxReligions() const;	// Exposed to Python: Religion/NaturalSpread/iMaxReligions (added by Trait Workshop)
	int getNaturalSpreadChancePercent() const;	// Exposed to Python: Religion/NaturalSpread/iChancePercent (added by Trait Workshop)
	// CityPlotBuildingProductionModifiers (added by Trait Workshop): production % of the buildings of the target (a building class,
	// a special building, the religious buildings or the world wonders) for each plot of the terrain and/or feature in the
	// city radius (our territory, not the city plot). NO_... for the parts not set
	int getNumCityPlotBuildingProductionModifiers() const;	// Exposed to Python
	int getCityPlotBuildingProductionTerrain(int i) const;	// Exposed to Python
	int getCityPlotBuildingProductionFeature(int i) const;	// Exposed to Python
	int getCityPlotBuildingProductionBuildingClass(int i) const;	// Exposed to Python
	int getCityPlotBuildingProductionSpecialBuilding(int i) const;	// Exposed to Python
	bool isCityPlotBuildingProductionReligious(int i) const;	// Exposed to Python
	bool isCityPlotBuildingProductionWorldWonders(int i) const;	// Exposed to Python
	int getCityPlotBuildingProductionModifier(int i) const;	// Exposed to Python
	int getWonderGreatPeopleTurns() const;		// Exposed to Python (added by Trait Workshop)
	int getWonderProductionCulturePercent() const;	// Exposed to Python (added by Trait Workshop)
	// FeatureConversions (added by Trait Workshop): in the territory of the player, each turn a plot of the feature becomes the
	// other feature with this chance (in 1/10000)
	int getNumFeatureConversions() const;			// Exposed to Python
	int getFeatureConversionFrom(int i) const;		// Exposed to Python
	int getFeatureConversionTo(int i) const;		// Exposed to Python
	int getFeatureConversionChance(int i) const;	// Exposed to Python
	int getWorldWonderCommerceChange(int i) const;	// Exposed to Python (added by Trait Workshop)
	int getGlobalWorldWonderCommerceChange(int i) const;	// Exposed to Python (added by Trait Workshop)
	int* getWorldWonderCommerceChangeArray() const;	// added by Trait Workshop
	int* getGlobalWorldWonderCommerceChangeArray() const;	// added by Trait Workshop
	int getEnemyWarWearinessModifier() const;	// Exposed to Python (added by Trait Workshop)
	bool isConquestStateReligion() const;		// Exposed to Python (added by Trait Workshop)
	bool isConquestReligionBuilding(int iSpecialBuilding) const;	// Exposed to Python (added by Trait Workshop)
	bool isNoTechCivic(int i) const;		// Exposed to Python (added by Trait Workshop)
	bool isNoAnarchyCivic(int i) const;		// Exposed to Python (added by Trait Workshop)
	int getCivicOptionExtraSlots(int iCivicOption) const;	// Exposed to Python (added by Trait Workshop): see CvPlayer::getNumCivicSlots
	int getNumExplorationRewards() const;	// Exposed to Python (added by Trait Workshop): see CvPlayer::doExplorationRewards
	int getExplorationRewardPlotType(int iIndex) const;	// Exposed to Python (added by Trait Workshop): ExplorePlotTypes
	int getExplorationRewardCommerceType(int iIndex) const;	// Exposed to Python (added by Trait Workshop)
	int getExplorationRewardPercent(int iIndex) const;	// Exposed to Python (added by Trait Workshop)
	int getExplorationRewardPercentFor(int iExplorePlot, int iCommerce) const;	// Exposed to Python (added by Trait Workshop): sum of the entries
	bool isOverseasByLandmass() const;	// Exposed to Python (added by Trait Workshop): bOverseasByLandmass
	int getMaxNationalWondersPerCity() const;	// Exposed to Python (added by Trait Workshop)
	int getMaxNationalWondersPerCityForOCC() const;	// Exposed to Python (added by Trait Workshop)
	bool isHumanCanBeVassal() const;	// Exposed to Python (added by Trait Workshop)
	bool isBasicTrait() const;	// Exposed to Python (added by Trait Workshop)
	bool isGainTraitOnCapitalCapture() const;	// Exposed to Python (added by Trait Workshop)
	bool isGainTraitsOnElimination() const;	// Exposed to Python (added by Trait Workshop)
	bool isRandomBasicTraits() const;	// Exposed to Python (added by Trait Workshop)
	int getRandomBasicTraitTurns() const;	// Exposed to Python (added by Trait Workshop)
	int getRandomBasicTraitCount() const;	// Exposed to Python (added by Trait Workshop)
	bool isGainTraitsOnFriendly() const;	// Exposed to Python (added by Trait Workshop)
	bool isGainTraitsOnFriendlyAll() const;	// Exposed to Python (added by Trait Workshop)
	// Batch of 2026-11-18 (added by Trait Workshop)
	int getMaxExperienceAfterUpgrade() const;	// Exposed to Python: 0 = not set (MAX_EXPERIENCE_AFTER_UPGRADE), -1 = keeps all
	bool isUpgradeKeepMoves() const;			// Exposed to Python (added by Trait Workshop)
	bool isUpgradeWithoutMoves() const;			// Exposed to Python (added by Trait Workshop)
	int getExpOutsideBordersChange() const;		// Exposed to Python
	int getWeLoveTheKingChance() const;			// Exposed to Python
	int getSpecialistSlotChange(int iSpecialist) const;	// Exposed to Python: -1 (negative) = no limit
	int getNumSpecialistGreatPeoplePoints() const;	// Exposed to Python: SpecialistGreatPeoplePoints (added by Trait Workshop)
	const SpecialistGreatPeoplePoint& getSpecialistGreatPeoplePoint(int i) const;
	int getSpecialistGreatPeopleSpecialist(int i) const;	// Exposed to Python
	int getSpecialistGreatPeopleUnitClass(int i) const;	// Exposed to Python
	int getSpecialistGreatPeoplePoints(int i) const;	// Exposed to Python
	int getImprovementSpecialistThreshold(int iImprovement) const;	// Exposed to Python: ImprovementSpecialistThresholds, 0 = none (added by Trait Workshop)
	bool isAnyImprovementSpecialistThreshold() const;	// added by Trait Workshop
	int getImprovedBonusYieldChange(int iBonus, int iYield) const;	// Exposed to Python
	int getHappyYieldPercent(int i) const;		// Exposed to Python
	int* getHappyYieldPercentArray() const;
	int getHappyCommercePercent(int i) const;	// Exposed to Python
	int* getHappyCommercePercentArray() const;
	int getHealthyYieldPercent(int i) const;	// Exposed to Python
	int* getHealthyYieldPercentArray() const;
	int getHealthyCommercePercent(int i) const;	// Exposed to Python
	int* getHealthyCommercePercentArray() const;
	// Batch of 2026-11-19 (added by Trait Workshop)
	bool isRevealBonus(int iBonus) const;		// Exposed to Python
	bool isLockedImprovement(int iImprovement) const;	// Exposed to Python: LockedImprovements (added by Trait Workshop)
	bool isNoTechProcess(int iProcess) const;	// Exposed to Python
	bool isNoConscriptExperiencePenalty() const;	// Exposed to Python
	bool isFreeTech(int iTech) const;			// Exposed to Python
	void readPass4();	// added by Trait Workshop: the types loaded after readPass3() (processes)
	// Batch of 2026-11-19, the counterparts of the tags that existed for only one of happiness/health or yield/commerce
	int getYieldChange(int i) const;			// Exposed to Python
	int* getYieldChangeArray() const;
	int getHealthPerReligion() const;			// Exposed to Python
	int getYieldPerReligion(int i) const;		// Exposed to Python
	int getYieldPercentPerReligion(int i) const;	// Exposed to Python: Religion/YieldPercents
	bool isAnyYieldPercentPerReligion() const;
	int getFeatureHappinessChange(int iFeature) const;	// Exposed to Python
	int getWorldWonderYieldChange(int i) const;	// Exposed to Python
	int getGlobalWorldWonderYieldChange(int i) const;	// Exposed to Python
	int getSpecialistExtraYield(int i) const;	// Exposed to Python
	int* getSpecialistExtraYieldArray() const;
	int getNonStateReligionHappiness() const;	// Exposed to Python
	int getBuildingHappinessChange(int iBuildingClass) const;	// Exposed to Python
	int getBuildingHealthChange(int iBuildingClass) const;		// Exposed to Python
	int getBuildingEraCommerceChange(int iBuildingClass, int iCommerce) const;	// Exposed to Python (added by Trait Workshop)
	int* getBuildingEraCommerceChangeArray(int iBuildingClass) const;
	int getBuildingEraYieldChange(int iBuildingClass, int iYield) const;	// Exposed to Python (added by Trait Workshop)
	int* getBuildingEraYieldChangeArray(int iBuildingClass) const;
	bool isAnyBuildingEraYieldChange() const;
	int getBonusHappinessChange(int iBonus) const;	// Exposed to Python
	int getBonusHealthChange(int iBonus) const;		// Exposed to Python
	bool isAnyBonusHappinessOrHealthChange() const;
	int getBonusStackLimit() const;	// Exposed to Python (added by Trait Workshop)
	// BonusCountYields and RelocateWaterRanges (added by Trait Workshop)
	int getBonusCountYield(int iBonus, int iYield) const;	// Exposed to Python: 1/100 per copy of the bonus
	bool isAnyBonusCountYield() const;
	int getRelocateWaterPlots(int iTech) const;				// Exposed to Python
	bool isTerrainTrade(int iTerrain) const;	// Exposed to Python (added by Trait Workshop)
	int getNumTimeZones() const;	// Exposed to Python (added by Trait Workshop): TimeZones/iNumZones, 0 without the tag
	int getSeaZoneLand() const;	// Exposed to Python (added by Trait Workshop): TimeZones/iMinLandPlots
	int getTimeZoneYieldModifier(int iYield) const;	// Exposed to Python (added by Trait Workshop)
	int getTimeZoneCommerceModifier(int iCommerce) const;	// Exposed to Python (added by Trait Workshop)
	// SeaCities (added by Trait Workshop): all exposed to Python
	bool isFoundInOcean() const;		// bFoundInOcean
	int getIslandTerrain() const;		// IslandTerrain, NO_TERRAIN for LAND_TERRAIN
	bool isIslandHills() const;		// bIslandHills
	bool isNoInlandCities() const;		// bNoInlandCities
	int getNumCityEffects() const;	// Exposed to Python (added by Trait Workshop): CityEffects
	const CityEffect& getCityEffect(int i) const;	// added by Trait Workshop
	bool isAnyCityEffect() const;	// added by Trait Workshop: CityEffects is not empty
	bool isAnyCityTerrainYieldPercent() const;	// added by Trait Workshop: a CityEffect has TerrainYieldPercents
	bool isAnyNearbyCityCommerce() const;	// added by Trait Workshop: a CityEffect has NearbyCityCommerce
	bool isAnyCityTradeRoutes() const;	// added by Trait Workshop: a CityEffect has iTradeRoutes
	int getNumHurrys() const;	// Exposed to Python (added by Trait Workshop)
	const TraitHurry& getHurry(int i) const;
	int getHurryType(int i) const;	// Exposed to Python (added by Trait Workshop)
	int getHurryCostModifier(int i) const;	// Exposed to Python (added by Trait Workshop)
	int getHurryExperience(int i) const;	// Exposed to Python (added by Trait Workshop)
	int getFreeBonus(int iBonus) const;	// Exposed to Python (added by Trait Workshop)
	bool isAnyFreeBonus() const;
	int getBonusProductionModifier(int iBonus) const;	// Exposed to Python (added by Trait Workshop)
	int getBonusWonderProductionModifier(int iBonus) const;	// Exposed to Python (added by Trait Workshop)
	int getCommerceHappiness(int i) const;	// Exposed to Python (added by Trait Workshop)
	int getCommerceHealth(int i) const;	// Exposed to Python (added by Trait Workshop)
	int getBaseFreeUnits() const;	// Exposed to Python (added by Trait Workshop)
	int getBaseFreeMilitaryUnits() const;	// Exposed to Python (added by Trait Workshop)
	int getFreeUnitsPopulationPercent() const;	// Exposed to Python (added by Trait Workshop)
	int getFreeMilitaryUnitsPopulationPercent() const;	// Exposed to Python (added by Trait Workshop)
	int getGoldPerUnit() const;	// Exposed to Python (added by Trait Workshop)
	int getGoldPerMilitaryUnit() const;	// Exposed to Python (added by Trait Workshop)
	int getNonMilitaryProductionModifier() const;	// Exposed to Python (added by Trait Workshop)
	int getUnitUpkeepModifier() const;	// Exposed to Python (added by Trait Workshop)
	int getUnitSupplyModifier() const;	// Exposed to Python (added by Trait Workshop)
	int getCorporationMaintenanceModifier() const;	// Exposed to Python (added by Trait Workshop)
	int getMaintenanceModifier() const;	// Exposed to Python (added by Trait Workshop)
	int getMaxConscript() const;	// Exposed to Python (added by Trait Workshop)
	int getConscriptPopulationModifier() const;	// Exposed to Python (added by Trait Workshop)
	int getConscriptMinCityPopulationChange() const;	// Exposed to Python (added by Trait Workshop)
	int getConscriptMinCulturePercentChange() const;	// Exposed to Python (added by Trait Workshop)
	int getConscriptPopAngerChange() const;	// Exposed to Python (added by Trait Workshop)
	int getConscriptAngerLengthPercent() const;	// Exposed to Python (added by Trait Workshop)
	bool isMilitaryFoodProduction() const;	// Exposed to Python (added by Trait Workshop)
	// FoodProduction (added by Trait Workshop): what the cities build with the surplus food, too
	const FoodProductionItems& getFoodProductionItems() const;
	bool isFoodProductionUnits() const;	// Exposed to Python
	bool isFoodProductionBuildings() const;	// Exposed to Python
	bool isFoodProductionWorldWonders() const;	// Exposed to Python
	bool isFoodProductionNationalWonders() const;	// Exposed to Python
	bool isFoodProductionProjects() const;	// Exposed to Python
	int getHealRateChange() const;	// Exposed to Python (added by Trait Workshop)
	int getDomainFreeExperience(int iDomain) const;	// Exposed to Python (added by Trait Workshop)
	int getDomainProductionModifier(int iDomain) const;	// Exposed to Python (added by Trait Workshop)
	int getLargestCityHappiness() const;	// Exposed to Python (added by Trait Workshop)
	int getHappyPerMilitaryUnit() const;	// Exposed to Python (added by Trait Workshop)
	int getFoodKept() const;	// Exposed to Python (added by Trait Workshop)
	int getFoodSharingPercent() const;	// Exposed to Python: FoodSharing/iPercent (added by Trait Workshop)
	int getFoodSharingCappedPercent() const;	// Exposed to Python: FoodSharing/iFullCityPercent (added by Trait Workshop)
	int getFoodSharingDeliveryBonus() const;	// Exposed to Python: FoodSharing/iDeliveryBonus (added by Trait Workshop)
	bool isNoUnhealthyPopulation() const;	// Exposed to Python (added by Trait Workshop)
	bool isBuildingOnlyHealthy() const;	// Exposed to Python (added by Trait Workshop)
	int getCoastalTradeRoutes() const;	// Exposed to Python (added by Trait Workshop)
	int getTradeRouteModifier() const;	// Exposed to Python (added by Trait Workshop)
	int getForeignTradeRouteModifier() const;	// Exposed to Python (added by Trait Workshop)
	int getTradeRouteCulturePercent() const;	// Exposed to Python (added by Trait Workshop)
	int getTradeRouteCultureToCapitalPercent() const;	// Exposed to Python (added by Trait Workshop)
	bool isKeepTradeRoutesDuringWar() const;	// Exposed to Python (added by Trait Workshop)
	bool isTransitTrade() const;	// Exposed to Python: TransitTrade (added by Trait Workshop)
	int getTransitTradeRoutePercent() const;	// Exposed to Python: TransitTrade/iTradeRoutePercent
	int getTransitTradeMaxGold() const;	// Exposed to Python: TransitTrade/iMaxGold, -1 for no limit
	bool isTransitTradeSupplyBonuses() const;	// Exposed to Python: TransitTrade/bSupplyBonuses
	int getTransitTradeMaxBonuses() const;	// Exposed to Python: TransitTrade/iMaxBonuses, -1 for no limit
	bool isIncomingTradeRoutesPreferred() const;	// Exposed to Python: IncomingTradeRoutes/bPreferred (added by Trait Workshop)
	int getIncomingTradeRoutePercent() const;	// Exposed to Python: IncomingTradeRoutes/iTradeRoutePercent
	int getIncomingTradeMaxGold() const;	// Exposed to Python: IncomingTradeRoutes/iMaxGold, -1 for no limit
	// ExtraTrainedUnits (added by Trait Workshop, CvExtraTrainedUnits.cpp): units that come with a unit trained by the player
	const CvExtraTrainedUnitList& getExtraTrainedUnits() const;
	void resolveExtraTrainedUnits();
	int getExtraTrainedUnitsPercent(int iUnit) const;		// Exposed to Python: how many for 100 trained units of the type
	int getExtraTrainedUnitsCostPercent(int iUnit) const;	// Exposed to Python: % to the cost of the unit
	int getAllCityDefense() const;	// Exposed to Python (added by Trait Workshop)
	int getBombardDefense() const;	// Exposed to Python (added by Trait Workshop)
	int getEspionageDefense() const;	// Exposed to Python (added by Trait Workshop)
	bool isStockEspionageBeforeContact() const;	// Exposed to Python (added by Trait Workshop)

	const TCHAR* getShortDescription() const;				// Exposed to Python
	void setShortDescription(const TCHAR* szVal);			

	// Arrays

	int getExtraYieldThreshold(int i) const;				// Exposed to Python
	int getTradeYieldModifier(int i) const;				// Exposed to Python
	int getCommerceChange(int i) const;				// Exposed to Python
	int getCommerceModifier(int i) const;				// Exposed to Python
	int getYieldModifier(int i) const;				// Exposed to Python
	int* getYieldModifierArray() const;
	int getSpecialistExtraCommerce(int i) const;				// Exposed to Python
	int* getSpecialistExtraCommerceArray() const;
	int getUnitCombatFreeExperience(int i) const;				// Exposed to Python
	int getUnitCombatProductionModifier(int i) const;				// Exposed to Python
	int getUnitCombatUpgradeDiscount(int i) const;				// Exposed to Python
	bool isUpgradeAnywhereUnitCombat(int i) const;				// Exposed to Python
	bool isUpgradeAnywhereExcludeEnemy(int i) const;				// Exposed to Python
	int getTerrainYieldChange(int iTerrain, int iYield) const;				// Exposed to Python
	int getTerrainYieldChangePerEra(int iTerrain, int iYield) const;		// Exposed to Python (added by Trait Workshop)
	int getFeatureYieldChange(int iFeature, int iYield) const;				// Exposed to Python
	// FeatureProductionChanges, FeatureGrowthChanges and FeatureHealthChanges (added by Trait Workshop, from The History of Three
	// Kingdoms): per feature, the production from removing it, its growth chance and its health in the city radius
	int getFeatureProductionChange(int iFeature) const;				// Exposed to Python
	int getFeatureGrowthChange(int iFeature) const;				// Exposed to Python
	int getFeatureHealthChange(int iFeature) const;				// Exposed to Python
	// SpecialistYieldChanges and SpecialistCommerceChanges (added by Trait Workshop, from The History of Three Kingdoms): per
	// specialist type, the yields and commerce each such specialist (and settled great person) adds
	int getSpecialistYieldChange(int iSpecialist, int iYield) const;		// Exposed to Python
	int getSpecialistCommerceChange(int iSpecialist, int iCommerce) const;	// Exposed to Python
	int* getSpecialistYieldChangeArray(int iSpecialist) const;
	int* getSpecialistCommerceChangeArray(int iSpecialist) const;
	int getImprovementYieldChanges(int iImprovement, int iYield) const;				// Exposed to Python
	int getRiverPlotYieldChange(int i) const;				// Exposed to Python
	int* getRiverPlotYieldChangeArray() const;
	int getRiverEdgeYieldPercent(int i) const;			// Exposed to Python (added by Trait Workshop)
	// Water/LongAqueduct (added by Trait Workshop, exposed to Python)
	int getLongAqueductRange() const;
	int getLongAqueductBuildingClass() const;
	bool isLongAqueductBuildingClass(int i) const;
	int getLongAqueductHealthPerPlot() const;
	bool isLongAqueductFreshWater() const;
	int getLongAqueductPlotYieldChange(int i) const;
	int* getLongAqueductPlotYieldChangeArray() const;
	int getNumUniqueUnits() const;					// Exposed to Python
	int getUniqueUnitClass(int i) const;				// Exposed to Python
	int getUniqueUnit(int i) const;					// Exposed to Python
	int getUniqueUnitForClass(int iUnitClass) const;	// Exposed to Python: NO_UNIT if the trait has none
	int getNumUniqueBuildings() const;					// Exposed to Python
	int getUniqueBuildingClass(int i) const;				// Exposed to Python
	int getUniqueBuilding(int i) const;					// Exposed to Python
	int getUniqueBuildingForClass(int iBuildingClass) const;	// Exposed to Python: NO_BUILDING if the trait has none
	int getBuildingProductionCost(int iBuilding) const;	// Exposed to Python: BuildingCosts, 0 if the trait has none (added by Trait Workshop)
	int getLakePlotYieldChange(int i) const;				// Exposed to Python
	int* getLakePlotYieldChangeArray() const;
	int getAngryYieldChange(int i) const;				// Exposed to Python
	int* getAngryYieldChangeArray() const;
	int getAngryCommerceChange(int i) const;				// Exposed to Python
	int* getAngryCommerceChangeArray() const;
	int getUnhealthyYieldChange(int i) const;				// Exposed to Python
	int* getUnhealthyYieldChangeArray() const;
	int getUnhealthyCommerceChange(int i) const;				// Exposed to Python
	int* getUnhealthyCommerceChangeArray() const;

	int isFreePromotion(int i) const;				// Exposed to Python
	bool isMaintainFeatures(int i) const;			// Exposed to Python
	int getFeatureRouteType(int i) const;			// Exposed to Python
	int getTerritoryRouteType(int iTerrain) const;	// Exposed to Python (added by Trait Workshop): TerritoryRoutes, NO_ROUTE if none
	bool isIgnoreBuildingObsolescence() const;		// Exposed to Python
	bool isNoObsoleteBuildingClass(int i) const;	// Exposed to Python
	bool isNoObsoleteSpecialBuilding(int i) const;	// Exposed to Python
	bool isIgnoreBonusObsolescence() const;		// Exposed to Python
	bool isNoObsoleteBonus(int i) const;			// Exposed to Python
	bool isBonusObsolescenceIgnored(int iBonus) const;	// added by Trait Workshop: bIgnoreBonusObsolescence or NoObsoleteBonuses
	const TCHAR* getPythonHook(TraitPythonHookTypes eHook) const;	// the expression of PyOnGameStart etc., or an empty string
	bool isAbility(TraitAbilityTypes eAbility) const;	// Abilities (added by Trait Workshop)
	bool isAbilityByTag(const char* szTag) const;	// Exposed to Python: Abilities, by the XML tag ("bIrrigation")
	int getDomainExtraMoves(int iDomain) const;	// Exposed to Python: Abilities/DomainExtraMoves (added by Trait Workshop)
	bool isCommerceFlexible(int iCommerce) const;	// Exposed to Python: Abilities/CommerceFlexible (added by Trait Workshop)
	int getFeatureProductionModifier() const;	// Exposed to Python: Abilities/iFeatureProductionModifier (added by Trait Workshop)
	bool isCivicRule(TraitCivicRuleTypes eRule) const;	// CivicRules (added by Trait Workshop)
	bool isCivicRuleByTag(const char* szTag) const;	// Exposed to Python: CivicRules, by the XML tag ("bNoForeignTrade")
	int getRuleChange(TraitRuleTypes eRule) const;	// RuleChanges (added by Trait Workshop)
	int getRuleChangeByName(const char* szName) const;	// Exposed to Python: RuleChanges, by the name of the constant ("CITY_HEAL_RATE")
	int getAnarchyModifier() const;	// Exposed to Python: BuildingEffects/iAnarchyModifier (added by Trait Workshop)
	int getHurryAngerModifier() const;	// Exposed to Python: BuildingEffects/iHurryAngerModifier (added by Trait Workshop)
	int getAirUnitCapacity() const;	// Exposed to Python: BuildingEffects/iAirUnitCapacity (added by Trait Workshop)
	int getAirlift() const;	// Exposed to Python: BuildingEffects/iAirlift (added by Trait Workshop)
	// BuildingEffects/Airlift (added by Trait Workshop): the limits and the name of iAirlift
	int getAirliftRange() const;	// Exposed to Python: iRange, 0 = no limit
	const CityCondition& getAirliftCityCondition() const;	// CityCondition
	bool isAirliftNoOcean() const;	// Exposed to Python: bNoOcean
	int getAirliftOceanTech() const;	// Exposed to Python: OceanTech, NO_TECH if none
	const TCHAR* getAirliftText() const;	// Exposed to Python: Text
	const TCHAR* getAirliftHelp() const;	// Exposed to Python: Help
	const TCHAR* getAirliftButton() const;	// Exposed to Python: Button
	bool isAllowsNukes() const;	// Exposed to Python: BuildingEffects/bAllowsNukes (added by Trait Workshop)
	bool isNukeImmuneBuildings() const;	// Exposed to Python: BuildingEffects/bNukeImmuneBuildings (added by Trait Workshop)
	int getGlobalSeaPlotYieldChange(int i) const;	// Exposed to Python: BuildingEffects/GlobalSeaPlotYieldChanges (added by Trait Workshop)
	int* getGlobalSeaPlotYieldChangeArray() const;
	int getGlobalSpaceProductionModifier() const;	// Exposed to Python: BuildingEffects/iGlobalSpaceProductionModifier (added by Trait Workshop)
	int getLaunchDelayPercent() const;	// Exposed to Python: Spaceship/iLaunchDelayPercent (added by Trait Workshop)
	int getLaunchSuccessChange() const;	// Exposed to Python: Spaceship/iLaunchSuccessChange (added by Trait Workshop)
	const TCHAR* getPythonHookByTag(const char* szTag) const;	// Exposed to Python: the same by the XML tag ("PyOnBeginTurn")
	int getNumConditionalFreeTraits() const;		// Exposed to Python
	int getConditionalFreeTraitType(int i) const;	// Exposed to Python
	const ConditionalFreeTrait& getConditionalFreeTrait(int i) const;
	const TCHAR* getConditionalFreeTraitPyCondition(int i) const;	// Exposed to Python
	const CvActionList& getActions() const;		// added by Trait Workshop: Actions (CvActions.h)
	bool isActionProgressScreen() const;		// Exposed to Python: a screen shows how far the named Actions are (added by Trait Workshop)
	int getNumActions() const;					// Exposed to Python
	const char* getActionWhen(int i) const;			// Exposed to Python: "OnCityFounded"
	const char* getActionPython(int i) const;		// Exposed to Python: Do/Python
	const char* getActionPyCondition(int i) const;	// Exposed to Python: If/PyCondition
	void resolveActions(int iTrait);			// after all the infos are loaded
	int isFreePromotionUnitCombat(int i) const;			

	// FreePromotionSets: each set gives its promotions to its unit combats
	int getNumFreePromotionSets() const;				// Exposed to Python
	bool isFreePromotionSetPromotion(int iSet, int iPromotion) const;				// Exposed to Python
	bool isFreePromotionSetUnitCombat(int iSet, int iUnitCombat) const;				// Exposed to Python
	bool isUnitCombatFreePromotion(int iUnitCombat, int iPromotion) const;				// Exposed to Python
	bool isFreePromotionSetUnitClass(int iSet, int iUnitClass) const;	// added by Trait Workshop. Exposed to Python
	bool isFreePromotionSetNoUnitCombat(int iSet) const;				// added by Trait Workshop. Exposed to Python
	bool isFreePromotionSetAllUnitCombats(int iSet) const;				// added by Trait Workshop. Exposed to Python
	bool isFreePromotionSetDomain(int iSet, int iDomain) const;			// added by Trait Workshop: true for every domain without FreePromotionDomains. Exposed to Python
	bool isFreePromotionSetUnit(int iSet, int iUnit) const;				// added by Trait Workshop. Exposed to Python
	bool isFreePromotionSetExistingUnits(int iSet) const;				// Exposed to Python (added by Trait Workshop): bFreePromotionExistingUnits
	bool isStackPromotionSetHeldOnly(int i) const;				// Exposed to Python (added by Trait Workshop): bStackHeldOnly
	bool isUnitFreePromotion(int iUnit, int iPromotion) const;			// added by Trait Workshop: any set. Exposed to Python

	bool read(CvXMLLoadUtility* pXML);
	void readModValues(CvXMLLoadUtility* pXML);	// added by Trait Workshop: a part of read()
	void readCityFoundedTerrains(CvXMLLoadUtility* pXML);	// added by Trait Workshop: a part of read()
	void readCityFoundedUnits(CvXMLLoadUtility* pXML);	// added by Trait Workshop: a part of read()
	void readSpecialBuildingProductionModifiers(CvXMLLoadUtility* pXML);	// added by Trait Workshop: a part of read()
	void readCivicOptionExtraSlots(CvXMLLoadUtility* pXML);	// added by Trait Workshop: a part of read()
	void readExplorationRewards(CvXMLLoadUtility* pXML);	// added by Trait Workshop: a part of read()
	void readStartBias(CvXMLLoadUtility* pXML);	// added by Trait Workshop: a part of read()
	void readCityAndEconomyValues(CvXMLLoadUtility* pXML);	// added by Trait Workshop: a part of read()
	void readYieldAndUnitArrays(CvXMLLoadUtility* pXML);	// added by Trait Workshop: a part of read()
	void readFeatureRoutes(CvXMLLoadUtility* pXML);	// added by Trait Workshop: a part of read()
	void readObsolescenceAndHooks(CvXMLLoadUtility* pXML);	// added by Trait Workshop: a part of read()
	void readConditionalFreeTraits(CvXMLLoadUtility* pXML);	// added by Trait Workshop: a part of read()
	void readFreePromotionSets(CvXMLLoadUtility* pXML);	// added by Trait Workshop: a part of read()
	void readPlotYieldChanges(CvXMLLoadUtility* pXML);	// added by Trait Workshop: a part of read()
	void readUnitAndCityValues(CvXMLLoadUtility* pXML);	// added by Trait Workshop: a part of read()
	void readRevealAndStartValues(CvXMLLoadUtility* pXML);	// added by Trait Workshop: a part of read()
	void readCounterpartValues(CvXMLLoadUtility* pXML);	// added by Trait Workshop: a part of read()
	void readCityEffects(CvXMLLoadUtility* pXML);	// added by Trait Workshop: a part of read() (CityEffects, the tags it replaces and TimeZones)
	void readNodes(CvXMLLoadUtility* pXML);	// added by Trait Workshop: a part of read() (the nodes of the tags)
	void readNodes2(CvXMLLoadUtility* pXML);	// added by Trait Workshop: a part of read()
	void readAbilities(CvXMLLoadUtility* pXML);	// added by Trait Workshop: a part of read() (the node Abilities)
	void readCivicRules(CvXMLLoadUtility* pXML);	// added by Trait Workshop: a part of read() (the node CivicRules)
	void readRuleChanges(CvXMLLoadUtility* pXML);	// added by Trait Workshop: a part of read() (the node RuleChanges)
	void readBuildingEffects(CvXMLLoadUtility* pXML);	// added by Trait Workshop: a part of read() (the node BuildingEffects)
	void readSpaceship(CvXMLLoadUtility* pXML);	// added by Trait Workshop: a part of read() (the node Spaceship)
	void readCultureVictory(CvXMLLoadUtility* pXML);	// added by Trait Workshop
	bool readPass3();
	void readUniqueUnits();							// added by Trait Workshop: after the units are loaded
	void readFoundingVassalTypes();					// added by Trait Workshop: after the civilizations are loaded

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------
protected:

	int m_iHealth;													
	int m_iHappiness;
	int m_iMaxAnarchy;											
	int m_iUpkeepModifier;									
	int m_iLevelExperienceModifier;									
	int m_iGreatPeopleRateModifier;						
	int m_iGreatGeneralRateModifier;						
	int m_iDomesticGreatGeneralRateModifier;						
	int m_iMaxGlobalBuildingProductionModifier;	
	int m_iMaxTeamBuildingProductionModifier;		
	int m_iMaxPlayerBuildingProductionModifier;	
	int m_iWorkerSpeedModifier;
	int m_iFreeExperience;
	int m_iMilitaryProductionModifier;
	int m_iImprovementUpgradeRateModifier;
	int m_iDistanceMaintenanceModifier;
	int m_iNumCitiesMaintenanceModifier;
	int m_iWarWearinessModifier;
	int m_iFreeSpecialist;
	int m_iTradeRoutes;
	int m_iExpInBorderModifier;
	int m_iCityRadiusChange;
	int m_iCityRadiusCultureLevel;
	int m_iMaxCities;
	int m_iMaxCitiesPercent;
	bool m_bOneCityChallenge;	// added by Trait Workshop
	int m_iBonusStackLimit;	// added by Trait Workshop: 0 = not set, -1 = no limit
	int m_iSummonDuration;
	int m_iGoldenAgeModifier;
	int m_iGoldenAgeGreatPeopleRateModifier;
	int m_iCapitalBuildingProductionModifier;
	int m_iPillageGoldModifier;
	int m_iCityCaptureGoldModifier;
	int m_iUnitCostModifier;
	int m_iBuildingCostModifier;
	bool m_bNoPillageInBorders;
	int m_iMinCityRangeChange;
	bool m_bFoundInForeignTerritory;
	bool m_bNoGlobalWarmingInBorders;
	int m_iReligionSpreadChange;
	int m_iCorporationSpreadChange;
	int m_iLandMovesChange;	// added by Trait Workshop
	int m_iSeaMovesChange;	// added by Trait Workshop
	int m_iGoldenAgeLandMovesChange;
	int m_iGoldenAgeSeaMovesChange;
	int m_iGoldenAgeUnitsChange;	// added by Trait Workshop
	std::vector<int> m_aiGoldenAgeUnitClasses;	// added by Trait Workshop
	int m_iInflationModifier;	// added by Trait Workshop
	bool m_bInlandCanals;
	bool m_bBarbarianAlly;
	bool m_bBarbarianVision;
	bool m_bBarbarianPermanentAlliance;	// added by Trait Workshop
	bool m_bBarbarianNoAIBonus;		// added by Trait Workshop
	bool m_bBarbarianNoCityFlip;		// added by Trait Workshop
	bool m_bBarbarianHeal;			// added by Trait Workshop
	bool m_bBarbarianHandOverCities;	// added by Trait Workshop
	bool m_bBarbarianCityView;		// added by Trait Workshop
	bool m_bBarbarianUnitsJoin;		// added by Trait Workshop
	int m_iBarbarianGatherRange;	// added by Trait Workshop
	bool m_bBarbarianShareMilitaryTech;	// added by Trait Workshop
	bool m_bBarbarianTrade;			// added by Trait Workshop
	bool m_bBarbarianUseBonuses;	// added by Trait Workshop
	bool m_bBarbarianSpawnInSight;	// added by Trait Workshop
	std::vector<int> m_aiPassableTerrainsInBorders;
	std::vector<int> m_aiPassableFeaturesInBorders;
	std::vector<int> m_aiFeatureHealChange;		// [feature], empty when not set
	int* m_paiLakePlotYieldChangePerEra;
	int m_iStartBiasCoastal;				// start bias (added by Trait Workshop)
	int m_iStartBiasRiver;
	int m_iStartBiasLake;
	std::vector<StartBiasLatitude> m_aStartBiasLatitudes;
	int* m_piStartBiasTerrains;
	int* m_piStartBiasFeatures;
	int* m_piStartBiasBonuses;
	std::vector<CvString> m_aszStartBiasBonusTypes;	// as strings until readPass3(): the bonuses are loaded after the traits
	std::vector<int> m_aiStartBiasBonusValues;
	bool m_bSeaStart;						// SeaStart (added by Trait Workshop)
	int m_iSeaStartUnitClass;				// SeaStart/ShipUnitClass, NO_UNITCLASS without SeaStart or for NONE
	int m_iSeaStartMinLandDistance;			// SeaStart/iMinLandDistance
	int m_iSeaStartMaxLandDistance;			// SeaStart/iMaxLandDistance
	bool m_bWrapX;							// MapWrap/bWrapX (added by Trait Workshop)
	bool m_bWrapY;							// MapWrap/bWrapY (added by Trait Workshop)
	bool m_bMeltIce;						// MapWrap/bMeltIce (added by Trait Workshop)
	bool m_bUnitsWrapX;						// MapWrap/bOwnerWrapX (added by Trait Workshop)
	bool m_bUnitsWrapY;						// MapWrap/bOwnerWrapY (added by Trait Workshop)
	bool m_bNoWrapX;						// MapWrap/bNoWrapX (added by Trait Workshop)
	bool m_bNoWrapY;						// MapWrap/bNoWrapY (added by Trait Workshop)
	std::vector<int> m_aiCityFoundedUnitClasses;	// CityFoundedUnits (added by Trait Workshop)
	std::vector<int> m_aiCityFoundedUnitNums;
	std::vector<CityCondition> m_aCityFoundedUnitConditions;
	int m_iCityFoundedTerrainRange;				// CityFoundedTerrains (added by Trait Workshop)
	int m_iDistantCityPlotHelp;					// added by Trait Workshop
	std::vector<int> m_aiCityFoundedTerrainFrom;
	std::vector<int> m_aiCityFoundedTerrainTo;
	bool m_bFoundingVassal;					// FoundingVassal (added by Trait Workshop)
	int m_iFoundingVassalCivilization;
	int m_iFoundingVassalLeader;
	int m_iFoundingVassalHandicap;
	int m_iFoundingVassalRange;
	bool m_bFoundingVassalTechCostMember;
	bool m_bFoundingVassalState;
	CvString m_szFoundingVassalCivilization;	// read() keeps the types as strings until readPass3() (loaded after the traits)
	CvString m_szFoundingVassalLeader;
	CvString m_szFoundingVassalHandicap;
	std::vector<CvString> m_aszFoundingVassalCivilizations;	// FoundingVassal/CivilizationTypes, strings until readFoundingVassalTypes()
	std::vector<int> m_aiFoundingVassalCivilizations;
	bool m_bFoundingOverlord;				// FoundingOverlord (added by Trait Workshop)
	int m_iFoundingOverlordCivilization;
	int m_iFoundingOverlordLeader;
	int m_iFoundingOverlordHandicap;
	int m_iFoundingOverlordMinAreaPlots;
	int m_iIndependencePeaceGoldenAgePercent;
	int m_iIndependenceCityGoldenAgePercent;
	int m_iIndependenceEliminateGoldenAgePercent;
	CvString m_szFoundingOverlordCivilization;	// strings until readFoundingVassalTypes(), as FoundingVassal
	CvString m_szFoundingOverlordLeader;
	CvString m_szFoundingOverlordHandicap;
	std::vector<CvString> m_aszFoundingOverlordCivilizations;
	std::vector<int> m_aiFoundingOverlordCivilizations;
	bool m_bPersonalUnion;					// PersonalUnion (added by Trait Workshop)
	int m_iPersonalUnionCivilization;
	int m_iPersonalUnionLeader;
	int m_iPersonalUnionRange;
	int m_iPersonalUnionMinRange;
	bool m_bPersonalUnionPlayBoth;
	bool m_bPersonalUnionShareGold;
	bool m_bPersonalUnionShareBonuses;
	CvString m_szPersonalUnionCivilization;	// strings until readFoundingVassalTypes(), as FoundingVassal
	CvString m_szPersonalUnionLeader;
	bool m_bSplitEmpire;					// SplitEmpire (added by Trait Workshop)
	bool m_bSplitSameArea;
	bool m_bSplitColonyArea;
	int m_iSplitRange;
	int m_iSplitMinCities;
	int m_iSplitMaxColonies;
	std::vector<CvString> m_aszSplitCivilizations;	// strings until readFoundingVassalTypes(), as FoundingVassal
	std::vector<int> m_aiSplitCivilizations;
	bool m_bVassalLoyaltyAll;				// VassalLoyalty (added by Trait Workshop)
	bool m_bVassalNoIndependence;
	int m_iVassalLoyaltyAttitude;
	bool m_bMultipleMasters;				// MultipleMasters (added by Trait Workshop)
	int m_iMaxMasters;
	int m_iMastersTech;
	int m_iMasterTradePercent;
	bool m_bNoMasterUnhappiness;
	int m_iMasterHappiness;
	int m_iMasterHealth;
	int m_iMaxBonusMasters;
	std::vector<CvString> m_aszCapitalBuildingClassTypes;	// CapitalBuildingEffects (added by Trait Workshop): strings until readPass3()
	std::vector<CapitalBuildingEffect> m_aCapitalBuildingEffects;
	bool m_bSubmissionBeforeWar;			// Submission (added by Trait Workshop)
	int m_iSubmissionPowerModifier;
	bool m_bWonderReplica;					// WonderReplica (added by Trait Workshop)
	int m_iWonderReplicaCostModifier;
	bool m_bWonderReplicaDefeatedOnly;
	int m_iGreatPeoplePoolPercent;			// added by Trait Workshop
	int m_iTechShare;						// TechShare (added by Trait Workshop)
	int m_iTechShareAttitude;
	int m_iTechShareMaxPerTurn;
	int m_iTributeDemandTurns;				// added by Trait Workshop
	int m_iNonAggressionTurns;				// added by Trait Workshop
	bool m_bProvokeWar;						// added by Trait Workshop
	CvString m_szProvokeWarOptionText;		// added by Trait Workshop: a text key
	CvString m_szProvokeWarMessageText;		// added by Trait Workshop: a text key
	bool m_bHireWarIgnoreAttitude;			// added by Trait Workshop
	int m_iHireWarPriceModifier;			// added by Trait Workshop
	int m_iHireWarMaxCities;				// added by Trait Workshop: -1 for all
	CityCondition m_kHireWarCityCondition;	// added by Trait Workshop
	int m_iHireWarGarrison;					// added by Trait Workshop
	int m_iHireWarTurns;					// added by Trait Workshop
	bool m_bHireWarTotal;					// added by Trait Workshop
	int m_iMarriageTurns;					// added by Trait Workshop
	int m_iMarriageAttitudeThreshold;		// added by Trait Workshop: AttitudeTypes
	int m_iMarriageAttitudeChange;			// added by Trait Workshop
	int m_iMarriageMinCities;				// added by Trait Workshop
	int m_iMarriageMaxCities;				// added by Trait Workshop: -1 for all
	bool m_bMarriageExtinction;				// added by Trait Workshop
	int m_iMarriageGarrison;				// added by Trait Workshop
	int m_iPeaceTributeTurns;				// added by Trait Workshop
	int m_iPeaceTributePayments;			// added by Trait Workshop: 0 without the tag
	int m_iPeaceTributePopulation;			// added by Trait Workshop
	int m_iPeaceTributeMinWarSuccess;		// added by Trait Workshop
	bool m_bJustWarDefense;					// added by Trait Workshop
	bool m_bJustWarRecovery;				// added by Trait Workshop
	bool m_bJustWarPunishment;				// added by Trait Workshop
	bool m_bJustWarNoWarWeariness;			// added by Trait Workshop
	bool m_bJustWarNoAttitudePenalty;		// added by Trait Workshop

	int m_iGoldInterestPercent;
	int m_iGoldInterestMax;
	int m_iDebtTurns;	// added by Trait Workshop
	int m_iPeaceAngerPerTurn;
	int m_iPeaceAngerDecayPerTurn;
	int m_iPeaceAngerMax;
	int m_iCultureRangeChange;
	int m_iCultureVictoryCities;	// added by Trait Workshop
	int m_iCultureVictoryPercent;	// added by Trait Workshop
	int m_iVictoryLandPercentChange;	// added by Trait Workshop
	std::vector<int> m_aiExtraCultureLevelPercents;	// added by Trait Workshop
	int m_iNewCityCultureLevel;
	CvString m_szNewCityCultureLevel;				// read() keeps the type as a string until readPass3()
	std::vector< std::vector<int> > m_aaiBonusYieldChange;		// [bonus][yield], empty when not set
	std::vector<CvString> m_aszBonusYieldChangeTypes;			// read() keeps the types as strings until readPass3(),
	std::vector< std::vector<int> > m_aaiBonusYieldChangeValues;	// because bonuses are loaded after traits
	std::vector< std::vector<int> > m_aaiBonusCountYield;	// added by Trait Workshop: [bonus][yield], empty when not set
	std::vector<CvString> m_aszBonusCountYieldTypes;			// as strings until readPass3()
	std::vector< std::vector<int> > m_aaiBonusCountYieldValues;
	std::vector<int> m_aiRelocateWaterPlots;					// added by Trait Workshop: [tech], empty when not set
	int m_iNewCityPopulation;
	int m_iOccupationTimeModifier;
	int m_iConquestCulturePercent;	// added by Trait Workshop
	int m_iConquestBuildingSurviveModifier;	// added by Trait Workshop
	bool m_bNoConquestPopulationLoss;	// added by Trait Workshop
	bool m_bNoAutoRaze;	// added by Trait Workshop
	bool m_bConquestLearnUniqueUnits;	// added by Trait Workshop
	bool m_bConquestLearnUniqueBuildings;	// added by Trait Workshop
	bool m_bLearnFromVassals;	// added by Trait Workshop: Conquest/bLearnFromVassals
	bool m_bStackUniques;	// added by Trait Workshop: Conquest/bStackUniques
	bool m_bConquestKnowledge;	// Conquest/Knowledge (added by Trait Workshop)
	bool m_bConquestTech;
	bool m_bConquestTechFromBarbarians;
	int m_iConquestResearchPerPopulation;
	int m_iConquestResearchBuildingCostPercent;
	int m_iConquestResearchCulturePercent;
	int m_iStateReligionHappiness;	// added by Trait Workshop
	int m_iStateReligionHealth;	// added by Trait Workshop
	int m_iStateReligionGreatPeopleRateModifier;	// added by Trait Workshop
	int m_iStateReligionUnitProductionModifier;	// added by Trait Workshop
	int m_iStateReligionBuildingProductionModifier;	// added by Trait Workshop
	int m_iStateReligionFreeExperience;	// added by Trait Workshop
	int m_iEnemyMoveCostInBorders;	// added by Trait Workshop
	int m_iKnownTechCostModifier;	// added by Trait Workshop
	int m_iKnownTechCostLimit;	// added by Trait Workshop
	int m_iKnownTechCostUnknownModifier;	// added by Trait Workshop
	int m_iIgnoreTechPrereqEras;	// added by Trait Workshop
	std::vector<int> m_aiIgnoreTechPrereqTechs;	// added by Trait Workshop: IgnoreTechPrereqs/Techs
	std::vector<int> m_aiRivalTechCostModifier;	// added by Trait Workshop: RivalTechCosts, [tech], empty when not set
	bool m_bConquestHeal;	// added by Trait Workshop
	bool m_bStackCityDefense;	// added by Trait Workshop
	bool m_bRevealWonderProduction;	// added by Trait Workshop
	bool m_bRevealWarPlans;	// added by Trait Workshop
	bool m_bRevealHiddenAttitude;	// added by Trait Workshop
	bool m_bLongCountCalendar;	// added by Trait Workshop
	bool m_bImprovementUpgradeUnworked;	// added by Trait Workshop
	bool m_bUnsettleGreatPeople;	// added by Trait Workshop
	bool m_bClaimLastReligion;	// added by Trait Workshop
	std::vector<int> m_aiUnsettleSpecialists;	// added by Trait Workshop
	std::vector<StackPromotionSet> m_aStackPromotionSets;	// added by Trait Workshop
	bool m_bIgnoreEvents;	// added by Trait Workshop
	bool m_bAvoidBadEvents;	// added by Trait Workshop
	int m_iEventChanceChange;	// added by Trait Workshop
	bool m_bNoFirstEventDelay;	// added by Trait Workshop
	int m_iEventChancePercent;	// added by Trait Workshop
	CvString m_szIgnoreEventButton;	// added by Trait Workshop: a text key
	std::vector<CvString> m_aszIgnoreEventMessages;	// added by Trait Workshop: text keys
	bool m_bBuyCities;	// added by Trait Workshop
	int m_iDealCityValueModifier;	// added by Trait Workshop
	int m_iDealGoldLimitModifier;	// added by Trait Workshop
	int m_iDealGoldValueModifier;	// added by Trait Workshop
	bool m_bReexport;	// added by Trait Workshop
	bool m_bLendLease;	// added by Trait Workshop
	int m_iLendLeaseResearchPercent;	// added by Trait Workshop
	int m_iLendLeaseGoldPercent;	// added by Trait Workshop
	int m_iLendLeaseAttitudeChange;	// added by Trait Workshop
	int m_iLendLeaseAttitudeLimit;	// added by Trait Workshop
	bool m_bLendLeaseOpenBordersOnly;	// added by Trait Workshop
	bool m_bLendLeaseMilitaryOnly;	// added by Trait Workshop
	int m_iGreatPeopleHurryGold;	// added by Trait Workshop
	int m_iGreatPeopleHurryUnitClass;	// added by Trait Workshop
	bool m_bNoCultureFlip;	// added by Trait Workshop
	bool m_bNoRevoltAndNoCultureFlip;	// added by Trait Workshop
	bool m_bInstantCultureFlip;	// added by Trait Workshop
	int m_iCultureRevoltChance;	// added by Trait Workshop
	std::vector<int> m_aiGreatPeopleClassRateModifier;		// per unit class, empty when not set (added by Trait Workshop)
	std::vector<int> m_aiSpecialBuildingProductionModifier;	// per special building, empty when not set (added by Trait Workshop)
	std::vector<CvString> m_aszSpecialBuildingProductionTypes;	// read before the special buildings are loaded, resolved in readPass3
	std::vector<int> m_aiSpecialBuildingProductionValues;		// the values of m_aszSpecialBuildingProductionTypes
	int m_iNewWorldCityPopulation;	// added by Trait Workshop
	int m_iOverseasCityPopulation;	// added by Trait Workshop
	int m_iOverseasMaintenanceModifier;	// added by Trait Workshop
	int m_iDistantTradeRouteModifier;	// added by Trait Workshop
	int m_iEnemyAttritionInBorders;	// added by Trait Workshop
	int m_iEnemyAttritionLimit;	// added by Trait Workshop
	bool m_bBorderWall;	// added by Trait Workshop
	int m_iBorderWallGateEdges;	// added by Trait Workshop
	bool m_bOccupation;	// Borders/Occupation (added by Trait Workshop)
	int m_iOccupationKeepTurns;
	int m_iOccupationUnheldTurns;	// added by Trait Workshop
	bool m_bOccupationRetakeOnEnter;	// added by Trait Workshop
	std::vector<int> m_aiFollowedBorderFeatures;	// added by Trait Workshop: Borders/ExtendAlong
	std::vector<int> m_aiFollowedBorderRoutes;	// added by Trait Workshop
	std::vector<CvString> m_aszFollowedBorderRouteTypes;	// added by Trait Workshop: the routes until readPass3()
	int m_iFollowBorderRange;	// added by Trait Workshop
	int m_iCommanderUnitClass;	// added by Trait Workshop: Commander
	int m_iCombatLevelPercent;	// CombatLevel (added by Trait Workshop)
	int m_iMaxCombatLevel;
	bool m_bCombatLevelGreatGenerals;
	bool m_bCombatLevelNoGreatGeneralUnit;
	bool m_bCombatLevelAfterTactics;
	int m_iCommanderMaxExperiencePerCombat;	// added by Trait Workshop
	std::vector<CvString> m_aszCommanderTacticTypes;	// added by Trait Workshop: the traits until readPass3()
	std::vector<int> m_aiCommanderTactics;	// added by Trait Workshop
	bool m_bSiege;	// Siege (added by Trait Workshop)
	int m_iSiegeMaxGap;
	int m_iSiegeFoodPercent;
	int m_iSiegeSurrenderTurns;
	int m_iSiegeGarrisonDamage;
	int m_iSiegeGarrisonDamageLimit;
	int m_iAnarchyGoldenAgePercent;	// added by Trait Workshop
	int m_iTechCostModifier;	// added by Trait Workshop
	int m_iAttitudeChange;	// added by Trait Workshop
	int m_iDenounceAttitudeChange;	// added by Trait Workshop
	int m_iLiberationGreatGenerals;	// added by Trait Workshop
	int m_iLiberationAttitudeChange;	// added by Trait Workshop
	int m_iExcommunicationAttitude;	// added by Trait Workshop: AttitudeTypes
	std::vector<int> m_aiAlwaysSecretaryGeneral;	// added by Trait Workshop: vote sources
	std::vector<int> m_aiVoteSourceExtraVotesPercent;	// added by Trait Workshop: [vote source] or empty
	std::vector<int> m_aiVoteSourceIntervalPercent;	// added by Trait Workshop: [vote source] or empty
	int m_iRouteMovementModifierInBorders;	// added by Trait Workshop
	int m_iHappinessPerReligion;	// added by Trait Workshop
	int* m_paiCommercePerReligion;	// added by Trait Workshop: [commerce]
	int* m_paiCommercePercentPerReligion;	// added by Trait Workshop: [commerce]
	int m_iExperiencePerReligion;	// added by Trait Workshop
	int m_iGreatPeopleRatePerReligion;	// added by Trait Workshop
	bool* m_pabSpecialBuildingNotRequired;	// added by Trait Workshop: [special building], NULL when not set
	std::vector<CvString> m_aszSpecialBuildingNotRequiredTypes;	// as strings until readPass3()
	std::vector<int> m_aiSpecialBuildingNotRequiredValues;
	bool m_bNoCorporationCompetition;	// added by Trait Workshop
	bool m_bOtherReligionsToCapital;	// added by Trait Workshop
	bool m_bNoForeignCultureAnger;	// added by Trait Workshop
	bool m_bNoStateReligion;	// added by Trait Workshop
	bool m_bNaturalSpreadIntoOwnCities;	// added by Trait Workshop
	bool m_bNaturalSpreadStateReligion;	// added by Trait Workshop
	int m_iNaturalSpreadMaxReligions;	// added by Trait Workshop
	int m_iNaturalSpreadChancePercent;	// added by Trait Workshop
	std::vector<int> m_aiCityPlotProdTerrain;	// CityPlotBuildingProductionModifiers (added by Trait Workshop)
	std::vector<int> m_aiCityPlotProdFeature;
	std::vector<int> m_aiCityPlotProdBuildingClass;	// resolved in readPass3()
	std::vector<int> m_aiCityPlotProdSpecialBuilding;	// resolved in readPass3()
	std::vector<CvString> m_aszCityPlotProdBuildingClass;
	std::vector<CvString> m_aszCityPlotProdSpecialBuilding;
	std::vector<int> m_aiCityPlotProdReligious;	// 0 or 1
	std::vector<int> m_aiCityPlotProdWorldWonders;	// 0 or 1
	std::vector<int> m_aiCityPlotProdModifier;
	int m_iWonderGreatPeopleTurns;	// added by Trait Workshop
	int m_iWonderProductionCulturePercent;	// added by Trait Workshop
	std::vector<int> m_aiFeatureConversionFrom;	// FeatureConversions (added by Trait Workshop)
	std::vector<int> m_aiFeatureConversionTo;
	std::vector<int> m_aiFeatureConversionChance;
	int* m_paiWorldWonderCommerceChange;	// added by Trait Workshop: [commerce]
	int* m_paiGlobalWorldWonderCommerceChange;	// added by Trait Workshop: [commerce]
	int m_iEnemyWarWearinessModifier;	// added by Trait Workshop
	bool m_bConquestStateReligion;	// added by Trait Workshop
	bool* m_pabConquestReligionBuilding;	// added by Trait Workshop: [special building], NULL when not set
	std::vector<CvString> m_aszConquestReligionBuildingTypes;	// read() keeps the types as strings until readPass3()
	bool* m_pabNoTechCivic;	// added by Trait Workshop, NULL when not set
	std::vector<CvString> m_aszNoTechCivicTypes;	// read() keeps the types as strings until readPass3() (civics are loaded later)
	bool* m_pabNoAnarchyCivic;	// added by Trait Workshop, NULL when not set
	std::vector<CvString> m_aszNoAnarchyCivicTypes;	// read() keeps the types as strings until readPass3() (civics are loaded later)
	std::vector<int> m_aiCivicOptionExtraSlots;	// added by Trait Workshop: [civic option], empty when not set
	std::vector<CvString> m_aszCivicOptionExtraSlotTypes;	// as strings until readPass3() (civic options are loaded after traits)
	std::vector<int> m_aiCivicOptionExtraSlotValues;
	std::vector<int> m_aiExplorationRewardPlotType;	// added by Trait Workshop: [entry] ExplorePlotTypes
	std::vector<int> m_aiExplorationRewardCommerceType;	// [entry] CommerceTypes
	std::vector<int> m_aiExplorationRewardPercent;	// [entry]
	int m_iMaxNationalWondersPerCity;	// added by Trait Workshop: 0 = not set, -1 = no limit
	int m_iMaxNationalWondersPerCityForOCC;	// added by Trait Workshop: 0 = not set, -1 = no limit
	bool m_bHumanCanBeVassal;	// added by Trait Workshop
	bool m_bBasicTrait;	// added by Trait Workshop
	bool m_bGainTraitOnCapitalCapture;	// added by Trait Workshop
	bool m_bGainTraitsOnElimination;	// added by Trait Workshop
	bool m_bRandomBasicTraits;	// added by Trait Workshop
	int m_iRandomBasicTraitTurns;	// added by Trait Workshop
	int m_iRandomBasicTraitCount;	// added by Trait Workshop
	bool m_bGainTraitsOnFriendly;	// added by Trait Workshop
	bool m_bGainTraitsOnFriendlyAll;	// added by Trait Workshop
	int m_iMaxExperienceAfterUpgrade;	// added by Trait Workshop: 0 = not set, -1 = keeps all
	bool m_bUpgradeKeepMoves;	// added by Trait Workshop
	bool m_bUpgradeWithoutMoves;	// added by Trait Workshop
	int m_iExpOutsideBordersChange;	// added by Trait Workshop
	int m_iWeLoveTheKingChance;	// added by Trait Workshop
	std::vector<int> m_aiSpecialistSlotChange;	// added by Trait Workshop: [specialist], empty when not set
	std::vector<SpecialistGreatPeoplePoint> m_aSpecialistGreatPeoplePoints;	// added by Trait Workshop: SpecialistGreatPeoplePoints
	std::vector<int> m_aiImprovementSpecialistThreshold;	// added by Trait Workshop: ImprovementSpecialistThresholds, [improvement], empty when not set
	std::vector<CvString> m_aszImprovementSpecialistTypes;	// added by Trait Workshop: the same from the XML, until readPass3()
	std::vector<int> m_aiImprovementSpecialistValues;
	std::vector< std::vector<int> > m_aaiImprovedBonusYieldChange;	// added by Trait Workshop: [bonus][yield], empty when not set
	std::vector<CvString> m_aszImprovedBonusYieldChangeTypes;	// as strings until readPass3() (bonuses are loaded after traits)
	std::vector< std::vector<int> > m_aaiImprovedBonusYieldChangeValues;
	int* m_paiHappyYieldPercent;	// added by Trait Workshop: [yield]
	int* m_paiHappyCommercePercent;	// added by Trait Workshop: [commerce]
	int* m_paiHealthyYieldPercent;	// added by Trait Workshop: [yield]
	int* m_paiHealthyCommercePercent;	// added by Trait Workshop: [commerce]
	bool* m_pabRevealBonus;	// added by Trait Workshop: RevealBonuses, [bonus], NULL when not set
	bool* m_pabLockedImprovement;	// added by Trait Workshop: LockedImprovements, [improvement], NULL when not set
	std::vector<CvString> m_aszLockedImprovementTypes;	// as strings until readPass3() (improvements are loaded after traits)
	std::vector<CvString> m_aszRevealBonusTypes;	// as strings until readPass3() (bonuses are loaded after traits)
	bool* m_pabNoTechProcess;	// added by Trait Workshop: NoTechProcesses, [process], NULL when not set
	std::vector<CvString> m_aszNoTechProcessTypes;	// kept for readPass4() (processes are loaded after readPass3())
	bool m_bNoConscriptExperiencePenalty;	// added by Trait Workshop
	bool* m_pabFreeTech;	// added by Trait Workshop: FreeTechs, [tech]
	int* m_paiYieldChange;	// added by Trait Workshop: YieldChanges, [yield]
	int m_iHealthPerReligion;	// added by Trait Workshop
	int* m_paiYieldPerReligion;	// added by Trait Workshop: [yield]
	std::vector<int> m_aiYieldPercentPerReligion;	// added by Trait Workshop: Religion/YieldPercents [yield], empty when not set
	std::vector<int> m_aiFeatureHappinessChange;	// added by Trait Workshop: [feature], empty when not set
	int* m_paiWorldWonderYieldChange;	// added by Trait Workshop: [yield]
	int* m_paiGlobalWorldWonderYieldChange;	// added by Trait Workshop: [yield]
	int* m_paiSpecialistExtraYield;	// added by Trait Workshop: SpecialistExtraYields, [yield]
	int m_iNonStateReligionHappiness;	// added by Trait Workshop
	bool* m_pabTerrainTrade;	// added by Trait Workshop: TerrainTrades, [terrain]
	int m_iNumTimeZones;	// added by Trait Workshop: TimeZones
	int m_iSeaZoneLand;	// added by Trait Workshop: TimeZones/iMinLandPlots
	std::vector<int> m_aiTimeZoneYieldModifiers;	// added by Trait Workshop: TimeZones/YieldModifiers [yield], empty when not set
	std::vector<int> m_aiTimeZoneCommerceModifiers;	// added by Trait Workshop: TimeZones/CommerceModifiers [commerce], empty when not set
	bool m_bFoundInOcean;	// added by Trait Workshop: SeaCities
	int m_iIslandTerrain;	// added by Trait Workshop
	bool m_bIslandHills;	// added by Trait Workshop
	bool m_bNoInlandCities;	// added by Trait Workshop
	std::vector<CityEffect> m_aCityEffects;	// added by Trait Workshop: CityEffects (and the old tags read into it)
	std::vector<TraitHurry> m_aHurrys;	// added by Trait Workshop: Hurrys
	std::vector<CvString> m_aszHurryTypes;	// the HurryType of each item as a string until readPass3() (hurries are loaded after traits)
	std::vector<int> m_aiFreeBonus;	// added by Trait Workshop: FreeBonuses, [bonus], empty when not set
	std::vector<CvString> m_aszFreeBonusTypes;	// as strings until readPass3()
	std::vector<int> m_aiFreeBonusValues;
	std::vector<int> m_aiBonusProductionModifier;	// added by Trait Workshop: [bonus], empty when not set
	std::vector<int> m_aiBonusWonderProductionModifier;	// added by Trait Workshop: bWorldWondersOnly items, [bonus], empty when not set
	std::vector<CvString> m_aszBonusProductionModifierTypes;	// as strings until readPass3()
	std::vector<int> m_aiBonusProductionModifierValues;
	std::vector<int> m_aiBonusProductionModifierWonders;
	int* m_paiCommerceHappiness;	// added by Trait Workshop: CommerceHappinesses, [commerce]
	int* m_paiCommerceHealth;	// added by Trait Workshop: CommerceHealths, [commerce]
	int m_iBaseFreeUnits;	// added by Trait Workshop
	int m_iBaseFreeMilitaryUnits;	// added by Trait Workshop
	int m_iFreeUnitsPopulationPercent;	// added by Trait Workshop
	int m_iFreeMilitaryUnitsPopulationPercent;	// added by Trait Workshop
	int m_iGoldPerUnit;	// added by Trait Workshop
	int m_iGoldPerMilitaryUnit;	// added by Trait Workshop
	int m_iNonMilitaryProductionModifier;	// added by Trait Workshop
	int m_iUnitUpkeepModifier;	// added by Trait Workshop
	int m_iUnitSupplyModifier;	// added by Trait Workshop
	int m_iCorporationMaintenanceModifier;	// added by Trait Workshop
	int m_iMaintenanceModifier;	// added by Trait Workshop
	int m_iMaxConscript;	// added by Trait Workshop
	int m_iConscriptPopulationModifier;	// added by Trait Workshop
	int m_iConscriptMinCityPopulationChange;	// added by Trait Workshop
	int m_iConscriptMinCulturePercentChange;	// added by Trait Workshop
	int m_iConscriptPopAngerChange;	// added by Trait Workshop
	int m_iConscriptAngerLengthPercent;	// added by Trait Workshop
	bool m_bMilitaryFoodProduction;	// added by Trait Workshop
	FoodProductionItems m_kFoodProduction;	// added by Trait Workshop
	int m_iHealRateChange;	// added by Trait Workshop
	std::vector<int> m_aiDomainFreeExperience;	// added by Trait Workshop: [domain], empty when not set
	std::vector<int> m_aiDomainProductionModifier;	// added by Trait Workshop: [domain], empty when not set
	int m_iLargestCityHappiness;	// added by Trait Workshop
	int m_iHappyPerMilitaryUnit;	// added by Trait Workshop
	int m_iFoodKept;	// added by Trait Workshop
	int m_iFoodSharingPercent;	// added by Trait Workshop
	int m_iFoodSharingCappedPercent;	// added by Trait Workshop
	int m_iFoodSharingDeliveryBonus;	// added by Trait Workshop
	bool m_bNoUnhealthyPopulation;	// added by Trait Workshop
	bool m_bBuildingOnlyHealthy;	// added by Trait Workshop
	int m_iCoastalTradeRoutes;	// added by Trait Workshop
	int m_iTradeRouteModifier;	// added by Trait Workshop
	int m_iForeignTradeRouteModifier;	// added by Trait Workshop
	int m_iTradeRouteCulturePercent;	// added by Trait Workshop
	int m_iTradeRouteCultureToCapitalPercent;	// added by Trait Workshop
	bool m_bKeepTradeRoutesDuringWar;	// added by Trait Workshop
	bool m_bTransitTrade;	// TransitTrade (added by Trait Workshop)
	int m_iTransitTradeRoutePercent;
	int m_iTransitTradeMaxGold;
	bool m_bTransitTradeSupplyBonuses;
	int m_iTransitTradeMaxBonuses;
	bool m_bIncomingTradeRoutesPreferred;	// IncomingTradeRoutes (added by Trait Workshop)
	int m_iIncomingTradeRoutePercent;
	int m_iIncomingTradeMaxGold;
	CvExtraTrainedUnitList m_kExtraTrainedUnits;	// added by Trait Workshop
	int m_iAllCityDefense;	// added by Trait Workshop
	int m_iBombardDefense;	// added by Trait Workshop
	int m_iEspionageDefense;	// added by Trait Workshop
	bool m_bStockEspionageBeforeContact;	// added by Trait Workshop
	bool m_bOverseasByLandmass;	// added by Trait Workshop
	std::vector<int> m_aiBuildingHappinessChange;	// added by Trait Workshop: [building class], empty when not set
	std::vector<int> m_aiBuildingHealthChange;	// added by Trait Workshop: [building class], empty when not set
	std::vector< std::vector<int> > m_aaiBuildingEraCommerceChange;	// added by Trait Workshop: BuildingEraChanges, [building class][commerce], empty when not set
	std::vector< std::vector<int> > m_aaiBuildingEraYieldChange;	// added by Trait Workshop: BuildingEraChanges, [building class][yield], empty when not set
	std::vector<int> m_aiNationalWonderMaxChange;	// added by Trait Workshop: [building class], empty when not set
	std::vector<int> m_aiBonusHappinessChange;	// added by Trait Workshop: [bonus], empty when not set
	std::vector<int> m_aiBonusHealthChange;	// added by Trait Workshop: [bonus], empty when not set
	// As strings and values until readPass3() (building classes and bonuses are loaded after traits)
	std::vector<CvString> m_aszBuildingHappinessChangeTypes;
	std::vector<int> m_aiBuildingHappinessChangeValues;
	std::vector<CvString> m_aszBuildingHealthChangeTypes;
	std::vector<int> m_aiBuildingHealthChangeValues;
	std::vector<CvString> m_aszBuildingEraCommerceChangeTypes;	// a list of its own for each: an item can have only one of the two
	std::vector<CvString> m_aszBuildingEraYieldChangeTypes;
	std::vector< std::vector<int> > m_aaiBuildingEraCommerceChangeValues;
	std::vector< std::vector<int> > m_aaiBuildingEraYieldChangeValues;
	std::vector<CvString> m_aszNationalWonderMaxChangeTypes;
	std::vector<int> m_aiNationalWonderMaxChangeValues;
	std::vector<CvString> m_aszBonusHappinessChangeTypes;
	std::vector<int> m_aiBonusHappinessChangeValues;
	std::vector<CvString> m_aszBonusHealthChangeTypes;
	std::vector<int> m_aiBonusHealthChangeValues;
	bool m_bNewCityStateReligion;

	CvString m_szShortDescription;

	// Arrays

	int* m_paiExtraYieldThreshold;
	int* m_paiTradeYieldModifier;
	int* m_paiCommerceChange;
	int* m_paiCommerceModifier;
	int* m_paiYieldModifier;
	int* m_paiSpecialistExtraCommerce;
	int* m_paiUnitCombatFreeExperience;
	int* m_paiUnitCombatProductionModifier;
	int* m_paiUnitCombatUpgradeDiscount;
	bool* m_pabUpgradeAnywhereUnitCombat;
	bool* m_pabUpgradeAnywhereExcludeEnemy;
	std::vector< std::vector<int> > m_aaiTerrainYieldChange;		// [terrain][yield], empty when not set
	std::vector< std::vector<int> > m_aaiTerrainYieldChangePerEra;	// [terrain][yield], empty when not set
	std::vector< std::vector<int> > m_aaiFeatureYieldChange;		// [feature][yield], empty when not set
	std::vector<int> m_aiFeatureProductionChange;		// [feature], empty when not set (added by Trait Workshop)
	std::vector<int> m_aiFeatureGrowthChange;		// [feature], empty when not set (added by Trait Workshop)
	std::vector<int> m_aiFeatureHealthChange;		// [feature], empty when not set (added by Trait Workshop)
	std::vector< std::vector<int> > m_aaiSpecialistYieldChange;		// [specialist][yield], empty when not set (added by Trait Workshop)
	std::vector< std::vector<int> > m_aaiSpecialistCommerceChange;	// [specialist][commerce], empty when not set (added by Trait Workshop)
	std::vector< std::vector<int> > m_aaiImprovementYieldChange;		// [improvement][yield], empty when not set
	CvString m_szCityRadiusCultureLevel;		// read() keeps the type as a string until readPass3()
	std::vector<CvString> m_aszImprovementYieldChangeTypes;		// read() keeps the types as strings until readPass3(),
	std::vector< std::vector<int> > m_aaiImprovementYieldChangeValues;		// because improvements are loaded after traits
	int* m_paiRiverPlotYieldChange;
	int* m_paiRiverEdgeYieldPercent;	// added by Trait Workshop: [yield]
	int m_iLongAqueductRange;	// added by Trait Workshop: Water/LongAqueduct
	CvString m_szLongAqueductBuildingClass;	// as a string until readPass3()
	int m_iLongAqueductBuildingClass;
	int m_iLongAqueductHealthPerPlot;
	bool m_bLongAqueductFreshWater;
	int* m_paiLongAqueductPlotYieldChange;	// [yield]
	int* m_paiLakePlotYieldChange;
	std::vector<CvString> m_aszUniqueUnitClassTypes;		// read(), the classes and units are loaded after the traits
	std::vector<CvString> m_aszUniqueUnitTypes;
	std::vector<CvString> m_aszUniqueBuildingClassTypes;
	std::vector<CvString> m_aszUniqueBuildingTypes;
	std::vector<int> m_aiUniqueUnitClasses;					// readPass3()
	std::vector<int> m_aiUniqueUnits;
	std::vector<int> m_aiUniqueBuildingClasses;
	std::vector<int> m_aiUniqueBuildings;
	std::vector<CvString> m_aszBuildingCostTypes;			// BuildingCosts (added by Trait Workshop), as strings until readPass3()
	std::vector<int> m_aiBuildingCostValues;
	std::vector<int> m_aiBuildingCost;						// [building], empty when the trait has none
	int* m_paiAngryYieldChange;
	int* m_paiAngryCommerceChange;
	int* m_paiUnhealthyYieldChange;
	int* m_paiUnhealthyCommerceChange;

	bool* m_pabFreePromotion;
	bool* m_pabMaintainFeatures;
	int* m_paiFeatureRoute;							// FeatureRoutes: the route type of each feature (NO_ROUTE: none)
	std::vector<int> m_aiFeatureRouteFeatures;		// read() keeps the route types as strings until readPass3()
	std::vector<CvString> m_aszFeatureRouteTypes;
	std::vector<int> m_aiTerritoryRoute;			// TerritoryRoutes: the route type of each terrain, empty when none (added by Trait Workshop)
	std::vector<int> m_aiTerritoryRouteTerrains;	// read() keeps the route types as strings until readPass3()
	std::vector<CvString> m_aszTerritoryRouteTypes;
	bool m_bIgnoreBuildingObsolescence;
	bool* m_pabNoObsoleteBuildingClass;				// NULL when not set
	bool* m_pabNoObsoleteSpecialBuilding;			// NULL when not set
	bool m_bIgnoreBonusObsolescence;
	bool* m_pabNoObsoleteBonus;					// NULL when not set
	std::vector<CvString> m_aszNoObsoleteBonusTypes;	// as strings until readPass3(): the bonuses are loaded after the traits
	std::vector<CvString> m_aszNoObsoleteBuildingClassTypes;	// read() keeps the types as strings until readPass3(),
	std::vector<CvString> m_aszNoObsoleteSpecialBuildingTypes;	// because building classes are loaded after traits
	CvString m_aszPythonHook[NUM_TRAIT_PYHOOK_TYPES];
	bool m_abAbility[NUM_TRAIT_ABILITY_TYPES];	// added by Trait Workshop: Abilities
	int m_aiDomainExtraMoves[NUM_DOMAIN_TYPES];	// added by Trait Workshop: Abilities/DomainExtraMoves
	bool m_abCommerceFlexible[NUM_COMMERCE_TYPES];	// added by Trait Workshop: Abilities/CommerceFlexible
	int m_iFeatureProductionModifier;	// added by Trait Workshop: Abilities/iFeatureProductionModifier
	bool m_abCivicRule[NUM_TRAIT_CIVIC_RULE_TYPES];	// added by Trait Workshop: CivicRules
	int m_aiRuleChanges[NUM_TRAIT_RULE_TYPES];	// added by Trait Workshop: RuleChanges
	int m_iAnarchyModifier;	// added by Trait Workshop: BuildingEffects/iAnarchyModifier
	int m_iHurryAngerModifier;	// added by Trait Workshop: BuildingEffects/iHurryAngerModifier
	int m_iAirUnitCapacity;	// added by Trait Workshop: BuildingEffects/iAirUnitCapacity
	int m_iAirlift;	// added by Trait Workshop: BuildingEffects/iAirlift
	int m_iAirliftRange;	// added by Trait Workshop: BuildingEffects/Airlift, down to m_iAirliftOceanTech
	CityCondition m_kAirliftCityCondition;
	bool m_bAirliftNoOcean;
	CvString m_szAirliftText;
	CvString m_szAirliftHelp;
	CvString m_szAirliftButton;
	int m_iAirliftOceanTech;
	bool m_bAllowsNukes;	// added by Trait Workshop: BuildingEffects/bAllowsNukes
	bool m_bNukeImmuneBuildings;	// added by Trait Workshop: BuildingEffects/bNukeImmuneBuildings
	int* m_paiGlobalSeaPlotYieldChange;	// added by Trait Workshop: BuildingEffects/GlobalSeaPlotYieldChanges
	int m_iGlobalSpaceProductionModifier;	// added by Trait Workshop: BuildingEffects/iGlobalSpaceProductionModifier
	int m_iLaunchDelayPercent;	// added by Trait Workshop: Spaceship/iLaunchDelayPercent
	int m_iLaunchSuccessChange;	// added by Trait Workshop: Spaceship/iLaunchSuccessChange
	CvActionList m_kActions;		// added by Trait Workshop
	bool m_bActionProgressScreen;	// added by Trait Workshop
	std::vector<ConditionalFreeTrait> m_aConditionalFreeTraits;
	std::vector<CvString> m_aszConditionalFreeTraitTypes;	// read() keeps the types as strings until readPass3() (traits
														// after this one, civics): 5 per item (trait, state religion, eras, civic)
	bool* m_pabFreePromotionUnitCombat;

	std::vector< std::vector<bool> > m_aabFreePromotionSetPromotion;		// [set][promotion]
	std::vector< std::vector<bool> > m_aabFreePromotionSetUnitCombat;		// [set][unit combat]
	std::vector< std::vector<int> > m_aaiFreePromotionSetUnitClasses;	// [set] FreePromotionUnitClasses (added by Trait Workshop)
	std::vector<bool> m_abFreePromotionSetNoUnitCombat;				// [set] bFreePromotionNoUnitCombat
	std::vector<bool> m_abFreePromotionSetAllUnitCombats;			// [set] bFreePromotionAllUnitCombats (added by Trait Workshop)
	std::vector< std::vector<int> > m_aaiFreePromotionSetDomains;		// [set] FreePromotionDomains (empty: any)
	std::vector<bool> m_abFreePromotionSetExistingUnits;	// [set] bFreePromotionExistingUnits (added by Trait Workshop)

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvCursorInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvCursorInfo : public CvInfoBase
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	CvCursorInfo();
	virtual ~CvCursorInfo();

	DllExport const TCHAR* getPath();				// Exposed to Python
	void setPath(const TCHAR* szVal);			

	bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------
protected:

	CvString m_szPath;

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvThroneRoomCamera
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvThroneRoomCamera : public CvInfoBase
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	CvThroneRoomCamera();
	virtual ~CvThroneRoomCamera();

	DllExport const TCHAR* getFileName();
	void setFileName(const TCHAR* szVal);			

	bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------
protected:

	CvString m_szFileName;
};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvThroneRoomInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvThroneRoomInfo : public CvInfoBase
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	DllExport CvThroneRoomInfo();
	DllExport virtual ~CvThroneRoomInfo();

	DllExport const TCHAR* getEvent();
	DllExport void setEvent(const TCHAR* szVal);			
	DllExport const TCHAR* getNodeName();
	DllExport void setNodeName(const TCHAR* szVal);			
	DllExport int getFromState();
	DllExport void setFromState(int iVal);			
	DllExport int getToState();
	DllExport void setToState(int iVal);			
	DllExport int getAnimation();
	DllExport void setAnimation(int iVal);			

	bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------
protected:

	int m_iFromState;
	int m_iToState;
	int m_iAnimation;
	CvString m_szEvent;
	CvString m_szNodeName;

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvThroneRoomStyleInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvThroneRoomStyleInfo : public CvInfoBase
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	DllExport CvThroneRoomStyleInfo();
	DllExport virtual ~CvThroneRoomStyleInfo();

	DllExport const TCHAR* getArtStyleType();
	DllExport void setArtStyleType(const TCHAR* szVal);	
	DllExport const TCHAR* getEraType();
	DllExport void setEraType(const TCHAR* szVal);	
	DllExport const TCHAR* getFileName();
	DllExport void setFileName(const TCHAR* szVal);	

	bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------
protected:

	CvString m_szArtStyleType;
	CvString m_szEraType;
	CvString m_szFileName;
	std::vector<CvString> m_aNodeNames;
	std::vector<CvString> m_aTextureNames;
};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvSlideShowInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvSlideShowInfo : public CvInfoBase
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	DllExport CvSlideShowInfo();
	DllExport virtual ~CvSlideShowInfo();

	DllExport const TCHAR* getPath();
	DllExport void setPath(const TCHAR* szVal);			
	DllExport const TCHAR* getTransitionType();
	DllExport void setTransitionType(const TCHAR* szVal);			
	DllExport float getStartTime();
	DllExport void setStartTime(float fVal);			

	bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------
protected:

	float m_fStartTime;
	CvString m_szPath;
	CvString m_szTransitionType;

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvSlideShowRandomInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvSlideShowRandomInfo : public CvInfoBase
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	DllExport CvSlideShowRandomInfo();
	DllExport virtual ~CvSlideShowRandomInfo();

	DllExport const TCHAR* getPath();
	DllExport void setPath(const TCHAR* szVal);

	bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------
protected:

	CvString m_szPath;
};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvWorldPickerInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvWorldPickerInfo : public CvInfoBase
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	DllExport CvWorldPickerInfo();
	DllExport virtual ~CvWorldPickerInfo();

	DllExport const TCHAR* getMapName();
	DllExport void setMapName(const TCHAR* szVal);
	DllExport const TCHAR* getModelFile();
	DllExport void setModelFile(const TCHAR* szVal);	
	DllExport int getNumSizes();
	DllExport float getSize(int index);
	DllExport int getNumClimates();
	DllExport const TCHAR* getClimatePath(int index);
	DllExport int getNumWaterLevelDecals();
	DllExport const TCHAR* getWaterLevelDecalPath(int index);
	DllExport int getNumWaterLevelGloss();
	DllExport const TCHAR* getWaterLevelGlossPath(int index);

	bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------
protected:

	CvString m_szMapName;
	CvString m_szModelFile;
	std::vector<float> m_aSizes;
	std::vector<CvString> m_aClimates;
	std::vector<CvString> m_aWaterLevelDecals;
	std::vector<CvString> m_aWaterLevelGloss;
};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvSpaceShipInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvSpaceShipInfo : public CvInfoBase
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	DllExport CvSpaceShipInfo();
	DllExport virtual ~CvSpaceShipInfo();

	DllExport const TCHAR* getNodeName();
	DllExport void setNodeName(const TCHAR* szVal);
	DllExport const TCHAR* getProjectName();
	DllExport void setProjectName(const TCHAR* szVal);
	DllExport ProjectTypes getProjectType();
	DllExport AxisTypes getCameraUpAxis();
	DllExport SpaceShipInfoTypes getSpaceShipInfoType();
	DllExport int getPartNumber();
	DllExport int getArtType();
	DllExport int getEventCode();

	bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------
protected:

	CvString m_szNodeName;
	CvString m_szProjectName;
	ProjectTypes m_eProjectType;
	AxisTypes m_eCameraUpAxis;
	int m_iPartNumber;
	int m_iArtType;
	int m_iEventCode;
	SpaceShipInfoTypes m_eSpaceShipInfoType;
};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvAnimationInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
typedef std::vector<std::pair<int,float> > CvAnimationPathDefinition;
typedef std::pair<int,int >			CvAnimationCategoryDefinition;

class CvAnimationPathInfo : public CvInfoBase
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
	public:

		DllExport CvAnimationPathInfo();
		DllExport virtual ~CvAnimationPathInfo();

		DllExport int getPathCategory( int i );
		DllExport float getPathParameter( int i );
		DllExport int getNumPathDefinitions();
		DllExport CvAnimationPathDefinition * getPath( );
		DllExport bool isMissionPath() const;

		bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PRIVATE MEMBER VARIABLES---------------------------------
	private:

		CvAnimationPathDefinition 	m_vctPathDefinition;	//!< Animation path definitions, pair(category,param).
		bool						m_bMissionPath;			//!< True if this animation is used in missions
};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvAnimationInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvAnimationCategoryInfo : public CvInfoBase
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
	public:

		DllExport CvAnimationCategoryInfo();
		DllExport virtual ~CvAnimationCategoryInfo();

		DllExport int getCategoryBaseID( );
		DllExport int getCategoryDefaultTo( );

		bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PRIVATE MEMBER VARIABLES---------------------------------
	private:

		CvAnimationCategoryDefinition	m_kCategory;		//!< The pair(base IDs, default categories) defining the animation categories
		CvString						m_szDefaultTo;		//!< Holds the default to parameter, until all categories are read
};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvEntityEventInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvEntityEventInfo : public CvInfoBase
{
		//---------------------------------------PUBLIC INTERFACE---------------------------------
	public:

		DllExport CvEntityEventInfo();
		DllExport virtual ~CvEntityEventInfo();

		bool read(CvXMLLoadUtility* pXML);

		DllExport AnimationPathTypes getAnimationPathType(int iIndex = 0) const;
		DllExport EffectTypes getEffectType(int iIndex = 0) const;
		DllExport int getAnimationPathCount() const;
		DllExport int getEffectTypeCount() const;

		DllExport bool getUpdateFormation() const;

		//---------------------------------------PRIVATE MEMBER VARIABLES---------------------------------
	private:

		std::vector<AnimationPathTypes>	m_vctAnimationPathType;
		std::vector<EffectTypes>		m_vctEffectTypes;
		bool							m_bUpdateFormation;
};

// The below classes are for the ArtFile Management
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  classes : CvArtInfos
//
// This is also an abstract BASE class
//
//  DESC:  Used to store data from Art\Civ4ArtDefines.xml
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvAssetInfoBase : public CvInfoBase
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	DllExport CvAssetInfoBase()  {}
	DllExport virtual ~CvAssetInfoBase() {}

	DllExport const TCHAR* getTag() const;				// Exposed to Python
	DllExport void setTag(const TCHAR* szDesc);				// Exposed to Python
	
	DllExport const TCHAR* getPath() const;				// Exposed to Python
	DllExport void setPath(const TCHAR* szDesc);				// Exposed to Python

	bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------
protected:

	CvString m_szPath;

};

class CvArtInfoAsset : 	public CvAssetInfoBase
{
public:

	DllExport CvArtInfoAsset() {}
	DllExport virtual ~CvArtInfoAsset() {}

	DllExport const TCHAR* getNIF() const;				// Exposed to Python
	DllExport const TCHAR* getKFM() const;				// Exposed to Python
	
	DllExport void setNIF(const TCHAR* szDesc);				// Exposed to Python
	DllExport void setKFM(const TCHAR* szDesc);				// Exposed to Python

	bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------
protected:

	CvString m_szKFM;
	CvString m_szNIF;
};

//
//////////////////////////////////////////////////////////////////////////
// Another base class
//////////////////////////////////////////////////////////////////////////

class CvArtInfoScalableAsset : 
	public CvArtInfoAsset,
	public CvScalableInfo
{
public:

	bool read(CvXMLLoadUtility* pXML);

};

// todoJS: Remove empty classes if additional items are not added

class CvArtInfoInterface : 	public CvArtInfoAsset
{
public:

	DllExport CvArtInfoInterface() {}
	DllExport virtual ~CvArtInfoInterface() {}

};

class CvArtInfoMisc : 	public CvArtInfoScalableAsset
{
public:

	DllExport CvArtInfoMisc() {}
	DllExport virtual ~CvArtInfoMisc() {}

};

class CvArtInfoMovie : 	public CvArtInfoAsset
{
public:

	DllExport CvArtInfoMovie() {}
	DllExport virtual ~CvArtInfoMovie() {}

};

class CvArtInfoUnit : public CvArtInfoScalableAsset
{
public:

	DllExport CvArtInfoUnit();
	DllExport virtual ~CvArtInfoUnit();

	DllExport bool getActAsRanged() const;
	DllExport bool getActAsLand() const;
	DllExport bool getActAsAir() const;

	DllExport const TCHAR* getShaderNIF() const;
	DllExport void setShaderNIF(const TCHAR* szDesc);

	DllExport const TCHAR* getShadowNIF() const;
	DllExport float getShadowScale() const;
	DllExport const TCHAR* getShadowAttachNode() const;
	DllExport int getDamageStates() const;

	DllExport const TCHAR* getTrailTexture() const;
	DllExport float getTrailWidth() const;
	DllExport float getTrailLength() const;
	DllExport float getTrailTaper() const;
	DllExport float getTrailFadeStarTime() const;
	DllExport float getTrailFadeFalloff() const;

	DllExport float getBattleDistance() const;
	DllExport float getRangedDeathTime() const;
	DllExport float getExchangeAngle() const;
	DllExport bool getCombatExempt() const;
	DllExport bool getSmoothMove() const;
	DllExport float getAngleInterpRate() const;
	DllExport float getBankRate() const;

	bool read(CvXMLLoadUtility* pXML);

	DllExport const TCHAR* getTrainSound() const;
	DllExport void setTrainSound(const TCHAR* szVal);
	DllExport int getRunLoopSoundTag() const;
	DllExport int getRunEndSoundTag() const;
	DllExport int getPatrolSoundTag() const;
	DllExport int getSelectionSoundScriptId() const;
	DllExport int getActionSoundScriptId() const;

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------
protected:
	CvString m_szShaderNIF;		//!< The NIF used if the graphics card supports shaders
	CvString m_szShadowNIF;		//!< The shadow blob NIF to use for the unit
	CvString m_szShadowAttach;	//!< The name of the node to which the shadow takes its x,y position

	float m_fShadowScale;		//!< the scale of the unit's shadow.

	int m_iDamageStates;		//!< The maximum number of damage states this unit type supports
	bool m_bActAsRanged;		//!< true if the unit acts as a ranged unit in combat (but may or may not be actually a ranged unit)
	bool m_bActAsLand;
	bool m_bActAsAir;
	bool m_bCombatExempt;		//!< true if the unit is 'exempt' from combat - ie. it just flees instead of dying
	bool m_bSmoothMove;			//!< true if the unit should do non-linear interpolation for moves

	CvString m_szTrailTexture;	//!< The trail texture of the unit
	float m_fTrailWidth;		//!< The width of the trail
	float m_fTrailLength;		//!< The length of the trail
	float m_fTrailTaper;		//!< Tapering of the trail
	float m_fTrailFadeStartTime;//!< Time after which the trail starts to fade
	float m_fTrailFadeFalloff;	//!< Speed at which the fade happens

	float m_fBattleDistance;	//!< The preferred attack distance of this unit (1.0 == plot size)
	float m_fRangedDeathTime;	//!< The offset from firing in which an opponent should die
	float m_fExchangeAngle;		//!< The angle at which the unit does combat.
	float m_fAngleInterRate;	//!< The rate at which the units' angle interpolates
	float m_fBankRate;

	CvString m_szTrainSound;
	int m_iRunLoopSoundTag;
	int m_iRunEndSoundTag;
	int m_iPatrolSoundTag;
	int m_iSelectionSoundScriptId;
	int m_iActionSoundScriptId;
};

class CvArtInfoBuilding : public CvArtInfoScalableAsset
{
public:

	DllExport CvArtInfoBuilding();
	DllExport virtual ~CvArtInfoBuilding();

	DllExport bool isAnimated() const;				// Exposed to Python
	DllExport const TCHAR* getLSystemName() const;

	bool read(CvXMLLoadUtility* pXML);

protected:

	bool m_bAnimated;
	CvString m_szLSystemName;

};

class CvArtInfoCivilization : public CvArtInfoAsset
{
public:

	DllExport CvArtInfoCivilization();
	DllExport virtual ~CvArtInfoCivilization();

	DllExport bool isWhiteFlag() const;				// Exposed to Python

	bool read(CvXMLLoadUtility* pXML);

protected:

	bool m_bWhiteFlag;

};

class CvArtInfoLeaderhead : public CvArtInfoAsset
{
public:

	DllExport CvArtInfoLeaderhead() {}
	DllExport virtual ~CvArtInfoLeaderhead() {}

	DllExport const TCHAR* getNoShaderNIF() const;
	DllExport void setNoShaderNIF(const TCHAR* szNIF);
	DllExport const TCHAR* getBackgroundKFM() const;
	DllExport void setBackgroundKFM( const TCHAR* szKFM);

	bool read(CvXMLLoadUtility* pXML);

protected:

	CvString m_szNoShaderNIF;
	CvString m_szBackgroundKFM;
};

class CvArtInfoBonus : public CvArtInfoScalableAsset
{
public:
	DllExport CvArtInfoBonus();
	DllExport virtual ~CvArtInfoBonus() {}

	DllExport int getFontButtonIndex() const;

	DllExport const TCHAR* getShaderNIF() const;
	DllExport void setShaderNIF(const TCHAR* szDesc);

	bool read(CvXMLLoadUtility* pXML);

protected:
	CvString m_szShaderNIF;		//!< The NIF used if the graphics card supports shaders
	int m_iFontButtonIndex;
};

class CvArtInfoImprovement : public CvArtInfoScalableAsset 
{
public:

	DllExport CvArtInfoImprovement();
	DllExport virtual ~CvArtInfoImprovement();

	DllExport const TCHAR* getShaderNIF() const;
	DllExport void setShaderNIF(const TCHAR* szDesc);

	DllExport bool isExtraAnimations() const;				// Exposed to Python

	bool read(CvXMLLoadUtility* pXML);

protected:
	CvString m_szShaderNIF;		//!< The NIF used if the graphics card supports shaders

	bool m_bExtraAnimations;

};

typedef std::vector<std::pair<int, int> > CvTextureBlendSlotList;

class CvArtInfoTerrain : public CvArtInfoAsset
{
public:

	DllExport CvArtInfoTerrain();
	DllExport virtual ~CvArtInfoTerrain();

	DllExport const TCHAR* getBaseTexture();			
	DllExport void setBaseTexture(const TCHAR* szTmp );			
	DllExport const TCHAR* getGridTexture();			
	DllExport void setGridTexture(const TCHAR* szTmp );			
	DllExport const TCHAR* getDetailTexture();			
	DllExport void setDetailTexture(const TCHAR* szTmp);
	DllExport int getLayerOrder();
	DllExport bool useAlphaShader();
	DllExport CvTextureBlendSlotList &getBlendList(int blendMask);

	bool read(CvXMLLoadUtility* pXML);

protected:

	CvString m_szDetailTexture;				//!< Detail texture associated with the Terrain base texture
	CvString m_szGridTexture;

	int m_iLayerOrder;									//!< Layering order of texture
	bool m_bAlphaShader;						
	int m_numTextureBlends;						//!< number to blend textures. 
	CvTextureBlendSlotList  **m_pTextureSlots;	//!< Array of Textureslots per blend tile
};

class CvArtInfoFeature : public CvArtInfoScalableAsset
{
public:

	DllExport CvArtInfoFeature();
	DllExport virtual ~CvArtInfoFeature();

	DllExport bool isAnimated() const;				// Exposed to Python
	DllExport bool isRiverArt() const;				// Exposed to Python
	DllExport TileArtTypes getTileArtType() const;	
	DllExport LightTypes getLightType() const;

	bool read(CvXMLLoadUtility* pXML);

	class FeatureArtModel
	{
	public:
		FeatureArtModel(const CvString &modelFile, RotationTypes rotation)
		{
			m_szModelFile = modelFile;
			m_eRotation = rotation;
		}

		const CvString &getModelFile() const
		{
			return m_szModelFile;
		}

		RotationTypes getRotation() const
		{
			return m_eRotation;
		}

	private:
		CvString m_szModelFile;
		RotationTypes m_eRotation;
	};

	class FeatureArtPiece
	{
	public:
		FeatureArtPiece(int connectionMask)
		{
			m_iConnectionMask = connectionMask;
		}

		int getConnectionMask() const
		{
			return m_iConnectionMask;
		}

		int getNumArtModels() const
		{
			return m_aArtModels.size();
		}

		const FeatureArtModel &getArtModel(int index) const
		{
			FAssertMsg((index >= 0) && (index < (int) m_aArtModels.size()), "[Jason] Invalid feature model file index.");
			return m_aArtModels[index];
		}

	private:
		std::vector<FeatureArtModel> m_aArtModels;
		int m_iConnectionMask;

		friend CvArtInfoFeature;
	};

	class FeatureDummyNode
	{
	public:
		FeatureDummyNode(const CvString &tagName, const CvString &nodeName)
		{
			m_szTag = tagName;
			m_szName = nodeName;
		}

		const CvString getTagName() const
		{
			return m_szTag;
		}

		const CvString getNodeName() const
		{
			return m_szName;
		}

	private:
		CvString m_szTag;
		CvString m_szName;
	};

	class FeatureVariety
	{
	public:
		FeatureVariety()
		{
		}

		const CvString &getVarietyButton() const
		{
			return m_szVarietyButton;
		}

		const FeatureArtPiece &getFeatureArtPiece(int index) const
		{
			FAssertMsg((index >= 0) && (index < (int) m_aFeatureArtPieces.size()), "[Jason] Invalid feature art index.");
			return m_aFeatureArtPieces[index];
		}

		const FeatureArtPiece &getFeatureArtPieceFromConnectionMask(int connectionMask) const
		{
			for(int i=0;i<(int)m_aFeatureArtPieces.size();i++)
				if(m_aFeatureArtPieces[i].getConnectionMask() == connectionMask)
					return m_aFeatureArtPieces[i];

			FAssertMsg(false, "[Jason] Failed to find feature art piece with valid connection mask.");
			return m_aFeatureArtPieces[0];
		}

		const CvString getFeatureDummyNodeName(const CvString &tagName) const
		{
			for(int i=0;i<(int)m_aFeatureDummyNodes.size();i++)
			{
				if(m_aFeatureDummyNodes[i].getTagName().CompareNoCase(tagName) == 0)
					return m_aFeatureDummyNodes[i].getNodeName();
			}

			FAssertMsg(false, "[Jason] Failed to find dummy tag name.");
			return "";
		}

		const CvString getFeatureDummyTag(const CvString &nodeName) const
		{
			for(int i=0;i<(int)m_aFeatureDummyNodes.size();i++)
			{
				if(m_aFeatureDummyNodes[i].getNodeName().CompareNoCase(nodeName) == 0)
					return m_aFeatureDummyNodes[i].getTagName();
			}

			return "";
		}

		FeatureArtPiece &createFeatureArtPieceFromConnectionMask(int connectionMask)
		{
			for(int i=0;i<(int)m_aFeatureArtPieces.size();i++)
				if(m_aFeatureArtPieces[i].getConnectionMask() == connectionMask)
					return m_aFeatureArtPieces[i];

			m_aFeatureArtPieces.push_back(FeatureArtPiece(connectionMask));
			return m_aFeatureArtPieces.back();
		}

		void createFeatureDummyNode(const CvString &tagName, const CvString &nodeName)
		{
			m_aFeatureDummyNodes.push_back(FeatureDummyNode(tagName, nodeName));
		}

	private:
		std::vector<FeatureArtPiece> m_aFeatureArtPieces;
		std::vector<FeatureDummyNode> m_aFeatureDummyNodes;
		CvString m_szVarietyButton;

		friend CvArtInfoFeature;
	};

	DllExport const FeatureVariety &getVariety(int index) const;
	DllExport int getNumVarieties() const;
	DllExport std::string getFeatureDummyNodeName(int variety, std::string tagName);

protected:

	int getConnectionMaskFromString(const CvString &connectionString);
	int getRotatedConnectionMask(int connectionMask, RotationTypes rotation);

	bool m_bAnimated;
	bool m_bRiverArt;
	TileArtTypes m_eTileArtType;
	LightTypes m_eLightType;
	std::vector<FeatureVariety> m_aFeatureVarieties;
};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvEmphasizeInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvEmphasizeInfo :
	public CvInfoBase
{
//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	CvEmphasizeInfo();
	virtual ~CvEmphasizeInfo();

	bool isAvoidGrowth() const;				// Exposed to Python
	bool isGreatPeople() const;				// Exposed to Python

	// Arrays

	int getYieldChange(int i) const;				// Exposed to Python
	int getCommerceChange(int i) const;				// Exposed to Python

	bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------
protected:

	bool m_bAvoidGrowth;
	bool m_bGreatPeople;

	// Arrays

	int* m_piYieldModifiers;
	int* m_piCommerceModifiers;

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvUpkeepInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvUpkeepInfo :
	public CvInfoBase
{
//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	CvUpkeepInfo();
	virtual ~CvUpkeepInfo();

	int getPopulationPercent() const;			//	Exposed to Python
	int getCityPercent() const;						//	Exposed to Python

	bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------
protected:

	int m_iPopulationPercent;
	int m_iCityPercent;			

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvCultureLevelInfo
//
//  DESC:   
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvCultureLevelInfo :
	public CvInfoBase
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	CvCultureLevelInfo();
	virtual ~CvCultureLevelInfo();

	int getCityDefenseModifier() const;		//	Exposed to Python

	int getSpeedThreshold(int i) const;		//	Exposed to Python

	bool read(CvXMLLoadUtility* pXML);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------
protected:

	int m_iCityDefenseModifier;

	int* m_paiSpeedThreshold;

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvEraInfo
//
//  DESC:   Used to manage different types of Art Styles
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvEraInfo : 
	public CvInfoBase
{
public:

	CvEraInfo();
	virtual ~CvEraInfo();

	int getStartingUnitMultiplier() const;		//	Exposed to Python
	int getStartingDefenseUnits() const;			//	Exposed to Python
	int getStartingWorkerUnits() const;				//	Exposed to Python
	int getStartingExploreUnits() const;			//	Exposed to Python
	int getAdvancedStartPoints() const;					//	Exposed to Python
	int getStartingGold() const;					//	Exposed to Python
	int getFreePopulation() const;				//	Exposed to Python
	int getStartPercent() const;					//	Exposed to Python
	int getGrowthPercent() const;					//	Exposed to Python
	int getTrainPercent() const;					//	Exposed to Python
	int getConstructPercent() const;			//	Exposed to Python
	int getCreatePercent() const;					//	Exposed to Python
	int getResearchPercent() const;				//	Exposed to Python
	int getBuildPercent() const;					//	Exposed to Python
	int getImprovementPercent() const;		//	Exposed to Python
	int getGreatPeoplePercent() const;		//	Exposed to Python
	int getAnarchyPercent() const;				//	Exposed to Python
	int getEventChancePerTurn() const;				//	Exposed to Python
	int getSoundtrackSpace() const;				//	Exposed to Python
	int getNumSoundtracks() const;				//	Exposed to Python
	const TCHAR* getAudioUnitVictoryScript() const;				//	Exposed to Python
	const TCHAR* getAudioUnitDefeatScript() const;				//	Exposed to Python

	bool isNoGoodies() const;					//	Exposed to Python
	bool isNoAnimals() const;					//	Exposed to Python
	bool isNoBarbUnits() const;				//	Exposed to Python
	bool isNoBarbCities() const;			//	Exposed to Python
	bool isFirstSoundtrackFirst() const;			//	Exposed to Python

	// Arrays

	int getSoundtracks(int i) const;			
	int getCitySoundscapeSciptId(int i) const;			

	bool read(CvXMLLoadUtility* pXML);

protected:

	int m_iStartingUnitMultiplier;
	int m_iStartingDefenseUnits;
	int m_iStartingWorkerUnits;
	int m_iStartingExploreUnits;
	int m_iAdvancedStartPoints;
	int m_iStartingGold;
	int m_iFreePopulation;
	int m_iStartPercent;
	int m_iGrowthPercent;
	int m_iTrainPercent;
	int m_iConstructPercent;
	int m_iCreatePercent;
	int m_iResearchPercent;
	int m_iBuildPercent;
	int m_iImprovementPercent;
	int m_iGreatPeoplePercent;
	int m_iAnarchyPercent;
	int m_iEventChancePerTurn;
	int m_iSoundtrackSpace;
	int m_iNumSoundtracks;
	CvString m_szAudioUnitVictoryScript;
	CvString m_szAudioUnitDefeatScript;

	bool m_bNoGoodies;
	bool m_bNoAnimals;
	bool m_bNoBarbUnits;
	bool m_bNoBarbCities;
	bool m_bFirstSoundtrackFirst;

	// Arrays

	int* m_paiSoundtracks;
	int* m_paiCitySoundscapeSciptIds;

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvColorInfo
//
//  DESC:   Used to manage different types of Art Styles
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvColorInfo : 
	public CvInfoBase
{
public:

	DllExport CvColorInfo();
	DllExport virtual ~CvColorInfo();

	DllExport const NiColorA& getColor() const;			
	
	bool read(CvXMLLoadUtility* pXML);

protected:

	NiColorA m_Color;

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvPlayerColorInfo (ADD to Python)
//
//  DESC:   Used to manage different types of Art Styles
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvPlayerColorInfo : 
	public CvInfoBase
{
public:

	DllExport CvPlayerColorInfo();
	DllExport virtual ~CvPlayerColorInfo();

	DllExport int getColorTypePrimary() const;			
	DllExport int getColorTypeSecondary() const;			
	DllExport int getTextColorType() const;			

	bool read(CvXMLLoadUtility* pXML);

protected:

	int m_iColorTypePrimary;
	int m_iColorTypeSecondary;
	int m_iTextColorType;

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvLandscapeInfo
//
//  Purpose:	This info acts as the Civ4Terrain.ini and is initialize in CvXmlLoadUtility with the infos in
//					XML/Terrain/TerrainSettings.xml
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvLandscapeInfo :
	public CvInfoBase
{
	public:

		DllExport CvLandscapeInfo();
		DllExport virtual ~CvLandscapeInfo() {}

		DllExport int getFogR() const;
		DllExport int getFogG() const;
		DllExport int getFogB() const;
		DllExport int getHorizontalGameCell() const;
		DllExport int getVerticalGameCell() const;
		DllExport int getPlotsPerCellX() const;
		DllExport int getPlotsPerCellY() const;
		DllExport int getHorizontalVertCnt() const;
		DllExport int getVerticalVertCnt() const;
		DllExport int getWaterHeight() const;

		DllExport float getTextureScaleX() const;			
		DllExport float getTextureScaleY() const;			
		DllExport float getZScale() const;			

		DllExport bool isUseTerrainShader() const;			
		DllExport bool isUseLightmap() const;			
		DllExport bool isRandomMap() const;		
		DllExport float getPeakScale() const;
		DllExport float getHillScale() const;

		DllExport const TCHAR* getSkyArt();			
		DllExport void setSkyArt(const TCHAR* szPath);			
		DllExport const TCHAR* getHeightMap();			
		DllExport void setHeightMap(const TCHAR* szPath);			
		DllExport const TCHAR* getTerrainMap();			
		DllExport void setTerrainMap(const TCHAR* szPath);			
		DllExport const TCHAR* getNormalMap();			
		DllExport void setNormalMap(const TCHAR* szPath);			
		DllExport const TCHAR* getBlendMap();			
		DllExport void setBlendMap(const TCHAR* szPath);			

		bool read(CvXMLLoadUtility* pXML);

	protected:

		int m_iFogR;
		int m_iFogG;
		int m_iFogB;
		int m_iHorizontalGameCell;
		int m_iVerticalGameCell;
		int m_iPlotsPerCellX;
		int m_iPlotsPerCellY;
		int m_iHorizontalVertCnt;
		int m_iVerticalVertCnt;
		int m_iWaterHeight;

		float m_fTextureScaleX;
		float m_fTextureScaleY;
		float m_fZScale;

		float m_fPeakScale;
		float m_fHillScale;

		bool m_bUseTerrainShader;
		bool m_bUseLightmap;
		bool m_bRandomMap;

		CvString m_szSkyArt;
		CvString m_szHeightMap;
		CvString m_szTerrainMap;
		CvString m_szNormalMap;
		CvString m_szBlendMap;

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvGameText
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvGameText : public CvInfoBase
{
public:
	DllExport CvGameText();

	const wchar* getText() const;
	void setText(const wchar* szText);

	// for Python
	std::wstring pyGetText() const { return getText(); }

	void setGender(const wchar* szGender) { m_szGender = szGender;	}
	const wchar* getGender() const { return m_szGender; }

	void setPlural(const wchar* szPlural) { m_szPlural = szPlural; }
	const wchar* getPlural() const { return m_szPlural; }

	DllExport int getNumLanguages() const; // not static for Python access
	DllExport void setNumLanguages(int iNum); // not static for Python access

	bool read(CvXMLLoadUtility* pXML);

protected:

	CvWString m_szText;
	CvWString m_szGender;
	CvWString m_szPlural;

	static int NUM_LANGUAGES;
};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvDiplomacyTextInfo
//
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvDiplomacyTextInfo :	public CvInfoBase
{
	friend class CvXMLLoadUtility;		// so it can access private vars to initialize the class
public:
	struct Response 
	{
		DllExport Response() : 
			m_iNumDiplomacyText(0), 
			m_pbCivilizationTypes(NULL), 
			m_pbLeaderHeadTypes(NULL), 
			m_pbAttitudeTypes(NULL), 
			m_pbDiplomacyPowerTypes(NULL), 
			m_paszDiplomacyText(NULL)
		{
		}

		DllExport virtual ~Response ()
		{
			SAFE_DELETE_ARRAY(m_pbCivilizationTypes);
			SAFE_DELETE_ARRAY(m_pbLeaderHeadTypes);
			SAFE_DELETE_ARRAY(m_pbAttitudeTypes);
			SAFE_DELETE_ARRAY(m_pbDiplomacyPowerTypes);
			SAFE_DELETE_ARRAY(m_paszDiplomacyText);
		}
		
		void read(FDataStreamBase* stream);
		void write(FDataStreamBase* stream);
		
		int m_iNumDiplomacyText;
		bool* m_pbCivilizationTypes;
		bool* m_pbLeaderHeadTypes;
		bool* m_pbAttitudeTypes;
		bool* m_pbDiplomacyPowerTypes;
		CvString* m_paszDiplomacyText;	// needs to be public for xml load assignment
	};

	DllExport CvDiplomacyTextInfo();
	DllExport virtual ~CvDiplomacyTextInfo() { uninit(); }	// free memory - MT

	// note - Response member vars allocated by CvXmlLoadUtility  
	DllExport void init(int iNum);			
	DllExport void uninit();			

	DllExport const Response& getResponse(int iNum) const { return m_pResponses[iNum]; }	// Exposed to Python
	DllExport int getNumResponses() const;															// Exposed to Python

	DllExport bool getCivilizationTypes(int i, int j) const;						// Exposed to Python
	DllExport bool getLeaderHeadTypes(int i, int j) const;							// Exposed to Python
	DllExport bool getAttitudeTypes(int i, int j) const;								// Exposed to Python
	DllExport bool getDiplomacyPowerTypes(int i, int j) const;					// Exposed to Python

	DllExport int getNumDiplomacyText(int i) const;											// Exposed to Python

	DllExport const TCHAR* getDiplomacyText(int i, int j) const;				// Exposed to Python

	void read(FDataStreamBase* stream);
	void write(FDataStreamBase* stream);
	bool read(CvXMLLoadUtility* pXML);

private:

	int m_iNumResponses;			// set by init
	Response* m_pResponses;

};


//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvEffectInfo
//
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvEffectInfo : 
	public CvInfoBase,
	public CvScalableInfo
{
public:

	DllExport CvEffectInfo();
	DllExport virtual ~CvEffectInfo();

	DllExport const TCHAR* getPath() const { return m_szPath; }
	DllExport void setPath(const TCHAR* szVal) { m_szPath = szVal; }
	DllExport float getUpdateRate( ) const { return m_fUpdateRate; };
	DllExport void setUpdateRate( float fUpdateRate ) { m_fUpdateRate = fUpdateRate; }
	DllExport bool isProjectile() const { return m_bProjectile; };
	DllExport float getProjectileSpeed() const { return m_fProjectileSpeed; };
	DllExport float getProjectileArc() const { return m_fProjectileArc; };
	DllExport bool isSticky() const { return m_bSticky; };
	bool read(CvXMLLoadUtility* pXML);

private:
	CvString m_szPath;
	float m_fUpdateRate;
	bool m_bProjectile;
	bool m_bSticky;
	float m_fProjectileSpeed;
	float m_fProjectileArc;
};



//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvAttachableInfo
//
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvAttachableInfo : 
	public CvInfoBase,
	public CvScalableInfo
{
public:

	DllExport CvAttachableInfo();
	DllExport virtual ~CvAttachableInfo();

	DllExport const TCHAR* getPath() const { return m_szPath; }
	DllExport void setPath(const TCHAR* szVal) { m_szPath = szVal; }

	bool read(CvXMLLoadUtility* pXML);

private:
	CvString m_szPath;
	float m_fUpdateRate;
};



//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvCameraInfo
//
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvCameraInfo : 
	public CvInfoBase
{
public:

	DllExport CvCameraInfo() {}
	DllExport virtual ~CvCameraInfo() {}

	DllExport const TCHAR* getPath() const { return m_szPath; }
	DllExport void setPath(const TCHAR* szVal) { m_szPath = szVal; }

	bool read(CvXMLLoadUtility* pXML);

private:
	CvString m_szPath;
};


//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvQuestInfo
//
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvQuestInfo :
	public CvInfoBase
{
public:
	struct QuestLink 
	{
		// Stores the QuestLinks Type and Name
		DllExport QuestLink() :
		m_szQuestLinkType("No Type"),
		m_szQuestLinkName("No Name")
		{
		}

	CvString m_szQuestLinkType;
	CvString m_szQuestLinkName;
	};

	DllExport CvQuestInfo();
	DllExport virtual ~CvQuestInfo();

	DllExport void reset();
	DllExport bool initQuestLinks(int iNum);

	DllExport int getNumQuestMessages() const;
	DllExport int getNumQuestLinks() const;
	DllExport int getNumQuestSounds() const;
	DllExport const TCHAR* getQuestObjective() const;
	DllExport const TCHAR* getQuestBodyText() const;
	DllExport const TCHAR* getQuestMessages(int iIndex) const;
	DllExport const TCHAR* getQuestLinkType(int iIndex) const;
	DllExport const TCHAR* getQuestLinkName(int iIndex) const;
	DllExport const TCHAR* getQuestSounds(int iIndex) const;
	DllExport const TCHAR* getQuestScript() const;
	
	DllExport void setNumQuestMessages(int iNum);
	DllExport void setNumQuestSounds(int iNum);
	DllExport void setQuestObjective(const TCHAR* szText);
	DllExport void setQuestBodyText(const TCHAR* szText);
	DllExport void setQuestMessages(int iIndex, const TCHAR* szText);
	DllExport void setQuestSounds(int iIndex, const TCHAR* szText);
	DllExport void setQuestScript(const TCHAR* szText);

	bool read(CvXMLLoadUtility* pXML);

private:
	int m_iNumQuestMessages;
	int m_iNumQuestLinks;
	int m_iNumQuestSounds;

	CvString m_szQuestObjective;
	CvString m_szQuestBodyText;
	CvString m_szQuestScript;

	CvString* m_paszQuestMessages;
	QuestLink* m_pQuestLinks;
	CvString* m_paszQuestSounds;
};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvTutorialInfo
//
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvTutorialMessage
{
public:
	DllExport CvTutorialMessage();
	DllExport virtual ~CvTutorialMessage();

	DllExport const TCHAR* getText() const;
	DllExport const TCHAR* getImage() const;
	DllExport const TCHAR* getSound() const;

	DllExport void setText(const TCHAR* szText);
	DllExport void setImage(const TCHAR* szText);
	DllExport void setSound(const TCHAR* szText);
	DllExport void setScript(int iIndex, const TCHAR* szText);

	DllExport int getNumTutorialScripts() const;
	DllExport const TCHAR* getTutorialScriptByIndex(int i) const;
	bool read(CvXMLLoadUtility* pXML);

private:
	int m_iNumTutorialScripts;
	CvString m_szTutorialMessageText;
	CvString m_szTutorialMessageImage;
	CvString m_szTutorialMessageSound;
	CvString* m_paszTutorialScripts;
};

class CvTutorialMessage;
class CvTutorialInfo :
	public CvInfoBase
{
public:
	DllExport CvTutorialInfo();
	DllExport virtual ~CvTutorialInfo();

	DllExport const TCHAR* getNextTutorialInfoType();
	DllExport void setNextTutorialInfoType(const TCHAR* szVal);

	DllExport bool initTutorialMessages(int iNum);
	DllExport void resetMessages();

	DllExport int getNumTutorialMessages() const;
	DllExport const CvTutorialMessage* getTutorialMessage(int iIndex) const;

	bool read(CvXMLLoadUtility* pXML);

private:
	CvString m_szNextTutorialInfoType;
	int m_iNumTutorialMessages;
	CvTutorialMessage* m_paTutorialMessages;
};


//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvGameOptionInfo
//
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvGameOptionInfo :
	public CvInfoBase
{
public:
	DllExport CvGameOptionInfo();
	DllExport virtual ~CvGameOptionInfo();

	DllExport bool getDefault() const;
	DllExport bool getVisible() const;

	bool read(CvXMLLoadUtility* pXML);

private:
	bool m_bDefault;
	bool m_bVisible;
};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvMPOptionInfo
//
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvMPOptionInfo :
	public CvInfoBase
{
public:
	DllExport CvMPOptionInfo();
	DllExport virtual ~CvMPOptionInfo();

	DllExport bool getDefault() const;

	bool read(CvXMLLoadUtility* pXML);

private:
	bool m_bDefault;

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvForceControlInfo
//
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvForceControlInfo :
	public CvInfoBase
{
public:
	DllExport CvForceControlInfo();
	DllExport virtual ~CvForceControlInfo();

	DllExport bool getDefault() const;

	bool read(CvXMLLoadUtility* pXML);

private:
	bool m_bDefault;

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvPlayerOptionInfo
//
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvPlayerOptionInfo :
	public CvInfoBase
{
public:
	DllExport CvPlayerOptionInfo();
	DllExport virtual ~CvPlayerOptionInfo();

	DllExport bool getDefault() const;

	bool read(CvXMLLoadUtility* pXML);

private:
	bool m_bDefault;

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvGraphicOptionInfo
//
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvGraphicOptionInfo :
	public CvInfoBase
{
public:
	DllExport CvGraphicOptionInfo();
	DllExport virtual ~CvGraphicOptionInfo();

	DllExport bool getDefault() const;

	bool read(CvXMLLoadUtility* pXML);

private:
	bool m_bDefault;

};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvEventTriggerInfo
//
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvEventTriggerInfo : public CvInfoBase
{
	friend class CvXMLLoadUtility;

public:
	CvEventTriggerInfo();
	virtual ~CvEventTriggerInfo();

	int getPercentGamesActive() const;		// Exposed to Python
	int getProbability() const;				// Exposed to Python
	int getNumUnits() const;					// Exposed to Python
	int getNumBuildings() const;				// Exposed to Python
	int getNumUnitsGlobal() const;			// Exposed to Python
	int getNumBuildingsGlobal() const;		// Exposed to Python
	int getNumPlotsRequired() const;			// Exposed to Python
	int getPlotType() const;					// Exposed to Python
	int getNumReligions() const;				// Exposed to Python
	int getNumCorporations() const;			// Exposed to Python
	int getOtherPlayerShareBorders() const;	// Exposed to Python
	int getOtherPlayerHasTech() const;		// Exposed to Python
	int getCityFoodWeight() const;			// Exposed to Python
	int getCivic() const;						// Exposed to Python
	int getMinPopulation() const;				// Exposed to Python
	int getMaxPopulation() const;				// Exposed to Python
	int getMinMapLandmass() const;			// Exposed to Python
	int getMinOurLandmass() const;			// Exposed to Python
	int getMaxOurLandmass() const;			// Exposed to Python
	int getMinDifficulty() const;				// Exposed to Python
	int getAngry() const;						// Exposed to Python
	int getUnhealthy() const;					// Exposed to Python
	int getUnitDamagedWeight() const;			// Exposed to Python
	int getUnitDistanceWeight() const;		// Exposed to Python
	int getUnitExperienceWeight() const;		// Exposed to Python
	int getMinTreasury() const;				// Exposed to Python

	int getBuildingRequired(int i) const;		// Exposed to Python
	int getNumBuildingsRequired() const;		// Exposed to Python
	int getUnitRequired(int i) const;			// Exposed to Python
	int getNumUnitsRequired() const;			// Exposed to Python
	int getPrereqOrTechs(int i) const;		// Exposed to Python
	int getNumPrereqOrTechs() const;			// Exposed to Python
	int getNumPrereqOrTraits() const;			// Exposed to Python: PrereqOrTraits (added by Trait Workshop)
	int getPrereqOrTraits(int i) const;		// Exposed to Python
	const std::vector<int>& getPrereqOrTraitsVector() const;
	bool isNoIgnore() const;					// bNoIgnore (added by Trait Workshop. Not exposed: CyInfoInterface3.cpp is at the limit of the compiler)
	int getPrereqAndTechs(int i) const;		// Exposed to Python
	int getNumPrereqAndTechs() const;			// Exposed to Python
	int getObsoleteTech(int i) const;				// Exposed to Python
	int getNumObsoleteTechs() const;				// Exposed to Python
	int getEvent(int i) const;				// Exposed to Python
	int getNumEvents() const;					// Exposed to Python
	int getPrereqEvent(int i) const;			// Exposed to Python
	int getNumPrereqEvents() const;			// Exposed to Python
	int getFeatureRequired(int i) const;		// Exposed to Python
	int getNumFeaturesRequired() const;		// Exposed to Python
	int getTerrainRequired(int i) const;		// Exposed to Python
	int getNumTerrainsRequired() const;		// Exposed to Python
	int getImprovementRequired(int i) const;	// Exposed to Python
	int getNumImprovementsRequired() const;	// Exposed to Python
	int getBonusRequired(int i) const;		// Exposed to Python
	int getNumBonusesRequired() const;		// Exposed to Python
	int getRouteRequired(int i) const;		// Exposed to Python
	int getNumRoutesRequired() const;			// Exposed to Python
	int getReligionRequired(int i) const;		// Exposed to Python
	int getNumReligionsRequired() const;		// Exposed to Python
	int getCorporationRequired(int i) const;	// Exposed to Python
	int getNumCorporationsRequired() const;	// Exposed to Python

	const CvWString& getText(int i) const;
	int getTextEra(int i) const;
	int getNumTexts() const;
	const CvWString& getWorldNews(int i) const;
	int getNumWorldNews() const;

	bool isSinglePlayer() const;				// Exposed to Python
	bool isTeam() const;						// Exposed to Python
	bool isRecurring() const;					// Exposed to Python
	bool isGlobal() const;					// Exposed to Python
	bool isPickPlayer() const;				// Exposed to Python
	bool isOtherPlayerWar() const;			// Exposed to Python
	bool isOtherPlayerHasReligion() const;	// Exposed to Python
	bool isOtherPlayerHasOtherReligion() const;	// Exposed to Python
	bool isOtherPlayerAI() const;				// Exposed to Python
	bool isPickCity() const;					// Exposed to Python
	bool isPickOtherPlayerCity() const;		// Exposed to Python
	bool isShowPlot() const;					// Exposed to Python
	bool isUnitsOnPlot() const;				// Exposed to Python
	bool isOwnPlot() const;					// Exposed to Python
	bool isPickReligion() const;				// Exposed to Python
	bool isStateReligion() const;				// Exposed to Python
	bool isHolyCity() const;					// Exposed to Python
	bool isPickCorporation() const;			// Exposed to Python
	bool isHeadquarters() const;				// Exposed to Python
	bool isProbabilityUnitMultiply() const;	// Exposed to Python
	bool isProbabilityBuildingMultiply() const;	// Exposed to Python
	bool isPrereqEventCity() const;			// Exposed to Python

	const char* getPythonCallback() const;
	const char* getPythonCanDo() const;
	const char* getPythonCanDoCity() const;
	const char* getPythonCanDoUnit() const;

	void read(FDataStreamBase* );
	void write(FDataStreamBase* );

	bool read(CvXMLLoadUtility* pXML);

	// added by Trait Workshop: the tags of the mod (CvInfoBlocks.cpp)
	void initTraitWorkshop();
	void readTraitWorkshop(CvXMLLoadUtility* pXML);
	void readTraitWorkshop(FDataStreamBase* stream, uint uiClassFlag = SAVE_FLAG_TRAIT_WORKSHOP_BLOCK);
	void writeTraitWorkshop(FDataStreamBase* stream);

private:
	int m_iPercentGamesActive;
	int m_iProbability;
	int m_iNumUnits;
	int m_iNumBuildings;
	int m_iNumUnitsGlobal;
	int m_iNumBuildingsGlobal;
	int m_iNumPlotsRequired;
	int m_iPlotType;
	int m_iNumReligions;
	int m_iNumCorporations;
	int m_iOtherPlayerShareBorders;
	int m_iOtherPlayerHasTech;
	int m_iCityFoodWeight;
	int m_iCivic;
	int m_iMinPopulation;
	int m_iMaxPopulation;
	int m_iMinMapLandmass;
	int m_iMinOurLandmass;
	int m_iMaxOurLandmass;
	int m_iMinDifficulty;
	int m_iAngry;
	int m_iUnhealthy;
	int m_iUnitDamagedWeight;
	int m_iUnitDistanceWeight;
	int m_iUnitExperienceWeight;
	int m_iMinTreasury;
	
	std::vector<int> m_aiUnitsRequired;
	std::vector<int> m_aiBuildingsRequired;
	std::vector<int> m_aiPrereqOrTechs;
	std::vector<int> m_aiPrereqOrTraits;
	std::vector<int> m_aiPrereqAndTechs;
	std::vector<int> m_aiObsoleteTechs;
	std::vector<int> m_aiEvents;
	std::vector<int> m_aiPrereqEvents;
	std::vector<int> m_aiFeaturesRequired;
	std::vector<int> m_aiTerrainsRequired;
	std::vector<int> m_aiImprovementsRequired;
	std::vector<int> m_aiBonusesRequired;
	std::vector<int> m_aiRoutesRequired;
	std::vector<int> m_aiReligionsRequired;
	std::vector<int> m_aiCorporationsRequired;

	std::vector<int> m_aiTextEra;
	std::vector<CvWString> m_aszText;
	std::vector<CvWString> m_aszWorldNews;

	bool m_bSinglePlayer;
	bool m_bTeam;
	bool m_bRecurring;
	bool m_bGlobal;
	bool m_bPickPlayer;
	bool m_bOtherPlayerWar;
	bool m_bOtherPlayerHasReligion;
	bool m_bOtherPlayerHasOtherReligion;
	bool m_bOtherPlayerAI;
	bool m_bPickCity;
	bool m_bPickOtherPlayerCity;
	bool m_bShowPlot;
	bool m_bUnitsOnPlot;
	bool m_bOwnPlot;
	bool m_bPickReligion;
	bool m_bStateReligion;
	bool m_bHolyCity;
	bool m_bPickCorporation;
	bool m_bHeadquarters;
	bool m_bProbabilityUnitMultiply;
	bool m_bProbabilityBuildingMultiply;
	bool m_bPrereqEventCity;
	bool m_bNoIgnore;	// added by Trait Workshop

	CvString m_szPythonCallback;
	CvString m_szPythonCanDo;
	CvString m_szPythonCanDoCity;
	CvString m_szPythonCanDoUnit;
};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvEventInfo
//
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvEventInfo : public CvInfoBase
{
	friend class CvXMLLoadUtility;

public:
	CvEventInfo();
	virtual ~CvEventInfo();

	bool isQuest() const;						// Exposed to Python
	bool isGlobal() const;					// Exposed to Python
	bool isTeam() const;						// Exposed to Python
	bool isCityEffect() const;				// Exposed to Python
	bool isOtherPlayerCityEffect() const;		// Exposed to Python
	bool isGoldToPlayer() const;				// Exposed to Python
	bool isGoldenAge() const;					// Exposed to Python
	bool isDeclareWar() const;				// Exposed to Python
	bool isDisbandUnit() const;				// Exposed to Python

	int getGold() const;						// Exposed to Python
	int getRandomGold() const;				// Exposed to Python
	int getEspionagePoints() const;			// Exposed to Python
	int getCulture() const;					// Exposed to Python
	int getTech() const;						// Exposed to Python
	int getTechPercent() const;				// Exposed to Python
	int getTechCostPercent() const;			// Exposed to Python
	int getTechMinTurnsLeft() const;			// Exposed to Python
	int getPrereqTech() const;				// Exposed to Python
	int getUnitClass() const;					// Exposed to Python
	int getNumUnits() const;					// Exposed to Python
	int getBuildingClass() const;				// Exposed to Python
	int getBuildingChange() const;			// Exposed to Python
	int getHappy() const;						// Exposed to Python
	int getHealth() const;					// Exposed to Python
	int getHurryAnger() const;				// Exposed to Python
	int getHappyTurns() const;				// Exposed to Python
	int getFood() const;						// Exposed to Python
	int getFoodPercent() const;				// Exposed to Python
	int getFeature() const;					// Exposed to Python
	int getFeatureChange() const;				// Exposed to Python
	int getImprovement() const;				// Exposed to Python
	int getImprovementChange() const;			// Exposed to Python
	int getBonus() const;						// Exposed to Python
	int getBonusChange() const;				// Exposed to Python
	int getRoute() const;						// Exposed to Python
	int getRouteChange() const;				// Exposed to Python
	int getBonusRevealed() const;				// Exposed to Python
	int getBonusGift() const;					// Exposed to Python
	int getUnitExperience() const;			// Exposed to Python
	int getUnitImmobileTurns() const;			// Exposed to Python
	int getConvertOwnCities() const;			// Exposed to Python
	int getConvertOtherCities() const;		// Exposed to Python
	int getMaxNumReligions() const;			// Exposed to Python
	int getOurAttitudeModifier() const;		// Exposed to Python
	int getAttitudeModifier() const;			// Exposed to Python
	int getTheirEnemyAttitudeModifier() const;// Exposed to Python
	int getPopulationChange() const;			// Exposed to Python
	int getRevoltTurns() const;				// Exposed to Python
	int getMinPillage() const;				// Exposed to Python
	int getMaxPillage() const;				// Exposed to Python
	int getUnitPromotion() const;				// Exposed to Python
	int getFreeUnitSupport() const;			// Exposed to Python
	int getInflationModifier() const;			// Exposed to Python
	int getSpaceProductionModifier() const;	// Exposed to Python
	int getAIValue() const;	// Exposed to Python

	int getAdditionalEventChance(int i) const;// Exposed to Python
	int getAdditionalEventTime(int i) const;	// Exposed to Python
	int getClearEventChance(int i) const;		// Exposed to Python
	int getTechFlavorValue(int i) const;		// Exposed to Python
	int getPlotExtraYield(int i) const;		// Exposed to Python
	int getFreeSpecialistCount(int i) const;	// Exposed to Python
	int getUnitCombatPromotion(int i) const;	// Exposed to Python
	int getUnitClassPromotion(int i) const;	// Exposed to Python
	const CvWString& getWorldNews(int i) const;
	int getNumWorldNews() const;

	int getBuildingYieldChange(int iBuildingClass, int iYield) const;
	int getNumBuildingYieldChanges() const;
	int getBuildingCommerceChange(int iBuildingClass, int iCommerce) const;
	int getNumBuildingCommerceChanges() const;
	int getBuildingHappyChange(int iBuildingClass) const;
	int getNumBuildingHappyChanges() const;
	int getBuildingHealthChange(int iBuildingClass) const;
	int getNumBuildingHealthChanges() const;

	const char* getPythonCallback() const;
	const char* getPythonExpireCheck() const;
	const char* getPythonCanDo() const;
	const char* getPythonHelp() const;
	const wchar* getUnitNameKey() const;
	const wchar* getQuestFailTextKey() const;
	const wchar* getOtherPlayerPopup() const;
	const wchar* getLocalInfoTextKey() const;

	void read(FDataStreamBase* );
	void write(FDataStreamBase* );

	bool read(CvXMLLoadUtility* pXML);
	bool readPass2(CvXMLLoadUtility* pXML);

private:
	bool m_bQuest;
	bool m_bGlobal;
	bool m_bTeam;
	bool m_bCityEffect;
	bool m_bOtherPlayerCityEffect;
	bool m_bGoldToPlayer;
	bool m_bGoldenAge;
	bool m_bDeclareWar;
	bool m_bDisbandUnit;

	int m_iGold;
	int m_iRandomGold;
	int m_iCulture;
	int m_iEspionagePoints;
	int m_iTech;
	int m_iTechPercent;
	int m_iTechCostPercent;
	int m_iTechMinTurnsLeft;
	int m_iPrereqTech;
	int m_iUnitClass;
	int m_iNumUnits;
	int m_iBuildingClass;
	int m_iBuildingChange;
	int m_iHappy;
	int m_iHealth;
	int m_iHurryAnger;
	int m_iHappyTurns;
	int m_iFood;
	int m_iFoodPercent;
	int m_iFeature;
	int m_iFeatureChange;
	int m_iImprovement;
	int m_iImprovementChange;
	int m_iBonus;
	int m_iBonusChange;
	int m_iRoute;
	int m_iRouteChange;
	int m_iBonusRevealed;
	int m_iBonusGift;
	int m_iUnitExperience;
	int m_iUnitImmobileTurns;
	int m_iConvertOwnCities;
	int m_iConvertOtherCities;
	int m_iMaxNumReligions;
	int m_iOurAttitudeModifier;
	int m_iAttitudeModifier;
	int m_iTheirEnemyAttitudeModifier;
	int m_iPopulationChange;
	int m_iRevoltTurns;
	int m_iMinPillage;
	int m_iMaxPillage;
	int m_iUnitPromotion;
	int m_iFreeUnitSupport;
	int m_iInflationModifier;
	int m_iSpaceProductionModifier;
	int m_iAIValue;

	int* m_piTechFlavorValue;
	int* m_piPlotExtraYields;
	int* m_piFreeSpecialistCount;
	int* m_piAdditionalEventChance;
	int* m_piAdditionalEventTime;
	int* m_piClearEventChance;
	int* m_piUnitCombatPromotions;
	int* m_piUnitClassPromotions;

	std::vector<BuildingYieldChange> m_aBuildingYieldChanges;
	std::vector<BuildingCommerceChange> m_aBuildingCommerceChanges;
	BuildingChangeArray m_aBuildingHappyChanges;
	BuildingChangeArray m_aBuildingHealthChanges;

	CvString m_szPythonCallback;
	CvString m_szPythonExpireCheck;
	CvString m_szPythonCanDo;
	CvString m_szPythonHelp;
	CvWString m_szUnitName;
	CvWString m_szOtherPlayerPopup;
	CvWString m_szQuestFailText;
	CvWString m_szLocalInfoText;
	std::vector<CvWString> m_aszWorldNews;
};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvEspionageMissionInfo
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvEspionageMissionInfo : public CvInfoBase
{
	//---------------------------------------PUBLIC INTERFACE---------------------------------
public:

	CvEspionageMissionInfo();
	virtual ~CvEspionageMissionInfo();
	
	int getCost() const;
	bool isPassive() const;
	bool isTwoPhases() const;
	bool isTargetsCity() const;
	bool isSelectPlot() const;
	
	int getTechPrereq() const;
	int getVisibilityLevel() const;
	bool isInvestigateCity() const;
	bool isSeeDemographics() const;
	bool isNoActiveMissions() const;
	bool isSeeResearch() const;

	bool isDestroyImprovement() const;
	int getDestroyBuildingCostFactor() const;
	int getDestroyUnitCostFactor() const;
	int getDestroyProjectCostFactor() const;
	int getDestroyProductionCostFactor() const;
	int getBuyUnitCostFactor() const;
	int getBuyCityCostFactor() const;
	int getStealTreasuryTypes() const;
	int getCityInsertCultureAmountFactor() const;
	int getCityInsertCultureCostFactor() const;
	int getCityPoisonWaterCounter() const;
	int getCityUnhappinessCounter() const;
	int getCityRevoltCounter() const;
	int getBuyTechCostFactor() const;
	int getSwitchCivicCostFactor() const;
	int getSwitchReligionCostFactor() const;
	int getPlayerAnarchyCounter() const;
	int getCounterespionageNumTurns() const;
	int getCounterespionageMod() const;
	int getDifficultyMod() const;
	const std::vector<int>& getPrereqOrTraitsVector() const;	// added by Trait Workshop
	const std::vector<int>& getDisableTraitsVector() const;	// added by Trait Workshop
	bool isKillGreatPerson() const;	// added by Trait Workshop
	bool isKidnapGreatPerson() const;	// added by Trait Workshop
	bool isSwitchAnyCivic() const;	// added by Trait Workshop
	bool isSwitchAnyReligion() const;	// added by Trait Workshop
	bool isSwitchNoReligion() const;	// added by Trait Workshop
	bool isSeeWonderProduction() const;	// added by Trait Workshop
	bool isSeeWarPlans() const;	// added by Trait Workshop
	bool isSeeHiddenAttitude() const;	// added by Trait Workshop
	const std::vector<int>& getSmuggleBonusesVector() const;	// added by Trait Workshop
	// BuyCity (added by Trait Workshop)
	bool isBuyCityNoCapital() const;
	bool isBuyCityArmy() const;
	int getBuyCityCostPerPopulation() const;
	int getBuyCityCostPerDefender() const;

	bool read(CvXMLLoadUtility* pXML);

	// added by Trait Workshop: the tags of the mod (CvInfoBlocks.cpp)
	void initTraitWorkshop();
	void readTraitWorkshop(CvXMLLoadUtility* pXML);

	//---------------------------------------PROTECTED MEMBER VARIABLES---------------------------------
protected:

	int m_iCost;
	bool m_bIsPassive;
	bool m_bIsTwoPhases;
	bool m_bTargetsCity;
	bool m_bSelectPlot;

	int m_iTechPrereq;
	int m_iVisibilityLevel;
	bool m_bInvestigateCity;
	bool m_bSeeDemographics;
	bool m_bNoActiveMissions;
	bool m_bSeeResearch;

	bool m_bDestroyImprovement;
	int m_iDestroyBuildingCostFactor;
	int m_iDestroyUnitCostFactor;
	int m_iDestroyProjectCostFactor;
	int m_iDestroyProductionCostFactor;
	int m_iBuyUnitCostFactor;
	int m_iBuyCityCostFactor;
	int m_iStealTreasuryTypes;
	int m_iCityInsertCultureAmountFactor;
	int m_iCityInsertCultureCostFactor;
	int m_iCityPoisonWaterCounter;
	int m_iCityUnhappinessCounter;
	int m_iCityRevoltCounter;
	int m_iBuyTechCostFactor;
	int m_iSwitchCivicCostFactor;
	int m_iSwitchReligionCostFactor;
	int m_iPlayerAnarchyCounter;
	int m_iCounterespionageNumTurns;
	int m_iCounterespionageMod;
	int m_iDifficultyMod;
	std::vector<int> m_aiPrereqOrTraits;	// added by Trait Workshop
	std::vector<int> m_aiDisableTraits;	// added by Trait Workshop
	bool m_bKillGreatPerson;	// added by Trait Workshop
	bool m_bKidnapGreatPerson;	// added by Trait Workshop
	bool m_bSwitchAnyCivic;	// added by Trait Workshop
	bool m_bSwitchAnyReligion;	// added by Trait Workshop
	bool m_bSwitchNoReligion;	// added by Trait Workshop
	bool m_bSeeWonderProduction;	// added by Trait Workshop
	bool m_bSeeWarPlans;	// added by Trait Workshop
	bool m_bSeeHiddenAttitude;	// added by Trait Workshop
	std::vector<int> m_aiSmuggleBonuses;	// added by Trait Workshop
	bool m_bBuyCityNoCapital;	// added by Trait Workshop
	bool m_bBuyCityArmy;	// added by Trait Workshop
	int m_iBuyCityCostPerPopulation;	// added by Trait Workshop
	int m_iBuyCityCostPerDefender;	// added by Trait Workshop
};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvUnitArtStyleTypeInfo
//
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvUnitArtStyleTypeInfo : public CvInfoBase
{
public:

	CvUnitArtStyleTypeInfo();
	virtual ~CvUnitArtStyleTypeInfo();

    const TCHAR* getEarlyArtDefineTag(int /*Mesh Index*/ i, int /*UnitType*/ j) const;
	void setEarlyArtDefineTag(int /*Mesh Index*/ i, int /*UnitType*/ j, const TCHAR* szVal);
	const TCHAR* getLateArtDefineTag(int /*Mesh Index*/ i, int /*UnitType*/ j) const;
	void setLateArtDefineTag(int /*Mesh Index*/ i, int /*UnitType*/ j, const TCHAR* szVal);
	const TCHAR* getMiddleArtDefineTag(int /*Mesh Index*/ i, int /*UnitType*/ j) const;
	void setMiddleArtDefineTag(int /*Mesh Index*/ i, int /*UnitType*/ j, const TCHAR* szVal);

	bool read(CvXMLLoadUtility* pXML);

protected:

	struct ArtDefneTag
	{
		int iMeshIndex;
		int iUnitType;
		CvString szTag;
	};
	typedef std::vector<ArtDefneTag> ArtDefineArray;
    ArtDefineArray m_azEarlyArtDefineTags;
	ArtDefineArray m_azLateArtDefineTags;
	ArtDefineArray m_azMiddleArtDefineTags;
};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvVoteSourceInfo
//
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvVoteSourceInfo : public CvInfoBase
{
public:

	CvVoteSourceInfo();
	virtual ~CvVoteSourceInfo();

	int getVoteInterval() const;					// Exposed to Python
	int getFreeSpecialist() const;					// Exposed to Python
	int getCivic() const;					// Exposed to Python
	const CvWString getPopupText() const;
	const CvWString getSecretaryGeneralText() const;

	std::wstring pyGetSecretaryGeneralText() { return getSecretaryGeneralText(); }						// Exposed to Python

	int getReligionYield(int i) const;					// Exposed to Python
	int getReligionCommerce(int i) const;					// Exposed to Python

	bool read(CvXMLLoadUtility* pXML);
	bool readPass3();

protected:
	int m_iVoteInterval;
	int m_iFreeSpecialist;
	int m_iCivic;

	int* m_aiReligionYields;
	int* m_aiReligionCommerces;

	CvString m_szPopupText;
	CvString m_szSecretaryGeneralText;
};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//  class : CvMainMenuInfo
//
//
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvMainMenuInfo : public CvInfoBase
{
public:

	DllExport CvMainMenuInfo();
	DllExport virtual ~CvMainMenuInfo();

	DllExport std::string getScene() const;
	DllExport std::string getSceneNoShader() const;
	DllExport std::string getSoundtrack() const;
	DllExport std::string getLoading() const;
	DllExport std::string getLoadingSlideshow() const;

	bool read(CvXMLLoadUtility* pXML);

protected:
	std::string m_szScene;
	std::string m_szSceneNoShader;
	std::string m_szSoundtrack;
	std::string m_szLoading;
	std::string m_szLoadingSlideshow;
};
#endif
