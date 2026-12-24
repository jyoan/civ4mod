#pragma once

// CvInfoEvents.h (added by Trait Workshop)
//
// The events of the infos that are not units: the buildings, techs, civics, religions, corporations, projects and improvements.
// Each event of an info is a Python hook (<PyOnBuilt>) and has the Actions of the info (<When>OnBuilt</When>,
// CvActions.h). CvUnitEvents.h is the same for the units and the promotions. To add an event
//   - a line in the enum and in the tags of its kind (CvInfoEvents.cpp)
//   - a line in the table of its kind in CvActions.cpp (g_aBuildingActionEvents etc.) with the arguments of its hook, and in
//     INFO_HOOK_ARGUMENTS (CvHookInterface.py). The info itself is never an argument: Python gets it as eBuilding, eTech etc.
//   - CvInfoEvents::doEvent where it happens
//   - the tag in the Schema and the text of When
// To add a kind: a value of ActionOwnerTypes (at the end), a line in g_aInfoEventKinds, the members of the info (CvInfoEvents
// m_kEvents, the reading of the XML and of the cache, resolveActions), and a line in CvHookErrors.py

#ifndef CV_INFO_EVENTS_H
#define CV_INFO_EVENTS_H

#include "CvActions.h"

enum BuildingEventTypes
{
	BUILDING_EVENT_BUILT,			// the city completes it by production
	BUILDING_EVENT_BEGIN_TURN,		// each turn, in each city that has it
	BUILDING_EVENT_CITY_ACQUIRED,	// the player gets a city that has it
	BUILDING_EVENT_CITY_LOST,		// the player loses a city that had it

	NUM_BUILDING_EVENT_TYPES
};

enum TechEventTypes
{
	TECH_EVENT_DISCOVERED,			// the team gets it: once for each player of the team

	NUM_TECH_EVENT_TYPES
};

enum CivicEventTypes
{
	CIVIC_EVENT_ADOPT,
	CIVIC_EVENT_REVOKE,
	CIVIC_EVENT_BEGIN_TURN,			// each turn while the player has it

	NUM_CIVIC_EVENT_TYPES
};

enum ReligionEventTypes
{
	RELIGION_EVENT_FOUNDED,			// the player founds it, in its holy city
	RELIGION_EVENT_SPREAD,			// it spreads to a city (announced, as PyOnReligionSpread)

	NUM_RELIGION_EVENT_TYPES
};

enum CorporationEventTypes
{
	CORPORATION_EVENT_FOUNDED,		// the player founds it, in its headquarters
	CORPORATION_EVENT_SPREAD,		// it spreads to a city

	NUM_CORPORATION_EVENT_TYPES
};

enum ProjectEventTypes
{
	PROJECT_EVENT_BUILT,			// a city completes it

	NUM_PROJECT_EVENT_TYPES
};

enum ImprovementEventTypes
{
	IMPROVEMENT_EVENT_BUILT,		// a unit finishes it
	IMPROVEMENT_EVENT_PILLAGE,		// a unit of the player pillages it
	IMPROVEMENT_EVENT_PILLAGED,		// a unit of another player pillages it on a plot of the player

	NUM_IMPROVEMENT_EVENT_TYPES
};

const int MAX_INFO_EVENTS = 8;		// the most events of a kind
const int MAX_ACTION_EVENT_CITIES = 4;	// the cities among the arguments of an event that doEvent watches

// The kinds of infos: the owners of ActionOwnerTypes from ACTION_OWNER_BUILDING on
bool isInfoEventOwner(ActionOwnerTypes eOwner);
int getNumInfoEvents(ActionOwnerTypes eOwner);
const char* getInfoEventTag(ActionOwnerTypes eOwner, int iEvent);	// the XML tag of the hook: "PyOnBuilt"
const char* getInfoEventWhen(ActionOwnerTypes eOwner, int iEvent);	// the same without "Py", the When of the Actions: "OnBuilt"
const char* getInfoEventKind(ActionOwnerTypes eOwner);				// "Building": the name in CyGlobalContext and CvHookInterface.py

// The Python hooks and the Actions of an info that is not a unit
class CvInfoEvents
{
public:
	CvInfoEvents();

	void read(CvXMLLoadUtility* pXML, ActionOwnerTypes eOwner);
	// The caches of the infos
	void read(FDataStreamBase* pStream, ActionOwnerTypes eOwner, int iActionVersion);	// iActionVersion: see ACTION_STREAM_VERSION (CvActions.h)
	void write(FDataStreamBase* pStream) const;
	void setPython(ActionOwnerTypes eOwner, int iEvent, const CvString& szExpression);	// for the caches from before CvInfoEvents
	// After all the infos are loaded
	void resolveTypes(ActionOwnerTypes eOwner, int iInfo, const char* szOwner);

	bool has(int iEvent) const;							// a hook or an Action
	const char* getPython(int iEvent) const;			// the expression of the hook, or an empty string
	const char* getPythonByTag(const char* szTag) const;	// the same by the XML tag ("PyOnBuilt")
	const CvActionList& getActions() const;

	// First the Actions, then the hook. kPlayer: the player of the event. kArgs: the arguments of the event after the info itself
	// (INFO_HOOK_ARGUMENTS of CvHookInterface.py). Called on every computer of a multiplayer game
	void doEvent(CvPlayer& kPlayer, int iInfo, int iEvent, const CvTraitHookArgs& kArgs) const;

protected:
	ActionOwnerTypes m_eOwner;		// the kind of the info; NUM_ACTION_OWNER_TYPES until it is read
	CvString m_aszPython[MAX_INFO_EVENTS];
	CvActionList m_kActions;
	int m_iEvents;		// a bit for each event with a hook or an Action

	void updateEvents();
};

#endif
