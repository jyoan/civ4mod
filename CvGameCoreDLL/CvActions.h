#pragma once

// CvActions.h (added by Trait Workshop)
//
// Actions: what happens at an event of the game, written in the XML without Python. An info (a trait, a unit, a promotion) has a list of
//   <Action>
//     <When>OnCityFounded</When>          the event: the tag of the Python hook without "Py"
//     <If> ... </If>                      the conditions, all of them (none: always)
//     <Do> ... </Do>                      the effects, all of them
//     <iAIValue>100</iAIValue>            how much the AI wants the info for this Action (added to the iAIWeight of the info)
//   </Action>
// CvActions.cpp has everything: the tables of the events, the conditions and the effects, the reading, the checks, the effects and
// the help text. An info needs a CvActionList, a call of read() and resolveTypes(), and doActions() where the event happens.

#ifndef CV_ACTIONS_H
#define CV_ACTIONS_H

class CvXMLLoadUtility;
class CvPlayer;
class CvCity;
class CvUnit;
class CvPlot;
class CvTraitHookArgs;
class FDataStreamBase;
struct CvAction;

// The kinds of infos that have Actions. Saved with the records of the player: add new kinds at the end
enum ActionOwnerTypes
{
	ACTION_OWNER_TRAIT,
	ACTION_OWNER_UNIT,			// CvUnitEvents.h
	ACTION_OWNER_PROMOTION,
	ACTION_OWNER_BUILDING,		// from here on CvInfoEvents.h
	ACTION_OWNER_TECH,
	ACTION_OWNER_CIVIC,
	ACTION_OWNER_RELIGION,
	ACTION_OWNER_CORPORATION,
	ACTION_OWNER_PROJECT,
	ACTION_OWNER_IMPROVEMENT,

	NUM_ACTION_OWNER_TYPES
};

// What a player (Actions of a trait) or a unit (of its type and its promotions) remembers of an Action with iEveryTimes, iMaxTimes or
// bOncePerTurn. Saved
struct CvActionRecord
{
	int iOwner;			// ActionOwnerTypes
	int iInfo;			// the trait etc.
	int iAction;		// the place in its list
	int iMet;			// iEveryTimes: how often the other conditions were met
	int iDone;			// iMaxTimes: how often it happened
	int iLastTurn;		// bOncePerTurn: the last turn it happened, -1 for never
};

// The records of a player or a unit. Only the Actions that count have one
class CvActionRecordList
{
public:
	void clear();
	CvActionRecord& get(int iOwner, int iInfo, int iAction);	// made when there is none. Valid until the next call
	const CvActionRecord* find(int iOwner, int iInfo, int iAction) const;	// NULL when there is none
	void read(FDataStreamBase* pStream);
	void write(FDataStreamBase* pStream) const;

protected:
	std::vector<CvActionRecord> m_aRecords;
};

// The version of the Actions in the cache of the infos: 0: before iAIValue, 1: before bOutmatched and bInvaded of If, 2: before
// LeaderType of Do and iMaxPopulation of CityCondition, 3: before bDefensivePact of If, 4: before iCombatLevel of Do
const int ACTION_STREAM_VERSION = 6;

// A named Action of a trait as a goal, with what the player has done for it: for the screen of bActionProgressScreen
// (added by Trait Workshop). Actions with the same Description are ways to the same goal
struct CvActionGoal
{
	CvString szName;			// Description of the Action: a text key
	bool bDone;
	int iCount;					// how far, of iNeeded; iNeeded 0 when there is nothing to count
	int iNeeded;
	bool bPercent;				// iCount and iNeeded are percent
	bool bFinal;				// If/PrereqAndTraits: it needs what other goals give
	std::vector<int> aiTraits;	// the traits that Do gives
	CvWString szReward;			// what Do gives; only with details
	CvWString szHelp;			// the lines of the help; only with details

	CvActionGoal() : bDone(false), iCount(0), iNeeded(0), bPercent(false), bFinal(false) {}
};

class CvActionList
{
public:
	CvActionList();
	CvActionList(const CvActionList& kOther);
	~CvActionList();
	CvActionList& operator=(const CvActionList& kOther);

	// Reads the node Actions under the current node, if it is there. The names of the types stay strings
	void read(CvXMLLoadUtility* pXML);
	// The caches of the infos, before resolveTypes()
	void read(FDataStreamBase* pStream, int iVersion);	// iVersion: see ACTION_STREAM_VERSION (the uiFlag of the info knows)
	void write(FDataStreamBase* pStream) const;
	// After all the infos are loaded: finds the types and shows the mistakes of the XML (a message box). szOwner: the type of the info
	void resolveTypes(ActionOwnerTypes eOwner, int iInfo, const char* szOwner);

	int getNumActions() const;
	bool hasEvent(const char* szWhen) const;	// an Action that can run at the event
	const char* getWhen(int i) const;			// "OnCityFounded"; empty for an Action that cannot run (a mistake in the XML)
	const char* getPython(int i) const;			// Do/Python, or an empty string
	const char* getPyCondition(int i) const;	// If/PyCondition, or an empty string
	// "When you found a city (Capital): 1 Scout"; empty with bHidden. bShowRecord: with the numbers of the active player so far
	CvWString getHelpText(int i, bool bShowRecord) const;

	// The named Actions as goals of kPlayer, one for each Description. bDetails: also the counts on the way (which look over the map,
	// the cities and the units) and the texts, which are those the active player reads
	void getGoals(const CvPlayer& kPlayer, std::vector<CvActionGoal>& aGoals, bool bDetails) const;

	// OnMove stops the unit for sure (bFinishMoves): hasMoveStop() for any tile, isMoveStop() for the tile pPlot that the unit enters.
	// Only an Action that depends on no chance, count, turn or Python is known beforehand. The path of the unit uses it
	bool hasMoveStop() const;
	bool isMoveStop(CvUnit* pUnit, CvPlot* pPlot) const;

	// For the evaluations of the AI of kPlayer, added where they add the iAIWeight of the info iInfo: the sum of iAIValue of the Actions
	// that can still happen, by what is known before the event (isActionPossible). pCity: the city that would build it, pUnit: the unit
	// that would get the promotion, pPlot: the tile of the improvement; NULL when the AI does not think of one
	int AI_getValue(const CvPlayer& kPlayer, int iInfo, const CvCity* pCity = NULL, const CvUnit* pUnit = NULL, const CvPlot* pPlot = NULL) const;

	// The event szWhen of kPlayer: each Action of the list for it whose conditions hold. kArgs: the arguments of the Python hook of
	// the event. Called on every computer of a multiplayer game
	void doActions(CvPlayer& kPlayer, ActionOwnerTypes eOwner, int iInfo, const char* szWhen, const CvTraitHookArgs& kArgs) const;

protected:
	std::vector<CvAction*> m_apActions;

	void clear();
};

// The types in the tags of the mod that are loaded after the infos that name them (called by CvXMLLoadUtility)
void resolveTraitWorkshopTypes();

#endif
