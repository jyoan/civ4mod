// CvExtraTrainedUnits.cpp (added by Trait Workshop)
//
// ExtraTrainedUnits of the traits and the buildings: a unit that a city trains comes with more units of the same type. Each entry
// (CvExtraTrainedUnit) names the units by UnitCombats, UnitClasses and UnitTypes (any of them fits; without the three lists, every unit)
// and Domains (only units of these). Its values:
//   iExtraUnits: how many more
//   iEveryTimes: only each N-th trained unit of the entry brings them. The counts are kept with those of the Actions: with the player
//     for a trait, with the city for a building
//   iCostPercent: % to the production cost of the units of the entry
//   iExperiencePercent: the share of the experience from the city that the extra units get
// A trait works in all cities of its owner, a building in its city. Drafted units and units of a limited class (world, team and
// national units) bring nothing. The extra units are not trained units: no events (OnUnitBuilt), no iCostGrowthPercent.
// UnitTypes stay strings until all infos are loaded (resolveExtraTrainedUnits, called by resolveTraitWorkshopTypes).

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvGameAI.h"
#include "CvTeamAI.h"
#include "CvArea.h"
#include "CvPlot.h"
#include "CvCity.h"
#include "CvCityAI.h"
#include "CvUnit.h"
#include "CvSelectionGroup.h"
#include "CvPlayerAI.h"
#include "CvInfos.h"
#include "CvActions.h"
#include "CvXMLLoadUtility.h"
#include "CvInfosReadUtils.h"
#include "CvGameTextMgr.h"
#include "CvGameTextMgrUtils.h"
#include "CvGameCoreUtils.h"
#include "CvDLLInterfaceIFaceBase.h"
#include "CvDLLXMLIFaceBase.h"

// The buildings with ExtraTrainedUnits: the cost of a unit is asked for too often to look at all buildings each time
static std::vector<BuildingTypes> g_aeExtraTrainedUnitsBuildings;


// --- CvExtraTrainedUnit

// One ExtraTrainedUnit: which units (one of the three lists, and the domain), and what they bring. Empty lists are not conditions
struct CvExtraTrainedUnit
{
	std::vector<int> aiUnitCombats;
	std::vector<int> aiUnitClasses;
	std::vector<int> aiUnitTypes;			// found by CvExtraTrainedUnitList::resolveUnits
	std::vector<CvString> aszUnitTypes;
	std::vector<int> aiDomains;
	int iExtraUnits;			// 1 when left out
	int iEveryTimes;			// each N-th unit only; 0 and 1: each unit
	int iCostPercent;			// % to the production cost of the units
	int iExperiencePercent;		// % of the experience from the city for the extra units

	CvExtraTrainedUnit();
	void read(CvXMLLoadUtility* pXML);
	void read(FDataStreamBase* pStream);
	void write(FDataStreamBase* pStream) const;
	bool isUnit(int iUnit) const;
};

CvExtraTrainedUnit::CvExtraTrainedUnit() :
iExtraUnits(1),
iEveryTimes(0),
iCostPercent(0),
iExperiencePercent(0)
{
}

// The node ExtraTrainedUnit
void CvExtraTrainedUnit::read(CvXMLLoadUtility* pXML)
{
	readTypeList(pXML, "UnitCombats", aiUnitCombats);
	readTypeList(pXML, "UnitClasses", aiUnitClasses);
	readTypeList(pXML, "UnitTypes", aszUnitTypes);
	readTypeList(pXML, "Domains", aiDomains);
	pXML->GetChildXmlValByName(&iExtraUnits, "iExtraUnits", 1);
	pXML->GetChildXmlValByName(&iEveryTimes, "iEveryTimes");
	pXML->GetChildXmlValByName(&iCostPercent, "iCostPercent");
	pXML->GetChildXmlValByName(&iExperiencePercent, "iExperiencePercent");
}

// For the cache of the buildings
void CvExtraTrainedUnit::read(FDataStreamBase* pStream)
{
	int iNum = 0;
	int iI;

	readPrereqOrTraits(pStream, aiUnitCombats);	// a list of types
	readPrereqOrTraits(pStream, aiUnitClasses);
	readPrereqOrTraits(pStream, aiDomains);
	pStream->Read(&iNum);
	aszUnitTypes.clear();
	aszUnitTypes.resize(iNum);
	for (iI = 0; iI < iNum; iI++)
	{
		pStream->ReadString(aszUnitTypes[iI]);
	}
	pStream->Read(&iExtraUnits);
	pStream->Read(&iEveryTimes);
	pStream->Read(&iCostPercent);
	pStream->Read(&iExperiencePercent);
}

void CvExtraTrainedUnit::write(FDataStreamBase* pStream) const
{
	int iI;

	writePrereqOrTraits(pStream, aiUnitCombats);
	writePrereqOrTraits(pStream, aiUnitClasses);
	writePrereqOrTraits(pStream, aiDomains);
	pStream->Write((int)aszUnitTypes.size());
	for (iI = 0; iI < (int)aszUnitTypes.size(); iI++)
	{
		pStream->WriteString(aszUnitTypes[iI]);
	}
	pStream->Write(iExtraUnits);
	pStream->Write(iEveryTimes);
	pStream->Write(iCostPercent);
	pStream->Write(iExperiencePercent);
}

static bool isInTypeList(const std::vector<int>& aiTypes, int iType)
{
	return (std::find(aiTypes.begin(), aiTypes.end(), iType) != aiTypes.end());
}

bool CvExtraTrainedUnit::isUnit(int iUnit) const
{
	const CvUnitInfo& kUnit = GC.getUnitInfo((UnitTypes)iUnit);

	if (kUnit.getUnitClassType() == NO_UNITCLASS || isLimitedUnitClass((UnitClassTypes)kUnit.getUnitClassType()))
	{
		return false;
	}
	if (!aiDomains.empty() && !isInTypeList(aiDomains, kUnit.getDomainType()))
	{
		return false;
	}
	if (aiUnitCombats.empty() && aiUnitClasses.empty() && aszUnitTypes.empty())
	{
		return true;
	}

	return (isInTypeList(aiUnitCombats, kUnit.getUnitCombatType()) || isInTypeList(aiUnitClasses, kUnit.getUnitClassType()) || isInTypeList(aiUnitTypes, iUnit));
}


// --- CvExtraTrainedUnitList

CvExtraTrainedUnitList::CvExtraTrainedUnitList() : m_paEntries(NULL), m_iNumEntries(0)
{
}

CvExtraTrainedUnitList::CvExtraTrainedUnitList(const CvExtraTrainedUnitList& kOther) : m_paEntries(NULL), m_iNumEntries(0)
{
	*this = kOther;
}

CvExtraTrainedUnitList::~CvExtraTrainedUnitList()
{
	SAFE_DELETE_ARRAY(m_paEntries);
}

CvExtraTrainedUnitList& CvExtraTrainedUnitList::operator=(const CvExtraTrainedUnitList& kOther)
{
	int iI;

	if (this != &kOther)
	{
		clear();
		setNumEntries(kOther.m_iNumEntries);
		for (iI = 0; iI < m_iNumEntries; iI++)
		{
			m_paEntries[iI] = kOther.m_paEntries[iI];
		}
	}

	return *this;
}

// Keeps the entries there are
void CvExtraTrainedUnitList::setNumEntries(int iNum)
{
	CvExtraTrainedUnit* paEntries = ((iNum > 0) ? new CvExtraTrainedUnit[iNum] : NULL);
	int iI;

	for (iI = 0; iI < std::min(iNum, m_iNumEntries); iI++)
	{
		paEntries[iI] = m_paEntries[iI];
	}
	SAFE_DELETE_ARRAY(m_paEntries);
	m_paEntries = paEntries;
	m_iNumEntries = iNum;
}

// The node ExtraTrainedUnits under the current node, if it is there
void CvExtraTrainedUnitList::read(CvXMLLoadUtility* pXML)
{
	clear();

	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "ExtraTrainedUnits"))
	{
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "ExtraTrainedUnit"))
		{
			do
			{
				setNumEntries(m_iNumEntries + 1);
				m_paEntries[m_iNumEntries - 1].read(pXML);
			}
			while (gDLL->getXMLIFace()->LocateNextSiblingNodeByTagName(pXML->GetXML(), "ExtraTrainedUnit"));

			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

void CvExtraTrainedUnitList::read(FDataStreamBase* pStream)
{
	int iNum = 0;
	int iI;

	pStream->Read(&iNum);
	clear();
	setNumEntries(iNum);
	for (iI = 0; iI < iNum; iI++)
	{
		m_paEntries[iI].read(pStream);
	}
}

void CvExtraTrainedUnitList::write(FDataStreamBase* pStream) const
{
	int iI;

	pStream->Write(m_iNumEntries);
	for (iI = 0; iI < m_iNumEntries; iI++)
	{
		m_paEntries[iI].write(pStream);
	}
}

void CvExtraTrainedUnitList::clear()
{
	setNumEntries(0);
}

// The units are loaded. szOwner: the type of the trait or the building
void CvExtraTrainedUnitList::resolveUnits(const char* szOwner)
{
	char szMessage[1024];
	int iI, iJ;

	for (iI = 0; iI < m_iNumEntries; iI++)
	{
		CvExtraTrainedUnit& kEntry = m_paEntries[iI];

		kEntry.aiUnitTypes.clear();
		for (iJ = 0; iJ < (int)kEntry.aszUnitTypes.size(); iJ++)
		{
			int iUnit = GC.getInfoTypeForString(kEntry.aszUnitTypes[iJ].GetCString(), true);

			if (iUnit == -1)
			{
				sprintf(szMessage, "ExtraTrainedUnits/UnitTypes of %s: %s is not a unit", szOwner, kEntry.aszUnitTypes[iJ].GetCString());
				gDLL->MessageBox(szMessage, "XML Error");
			}
			else
			{
				kEntry.aiUnitTypes.push_back(iUnit);
			}
		}
	}
}

bool CvExtraTrainedUnitList::isEmpty() const
{
	return (m_iNumEntries == 0);
}

int CvExtraTrainedUnitList::getNumEntries() const
{
	return m_iNumEntries;
}

const CvExtraTrainedUnit& CvExtraTrainedUnitList::getEntry(int iEntry) const
{
	return m_paEntries[iEntry];
}

// iCostPercent of the entries for the unit
int CvExtraTrainedUnitList::getCostPercent(int iUnit) const
{
	int iPercent = 0;
	int iI;

	for (iI = 0; iI < m_iNumEntries; iI++)
	{
		iPercent += (m_paEntries[iI].isUnit(iUnit) ? m_paEntries[iI].iCostPercent : 0);
	}

	return iPercent;
}

// How many extra units 100 trained units bring: 100 is one for each
int CvExtraTrainedUnitList::getUnitsPercent(int iUnit) const
{
	int iPercent = 0;
	int iI;

	for (iI = 0; iI < m_iNumEntries; iI++)
	{
		iPercent += (m_paEntries[iI].isUnit(iUnit) ? 100 * m_paEntries[iI].iExtraUnits / std::max(1, m_paEntries[iI].iEveryTimes) : 0);
	}

	return iPercent;
}

// The traits and the buildings after the units are loaded (also from the cache)
void resolveExtraTrainedUnits()
{
	int iI;

	for (iI = 0; iI < GC.getNumTraitInfos(); iI++)
	{
		GC.getTraitInfo((TraitTypes)iI).resolveExtraTrainedUnits();
	}

	g_aeExtraTrainedUnitsBuildings.clear();
	for (iI = 0; iI < GC.getNumBuildingInfos(); iI++)
	{
		GC.getBuildingInfo((BuildingTypes)iI).resolveExtraTrainedUnits();
		if (!GC.getBuildingInfo((BuildingTypes)iI).getExtraTrainedUnits().isEmpty())
		{
			g_aeExtraTrainedUnitsBuildings.push_back((BuildingTypes)iI);
		}
	}
}


// --- CvTraitInfo, CvBuildingInfo

const CvExtraTrainedUnitList& CvTraitInfo::getExtraTrainedUnits() const
{
	return m_kExtraTrainedUnits;
}

void CvTraitInfo::resolveExtraTrainedUnits()
{
	m_kExtraTrainedUnits.resolveUnits(getType());
}

int CvTraitInfo::getExtraTrainedUnitsPercent(int iUnit) const
{
	return m_kExtraTrainedUnits.getUnitsPercent(iUnit);
}

int CvTraitInfo::getExtraTrainedUnitsCostPercent(int iUnit) const
{
	return m_kExtraTrainedUnits.getCostPercent(iUnit);
}

const CvExtraTrainedUnitList& CvBuildingInfo::getExtraTrainedUnits() const
{
	return m_kExtraTrainedUnits;
}

void CvBuildingInfo::resolveExtraTrainedUnits()
{
	m_kExtraTrainedUnits.resolveUnits(getType());
}

int CvBuildingInfo::getExtraTrainedUnitsPercent(int iUnit) const
{
	return m_kExtraTrainedUnits.getUnitsPercent(iUnit);
}

int CvBuildingInfo::getExtraTrainedUnitsCostPercent(int iUnit) const
{
	return m_kExtraTrainedUnits.getCostPercent(iUnit);
}


// --- CvCity

// % to the cost of the unit from the buildings of the city (the traits: CvPlayer::getProductionNeeded)
int CvCity::getExtraTrainedUnitsCostPercent(UnitTypes eUnit) const
{
	int iPercent = 0;
	int iI;

	for (iI = 0; iI < (int)g_aeExtraTrainedUnitsBuildings.size(); iI++)
	{
		if (getNumActiveBuilding(g_aeExtraTrainedUnitsBuildings[iI]) > 0)
		{
			iPercent += GC.getBuildingInfo(g_aeExtraTrainedUnitsBuildings[iI]).getExtraTrainedUnitsCostPercent(eUnit);
		}
	}

	return iPercent;
}

// How many extra units 100 trained units of the type bring here, from the traits and the buildings
int CvCity::getExtraTrainedUnitsPercent(UnitTypes eUnit) const
{
	int iPercent = GET_PLAYER(getOwnerINLINE()).sumTraitValues(&CvTraitInfo::getExtraTrainedUnitsPercent, eUnit);
	int iI;

	for (iI = 0; iI < (int)g_aeExtraTrainedUnitsBuildings.size(); iI++)
	{
		if (getNumActiveBuilding(g_aeExtraTrainedUnitsBuildings[iI]) > 0)
		{
			iPercent += GC.getBuildingInfo(g_aeExtraTrainedUnitsBuildings[iI]).getExtraTrainedUnitsPercent(eUnit);
		}
	}

	return iPercent;
}

// The counts of iEveryTimes are records of the Actions with a negative place, which no Action has
static int getExtraTrainedUnitRecord(int iEntry)
{
	return -1 - iEntry;
}

// The entries of one trait or building that the next unit meets. bCount: this is that unit
static void addTrainedUnitEntries(const CvExtraTrainedUnitList& kList, CvActionRecordList& kRecords, int iOwner, int iInfo, UnitTypes eUnit, bool bCount, std::vector<CvExtraTrainedUnit>& aEntries)
{
	int iMet;
	int iI;

	for (iI = 0; iI < kList.getNumEntries(); iI++)
	{
		const CvExtraTrainedUnit& kEntry = kList.getEntry(iI);

		if (!kEntry.isUnit(eUnit))
		{
			continue;
		}
		if (kEntry.iEveryTimes > 1)
		{
			if (bCount)
			{
				iMet = ++kRecords.get(iOwner, iInfo, getExtraTrainedUnitRecord(iI)).iMet;
			}
			else
			{
				const CvActionRecord* pRecord = kRecords.find(iOwner, iInfo, getExtraTrainedUnitRecord(iI));
				iMet = ((pRecord != NULL) ? pRecord->iMet : 0) + 1;
			}
			if (iMet % kEntry.iEveryTimes != 0)
			{
				continue;
			}
		}
		aEntries.push_back(kEntry);
	}
}

// The same for the traits of the owner and the buildings of the city
static void getTrainedUnitEntries(CvCity& kCity, UnitTypes eUnit, bool bCount, std::vector<CvExtraTrainedUnit>& aEntries)
{
	CvPlayer& kOwner = GET_PLAYER(kCity.getOwnerINLINE());
	const std::vector<TraitTypes>& aeTraits = kOwner.getHeldTraits();
	int iI;

	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		addTrainedUnitEntries(GC.getTraitInfo(aeTraits[iI]).getExtraTrainedUnits(), kOwner.getActionRecords(), ACTION_OWNER_TRAIT, aeTraits[iI], eUnit, bCount, aEntries);
	}
	for (iI = 0; iI < (int)g_aeExtraTrainedUnitsBuildings.size(); iI++)
	{
		if (kCity.getNumActiveBuilding(g_aeExtraTrainedUnitsBuildings[iI]) > 0)
		{
			addTrainedUnitEntries(GC.getBuildingInfo(g_aeExtraTrainedUnitsBuildings[iI]).getExtraTrainedUnits(), kCity.getActionRecords(), ACTION_OWNER_BUILDING, g_aeExtraTrainedUnitsBuildings[iI], eUnit, bCount, aEntries);
		}
	}
}

// The extra units that the next trained unit of the type brings
int CvCity::getNextExtraTrainedUnits(UnitTypes eUnit) const
{
	std::vector<CvExtraTrainedUnit> aEntries;
	int iUnits = 0;
	int iI;

	getTrainedUnitEntries(const_cast<CvCity&>(*this), eUnit, false, aEntries);	// changes nothing without bCount
	for (iI = 0; iI < (int)aEntries.size(); iI++)
	{
		iUnits += aEntries[iI].iExtraUnits;
	}

	return iUnits;
}

// The city has trained pUnit: the units that come with it. They have its role for the AI, go to the same rally point and, as it does,
// move from the next turn on
void CvCity::createExtraTrainedUnits(const CvUnit* pUnit)
{
	CvPlayer& kOwner = GET_PLAYER(getOwnerINLINE());
	UnitTypes eUnit = pUnit->getUnitType();
	UnitAITypes eUnitAI = pUnit->AI_getUnitAIType();
	std::vector<CvExtraTrainedUnit> aEntries;
	CvPlot* pRallyPlot = getRallyPlot();
	CvUnit* pExtra;
	int iCreated = 0;
	int iI, iJ;

	getTrainedUnitEntries(*this, eUnit, true, aEntries);

	for (iI = 0; iI < (int)aEntries.size(); iI++)
	{
		for (iJ = 0; iJ < aEntries[iI].iExtraUnits; iJ++)
		{
			pExtra = kOwner.initUnit(eUnit, getX_INLINE(), getY_INLINE(), eUnitAI);
			pExtra->finishMoves();
			addProductionExperience(pExtra, false, aEntries[iI].iExperiencePercent);
			iCreated++;

			if (pRallyPlot != NULL)
			{
				pExtra->getGroup()->pushMission(MISSION_MOVE_TO, pRallyPlot->getX_INLINE(), pRallyPlot->getY_INLINE());
			}
			if (isHuman())
			{
				if (kOwner.isOption(PLAYEROPTION_START_AUTOMATED))
				{
					pExtra->automate(AUTOMATE_BUILD);
				}
				if (kOwner.isOption(PLAYEROPTION_MISSIONARIES_AUTOMATED))
				{
					pExtra->automate(AUTOMATE_RELIGION);
				}
			}
			if (pExtra->getDomainType() == DOMAIN_AIR && plot()->countNumAirUnits(getTeam()) > getAirUnitCapacity(getTeam()))
			{
				pExtra->jumpToNearestValidPlot();	// as the trained unit: can destroy it
			}
		}
	}

	if (iCreated > 0 && isHuman())
	{
		gDLL->getInterfaceIFace()->addMessage(getOwnerINLINE(), false, GC.getEVENT_MESSAGE_TIME(), gDLL->getText("TXT_KEY_MISC_EXTRA_TRAINED_UNITS", GC.getUnitInfo(eUnit).getTextKeyWide(), iCreated, getNameKey()),
			NULL, MESSAGE_TYPE_MINOR_EVENT, GC.getUnitInfo(eUnit).getButton(), (ColorTypes)GC.getInfoTypeForString("COLOR_WHITE"), getX_INLINE(), getY_INLINE(), true, true);
	}
}


// --- AI

// AI_bestUnitAI: units that come in numbers are worth more. Half of the gain in units for the production counts, so that the AI
// still trains what it needs besides them
int CvCityAI::AI_extraTrainedUnitsValue(int iValue, UnitTypes eUnit) const
{
	int iUnitsPercent = getExtraTrainedUnitsPercent(eUnit);

	if (iUnitsPercent <= 0)
	{
		return iValue;
	}
	iUnitsPercent = 100 * (100 + iUnitsPercent) / std::max(1, 100 + getExtraTrainedUnitsCostPercent(eUnit) + GET_PLAYER(getOwnerINLINE()).sumTraitValues(&CvTraitInfo::getExtraTrainedUnitsCostPercent, eUnit));

	return iValue * (100 + iUnitsPercent) / 200;
}

// AI_buildingValueThreshold: the share of the military units of the city that the building multiplies
int CvCityAI::AI_extraTrainedUnitsBuildingValue(BuildingTypes eBuilding) const
{
	const CvBuildingInfo& kBuilding = GC.getBuildingInfo(eBuilding);
	CvPlayer& kOwner = GET_PLAYER(getOwnerINLINE());
	int iPercent = 0;
	int iUnits = 0;
	int iI;

	if (kBuilding.getExtraTrainedUnits().isEmpty())
	{
		return 0;
	}

	for (iI = 0; iI < kOwner.getNumTrainableUnits(); iI++)
	{
		UnitTypes eUnit = (UnitTypes)kOwner.getTrainableUnit(iI);

		if (eUnit != NO_UNIT && GC.getUnitInfo(eUnit).getCombat() > 0 && canTrain(eUnit))
		{
			iPercent += kBuilding.getExtraTrainedUnitsPercent(eUnit) - kBuilding.getExtraTrainedUnitsCostPercent(eUnit);
			iUnits++;
		}
	}

	return ((iUnits > 0) ? iPercent / iUnits : 0);
}


// --- Texts

static void addNames(CvWString& szList, const CvWString& szName)
{
	szList += (szList.empty() ? L"" : L", ");
	szList += szName;
}

// The units of an entry as a list with links
static CvWString getEntryUnits(const CvExtraTrainedUnit& kEntry)
{
	CvWString szUnits;
	CvWString szDomains;
	int iI;

	for (iI = 0; iI < (int)kEntry.aiUnitCombats.size(); iI++)
	{
		addNames(szUnits, getLinkText(GC.getUnitCombatInfo((UnitCombatTypes)kEntry.aiUnitCombats[iI]).getDescription()));
	}
	for (iI = 0; iI < (int)kEntry.aiUnitClasses.size(); iI++)
	{
		addNames(szUnits, getLinkText(GC.getUnitClassInfo((UnitClassTypes)kEntry.aiUnitClasses[iI]).getDescription()));
	}
	for (iI = 0; iI < (int)kEntry.aiUnitTypes.size(); iI++)
	{
		addNames(szUnits, getLinkText(GC.getUnitInfo((UnitTypes)kEntry.aiUnitTypes[iI]).getDescription()));
	}
	for (iI = 0; iI < (int)kEntry.aiDomains.size(); iI++)
	{
		addNames(szDomains, GC.getDomainInfo((DomainTypes)kEntry.aiDomains[iI]).getDescription());
	}

	if (szUnits.empty())
	{
		return (szDomains.empty() ? gDLL->getText("TXT_KEY_EXTRA_TRAINED_UNITS_ANY") : szDomains);
	}

	return (szDomains.empty() ? szUnits : szUnits + L" (" + szDomains + L")");
}

// The help of a trait or a building. pcNewline: the line break of the caller, with its indentation
void appendExtraTrainedUnitsHelp(CvWStringBuffer& szBuffer, const CvExtraTrainedUnitList& kList, const wchar* pcNewline)
{
	int iI;

	for (iI = 0; iI < kList.getNumEntries(); iI++)
	{
		const CvExtraTrainedUnit& kEntry = kList.getEntry(iI);

		szBuffer.append(pcNewline);
		if (kEntry.iEveryTimes > 1)
		{
			szBuffer.append(gDLL->getText("TXT_KEY_EXTRA_TRAINED_UNITS_EVERY", getEntryUnits(kEntry).GetCString(), kEntry.iExtraUnits, kEntry.iEveryTimes));
		}
		else
		{
			szBuffer.append(gDLL->getText("TXT_KEY_EXTRA_TRAINED_UNITS", getEntryUnits(kEntry).GetCString(), kEntry.iExtraUnits));
		}
		szBuffer.append(pcNewline);
		szBuffer.append(L"  ");
		szBuffer.append(gDLL->getText("TXT_KEY_EXTRA_TRAINED_UNITS_EXPERIENCE", kEntry.iExperiencePercent));
		if (kEntry.iCostPercent != 0)
		{
			szBuffer.append(pcNewline);
			szBuffer.append(L"  ");
			szBuffer.append(gDLL->getText("TXT_KEY_EXTRA_TRAINED_UNITS_COST", kEntry.iCostPercent));
		}
	}
}

// The help of a unit in the city that would train it
void appendNextExtraTrainedUnits(CvWStringBuffer& szBuffer, const CvCity* pCity, UnitTypes eUnit)
{
	int iUnits = ((pCity != NULL) ? pCity->getNextExtraTrainedUnits(eUnit) : 0);

	if (iUnits > 0)
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_UNIT_EXTRA_TRAINED_UNITS", iUnits));
	}
}
