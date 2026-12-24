// CvLeaderChange.cpp (added by Trait Workshop)
//
// A new leader during the game (CvPlayer::changeLeader): LeaderType of the Actions (Do), and CyPlayer.changeLeader. The traits of the
// old leader that the new one does not have go, those only the new one has come, and the ones both have stay as they are. The
// traits the player gained during the game (getFreeTraitCount) stay too. The name and the personality of the AI follow the
// leader, but not a name the player typed in, nor a personality of GAMEOPTION_RANDOM_PERSONALITIES.
//
// StartLeader of the leaders: with Lead Any Civ, a game that would begin with the leader begins with that other one instead
// (CvPlayer::replaceByStartLeader, for the later leaders of a succession, which no civilization has in its Leaders).

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvGameAI.h"
#include "CvTeamAI.h"
#include "CvPlayerAI.h"
#include "CvInitCore.h"
#include "CvGameCoreUtils.h"
#include "CvInfos.h"
#include "CvDLLInterfaceIFaceBase.h"

// The leader of the slot. The name follows, unless the player typed in another one than that of the old leader
void CvPlayer::setLeaderAndName(LeaderHeadTypes eNewLeader)
{
	LeaderHeadTypes eOldLeader = getLeaderType();
	bool bOwnName = false;

	if (eOldLeader != NO_LEADER)
	{
		CvWString szName = getName();

		bOwnName = (szName != CvWString(GC.getLeaderHeadInfo(eOldLeader).getDescription()));
	}

	GC.getInitCore().setLeader(getID(), eNewLeader);
	if (!bOwnName)
	{
		GC.getInitCore().setLeaderName(getID(), GC.getLeaderHeadInfo(eNewLeader).getTextKeyWide());
	}
}


// Must be called on every computer of a multiplayer game
void CvPlayer::changeLeader(LeaderHeadTypes eNewLeader)
{
	CvGame& kGame = GC.getGameINLINE();
	LeaderHeadTypes eOldLeader = getLeaderType();
	std::vector<TraitTypes> aeOldTraits;
	std::vector<TraitTypes> aeNewTraits;
	CvWString szOldName;
	CvWString szBuffer;
	bool bOld;
	bool bNew;
	int iI;

	if (eNewLeader == NO_LEADER || eOldLeader == NO_LEADER || eNewLeader == eOldLeader || isBarbarian() || isMinorCiv())
	{
		return;
	}

	szOldName = getName();

	for (iI = 0; iI < GC.getNumTraitInfos(); iI++)
	{
		bOld = kGame.isStartingTrait(getCivilizationType(), eOldLeader, (TraitTypes)iI);
		bNew = kGame.isStartingTrait(getCivilizationType(), eNewLeader, (TraitTypes)iI);
		if (bOld && !bNew)
		{
			aeOldTraits.push_back((TraitTypes)iI);
		}
		else if (bNew && !bOld)
		{
			aeNewTraits.push_back((TraitTypes)iI);
		}
	}

	// The traits that change are given for the moment of the change, so that hasTrait says the same before and after it. The new ones
	// come here, with all their effects (for the old ones only the count changes)
	for (iI = 0; iI < (int)aeOldTraits.size(); iI++)
	{
		changeFreeTraitCount(aeOldTraits[iI], 1);
	}
	for (iI = 0; iI < (int)aeNewTraits.size(); iI++)
	{
		changeFreeTraitCount(aeNewTraits[iI], 1);
	}

	setLeaderAndName(eNewLeader);
	if (getPersonalityType() == eOldLeader)
	{
		setPersonalityType(eNewLeader);
	}

	// The old ones go here (of the new ones only the count changes, as the leader has them now)
	for (iI = 0; iI < (int)aeNewTraits.size(); iI++)
	{
		changeFreeTraitCount(aeNewTraits[iI], -1);
	}
	for (iI = 0; iI < (int)aeOldTraits.size(); iI++)
	{
		changeFreeTraitCount(aeOldTraits[iI], -1);
	}

	updateConditionalTraits();	// bFavoriteCivic: that of the new leader

	// Everyone who knows the civilization hears of it
	szBuffer = gDLL->getText("TXT_KEY_MISC_LEADER_CHANGED", getCivilizationShortDescriptionKey(), szOldName.GetCString(), GC.getLeaderHeadInfo(eNewLeader).getTextKeyWide());
	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).isAlive() && (GET_PLAYER((PlayerTypes)iI).getTeam() == getTeam() || GET_TEAM(getTeam()).isHasMet(GET_PLAYER((PlayerTypes)iI).getTeam())))
		{
			gDLL->getInterfaceIFace()->addMessage((PlayerTypes)iI, false, GC.getEVENT_MESSAGE_TIME(), szBuffer, "AS2D_GOLDAGESTART", MESSAGE_TYPE_MAJOR_EVENT, GC.getLeaderHeadInfo(eNewLeader).getButton(), (ColorTypes)GC.getInfoTypeForString("COLOR_HIGHLIGHT_TEXT"));
		}
	}
	kGame.addReplayMessage(REPLAY_MESSAGE_MAJOR_EVENT, getID(), szBuffer, -1, -1, (ColorTypes)GC.getInfoTypeForString("COLOR_HIGHLIGHT_TEXT"));

	gDLL->getInterfaceIFace()->setDirty(Score_DIRTY_BIT, true);
	gDLL->getInterfaceIFace()->setDirty(GameData_DIRTY_BIT, true);
	gDLL->getInterfaceIFace()->setDirty(Foreign_Screen_DIRTY_BIT, true);
}


// StartLeader of the leader (see the top). bSkipTaken: not when another player has that one (for the AIs). Returns true if the
// leader was replaced
bool CvPlayer::replaceByStartLeader(bool bSkipTaken)
{
	LeaderHeadTypes eStartLeader;
	const char* szStartLeader;
	int iI;

	if (getLeaderType() == NO_LEADER)
	{
		return false;
	}

	szStartLeader = GC.getLeaderHeadInfo(getLeaderType()).getStartLeader();
	if (szStartLeader == NULL || strlen(szStartLeader) == 0)
	{
		return false;
	}

	eStartLeader = (LeaderHeadTypes)GC.getInfoTypeForString(szStartLeader);
	if (eStartLeader == NO_LEADER || eStartLeader == getLeaderType())
	{
		return false;
	}

	if (bSkipTaken)
	{
		for (iI = 0; iI < MAX_PLAYERS; iI++)
		{
			if (iI != getID() && GC.getInitCore().getLeader((PlayerTypes)iI) == eStartLeader && (GC.getInitCore().getSlotStatus((PlayerTypes)iI) == SS_TAKEN || GC.getInitCore().getSlotStatus((PlayerTypes)iI) == SS_COMPUTER))
			{
				return false;
			}
		}
	}

	setLeaderAndName(eStartLeader);
	return true;
}
