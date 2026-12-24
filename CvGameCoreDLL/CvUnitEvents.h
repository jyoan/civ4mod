#pragma once

// CvUnitEvents.h (added by Trait Workshop)
//
// What happens to a single unit: the events of the unit types (CvUnitInfo) and of the promotions (CvPromotionInfo). Both have the
// same events, each as a Python hook (<PyOnMove>) and as When of the Actions (<When>OnMove</When>, CvActions.h). To add an event
//   - a line in UNIT_EVENT_LIST
//   - a line in g_aUnitActionEvents (CvActions.cpp) and in UNIT_HOOK_ARGUMENTS (CvHookInterface.py) with its arguments
//   - CvUnit::doUnitEvent where it happens
//   - the tag in the Schema (CIV4UnitSchema.xml: UnitInfo and PromotionInfo) and the text of When

#ifndef CV_UNIT_EVENTS_H
#define CV_UNIT_EVENTS_H

#include "CvActions.h"

class CvUnit;

// The end of the name UNIT_EVENT_ and the XML tag of the Python hook
#define UNIT_EVENT_LIST(X) \
	X(CREATED, "PyOnCreated") \
	X(DEATH, "PyOnDeath") \
	X(COMBAT_WIN, "PyOnCombatWin") \
	X(COMBAT_LOSS, "PyOnCombatLoss") \
	X(WITHDRAW, "PyOnWithdraw") \
	X(BEGIN_TURN, "PyOnBeginTurn") \
	X(MOVE, "PyOnMove") \
	X(IMPROVEMENT_BUILT, "PyOnImprovementBuilt") \
	X(PILLAGE, "PyOnPillage") \
	X(CITY_CAPTURED, "PyOnCityCaptured") \
	X(PROMOTED, "PyOnPromoted") \
	X(SPREAD_RELIGION, "PyOnSpreadReligion") \
	X(SPREAD_CORPORATION, "PyOnSpreadCorporation")

enum UnitEventTypes
{
#define UNIT_EVENT_ENUM(eName, szTag) UNIT_EVENT_##eName,
	UNIT_EVENT_LIST(UNIT_EVENT_ENUM)
#undef UNIT_EVENT_ENUM

	NUM_UNIT_EVENT_TYPES
};

// The Python hooks and the Actions of a unit type or a promotion
class CvUnitEvents
{
public:
	CvUnitEvents();

	void read(CvXMLLoadUtility* pXML);
	// The caches of the infos
	void read(FDataStreamBase* pStream, int iActionVersion);	// iActionVersion: see ACTION_STREAM_VERSION (CvActions.h)
	void write(FDataStreamBase* pStream) const;
	void setPython(UnitEventTypes eEvent, const CvString& szExpression);	// for the caches from before CvUnitEvents
	// After all the infos are loaded
	void resolveTypes(ActionOwnerTypes eOwner, int iInfo, const char* szOwner);

	bool has(UnitEventTypes eEvent) const;					// a hook or an Action
	const char* getPython(UnitEventTypes eEvent) const;		// the expression of the hook, or an empty string
	const char* getPythonByTag(const char* szTag) const;	// the same by the XML tag ("PyOnMove")
	const CvActionList& getActions() const;
	bool hasMoveStop() const;		// an Action of OnMove with bFinishMoves that is known beforehand (CvActionList::hasMoveStop)
	bool isMoveStop(CvUnit* pUnit, CvPlot* pPlot) const;

	// First the Actions, then the hook. kArgs: the unit, then the arguments of the event
	void doEvent(CvUnit* pUnit, ActionOwnerTypes eOwner, int iInfo, UnitEventTypes eEvent, const CvTraitHookArgs& kArgs) const;

protected:
	CvString m_aszPython[NUM_UNIT_EVENT_TYPES];
	CvActionList m_kActions;
	int m_iEvents;		// a bit for each event with a hook or an Action
	bool m_bMoveStop;	// hasMoveStop(), kept up to date by updateEvents()

	void updateEvents();
};

#endif
