// CvGameTags.cpp (added by Trait Workshop)
//
// The other functions of CvGame added by Trait Workshop, moved out of CvGame.cpp: the traits in the game
// (isStartingTrait, hasPlayerTraitFlag), the vote tags of the traits, the turns of the improvement transforms, the AI
// observe mode, GAMEOPTION_ALWAYS_WAR_AI and the corporations, units and buildings of the active civilization.
//
// At the end: the larger parts of the mod in setInitialItems, update, updateWar and doVoteSelection.

#include "CvGameCoreDLL.h"
#include "CvGameCoreUtils.h"
#include "CvGame.h"
#include "CvGameAI.h"
#include "CvMap.h"
#include "CvPlot.h"
#include "CvPlayerAI.h"
#include "CvRandom.h"
#include "CvTeamAI.h"
#include "CvGlobals.h"
#include "CvInitCore.h"
#include "CvMapGenerator.h"
#include "CvArtFileMgr.h"
#include "CvDiploParameters.h"
#include "CvReplayMessage.h"
#include "CyArgsList.h"
#include "CvInfos.h"
#include "CvPopupInfo.h"
#include "FProfiler.h"
#include "CvReplayInfo.h"
#include "CvGameTextMgr.h"
#include <set>
#include "CvEventReporter.h"
#include "CvMessageControl.h"
#include "CvDLLInterfaceIFaceBase.h"
#include "CvDLLEngineIFaceBase.h"
#include "CvDLLPythonIFaceBase.h"

// VoteSources/AlwaysSecretaryGeneral of the traits (added by Trait Workshop): the team of the first full member with it while the
// vote source is active, or NO_TEAM
TeamTypes CvGame::getAlwaysSecretaryGeneral(VoteSourceTypes eVoteSource) const
{
	int iI;

	if (!isDiploVote(eVoteSource))
	{
		return NO_TEAM;
	}

	for (iI = 0; iI < MAX_CIV_PLAYERS; ++iI)
	{
		const CvPlayer& kLoopPlayer = GET_PLAYER((PlayerTypes)iI);
		if (kLoopPlayer.isAlive() && kLoopPlayer.isAlwaysSecretaryGeneral(eVoteSource) && kLoopPlayer.isFullMember(eVoteSource))
		{
			return kLoopPlayer.getTeam();
		}
	}

	return NO_TEAM;
}

// Transform/iTurns of the improvement (added by Trait Workshop) scaled by the game speed as the improvement upgrades (cottages),
// at least 1. 0 when the improvement never transforms
int CvGame::getImprovementTransformTurns(ImprovementTypes eImprovement) const
{
	int iTurns = GC.getImprovementInfo(eImprovement).getTransformTurns();

	if (iTurns <= 0)
	{
		return 0;
	}

	iTurns *= GC.getGameSpeedInfo(getGameSpeedType()).getImprovementPercent();
	iTurns /= 100;

	return std::max(1, iTurns);
}

// Whether a player with the civilization and the leader starts with the trait (added by Trait Workshop): the traits of the leader
// and the civilization in the XML, without the civilization traits under GAMEOPTION_NO_CIV_TRAITS and without the leader
// traits that are not basic traits (bBasicTrait) under GAMEOPTION_NO_LEADER_TRAITS. Also before the game starts (the options
// of the setup screen). CvPlayer::getHeldTraits keeps the traits of each player: a new thing this depends on must be added to
// what it checks
bool CvGame::isStartingTrait(CivilizationTypes eCivilization, LeaderHeadTypes eLeader, TraitTypes eTrait) const
{
	if (eLeader != NO_LEADER && GC.getLeaderHeadInfo(eLeader).hasTrait(eTrait))
	{
		if (!isOption(GAMEOPTION_NO_LEADER_TRAITS) || GC.getTraitInfo(eTrait).isBasicTrait())
		{
			return true;
		}
	}

	return (eCivilization != NO_CIVILIZATION && !isOption(GAMEOPTION_NO_CIV_TRAITS) && GC.getCivilizationInfo(eCivilization).hasTrait(eTrait));
}

// True if the list is empty or a civilization or leader in the game has one of the traits (added by Trait Workshop): see
// isTraitBonusInGame. Also for PrereqOrTraits of the improvements with iUniqueChance (CvMapGenerator::addUniqueImprovements)
bool CvGame::isTraitListInGame(const std::vector<int>& aiTraits) const
{
	int iI, iJ;

	if (aiTraits.empty())
	{
		return true;
	}

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		SlotStatus eStatus = GC.getInitCore().getSlotStatus((PlayerTypes)iI);

		if (eStatus == SS_TAKEN || eStatus == SS_COMPUTER)
		{
			CivilizationTypes eCiv = GC.getInitCore().getCiv((PlayerTypes)iI);
			LeaderHeadTypes eLeader = GC.getInitCore().getLeader((PlayerTypes)iI);

			if (eCiv == NO_CIVILIZATION || eLeader == NO_LEADER)
			{
				return true;
			}

			for (iJ = 0; iJ < (int)aiTraits.size(); iJ++)
			{
				// The trait options (added by Trait Workshop): only the traits the player starts with
				if (isStartingTrait(eCiv, eLeader, (TraitTypes)aiTraits[iJ]))
				{
					return true;
				}
			}
		}
	}

	return false;
}

// The unit of the class for the active player, as for the active civilization without an active player (added by Trait Workshop)
int CvGame::getActiveCivilizationUnit(int iUnitClass) const
{
	if (getActivePlayer() == NO_PLAYER)
	{
		return GC.getCivilizationInfo(getActiveCivilizationType()).getCivilizationUnits(iUnitClass);
	}

	return GET_PLAYER(getActivePlayer()).getTrainableUnit(iUnitClass);	// the indexes after the classes: bStackUniques of the traits
}

int CvGame::getActiveCivilizationBuilding(int iBuildingClass) const
{
	if (getActivePlayer() == NO_PLAYER)
	{
		return GC.getCivilizationInfo(getActiveCivilizationType()).getCivilizationBuildings(iBuildingClass);
	}

	return GET_PLAYER(getActivePlayer()).getConstructableBuilding(iBuildingClass);
}

// AI observe mode (added by Trait Workshop). The active player loses everything but stays alive (CvPlayer::isObserver): the exe
// takes no mouse input on the map while the active player is dead, as in the AI autoplay of BtS. The turn of the player with
// nothing left waits for the end turn key by itself. Single player only
bool CvGame::isObserveMode() const
{
	return m_bObserveMode;
}

// A living player has a trait with the flag (added by Trait Workshop): for the trait effects on the whole world
bool CvGame::hasPlayerTraitFlag(bool (CvTraitInfo::*pGetter)() const) const
{
	int iI;

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).isAlive() && GET_PLAYER((PlayerTypes)iI).hasTraitFlag(pGetter))
		{
			return true;
		}
	}

	return false;
}

void CvGame::startObserveMode()
{
	if (!isObserveMode() && !isGameMultiPlayer())
	{
		CvPlayer& kPlayer = GET_PLAYER(getActivePlayer());
		CvTeam& kTeam = GET_TEAM(getActiveTeam());
		int iI;

		kPlayer.endUnionHuman();	// PersonalUnion of the traits: an AI plays the other civilization from now on

		m_bObserveMode = true;
		m_bObserveContinuous = false;

		kPlayer.killAllDeals();
		kPlayer.killUnits();
		kPlayer.killCities();
		kPlayer.clearResearchQueue();
		kPlayer.setFoundedFirstCity(false);	// no research, so no popup to choose it

		for (iI = 0; iI < MAX_CIV_TEAMS; iI++)
		{
			if (iI != getActiveTeam())
			{
				if (kTeam.isAtWar((TeamTypes)iI))
				{
					kTeam.makePeace((TeamTypes)iI, false);
				}

				if (kTeam.isVassal((TeamTypes)iI))
				{
					kTeam.setVassal((TeamTypes)iI, false, false);
				}

				if (GET_TEAM((TeamTypes)iI).isVassal(getActiveTeam()))
				{
					GET_TEAM((TeamTypes)iI).setVassal(getActiveTeam(), false, false);
				}
			}
		}
	}
}

bool CvGame::isObserveContinuous() const
{
	return m_bObserveContinuous;
}

void CvGame::setObserveContinuous(bool bNewValue)
{
	if (isObserveMode())
	{
		m_bObserveContinuous = bNewValue;
	}
}

// Whether the globe can be circumnavigated at all (added by Trait Workshop, split from circumnavigationAvailable): the later
// teams circumnavigate it too, for PyOnCircumnavigated (CvTeam::testCircumnavigated)
bool CvGame::isCircumnavigationMap() const
{
	if (GC.getDefineINT("CIRCUMNAVIGATE_FREE_MOVES") == 0)
	{
		return false;
	}

	CvMap& kMap = GC.getMapINLINE();

	if (!(kMap.isWrapXINLINE()) && !(kMap.isWrapYINLINE()))
	{
		return false;
	}

	if (kMap.getLandPlots() > ((kMap.numPlotsINLINE() * 2) / 3))
	{
		return false;
	}

	return true;
}

// PrereqOrTraits of the votes (added by Trait Workshop): a player of the team of the secretary general has one of the traits
bool CvGame::isVoteTraitValid(VoteTypes eVote, VoteSourceTypes eVoteSource) const
{
	const std::vector<int>& aiTraits = GC.getVoteInfo(eVote).getPrereqOrTraitsVector();
	TeamTypes eSecretaryGeneral;
	int iI;

	if (aiTraits.empty())
	{
		return true;
	}

	eSecretaryGeneral = getSecretaryGeneral(eVoteSource);
	if (eSecretaryGeneral == NO_TEAM)
	{
		return false;
	}

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		const CvPlayer& kLoopPlayer = GET_PLAYER((PlayerTypes)iI);
		if (kLoopPlayer.isAlive() && kLoopPlayer.getTeam() == eSecretaryGeneral && kLoopPlayer.hasPrereqOrTrait(aiTraits))
		{
			return true;
		}
	}

	return false;
}

// A tech every team starts with because of the start era: the techs of the eras before it, but not those nobody can research
// (bDisable, e.g. the test techs; BtS gave them too). A disabled tech is still given where it is named: FreeTechs of the
// difficulty, the civilization or a trait (added by Trait Workshop)
bool CvGame::isStartEraTech(TechTypes eTech) const
{
	return (GC.getTechInfo(eTech).getEra() < getStartEra() && !GC.getTechInfo(eTech).isDisable());
}

// GAMEOPTION_ALWAYS_WAR_AI (added by Trait Workshop): a team that the option keeps at war with the others like it. Not a team
// with a human player, the barbarians and the minor civilizations (at war with everyone anyway), or a vassal (it follows
// its master)
static bool isAlwaysWarAITeam(TeamTypes eTeam)
{
	if (eTeam < 0 || eTeam >= MAX_CIV_TEAMS)
	{
		return false;
	}

	const CvTeam& kTeam = GET_TEAM(eTeam);
	return (kTeam.isAlive() && !kTeam.isHuman() && !kTeam.isBarbarian() && !kTeam.isMinorCiv() && !kTeam.isAVassal());
}

// The two teams must be at war and cannot make peace (GAMEOPTION_ALWAYS_WAR_AI, added by Trait Workshop). GAMEOPTION_ALWAYS_PEACE
// wins, as it forbids all wars
bool CvGame::isAlwaysWarAI(TeamTypes eTeam1, TeamTypes eTeam2) const
{
	if (!isOption(GAMEOPTION_ALWAYS_WAR_AI) || isOption(GAMEOPTION_ALWAYS_PEACE) || eTeam1 == eTeam2)
	{
		return false;
	}

	return (isAlwaysWarAITeam(eTeam1) && isAlwaysWarAITeam(eTeam2));
}

// Added by Trait Workshop: the corporation can appear in this game. False for a corporation with PrereqOrTraits that is not founded
// while no living player has one of the traits (the interface hides it)
bool CvGame::isCorporationInGame(CorporationTypes eCorporation)
{
	int iI;

	if (isCorporationFounded(eCorporation))
	{
		return true;
	}

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).isAlive() && GET_PLAYER((PlayerTypes)iI).isCorporationTraitAllowed(eCorporation))
		{
			return true;
		}
	}

	return false;
}

// PyOnGameStart of the traits (added by Trait Workshop): after the starting gold and units. ConditionalFreeTraits first.
void CvGame::startTraits()
{
	int iI;

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).isAlive())
		{
			GET_PLAYER((PlayerTypes)iI).updateConditionalTraits();
			GET_PLAYER((PlayerTypes)iI).doRandomBasicTraits();	// RandomBasicTraits of the traits (added by Trait Workshop)
			GET_PLAYER((PlayerTypes)iI).initTraitFreeTechs();	// FreeTechs of the traits (added by Trait Workshop)
			GET_TEAM(GET_PLAYER((PlayerTypes)iI).getTeam()).updateBarbarianVision();	// bBarbarianVision of the traits (added by Trait Workshop)
			GET_PLAYER((PlayerTypes)iI).doTraitPythonHook(TRAIT_PYHOOK_GAME_START);
		}
	}
}

// AI observe mode (added by Trait Workshop)
void CvGame::updateObserveMode()
{
	if (isObserveMode())
	{
		// It shows the whole map. The debug mode is not saved, so this also restores it after loading a game
		if (!m_bDebugMode)
		{
			toggleDebugMode();
		}

		if (isObserveContinuous() && GET_PLAYER(getActivePlayer()).isTurnActive() && !GET_PLAYER(getActivePlayer()).isEndTurn())
		{
			GET_PLAYER(getActivePlayer()).setEndTurn(true);
		}
	}
}

// GAMEOPTION_ALWAYS_WAR_AI (added by Trait Workshop). CvTeam::meet declares the war when two AI teams meet; this is for the
// teams that met while the option did not apply to them (a vassal that became free, a team that lost its human player)
void CvGame::updateAlwaysWarAI()
{
	int iI;
	int iJ;

	for (iI = 0; iI < MAX_CIV_TEAMS; iI++)
	{
		for (iJ = iI + 1; iJ < MAX_CIV_TEAMS; iJ++)
		{
			if (isAlwaysWarAI((TeamTypes)iI, (TeamTypes)iJ) && GET_TEAM((TeamTypes)iI).isHasMet((TeamTypes)iJ) && !GET_TEAM((TeamTypes)iI).isAtWar((TeamTypes)iJ))
			{
				GET_TEAM((TeamTypes)iI).declareWar((TeamTypes)iJ, false, NO_WARPLAN);
			}
		}
	}
}

// VoteSources/IntervalPercents of the traits of the players of the secretary general's team (added by Trait Workshop)
void CvGame::applyVoteIntervalPercent(VoteSourceTypes eVoteSource)
{
	TeamTypes eIntervalTeam = getSecretaryGeneral(eVoteSource);
	if (eIntervalTeam != NO_TEAM)
	{
		int iIntervalPercent = 0;
		for (int iPlayer = 0; iPlayer < MAX_CIV_PLAYERS; ++iPlayer)
		{
			const CvPlayer& kLoopPlayer = GET_PLAYER((PlayerTypes)iPlayer);
			if (kLoopPlayer.isAlive() && kLoopPlayer.getTeam() == eIntervalTeam)
			{
				iIntervalPercent += kLoopPlayer.getVoteSourceIntervalPercent(eVoteSource);
			}
		}
		if (iIntervalPercent != 0)
		{
			setVoteTimer(eVoteSource, (getVoteTimer(eVoteSource) * std::max(0, 100 + iIntervalPercent)) / 100);
		}
	}
}
