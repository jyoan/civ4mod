#pragma once

// CvActions.h (added by Trait Workshop)
//
// Actions: what happens at an event of the game, written in the XML without Python. An info (the traits for now) has a list of
//   <Action>
//     <When>OnCityFounded</When>          the event: the tag of the Python hook without "Py"
//     <If> ... </If>                      the conditions, all of them (none: always)
//     <Do> ... </Do>                      the effects, all of them
//   </Action>
// CvActions.cpp has everything: the tables of the events, the conditions and the effects, the reading, the checks, the effects and
// the help text. An info needs a CvActionList, a call of read() and resolveTypes(), and doActions() where the event happens.

#ifndef CV_ACTIONS_H
#define CV_ACTIONS_H

class CvXMLLoadUtility;
class CvPlayer;
class CvTraitHookArgs;
struct CvAction;

// The kinds of infos that have Actions. Saved with the records of the player: add new kinds at the end
enum ActionOwnerTypes
{
	ACTION_OWNER_TRAIT,

	NUM_ACTION_OWNER_TYPES
};

// What a player remembers of an Action with iEveryTimes, iMaxTimes or bOncePerTurn (CvPlayer::getActionRecord, saved)
struct CvActionRecord
{
	int iOwner;			// ActionOwnerTypes
	int iInfo;			// the trait etc.
	int iAction;		// the place in its list
	int iMet;			// iEveryTimes: how often the other conditions were met
	int iDone;			// iMaxTimes: how often it happened
	int iLastTurn;		// bOncePerTurn: the last turn it happened, -1 for never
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
	// After all the infos are loaded: finds the types and shows the mistakes of the XML (a message box). szOwner: the type of the info
	void resolveTypes(ActionOwnerTypes eOwner, int iInfo, const char* szOwner);

	int getNumActions() const;
	const char* getWhen(int i) const;			// "OnCityFounded"; empty for an Action that cannot run (a mistake in the XML)
	const char* getPython(int i) const;			// Do/Python, or an empty string
	const char* getPyCondition(int i) const;	// If/PyCondition, or an empty string
	// "When you found a city (Capital): 1 Scout"; empty with bHidden. bShowRecord: with the numbers of the active player so far
	CvWString getHelpText(int i, bool bShowRecord) const;

	// The event szWhen of kPlayer: each Action of the list for it whose conditions hold. kArgs: the arguments of the Python hook of
	// the event. Called on every computer of a multiplayer game
	void doActions(CvPlayer& kPlayer, ActionOwnerTypes eOwner, int iInfo, const char* szWhen, const CvTraitHookArgs& kArgs) const;

protected:
	std::vector<CvAction*> m_apActions;

	void clear();
};

#endif
