// CvInfoEvents.cpp (added by Trait Workshop)
//
// The events of the buildings, techs, civics, religions, corporations, projects and improvements (see CvInfoEvents.h): the hooks and
// the Actions of an info.

#include "CvGameCoreDLL.h"
#include "CvInfoEvents.h"
#include "CvPlayerAI.h"
#include "CvCity.h"
#include "CvInfos.h"
#include "CvGlobals.h"
#include "CvGameCoreUtils.h"
#include "CvXMLLoadUtility.h"
#include "FDataStreamBase.h"

// --- The kinds and their events

static const char* const g_aszBuildingEventTags[NUM_BUILDING_EVENT_TYPES] =
{
	"PyOnBuilt",
	"PyOnBeginTurn",
	"PyOnCityAcquired",
	"PyOnCityLost",
};

static const char* const g_aszTechEventTags[NUM_TECH_EVENT_TYPES] =
{
	"PyOnDiscovered",
};

static const char* const g_aszCivicEventTags[NUM_CIVIC_EVENT_TYPES] =
{
	"PyOnAdopt",
	"PyOnRevoke",
	"PyOnBeginTurn",
};

static const char* const g_aszReligionEventTags[NUM_RELIGION_EVENT_TYPES] =
{
	"PyOnFounded",
	"PyOnSpread",
};

static const char* const g_aszCorporationEventTags[NUM_CORPORATION_EVENT_TYPES] =
{
	"PyOnFounded",
	"PyOnSpread",
};

static const char* const g_aszProjectEventTags[NUM_PROJECT_EVENT_TYPES] =
{
	"PyOnBuilt",
};

static const char* const g_aszImprovementEventTags[NUM_IMPROVEMENT_EVENT_TYPES] =
{
	"PyOnBuilt",
	"PyOnPillage",
	"PyOnPillaged",
};

struct InfoEventKind
{
	const char* szKind;
	const char* const* aszTags;
	int iNumEvents;
};

// In the order of ActionOwnerTypes, from ACTION_OWNER_BUILDING on
static const InfoEventKind g_aInfoEventKinds[] =
{
	{ "Building", g_aszBuildingEventTags, NUM_BUILDING_EVENT_TYPES },
	{ "Tech", g_aszTechEventTags, NUM_TECH_EVENT_TYPES },
	{ "Civic", g_aszCivicEventTags, NUM_CIVIC_EVENT_TYPES },
	{ "Religion", g_aszReligionEventTags, NUM_RELIGION_EVENT_TYPES },
	{ "Corporation", g_aszCorporationEventTags, NUM_CORPORATION_EVENT_TYPES },
	{ "Project", g_aszProjectEventTags, NUM_PROJECT_EVENT_TYPES },
	{ "Improvement", g_aszImprovementEventTags, NUM_IMPROVEMENT_EVENT_TYPES },
};

bool isInfoEventOwner(ActionOwnerTypes eOwner)
{
	return (eOwner >= ACTION_OWNER_BUILDING && eOwner < NUM_ACTION_OWNER_TYPES);
}

int getNumInfoEvents(ActionOwnerTypes eOwner)
{
	return (isInfoEventOwner(eOwner) ? g_aInfoEventKinds[eOwner - ACTION_OWNER_BUILDING].iNumEvents : 0);
}

const char* getInfoEventTag(ActionOwnerTypes eOwner, int iEvent)
{
	FAssertMsg(iEvent >= 0 && iEvent < getNumInfoEvents(eOwner), "Index out of bounds");
	return g_aInfoEventKinds[eOwner - ACTION_OWNER_BUILDING].aszTags[iEvent];
}

const char* getInfoEventWhen(ActionOwnerTypes eOwner, int iEvent)
{
	return getInfoEventTag(eOwner, iEvent) + strlen("Py");
}

const char* getInfoEventKind(ActionOwnerTypes eOwner)
{
	return (isInfoEventOwner(eOwner) ? g_aInfoEventKinds[eOwner - ACTION_OWNER_BUILDING].szKind : "");
}

// --- CvInfoEvents

CvInfoEvents::CvInfoEvents() : m_eOwner(NUM_ACTION_OWNER_TYPES), m_iEvents(0)
{
}

void CvInfoEvents::read(CvXMLLoadUtility* pXML, ActionOwnerTypes eOwner)
{
	int iI;

	m_eOwner = eOwner;
	for (iI = 0; iI < getNumInfoEvents(eOwner); iI++)
	{
		pXML->GetChildXmlValByName(m_aszPython[iI], getInfoEventTag(eOwner, iI));
	}
	m_kActions.read(pXML);
	updateEvents();
}

void CvInfoEvents::read(FDataStreamBase* pStream, ActionOwnerTypes eOwner, int iActionVersion)
{
	int iNum = 0;
	int iI;

	m_eOwner = eOwner;
	pStream->Read(&iNum);
	for (iI = 0; iI < iNum; iI++)
	{
		CvString szExpression;

		pStream->ReadString(szExpression);
		if (iI < getNumInfoEvents(eOwner))
		{
			m_aszPython[iI] = szExpression;
		}
	}
	m_kActions.read(pStream, iActionVersion);
	updateEvents();
}

void CvInfoEvents::write(FDataStreamBase* pStream) const
{
	int iNum = getNumInfoEvents(m_eOwner);
	int iI;

	pStream->Write(iNum);
	for (iI = 0; iI < iNum; iI++)
	{
		pStream->WriteString(m_aszPython[iI]);
	}
	m_kActions.write(pStream);
}

void CvInfoEvents::setPython(ActionOwnerTypes eOwner, int iEvent, const CvString& szExpression)
{
	m_eOwner = eOwner;
	m_aszPython[iEvent] = szExpression;
	updateEvents();
}

void CvInfoEvents::resolveTypes(ActionOwnerTypes eOwner, int iInfo, const char* szOwner)
{
	m_eOwner = eOwner;
	m_kActions.resolveTypes(eOwner, iInfo, szOwner);
	updateEvents();
}

void CvInfoEvents::updateEvents()
{
	int iI;

	m_iEvents = 0;
	for (iI = 0; iI < getNumInfoEvents(m_eOwner); iI++)
	{
		if (!m_aszPython[iI].empty() || m_kActions.hasEvent(getInfoEventWhen(m_eOwner, iI)))
		{
			m_iEvents |= (1 << iI);
		}
	}
}

bool CvInfoEvents::has(int iEvent) const
{
	return ((m_iEvents & (1 << iEvent)) != 0);
}

const char* CvInfoEvents::getPython(int iEvent) const
{
	return m_aszPython[iEvent].GetCString();
}

const char* CvInfoEvents::getPythonByTag(const char* szTag) const
{
	int iI;

	for (iI = 0; iI < getNumInfoEvents(m_eOwner); iI++)
	{
		if (strcmp(szTag, getInfoEventTag(m_eOwner, iI)) == 0)
		{
			return getPython(iI);
		}
	}

	return "";
}

const CvActionList& CvInfoEvents::getActions() const
{
	return m_kActions;
}

void CvInfoEvents::doEvent(CvPlayer& kPlayer, int iInfo, int iEvent, const CvTraitHookArgs& kArgs) const
{
	IDInfo aCities[MAX_ACTION_EVENT_CITIES];
	CvCity* apCities[MAX_ACTION_EVENT_CITIES];
	int iNumCities = 0;
	int iI;
	bool bGone = false;

	// The cities of the arguments: the Python of an Action may remove them before the hook is called
	for (iI = 0; iI < kArgs.getNumArgs() && iNumCities < MAX_ACTION_EVENT_CITIES; iI++)
	{
		CvCity* pCity = kArgs.getCity(iI);

		if (pCity != NULL)
		{
			apCities[iNumCities] = pCity;
			aCities[iNumCities] = pCity->getIDInfo();
			iNumCities++;
		}
	}

	m_kActions.doActions(kPlayer, m_eOwner, iInfo, getInfoEventWhen(m_eOwner, iEvent), kArgs);

	if (!m_aszPython[iEvent].empty())
	{
		for (iI = 0; iI < iNumCities; iI++)
		{
			if (getCity(aCities[iI]) != apCities[iI])
			{
				bGone = true;
			}
		}
		if (!bGone)
		{
			kPlayer.evalHookPython(m_eOwner, iInfo, getInfoEventTag(m_eOwner, iEvent), getPython(iEvent), kArgs, false);
		}
	}
}

// --- The functions of the game that run the events

// OnBuilt or OnBeginTurn of a building of the city. The hook gets the city
void CvCity::doBuildingEvent(BuildingTypes eBuilding, BuildingEventTypes eEvent)
{
	GC.getBuildingInfo(eBuilding).getEvents().doEvent(GET_PLAYER(getOwnerINLINE()), eBuilding, eEvent, CvTraitHookArgs().addCity(this));
}

CvActionRecordList& CvCity::getActionRecords()
{
	return m_kActionRecords;
}

const CvActionRecordList& CvCity::getActionRecords() const
{
	return m_kActionRecords;
}

// OnCityAcquired of the buildings that the new city has, for its new owner (this), and OnCityLost of the buildings that the old
// city had, for the old owner. Both after the traits' hooks of the same events, before a city that is razed goes. The hook gets the
// new city, the other player, bConquest and bTrade. paiOldBuildings: the numbers of the buildings of the old city (acquireCity)
void CvPlayer::doBuildingCityEvents(CvCity* pNewCity, PlayerTypes eOldOwner, const int* paiOldBuildings, bool bConquest, bool bTrade)
{
	IDInfo kCity = pNewCity->getIDInfo();
	int iI;

	if (!isObserver())
	{
		for (iI = 0; iI < GC.getNumBuildingInfos(); iI++)
		{
			if (::getCity(kCity) != pNewCity)
			{
				return;
			}
			if (GC.getBuildingInfo((BuildingTypes)iI).getEvents().has(BUILDING_EVENT_CITY_ACQUIRED) && pNewCity->getNumRealBuilding((BuildingTypes)iI) > 0)
			{
				GC.getBuildingInfo((BuildingTypes)iI).getEvents().doEvent(*this, iI, BUILDING_EVENT_CITY_ACQUIRED, CvTraitHookArgs().addCity(pNewCity).addInt(eOldOwner).addInt(bConquest).addInt(bTrade));
			}
		}
	}

	if (eOldOwner != NO_PLAYER && GET_PLAYER(eOldOwner).isAlive() && !GET_PLAYER(eOldOwner).isObserver())
	{
		for (iI = 0; iI < GC.getNumBuildingInfos(); iI++)
		{
			if (::getCity(kCity) != pNewCity)
			{
				return;
			}
			if (GC.getBuildingInfo((BuildingTypes)iI).getEvents().has(BUILDING_EVENT_CITY_LOST) && paiOldBuildings[iI] > 0)
			{
				GC.getBuildingInfo((BuildingTypes)iI).getEvents().doEvent(GET_PLAYER(eOldOwner), iI, BUILDING_EVENT_CITY_LOST, CvTraitHookArgs().addCity(pNewCity).addInt(getID()).addInt(bConquest).addInt(bTrade));
			}
		}
	}
}

// OnDiscovered of a tech, once for each player of the team. bFirst: the team is the first to have it. The hook gets bFirst
void CvPlayer::doTechEvent(TechTypes eTech, bool bFirst)
{
	if (!isObserver())
	{
		GC.getTechInfo(eTech).getEvents().doEvent(*this, eTech, TECH_EVENT_DISCOVERED, CvTraitHookArgs().addInt(bFirst ? 1 : 0));
	}
}

// OnAdopt, OnRevoke or OnBeginTurn of a civic of the player. The hook gets nothing but the civic
void CvPlayer::doCivicEvent(CivicTypes eCivic, CivicEventTypes eEvent)
{
	if (!isObserver())
	{
		GC.getCivicInfo(eCivic).getEvents().doEvent(*this, eCivic, eEvent, CvTraitHookArgs());
	}
}

// OnBeginTurn of each civic that the player has
void CvPlayer::doCivicBeginTurnEvents()
{
	int iOption;
	int iSlot;

	if (isBarbarian())
	{
		return;
	}

	for (iOption = 0; iOption < GC.getNumCivicOptionInfos(); iOption++)
	{
		for (iSlot = 0; iSlot < getNumCivicSlots((CivicOptionTypes)iOption); iSlot++)
		{
			CivicTypes eCivic = getCivicSlot((CivicOptionTypes)iOption, iSlot);

			if (eCivic != NO_CIVIC && GC.getCivicInfo(eCivic).getEvents().has(CIVIC_EVENT_BEGIN_TURN))
			{
				doCivicEvent(eCivic, CIVIC_EVENT_BEGIN_TURN);
			}
		}
	}
}

// OnFounded or OnSpread of a religion, in the city of the player (the holy city, the city it spreads to). The hook gets the city
void CvPlayer::doReligionEvent(ReligionTypes eReligion, ReligionEventTypes eEvent, CvCity* pCity)
{
	if (!isObserver() && GC.getReligionInfo(eReligion).getEvents().has(eEvent))
	{
		GC.getReligionInfo(eReligion).getEvents().doEvent(*this, eReligion, eEvent, CvTraitHookArgs().addCity(pCity));
	}
}

// OnFounded or OnSpread of a corporation (the headquarters, the city it spreads to). The hook gets the city
void CvPlayer::doCorporationEvent(CorporationTypes eCorporation, CorporationEventTypes eEvent, CvCity* pCity)
{
	if (!isObserver() && GC.getCorporationInfo(eCorporation).getEvents().has(eEvent))
	{
		GC.getCorporationInfo(eCorporation).getEvents().doEvent(*this, eCorporation, eEvent, CvTraitHookArgs().addCity(pCity));
	}
}

// OnBuilt of a project, in the city that completes it. The hook gets the city
void CvPlayer::doProjectEvent(ProjectTypes eProject, CvCity* pCity)
{
	if (!isObserver() && GC.getProjectInfo(eProject).getEvents().has(PROJECT_EVENT_BUILT))
	{
		GC.getProjectInfo(eProject).getEvents().doEvent(*this, eProject, PROJECT_EVENT_BUILT, CvTraitHookArgs().addCity(pCity));
	}
}

// The events of an improvement. OnBuilt: pUnit built it on pPlot (the hook gets pUnit and pPlot). OnPillage: pUnit pillaged it on a plot
// of eOther (NO_PLAYER for none): pUnit, pPlot and eOther. OnPillaged: the unit of eOther pillaged it on a plot of this player: pPlot
// and eOther
void CvPlayer::doImprovementEvent(ImprovementTypes eImprovement, ImprovementEventTypes eEvent, CvUnit* pUnit, CvPlot* pPlot, PlayerTypes eOther)
{
	CvTraitHookArgs kArgs;

	if (isObserver() || !GC.getImprovementInfo(eImprovement).getEvents().has(eEvent))
	{
		return;
	}

	if (eEvent == IMPROVEMENT_EVENT_BUILT)
	{
		kArgs.addUnit(pUnit).addPlot(pPlot);
	}
	else if (eEvent == IMPROVEMENT_EVENT_PILLAGE)
	{
		kArgs.addUnit(pUnit).addPlot(pPlot).addInt(eOther);
	}
	else
	{
		kArgs.addPlot(pPlot).addInt(eOther);
	}

	GC.getImprovementInfo(eImprovement).getEvents().doEvent(*this, eImprovement, eEvent, kArgs);
}

// OnPillage and OnPillaged of the improvement that the unit pillaged on pPlot, before the events of the unit. False if an Action
// removed the unit: nothing more may use it
bool CvUnit::doImprovementPillageEvents(ImprovementTypes eImprovement, CvPlot* pPlot)
{
	IDInfo kUnit = getIDInfo();
	PlayerTypes ePillager = getOwnerINLINE();
	PlayerTypes ePlotOwner = pPlot->getOwnerINLINE();

	if (eImprovement == NO_IMPROVEMENT)
	{
		return true;
	}

	GET_PLAYER(ePillager).doImprovementEvent(eImprovement, IMPROVEMENT_EVENT_PILLAGE, this, pPlot, ePlotOwner);
	if (ePlotOwner != NO_PLAYER && ePlotOwner != ePillager)
	{
		GET_PLAYER(ePlotOwner).doImprovementEvent(eImprovement, IMPROVEMENT_EVENT_PILLAGED, NULL, pPlot, ePillager);
	}

	return (::getUnit(kUnit) == this);
}
