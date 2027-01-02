// CvPlayerTraits.cpp (added by Trait Workshop)
//
// The functions of CvPlayer added by Trait Workshop for the traits (and a few other tags of the mod), moved out of
// CvPlayer.cpp because of its size: the traits gained and lost during the game, the trait counters and hooks,
// the sums and flags of the trait tags (sumTraitValues, hasTraitFlag) and the effects built on them.
//
// At the end: the larger parts of the mod in the functions of BtS (doTurn, acquireCity, found, foundReligion, setAlive,
// setCurrentEra), which call each of them in one line.

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvArea.h"
#include "CvGameAI.h"
#include "CvMap.h"
#include "CvPlot.h"
#include "CvRandom.h"
#include "CvTeamAI.h"
#include "CvGameCoreUtils.h"
#include "CvPlayerAI.h"
#include "CvPlayer.h"
#include "CvGameCoreUtils.h"
#include "CvArtFileMgr.h"
#include "CvDiploParameters.h"
#include "CvInitCore.h"
#include "CyArgsList.h"
#include "CvInfos.h"
#include "CvPopupInfo.h"
#include "CvDiploParameters.h"
#include "FProfiler.h"
#include "CvGameTextMgr.h"
#include "CyCity.h"
#include "CyPlot.h"
#include "CyUnit.h"
#include "CyPlayer.h"
#include "CvEventReporter.h"

#include "CvDLLInterfaceIFaceBase.h"
#include "CvDLLEntityIFaceBase.h"
#include "CvDLLEngineIFaceBase.h"
#include "CvDLLFAStarIFaceBase.h"
#include "CvDLLPythonIFaceBase.h"

// The traits the player starts with: the leader's, and the civilization's (<Traits> in CIV4CivilizationInfos.xml), without the
// ones GAMEOPTION_NO_CIV_TRAITS and GAMEOPTION_NO_LEADER_TRAITS turn off (CvGame::isStartingTrait)
bool CvPlayer::hasBaseTrait(TraitTypes eTrait) const
{
	FAssertMsg((getLeaderType() >= 0), "getLeaderType() is less than zero");
	FAssertMsg((eTrait >= 0), "eTrait is less than zero");
	return GC.getGameINLINE().isStartingTrait(getCivilizationType(), getLeaderType(), eTrait);
}

// TRAIT_CACHE_SELF_CHECK (added by Trait Workshop, for testing only): with 1, getHeldTraits also makes the list again each time
// the kept one is used, and writes a line to TraitCache.log when they are not the same (and one line a turn with the counts).
// It makes the game as slow as without the list: 0 for a release
#define TRAIT_CACHE_SELF_CHECK 0

#if TRAIT_CACHE_SELF_CHECK
static void checkHeldTraits(const CvPlayer& kPlayer, const std::vector<TraitTypes>& aeKept)
{
	static int s_iChecks = 0;
	static int s_iMismatches = 0;
	static int s_iLastTurn = -1;
	std::vector<TraitTypes> aeNow;
	CvString szMsg;
	CvString szTraits;
	int iI;

	for (iI = 0; iI < GC.getNumTraitInfos(); iI++)
	{
		if (kPlayer.hasTrait((TraitTypes)iI))
		{
			aeNow.push_back((TraitTypes)iI);
		}
	}

	s_iChecks++;
	if (aeNow != aeKept)
	{
		s_iMismatches++;
		if (s_iMismatches <= 50)
		{
			for (iI = 0; iI < GC.getNumTraitInfos(); iI++)
			{
				bool bKept = (std::find(aeKept.begin(), aeKept.end(), (TraitTypes)iI) != aeKept.end());
				bool bNow = (std::find(aeNow.begin(), aeNow.end(), (TraitTypes)iI) != aeNow.end());
				if (bKept != bNow)
				{
					szTraits += CvString::format(" %s%s", (bNow ? "+" : "-"), GC.getTraitInfo((TraitTypes)iI).getType());
				}
			}
			szMsg.Format("MISMATCH: player %d, turn %d, the kept list lacks (+) or has too many (-):%s", (int)kPlayer.getID(), GC.getGameINLINE().getGameTurn(), szTraits.c_str());
			gDLL->logMsg("TraitCache.log", szMsg.c_str());
		}
	}

	if (GC.getGameINLINE().getGameTurn() != s_iLastTurn)
	{
		s_iLastTurn = GC.getGameINLINE().getGameTurn();
		szMsg.Format("turn %d: %d checks, %d mismatches so far", s_iLastTurn, s_iChecks, s_iMismatches);
		gDLL->logMsg("TraitCache.log", szMsg.c_str());
	}
}
#endif

// The traits the player has (added by Trait Workshop): the traits hasTrait says yes to, by number, for the loops over the
// traits that are used very often (sumTraitValues, hasTraitFlag, the CityEffects...). The list is kept, and made again when
// the traits given during the game change (changeFreeTraitCount, reset, read) or when one of the other things hasTrait
// depends on is not the same: the leader, the civilization, GAMEOPTION_NO_CIV_TRAITS and GAMEOPTION_NO_LEADER_TRAITS (see
// CvGame::isStartingTrait). A loop over it must not give or take away traits: such a loop goes through all the traits
const std::vector<TraitTypes>& CvPlayer::getHeldTraits() const
{
	LeaderHeadTypes eLeader = getLeaderType();
	CivilizationTypes eCivilization = getCivilizationType();
	bool bNoCivTraits = GC.getGameINLINE().isOption(GAMEOPTION_NO_CIV_TRAITS);
	bool bNoLeaderTraits = GC.getGameINLINE().isOption(GAMEOPTION_NO_LEADER_TRAITS);
	int iI;

	if (m_bHeldTraitsDirty || eLeader != m_eHeldTraitsLeader || eCivilization != m_eHeldTraitsCivilization || bNoCivTraits != m_bHeldTraitsNoCivTraits || bNoLeaderTraits != m_bHeldTraitsNoLeaderTraits)
	{
		m_aeHeldTraits.clear();
		m_iHeldTraitsLandMoves = 0;		// getTraitMovesChange
		m_iHeldTraitsSeaMoves = 0;
		for (iI = 0; iI < GC.getNumTraitInfos(); iI++)
		{
			if (hasTrait((TraitTypes)iI))
			{
				m_aeHeldTraits.push_back((TraitTypes)iI);
				m_iHeldTraitsLandMoves += GC.getTraitInfo((TraitTypes)iI).getLandMovesChange();
				m_iHeldTraitsSeaMoves += GC.getTraitInfo((TraitTypes)iI).getSeaMovesChange();
			}
		}

		m_bHeldTraitsDirty = false;
		m_eHeldTraitsLeader = eLeader;
		m_eHeldTraitsCivilization = eCivilization;
		m_bHeldTraitsNoCivTraits = bNoCivTraits;
		m_bHeldTraitsNoLeaderTraits = bNoLeaderTraits;
		cacheRuleChanges();	// RuleChanges (CvRuleChanges.cpp)
	}
#if TRAIT_CACHE_SELF_CHECK
	else
	{
		checkHeldTraits(*this, m_aeHeldTraits);
	}
#endif

	return m_aeHeldTraits;
}

// How many times the trait is given during the game (added by Trait Workshop). The player has the trait while it is above 0.
int CvPlayer::getFreeTraitCount(TraitTypes eTrait) const
{
	FAssertMsg(eTrait >= 0, "eTrait is expected to be non-negative (invalid Index)");
	FAssertMsg(eTrait < GC.getNumTraitInfos(), "eTrait is expected to be within maximum bounds (invalid Index)");
	return ((m_paiFreeTraitCount != NULL) ? m_paiFreeTraitCount[eTrait] : 0);
}

// Gives (iChange > 0) or takes away (iChange < 0) the trait during the game (added by Trait Workshop). When the player gains or
// loses the trait (it is not one of the base traits), its effects are added or removed: the values of processTrait, and
// the stored values that depend on the traits (updateTraitDependents). The other trait effects are summed up when used.
// Must be called on every computer of a multiplayer game (not from the interface code).
void CvPlayer::changeFreeTraitCount(TraitTypes eTrait, int iChange)
{
	std::vector<bool> abOldObsoleteBuilding;
	bool bOldHasTrait;
	bool bUpdate;
	int iI;

	FAssertMsg(eTrait >= 0, "eTrait is expected to be non-negative (invalid Index)");
	FAssertMsg(eTrait < GC.getNumTraitInfos(), "eTrait is expected to be within maximum bounds (invalid Index)");

	if (iChange == 0)
	{
		return;
	}

	// Unused player slots (CvTeam::processTech goes through them): only the count. CvPlayer::init resets it.
	if (getLeaderType() == NO_LEADER)
	{
		m_paiFreeTraitCount[eTrait] += iChange;
		m_bHeldTraitsDirty = true;
		return;
	}

	bOldHasTrait = hasTrait(eTrait);

	// While updateTraitDependents runs (a building it processes gives or takes away a trait), it also handles this change
	bUpdate = (!m_bUpdatingTraitDependents && (bOldHasTrait != (hasBaseTrait(eTrait) || (getFreeTraitCount(eTrait) + iChange > 0))));
	if (bUpdate)
	{
		// Before the change: which buildings are obsolete in our cities (a trait can keep them from becoming obsolete)
		for (iI = 0; iI < GC.getNumBuildingInfos(); iI++)
		{
			abOldObsoleteBuilding.push_back(isObsoleteBuilding((BuildingTypes)iI));
		}
	}

	// PrereqOrTraits of the bonuses (added by Trait Workshop)
	if (bOldHasTrait != (hasBaseTrait(eTrait) || (getFreeTraitCount(eTrait) + iChange > 0)))
	{
		updateTraitBonusPlots(eTrait, false);
		updateTraitRules(eTrait, false);	// RuleChanges (added by Trait Workshop)
	}

	m_paiFreeTraitCount[eTrait] += iChange;
	m_bHeldTraitsDirty = true;
	FAssert(getFreeTraitCount(eTrait) >= 0);

	if (bOldHasTrait != hasTrait(eTrait))
	{
		updateTraitBonusPlots(eTrait, true);
		updateTraitRules(eTrait, true);	// RuleChanges (added by Trait Workshop)

		// bBarbarianAlly (added by Trait Workshop)
		if (GC.getTraitInfo(eTrait).isBarbarianAlly())
		{
			GET_TEAM(getTeam()).updateBarbarianAlly();
		}

		// bBarbarianVision (added by Trait Workshop)
		if (GC.getTraitInfo(eTrait).isBarbarianVision())
		{
			GET_TEAM(getTeam()).updateBarbarianVision();
		}

		// JustWar (added by Trait Workshop)
		if (GC.getTraitInfo(eTrait).isJustWar())
		{
			updateJustWars();
		}

		processTrait(eTrait, (hasTrait(eTrait) ? 1 : -1));

		// bFreePromotionExistingUnits (added by Trait Workshop)
		if (hasTrait(eTrait))
		{
			applyTraitPromotionsToUnits(eTrait);
		}

		if (bUpdate)
		{
			updateTraitDependents(abOldObsoleteBuilding);
		}

		// IncomingTradeRoutes/bPreferred (added by Trait Workshop): the other players choose their trade routes again
		if (GC.getTraitInfo(eTrait).isIncomingTradeRoutesPreferred())
		{
			GC.getGameINLINE().updateTradeRoutes();
			GC.getGameINLINE().updateTransitTrade();
		}

		// MapWrap (added by Trait Workshop): the edges of the map follow the traits of the living players
		if (GC.getTraitInfo(eTrait).isAnyMapWrap())
		{
			GC.getMapINLINE().updateTraitWrap();
		}

		// TechShare (added by Trait Workshop): the technologies that enough known civilizations have already
		if (GC.getTraitInfo(eTrait).getTechShare() > 0 && hasTrait(eTrait))
		{
			GET_TEAM(getTeam()).updateTraitTechShare();
		}

		// The traits this trait gives while their conditions hold, and those that have it as a condition (PrereqAndTraits)
		updateConditionalTraits();

		doTraitGainedPythonHook(eTrait, hasTrait(eTrait));	// PyOnGained / PyOnLost (added by Trait Workshop)
	}
}

// Temporary traits (added by Trait Workshop): turns left while the player has the trait for a limited time, 0 if not temporary
int CvPlayer::getTraitTurns(TraitTypes eTrait) const
{
	FAssertMsg(eTrait >= 0, "eTrait is expected to be non-negative (invalid Index)");
	FAssertMsg(eTrait < GC.getNumTraitInfos(), "eTrait is expected to be within maximum bounds (invalid Index)");
	return ((m_paiTraitTurns != NULL) ? m_paiTraitTurns[eTrait] : 0);
}

// Gives the trait for iTurns turns (0 ends it). A temporary trait counts once in getFreeTraitCount while its turns are
// above 0, so a trait the player also has otherwise stays. doTraitTurns counts the turns down. The player gets a message
// when it gains or loses the trait this way. Python: gainTraitForTurns of CvHookUtils.py
void CvPlayer::setTraitTurns(TraitTypes eTrait, int iTurns)
{
	CvWString szBuffer;
	bool bOldHasTrait;
	int iOldTurns;

	FAssertMsg(eTrait >= 0, "eTrait is expected to be non-negative (invalid Index)");
	FAssertMsg(eTrait < GC.getNumTraitInfos(), "eTrait is expected to be within maximum bounds (invalid Index)");

	if (m_paiTraitTurns == NULL || getLeaderType() == NO_LEADER)
	{
		return;
	}

	iTurns = std::max(0, iTurns);
	iOldTurns = m_paiTraitTurns[eTrait];
	if (iOldTurns == iTurns)
	{
		return;
	}

	m_paiTraitTurns[eTrait] = iTurns;

	if ((iOldTurns == 0) || (iTurns == 0))
	{
		bOldHasTrait = hasTrait(eTrait);
		changeFreeTraitCount(eTrait, ((iTurns > 0) ? 1 : -1));

		if (!bOldHasTrait && hasTrait(eTrait))
		{
			szBuffer = gDLL->getText("TXT_KEY_MISC_TEMPORARY_TRAIT_GAINED", GC.getTraitInfo(eTrait).getTextKeyWide(), iTurns);
			gDLL->getInterfaceIFace()->addMessage(getID(), true, GC.getEVENT_MESSAGE_TIME(), szBuffer, "AS2D_GOLDAGESTART", MESSAGE_TYPE_MAJOR_EVENT, NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_HIGHLIGHT_TEXT"));
		}
		else if (bOldHasTrait && !hasTrait(eTrait))
		{
			szBuffer = gDLL->getText("TXT_KEY_MISC_TEMPORARY_TRAIT_ENDED", GC.getTraitInfo(eTrait).getTextKeyWide());
			gDLL->getInterfaceIFace()->addMessage(getID(), true, GC.getEVENT_MESSAGE_TIME(), szBuffer, "AS2D_GOLDAGEEND", MESSAGE_TYPE_MAJOR_EVENT, NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_WARNING_TEXT"));
		}
	}
}

// At the start of the player's turn: one turn less for each temporary trait (added by Trait Workshop)
void CvPlayer::doTraitTurns()
{
	int iI;

	for (iI = 0; iI < GC.getNumTraitInfos(); iI++)
	{
		if (getTraitTurns((TraitTypes)iI) > 0)
		{
			setTraitTurns((TraitTypes)iI, getTraitTurns((TraitTypes)iI) - 1);
		}
	}
}

// The counter of a trait (added by Trait Workshop): a number of the player that the Python hooks of the trait can count with
// (e.g. great people born, wars declared on the player). Nothing in the DLL reads it. Kept when the trait is lost.
int CvPlayer::getTraitCounter(TraitTypes eTrait) const
{
	FAssertMsg(eTrait >= 0, "eTrait is expected to be non-negative (invalid Index)");
	FAssertMsg(eTrait < GC.getNumTraitInfos(), "eTrait is expected to be within maximum bounds (invalid Index)");
	return ((m_paiTraitCounter != NULL) ? m_paiTraitCounter[eTrait] : 0);
}

void CvPlayer::setTraitCounter(TraitTypes eTrait, int iValue)
{
	FAssertMsg(eTrait >= 0, "eTrait is expected to be non-negative (invalid Index)");
	FAssertMsg(eTrait < GC.getNumTraitInfos(), "eTrait is expected to be within maximum bounds (invalid Index)");
	if (m_paiTraitCounter != NULL)
	{
		m_paiTraitCounter[eTrait] = iValue;
	}
}

void CvPlayer::changeTraitCounter(TraitTypes eTrait, int iChange)
{
	setTraitCounter(eTrait, getTraitCounter(eTrait) + iChange);
}

// GainTraitsOnFriendly of the traits (added by Trait Workshop): whether the traits of ePlayer were checked when ePlayer became friendly
bool CvPlayer::isFriendlyTraitGainedFrom(PlayerTypes ePlayer) const
{
	return (ePlayer >= 0 && ePlayer < MAX_PLAYERS) ? m_abFriendlyTraitGainedFrom[ePlayer] : false;
}

// GainTraitsOnFriendly of the traits (added by Trait Workshop): at the start of the turn of this player, while it has a trait with
// GainTraitsOnFriendly, each AI player (alive, met, not barbarian) whose true attitude to this player (AI_getAttitude with bForced
// false, without the automatic friendly of the team and the vassals) is friendly gives its basic traits (gainBasicTraitsOf; bAll of
// any of the traits gives all of them, otherwise one at random). Once per AI player: it is marked even when nothing is gained (all
// the candidates are had already), and it is not checked again when it becomes friendly again later
void CvPlayer::doGainTraitsOnFriendly()
{
	PlayerTypes eLoopPlayer;
	bool bAll;
	int iI;

	if (getLeaderType() == NO_LEADER || !hasTraitFlag(&CvTraitInfo::isGainTraitsOnFriendly))
	{
		return;
	}

	bAll = hasTraitFlag(&CvTraitInfo::isGainTraitsOnFriendlyAll);

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		eLoopPlayer = (PlayerTypes)iI;

		if (eLoopPlayer == getID() || m_abFriendlyTraitGainedFrom[iI])
		{
			continue;
		}

		CvPlayerAI& kLoopPlayer = GET_PLAYER(eLoopPlayer);
		if (!kLoopPlayer.isAlive() || kLoopPlayer.isHuman() || kLoopPlayer.isBarbarian() || kLoopPlayer.getLeaderType() == NO_LEADER)
		{
			continue;
		}

		if (!GET_TEAM(getTeam()).isHasMet(kLoopPlayer.getTeam()))
		{
			continue;
		}

		if (kLoopPlayer.AI_getAttitude(getID(), false) >= ATTITUDE_FRIENDLY)
		{
			m_abFriendlyTraitGainedFrom[iI] = true;
			gainBasicTraitsOf(eLoopPlayer, bAll, "TXT_KEY_MISC_TRAIT_GAINED_BY_FRIENDLY");
		}
	}
}

// RandomBasicTraits of the traits (added by Trait Workshop): whether the trait is one of the random basic traits given now
bool CvPlayer::isRandomBasicTrait(TraitTypes eTrait) const
{
	FAssertMsg(eTrait >= 0, "eTrait is expected to be non-negative (invalid Index)");
	FAssertMsg(eTrait < GC.getNumTraitInfos(), "eTrait is expected to be within maximum bounds (invalid Index)");
	return ((m_paiRandomBasicTrait != NULL) && (m_paiRandomBasicTrait[eTrait] > 0));
}

int CvPlayer::getRandomBasicTraitTurn() const
{
	return m_iRandomBasicTraitTurn;
}

// iTurns of RandomBasicTraits scaled by the game speed (growth percent, as the event times), at least 1. Also for the help text,
// so it works before a game is started
int CvPlayer::getRandomBasicTraitTurnsForSpeed(int iTurns)
{
	GameSpeedTypes eSpeed = GC.getGameINLINE().getGameSpeedType();

	if (eSpeed != NO_GAMESPEED)
	{
		iTurns = (iTurns * GC.getGameSpeedInfo(eSpeed).getGrowthPercent()) / 100;
	}

	return std::max(1, iTurns);
}

// RandomBasicTraits (iTurns, iCount) of the traits (added by Trait Workshop; the Insane trait of
// FFH2). At the start of the turn (and at the start of the game, CvGame::setInitialItems): when the player has a trait with
// RandomBasicTraits and iTurns (scaled by the game speed) have passed since the last change (or there was
// none), the random basic traits given last time are replaced by iCount new ones. The candidates are the
// basic traits (bBasicTrait) the player does not have otherwise (the ones given last time are candidates again); no trait
// twice. Several such traits: the count is summed, the shortest interval is used. When the player no longer has such a
// trait, the given traits are taken away. The player gets a message with the new traits
void CvPlayer::doRandomBasicTraits()
{
	std::vector<TraitTypes> aeCandidates;
	std::vector<bool> abNew;
	CvWString szList;
	CvWString szBuffer;
	TraitTypes eSource;
	int iTurns;
	int iCount;
	int iPick;
	int iI;

	if (m_paiRandomBasicTrait == NULL || getLeaderType() == NO_LEADER)
	{
		return;
	}

	eSource = NO_TRAIT;
	iTurns = 0;		// the shortest iTurns above 0; 0 when every trait has iTurns 0 (the traits are given once and kept)
	iCount = 0;

	for (iI = 0; iI < GC.getNumTraitInfos(); iI++)
	{
		const CvTraitInfo& kTrait = GC.getTraitInfo((TraitTypes)iI);
		if (kTrait.isRandomBasicTraits() && kTrait.getRandomBasicTraitCount() > 0 && hasTrait((TraitTypes)iI))
		{
			if (eSource == NO_TRAIT)
			{
				eSource = (TraitTypes)iI;
			}

			if (kTrait.getRandomBasicTraitTurns() > 0)
			{
				iTurns = ((iTurns > 0) ? std::min(iTurns, kTrait.getRandomBasicTraitTurns()) : kTrait.getRandomBasicTraitTurns());
			}
			iCount += kTrait.getRandomBasicTraitCount();
		}
	}

	if (eSource == NO_TRAIT)
	{
		for (iI = 0; iI < GC.getNumTraitInfos(); iI++)
		{
			if (m_paiRandomBasicTrait[iI] > 0)
			{
				m_paiRandomBasicTrait[iI] = 0;
				changeFreeTraitCount((TraitTypes)iI, -1);
			}
		}
		m_iRandomBasicTraitTurn = -1;
		return;
	}

	if (m_iRandomBasicTraitTurn >= 0 && (iTurns <= 0 || (GC.getGameINLINE().getGameTurn() - m_iRandomBasicTraitTurn) < getRandomBasicTraitTurnsForSpeed(iTurns)))
	{
		return;
	}

	for (iI = 0; iI < GC.getNumTraitInfos(); iI++)
	{
		abNew.push_back(false);

		if (GC.getTraitInfo((TraitTypes)iI).isBasicTrait() && !hasBaseTrait((TraitTypes)iI) && (getFreeTraitCount((TraitTypes)iI) - m_paiRandomBasicTrait[iI]) <= 0)
		{
			aeCandidates.push_back((TraitTypes)iI);
		}
	}

	while (iCount > 0 && !aeCandidates.empty())
	{
		iPick = GC.getGameINLINE().getSorenRandNum((int)aeCandidates.size(), "Random basic trait");
		abNew[aeCandidates[iPick]] = true;
		aeCandidates.erase(aeCandidates.begin() + iPick);
		iCount--;
	}

	// The traits that stay are not taken away and given again (their effects and PyOnLost / PyOnGained do not run)
	for (iI = 0; iI < GC.getNumTraitInfos(); iI++)
	{
		if (m_paiRandomBasicTrait[iI] > 0 && !abNew[iI])
		{
			m_paiRandomBasicTrait[iI] = 0;
			changeFreeTraitCount((TraitTypes)iI, -1);
		}
	}

	for (iI = 0; iI < GC.getNumTraitInfos(); iI++)
	{
		if (abNew[iI])
		{
			if (m_paiRandomBasicTrait[iI] == 0)
			{
				m_paiRandomBasicTrait[iI] = 1;
				changeFreeTraitCount((TraitTypes)iI, 1);
			}

			if (!szList.empty())
			{
				szList += L", ";
			}
			szList += GC.getTraitInfo((TraitTypes)iI).getDescription();
		}
	}

	m_iRandomBasicTraitTurn = GC.getGameINLINE().getGameTurn();

	if (!szList.empty())
	{
		szBuffer = gDLL->getText("TXT_KEY_MISC_RANDOM_BASIC_TRAITS", GC.getTraitInfo(eSource).getTextKeyWide(), szList.GetCString());
		gDLL->getInterfaceIFace()->addMessage(getID(), true, GC.getEVENT_MESSAGE_TIME(), szBuffer, "AS2D_GOLDAGESTART", MESSAGE_TYPE_MAJOR_EVENT, NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_HIGHLIGHT_TEXT"));
	}
}

// PyOnGained / PyOnLost of a trait (added by Trait Workshop): CvTraitInterface.py evaluates the expression with pPlayer and eTrait
// when the player gains or loses the trait during the game (changeFreeTraitCount: conditions, FreeTraits, temporary
// traits, Python). Not for the traits the player has when the game starts.
void CvPlayer::doTraitGainedPythonHook(TraitTypes eTrait, bool bGained)
{
	CvTraitHookArgs kNoArgs;

	if (!GC.getGameINLINE().isFinalInitialized())
	{
		return;
	}

	callTraitPythonHook(eTrait, (bGained ? TRAIT_PYHOOK_GAINED : TRAIT_PYHOOK_LOST), kNoArgs);
}

// The part of getFreeTraitCount given by the ConditionalFreeTraits of the traits of the player (added by Trait Workshop)
int CvPlayer::getConditionalTraitCount(TraitTypes eTrait) const
{
	FAssertMsg(eTrait >= 0, "eTrait is expected to be non-negative (invalid Index)");
	FAssertMsg(eTrait < GC.getNumTraitInfos(), "eTrait is expected to be within maximum bounds (invalid Index)");
	return ((m_paiConditionalTraitCount != NULL) ? m_paiConditionalTraitCount[eTrait] : 0);
}

// How many of the PrereqAndTraits of a condition the player has (added by Trait Workshop)
int CvPlayer::countPrereqAndTraits(const ConditionalFreeTrait& kCondition) const
{
	int iCount = 0;
	int iI;

	for (iI = 0; iI < (int)kCondition.aiPrereqAndTraits.size(); iI++)
	{
		iCount += (hasTrait((TraitTypes)kCondition.aiPrereqAndTraits[iI]) ? 1 : 0);
	}

	return iCount;
}

// All the conditions of an item of ConditionalFreeTraits hold for the player
bool CvPlayer::isConditionalFreeTraitActive(const ConditionalFreeTrait& kCondition) const
{
	bool bAtWar = (GET_TEAM(getTeam()).getAtWarCount(true) > 0);

	if ((kCondition.bAtWar && !bAtWar) || (kCondition.bAtPeace && bAtWar))
	{
		return false;
	}

	// bDefensiveWar (added by Trait Workshop)
	if (kCondition.bDefensiveWar && !GET_TEAM(getTeam()).isAtDefensiveWar())
	{
		return false;
	}

	// bOutmatched, bInvaded (added by Trait Workshop)
	if ((kCondition.bOutmatched && !GET_TEAM(getTeam()).isOutmatchedInWar()) || (kCondition.bInvaded && !GET_TEAM(getTeam()).isInvaded()))
	{
		return false;
	}

	if (kCondition.iStateReligion != NO_RELIGION && getStateReligion() != kCondition.iStateReligion)
	{
		return false;
	}

	if (kCondition.bNoStateReligion && getStateReligion() != NO_RELIGION)
	{
		return false;
	}

	if ((kCondition.iEraMin != NO_ERA && getCurrentEra() < kCondition.iEraMin) || (kCondition.iEraMax != NO_ERA && getCurrentEra() > kCondition.iEraMax))
	{
		return false;
	}

	if (kCondition.iPrereqCivic != NO_CIVIC && !isCivicOrReplacing((CivicTypes)kCondition.iPrereqCivic))
	{
		return false;
	}

	// The leader of the player, as the traits: with random personalities the AI plays by another favorite civic
	if (kCondition.bFavoriteCivic)
	{
		CivicTypes eFavoriteCivic = (CivicTypes)GC.getLeaderHeadInfo(getLeaderType()).getFavoriteCivic();
		if (eFavoriteCivic == NO_CIVIC || !isCivicOrReplacing(eFavoriteCivic))
		{
			return false;
		}
	}

	if (getNumUnitsKilled() < kCondition.iMinUnitsKilled || getNumCitiesConquered() < kCondition.iMinCitiesConquered)
	{
		return false;
	}

	// PrereqTech (added by Trait Workshop)
	if (kCondition.iPrereqTech != NO_TECH && !GET_TEAM(getTeam()).isHasTech((TechTypes)kCondition.iPrereqTech))
	{
		return false;
	}

	// bGoldenAge, bNoGoldenAge, bAnarchy, bNoAnarchy (added by Trait Workshop)
	if ((kCondition.bGoldenAge && !isGoldenAge()) || (kCondition.bNoGoldenAge && isGoldenAge()))
	{
		return false;
	}

	if ((kCondition.bAnarchy && !isAnarchy()) || (kCondition.bNoAnarchy && isAnarchy()))
	{
		return false;
	}

	// iMinCities, iMaxCities (added by Trait Workshop)
	if ((kCondition.iMinCities > 0 && getNumCities() < kCondition.iMinCities) || (kCondition.iMaxCities > 0 && getNumCities() > kCondition.iMaxCities))
	{
		return false;
	}

	// PrereqBonus (added by Trait Workshop): the bonuses of the plot group of the capital, as the trade screen shows them
	if (kCondition.iPrereqBonus != NO_BONUS && getNumAvailableBonuses((BonusTypes)kCondition.iPrereqBonus) <= 0)
	{
		return false;
	}

	// PrereqBuildingClass (added by Trait Workshop): a building of the class, obsolete or not
	if (kCondition.iPrereqBuildingClass != NO_BUILDINGCLASS && getBuildingClassCount((BuildingClassTypes)kCondition.iPrereqBuildingClass) <= 0)
	{
		return false;
	}

	// bVassal, bHasVassal (added by Trait Workshop)
	if ((kCondition.bVassal && !GET_TEAM(getTeam()).isAVassal()) || (kCondition.bHasVassal && GET_TEAM(getTeam()).getVassalCount() <= 0))
	{
		return false;
	}

	// iMinScoreRank (added by Trait Workshop): the rank of the last update of the scores (CvGame::updateScore), 1 for the top
	if (kCondition.iMinScoreRank > 0 && GC.getGameINLINE().getPlayerRank(getID()) + 1 < kCondition.iMinScoreRank)
	{
		return false;
	}

	// PrereqAndTraits (added by Trait Workshop)
	if (countPrereqAndTraits(kCondition) < (int)kCondition.aiPrereqAndTraits.size())
	{
		return false;
	}

	// PyCondition (added by Trait Workshop): last, after the other conditions. CvHookInterface.py evaluates the expression with
	// pPlayer and eTrait (the trait given). It must not change the game
	if (!kCondition.szPyCondition.empty())
	{
		CyPlayer* pyPlayer = new CyPlayer(const_cast<CvPlayer*>(this));
		CyArgsList argsList;
		long lResult = 0;

		argsList.add(gDLL->getPythonIFace()->makePythonObject(pyPlayer));
		argsList.add(kCondition.iTrait);
		argsList.add(kCondition.szPyCondition.GetCString());
		gDLL->getPythonIFace()->callFunction(PYHookModule, "isConditionTrue", argsList.makeFunctionArgs(), &lResult);
		delete pyPlayer;	// the python function must not hold on to it

		if (lResult == 0)
		{
			return false;
		}
	}

	return true;
}

// ConditionalFreeTraits (added by Trait Workshop): gives and takes away the traits whose conditions changed. Called where a
// condition can change (war and peace, the state religion, the era, the civics, a trait with ConditionalFreeTraits
// gained or lost) and at the start of each turn. A given trait can give traits itself, so this repeats until nothing
// changes (at most once per trait). bNotify: the player gets a message for each trait gained (the record of the player).
void CvPlayer::updateConditionalTraits(bool bNotify)
{
	std::vector<int> aiCount;
	CvWString szBuffer;
	bool bChanged;
	bool bOldHasTrait;
	int iPass;
	int iChange;
	int iI, iJ;

	if (m_bUpdatingConditionalTraits || getLeaderType() == NO_LEADER || m_paiConditionalTraitCount == NULL)
	{
		return;
	}

	m_bUpdatingConditionalTraits = true;

	for (iPass = 0; iPass <= GC.getNumTraitInfos(); iPass++)
	{
		aiCount.assign(GC.getNumTraitInfos(), 0);

		for (iI = 0; iI < GC.getNumTraitInfos(); iI++)
		{
			if (hasTrait((TraitTypes)iI))
			{
				for (iJ = 0; iJ < GC.getTraitInfo((TraitTypes)iI).getNumConditionalFreeTraits(); iJ++)
				{
					if (isConditionalFreeTraitActive(GC.getTraitInfo((TraitTypes)iI).getConditionalFreeTrait(iJ)))
					{
						aiCount[GC.getTraitInfo((TraitTypes)iI).getConditionalFreeTraitType(iJ)]++;
					}
				}
			}
		}

		bChanged = false;

		for (iI = 0; iI < GC.getNumTraitInfos(); iI++)
		{
			iChange = aiCount[iI] - m_paiConditionalTraitCount[iI];
			if (iChange != 0)
			{
				bOldHasTrait = hasTrait((TraitTypes)iI);
				m_paiConditionalTraitCount[iI] = aiCount[iI];
				changeFreeTraitCount((TraitTypes)iI, iChange);
				bChanged = true;

				if (bNotify && !bOldHasTrait && hasTrait((TraitTypes)iI))
				{
					szBuffer = gDLL->getText("TXT_KEY_MISC_TRAIT_GAINED_BY_RECORD", GC.getTraitInfo((TraitTypes)iI).getTextKeyWide());
					gDLL->getInterfaceIFace()->addMessage(getID(), true, GC.getEVENT_MESSAGE_TIME(), szBuffer, "AS2D_GOLDAGESTART", MESSAGE_TYPE_MAJOR_EVENT, NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_HIGHLIGHT_TEXT"));
				}
			}
		}

		if (!bChanged)
		{
			break;
		}
	}

	m_bUpdatingConditionalTraits = false;
}

// The record of the player for ConditionalFreeTraits (added by Trait Workshop). It only grows, so these traits stay
int CvPlayer::getNumUnitsKilled() const
{
	return m_iNumUnitsKilled;
}

void CvPlayer::changeNumUnitsKilled(int iChange)
{
	m_iNumUnitsKilled += iChange;
	updateConditionalTraits(true);
}

int CvPlayer::getNumCitiesConquered() const
{
	return m_iNumCitiesConquered;
}

void CvPlayer::changeNumCitiesConquered(int iChange)
{
	m_iNumCitiesConquered += iChange;
	updateConditionalTraits(true);
}

// After the player gains or loses traits: updates the stored values that depend on the traits. abObsoleteBuilding holds
// which buildings were obsolete in our cities (their effects removed) before the change.
void CvPlayer::updateTraitDependents(std::vector<bool>& abObsoleteBuilding)
{
	CvCity* pLoopCity;
	CvPlot* pLoopPlot;
	bool bObsolete;
	bool bChanged;
	int iLoop;
	int iI;

	m_bUpdatingTraitDependents = true;

	// Buildings a trait keeps from becoming obsolete (as CvTeam::changeObsoleteBuildingCount). A building processed here
	// can give or take away traits (FreeTraits), which can change other buildings: repeat until nothing changes.
	// abObsoleteBuilding follows what the cities have processed, so no building is processed twice.
	do
	{
		bChanged = false;

		for (iI = 0; iI < GC.getNumBuildingInfos() && iI < (int)abObsoleteBuilding.size(); iI++)
		{
			bObsolete = isObsoleteBuilding((BuildingTypes)iI);

			if (abObsoleteBuilding[iI] != bObsolete)
			{
				abObsoleteBuilding[iI] = bObsolete;
				bChanged = true;

				for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
				{
					if (pLoopCity->getNumBuilding((BuildingTypes)iI) > 0)
					{
						pLoopCity->processBuilding((BuildingTypes)iI, (bObsolete ? -pLoopCity->getNumBuilding((BuildingTypes)iI) : pLoopCity->getNumBuilding((BuildingTypes)iI)), true);
					}
				}
			}
		}
	}
	while (bChanged);

	m_bUpdatingTraitDependents = false;

	updateMaxAnarchyTurns();

	for (iI = 0; iI < NUM_YIELD_TYPES; iI++)
	{
		updateExtraYieldThreshold((YieldTypes)iI);
	}

	// City radius (iCityRadiusChange) and borders (iCultureRangeChange)
	for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
	{
		pLoopCity->updatePlotRadius();
		pLoopCity->updateCultureRange(true);
	}
	GC.getMapINLINE().updateFollowedBorders();	// Borders/Follow of the traits

	// Water/LongAqueduct, bFreshWater and bAddsFreshWater of the CityEffects
	for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
	{
		pLoopCity->updateAqueduct();
		pLoopCity->updateFreshWaterEffect();
	}

	// Plot yields in our territory (TerrainYieldChanges, FeatureYieldChanges, ImprovementYieldChanges, BonusYieldChanges,
	// RiverPlotYieldChanges), also of the plots no city works
	for (iI = 0; iI < GC.getMapINLINE().numPlotsINLINE(); iI++)
	{
		pLoopPlot = GC.getMapINLINE().plotByIndexINLINE(iI);

		if (pLoopPlot->getOwnerINLINE() == getID())
		{
			pLoopPlot->updateYield();
		}
	}

	// Trade network (FeatureRoutes). Traits rarely change, so this is not limited to the traits with FeatureRoutes.
	updatePlotGroups();

	// Feature health in the city radius (FeatureHealthChanges), and the commerce for each religion (CommercePerReligion)
	for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
	{
		pLoopCity->updateFeatureHealth();
		pLoopCity->updateReligionCommerce();
		pLoopCity->updateBuildingCommerce();	// BuildingEraChanges
		pLoopCity->updateCommerce();	// (Global)WorldWonderCommerceChanges
		pLoopCity->updateMiseryChanges();	// AngryYieldChanges, HappyYieldPercents and the like
		pLoopCity->updateFeatureHappiness();	// FeatureHappinessChanges
		pLoopCity->updateExtraBuildingHappiness();	// BuildingHappinessChanges
		pLoopCity->updateExtraBuildingHealth();	// BuildingHealthChanges
		pLoopCity->updateReligionHappiness();	// iNonStateReligionHappiness
		pLoopCity->updateDynamicBuildingYields();	// YieldChanges, YieldPerReligion, (Global)WorldWonderYieldChanges, CityEffects
		pLoopCity->updateBonusCountYields();	// BonusCountYields
	}

	// Maintenance of the overseas cities (iOverseasMaintenanceModifier), trade routes with distant cities
	// (iDistantTradeRouteModifier) and the number of trade routes (iTradeRoutes of the CityEffects)
	updateMaintenance();
	updateTradeRoutes();
	updateTransitTrade();	// TransitTrade, IncomingTradeRoutes

	// YieldModifiers of the CityEffects: counted in CvCity::getBaseYieldRateModifier, which the yield ranks cache
	invalidateYieldRankCache();

	// Borders/Wall (the walls stay when the trait goes)
	updateBorderWalls();

	for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
	{
		pLoopCity->AI_setAssignWorkDirty(true);
		pLoopCity->setInfoDirty(true);
	}

	if (getID() == GC.getGameINLINE().getActivePlayer())
	{
		gDLL->getInterfaceIFace()->setDirty(GameData_DIRTY_BIT, true);
		gDLL->getInterfaceIFace()->setDirty(CityInfo_DIRTY_BIT, true);
		gDLL->getInterfaceIFace()->setDirty(Score_DIRTY_BIT, true);
	}
}

CvTraitHookArgs& CvTraitHookArgs::addInt(int iValue)
{
	Arg kArg;
	kArg.eKind = ARG_INT;
	kArg.iValue = iValue;
	kArg.pValue = NULL;
	m_aArgs.push_back(kArg);
	return *this;
}

CvTraitHookArgs& CvTraitHookArgs::addCity(CvCity* pCity)
{
	Arg kArg;
	kArg.eKind = ARG_CITY;
	kArg.iValue = 0;
	kArg.pValue = pCity;
	m_aArgs.push_back(kArg);
	return *this;
}

CvTraitHookArgs& CvTraitHookArgs::addUnit(CvUnit* pUnit)
{
	Arg kArg;
	kArg.eKind = ARG_UNIT;
	kArg.iValue = 0;
	kArg.pValue = pUnit;
	m_aArgs.push_back(kArg);
	return *this;
}

CvTraitHookArgs& CvTraitHookArgs::addPlot(const CvPlot* pPlot)
{
	Arg kArg;
	kArg.eKind = ARG_PLOT;
	kArg.iValue = 0;
	kArg.pValue = const_cast<CvPlot*>(pPlot);	// CyPlot takes a plain pointer; Python only reads through it
	m_aArgs.push_back(kArg);
	return *this;
}

int CvTraitHookArgs::getNumArgs() const
{
	return (int)m_aArgs.size();
}

int CvTraitHookArgs::getInt(int i) const
{
	return ((i >= 0 && i < getNumArgs() && m_aArgs[i].eKind == ARG_INT) ? m_aArgs[i].iValue : 0);
}

CvCity* CvTraitHookArgs::getCity(int i) const
{
	return ((i >= 0 && i < getNumArgs() && m_aArgs[i].eKind == ARG_CITY) ? (CvCity*)m_aArgs[i].pValue : NULL);
}

CvUnit* CvTraitHookArgs::getUnit(int i) const
{
	return ((i >= 0 && i < getNumArgs() && m_aArgs[i].eKind == ARG_UNIT) ? (CvUnit*)m_aArgs[i].pValue : NULL);
}

CvPlot* CvTraitHookArgs::getPlot(int i) const
{
	return ((i >= 0 && i < getNumArgs() && m_aArgs[i].eKind == ARG_PLOT) ? (CvPlot*)m_aArgs[i].pValue : NULL);
}

// Python hooks of the traits (added by Trait Workshop): for each trait of the player with the expression of the hook (PyOnGameStart
// etc.), calls onTraitHook of CvTraitInterface.py, which evaluates it. Called where CvEventReporter reports the Python
// events, which happens the same way on every computer
void CvPlayer::doTraitPythonHook(TraitPythonHookTypes eHook)
{
	CvTraitHookArgs kNoArgs;

	doTraitPythonHook(eHook, kNoArgs);
}

void CvPlayer::doTraitPythonHook(TraitPythonHookTypes eHook, const CvTraitHookArgs& kArgs)
{
	int iI;

	// Mostly nobody waits for the event. Otherwise all the traits, and not the list: a hook can give or take away traits
	if (!hasTraitEvent(eHook))
	{
		return;
	}

	for (iI = 0; iI < GC.getNumTraitInfos(); iI++)
	{
		if (hasTrait((TraitTypes)iI))
		{
			callTraitPythonHook((TraitTypes)iI, eHook, kArgs);
		}
	}
}

// One trait of the player: its Actions for the event (CvActions.cpp), then the expression of the hook, if it has one
void CvPlayer::callTraitPythonHook(TraitTypes eTrait, TraitPythonHookTypes eHook, const CvTraitHookArgs& kArgs)
{
	const char* szTag = getTraitPythonHookTag(eHook);

	// Not for the player watching in the AI observe mode, who has nothing to act on
	if (isObserver())
	{
		return;
	}

	GC.getTraitInfo(eTrait).getActions().doActions(*this, ACTION_OWNER_TRAIT, eTrait, szTag + strlen("Py"), kArgs);

	if (GC.getTraitInfo(eTrait).getPythonHook(eHook)[0] != '\0')
	{
		evalHookPython(ACTION_OWNER_TRAIT, eTrait, szTag, GC.getTraitInfo(eTrait).getPythonHook(eHook), kArgs, false);
	}
}

// A trait of the player has the hook or an Action for its event
bool CvPlayer::hasTraitEvent(TraitPythonHookTypes eHook) const
{
	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	const char* szWhen = getTraitPythonHookTag(eHook) + strlen("Py");
	int iI;

	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		if (GC.getTraitInfo(aeTraits[iI]).getPythonHook(eHook)[0] != '\0' || GC.getTraitInfo(aeTraits[iI]).getActions().hasEvent(szWhen))
		{
			return true;
		}
	}

	return false;
}

int CvPlayer::getFarthestVoyage() const
{
	return m_iFarthestVoyage;
}

// The ship pShip has moved to pPlot. PyOnFarthestVoyage of the traits when it is farther from the capital than any ship before, by at
// least 1% of the largest distance on the map, so the maps of all sizes are alike. The record counts only while the player has a trait
// for the event: a trait gained later starts at 0. It stays when the capital moves
void CvPlayer::doFarthestVoyage(CvUnit* pShip, CvPlot* pPlot)
{
	const CvCity* pCapital = getCapitalCity();
	int iOldPercent = m_iFarthestVoyage;
	int iPercent;

	if (pShip->getDomainType() != DOMAIN_SEA || pCapital == NULL || !hasTraitEvent(TRAIT_PYHOOK_FARTHEST_VOYAGE))
	{
		return;
	}

	iPercent = std::min(100, (plotDistance(pCapital->getX_INLINE(), pCapital->getY_INLINE(), pPlot->getX_INLINE(), pPlot->getY_INLINE()) * 100) / GC.getMapINLINE().maxPlotDistance());
	if (iPercent > iOldPercent)
	{
		m_iFarthestVoyage = iPercent;
		doTraitPythonHook(TRAIT_PYHOOK_FARTHEST_VOYAGE, CvTraitHookArgs().addUnit(pShip).addPlot(pPlot).addInt(iPercent).addInt(iOldPercent));
	}
}

CvActionRecordList& CvPlayer::getActionRecords()
{
	return m_kActionRecords;
}

const CvActionRecordList& CvPlayer::getActionRecords() const
{
	return m_kActionRecords;
}

// An expression of a trait, a unit, a promotion, a building, a tech or a civic: calls onTraitHook (CvTraitInterface.py), onUnitHook or
// onInfoHook (CvHookInterface.py) with szTag, szExpression, pPlayer, the number of the info (-1 for a unit) and the arguments of kArgs
// in order; onInfoHook (the buildings, techs and civics) with the kind ("Building") in front of them.
// bCondition: isTraitHookTrue, isUnitHookTrue or isInfoHookTrue instead, whose value is returned (0: the expression is false). The
// python functions must not hold on to the objects made here
long CvPlayer::evalHookPython(ActionOwnerTypes eOwner, int iInfo, const char* szTag, const char* szExpression, const CvTraitHookArgs& kArgs, bool bCondition)
{
	bool bTrait = (eOwner == ACTION_OWNER_TRAIT);
	bool bInfo = isInfoEventOwner(eOwner);
	const char* szFunction;
	long lResult = 0;
	CyArgsList argsList;
	CyPlayer* pyPlayer = new CyPlayer(this);
	std::vector<CyCity*> apyCities;
	std::vector<CyUnit*> apyUnits;
	std::vector<CyPlot*> apyPlots;
	int iI;

	if (bInfo)
	{
		argsList.add(getInfoEventKind(eOwner));
	}
	argsList.add(szTag);
	argsList.add(szExpression);
	argsList.add(gDLL->getPythonIFace()->makePythonObject(pyPlayer));
	argsList.add((eOwner == ACTION_OWNER_UNIT) ? -1 : iInfo);

	for (iI = 0; iI < (int)kArgs.m_aArgs.size(); iI++)
	{
		const CvTraitHookArgs::Arg& kArg = kArgs.m_aArgs[iI];

		if (kArg.eKind == CvTraitHookArgs::ARG_INT)
		{
			argsList.add(kArg.iValue);
		}
		else if (kArg.eKind == CvTraitHookArgs::ARG_CITY)
		{
			apyCities.push_back(new CyCity((CvCity*)kArg.pValue));
			argsList.add(gDLL->getPythonIFace()->makePythonObject(apyCities.back()));
		}
		else if (kArg.eKind == CvTraitHookArgs::ARG_UNIT)
		{
			apyUnits.push_back(new CyUnit((CvUnit*)kArg.pValue));
			argsList.add(gDLL->getPythonIFace()->makePythonObject(apyUnits.back()));
		}
		else
		{
			apyPlots.push_back(new CyPlot((CvPlot*)kArg.pValue));
			argsList.add(gDLL->getPythonIFace()->makePythonObject(apyPlots.back()));
		}
	}

	if (bTrait)
	{
		szFunction = (bCondition ? "isTraitHookTrue" : "onTraitHook");
	}
	else if (bInfo)
	{
		szFunction = (bCondition ? "isInfoHookTrue" : "onInfoHook");
	}
	else
	{
		szFunction = (bCondition ? "isUnitHookTrue" : "onUnitHook");
	}
	if (bCondition)
	{
		gDLL->getPythonIFace()->callFunction((bTrait ? PYTraitModule : PYHookModule), szFunction, argsList.makeFunctionArgs(), &lResult);
	}
	else
	{
		gDLL->getPythonIFace()->callFunction((bTrait ? PYTraitModule : PYHookModule), szFunction, argsList.makeFunctionArgs());
	}

	delete pyPlayer;
	for (iI = 0; iI < (int)apyCities.size(); iI++)
	{
		delete apyCities[iI];
	}
	for (iI = 0; iI < (int)apyUnits.size(); iI++)
	{
		delete apyUnits[iI];
	}
	for (iI = 0; iI < (int)apyPlots.size(); iI++)
	{
		delete apyPlots[iI];
	}

	return lResult;
}

// BuildingEffects (added by Trait Workshop): the player values that a building changes in CvPlayer::processBuilding, changed by the
// trait the same way. The values per city (iHurryAngerModifier, iAirUnitCapacity, iAirlift) are summed by the city when it needs
// them, and bNukeImmuneBuildings is read by CvPlot::nuke
void CvPlayer::processTraitBuildingEffects(const CvTraitInfo& kTrait, int iChange)
{
	int iI;

	// Not changeAnarchyModifier: it scales the running timers, which a trait gained and lost would not undo
	m_iAnarchyModifier += kTrait.getAnarchyModifier() * iChange;

	for (iI = 0; iI < NUM_YIELD_TYPES; iI++)
	{
		changeSeaPlotYield((YieldTypes)iI, kTrait.getGlobalSeaPlotYieldChange(iI) * iChange);
	}

	// As the building: CvPlayer::getProductionModifier(ProjectTypes) adds it to the spaceship parts of all the cities
	changeSpaceProductionModifier(kTrait.getGlobalSpaceProductionModifier() * iChange);

	// As the building: once the nukes are allowed, they stay allowed for everybody (CvGame::makeNukesValid)
	if (kTrait.isAllowsNukes() && iChange > 0)
	{
		GC.getGameINLINE().makeNukesValid(true);
	}
}

// SpecialistGreatPeoplePoints (added by Trait Workshop): a trait gained or lost during the game changes the points of the specialists
// that the cities have. Later changes of the specialists are in CvCity::processTraitGreatPeoplePoints
void CvPlayer::processTraitGreatPeoplePoints(const CvTraitInfo& kTrait, int iChange)
{
	CvCity* pLoopCity;
	int iLoop;
	int iI;

	for (iI = 0; iI < kTrait.getNumSpecialistGreatPeoplePoints(); iI++)
	{
		const SpecialistGreatPeoplePoint& kPoint = kTrait.getSpecialistGreatPeoplePoint(iI);

		for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
		{
			pLoopCity->changeTraitGreatPeoplePoints(kPoint, (pLoopCity->getSpecialistCount((SpecialistTypes)kPoint.iSpecialist) + pLoopCity->getFreeSpecialistCount((SpecialistTypes)kPoint.iSpecialist)) * iChange);
		}
	}
}

// The points of one specialist by the traits, for the AI (the kinds added up)
int CvPlayer::getSpecialistGreatPeoplePoints(SpecialistTypes eSpecialist) const
{
	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	int iPoints = 0;
	int iI, iJ;

	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);
		for (iJ = 0; iJ < kTrait.getNumSpecialistGreatPeoplePoints(); iJ++)
		{
			if (kTrait.getSpecialistGreatPeoplePoint(iJ).iSpecialist == eSpecialist)
			{
				iPoints += kTrait.getSpecialistGreatPeoplePoint(iJ).iPoints;
			}
		}
	}

	return iPoints;
}

// CivicRules (added by Trait Workshop): the counts that a civic changes in CvPlayer::processCivics, changed by the trait the same way
void CvPlayer::processTraitCivicRules(const CvTraitInfo& kTrait, int iChange)
{
	int iI;

	for (iI = 0; iI < NUM_TRAIT_CIVIC_RULE_TYPES; iI++)
	{
		if (!kTrait.isCivicRule((TraitCivicRuleTypes)iI))
		{
			continue;
		}

		switch ((TraitCivicRuleTypes)iI)
		{
		case TRAIT_CIVIC_RULE_NO_FOREIGN_TRADE:
			changeNoForeignTradeCount(iChange);
			break;
		case TRAIT_CIVIC_RULE_NO_CORPORATIONS:
			changeNoCorporationsCount(iChange);
			break;
		case TRAIT_CIVIC_RULE_NO_FOREIGN_CORPORATIONS:
			changeNoForeignCorporationsCount(iChange);
			break;
		case TRAIT_CIVIC_RULE_NO_NON_STATE_RELIGION_SPREAD:
			changeNoNonStateReligionSpreadCount(iChange);
			break;
		case TRAIT_CIVIC_RULE_STATE_RELIGION:
			changeStateReligionCount(iChange);
			break;
		default:
			FAssertMsg(false, "A trait civic rule without its effect in processTraitCivicRules");
			break;
		}
	}
}

// TerrainTrades and Abilities of a trait (added by Trait Workshop): what a trait does to the team, as the techs do (CvTeam::processTech).
// The counts are of the team, so each player of a team that has the trait adds one. CvPlayer::setTeam moves them with the player
void CvPlayer::processTraitTeamEffects(const CvTraitInfo& kTrait, int iChange)
{
	int iI;

	// TerrainTrades: it updates the trade networks
	for (iI = 0; iI < GC.getNumTerrainInfos(); iI++)
	{
		if (kTrait.isTerrainTrade(iI))
		{
			GET_TEAM(getTeam()).changeTerrainTradeCount((TerrainTypes)iI, iChange);
		}
	}

	processTraitAbilities(kTrait, iChange);
}

void CvPlayer::moveTraitTeamEffects(int iChange)
{
	int iI;

	for (iI = 0; iI < GC.getNumTraitInfos(); iI++)
	{
		if (hasTrait((TraitTypes)iI))
		{
			processTraitTeamEffects(GC.getTraitInfo((TraitTypes)iI), iChange);
		}
	}
}

// Abilities of the traits (added by Trait Workshop): what the techs do to the team (CvTeam::processTech), added (iChange 1) or
// removed (-1) with the trait. The counts are of the team, so each player of a team that has the ability adds one
void CvPlayer::processTraitAbilities(const CvTraitInfo& kTrait, int iChange)
{
	CvTeam& kTeam = GET_TEAM(getTeam());
	int iI;

	for (iI = 0; iI < NUM_TRAIT_ABILITY_TYPES; iI++)
	{
		if (!kTrait.isAbility((TraitAbilityTypes)iI))
		{
			continue;
		}

		switch ((TraitAbilityTypes)iI)
		{
		case TRAIT_ABILITY_OPEN_BORDERS_TRADING:
			kTeam.changeOpenBordersTradingCount(iChange);
			break;
		case TRAIT_ABILITY_DEFENSIVE_PACT_TRADING:
			kTeam.changeDefensivePactTradingCount(iChange);
			break;
		case TRAIT_ABILITY_PERMANENT_ALLIANCE_TRADING:
			kTeam.changePermanentAllianceTradingCount(iChange);
			break;
		case TRAIT_ABILITY_VASSAL_STATE_TRADING:
			kTeam.changeVassalTradingCount(iChange);
			break;
		case TRAIT_ABILITY_MAP_TRADING:
			kTeam.changeMapTradingCount(iChange);
			break;
		case TRAIT_ABILITY_TECH_TRADING:
			kTeam.changeTechTradingCount(iChange);
			break;
		case TRAIT_ABILITY_GOLD_TRADING:
			kTeam.changeGoldTradingCount(iChange);
			break;
		case TRAIT_ABILITY_BRIDGE_BUILDING:
			kTeam.changeBridgeBuildingCount(iChange);
			break;
		case TRAIT_ABILITY_IRRIGATION:
			kTeam.changeIrrigationCount(iChange);
			break;
		case TRAIT_ABILITY_IGNORE_IRRIGATION:
			kTeam.changeIgnoreIrrigationCount(iChange);
			break;
		case TRAIT_ABILITY_WATER_WORK:
			kTeam.changeWaterWorkCount(iChange);
			break;
		case TRAIT_ABILITY_EXTRA_WATER_SEE_FROM:
			kTeam.changeExtraWaterSeeFromCount(iChange);
			break;
		case TRAIT_ABILITY_RIVER_TRADE:
			kTeam.changeRiverTradeCount(iChange);
			break;
		default:
			FAssertMsg(false, "A trait ability without its effect in processTraitAbilities");
			break;
		}
	}

	for (iI = 0; iI < NUM_DOMAIN_TYPES; iI++)
	{
		if (kTrait.getDomainExtraMoves(iI) != 0)
		{
			kTeam.changeExtraMoves((DomainTypes)iI, kTrait.getDomainExtraMoves(iI) * iChange);
		}
	}

	for (iI = 0; iI < NUM_COMMERCE_TYPES; iI++)
	{
		if (kTrait.isCommerceFlexible(iI))
		{
			kTeam.changeCommerceFlexibleCount((CommerceTypes)iI, iChange);
		}
	}

	changeFeatureProductionModifier(kTrait.getFeatureProductionModifier() * iChange);
}

bool CvPlayer::hasPrereqAndCivics(BuildingTypes eBuilding) const
{
	CvBuildingInfo& kBuilding = GC.getBuildingInfo(eBuilding);
	int iI;

	for (iI = 0; iI < kBuilding.getNumPrereqAndCivics(); iI++)
	{
		if (!isCivicOrReplacing((CivicTypes)kBuilding.getPrereqAndCivic(iI)))
		{
			return false;
		}
	}

	return true;
}

bool CvPlayer::hasPrereqOrCivics(BuildingTypes eBuilding) const
{
	CvBuildingInfo& kBuilding = GC.getBuildingInfo(eBuilding);
	int iI;

	if (kBuilding.getNumPrereqOrCivics() == 0)
	{
		return true;
	}

	for (iI = 0; iI < kBuilding.getNumPrereqOrCivics(); iI++)
	{
		if (isCivicOrReplacing((CivicTypes)kBuilding.getPrereqOrCivic(iI)))
		{
			return true;
		}
	}

	return false;
}

// PrereqOrTraits of units, buildings and civics: an empty list needs no trait, otherwise one of the traits is enough
bool CvPlayer::hasPrereqOrTrait(const std::vector<int>& aiPrereqOrTraits) const
{
	int iI;

	if (aiPrereqOrTraits.empty())
	{
		return true;
	}

	for (iI = 0; iI < (int)aiPrereqOrTraits.size(); iI++)
	{
		if (hasTrait((TraitTypes)aiPrereqOrTraits[iI]))
		{
			return true;
		}
	}

	return false;
}

// DisableTraits of builds, civics and espionage missions: true when the player has one of the traits (an empty list
// disables nothing)
bool CvPlayer::hasDisableTrait(const std::vector<int>& aiDisableTraits) const
{
	return (!aiDisableTraits.empty() && hasPrereqOrTrait(aiDisableTraits));
}

// PrereqOrTraits of the corporation (added by Trait Workshop): the player may found it. False for an unused player slot (no leader)
// when the corporation has traits
bool CvPlayer::isCorporationTraitAllowed(CorporationTypes eCorporation) const
{
	const std::vector<int>& aiTraits = GC.getCorporationInfo(eCorporation).getPrereqOrTraitsVector();

	if (getLeaderType() == NO_LEADER)
	{
		return aiTraits.empty();
	}

	return hasPrereqOrTrait(aiTraits);
}

// A trait the player has says yes (added by Trait Workshop). False for an unused player slot (no leader)
// The first trait (by number) the player has with the flag, or NO_TRAIT (added by Trait Workshop)
TraitTypes CvPlayer::findTraitWithFlag(bool (CvTraitInfo::*pGetter)() const) const
{
	int iI;

	if (getLeaderType() == NO_LEADER)
	{
		return NO_TRAIT;
	}

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		if ((GC.getTraitInfo(aeTraits[iI]).*pGetter)())
		{
			return aeTraits[iI];
		}
	}

	return NO_TRAIT;
}

bool CvPlayer::hasTraitFlag(bool (CvTraitInfo::*pGetter)() const) const
{
	return (findTraitWithFlag(pGetter) != NO_TRAIT);
}

bool CvPlayer::hasTraitFlag(bool (CvTraitInfo::*pGetter)(int) const, int iArg) const
{
	int iI;

	if (getLeaderType() == NO_LEADER)
	{
		return false;
	}

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		if ((GC.getTraitInfo(aeTraits[iI]).*pGetter)(iArg))
		{
			return true;
		}
	}

	return false;
}

// The sum of a value of the traits the player has (added by Trait Workshop)
int CvPlayer::sumTraitValues(int (CvTraitInfo::*pGetter)() const) const
{
	int iSum = 0;
	int iI;

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		iSum += (GC.getTraitInfo(aeTraits[iI]).*pGetter)();
	}

	return iSum;
}

int CvPlayer::sumTraitValues(int (CvTraitInfo::*pGetter)(int) const, int iArg) const
{
	int iSum = 0;
	int iI;

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		iSum += (GC.getTraitInfo(aeTraits[iI]).*pGetter)(iArg);
	}

	return iSum;
}

int CvPlayer::sumTraitValues(int (CvTraitInfo::*pGetter)(int, int) const, int iArg1, int iArg2) const
{
	int iSum = 0;
	int iI;

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		iSum += (GC.getTraitInfo(aeTraits[iI]).*pGetter)(iArg1, iArg2);
	}

	return iSum;
}

// A getter of CityEffect with its arguments, for sumCityEffects (added by Trait Workshop)
struct CityEffectValue0
{
	int (CityEffect::*pGetter)() const;

	int get(const CityEffect& kEffect) const { return (kEffect.*pGetter)(); }
};

struct CityEffectValue1
{
	int (CityEffect::*pGetter)(int) const;
	int iArg;

	int get(const CityEffect& kEffect) const { return (kEffect.*pGetter)(iArg); }
};

struct CityEffectValue2
{
	int (CityEffect::*pGetter)(int, int) const;
	int iArg1;
	int iArg2;

	int get(const CityEffect& kEffect) const { return (kEffect.*pGetter)(iArg1, iArg2); }
};

// CityEffects of the traits (added by Trait Workshop): the sum of a value of the items of the traits of kPlayer (only eTrait unless
// NO_TRAIT) whose CityCondition pCity meets. Counted whenever it is used, so a new capital or a captured city follows at once;
// CvCity::updateCityEffects counts the values the game keeps again. The happiness and the specialists are counted very often:
// the condition is only checked for the items that have the value
template <class T>
static int sumCityEffects(const CvPlayer& kPlayer, const CvCity* pCity, const T& kValue, TraitTypes eTrait)
{
	int iSum = 0;
	int iValue;
	int iI, iJ;

	if (pCity == NULL || kPlayer.getLeaderType() == NO_LEADER)
	{
		return 0;
	}

	const std::vector<TraitTypes>& aeTraits = kPlayer.getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);

		if (kTrait.getNumCityEffects() == 0 || (eTrait != NO_TRAIT && aeTraits[iI] != eTrait))
		{
			continue;
		}

		for (iJ = 0; iJ < kTrait.getNumCityEffects(); iJ++)
		{
			const CityEffect& kEffect = kTrait.getCityEffect(iJ);

			iValue = kValue.get(kEffect);
			if (iValue != 0 && pCity->isCityConditionMet(kEffect.kCondition))
			{
				iSum += iValue;
			}
		}
	}

	return iSum;
}

int CvPlayer::sumCityEffectValues(const CvCity* pCity, int (CityEffect::*pGetter)() const) const
{
	CityEffectValue0 kValue = { pGetter };
	return sumCityEffects(*this, pCity, kValue, NO_TRAIT);
}

int CvPlayer::sumCityEffectValues(const CvCity* pCity, int (CityEffect::*pGetter)(int) const, int iArg, TraitTypes eTrait) const
{
	CityEffectValue1 kValue = { pGetter, iArg };
	return sumCityEffects(*this, pCity, kValue, eTrait);
}

int CvPlayer::sumCityEffectValues(const CvCity* pCity, int (CityEffect::*pGetter)(int, int) const, int iArg1, int iArg2) const
{
	CityEffectValue2 kValue = { pGetter, iArg1, iArg2 };
	return sumCityEffects(*this, pCity, kValue, NO_TRAIT);
}

int CvPlayer::getUnitCombatFreeExperience(UnitCombatTypes eUnitCombat) const
{
	int iExperience = sumTraitValues(&CvTraitInfo::getUnitCombatFreeExperience, eUnitCombat);
	int iI;

	FAssertMsg(eUnitCombat >= 0, "eUnitCombat is expected to be non-negative");
	FAssertMsg(eUnitCombat < GC.getNumUnitCombatInfos(), "eUnitCombat is expected to be within maximum bounds");

	for (iI = 0; iI < getNumCivicEntries(); iI++)	// every civic slot (changed by Trait Workshop)
	{
		if (getCivicByEntry(iI) != NO_CIVIC)
		{
			iExperience += GC.getCivicInfo(getCivicByEntry(iI)).getUnitCombatFreeExperience(eUnitCombat);
		}
	}

	return iExperience;
}

int CvPlayer::getUnitCombatProductionModifier(UnitCombatTypes eUnitCombat) const
{
	int iModifier = sumTraitValues(&CvTraitInfo::getUnitCombatProductionModifier, eUnitCombat);
	int iI;

	FAssertMsg(eUnitCombat >= 0, "eUnitCombat is expected to be non-negative");
	FAssertMsg(eUnitCombat < GC.getNumUnitCombatInfos(), "eUnitCombat is expected to be within maximum bounds");

	for (iI = 0; iI < getNumCivicEntries(); iI++)	// every civic slot (changed by Trait Workshop)
	{
		if (getCivicByEntry(iI) != NO_CIVIC)
		{
			iModifier += GC.getCivicInfo(getCivicByEntry(iI)).getUnitCombatProductionModifier(eUnitCombat);
		}
	}

	return iModifier;
}

int CvPlayer::getUnitCombatUpgradeDiscount(UnitCombatTypes eUnitCombat) const
{
	int iDiscount = sumTraitValues(&CvTraitInfo::getUnitCombatUpgradeDiscount, eUnitCombat);
	int iI;

	FAssertMsg(eUnitCombat >= 0, "eUnitCombat is expected to be non-negative");
	FAssertMsg(eUnitCombat < GC.getNumUnitCombatInfos(), "eUnitCombat is expected to be within maximum bounds");

	for (iI = 0; iI < getNumCivicEntries(); iI++)	// every civic slot (changed by Trait Workshop)
	{
		if (getCivicByEntry(iI) != NO_CIVIC)
		{
			iDiscount += GC.getCivicInfo(getCivicByEntry(iI)).getUnitCombatUpgradeDiscount(eUnitCombat);
		}
	}

	return iDiscount;
}

int CvPlayer::getTraitTerrainYieldChange(TerrainTypes eTerrain, YieldTypes eYield) const
{
	return sumTraitValues(&CvTraitInfo::getTerrainYieldChange, eTerrain, eYield);
}

int CvPlayer::getTraitTerrainYieldChangePerEra(TerrainTypes eTerrain, YieldTypes eYield) const
{
	return sumTraitValues(&CvTraitInfo::getTerrainYieldChangePerEra, eTerrain, eYield);
}

int CvPlayer::getTraitFeatureYieldChange(FeatureTypes eFeature, YieldTypes eYield) const
{
	return sumTraitValues(&CvTraitInfo::getFeatureYieldChange, eFeature, eYield);
}

int CvPlayer::getTraitImprovementYieldChange(ImprovementTypes eImprovement, YieldTypes eYield) const
{
	return sumTraitValues(&CvTraitInfo::getImprovementYieldChanges, eImprovement, eYield);
}

int CvPlayer::getTraitRiverPlotYieldChange(YieldTypes eYield) const
{
	return sumTraitValues(&CvTraitInfo::getRiverPlotYieldChange, eYield);
}

// RiverEdgeYieldPercents of the traits (added by Trait Workshop): see CvPlot::calculateTraitYieldChange
int CvPlayer::getTraitRiverEdgeYieldPercent(YieldTypes eYield) const
{
	return sumTraitValues(&CvTraitInfo::getRiverEdgeYieldPercent, eYield);
}

int CvPlayer::getTraitLakePlotYieldChange(YieldTypes eYield) const
{
	return sumTraitValues(&CvTraitInfo::getLakePlotYieldChange, eYield);
}

int CvPlayer::getTraitLakePlotYieldChangePerEra(YieldTypes eYield) const
{
	return sumTraitValues(&CvTraitInfo::getLakePlotYieldChangePerEra, eYield);
}

// The traits let the units of the player enter the impassable pPlot in its territory (the caller checks the territory).
// Checked in the order of CvPlot::isImpassable: the peak (TERRAIN_PEAK), the feature, the terrain
bool CvPlayer::isTraitPassableInBorders(const CvPlot* pPlot) const
{
	if (pPlot->isPeak())
	{
		TerrainTypes ePeakTerrain = getPeakTerrain();
		return ((ePeakTerrain != NO_TERRAIN) && hasTraitFlag(&CvTraitInfo::isPassableTerrainInBorders, ePeakTerrain));
	}

	if (pPlot->getFeatureType() != NO_FEATURE)
	{
		return hasTraitFlag(&CvTraitInfo::isPassableFeatureInBorders, pPlot->getFeatureType());
	}

	return hasTraitFlag(&CvTraitInfo::isPassableTerrainInBorders, pPlot->getTerrainType());
}

// CITY_PLOTS_DEFAULT_RADIUS and the iCityRadiusChange of the traits whose CityRadiusCultureLevel the city has
int CvPlayer::getCityRadius(CultureLevelTypes eCultureLevel) const
{
	int iRadius = CITY_PLOTS_DEFAULT_RADIUS;
	int iCultureLevel;
	int iI;

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		iCultureLevel = GC.getTraitInfo(aeTraits[iI]).getCityRadiusCultureLevel();

		if (iCultureLevel == NO_CULTURELEVEL || eCultureLevel >= iCultureLevel)
		{
			iRadius += GC.getTraitInfo(aeTraits[iI]).getCityRadiusChange();
		}
	}

	return range(iRadius, 1, CITY_PLOTS_MAX_RADIUS);
}

int CvPlayer::getNextCityRadius() const
{
	return getCityRadius((CultureLevelTypes)(GC.getNumCultureLevelInfos() - 1));
}

int CvPlayer::getSummonDuration() const
{
	return std::max(0, sumTraitValues(&CvTraitInfo::getSummonDuration));
}

bool CvPlayer::isMaintainFeatures(FeatureTypes eFeature) const
{
	return hasTraitFlag(&CvTraitInfo::isMaintainFeatures, eFeature);
}

// A trait keeps the building from becoming obsolete for this player (bIgnoreBuildingObsolescence,
// NoObsoleteBuildingClasses, NoObsoleteSpecialBuildings). Both obsolete techs (the building's and its special
// building's) are ignored.
bool CvPlayer::isIgnoreObsoleteBuilding(BuildingTypes eBuilding) const
{
	SpecialBuildingTypes eSpecialBuilding;
	int iBuildingClass;
	int iI;

	eSpecialBuilding = (SpecialBuildingTypes)GC.getBuildingInfo(eBuilding).getSpecialBuildingType();
	if (eSpecialBuilding != NO_SPECIALBUILDING && isIgnoreObsoleteSpecialBuilding(eSpecialBuilding))
	{
		return true;
	}

	iBuildingClass = GC.getBuildingInfo(eBuilding).getBuildingClassType();

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		if (GC.getTraitInfo(aeTraits[iI]).isIgnoreBuildingObsolescence() || GC.getTraitInfo(aeTraits[iI]).isNoObsoleteBuildingClass(iBuildingClass))
		{
			return true;
		}
	}

	return false;
}

// A trait keeps all the buildings of the special building type from becoming obsolete for this player
bool CvPlayer::isIgnoreObsoleteSpecialBuilding(SpecialBuildingTypes eSpecialBuilding) const
{
	int iI;

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		if (GC.getTraitInfo(aeTraits[iI]).isIgnoreBuildingObsolescence() || GC.getTraitInfo(aeTraits[iI]).isNoObsoleteSpecialBuilding(eSpecialBuilding))
		{
			return true;
		}
	}

	return false;
}

// Obsolete for the team (CvTeam::isObsoleteBuilding, from techs) and not kept by a trait of this player. The buildings
// of the cities use this, so a building can be obsolete in the cities of one team member and active in another's.
bool CvPlayer::isObsoleteBuilding(BuildingTypes eBuilding) const
{
	return (GET_TEAM(getTeam()).isObsoleteBuilding(eBuilding) && !isIgnoreObsoleteBuilding(eBuilding));
}

// The most cities the player can found (added by Trait Workshop): the smallest city limit of the traits (iMaxCities,
// iMaxCitiesPercent) on the map size of the game. -1: no limit.
// The world wonders in all the cities of the player (added by Trait Workshop)
int CvPlayer::getNumWorldWonders() const
{
	CvCity* pLoopCity;
	int iCount = 0;
	int iLoop;

	for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
	{
		iCount += pLoopCity->getNumWorldWonders();
	}

	return iCount;
}

// BuildingCombatPercents (added by Trait Workshop): the buildings of the class, or of all the classes of the special building, in
// all the cities of the player. getBuildingClassCount leaves out the obsolete buildings (CvCity::processBuilding), and keeps
// those a trait keeps from becoming obsolete. The class goes by its default building (special building and religion). With
// bStateReligion, only the classes of the state religion of the player count (none without a state religion).
int CvPlayer::getNumActiveBuildingsForCombat(BuildingClassTypes eBuildingClass, SpecialBuildingTypes eSpecialBuilding, bool bStateReligion) const
{
	BuildingTypes eDefaultBuilding;
	int iReligion;
	int iCount = 0;
	int iI;

	if (bStateReligion && getStateReligion() == NO_RELIGION)
	{
		return 0;
	}

	for (iI = 0; iI < GC.getNumBuildingClassInfos(); iI++)
	{
		if (eBuildingClass != NO_BUILDINGCLASS && iI != eBuildingClass)
		{
			continue;
		}

		if (getBuildingClassCount((BuildingClassTypes)iI) <= 0)
		{
			continue;
		}

		eDefaultBuilding = (BuildingTypes)GC.getBuildingClassInfo((BuildingClassTypes)iI).getDefaultBuildingIndex();
		if (eDefaultBuilding == NO_BUILDING)
		{
			continue;
		}

		if (eBuildingClass == NO_BUILDINGCLASS && GC.getBuildingInfo(eDefaultBuilding).getSpecialBuildingType() != eSpecialBuilding)
		{
			continue;
		}

		if (bStateReligion)
		{
			iReligion = GC.getBuildingInfo(eDefaultBuilding).getReligionType();
			if (iReligion == NO_RELIGION)
			{
				iReligion = GC.getBuildingInfo(eDefaultBuilding).getPrereqReligion();
			}
			if (iReligion != getStateReligion())
			{
				continue;
			}
		}

		iCount += getBuildingClassCount((BuildingClassTypes)iI);
	}

	return iCount;
}

// After a world wonder or a building with the world wonder changes is added or removed (added by Trait Workshop): the yields
// and the building commerce of all the cities
// What GlobalBuildingExtraCommerces of the player's buildings add to one building of the class (added by Trait Workshop)
int CvPlayer::getBuildingClassExtraCommerce(BuildingClassTypes eBuildingClass, CommerceTypes eCommerce) const
{
	return ((m_paiBuildingClassExtraCommerce != NULL) ? m_paiBuildingClassExtraCommerce[eBuildingClass * NUM_COMMERCE_TYPES + eCommerce] : 0);
}

// BuildingEraChanges of the traits (added by Trait Workshop): the game year in which the player entered each era, to compare it
// with the year a building was built, which BtS keeps (CvCity::getNumErasSinceBuilt). From setCurrentEra; a technology can skip an era
void CvPlayer::recordEraYears(EraTypes eOldEra)
{
	CvCity* pLoopCity;
	int iLoop;
	int iI;

	if (m_paiEraYear == NULL)
	{
		return;
	}

	for (iI = std::max(0, eOldEra + 1); iI <= getCurrentEra(); iI++)
	{
		if (m_paiEraYear[iI] == MIN_INT)
		{
			m_paiEraYear[iI] = GC.getGameINLINE().getGameTurnYear();
		}
	}

	updateBuildingCommerce();

	if (hasTraitFlag(&CvTraitInfo::isAnyBuildingEraYieldChange))
	{
		for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
		{
			pLoopCity->updateDynamicBuildingYields();
		}
	}
}

int CvPlayer::countErasSince(int iYear) const
{
	int iCount = 0;
	int iI;

	if (m_paiEraYear == NULL)
	{
		return 0;
	}

	for (iI = 0; iI <= getCurrentEra(); iI++)
	{
		if (m_paiEraYear[iI] != MIN_INT && m_paiEraYear[iI] > iYear)
		{
			iCount++;
		}
	}

	return iCount;
}

void CvPlayer::changeBuildingClassExtraCommerce(BuildingClassTypes eBuildingClass, CommerceTypes eCommerce, int iChange)
{
	CvCity* pLoopCity;
	int iLoop;

	if (iChange != 0 && m_paiBuildingClassExtraCommerce != NULL)
	{
		m_paiBuildingClassExtraCommerce[eBuildingClass * NUM_COMMERCE_TYPES + eCommerce] += iChange;

		for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
		{
			pLoopCity->updateBuildingCommerce();
		}
	}
}

// SpecialistCommerceChanges of the traits (added by Trait Workshop): commerce each specialist of the type adds, as
// getSpecialistExtraCommerce does for all specialists. The cities add it to their base commerce.
int CvPlayer::getSpecialistTypeExtraCommerce(SpecialistTypes eSpecialist, CommerceTypes eCommerce) const
{
	FAssertMsg(eSpecialist >= 0 && eSpecialist < GC.getNumSpecialistInfos(), "eSpecialist out of range");
	FAssertMsg(eCommerce >= 0 && eCommerce < NUM_COMMERCE_TYPES, "eCommerce out of range");
	return ((m_paiSpecialistTypeExtraCommerce != NULL) ? m_paiSpecialistTypeExtraCommerce[eSpecialist * NUM_COMMERCE_TYPES + eCommerce] : 0);
}

void CvPlayer::changeSpecialistTypeExtraCommerce(SpecialistTypes eSpecialist, CommerceTypes eCommerce, int iChange)
{
	if (iChange != 0 && m_paiSpecialistTypeExtraCommerce != NULL)
	{
		m_paiSpecialistTypeExtraCommerce[eSpecialist * NUM_COMMERCE_TYPES + eCommerce] += iChange;
		updateCommerce(eCommerce);
		AI_makeAssignWorkDirty();
	}
}

// The player effects of the bonuses (added by Trait Workshop, FFH2 applies them in the capital): the value of each bonus the capital
// has, counted once, or once per copy with bModifierPerBonus. 0 without a capital
int CvPlayer::getCapitalBonusEffect(int (CvBonusInfo::*pGetter)() const) const
{
	CvCity* pCapital = getCapitalCity();
	int iTotal = 0;
	int iValue;
	int iI;

	if (pCapital == NULL)
	{
		return 0;
	}

	for (iI = 0; iI < GC.getNumBonusInfos(); iI++)
	{
		iValue = (GC.getBonusInfo((BonusTypes)iI).*pGetter)();

		if (iValue != 0)
		{
			iTotal += iValue * pCapital->getBonusEffectCount((BonusTypes)iI);
		}
	}

	return iTotal;
}

// iHealChange of the bonuses (FFH2): heal of the player's units in friendly territory, % per turn
int CvPlayer::getBonusHealChange() const
{
	return getCapitalBonusEffect(&CvBonusInfo::getHealChange);
}

// iHealChangeEnemy of the bonuses (FFH2): heal of enemy units in the player's territory, % per turn
int CvPlayer::getBonusHealChangeEnemy() const
{
	return getCapitalBonusEffect(&CvBonusInfo::getHealChangeEnemy);
}

// iDiscoverRandModifier of the bonuses (FFH2): % to the chance an improvement of the player discovers a bonus
int CvPlayer::getBonusDiscoverRandModifier() const
{
	return getCapitalBonusEffect(&CvBonusInfo::getDiscoverRandModifier);
}

// Recalculates the tech changes of buildings in all the cities (added by Trait Workshop)
void CvPlayer::updateBuildingChangeEffects()
{
	CvCity* pLoopCity;
	int iLoop;

	for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
	{
		pLoopCity->updateBuildingCommerce();
		pLoopCity->updateDynamicBuildingYields();
		pLoopCity->updateExtraBuildingHappiness();
		pLoopCity->updateExtraBuildingHealth();
		pLoopCity->updateBuildingChangeSpecialists();
	}
}

void CvPlayer::updateWorldWonderEffects()
{
	CvCity* pLoopCity;
	int iLoop;

	for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
	{
		pLoopCity->updateDynamicBuildingYields();
		pLoopCity->updateBuildingCommerce();
		pLoopCity->updateCommerce();	// (Global)WorldWonderCommerceChanges of the traits, which are not building commerce
	}
}

// MIN_CITY_RANGE with iMinCityRangeChange of the traits (added by Trait Workshop): 0 lets cities be next to each other
int CvPlayer::getMinCityRange() const
{
	if (getLeaderType() == NO_LEADER)
	{
		return GC.getMIN_CITY_RANGE();
	}

	return std::max(0, GC.getMIN_CITY_RANGE() + sumTraitValues(&CvTraitInfo::getMinCityRangeChange));
}

// bFoundInForeignTerritory of the traits (added by Trait Workshop)
bool CvPlayer::isFoundInForeignTerritory() const
{
	return hasTraitFlag(&CvTraitInfo::isFoundInForeignTerritory);
}

// iLandMovesChange / iSeaMovesChange of the traits (added by Trait Workshop): the moves the units of the domain get. CvUnit::baseMoves
// asks all the time (paths), so the sums are kept with the list of the traits (getHeldTraits)
int CvPlayer::getTraitMovesChange(DomainTypes eDomain) const
{
	if (getLeaderType() == NO_LEADER || (eDomain != DOMAIN_LAND && eDomain != DOMAIN_SEA))
	{
		return 0;
	}

	getHeldTraits();	// makes the sums again when the traits are not the same
	return ((eDomain == DOMAIN_LAND) ? m_iHeldTraitsLandMoves : m_iHeldTraitsSeaMoves);
}

// iGoldenAgeLandMovesChange / iGoldenAgeSeaMovesChange of the traits (added by Trait Workshop): the moves the units of the domain get
// during a golden age. CvUnit::baseMoves asks only during a golden age
int CvPlayer::getGoldenAgeMovesChange(DomainTypes eDomain) const
{
	if (getLeaderType() == NO_LEADER)
	{
		return 0;
	}

	switch (eDomain)
	{
	case DOMAIN_LAND:
		return sumTraitValues(&CvTraitInfo::getGoldenAgeLandMovesChange);
	case DOMAIN_SEA:
		return sumTraitValues(&CvTraitInfo::getGoldenAgeSeaMovesChange);
	default:
		return 0;
	}
}

// bInlandCanals of the traits (added by Trait Workshop)
bool CvPlayer::isInlandCanals() const
{
	return hasTraitFlag(&CvTraitInfo::isInlandCanals);
}

// bNoGlobalWarmingInBorders of the traits (added by Trait Workshop)
bool CvPlayer::isNoGlobalWarmingInBorders() const
{
	return hasTraitFlag(&CvTraitInfo::isNoGlobalWarmingInBorders);
}

// bNoPillageInBorders of the traits (added by Trait Workshop)
bool CvPlayer::isNoPillageInBorders() const
{
	return hasTraitFlag(&CvTraitInfo::isNoPillageInBorders);
}

// Gold this turn from GoldInterest/iPercent / GoldInterest/iMax of the traits (added by Trait Workshop): each trait gives its %
// of the treasury, at most its maximum. Part of calculateGoldRate, so doGold gives it and the interface shows it.
int CvPlayer::getGoldInterest() const
{
	int iInterest = 0;
	int iTraitInterest;
	int iI;

	if (getGold() <= 0)
	{
		return 0;
	}

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		if (GC.getTraitInfo(aeTraits[iI]).getGoldInterestPercent() > 0)
		{
			iTraitInterest = (getGold() * GC.getTraitInfo(aeTraits[iI]).getGoldInterestPercent()) / 100;
			if (GC.getTraitInfo(aeTraits[iI]).getGoldInterestMax() > 0)
			{
				iTraitInterest = std::min(iTraitInterest, GC.getTraitInfo(aeTraits[iI]).getGoldInterestMax());
			}
			iInterest += iTraitInterest;
		}
	}

	return iInterest;
}

// iDebtTurns of the traits (added by Trait Workshop): the treasury can go so far below 0 without a strike: the turns of all the traits
// times the expenses of a turn (upkeep of the cities, units and civics, with the inflation). It grows with the empire and the era, and
// the tax rate does not change it
int CvPlayer::getDebtLimit() const
{
	int iTurns = sumTraitValues(&CvTraitInfo::getDebtTurns);

	return ((iTurns > 0) ? iTurns * calculateInflatedCosts() : 0);
}

// The lowest treasury at the end of a turn (added by Trait Workshop): below it, doGold calls a strike. bPlanned: for
// verifyGoldCommercePercent, which raises the tax rate to stay above it. 0 as in BtS, or with iDebtTurns of the traits the debt limit.
// A debt that is over the limit (the expenses went down, or the trait was lost) stays as it is, and only a turn with a loss is a strike
int CvPlayer::getMinGold(bool bPlanned) const
{
	if (!m_bDebt && sumTraitValues(&CvTraitInfo::getDebtTurns) <= 0)
	{
		return 0;
	}

	// The AI does not make a debt on purpose
	return std::min(getGold(), ((bPlanned && !isHuman()) ? 0 : -getDebtLimit()));
}

// PrereqOrTraits of the bonuses (added by Trait Workshop): the plots with the bonuses of the trait count for the team only while a
// player of the team has it. Also the obsolete bonuses the trait keeps (bIgnoreBonusObsolescence, NoObsoleteBonuses). bAdd
// false before the trait changes, true after it
void CvPlayer::updateTraitBonusPlots(TraitTypes eTrait, bool bAdd)
{
	std::vector<int> aiBonuses;
	int iI, iJ;

	// FreeBonuses (added by Trait Workshop): the trade network of the capital, which counts them (as the imported bonuses)
	if (GC.getTraitInfo(eTrait).isAnyFreeBonus() && getCapitalCity() != NULL)
	{
		getCapitalCity()->plot()->updatePlotGroupBonus(bAdd);
	}

	for (iI = 0; iI < GC.getNumBonusInfos(); iI++)
	{
		if (GC.getBonusInfo((BonusTypes)iI).getTechObsolete() != NO_TECH && GC.getTraitInfo(eTrait).isBonusObsolescenceIgnored(iI))
		{
			aiBonuses.push_back(iI);
			continue;
		}

		// RevealBonuses (added by Trait Workshop)
		if (GC.getTraitInfo(eTrait).isRevealBonus(iI))
		{
			aiBonuses.push_back(iI);
			continue;
		}

		for (iJ = 0; iJ < GC.getBonusInfo((BonusTypes)iI).getNumPrereqOrTraits(); iJ++)
		{
			if (GC.getBonusInfo((BonusTypes)iI).getPrereqOrTraits(iJ) == eTrait)
			{
				aiBonuses.push_back(iI);
				break;
			}
		}
	}

	if (aiBonuses.empty())
	{
		return;
	}

	for (iI = 0; iI < GC.getMapINLINE().numPlotsINLINE(); iI++)
	{
		CvPlot* pLoopPlot = GC.getMapINLINE().plotByIndexINLINE(iI);

		if (pLoopPlot->getBonusType() != NO_BONUS && std::find(aiBonuses.begin(), aiBonuses.end(), (int)pLoopPlot->getBonusType()) != aiBonuses.end())
		{
			if (pLoopPlot->getTeam() == getTeam())
			{
				pLoopPlot->updatePlotGroupBonus(bAdd);
			}

			if (bAdd)
			{
				pLoopPlot->updateYield();
				pLoopPlot->setLayoutDirty(true);
			}
		}
	}
}

// The active player in the AI observe mode (added by Trait Workshop): alive with nothing, and out of the game for everyone else
bool CvPlayer::isObserver() const
{
	return (GC.getGameINLINE().isObserveMode() && getID() == GC.getGameINLINE().getActivePlayer());
}

// ReplacedCivic (added by Trait Workshop): the player can adopt a civic that replaces this one. A replacement the player cannot
// adopt yet, for lack of the tech, leaves the replaced civic available. A civic can only replace an earlier one, so going
// through canDoCivics ends
bool CvPlayer::isCivicReplaced(CivicTypes eCivic) const
{
	int iI;

	for (iI = 0; iI < GC.getNumCivicInfos(); iI++)
	{
		if (GC.getCivicInfo((CivicTypes)iI).getReplacedCivic() == eCivic && canDoCivics((CivicTypes)iI))
		{
			return true;
		}
	}

	return false;
}

// The traits eCivic gives this player through bFavoriteCivic of ConditionalFreeTraits (added by Trait Workshop): it is the favorite
// civic of the leader or replaces it (ReplacedCivic). For the displays, it does not look at the other conditions of the items
void CvPlayer::getFavoriteCivicTraits(CivicTypes eCivic, std::vector<TraitTypes>& aeTraits) const
{
	int iLoopCivic;
	int iI, iJ;

	aeTraits.clear();

	if (getLeaderType() == NO_LEADER || GC.getLeaderHeadInfo(getLeaderType()).getFavoriteCivic() == NO_CIVIC)
	{
		return;
	}

	// A civic can only replace an earlier one, so this ends
	iLoopCivic = eCivic;
	while (iLoopCivic != NO_CIVIC && iLoopCivic != GC.getLeaderHeadInfo(getLeaderType()).getFavoriteCivic())
	{
		iLoopCivic = GC.getCivicInfo((CivicTypes)iLoopCivic).getReplacedCivic();
	}

	if (iLoopCivic == NO_CIVIC)
	{
		return;
	}

	for (iI = 0; iI < GC.getNumTraitInfos(); iI++)
	{
		if (hasTrait((TraitTypes)iI))
		{
			for (iJ = 0; iJ < GC.getTraitInfo((TraitTypes)iI).getNumConditionalFreeTraits(); iJ++)
			{
				const ConditionalFreeTrait& kCondition = GC.getTraitInfo((TraitTypes)iI).getConditionalFreeTrait(iJ);
				if (kCondition.bFavoriteCivic && std::find(aeTraits.begin(), aeTraits.end(), (TraitTypes)kCondition.iTrait) == aeTraits.end())
				{
					aeTraits.push_back((TraitTypes)kCondition.iTrait);
				}
			}
		}
	}
}

bool CvPlayer::isFavoriteCivicWithTraits(CivicTypes eCivic) const
{
	std::vector<TraitTypes> aeTraits;

	getFavoriteCivicTraits(eCivic, aeTraits);
	return !aeTraits.empty();
}

// For the lists that show what a player will get with the techs, as canBuildByTraits (added by Trait Workshop)
bool CvPlayer::canDoCivicByTraits(CivicTypes eCivic) const
{
	int iI;

	if (!hasPrereqOrTrait(GC.getCivicInfo(eCivic).getPrereqOrTraitsVector()))
	{
		return false;
	}

	if (hasDisableTrait(GC.getCivicInfo(eCivic).getDisableTraitsVector()))
	{
		return false;
	}

	for (iI = 0; iI < GC.getNumCivicInfos(); iI++)
	{
		// As isCivicReplaced: a replacement that a trait forbids (DisableTraits) leaves the replaced civic
		if (GC.getCivicInfo((CivicTypes)iI).getReplacedCivic() == eCivic && canDoCivicByTraits((CivicTypes)iI))
		{
			return false;
		}
	}

	return true;
}

// isCivic, and a civic that replaces this one counts as this one for what asks for it (added by Trait Workshop)
bool CvPlayer::isCivicOrReplacing(CivicTypes eCivic) const
{
	int iI;

	if (isCivic(eCivic))
	{
		return true;
	}

	for (iI = 0; iI < GC.getNumCivicInfos(); iI++)
	{
		if (GC.getCivicInfo((CivicTypes)iI).getReplacedCivic() == eCivic && isCivicOrReplacing((CivicTypes)iI))
		{
			return true;
		}
	}

	return false;
}

// The initial civic of the civilization, or what replaces it for this player without needing a tech (added by Trait Workshop)
CivicTypes CvPlayer::getInitialCivic(CivicOptionTypes eCivicOption) const
{
	CivicTypes eCivic = (CivicTypes)GC.getCivilizationInfo(getCivilizationType()).getCivilizationInitialCivics(eCivicOption);
	int iI;

	for (iI = 0; iI < GC.getNumCivicInfos(); iI++)
	{
		const CvCivicInfo& kCivic = GC.getCivicInfo((CivicTypes)iI);
		if (kCivic.getReplacedCivic() == eCivic && kCivic.getTechPrereq() == NO_TECH && hasPrereqOrTrait(kCivic.getPrereqOrTraitsVector()) && !hasDisableTrait(kCivic.getDisableTraitsVector()))
		{
			eCivic = (CivicTypes)iI;
		}
	}

	return eCivic;
}

// The unit of the unit class for this player (added by Trait Workshop): UniqueUnits of the traits, then the civilization, then the unit
// learned by conquest (bConquestLearnUniqueUnits) for a class where the first two give the default unit
int CvPlayer::getCivilizationUnit(int iUnitClass) const
{
	int iUnit;

	iUnit = getNativeCivilizationUnit(iUnitClass);

	if (iUnitClass >= 0 && m_paiLearnedUnit != NULL && m_paiLearnedUnit[iUnitClass] != NO_UNIT)
	{
		if (iUnit == GC.getUnitClassInfo((UnitClassTypes)iUnitClass).getDefaultUnitIndex() && isConquestLearnUniqueUnits())
		{
			return m_paiLearnedUnit[iUnitClass];
		}
	}

	return iUnit;
}

// The same for buildings (added by Trait Workshop)
int CvPlayer::getCivilizationBuilding(int iBuildingClass) const
{
	int iBuilding;

	iBuilding = getNativeCivilizationBuilding(iBuildingClass);

	if (iBuildingClass >= 0 && m_paiLearnedBuilding != NULL && m_paiLearnedBuilding[iBuildingClass] != NO_BUILDING)
	{
		if (iBuilding == GC.getBuildingClassInfo((BuildingClassTypes)iBuildingClass).getDefaultBuildingIndex() && isConquestLearnUniqueBuildings())
		{
			return m_paiLearnedBuilding[iBuildingClass];
		}
	}

	return iBuilding;
}

// The unit of the unit class without the learned ones (added by Trait Workshop): UniqueUnits of the traits, before the civilization.
// The first trait in the order of the XML wins
int CvPlayer::getNativeCivilizationUnit(int iUnitClass) const
{
	int iUnit;
	int iI;

	if (getLeaderType() != NO_LEADER)
	{
		const std::vector<TraitTypes>& aeTraits = getHeldTraits();
		for (iI = 0; iI < (int)aeTraits.size(); iI++)
		{
			if (GC.getTraitInfo(aeTraits[iI]).getNumUniqueUnits() > 0)
			{
				iUnit = GC.getTraitInfo(aeTraits[iI]).getUniqueUnitForClass(iUnitClass);
				if (iUnit != NO_UNIT)
				{
					return iUnit;
				}
			}
		}
	}

	return GC.getCivilizationInfo(getCivilizationType()).getCivilizationUnits(iUnitClass);
}

// The same for UniqueBuildings (added by Trait Workshop)
int CvPlayer::getNativeCivilizationBuilding(int iBuildingClass) const
{
	int iBuilding;
	int iI;

	if (getLeaderType() != NO_LEADER)
	{
		const std::vector<TraitTypes>& aeTraits = getHeldTraits();
		for (iI = 0; iI < (int)aeTraits.size(); iI++)
		{
			if (GC.getTraitInfo(aeTraits[iI]).getNumUniqueBuildings() > 0)
			{
				iBuilding = GC.getTraitInfo(aeTraits[iI]).getUniqueBuildingForClass(iBuildingClass);
				if (iBuilding != NO_BUILDING)
				{
					return iBuilding;
				}
			}
		}
	}

	return GC.getCivilizationInfo(getCivilizationType()).getCivilizationBuildings(iBuildingClass);
}

// bConquestLearnUniqueUnits and bConquestLearnUniqueBuildings of the traits (added by Trait Workshop): see learnConquestUniques
bool CvPlayer::isConquestLearnUniqueUnits() const
{
	return hasTraitFlag(&CvTraitInfo::isConquestLearnUniqueUnits);
}

bool CvPlayer::isConquestLearnUniqueBuildings() const
{
	return hasTraitFlag(&CvTraitInfo::isConquestLearnUniqueBuildings);
}

int CvPlayer::getLearnedUnit(int iUnitClass) const
{
	return ((m_paiLearnedUnit != NULL && iUnitClass >= 0 && iUnitClass < GC.getNumUnitClassInfos()) ? m_paiLearnedUnit[iUnitClass] : NO_UNIT);
}

int CvPlayer::getLearnedBuilding(int iBuildingClass) const
{
	return ((m_paiLearnedBuilding != NULL && iBuildingClass >= 0 && iBuildingClass < GC.getNumBuildingClassInfos()) ? m_paiLearnedBuilding[iBuildingClass] : NO_BUILDING);
}

// Conquest/bLearnFromVassals of the traits (added by Trait Workshop): see CvTeam::teachVassalUniques
bool CvPlayer::isLearnFromVassals() const
{
	return hasTraitFlag(&CvTraitInfo::isLearnFromVassals);
}

// Conquest/bStackUniques of the traits (added by Trait Workshop): the uniques of m_aiStackedUnits and m_aiStackedBuildings can be
// trained and constructed beside the unit and the building of their class. Only while a trait has the tag
bool CvPlayer::isStackUniques() const
{
	return hasTraitFlag(&CvTraitInfo::isStackUniques);
}

bool CvPlayer::isCivilizationUnit(UnitTypes eUnit) const
{
	if (eUnit == NO_UNIT)
	{
		return false;
	}

	if (getCivilizationUnit(GC.getUnitInfo(eUnit).getUnitClassType()) == eUnit)
	{
		return true;
	}

	return (!m_aiStackedUnits.empty() && std::find(m_aiStackedUnits.begin(), m_aiStackedUnits.end(), (int)eUnit) != m_aiStackedUnits.end() && isStackUniques());
}

bool CvPlayer::isCivilizationBuilding(BuildingTypes eBuilding) const
{
	if (eBuilding == NO_BUILDING)
	{
		return false;
	}

	if (getCivilizationBuilding(GC.getBuildingInfo(eBuilding).getBuildingClassType()) == eBuilding)
	{
		return true;
	}

	return (!m_aiStackedBuildings.empty() && std::find(m_aiStackedBuildings.begin(), m_aiStackedBuildings.end(), (int)eBuilding) != m_aiStackedBuildings.end() && isStackUniques());
}

int CvPlayer::getNumTrainableUnits() const
{
	return GC.getNumUnitClassInfos() + ((!m_aiStackedUnits.empty() && isStackUniques()) ? (int)m_aiStackedUnits.size() : 0);
}

int CvPlayer::getTrainableUnit(int iIndex) const
{
	int iStacked = iIndex - GC.getNumUnitClassInfos();

	if (iStacked < 0)
	{
		return getCivilizationUnit(iIndex);
	}

	if (iStacked >= (int)m_aiStackedUnits.size() || !isStackUniques())
	{
		return NO_UNIT;
	}

	// already in the list as the unit of its class (UniqueUnits of a trait gained later)
	if (getCivilizationUnit(GC.getUnitInfo((UnitTypes)m_aiStackedUnits[iStacked]).getUnitClassType()) == m_aiStackedUnits[iStacked])
	{
		return NO_UNIT;
	}

	return m_aiStackedUnits[iStacked];
}

int CvPlayer::getNumConstructableBuildings() const
{
	return GC.getNumBuildingClassInfos() + ((!m_aiStackedBuildings.empty() && isStackUniques()) ? (int)m_aiStackedBuildings.size() : 0);
}

int CvPlayer::getConstructableBuilding(int iIndex) const
{
	int iStacked = iIndex - GC.getNumBuildingClassInfos();

	if (iStacked < 0)
	{
		return getCivilizationBuilding(iIndex);
	}

	if (iStacked >= (int)m_aiStackedBuildings.size() || !isStackUniques())
	{
		return NO_BUILDING;
	}

	if (getCivilizationBuilding(GC.getBuildingInfo((BuildingTypes)m_aiStackedBuildings[iStacked]).getBuildingClassType()) == m_aiStackedBuildings[iStacked])
	{
		return NO_BUILDING;
	}

	return m_aiStackedBuildings[iStacked];
}

// CityFoundedTerrains of the traits (added by Trait Workshop): the terrain that pPlot gets when this player founds a city on
// pCityPlot, NO_TERRAIN if it stays. Not the peaks, and not the territory of other players. Also for the AI, before the city exists
TerrainTypes CvPlayer::getFoundedTerrain(const CvPlot* pCityPlot, const CvPlot* pPlot) const
{
	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	int iDistance;
	int iTerrain;
	int iI;

	if (pPlot->isPeak() || (pPlot->isOwned() && pPlot->getOwnerINLINE() != getID()))
	{
		return NO_TERRAIN;
	}

	iDistance = stepDistance(pCityPlot->getX_INLINE(), pCityPlot->getY_INLINE(), pPlot->getX_INLINE(), pPlot->getY_INLINE());

	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);

		if (kTrait.isAnyCityFoundedTerrain() && iDistance <= kTrait.getCityFoundedTerrainRange())
		{
			iTerrain = kTrait.getCityFoundedTerrainChange(pPlot->getTerrainType());

			if (iTerrain != NO_TERRAIN && GC.getTerrainInfo((TerrainTypes)iTerrain).isWater() == pPlot->isWater())
			{
				return (TerrainTypes)iTerrain;
			}
		}
	}

	return NO_TERRAIN;
}

// From found(), when the city exists. Hills, features, resources and improvements stay
void CvPlayer::changeFoundedTerrains(const CvCity* pCity)
{
	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	CvPlot* pLoopPlot;
	TerrainTypes eTerrain;
	int iRange = -1;
	int iDX;
	int iDY;
	int iI;

	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		if (GC.getTraitInfo(aeTraits[iI]).isAnyCityFoundedTerrain())
		{
			iRange = std::max(iRange, GC.getTraitInfo(aeTraits[iI]).getCityFoundedTerrainRange());
		}
	}

	for (iDX = -iRange; iDX <= iRange; iDX++)
	{
		for (iDY = -iRange; iDY <= iRange; iDY++)
		{
			pLoopPlot = plotXY(pCity->getX_INLINE(), pCity->getY_INLINE(), iDX, iDY);

			if (pLoopPlot != NULL)
			{
				eTerrain = getFoundedTerrain(pCity->plot(), pLoopPlot);

				if (eTerrain != NO_TERRAIN)
				{
					pLoopPlot->setTerrainType(eTerrain, true, true);
				}
			}
		}
	}
}

// bGainTraitOnCapitalCapture (bAll false: acquireCity, when this player conquers the capital of eFrom),
// bGainTraitsOnElimination (bAll true: setAlive, when eFrom is eliminated) and GainTraitsOnFriendly (doGainTraitsOnFriendly, when
// eFrom becomes friendly) of the traits (added by Trait Workshop). The candidates are
// the basic traits (bBasicTrait) of the leader and the civilization of eFrom (hasBaseTrait, not the traits eFrom gained during
// the game) that this player does not have yet. bAll false gives one of them at random, bAll true gives all of them. Nothing
// when there is no candidate. The traits are given for good (changeFreeTraitCount), with the message szMessageKey (%s1 the leader
// of eFrom, %s2 the trait) to this player
void CvPlayer::gainBasicTraitsOf(PlayerTypes eFrom, bool bAll, const char* szMessageKey)
{
	std::vector<TraitTypes> aeTraits;
	CvWString szBuffer;
	TraitTypes eTrait;
	int iI;

	if (eFrom == NO_PLAYER || eFrom == getID() || GET_PLAYER(eFrom).getLeaderType() == NO_LEADER)
	{
		return;
	}

	for (iI = 0; iI < GC.getNumTraitInfos(); iI++)
	{
		if (GC.getTraitInfo((TraitTypes)iI).isBasicTrait() && GET_PLAYER(eFrom).hasBaseTrait((TraitTypes)iI) && !hasTrait((TraitTypes)iI))
		{
			aeTraits.push_back((TraitTypes)iI);
		}
	}

	if (aeTraits.empty())
	{
		return;
	}

	if (!bAll)
	{
		eTrait = aeTraits[GC.getGameINLINE().getSorenRandNum((int)aeTraits.size(), "Gain basic trait")];
		aeTraits.clear();
		aeTraits.push_back(eTrait);
	}

	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		changeFreeTraitCount(aeTraits[iI], 1);

		szBuffer = gDLL->getText(szMessageKey, GET_PLAYER(eFrom).getNameKey(), GC.getTraitInfo(aeTraits[iI]).getTextKeyWide());
		gDLL->getInterfaceIFace()->addMessage(getID(), true, GC.getEVENT_MESSAGE_TIME(), szBuffer, "AS2D_GOLDAGESTART", MESSAGE_TYPE_MAJOR_EVENT, NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_HIGHLIGHT_TEXT"));
	}
}

// bConquestLearnUniqueUnits and bConquestLearnUniqueBuildings of the traits (added by Trait Workshop): called by acquireCity when this
// player conquers a city of eOldOwner, before the buildings of the city are given to this player. This player learns the unique
// units and buildings of the civilization of eOldOwner (CIV4CivilizationInfos.xml, not the traits of eOldOwner) for the classes
// where it has no unique of its own (getNativeCivilizationUnit / getNativeCivilizationBuilding give the default one). A later
// one replaces an earlier one of the same class. With bStackUniques the classes with a unique (of its own or learned before) get the
// new one beside it (m_aiStackedUnits, m_aiStackedBuildings; not the wonders, and nothing is rebuilt). CvTeam::teachVassalUniques
// calls it for the vassals. The existing units stay as they are. In the cities of this player, the
// buildings of the class are rebuilt as the learned one, and the orders and the production of the old unit or building move to
// the learned one. The free buildings (setNumFreeBuilding) stay as they are, since the things that give them take them back
void CvPlayer::learnConquestUniques(PlayerTypes eOldOwner)
{
	CLLNode<OrderData>* pOrderNode;
	CvCity* pLoopCity;
	CvWString szList;
	CvWString szBuffer;
	CivilizationTypes eOldCiv;
	UnitTypes eOldUnit;
	UnitTypes eNewUnit;
	BuildingTypes eOldBuilding;
	BuildingTypes eNewBuilding;
	PlayerTypes eBuildingOwner;
	bool bUnits;
	bool bBuildings;
	bool bStackUniques;
	bool bStack;
	int iNum;
	int iTime;
	int iLoop;
	int iI;

	if (eOldOwner == NO_PLAYER || eOldOwner == getID() || GET_PLAYER(eOldOwner).isBarbarian())
	{
		return;
	}

	if (m_paiLearnedUnit == NULL || m_paiLearnedBuilding == NULL)
	{
		return;
	}

	bUnits = isConquestLearnUniqueUnits();
	bBuildings = isConquestLearnUniqueBuildings();
	bStackUniques = isStackUniques();
	eOldCiv = GET_PLAYER(eOldOwner).getCivilizationType();

	if ((!bUnits && !bBuildings) || eOldCiv == NO_CIVILIZATION)
	{
		return;
	}

	if (bUnits)
	{
		for (iI = 0; iI < GC.getNumUnitClassInfos(); iI++)
		{
			eNewUnit = (UnitTypes)GC.getCivilizationInfo(eOldCiv).getCivilizationUnits(iI);

			if (eNewUnit == NO_UNIT || eNewUnit == GC.getUnitClassInfo((UnitClassTypes)iI).getDefaultUnitIndex() || eNewUnit == m_paiLearnedUnit[iI])
			{
				continue;
			}

			// bStackUniques: beside the unique of its own or the one learned before
			bStack = (bStackUniques && getCivilizationUnit(iI) != NO_UNIT && getCivilizationUnit(iI) != GC.getUnitClassInfo((UnitClassTypes)iI).getDefaultUnitIndex());

			if (bStack)
			{
				if (isCivilizationUnit(eNewUnit))
				{
					continue;
				}
			}
			else if (getNativeCivilizationUnit(iI) != GC.getUnitClassInfo((UnitClassTypes)iI).getDefaultUnitIndex())
			{
				continue;	// a unique of its own (or a class the player cannot train)
			}

			eOldUnit = (UnitTypes)getCivilizationUnit(iI);

			if (bStack)
			{
				m_aiStackedUnits.push_back(eNewUnit);
			}
			else
			{
				m_paiLearnedUnit[iI] = eNewUnit;
			}

			if (!bStack && eOldUnit != NO_UNIT && eOldUnit != eNewUnit)
			{
				for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
				{
					for (pOrderNode = pLoopCity->headOrderQueueNode(); pOrderNode != NULL; pOrderNode = pLoopCity->nextOrderQueueNode(pOrderNode))
					{
						if (pOrderNode->m_data.eOrderType == ORDER_TRAIN && pOrderNode->m_data.iData1 == eOldUnit)
						{
							pOrderNode->m_data.iData1 = eNewUnit;
						}
					}

					if (pLoopCity->getUnitProduction(eOldUnit) > 0)
					{
						pLoopCity->changeUnitProduction(eNewUnit, pLoopCity->getUnitProduction(eOldUnit));
						pLoopCity->setUnitProductionTime(eNewUnit, pLoopCity->getUnitProductionTime(eOldUnit));
						pLoopCity->setUnitProduction(eOldUnit, 0);
						pLoopCity->setUnitProductionTime(eOldUnit, 0);
					}
				}
			}

			if (!szList.empty())
			{
				szList += L", ";
			}
			szList += GC.getUnitInfo(eNewUnit).getDescription();
		}
	}

	if (bBuildings)
	{
		for (iI = 0; iI < GC.getNumBuildingClassInfos(); iI++)
		{
			eNewBuilding = (BuildingTypes)GC.getCivilizationInfo(eOldCiv).getCivilizationBuildings(iI);

			if (eNewBuilding == NO_BUILDING || eNewBuilding == GC.getBuildingClassInfo((BuildingClassTypes)iI).getDefaultBuildingIndex() || eNewBuilding == m_paiLearnedBuilding[iI])
			{
				continue;
			}

			// bStackUniques: beside the unique of its own or the one learned before, but not the wonders
			bStack = (bStackUniques && !isLimitedWonderClass((BuildingClassTypes)iI) && getCivilizationBuilding(iI) != NO_BUILDING &&
				getCivilizationBuilding(iI) != GC.getBuildingClassInfo((BuildingClassTypes)iI).getDefaultBuildingIndex());

			if (bStack)
			{
				if (isCivilizationBuilding(eNewBuilding))
				{
					continue;
				}
			}
			else if (getNativeCivilizationBuilding(iI) != GC.getBuildingClassInfo((BuildingClassTypes)iI).getDefaultBuildingIndex())
			{
				continue;	// a unique of its own (or a class the player cannot build)
			}

			eOldBuilding = (BuildingTypes)getCivilizationBuilding(iI);

			if (bStack)
			{
				m_aiStackedBuildings.push_back(eNewBuilding);
			}
			else
			{
				m_paiLearnedBuilding[iI] = eNewBuilding;
			}

			if (!bStack && eOldBuilding != NO_BUILDING && eOldBuilding != eNewBuilding)
			{
				for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
				{
					// rebuilt even where the learned one could not be built (bWater and so on)
					iNum = pLoopCity->getNumRealBuilding(eOldBuilding);
					if (iNum > 0)
					{
						eBuildingOwner = (PlayerTypes)pLoopCity->getBuildingOriginalOwner(eOldBuilding);
						iTime = pLoopCity->getBuildingOriginalTime(eOldBuilding);
						pLoopCity->setNumRealBuilding(eOldBuilding, 0);
						pLoopCity->setNumRealBuildingTimed(eNewBuilding, std::min(pLoopCity->getNumRealBuilding(eNewBuilding) + iNum, GC.getCITY_MAX_NUM_BUILDINGS()), false, eBuildingOwner, iTime);
						pLoopCity->AI_setAssignWorkDirty(true);
						pLoopCity->setInfoDirty(true);
					}

					for (pOrderNode = pLoopCity->headOrderQueueNode(); pOrderNode != NULL; pOrderNode = pLoopCity->nextOrderQueueNode(pOrderNode))
					{
						if (pOrderNode->m_data.eOrderType == ORDER_CONSTRUCT && pOrderNode->m_data.iData1 == eOldBuilding)
						{
							pOrderNode->m_data.iData1 = eNewBuilding;
						}
					}

					if (pLoopCity->getBuildingProduction(eOldBuilding) > 0)
					{
						pLoopCity->changeBuildingProduction(eNewBuilding, pLoopCity->getBuildingProduction(eOldBuilding));
						pLoopCity->setBuildingProductionTime(eNewBuilding, pLoopCity->getBuildingProductionTime(eOldBuilding));
						pLoopCity->setBuildingProduction(eOldBuilding, 0);
						pLoopCity->setBuildingProductionTime(eOldBuilding, 0);
					}
				}
			}

			if (!szList.empty())
			{
				szList += L", ";
			}
			szList += GC.getBuildingInfo(eNewBuilding).getDescription();
		}
	}

	if (!szList.empty())
	{
		szBuffer = gDLL->getText("TXT_KEY_MISC_LEARNED_CONQUEST_UNIQUES", GC.getCivilizationInfo(eOldCiv).getShortDescriptionKey(), szList.GetCString());
		gDLL->getInterfaceIFace()->addMessage(getID(), true, GC.getEVENT_MESSAGE_TIME(), szBuffer, NULL, MESSAGE_TYPE_MAJOR_EVENT, NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_HIGHLIGHT_TEXT"));

		if (getID() == GC.getGameINLINE().getActivePlayer())
		{
			gDLL->getInterfaceIFace()->setDirty(CityScreen_DIRTY_BIT, true);
			gDLL->getInterfaceIFace()->setDirty(SelectionButtons_DIRTY_BIT, true);
			gDLL->getInterfaceIFace()->setDirty(InfoPane_DIRTY_BIT, true);
		}
	}
}

// iStateReligionHealth of the traits (added by Trait Workshop): health of the cities with the state religion (CvCity::goodHealth)
int CvPlayer::getTraitStateReligionHealth() const
{
	return sumTraitValues(&CvTraitInfo::getStateReligionHealth);
}

// ImprovementSpecialistThresholds of the traits (added by Trait Workshop): the improvements change the free specialists of the cities
bool CvPlayer::isAnyImprovementSpecialistThreshold() const
{
	return hasTraitFlag(&CvTraitInfo::isAnyImprovementSpecialistThreshold);
}

// GreatPeopleClassRateModifiers of the traits (added by Trait Workshop): % of the great people points of the unit class
int CvPlayer::getGreatPeopleClassRateModifier(UnitClassTypes eUnitClass) const
{
	return sumTraitValues(&CvTraitInfo::getGreatPeopleClassRateModifier, eUnitClass);
}

bool CvPlayer::isAnyGreatPeopleClassRateModifier() const
{
	return hasTraitFlag(&CvTraitInfo::isAnyGreatPeopleClassRateModifier);
}

// iEnemyMoveCostInBorders of the traits (added by Trait Workshop): see CvPlot::movementCost
int CvPlayer::getEnemyMoveCostInBorders() const
{
	return sumTraitValues(&CvTraitInfo::getEnemyMoveCostInBorders);
}

bool CvPlayer::isCityConqueredBy(PlayerTypes ePlayer) const
{
	return (ePlayer >= 0 && ePlayer < MAX_PLAYERS) ? m_abCityConqueredBy[ePlayer] : false;
}

void CvPlayer::setCityConqueredBy(PlayerTypes ePlayer, bool bNewValue)
{
	if (ePlayer >= 0 && ePlayer < MAX_PLAYERS && ePlayer != getID())
	{
		m_abCityConqueredBy[ePlayer] = bNewValue;
	}
}

// SpecialBuildingProductionModifiers of the traits (added by Trait Workshop): see CvCity::getProductionModifier
int CvPlayer::getSpecialBuildingProductionModifier(SpecialBuildingTypes eSpecialBuilding) const
{
	if (eSpecialBuilding == NO_SPECIALBUILDING)
	{
		return 0;
	}

	return sumTraitValues(&CvTraitInfo::getSpecialBuildingProductionModifier, eSpecialBuilding);
}

// KnownTechCost/iModifier of the traits (added by Trait Workshop): see CvTeam::getResearchCost
int CvPlayer::getKnownTechCostModifier() const
{
	return sumTraitValues(&CvTraitInfo::getKnownTechCostModifier);
}

// KnownTechCost/iLimit of the traits with KnownTechCost/iModifier (added by Trait Workshop): the lowest one, -100 to 0. 0 means no limit
// (the cost goes down to the minimum of 1)
int CvPlayer::getKnownTechCostLimit() const
{
	int iLimit = 0;
	bool bNoLimit = false;
	int iI;

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		if (GC.getTraitInfo(aeTraits[iI]).getKnownTechCostModifier() != 0)
		{
			if (GC.getTraitInfo(aeTraits[iI]).getKnownTechCostLimit() == 0)
			{
				bNoLimit = true;
			}
			iLimit = std::min(iLimit, GC.getTraitInfo(aeTraits[iI]).getKnownTechCostLimit());
		}
	}

	return bNoLimit ? -100 : range(iLimit, -100, 0);
}

// KnownTechCost/iUnknownModifier of the traits (added by Trait Workshop): research cost % of a tech that no known civilization has.
// See CvTeam::getResearchCost
int CvPlayer::getKnownTechCostUnknownModifier() const
{
	return sumTraitValues(&CvTraitInfo::getKnownTechCostUnknownModifier);
}

// IgnoreTechPrereqs/iEras of the traits (added by Trait Workshop): how many eras after its current era the player can research techs
// without their prereqs
int CvPlayer::getIgnoreTechPrereqEras() const
{
	return sumTraitValues(&CvTraitInfo::getIgnoreTechPrereqEras);
}

// Whether the player can research eTech without its prereqs (IgnoreTechPrereqs of the traits, added by Trait Workshop): a tech of the
// list (Techs), or the era of the tech is at most getIgnoreTechPrereqEras() after the current era. bTrade: only the list counts for a
// tech the player gets in a trade. Used by canResearch, findPathLength and pushResearch; the goody huts still need the prereqs
bool CvPlayer::canIgnoreTechPrereqs(TechTypes eTech, bool bTrade) const
{
	if (eTech == NO_TECH)
	{
		return false;
	}

	if (hasTraitFlag(&CvTraitInfo::isIgnoreTechPrereq, (int)eTech))
	{
		return true;
	}

	int iEras = (bTrade ? 0 : getIgnoreTechPrereqEras());

	return (iEras > 0 && GC.getTechInfo(eTech).getEra() <= (int)getCurrentEra() + iEras);
}

// RivalTechCosts of the traits (added by Trait Workshop): research cost % of eTech for the other teams while this player does not have
// it, 0 if none. The highest one of the traits. See CvTeam::getRivalTechCostModifier
int CvPlayer::getRivalTechCostModifier(TechTypes eTech) const
{
	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	int iBest = 0;
	int iModifier;
	int iI;

	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		iModifier = GC.getTraitInfo(aeTraits[iI]).getRivalTechCostModifier(eTech);
		if (iModifier != 0 && (iBest == 0 || iModifier > iBest))
		{
			iBest = iModifier;
		}
	}

	return iBest;
}

// bConquestHeal of the traits (added by Trait Workshop): see CvUnit::setXY
bool CvPlayer::isConquestHeal() const
{
	return hasTraitFlag(&CvTraitInfo::isConquestHeal);
}

// bStackCityDefense of the traits (added by Trait Workshop): see CvCity::getTotalDefense
bool CvPlayer::isStackCityDefense() const
{
	return hasTraitFlag(&CvTraitInfo::isStackCityDefense);
}

// bRevealWonderProduction of the traits (added by Trait Workshop): see CvGameTextMgr::getRevealedPlansString
bool CvPlayer::isRevealWonderProduction() const
{
	return hasTraitFlag(&CvTraitInfo::isRevealWonderProduction);
}

// bRevealWarPlans of the traits (added by Trait Workshop): see CvGameTextMgr::getRevealedPlansString
bool CvPlayer::isRevealWarPlans() const
{
	return hasTraitFlag(&CvTraitInfo::isRevealWarPlans);
}

// bRevealHiddenAttitude of the traits (added by Trait Workshop): see CvGameTextMgr::getAttitudeString
bool CvPlayer::isRevealHiddenAttitude() const
{
	return hasTraitFlag(&CvTraitInfo::isRevealHiddenAttitude);
}

// bLongCountCalendar of the traits (added by Trait Workshop): see CvGameTextMgr::setInterfaceTime
bool CvPlayer::isLongCountCalendar() const
{
	return hasTraitFlag(&CvTraitInfo::isLongCountCalendar);
}

// bImprovementUpgradeUnworked of the traits (added by Trait Workshop): see CvPlot::doTurn
bool CvPlayer::isImprovementUpgradeUnworked() const
{
	return hasTraitFlag(&CvTraitInfo::isImprovementUpgradeUnworked);
}

// bUnsettleGreatPeople of the traits (added by Trait Workshop): see CvCity::unsettleGreatPerson
bool CvPlayer::isUnsettleGreatPeople() const
{
	return hasTraitFlag(&CvTraitInfo::isUnsettleGreatPeople);
}

// bClaimLastReligion of the traits (added by Trait Workshop): see CvTeam::getLastReligionClaim
bool CvPlayer::isClaimLastReligion() const
{
	return hasTraitFlag(&CvTraitInfo::isClaimLastReligion);
}

// bClaimLastReligion of the traits (added by Trait Workshop): the player can take the last religion now (alive, not a barbarian,
// with a city for the holy city)
bool CvPlayer::canClaimLastReligion() const
{
	return (isAlive() && !isBarbarian() && getNumCities() > 0 && isClaimLastReligion());
}

// bClaimLastReligion of the traits (added by Trait Workshop): the team of the player gets the tech of eSlotReligion (the slot
// CvTeam::setHasTech reserved for this player) and the player founds the religion, with the free units, then
// PyOnLastReligionClaimed. With the option to choose religions, the religion is the one the AI would choose, also for a
// human player (no popup)
void CvPlayer::claimLastReligion(ReligionTypes eSlotReligion)
{
	TechTypes eTech = (TechTypes)GC.getReligionInfo(eSlotReligion).getTechPrereq();
	ReligionTypes eReligion = eSlotReligion;
	CvCity* pHolyCity;

	// The slot is taken, so the tech does not found the religion for another player of the team
	if (eTech != NO_TECH && !GET_TEAM(getTeam()).isHasTech(eTech))
	{
		GET_TEAM(getTeam()).setHasTech(eTech, true, getID(), true, true);
	}

	if (GC.getGameINLINE().isOption(GAMEOPTION_PICK_RELIGION))
	{
		eReligion = AI_chooseReligion();
	}

	if (eReligion == NO_RELIGION || GC.getGameINLINE().isReligionFounded(eReligion))
	{
		return;
	}

	foundReligion(eReligion, eSlotReligion, true);

	pHolyCity = GC.getGameINLINE().getHolyCity(eReligion);
	if (pHolyCity != NULL && pHolyCity->getOwnerINLINE() == getID())
	{
		doTraitPythonHook(TRAIT_PYHOOK_LAST_RELIGION_CLAIMED, CvTraitHookArgs().addCity(pHolyCity).addInt(eReligion));
	}
}

// GreatPeopleHurry/iGoldPerPoint of the traits (added by Trait Workshop): gold per great people point of the purchase from the
// great people bar of a city. 0 or less: no purchase. See CvCity::hurryGreatPeople
int CvPlayer::getGreatPeopleHurryGold() const
{
	return sumTraitValues(&CvTraitInfo::getGreatPeopleHurryGold);
}

// GreatPeopleHurry/UnitClassType of the traits (added by Trait Workshop): the great person unit of the purchase, the unit of the
// civilization for the class of the first trait with a purchase and a class. NO_UNIT: by the shares of the city
UnitTypes CvPlayer::getGreatPeopleHurryUnit() const
{
	int iI;

	if (getCivilizationType() == NO_CIVILIZATION || getLeaderType() == NO_LEADER)
	{
		return NO_UNIT;
	}

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);
		if (kTrait.getGreatPeopleHurryGold() > 0 && kTrait.getGreatPeopleHurryUnitClass() != NO_UNITCLASS)
		{
			return (UnitTypes)GC.getCivilizationInfo(getCivilizationType()).getCivilizationUnits(kTrait.getGreatPeopleHurryUnitClass());
		}
	}

	return NO_UNIT;
}

// StackPromotions of the traits (added by Trait Workshop)
bool CvPlayer::isAnyStackPromotions() const
{
	int iI;

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		if (GC.getTraitInfo(aeTraits[iI]).getNumStackPromotionSets() > 0)
		{
			return true;
		}
	}

	return false;
}

static bool isInTypeList(const std::vector<int>& aiTypes, int iType)
{
	return (std::find(aiTypes.begin(), aiTypes.end(), iType) != aiTypes.end());
}

// The unit gets the promotions of the set: it has a unit combat, one of StackUnitCombats when they are given
static bool isStackPromotionSetTarget(const StackPromotionSet& kSet, const CvUnit* pUnit)
{
	if (pUnit->getUnitCombatType() == NO_UNITCOMBAT)
	{
		return false;
	}

	return (kSet.aiUnitCombats.empty() || isInTypeList(kSet.aiUnitCombats, pUnit->getUnitCombatType()));
}

// bStackHeldOnly (added by Trait Workshop): the unit is one of the classes of a set that takes the promotion from them
static bool isStackPromotionSource(const std::vector<const StackPromotionSet*>& apSets, const CvUnit* pUnit, int iPromotion)
{
	int iI;

	for (iI = 0; iI < (int)apSets.size(); iI++)
	{
		if (apSets[iI]->bStackHeldOnly && isInTypeList(apSets[iI]->aiPromotions, iPromotion)
			&& isInTypeList(apSets[iI]->aiUnitClasses, pUnit->getUnitClassType()))
		{
			return true;
		}
	}

	return false;
}

// StackPromotions of the traits (added by Trait Workshop): while a group moves unit by unit (CvSelectionGroup::groupMove), the
// promotions are not updated, and the plots are updated after all the units have moved. Otherwise the units still on the old
// plot lose the promotions when the great general (or another unit of a set) moves first, and a unit whose moves come from
// the promotions cannot move any more and is split from the group
void CvPlayer::setStackPromotionsDeferred(bool bNewValue)
{
	m_bStackPromotionsDeferred = bNewValue;
}

// StackPromotions of the traits (added by Trait Workshop): our units on the plot have the promotions of a set while another unit
// of ours of one of its classes is on the plot (StackUnitClasses), when they are its targets (StackUnitCombats), and lose
// them otherwise. Called when a unit enters or leaves the plot (CvUnit::setXY) and when a trait with StackPromotions is
// gained or lost. With bStackUnitsToo, the units of its classes have the promotions too while one of its targets (another unit)
// is on the plot. The promotions should be used only for this (state promotions without UnitCombats), because they are
// removed without checking how the unit got them
void CvPlayer::updateStackPromotions(CvPlot* pPlot)
{
	std::vector<const StackPromotionSet*> apSets;
	std::vector<int> aiPromotions;
	std::vector<CvUnit*> apUnits;
	CLLNode<IDInfo>* pUnitNode;
	CvUnit* pLoopUnit;
	bool bHas;
	int iI;
	int iJ;
	int iK;
	int iP;
	int iS;

	if (pPlot == NULL || m_bStackPromotionsDeferred || !isAnyStackPromotions())
	{
		return;
	}

	for (iI = 0; iI < GC.getNumTraitInfos(); iI++)
	{
		if (hasTrait((TraitTypes)iI))
		{
			for (iJ = 0; iJ < GC.getTraitInfo((TraitTypes)iI).getNumStackPromotionSets(); iJ++)
			{
				const StackPromotionSet& kSet = GC.getTraitInfo((TraitTypes)iI).getStackPromotionSet(iJ);
				apSets.push_back(&kSet);
				for (iK = 0; iK < (int)kSet.aiPromotions.size(); iK++)
				{
					if (!isInTypeList(aiPromotions, kSet.aiPromotions[iK]))
					{
						aiPromotions.push_back(kSet.aiPromotions[iK]);
					}
				}
			}
		}
	}

	pUnitNode = pPlot->headUnitNode();
	while (pUnitNode != NULL)
	{
		pLoopUnit = ::getUnit(pUnitNode->m_data);
		pUnitNode = pPlot->nextUnitNode(pUnitNode);
		if (pLoopUnit != NULL && pLoopUnit->getOwnerINLINE() == getID() && !pLoopUnit->isDelayedDeath())
		{
			apUnits.push_back(pLoopUnit);
		}
	}

	for (iK = 0; iK < (int)apUnits.size(); iK++)
	{
		pLoopUnit = apUnits[iK];

		for (iP = 0; iP < (int)aiPromotions.size(); iP++)
		{
			// bStackHeldOnly (added by Trait Workshop): the unit that the promotion is taken from keeps it
			if (isStackPromotionSource(apSets, pLoopUnit, aiPromotions[iP]))
			{
				continue;
			}

			// the promotion may be in several sets: it is kept when any of them applies
			bHas = false;
			for (iS = 0; iS < (int)apSets.size() && !bHas; iS++)
			{
				if (!isInTypeList(apSets[iS]->aiPromotions, aiPromotions[iP]))
				{
					continue;
				}

				if (isStackPromotionSetTarget(*apSets[iS], pLoopUnit))
				{
					for (iI = 0; iI < (int)apUnits.size(); iI++)
					{
						if (iI != iK && isInTypeList(apSets[iS]->aiUnitClasses, apUnits[iI]->getUnitClassType())
							&& (!apSets[iS]->bStackHeldOnly || apUnits[iI]->isHasPromotion((PromotionTypes)aiPromotions[iP])))
						{
							bHas = true;
							break;
						}
					}
				}

				// bStackUnitsToo (added by Trait Workshop): a unit of the classes, while a target is with it
				if (!bHas && apSets[iS]->bStackUnitsToo && isInTypeList(apSets[iS]->aiUnitClasses, pLoopUnit->getUnitClassType()))
				{
					for (iI = 0; iI < (int)apUnits.size(); iI++)
					{
						if (iI != iK && isStackPromotionSetTarget(*apSets[iS], apUnits[iI]))
						{
							bHas = true;
							break;
						}
					}
				}
			}

			// A trait gives it to this unit for good (added by Trait Workshop)
			if (!bHas && pLoopUnit->isHasPromotion((PromotionTypes)aiPromotions[iP]) && isTraitPromotion(pLoopUnit, (PromotionTypes)aiPromotions[iP]))
			{
				continue;
			}

			if (pLoopUnit->isHasPromotion((PromotionTypes)aiPromotions[iP]) != bHas)
			{
				pLoopUnit->setHasPromotion((PromotionTypes)aiPromotions[iP], bHas, false);	// no OnPromoted: they come and go
			}
		}
	}
}

// After a trait with StackPromotions is gained or lost (added by Trait Workshop). Removes the promotions of the lost trait too
void CvPlayer::updateAllStackPromotions(TraitTypes eTrait, int iChange)
{
	CvTraitInfo& kTrait = GC.getTraitInfo(eTrait);
	CvUnit* pLoopUnit;
	PromotionTypes ePromotion;
	int iLoop;
	int iJ;
	int iK;

	if (iChange < 0)
	{
		for (pLoopUnit = firstUnit(&iLoop); pLoopUnit != NULL; pLoopUnit = nextUnit(&iLoop))
		{
			for (iJ = 0; iJ < kTrait.getNumStackPromotionSets(); iJ++)
			{
				for (iK = 0; iK < kTrait.getStackPromotionSetNumPromotions(iJ); iK++)
				{
					ePromotion = (PromotionTypes)kTrait.getStackPromotionSetPromotion(iJ, iK);
					if (pLoopUnit->isHasPromotion(ePromotion))
					{
						pLoopUnit->setHasPromotion(ePromotion, false);
					}
				}
			}
		}
	}

	for (pLoopUnit = firstUnit(&iLoop); pLoopUnit != NULL; pLoopUnit = nextUnit(&iLoop))
	{
		updateStackPromotions(pLoopUnit->plot());
	}
}

// iDomesticGreatGeneralRateModifier of the specialists (added by Trait Workshop): great general points of the combat on a plot in
// the radius of our cities, from the specialists of those cities (a Great Wall for one city)
int CvPlayer::getCityRadiusGreatGeneralRateModifier(const CvPlot* pPlot) const
{
	CvCity* pLoopCity;
	int iModifier = 0;
	int iCityModifier;
	int iIndex;
	int iLoop;
	int iI;

	if (pPlot == NULL)
	{
		return 0;
	}

	for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
	{
		iCityModifier = 0;
		for (iI = 0; iI < GC.getNumSpecialistInfos(); iI++)
		{
			if (GC.getSpecialistInfo((SpecialistTypes)iI).getDomesticGreatGeneralRateModifier() != 0)
			{
				iCityModifier += (pLoopCity->getSpecialistCount((SpecialistTypes)iI) + pLoopCity->getFreeSpecialistCount((SpecialistTypes)iI)) * GC.getSpecialistInfo((SpecialistTypes)iI).getDomesticGreatGeneralRateModifier();
			}
		}

		if (iCityModifier != 0)
		{
			iIndex = pLoopCity->getCityPlotIndex(pPlot);
			if (iIndex >= 0 && iIndex < pLoopCity->getNumCityPlots())
			{
				iModifier += iCityModifier;
			}
		}
	}

	return iModifier;
}

// bUnsettleGreatPeople (all of them) or UnsettleSpecialists of the traits (added by Trait Workshop): the great people settled as
// this specialist can become units again. See CvCity::canUnsettleGreatPerson
bool CvPlayer::canUnsettleSpecialist(SpecialistTypes eSpecialist) const
{
	return (isUnsettleGreatPeople() || hasTraitFlag(&CvTraitInfo::isUnsettleSpecialist, (int)eSpecialist));
}

// bIgnoreEvents of the traits (added by Trait Workshop): see CvDLLButtonPopup::launchEventPopup and ignoreEvent
bool CvPlayer::isIgnoreEvents() const
{
	return hasTraitFlag(&CvTraitInfo::isIgnoreEvents);
}

// Events/bAvoidBad of the traits (added by Trait Workshop): see doEvents
bool CvPlayer::isAvoidBadEvents() const
{
	return hasTraitFlag(&CvTraitInfo::isAvoidBadEvents);
}

// Events/bAvoidBad of the traits (added by Trait Workshop): the triggered event is bad for the player as the AI values it (even its
// best choice has a negative value, as for the AI with bIgnoreEvents). Never for a trigger with bNoIgnore. The value uses
// the synchronized random numbers, so call it on every computer
bool CvPlayer::isBadEventTriggered(const EventTriggeredData& kTriggeredData) const
{
	if (kTriggeredData.m_eTrigger == NO_EVENTTRIGGER || GC.getEventTriggerInfo(kTriggeredData.m_eTrigger).isNoIgnore())
	{
		return false;
	}

	int iBestValue = 0;
	EventTypes eEvent = GET_PLAYER(getID()).AI_chooseEventAndValue(kTriggeredData.getID(), iBestValue);
	return (NO_EVENT != eEvent && iBestValue < 0);
}

// bNoIgnore of the triggers (added by Trait Workshop): the triggered data is of a part of a chain of events. Its choices (and the
// links that they give with EventTimes, recorded with the same data) stay recorded (checkExpireEvent)
bool CvPlayer::isChainEventTriggered(const EventTriggeredData& kTriggeredData) const
{
	return (kTriggeredData.m_eTrigger != NO_EVENTTRIGGER && GC.getEventTriggerInfo(kTriggeredData.m_eTrigger).isNoIgnore());
}

// iEventChanceChange of the traits (added by Trait Workshop): see doEvents
int CvPlayer::getEventChanceChange() const
{
	return sumTraitValues(&CvTraitInfo::getEventChanceChange);
}

// bNoFirstEventDelay of the traits (added by Trait Workshop): see doEvents
bool CvPlayer::isNoFirstEventDelay() const
{
	return hasTraitFlag(&CvTraitInfo::isNoFirstEventDelay);
}

// Events/iChancePercent of the traits (added by Trait Workshop): see doEvents
int CvPlayer::getEventChancePercent() const
{
	return sumTraitValues(&CvTraitInfo::getEventChancePercent);
}

// Events/IgnoreButton of the traits (added by Trait Workshop): the text of the choice of bIgnoreEvents in the popups of the random
// events. The first trait of the player (in the XML order) that has one, else TXT_KEY_POPUP_IGNORE_EVENT
CvWString CvPlayer::getIgnoreEventButtonText() const
{
	int iI;

	if (getLeaderType() != NO_LEADER)
	{
		for (iI = 0; iI < GC.getNumTraitInfos(); iI++)
		{
			const TCHAR* szButton = GC.getTraitInfo((TraitTypes)iI).getIgnoreEventButton();
			if (NULL != szButton && szButton[0] != '\0' && hasTrait((TraitTypes)iI))
			{
				return gDLL->getText(szButton);
			}
		}
	}

	return gDLL->getText("TXT_KEY_POPUP_IGNORE_EVENT");
}

// Deals of the traits (added by Trait Workshop): the terms of the deals between the AI and the player. See CvPlayerAI::AI_cityTrade,
// AI_cityTradeVal, AI_maxGoldTrade, AI_maxGoldPerTurnTrade and AI_goldTradeValuePercent
bool CvPlayer::isBuyCities() const
{
	return hasTraitFlag(&CvTraitInfo::isBuyCities);
}

int CvPlayer::getDealCityValueModifier() const
{
	return sumTraitValues(&CvTraitInfo::getDealCityValueModifier);
}

int CvPlayer::getDealGoldLimitModifier() const
{
	return sumTraitValues(&CvTraitInfo::getDealGoldLimitModifier);
}

int CvPlayer::getDealGoldValueModifier() const
{
	return sumTraitValues(&CvTraitInfo::getDealGoldValueModifier);
}

// Deals/bReexport of the traits (added by Trait Workshop): getNumTradeableBonuses
bool CvPlayer::isReexport() const
{
	return hasTraitFlag(&CvTraitInfo::isReexport);
}

// Research for the current tech, or the overflow when there is none (added by Trait Workshop)
void CvPlayer::receiveResearch(int iResearch)
{
	TechTypes eCurrentTech = getCurrentResearch();
	int iModifier;

	if (eCurrentTech != NO_TECH)
	{
		GET_TEAM(getTeam()).changeResearchProgress(eCurrentTech, iResearch, getID());
	}
	else
	{
		// The overflow gets the research modifier when it is used (doResearch), so it is stored without it
		iModifier = std::max(1, calculateResearchModifier(NO_TECH));
		changeOverflowResearch((iResearch * 100) / iModifier);
	}
}

// bIgnoreEvents of the traits (added by Trait Workshop): the player chose to ignore the triggered event. No choice is applied.
// The trigger counts as fired, as when a choice is applied (a trigger that is not recurring does not come again, a global
// or team trigger is fired for the others too), without the world news. Called on every computer (ModNetMessage), and for the
// AI by CvPlayer::trigger
void CvPlayer::ignoreEvent(int iEventTriggeredId)
{
	std::vector<CvString> aszMessages;
	int iI;
	int iJ;

	EventTriggeredData* pTriggeredData = getEventTriggered(iEventTriggeredId);
	if (NULL == pTriggeredData || pTriggeredData->m_eTrigger == NO_EVENTTRIGGER || !isIgnoreEvents())
	{
		return;
	}

	// bNoIgnore of the trigger: it cannot be ignored
	if (GC.getEventTriggerInfo(pTriggeredData->m_eTrigger).isNoIgnore())
	{
		return;
	}

	setTriggerFired(*pTriggeredData, true, false);
	deleteEventTriggered(iEventTriggeredId);

	// Events/IgnoreMessages of the traits: one of the messages, at random, in a popup on the computer of the player. Only
	// for the display, so the asynchronous random numbers
	if (getID() == GC.getGameINLINE().getActivePlayer())
	{
		for (iI = 0; iI < GC.getNumTraitInfos(); iI++)
		{
			const CvTraitInfo& kTrait = GC.getTraitInfo((TraitTypes)iI);
			if (kTrait.getNumIgnoreEventMessages() > 0 && hasTrait((TraitTypes)iI))
			{
				for (iJ = 0; iJ < kTrait.getNumIgnoreEventMessages(); iJ++)
				{
					aszMessages.push_back(kTrait.getIgnoreEventMessage(iJ));
				}
			}
		}

		if (!aszMessages.empty())
		{
			CvPopupInfo* pInfo = new CvPopupInfo(BUTTONPOPUP_TEXT);
			if (NULL != pInfo)
			{
				pInfo->setText(gDLL->getText(aszMessages[GC.getASyncRand().get((int)aszMessages.size(), "Ignored event message ASYNC")]));
				gDLL->getInterfaceIFace()->addPopup(pInfo, getID());
			}
		}
	}
}

// bNoCultureFlip of the traits (added by Trait Workshop): the cities of the player do not flip by culture. Also true with
// bNoRevoltAndNoCultureFlip. See CvPlot::doCulture
bool CvPlayer::isNoCultureFlip() const
{
	return hasTraitFlag(&CvTraitInfo::isNoCultureFlip) || isNoRevoltAndNoCultureFlip();
}

// bNoRevoltAndNoCultureFlip of the traits (added by Trait Workshop): see CvCity::getRevoltTestProbability
bool CvPlayer::isNoRevoltAndNoCultureFlip() const
{
	return hasTraitFlag(&CvTraitInfo::isNoRevoltAndNoCultureFlip);
}

// bInstantCultureFlip of the traits (added by Trait Workshop): see CvPlot::doCulture
bool CvPlayer::isInstantCultureFlip() const
{
	return hasTraitFlag(&CvTraitInfo::isInstantCultureFlip);
}

// iCultureRevoltChance of the traits (added by Trait Workshop): see CvCity::getRevoltTestProbability
int CvPlayer::getCultureRevoltChance() const
{
	return sumTraitValues(&CvTraitInfo::getCultureRevoltChance);
}

// iCultureRangeChange of the traits (added by Trait Workshop)
int CvPlayer::getCultureRangeChange() const
{
	return sumTraitValues(&CvTraitInfo::getCultureRangeChange);
}

// The anger of the traits, in 1/10 % of the population (added by Trait Workshop)
int CvPlayer::getPeaceAngerPercentAnger() const
{
	return m_iPeaceAngerTimes100 / 100;
}

// PeaceAnger/iPerTurn / PeaceAnger/iDecayPerTurn / PeaceAnger/iMax of the traits (added by Trait Workshop): the anger grows in the
// turns without a war against a full civilization and falls during such a war. The rates follow the game speed like the
// other things counted in turns, so the anger is kept x100 to keep small rates from rounding to 0 at slow speeds
void CvPlayer::doPeaceAnger()
{
	int iOldAnger = getPeaceAngerPercentAnger();
	int iPerTurn = sumTraitValues(&CvTraitInfo::getPeaceAngerPerTurn);
	int iDecay = sumTraitValues(&CvTraitInfo::getPeaceAngerDecayPerTurn);
	int iMax = sumTraitValues(&CvTraitInfo::getPeaceAngerMax);
	int iGrowthPercent;

	iGrowthPercent = std::max(1, GC.getGameSpeedInfo(GC.getGameINLINE().getGameSpeedType()).getGrowthPercent());

	if (GET_TEAM(getTeam()).getAtWarCount(true) > 0)
	{
		m_iPeaceAngerTimes100 -= (iDecay * 10000) / iGrowthPercent;
	}
	else
	{
		m_iPeaceAngerTimes100 += (iPerTurn * 10000) / iGrowthPercent;
	}

	// Also drops the anger of a trait the player has lost
	m_iPeaceAngerTimes100 = range(m_iPeaceAngerTimes100, 0, iMax * 100);

	if (getPeaceAngerPercentAnger() != iOldAnger)
	{
		AI_makeAssignWorkDirty();
	}
}

int CvPlayer::getMaxCities() const
{
	int iMaxCities = -1;
	int iLimit;
	int iI;

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		iLimit = GC.getTraitInfo(aeTraits[iI]).getMaxCitiesLimit(GC.getMapINLINE().getWorldSize());

		if (iLimit >= 0 && (iMaxCities < 0 || iLimit < iMaxCities))
		{
			iMaxCities = iLimit;
		}
	}

	return iMaxCities;
}

// The player cannot found more cities (nor train settlers, nor get them from goody huts). Conquered, traded and
// flipped cities can go over the limit.
bool CvPlayer::isMaxCitiesReached() const
{
	int iMaxCities = getMaxCities();

	return (iMaxCities >= 0 && getNumCities() >= iMaxCities);
}

// TerritoryRoutes of the traits (added by Trait Workshop): the best route (iValue) for pPlot, NO_ROUTE if none. A peak counts as
// TERRAIN_PEAK (not its terrain), hills as their terrain and TERRAIN_HILL
RouteTypes CvPlayer::getTerritoryRouteType(const CvPlot* pPlot) const
{
	RouteTypes eBestRoute = NO_ROUTE;
	RouteTypes eRoute;
	TerrainTypes aeTerrains[2];
	int iNumTerrains;
	int iI;
	int iJ;

	if (pPlot == NULL || pPlot->isWater())
	{
		return NO_ROUTE;
	}

	iNumTerrains = 0;
	if (pPlot->isPeak())
	{
		aeTerrains[iNumTerrains++] = getPeakTerrain();
	}
	else
	{
		aeTerrains[iNumTerrains++] = pPlot->getTerrainType();
		if (pPlot->isHills())
		{
			aeTerrains[iNumTerrains++] = getHillTerrain();
		}
	}

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		for (iJ = 0; iJ < iNumTerrains; iJ++)
		{
			eRoute = (RouteTypes)GC.getTraitInfo(aeTraits[iI]).getTerritoryRouteType(aeTerrains[iJ]);
			if (eRoute != NO_ROUTE && (eBestRoute == NO_ROUTE || GC.getRouteInfo(eRoute).getValue() > GC.getRouteInfo(eBestRoute).getValue()))
			{
				eBestRoute = eRoute;
			}
		}
	}

	return eBestRoute;
}

RouteTypes CvPlayer::getFeatureRouteType(FeatureTypes eFeature) const
{
	RouteTypes eBestRoute = NO_ROUTE;
	RouteTypes eRoute;
	int iI;

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		eRoute = (RouteTypes)GC.getTraitInfo(aeTraits[iI]).getFeatureRouteType(eFeature);

		if (eRoute != NO_ROUTE && (eBestRoute == NO_ROUTE || GC.getRouteInfo(eRoute).getValue() > GC.getRouteInfo(eBestRoute).getValue()))
		{
			eBestRoute = eRoute;
		}
	}

	return eBestRoute;
}

int CvPlayer::getGoldenAgeGreatPeopleRateModifier() const
{
	return sumTraitValues(&CvTraitInfo::getGoldenAgeGreatPeopleRateModifier);
}

// BonusCountYields of the traits (added by Trait Workshop), 1/100 per copy: see CvCity::updateBonusCountYields
int CvPlayer::getBonusCountYield(BonusTypes eBonus, YieldTypes eYield) const
{
	return sumTraitValues(&CvTraitInfo::getBonusCountYield, eBonus, eYield);
}

// RelocateWaterRanges of the traits (added by Trait Workshop): the water plots a moving city can cross, with the best tech the
// team has
int CvPlayer::getRelocateWaterPlots() const
{
	int iMax = 0;
	int iI, iJ;

	if (getLeaderType() == NO_LEADER)
	{
		return 0;
	}

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		for (iJ = 0; iJ < GC.getNumTechInfos(); iJ++)
		{
			if (GET_TEAM(getTeam()).isHasTech((TechTypes)iJ))
			{
				iMax = std::max(iMax, GC.getTraitInfo(aeTraits[iI]).getRelocateWaterPlots(iJ));
			}
		}
	}

	return iMax;
}

int CvPlayer::getTraitBonusYieldChange(BonusTypes eBonus, YieldTypes eYield) const
{
	return sumTraitValues(&CvTraitInfo::getBonusYieldChange, eBonus, eYield);
}

int CvPlayer::getCapitalBuildingProductionModifier() const
{
	return sumTraitValues(&CvTraitInfo::getCapitalBuildingProductionModifier);
}

int CvPlayer::getPillageGoldModifier() const
{
	return sumTraitValues(&CvTraitInfo::getPillageGoldModifier);
}

int CvPlayer::getCityCaptureGoldModifier() const
{
	return sumTraitValues(&CvTraitInfo::getCityCaptureGoldModifier);
}

// Production cost % of all units, the sum of the traits (iUnitCostModifier; added by Trait Workshop)
int CvPlayer::getUnitCostModifier() const
{
	return sumTraitValues(&CvTraitInfo::getUnitCostModifier);
}

// Production cost % of all buildings, the sum of the traits (iBuildingCostModifier; added by Trait Workshop)
int CvPlayer::getBuildingCostModifier() const
{
	return sumTraitValues(&CvTraitInfo::getBuildingCostModifier);
}

// The production cost of the building in the XML for this player (added by Trait Workshop): the lowest of BuildingCosts of its traits,
// or the cost of the building itself (-1: it cannot be constructed). canConstruct and getProductionNeeded use it
int CvPlayer::getBuildingProductionCost(BuildingTypes eBuilding) const
{
	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	int iBestCost = 0;
	int iCost;
	int iI;

	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		iCost = GC.getTraitInfo(aeTraits[iI]).getBuildingProductionCost(eBuilding);
		if (iCost > 0 && (iBestCost == 0 || iCost < iBestCost))
		{
			iBestCost = iCost;
		}
	}

	return (iBestCost > 0) ? iBestCost : GC.getBuildingInfo(eBuilding).getProductionCost();
}

// The highest NewCityCultureLevel of the traits and of the buildings in any city of this player (not obsolete)
CultureLevelTypes CvPlayer::getNewCityCultureLevel() const
{
	int iLevel = NO_CULTURELEVEL;
	int iI;

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		iLevel = std::max(iLevel, GC.getTraitInfo(aeTraits[iI]).getNewCityCultureLevel());
	}

	for (iI = 0; iI < GC.getNumBuildingInfos(); iI++)
	{
		if (GC.getBuildingInfo((BuildingTypes)iI).getNewCityCultureLevel() > iLevel)
		{
			if (hasActiveBuilding((BuildingTypes)iI))
			{
				iLevel = GC.getBuildingInfo((BuildingTypes)iI).getNewCityCultureLevel();
			}
		}
	}

	return (CultureLevelTypes)iLevel;
}

bool CvPlayer::hasActiveBuilding(BuildingTypes eBuilding) const
{
	CvCity* pLoopCity;
	int iLoop;

	for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
	{
		if (pLoopCity->getNumActiveBuilding(eBuilding) > 0)
		{
			return true;
		}
	}

	return false;
}

int CvPlayer::countCitiesWithActiveBuilding(BuildingTypes eBuilding) const
{
	CvCity* pLoopCity;
	int iLoop;
	int iCount = 0;

	for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
	{
		if (pLoopCity->getNumActiveBuilding(eBuilding) > 0)
		{
			iCount++;
		}
	}

	return iCount;
}

// Extra population of the cities this player founds (CvPlayer::found)
int CvPlayer::getNewCityPopulation() const
{
	int iPopulation = sumTraitValues(&CvTraitInfo::getNewCityPopulation);
	int iI;

	for (iI = 0; iI < GC.getNumBuildingInfos(); iI++)
	{
		if (GC.getBuildingInfo((BuildingTypes)iI).getNewCityPopulation() != 0)
		{
			if (hasActiveBuilding((BuildingTypes)iI))
			{
				iPopulation += GC.getBuildingInfo((BuildingTypes)iI).getNewCityPopulation();
			}
		}
	}

	return iPopulation;
}

// The state religion spreads to the cities this player founds (CvPlayer::found)
bool CvPlayer::isNewCityStateReligion() const
{
	int iI;

	if (hasTraitFlag(&CvTraitInfo::isNewCityStateReligion))
	{
		return true;
	}

	for (iI = 0; iI < GC.getNumBuildingInfos(); iI++)
	{
		if (GC.getBuildingInfo((BuildingTypes)iI).isNewCityStateReligion())
		{
			if (hasActiveBuilding((BuildingTypes)iI))
			{
				return true;
			}
		}
	}

	return false;
}

// Revolt time % of the cities this player conquers (CvPlayer::acquireCity)
int CvPlayer::getOccupationTimeModifier() const
{
	int iModifier = sumTraitValues(&CvTraitInfo::getOccupationTimeModifier);
	int iI;

	for (iI = 0; iI < GC.getNumBuildingInfos(); iI++)
	{
		if (GC.getBuildingInfo((BuildingTypes)iI).getOccupationTimeModifier() != 0)
		{
			if (hasActiveBuilding((BuildingTypes)iI))
			{
				iModifier += GC.getBuildingInfo((BuildingTypes)iI).getOccupationTimeModifier();
			}
		}

		// iOccupationTimeModifierPerCity: each city with the building adds it
		if (GC.getBuildingInfo((BuildingTypes)iI).getOccupationTimeModifierPerCity() != 0)
		{
			iModifier += GC.getBuildingInfo((BuildingTypes)iI).getOccupationTimeModifierPerCity() * countCitiesWithActiveBuilding((BuildingTypes)iI);
		}
	}

	return iModifier;
}

// iConquestCulturePercent of the traits (added by Trait Workshop): the share of the culture of the others the player takes over in a
// conquered city, 0 to 100
int CvPlayer::getConquestCulturePercent() const
{
	return range(sumTraitValues(&CvTraitInfo::getConquestCulturePercent), 0, 100);
}

// iConquestBuildingSurviveModifier of the traits (added by Trait Workshop): % to the chance the buildings survive a conquest
int CvPlayer::getConquestBuildingSurviveModifier() const
{
	return sumTraitValues(&CvTraitInfo::getConquestBuildingSurviveModifier);
}

// bNoConquestPopulationLoss of the traits (added by Trait Workshop): a conquered city keeps its population
bool CvPlayer::isNoConquestPopulationLoss() const
{
	return hasTraitFlag(&CvTraitInfo::isNoConquestPopulationLoss);
}

// bNoAutoRaze of the traits (added by Trait Workshop): a conquered city that never grew beyond 1 is not razed automatically
bool CvPlayer::isNoAutoRaze() const
{
	return hasTraitFlag(&CvTraitInfo::isNoAutoRaze);
}

// iNewWorldCityPopulation of the traits (added by Trait Workshop): population of the cities the player founds in the New World
int CvPlayer::getNewWorldCityPopulation() const
{
	return sumTraitValues(&CvTraitInfo::getNewWorldCityPopulation);
}

// iOverseasCityPopulation of the traits (added by Trait Workshop): population of the cities the player founds overseas
int CvPlayer::getOverseasCityPopulation() const
{
	return sumTraitValues(&CvTraitInfo::getOverseasCityPopulation);
}

// iOverseasMaintenanceModifier of the traits (added by Trait Workshop): maintenance % of the overseas cities
int CvPlayer::getOverseasMaintenanceModifier() const
{
	return sumTraitValues(&CvTraitInfo::getOverseasMaintenanceModifier);
}

// iDistantTradeRouteModifier of the traits (added by Trait Workshop): trade route yield % with cities far from the capital
int CvPlayer::getDistantTradeRouteModifier() const
{
	return sumTraitValues(&CvTraitInfo::getDistantTradeRouteModifier);
}

// EnemyAttrition/iPercent of the traits (added by Trait Workshop): see doEnemyAttrition
int CvPlayer::getEnemyAttritionInBorders() const
{
	return sumTraitValues(&CvTraitInfo::getEnemyAttritionInBorders);
}

// iAnarchyGoldenAgePercent of the traits (added by Trait Workshop): see changeAnarchyTurns
int CvPlayer::getAnarchyGoldenAgePercent() const
{
	return sumTraitValues(&CvTraitInfo::getAnarchyGoldenAgePercent);
}

// iTechCostModifier of the traits (added by Trait Workshop): see CvTeam::getResearchCost
int CvPlayer::getTechCostModifier() const
{
	return sumTraitValues(&CvTraitInfo::getTechCostModifier);
}

// iAttitudeChange of the traits (added by Trait Workshop): see CvPlayerAI::AI_getAttitudeVal
int CvPlayer::getAttitudeChange() const
{
	return sumTraitValues(&CvTraitInfo::getAttitudeChange);
}

// iDenounceAttitudeChange of the traits (added by Trait Workshop): see CvPlayerAI::AI_getDenounceAttitude
int CvPlayer::getDenounceAttitudeChange() const
{
	return sumTraitValues(&CvTraitInfo::getDenounceAttitudeChange);
}

// Liberation of the traits (added by Trait Workshop): see doLiberationTraits
int CvPlayer::getLiberationGreatGenerals() const
{
	return sumTraitValues(&CvTraitInfo::getLiberationGreatGenerals);
}

int CvPlayer::getLiberationAttitudeChange() const
{
	return sumTraitValues(&CvTraitInfo::getLiberationAttitudeChange);
}

// Liberation of the traits (added by Trait Workshop): called by CvCity::liberate after this player gave eLiberatedPlayer a city
// it took by conquest. eLiberatedPlayer gets a lasting attitude toward this player (iAttitudeChange, added for each city),
// and iGreatGenerals great generals are born in the capital of this player, free (the great general threshold does not
// grow). The great general is the first unit with a leader promotion, as the unit of its class for this civilization
void CvPlayer::doLiberationTraits(PlayerTypes eLiberatedPlayer)
{
	CvCity* pCapital;
	UnitTypes eGeneral = NO_UNIT;
	int iGenerals;
	int iI;

	if (eLiberatedPlayer == NO_PLAYER || eLiberatedPlayer == getID())
	{
		return;
	}

	if (getLiberationAttitudeChange() != 0)
	{
		GET_PLAYER(eLiberatedPlayer).changeLiberationAttitude(getID(), getLiberationAttitudeChange());
	}

	iGenerals = getLiberationGreatGenerals();
	pCapital = getCapitalCity();
	if (iGenerals <= 0 || pCapital == NULL)
	{
		return;
	}

	for (iI = 0; iI < GC.getNumUnitInfos(); iI++)
	{
		if (GC.getUnitInfo((UnitTypes)iI).getLeaderPromotion() != NO_PROMOTION)
		{
			eGeneral = (UnitTypes)getCivilizationUnit(GC.getUnitInfo((UnitTypes)iI).getUnitClassType());
			if (eGeneral != NO_UNIT)
			{
				break;
			}
		}
	}

	if (eGeneral == NO_UNIT)
	{
		return;
	}

	for (iI = 0; iI < iGenerals; iI++)
	{
		pCapital->createGreatPeople(eGeneral, false, false);
	}
}

// Liberation/iAttitudeChange of the traits of ePlayer (added by Trait Workshop): the attitude of this player toward ePlayer for the
// cities ePlayer liberated to it. Saved, never decays (CvPlayerAI::AI_getAttitudeVal)
int CvPlayer::getLiberationAttitude(PlayerTypes ePlayer) const
{
	FAssert(ePlayer >= 0 && ePlayer < MAX_PLAYERS);
	return m_aiLiberationAttitude[ePlayer];
}

void CvPlayer::changeLiberationAttitude(PlayerTypes ePlayer, int iChange)
{
	FAssert(ePlayer >= 0 && ePlayer < MAX_PLAYERS);
	m_aiLiberationAttitude[ePlayer] += iChange;
}

// VoteSources of the traits (added by Trait Workshop)
bool CvPlayer::isAlwaysSecretaryGeneral(VoteSourceTypes eVoteSource) const
{
	return (getLeaderType() != NO_LEADER && hasTraitFlag(&CvTraitInfo::isAlwaysSecretaryGeneral, eVoteSource));
}

int CvPlayer::getVoteSourceExtraVotesPercent(VoteSourceTypes eVoteSource) const
{
	return (getLeaderType() != NO_LEADER) ? sumTraitValues(&CvTraitInfo::getVoteSourceExtraVotesPercent, eVoteSource) : 0;
}

int CvPlayer::getVoteSourceIntervalPercent(VoteSourceTypes eVoteSource) const
{
	return (getLeaderType() != NO_LEADER) ? sumTraitValues(&CvTraitInfo::getVoteSourceIntervalPercent, eVoteSource) : 0;
}

// NationalWonderMaxChanges of the traits (added by Trait Workshop): added to iMaxPlayerInstances of the national wonder class
// (isBuildingClassMaxedOut, the building help). Not for building classes without a player limit
int CvPlayer::getNationalWonderMaxChange(BuildingClassTypes eBuildingClass) const
{
	return sumTraitValues(&CvTraitInfo::getNationalWonderMaxChange, eBuildingClass);
}

int CvPlayer::getMaxPlayerBuildingClassInstances(BuildingClassTypes eBuildingClass) const
{
	int iMax = GC.getBuildingClassInfo(eBuildingClass).getMaxPlayerInstances();

	if (iMax == -1)
	{
		return -1;
	}

	return std::max(0, iMax + getNationalWonderMaxChange(eBuildingClass));
}

// iRouteMovementModifierInBorders of the traits (added by Trait Workshop): see CvPlot::movementCost
int CvPlayer::getRouteMovementModifierInBorders() const
{
	return sumTraitValues(&CvTraitInfo::getRouteMovementModifierInBorders);
}

// AttitudeCombatPercents of the promotions (added by Trait Workshop): counts the AI players (alive, met, not barbarian, not on the team of
// this player) by their attitude toward this player (AI_getAttitude, as the diplomacy screen shows it). Called at the start of
// the turn of this player and after a war is declared or peace is made (CvTeam::declareWar, CvTeam::makePeace). The counts are
// saved, so that the combat % does not change by saving and loading in the middle of a turn
void CvPlayer::updateAttitudeCombatCounts()
{
	AttitudeTypes eAttitude;
	int iI;

	for (iI = 0; iI < NUM_ATTITUDE_TYPES; iI++)
	{
		m_aiAttitudeCombatCount[iI] = 0;
	}

	if (!isAlive() || isBarbarian() || getLeaderType() == NO_LEADER)
	{
		return;
	}

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		CvPlayerAI& kLoopPlayer = GET_PLAYER((PlayerTypes)iI);
		if (!kLoopPlayer.isAlive() || kLoopPlayer.isHuman() || kLoopPlayer.isBarbarian() || kLoopPlayer.getLeaderType() == NO_LEADER)
		{
			continue;
		}

		if (kLoopPlayer.getTeam() == getTeam() || !GET_TEAM(getTeam()).isHasMet(kLoopPlayer.getTeam()))
		{
			continue;
		}

		eAttitude = kLoopPlayer.AI_getAttitude(getID());
		if (eAttitude >= 0 && eAttitude < NUM_ATTITUDE_TYPES)
		{
			m_aiAttitudeCombatCount[eAttitude]++;
		}
	}
}

int CvPlayer::getAttitudeCombatCount(AttitudeTypes eAttitude) const
{
	return (eAttitude >= 0 && eAttitude < NUM_ATTITUDE_TYPES) ? m_aiAttitudeCombatCount[eAttitude] : 0;
}

// iHappinessPerReligion and CommercePerReligion of the traits (added by Trait Workshop)
int CvPlayer::getHappinessPerReligion() const
{
	return sumTraitValues(&CvTraitInfo::getHappinessPerReligion);
}

int CvPlayer::getCommercePerReligion(CommerceTypes eCommerce) const
{
	return sumTraitValues(&CvTraitInfo::getCommercePerReligion, eCommerce);
}

// CommercePercentPerReligion, iExperiencePerReligion, iGreatPeopleRatePerReligion, bOtherReligionsToCapital and
// bNoForeignCultureAnger of the traits (added by Trait Workshop)
int CvPlayer::getCommercePercentPerReligion(CommerceTypes eCommerce) const
{
	return sumTraitValues(&CvTraitInfo::getCommercePercentPerReligion, eCommerce);
}

int CvPlayer::getExperiencePerReligion() const
{
	return sumTraitValues(&CvTraitInfo::getExperiencePerReligion);
}

int CvPlayer::getGreatPeopleRatePerReligion() const
{
	return sumTraitValues(&CvTraitInfo::getGreatPeopleRatePerReligion);
}

bool CvPlayer::isNoCorporationCompetition() const
{
	return hasTraitFlag(&CvTraitInfo::isNoCorporationCompetition);
}

bool CvPlayer::isOtherReligionsToCapital() const
{
	return hasTraitFlag(&CvTraitInfo::isOtherReligionsToCapital);
}

// Religion/bNoStateReligion of the traits: isStateReligion() is false whatever the civics are, so the religion that the player had
// before (getLastStateReligion) does not count while a trait has the tag
bool CvPlayer::isNoStateReligion() const
{
	return hasTraitFlag(&CvTraitInfo::isNoStateReligion);
}

bool CvPlayer::isNoForeignCultureAnger() const
{
	return hasTraitFlag(&CvTraitInfo::isNoForeignCultureAnger);
}

// iWonderGreatPeopleTurns and iWonderProductionCulturePercent of the traits (added by Trait Workshop)
int CvPlayer::getWonderGreatPeopleTurns() const
{
	return sumTraitValues(&CvTraitInfo::getWonderGreatPeopleTurns);
}

int CvPlayer::getWonderProductionCulturePercent() const
{
	return sumTraitValues(&CvTraitInfo::getWonderProductionCulturePercent);
}

// FeatureConversions of the traits (added by Trait Workshop): the chance (1/10000) that a plot of eFrom in our territory becomes
// eTo each turn, added up over the traits
int CvPlayer::getFeatureConversionChance(FeatureTypes eFrom, FeatureTypes eTo) const
{
	int iChance = 0;
	int iI, iJ;

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);
		if (kTrait.getNumFeatureConversions() == 0)
		{
			continue;
		}

		for (iJ = 0; iJ < kTrait.getNumFeatureConversions(); iJ++)
		{
			if (kTrait.getFeatureConversionFrom(iJ) == eFrom && kTrait.getFeatureConversionTo(iJ) == eTo)
			{
				iChance += kTrait.getFeatureConversionChance(iJ);
			}
		}
	}

	return iChance;
}

// WorldWonderCommerceChanges and GlobalWorldWonderCommerceChanges of the traits (added by Trait Workshop): CvCity::getTraitWorldWonderCommerce
int CvPlayer::getTraitWorldWonderCommerce(CommerceTypes eCommerce) const
{
	return sumTraitValues(&CvTraitInfo::getWorldWonderCommerceChange, eCommerce);
}

int CvPlayer::getTraitGlobalWorldWonderCommerce(CommerceTypes eCommerce) const
{
	return sumTraitValues(&CvTraitInfo::getGlobalWorldWonderCommerceChange, eCommerce);
}

// NearbyCityCommerce of the CityEffects of the traits (added by Trait Workshop): commerce of pCity for the other cities of the
// player within the range of each item whose CityCondition pCity meets (CvCity::getNearbyCityCommerce). Each item counts
// with its own range. Counted whenever the commerce is calculated, so nothing is saved; the cities are updated when one is
// added or removed (updateNearbyCityCommerce), and setCapitalCity updates the old and the new capital
int CvPlayer::getNearbyCityCommerce(const CvCity* pCity, CommerceTypes eCommerce) const
{
	int iCommerce = 0;
	int iI, iJ;

	if (pCity == NULL || !hasTraitFlag(&CvTraitInfo::isAnyNearbyCityCommerce))
	{
		return 0;
	}

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);

		if (!kTrait.isAnyNearbyCityCommerce())
		{
			continue;
		}

		for (iJ = 0; iJ < kTrait.getNumCityEffects(); iJ++)
		{
			const CityEffect& kEffect = kTrait.getCityEffect(iJ);
			int iChange = kEffect.getNearbyCityCommerce(eCommerce);

			if (iChange != 0 && pCity->isCityConditionMet(kEffect.kCondition))
			{
				iCommerce += iChange * countNearbyCities(pCity, kEffect.iNearbyCityRange);
			}
		}
	}

	return iCommerce;
}

// The other cities of the player within iRange tiles (plotDistance) of pCity, in any area
int CvPlayer::countNearbyCities(const CvCity* pCity, int iRange) const
{
	CvCity* pLoopCity;
	int iCount = 0;
	int iLoop;

	for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
	{
		if (pLoopCity != pCity && plotDistance(pCity->getX_INLINE(), pCity->getY_INLINE(), pLoopCity->getX_INLINE(), pLoopCity->getY_INLINE()) <= iRange)
		{
			iCount++;
		}
	}

	return iCount;
}

// Called by CvCity::init and CvCity::kill: the number of nearby cities may have changed for every city of the player
void CvPlayer::updateNearbyCityCommerce()
{
	CvCity* pLoopCity;
	int iLoop;

	if (!hasTraitFlag(&CvTraitInfo::isAnyNearbyCityCommerce))
	{
		return;
	}

	for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
	{
		pLoopCity->updateCommerce();
	}
}

// CityEffects of the traits (added by Trait Workshop): a CityCondition may have changed in every city (the capital, the state
// religion)
void CvPlayer::updateCityEffects()
{
	CvCity* pLoopCity;
	int iLoop;

	if (!hasTraitFlag(&CvTraitInfo::isAnyCityEffect))
	{
		return;
	}

	for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
	{
		pLoopCity->updateCityEffects(false);
	}

	// iTradeRoutes: all the cities at once, as the cities of a player share the foreign cities to trade with
	if (hasTraitFlag(&CvTraitInfo::isAnyCityTradeRoutes))
	{
		updateTradeRoutes();
	}
}

// The start bias of the player for a feature or a terrain (added by Trait Workshop): StartBiasFeatures / StartBiasTerrains of the
// civilization and of the traits of the player. The normalization of the starting plots keeps what the player likes
// (CvGame::normalizeRemovePeaks, normalizeRemoveBadFeatures, normalizeRemoveBadTerrain)
int CvPlayer::getStartBiasFeature(FeatureTypes eFeature) const
{
	if (eFeature == NO_FEATURE || getLeaderType() == NO_LEADER)
	{
		return 0;
	}

	int iBias = ((getCivilizationType() != NO_CIVILIZATION) ? GC.getCivilizationInfo(getCivilizationType()).getStartBiasFeature(eFeature) : 0);
	return iBias + sumTraitValues(&CvTraitInfo::getStartBiasFeature, eFeature);
}

int CvPlayer::getStartBiasTerrain(TerrainTypes eTerrain) const
{
	if (eTerrain == NO_TERRAIN || getLeaderType() == NO_LEADER)
	{
		return 0;
	}

	int iBias = ((getCivilizationType() != NO_CIVILIZATION) ? GC.getCivilizationInfo(getCivilizationType()).getStartBiasTerrain(eTerrain) : 0);
	return iBias + sumTraitValues(&CvTraitInfo::getStartBiasTerrain, eTerrain);
}

// The player plays the One-City Challenge (added by Trait Workshop): a human player in a game with the option, or any player with
// bOneCityChallenge of the traits. Replaces the checks of the option and isHuman everywhere
bool CvPlayer::isOneCityChallenge() const
{
	if (GC.getGameINLINE().isOption(GAMEOPTION_ONE_CITY_CHALLENGE) && isHuman())
	{
		return true;
	}

	return hasTraitFlag(&CvTraitInfo::isOneCityChallenge);
}

// iBonusStackLimit of the traits (added by Trait Workshop): the most copies of a bonus whose happiness and health count in a city.
// With several traits, the loosest wins (-1 over any number). 0: not set
int CvPlayer::getBonusStackLimit() const
{
	int iMax = 0;
	int iValue;
	int iI;

	if (getLeaderType() == NO_LEADER)
	{
		return 0;
	}

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		iValue = GC.getTraitInfo(aeTraits[iI]).getBonusStackLimit();
		if (iValue != 0)
		{
			if (iValue == -1)
			{
				return -1;
			}

			iMax = std::max(iMax, iValue);
		}
	}

	return iMax;
}

// The max number of national wonders in a city of the player, -1 for no limit (added by Trait Workshop; was in
// CvCity::isNationalWondersMaxed). MAX_NATIONAL_WONDERS_PER_CITY of GlobalDefines, or MAX_NATIONAL_WONDERS_PER_CITY_FOR_OCC for a
// player in the One-City Challenge (isOneCityChallenge). iMaxNationalWondersPerCity (ForOCC) of the traits replaces the define; with several
// traits, the loosest wins (-1 over any number). 0 in a trait: not set
int CvPlayer::getMaxNationalWondersPerCity() const
{
	bool bOCC = isOneCityChallenge();
	int iMax = 0;
	int iValue;
	int iI;

	if (getLeaderType() != NO_LEADER)
	{
		const std::vector<TraitTypes>& aeTraits = getHeldTraits();
		for (iI = 0; iI < (int)aeTraits.size(); iI++)
		{
			CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);
			iValue = (bOCC ? kTrait.getMaxNationalWondersPerCityForOCC() : kTrait.getMaxNationalWondersPerCity());

			if (iValue == -1)
			{
				return -1;
			}

			iMax = std::max(iMax, iValue);
		}
	}

	if (iMax > 0)
	{
		return iMax;
	}

	return (bOCC ? GC.getDefineINT("MAX_NATIONAL_WONDERS_PER_CITY_FOR_OCC") : GC.getDefineINT("MAX_NATIONAL_WONDERS_PER_CITY"));
}

// bHumanCanBeVassal of the traits (added by Trait Workshop): see canTradeItem
bool CvPlayer::isHumanCanBeVassal() const
{
	return hasTraitFlag(&CvTraitInfo::isHumanCanBeVassal);
}

// bUpgradeKeepMoves of the traits (added by Trait Workshop): see CvUnit::upgrade
bool CvPlayer::isUpgradeKeepMoves() const
{
	return hasTraitFlag(&CvTraitInfo::isUpgradeKeepMoves);
}

// bUpgradeWithoutMoves of the traits (added by Trait Workshop): see CvUnit::isReadyForUpgrade
bool CvPlayer::isUpgradeWithoutMoves() const
{
	return hasTraitFlag(&CvTraitInfo::isUpgradeWithoutMoves);
}

// iMaxExperienceAfterUpgrade of the traits (added by Trait Workshop): the experience a unit keeps when upgraded (CvUnit::upgrade),
// MAX_EXPERIENCE_AFTER_UPGRADE replaced by the traits. -1 (keeps all) wins, then the largest value; 0 = not set
int CvPlayer::getMaxExperienceAfterUpgrade() const
{
	int iMax = 0;
	int iValue;
	int iI;

	if (getLeaderType() != NO_LEADER)
	{
		const std::vector<TraitTypes>& aeTraits = getHeldTraits();
		for (iI = 0; iI < (int)aeTraits.size(); iI++)
		{
			iValue = GC.getTraitInfo(aeTraits[iI]).getMaxExperienceAfterUpgrade();

			if (iValue < 0)
			{
				return -1;
			}

			iMax = std::max(iMax, iValue);
		}
	}

	if (iMax > 0)
	{
		return iMax;
	}

	return GC.getDefineINT("MAX_EXPERIENCE_AFTER_UPGRADE");
}

// iExpOutsideBordersChange of the traits (added by Trait Workshop): see CvUnit::changeExperience
int CvPlayer::getExpOutsideBordersChange() const
{
	return sumTraitValues(&CvTraitInfo::getExpOutsideBordersChange);
}

// iWeLoveTheKingChance of the traits (added by Trait Workshop): see CvCity::doTurn
int CvPlayer::getWeLoveTheKingChance() const
{
	return range(sumTraitValues(&CvTraitInfo::getWeLoveTheKingChance), 0, 100);
}

// SpecialistSlotChanges of the traits (added by Trait Workshop): -1 if a trait makes the specialist unlimited, else the slots the
// traits add in every city (CvCity::getMaxSpecialistCount, isSpecialistValid)
int CvPlayer::getTraitSpecialistSlotChange(SpecialistTypes eSpecialist) const
{
	int iSlots = 0;
	int iValue;
	int iI;

	if (getLeaderType() != NO_LEADER)
	{
		const std::vector<TraitTypes>& aeTraits = getHeldTraits();
		for (iI = 0; iI < (int)aeTraits.size(); iI++)
		{
			iValue = GC.getTraitInfo(aeTraits[iI]).getSpecialistSlotChange(eSpecialist);

			if (iValue < 0)
			{
				return -1;
			}

			iSlots += iValue;
		}
	}

	return iSlots;
}

// ImprovedBonusYieldChanges of the traits (added by Trait Workshop): see CvPlot::calculateImprovementYieldChange
int CvPlayer::getTraitImprovedBonusYieldChange(BonusTypes eBonus, YieldTypes eYield) const
{
	return sumTraitValues(&CvTraitInfo::getImprovedBonusYieldChange, eBonus, eYield);
}

// RevealBonuses of the traits (added by Trait Workshop): see CvTeam::isTraitRevealedBonus
bool CvPlayer::isTraitRevealBonus(BonusTypes eBonus) const
{
	return hasTraitFlag(&CvTraitInfo::isRevealBonus, eBonus);
}

// LockedImprovements of the traits (added by Trait Workshop): see CvPlot::canBuild and CvUnit::canPillage
bool CvPlayer::isLockedImprovement(ImprovementTypes eImprovement) const
{
	return hasTraitFlag(&CvTraitInfo::isLockedImprovement, eImprovement);
}

// PyOnImprovementChanged of the traits (added by Trait Workshop): pPlot is a plot of this player, eOldImprovement and
// eNewImprovement may be NO_IMPROVEMENT
void CvPlayer::doImprovementChangedPythonHook(const CvPlot* pPlot, ImprovementTypes eOldImprovement, ImprovementTypes eNewImprovement)
{
	doTraitPythonHook(TRAIT_PYHOOK_IMPROVEMENT_CHANGED, CvTraitHookArgs().addPlot(pPlot).addInt(eOldImprovement).addInt(eNewImprovement));
}

// NoTechProcesses of the traits (added by Trait Workshop): the cities can maintain the process without its tech
bool CvPlayer::isNoTechProcess(ProcessTypes eProcess) const
{
	return hasTraitFlag(&CvTraitInfo::isNoTechProcess, eProcess);
}

// bNoConscriptExperiencePenalty of the traits (added by Trait Workshop): see CvCity::addProductionExperience
bool CvPlayer::isNoConscriptExperiencePenalty() const
{
	return hasTraitFlag(&CvTraitInfo::isNoConscriptExperiencePenalty);
}

// FreeTechs of the traits (added by Trait Workshop): the techs the traits give at the start of the game. CvGame::setInitialItems
// calls this after ConditionalFreeTraits, so the traits given at the start also count. Like the free techs of the
// civilizations (CvGame::initFreeState), the prerequisite techs are not needed
void CvPlayer::initTraitFreeTechs()
{
	int iI;

	for (iI = 0; iI < GC.getNumTechInfos(); iI++)
	{
		if (!GET_TEAM(getTeam()).isHasTech((TechTypes)iI) && hasTraitFlag(&CvTraitInfo::isFreeTech, iI))
		{
			GET_TEAM(getTeam()).setHasTech((TechTypes)iI, true, NO_PLAYER, false, false);
			if (GC.getTechInfo((TechTypes)iI).isMapVisible())
			{
				GC.getMapINLINE().setRevealedPlots(getTeam(), true, true);
			}
		}
	}
}

// YieldChanges of the traits (added by Trait Workshop): yield of every city (CvCity::getTraitYield)
int CvPlayer::getTraitYieldChange(YieldTypes eYield) const
{
	return sumTraitValues(&CvTraitInfo::getYieldChange, eYield);
}

// iHealthPerReligion and YieldPerReligion of the traits (added by Trait Workshop): for each religion in the city
int CvPlayer::getHealthPerReligion() const
{
	return sumTraitValues(&CvTraitInfo::getHealthPerReligion);
}

int CvPlayer::getYieldPerReligion(YieldTypes eYield) const
{
	return sumTraitValues(&CvTraitInfo::getYieldPerReligion, eYield);
}

int CvPlayer::getYieldPercentPerReligion(YieldTypes eYield) const
{
	return sumTraitValues(&CvTraitInfo::getYieldPercentPerReligion, eYield);
}

// WorldWonderYieldChanges and GlobalWorldWonderYieldChanges of the traits (added by Trait Workshop): CvCity::getTraitYield
int CvPlayer::getTraitWorldWonderYield(YieldTypes eYield) const
{
	return sumTraitValues(&CvTraitInfo::getWorldWonderYieldChange, eYield);
}

int CvPlayer::getTraitGlobalWorldWonderYield(YieldTypes eYield) const
{
	return sumTraitValues(&CvTraitInfo::getGlobalWorldWonderYieldChange, eYield);
}

// BonusHappinessChanges and BonusHealthChanges of the traits (added by Trait Workshop): CvCity::getTraitBonusHappiness
int CvPlayer::getTraitBonusHappiness(BonusTypes eBonus) const
{
	return sumTraitValues(&CvTraitInfo::getBonusHappinessChange, eBonus);
}

int CvPlayer::getTraitBonusHealth(BonusTypes eBonus) const
{
	return sumTraitValues(&CvTraitInfo::getBonusHealthChange, eBonus);
}

bool CvPlayer::isAnyTraitBonusHappinessOrHealth() const
{
	return hasTraitFlag(&CvTraitInfo::isAnyBonusHappinessOrHealthChange);
}

// iTradeRouteModifier, iForeignTradeRouteModifier, iBombardDefense and iEspionageDefense of the traits (added by Trait Workshop):
// as the buildings, for every city (iCoastalTradeRoutes and iAllCityDefense: processTrait)
int CvPlayer::getTraitTradeRouteModifier() const
{
	return sumTraitValues(&CvTraitInfo::getTradeRouteModifier);
}

int CvPlayer::getTraitForeignTradeRouteModifier() const
{
	return sumTraitValues(&CvTraitInfo::getForeignTradeRouteModifier);
}

int CvPlayer::getTraitBombardDefense() const
{
	return sumTraitValues(&CvTraitInfo::getBombardDefense);
}

int CvPlayer::getTraitEspionageDefense() const
{
	return sumTraitValues(&CvTraitInfo::getEspionageDefense);
}

// iFoodKept of the traits (added by Trait Workshop): see CvCity::getMaxFoodKeptPercent
int CvPlayer::getTraitFoodKept() const
{
	return sumTraitValues(&CvTraitInfo::getFoodKept);
}

// iMaintenanceModifier of the traits (added by Trait Workshop): see CvCity::getMaintenanceModifier
int CvPlayer::getTraitMaintenanceModifier() const
{
	return sumTraitValues(&CvTraitInfo::getMaintenanceModifier);
}

// Hurrys of the traits (added by Trait Workshop): an item of a trait of the player for eHurry that applies to the unit or building
// lets the player hurry it this way without the civic (CvCity::canHurry...)
bool CvPlayer::isTraitHurry(HurryTypes eHurry, UnitTypes eUnit, BuildingTypes eBuilding) const
{
	int iI, iJ;

	if (eHurry == NO_HURRY || getLeaderType() == NO_LEADER)
	{
		return false;
	}

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);
		if (kTrait.getNumHurrys() > 0)
		{
			for (iJ = 0; iJ < kTrait.getNumHurrys(); iJ++)
			{
				if (kTrait.getHurry(iJ).iHurry == eHurry && kTrait.getHurry(iJ).isTarget(eUnit, eBuilding))
				{
					return true;
				}
			}
		}
	}

	return false;
}

// The sum of iCostModifier (bIgnoreCostModifier: any of them, iExperience: the sum) of the items for eHurry that apply to
// the unit or building. They count whether the trait or a civic lets the player hurry it (added by Trait Workshop)
int CvPlayer::getTraitHurryCostModifier(HurryTypes eHurry, UnitTypes eUnit, BuildingTypes eBuilding) const
{
	int iModifier = 0;
	int iI, iJ;

	if (eHurry == NO_HURRY || getLeaderType() == NO_LEADER)
	{
		return 0;
	}

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);
		if (kTrait.getNumHurrys() > 0)
		{
			for (iJ = 0; iJ < kTrait.getNumHurrys(); iJ++)
			{
				if (kTrait.getHurry(iJ).iHurry == eHurry && kTrait.getHurry(iJ).isTarget(eUnit, eBuilding))
				{
					iModifier += kTrait.getHurry(iJ).iCostModifier;
				}
			}
		}
	}

	return iModifier;
}

bool CvPlayer::isTraitHurryIgnoreCostModifier(HurryTypes eHurry, UnitTypes eUnit, BuildingTypes eBuilding) const
{
	int iI, iJ;

	if (eHurry == NO_HURRY || getLeaderType() == NO_LEADER)
	{
		return false;
	}

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);
		if (kTrait.getNumHurrys() > 0)
		{
			for (iJ = 0; iJ < kTrait.getNumHurrys(); iJ++)
			{
				if (kTrait.getHurry(iJ).iHurry == eHurry && kTrait.getHurry(iJ).bIgnoreCostModifier && kTrait.getHurry(iJ).isTarget(eUnit, eBuilding))
				{
					return true;
				}
			}
		}
	}

	return false;
}

int CvPlayer::getTraitHurryExperience(HurryTypes eHurry, UnitTypes eUnit) const
{
	int iExperience = 0;
	int iI, iJ;

	if (eHurry == NO_HURRY || eUnit == NO_UNIT || getLeaderType() == NO_LEADER)
	{
		return 0;
	}

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);
		if (kTrait.getNumHurrys() > 0)
		{
			for (iJ = 0; iJ < kTrait.getNumHurrys(); iJ++)
			{
				if (kTrait.getHurry(iJ).iHurry == eHurry && kTrait.getHurry(iJ).isTarget(eUnit, NO_BUILDING))
				{
					iExperience += kTrait.getHurry(iJ).iExperience;
				}
			}
		}
	}

	return iExperience;
}

// FreeBonuses of the traits (added by Trait Workshop): in the trade network of the capital (CvPlot::updatePlotGroupBonus)
int CvPlayer::getTraitFreeBonus(BonusTypes eBonus) const
{
	return sumTraitValues(&CvTraitInfo::getFreeBonus, eBonus);
}

// BonusProductionModifiers of the traits (added by Trait Workshop): production % in a city with eBonus. bWorldWonder: also the
// items with bWorldWondersOnly
int CvPlayer::getTraitBonusProductionModifier(BonusTypes eBonus, bool bWorldWonder) const
{
	int iModifier = sumTraitValues(&CvTraitInfo::getBonusProductionModifier, eBonus);

	if (bWorldWonder)
	{
		iModifier += sumTraitValues(&CvTraitInfo::getBonusWonderProductionModifier, eBonus);
	}

	return iModifier;
}

// CommerceHappinesses and CommerceHealths of the traits (added by Trait Workshop): per 100% of the commerce rate
int CvPlayer::getTraitCommerceHappiness(CommerceTypes eCommerce) const
{
	return sumTraitValues(&CvTraitInfo::getCommerceHappiness, eCommerce);
}

int CvPlayer::getTraitCommerceHealth(CommerceTypes eCommerce) const
{
	return sumTraitValues(&CvTraitInfo::getCommerceHealth, eCommerce);
}

// iHealRateChange, DomainFreeExperiences and DomainProductionModifiers of the traits (added by Trait Workshop): as the
// buildings, for every city (CvCity::getHealRate, getDomainFreeExperience, getDomainProductionModifier)
int CvPlayer::getTraitHealRateChange() const
{
	return sumTraitValues(&CvTraitInfo::getHealRateChange);
}

int CvPlayer::getTraitDomainFreeExperience(DomainTypes eDomain) const
{
	return sumTraitValues(&CvTraitInfo::getDomainFreeExperience, eDomain);
}

int CvPlayer::getTraitDomainProductionModifier(DomainTypes eDomain) const
{
	return sumTraitValues(&CvTraitInfo::getDomainProductionModifier, eDomain);
}

// bConquestStateReligion of the traits (added by Trait Workshop): see acquireCity
bool CvPlayer::isConquestStateReligion() const
{
	return hasTraitFlag(&CvTraitInfo::isConquestStateReligion);
}

// ConquestReligionBuildings of the traits (added by Trait Workshop): see acquireCity
bool CvPlayer::isConquestReligionBuilding(SpecialBuildingTypes eSpecialBuilding) const
{
	if (eSpecialBuilding == NO_SPECIALBUILDING)
	{
		return false;
	}

	return hasTraitFlag(&CvTraitInfo::isConquestReligionBuilding, eSpecialBuilding);
}

// NoTechCivics of the traits (added by Trait Workshop): the player can adopt the civic without its tech
bool CvPlayer::isNoTechCivic(CivicTypes eCivic) const
{
	return hasTraitFlag(&CvTraitInfo::isNoTechCivic, eCivic);
}

// NoAnarchyCivics of the traits (added by Trait Workshop): changing to the civic causes no anarchy
bool CvPlayer::isNoAnarchyCivic(CivicTypes eCivic) const
{
	return hasTraitFlag(&CvTraitInfo::isNoAnarchyCivic, eCivic);
}

// NoAnarchyCivics of the traits (added by Trait Workshop): the change of the civic option only adopts civics of NoAnarchyCivics,
// so it does not count as a change for the anarchy (a change that only drops civics of extra slots still counts)
bool CvPlayer::isNoAnarchyCivicOptionChange(CivicTypes* paeNewCivics, CivicOptionTypes eCivicOption) const
{
	bool bNewCivic;
	int iI;

	bNewCivic = false;

	for (iI = 0; iI < getNumCivicEntries(); iI++)
	{
		if (paeNewCivics[iI] != NO_CIVIC && !isCivic(paeNewCivics[iI]) && GC.getCivicInfo(paeNewCivics[iI]).getCivicOptionType() == eCivicOption)
		{
			if (!isNoAnarchyCivic(paeNewCivics[iI]))
			{
				return false;
			}
			bNewCivic = true;
		}
	}

	return bNewCivic;
}

// EnemyAttrition/iLimit of the traits with EnemyAttrition/iPercent (added by Trait Workshop): the largest one, 0 to 100
int CvPlayer::getEnemyAttritionLimit() const
{
	int iLimit = 0;
	int iI;

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		if (GC.getTraitInfo(aeTraits[iI]).getEnemyAttritionInBorders() != 0)
		{
			iLimit = std::max(iLimit, GC.getTraitInfo(aeTraits[iI]).getEnemyAttritionLimit());
		}
	}

	return range(iLimit, 0, 100);
}

// EnemyAttrition/iPercent of the traits (added by Trait Workshop, as the Russian power of Rhye's and Fall of Civilization): at the
// start of the turn of this player, the units of the players at war with it in its territory lose that % of their max HP,
// down to EnemyAttrition/iLimit (a unit that reaches its max HP dies, killed by this player). All domains
void CvPlayer::doEnemyAttrition()
{
	std::vector<IDInfo> aUnits;
	CLLNode<IDInfo>* pUnitNode;
	CvUnit* pLoopUnit;
	CvPlot* pLoopPlot;
	int iDamage = getEnemyAttritionInBorders();
	int iLimit;
	int iMaxDamage;
	int iNewDamage;
	int iI;

	if (iDamage <= 0)
	{
		return;
	}

	iLimit = getEnemyAttritionLimit();

	// The units first: a unit that dies can take others (its cargo) with it
	for (iI = 0; iI < GC.getMapINLINE().numPlotsINLINE(); iI++)
	{
		pLoopPlot = GC.getMapINLINE().plotByIndexINLINE(iI);
		if (pLoopPlot->getOwnerINLINE() != getID())
		{
			continue;
		}

		pUnitNode = pLoopPlot->headUnitNode();
		while (pUnitNode != NULL)
		{
			pLoopUnit = ::getUnit(pUnitNode->m_data);
			pUnitNode = pLoopPlot->nextUnitNode(pUnitNode);

			if (pLoopUnit != NULL && GET_TEAM(getTeam()).isAtWar(pLoopUnit->getTeam()))
			{
				aUnits.push_back(pLoopUnit->getIDInfo());
			}
		}
	}

	for (iI = 0; iI < (int)aUnits.size(); iI++)
	{
		pLoopUnit = ::getUnit(aUnits[iI]);
		if (pLoopUnit == NULL || pLoopUnit->maxHitPoints() <= 0)
		{
			continue;
		}

		iMaxDamage = (pLoopUnit->maxHitPoints() * iLimit) / 100;
		iNewDamage = std::min(iMaxDamage, pLoopUnit->getDamage() + ((pLoopUnit->maxHitPoints() * iDamage) / 100));
		if (iNewDamage > pLoopUnit->getDamage())
		{
			pLoopUnit->setDamage(iNewDamage, getID());
		}
	}
}

// FeatureProductionChanges of the traits (added by Trait Workshop): production added when a worker removes the feature
int CvPlayer::getFeatureProductionChange(FeatureTypes eFeature) const
{
	return sumTraitValues(&CvTraitInfo::getFeatureProductionChange, (int)eFeature);
}

// FeatureGrowthChanges of the traits (added by Trait Workshop): growth chance (1/10000 per turn) for each adjacent plot with the feature
int CvPlayer::getFeatureGrowthChange(FeatureTypes eFeature) const
{
	return sumTraitValues(&CvTraitInfo::getFeatureGrowthChange, (int)eFeature);
}

// FeatureHealthChanges of the traits (added by Trait Workshop): added to iHealthPercent of the feature in the city radius
int CvPlayer::getFeatureHealthChange(FeatureTypes eFeature) const
{
	return sumTraitValues(&CvTraitInfo::getFeatureHealthChange, (int)eFeature);
}

// True if a trait, current civic or owned building lets eUnitCombat units upgrade outside the team's territory.
// bEnemyTerritory: the unit stands in the territory of a team we are at war with; sources with
// bExcludeEnemyTerritory do not count there.
bool CvPlayer::isUpgradeAnywhere(UnitCombatTypes eUnitCombat, bool bEnemyTerritory) const
{
	int iI;

	FAssertMsg(eUnitCombat >= 0, "eUnitCombat is expected to be non-negative");
	FAssertMsg(eUnitCombat < GC.getNumUnitCombatInfos(), "eUnitCombat is expected to be within maximum bounds");

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);
		if (kTrait.isUpgradeAnywhereUnitCombat(eUnitCombat) && !(bEnemyTerritory && kTrait.isUpgradeAnywhereExcludeEnemy(eUnitCombat)))
		{
			return true;
		}
	}

	for (iI = 0; iI < getNumCivicEntries(); iI++)	// every civic slot (changed by Trait Workshop)
	{
		if (getCivicByEntry(iI) != NO_CIVIC)
		{
			CvCivicInfo& kCivic = GC.getCivicInfo(getCivicByEntry(iI));
			if (kCivic.isUpgradeAnywhereUnitCombat(eUnitCombat) && !(bEnemyTerritory && kCivic.isUpgradeAnywhereExcludeEnemy(eUnitCombat)))
			{
				return true;
			}
		}
	}

	// Buildings count if any of our cities has one that is not obsolete.
	// Cities are only scanned for the (usually few) buildings that have the entry.
	for (iI = 0; iI < GC.getNumBuildingInfos(); iI++)
	{
		CvBuildingInfo& kBuilding = GC.getBuildingInfo((BuildingTypes)iI);
		if (kBuilding.isUpgradeAnywhereUnitCombat(eUnitCombat) && !(bEnemyTerritory && kBuilding.isUpgradeAnywhereExcludeEnemy(eUnitCombat)))
		{
			int iLoop;
			for (CvCity* pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
			{
				if (pLoopCity->getNumActiveBuilding((BuildingTypes)iI) > 0)
				{
					return true;
				}
			}
		}
	}

	return false;
}

// iNonMilitaryProductionModifier of the traits (added by Trait Workshop): getProductionModifier of the units that are not military
int CvPlayer::getNonMilitaryProductionModifier() const
{
	return sumTraitValues(&CvTraitInfo::getNonMilitaryProductionModifier);
}

// FoodProduction of the traits and the civics (added by Trait Workshop): the cities build all the units, the building or the projects
// with the surplus food, too (CvCity::isFoodProduction). Looked up when used, nothing is saved
bool CvPlayer::isFoodProductionUnits() const
{
	return (hasTraitFlag(&CvTraitInfo::isFoodProductionUnits) || hasCivicFlag(&CvCivicInfo::isFoodProductionUnits));
}

bool CvPlayer::isFoodProductionBuilding(BuildingTypes eBuilding) const
{
	BuildingClassTypes eBuildingClass = (BuildingClassTypes)GC.getBuildingInfo(eBuilding).getBuildingClassType();

	if (hasTraitFlag(&CvTraitInfo::isFoodProductionBuildings) || hasCivicFlag(&CvCivicInfo::isFoodProductionBuildings))
	{
		return true;
	}

	if (isWorldWonderClass(eBuildingClass) && (hasTraitFlag(&CvTraitInfo::isFoodProductionWorldWonders) || hasCivicFlag(&CvCivicInfo::isFoodProductionWorldWonders)))
	{
		return true;
	}

	return (isNationalWonderClass(eBuildingClass) && (hasTraitFlag(&CvTraitInfo::isFoodProductionNationalWonders) || hasCivicFlag(&CvCivicInfo::isFoodProductionNationalWonders)));
}

bool CvPlayer::isFoodProductionProjects() const
{
	return (hasTraitFlag(&CvTraitInfo::isFoodProductionProjects) || hasCivicFlag(&CvCivicInfo::isFoodProductionProjects));
}

// iUnitUpkeepModifier of the traits (added by Trait Workshop)
int CvPlayer::getUnitUpkeepModifier() const
{
	return sumTraitValues(&CvTraitInfo::getUnitUpkeepModifier);
}

// iUnitSupplyModifier of the traits (added by Trait Workshop)
int CvPlayer::getUnitSupplyModifier() const
{
	return sumTraitValues(&CvTraitInfo::getUnitSupplyModifier);
}

// The effects of a trait that are added to the player (iChange 1) or removed (-1). CvPlayer::init applies them for the
// traits of the leader and the civilization. The other trait effects are summed up when used (CvPlayer::hasTrait).
void CvPlayer::processTrait(TraitTypes eTrait, int iChange)
{
	int iI;
	int iJ;

	CvTraitInfo& kTrait = GC.getTraitInfo(eTrait);

	processTraitGreatPeoplePoints(kTrait, iChange);	// SpecialistGreatPeoplePoints (added by Trait Workshop): first, before anything here changes the specialists

	changeExtraHealth(kTrait.getHealth() * iChange);
	changeExtraHappiness(kTrait.getHappiness() * iChange);

	for (iJ = 0; iJ < GC.getNumBuildingInfos(); iJ++)
	{
		changeExtraBuildingHappiness((BuildingTypes)iJ, GC.getBuildingInfo((BuildingTypes)iJ).getHappinessTraits(eTrait) * iChange);
	}

	changeUpkeepModifier(kTrait.getUpkeepModifier() * iChange);
	changeLevelExperienceModifier(kTrait.getLevelExperienceModifier() * iChange);
	changeGreatPeopleRateModifier(kTrait.getGreatPeopleRateModifier() * iChange);
	changeGreatGeneralRateModifier(kTrait.getGreatGeneralRateModifier() * iChange);
	changeDomesticGreatGeneralRateModifier(kTrait.getDomesticGreatGeneralRateModifier() * iChange);

	changeMaxGlobalBuildingProductionModifier(kTrait.getMaxGlobalBuildingProductionModifier() * iChange);
	changeMaxTeamBuildingProductionModifier(kTrait.getMaxTeamBuildingProductionModifier() * iChange);
	changeMaxPlayerBuildingProductionModifier(kTrait.getMaxPlayerBuildingProductionModifier() * iChange);

	changeWorkerSpeedModifier(kTrait.getWorkerSpeedModifier() * iChange);
	changeFreeExperience(kTrait.getFreeExperience() * iChange);
	changeMilitaryProductionModifier(kTrait.getMilitaryProductionModifier() * iChange);
	changeImprovementUpgradeRateModifier(kTrait.getImprovementUpgradeRateModifier() * iChange);
	changeDistanceMaintenanceModifier(kTrait.getDistanceMaintenanceModifier() * iChange);
	changeNumCitiesMaintenanceModifier(kTrait.getNumCitiesMaintenanceModifier() * iChange);
	changeWarWearinessModifier(kTrait.getWarWearinessModifier() * iChange);
	changeFreeSpecialist(kTrait.getFreeSpecialist() * iChange);
	changeTradeRoutes(kTrait.getTradeRoutes() * iChange);
	changeExpInBorderModifier(kTrait.getExpInBorderModifier() * iChange);
	changeGoldenAgeModifier(kTrait.getGoldenAgeModifier() * iChange);
	changeStateReligionHappiness(kTrait.getStateReligionHappiness() * iChange);	// added by Trait Workshop (as the civics)
	// added by Trait Workshop (as the civics)
	changeStateReligionGreatPeopleRateModifier(kTrait.getStateReligionGreatPeopleRateModifier() * iChange);
	changeStateReligionUnitProductionModifier(kTrait.getStateReligionUnitProductionModifier() * iChange);
	changeStateReligionBuildingProductionModifier(kTrait.getStateReligionBuildingProductionModifier() * iChange);
	changeStateReligionFreeExperience(kTrait.getStateReligionFreeExperience() * iChange);
	changeCoastalTradeRoutes(kTrait.getCoastalTradeRoutes() * iChange);	// added by Trait Workshop (as the buildings)
	changeCityDefenseModifier(kTrait.getAllCityDefense() * iChange);	// added by Trait Workshop (as the buildings)
	// added by Trait Workshop (as the civics)
	changeLargestCityHappiness(kTrait.getLargestCityHappiness() * iChange);
	changeHappyPerMilitaryUnit(kTrait.getHappyPerMilitaryUnit() * iChange);
	changeNoUnhealthyPopulationCount((kTrait.isNoUnhealthyPopulation()) ? iChange : 0);
	changeBuildingOnlyHealthyCount((kTrait.isBuildingOnlyHealthy()) ? iChange : 0);
	changeMilitaryFoodProductionCount((kTrait.isMilitaryFoodProduction()) ? iChange : 0);
	changeBaseFreeUnits(kTrait.getBaseFreeUnits() * iChange);
	changeBaseFreeMilitaryUnits(kTrait.getBaseFreeMilitaryUnits() * iChange);
	changeFreeUnitsPopulationPercent(kTrait.getFreeUnitsPopulationPercent() * iChange);
	changeFreeMilitaryUnitsPopulationPercent(kTrait.getFreeMilitaryUnitsPopulationPercent() * iChange);
	changeGoldPerUnit(kTrait.getGoldPerUnit() * iChange);
	changeGoldPerMilitaryUnit(kTrait.getGoldPerMilitaryUnit() * iChange);
	changeCorporationMaintenanceModifier(kTrait.getCorporationMaintenanceModifier() * iChange);

	processTraitTeamEffects(kTrait, iChange);	// TerrainTrades and Abilities (added by Trait Workshop)
	processTraitCivicRules(kTrait, iChange);	// CivicRules (added by Trait Workshop)
	processTraitBuildingEffects(kTrait, iChange);	// BuildingEffects (added by Trait Workshop)
	// iMaxConscript with the modifier of the world size, as getWorldSizeMaxConscript for the civics
	changeMaxConscript(((kTrait.getMaxConscript() * std::max(0, (GC.getWorldInfo(GC.getMapINLINE().getWorldSize()).getMaxConscriptModifier() + 100))) / 100) * iChange);
	GET_TEAM(getTeam()).changeEnemyWarWearinessModifier(kTrait.getEnemyWarWearinessModifier() * iChange);	// added by Trait Workshop (the team value of the buildings)

	for (iJ = 0; iJ < NUM_YIELD_TYPES; iJ++)
	{
		changeTradeYieldModifier(((YieldTypes)iJ), kTrait.getTradeYieldModifier(iJ) * iChange);
		changeYieldRateModifier(((YieldTypes)iJ), kTrait.getYieldModifier(iJ) * iChange);
	}

	for (iJ = 0; iJ < NUM_COMMERCE_TYPES; iJ++)
	{
		changeFreeCityCommerce(((CommerceTypes)iJ), kTrait.getCommerceChange(iJ) * iChange);
		changeCommerceRateModifier(((CommerceTypes)iJ), kTrait.getCommerceModifier(iJ) * iChange);
		changeSpecialistExtraCommerce(((CommerceTypes)iJ), kTrait.getSpecialistExtraCommerce(iJ) * iChange);
	}

	// SpecialistYieldChanges (as the buildings), SpecialistExtraYields (every specialist) and SpecialistCommerceChanges
	// (added by Trait Workshop)
	for (iI = 0; iI < GC.getNumSpecialistInfos(); iI++)
	{
		for (iJ = 0; iJ < NUM_YIELD_TYPES; iJ++)
		{
			changeSpecialistExtraYield(((SpecialistTypes)iI), ((YieldTypes)iJ), (kTrait.getSpecialistYieldChange(iI, iJ) + kTrait.getSpecialistExtraYield(iJ)) * iChange);
		}

		for (iJ = 0; iJ < NUM_COMMERCE_TYPES; iJ++)
		{
			changeSpecialistTypeExtraCommerce(((SpecialistTypes)iI), ((CommerceTypes)iJ), kTrait.getSpecialistCommerceChange(iI, iJ) * iChange);
		}
	}

	for (iJ = 0; iJ < GC.getNumCivicOptionInfos(); iJ++)
	{
		if (GC.getCivicOptionInfo((CivicOptionTypes) iJ).getTraitNoUpkeep(eTrait))
		{
			changeNoCivicUpkeepCount(((CivicOptionTypes)iJ), iChange);
		}
	}

	// CivicOptionExtraSlots (added by Trait Workshop): the civics in the slots the player loses are revoked without anarchy
	if (iChange < 0)
	{
		verifyCivicSlots();
	}

	// StackPromotions (added by Trait Workshop): hasTrait already has the new state here
	if (kTrait.getNumStackPromotionSets() > 0)
	{
		updateAllStackPromotions(eTrait, iChange);
	}
}

// The values of a city that changes hands that its new owner takes over (added by Trait Workshop), read from the old city
// object: the absorbed bonuses (Transform of the improvements) and the players that gave the city away
void CvPlayer::getPassedOnCityValues(CvCity* pOldCity, PlayerTypes eOldOwner, bool bTrade, std::vector<int>& aiAbsorbedBonus, std::vector<bool>& abCededBy) const
{
	int iI;

	aiAbsorbedBonus.assign(GC.getNumBonusInfos(), 0);
	for (iI = 0; iI < GC.getNumBonusInfos(); iI++)
	{
		aiAbsorbedBonus[iI] = pOldCity->getAbsorbedBonus((BonusTypes)iI);
	}

	// The players that gave the city away (JustWar/bRecovery of the traits, added by Trait Workshop)
	abCededBy.assign(MAX_PLAYERS, false);
	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		abCededBy[iI] = pOldCity->isCededBy((PlayerTypes)iI);
	}
	abCededBy[eOldOwner] = bTrade;
	abCededBy[getID()] = false;
}

// The same values for the city object of the new owner (added by Trait Workshop)
void CvPlayer::setPassedOnCityValues(CvCity* pNewCity, const std::vector<int>& aiAbsorbedBonus, const std::vector<bool>& abCededBy) const
{
	int iI;

	for (iI = 0; iI < GC.getNumBonusInfos(); iI++)
	{
		if (aiAbsorbedBonus[iI] > 0)
		{
			pNewCity->changeAbsorbedBonus((BonusTypes)iI, aiAbsorbedBonus[iI]);
		}
	}

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		pNewCity->setCededBy((PlayerTypes)iI, abCededBy[iI]);
	}
}

// iConquestCulturePercent of the traits (added by Trait Workshop): the conqueror takes over that share of the culture of the other
// players in the city, and of the culture of the old owner in the plots of the culture range of the city. Before the
// revolt, which goes by the culture of the city.
void CvPlayer::takeConquestCulture(CvCity* pNewCity, PlayerTypes eOldOwner)
{
	CvPlot* pLoopPlot;
	int iRange;
	int iDX;
	int iDY;
	int iI;

	if (getConquestCulturePercent() > 0)
	{
		int iPercent = getConquestCulturePercent();
		int iTaken = 0;
		int iCulture;
		int iMove;

		for (iI = 0; iI < MAX_PLAYERS; iI++)
		{
			iCulture = pNewCity->getCultureTimes100((PlayerTypes)iI);

			if ((iI != getID()) && (iCulture > 0))
			{
				iMove = ((iCulture / 100) * iPercent) + (((iCulture % 100) * iPercent) / 100);
				pNewCity->setCultureTimes100(((PlayerTypes)iI), (iCulture - iMove), false, false);
				iTaken += iMove;
			}
		}

		if (iTaken > 0)
		{
			pNewCity->changeCultureTimes100(getID(), iTaken, false, false);
		}

		if (eOldOwner != getID())
		{
			iRange = pNewCity->getCultureRange();

			for (iDX = -(iRange); iDX <= iRange; iDX++)
			{
				for (iDY = -(iRange); iDY <= iRange; iDY++)
				{
					if (pNewCity->cultureDistance(iDX, iDY) <= iRange)
					{
						pLoopPlot = GC.getMapINLINE().plotXYForUnits(pNewCity->getOwnerINLINE(), pNewCity->getX_INLINE(), pNewCity->getY_INLINE(), iDX, iDY);	// changed by Trait Workshop: MapWrap/bOwnerWrapX

						if (pLoopPlot != NULL)
						{
							iCulture = pLoopPlot->getCulture(eOldOwner);

							if (iCulture > 0)
							{
								iMove = ((iCulture / 100) * iPercent) + (((iCulture % 100) * iPercent) / 100);
								pLoopPlot->changeCulture(eOldOwner, -iMove, false);
								pLoopPlot->changeCulture(getID(), iMove, true);
							}
						}
					}
				}
			}
		}
	}
}

// bConquestStateReligion and ConquestReligionBuildings of the traits (added by Trait Workshop, as the Arabian power of Rhye's
// and Fall of Civilization): the state religion spreads to the conquered city, and the city gets the buildings of that
// religion with the listed special buildings (temple, monastery, cathedral; the versions of the civilization of the
// player) it could build now: tech, the religion in the city, the temples a cathedral needs (CvCity::canConstruct, the
// cost aside). Two passes, so a temple given here counts for a cathedral
void CvPlayer::doCityAcquiredTraits(CvCity* pNewCity, PlayerTypes eOldOwner, bool bConquest, bool bCapitalConquest, bool bEverOwned, int iPopulation)
{
	if (bConquest && getStateReligion() != NO_RELIGION)
	{
		if (isConquestStateReligion())
		{
			pNewCity->setHasReligion(getStateReligion(), true, true, true);
		}

		for (int iPass = 0; iPass < 2; iPass++)
		{
			for (int iBuildingClass = 0; iBuildingClass < GC.getNumBuildingClassInfos(); iBuildingClass++)
			{
				BuildingTypes eReligionBuilding = (BuildingTypes)GC.getCivilizationInfo(getCivilizationType()).getCivilizationBuildings(iBuildingClass);
				if (eReligionBuilding == NO_BUILDING || GC.getBuildingInfo(eReligionBuilding).getReligionType() != getStateReligion())
				{
					continue;
				}

				if (!isConquestReligionBuilding((SpecialBuildingTypes)GC.getBuildingInfo(eReligionBuilding).getSpecialBuildingType()))
				{
					continue;
				}

				if (pNewCity->getNumRealBuilding(eReligionBuilding) == 0 && pNewCity->canConstruct(eReligionBuilding, false, false, true))
				{
					pNewCity->setNumRealBuilding(eReligionBuilding, 1);
				}
			}
		}
	}

	// iMinCitiesConquered of ConditionalFreeTraits (added by Trait Workshop). Not for culture or trade. Before the hooks, so a trait
	// gained here also runs its PyOnCityAcquired for this city
	if (bConquest)
	{
		changeNumCitiesConquered(1);

		// bGainTraitsOnElimination of the traits (added by Trait Workshop): setAlive gives the traits to the player who conquered
		// the last city
		if (eOldOwner != NO_PLAYER)
		{
			GET_PLAYER(eOldOwner).m_eLastConqueror = getID();
		}

		// bGainTraitOnCapitalCapture of the traits (added by Trait Workshop)
		if (bCapitalConquest && hasTraitFlag(&CvTraitInfo::isGainTraitOnCapitalCapture))
		{
			gainBasicTraitsOf(eOldOwner, false, "TXT_KEY_MISC_TRAIT_GAINED_BY_CAPITAL");
		}

		// Marriage/bExtinction of the traits (added by Trait Workshop)
		if (bCapitalConquest)
		{
			GET_PLAYER(eOldOwner).startExtinctions();
		}
	}

	// iMinCities, iMaxCities, PrereqBuildingClass of ConditionalFreeTraits (added by Trait Workshop): a city and its buildings
	// changed hands. Before the hooks, as above
	updateConditionalTraits();
	if (eOldOwner != NO_PLAYER && GET_PLAYER(eOldOwner).isAlive())
	{
		GET_PLAYER(eOldOwner).updateConditionalTraits();
	}

	GC.getGameINLINE().updateJustWars();	// JustWar/bRecovery of the traits (added by Trait Workshop)

	if (bConquest && !bEverOwned)
	{
		takeConquestKnowledge(pNewCity, eOldOwner, iPopulation);	// Conquest/Knowledge of the traits (added by Trait Workshop)
	}
}

// The part of doTurn for the tags added by Trait Workshop, in this order
void CvPlayer::doTurnTraitWorkshop()
{
	updateConditionalTraits();	// ConditionalFreeTraits, also for changes the other calls miss (added by Trait Workshop)
	doTraitTurns();	// temporary traits (added by Trait Workshop)
	doRandomBasicTraits();	// RandomBasicTraits of the traits (added by Trait Workshop)
	doGainTraitsOnFriendly();	// GainTraitsOnFriendly of the traits (added by Trait Workshop)
	updateAttitudeCombatCounts();	// AttitudeCombatPercents of the promotions (added by Trait Workshop)
	updatePresenceAttitudes();	// Presences of the promotions (added by Trait Workshop)
	GC.getGameINLINE().updateJustWars();	// JustWar of the traits (added by Trait Workshop)
	doTraitPythonHook(TRAIT_PYHOOK_BEGIN_TURN);	// PyOnBeginTurn (added by Trait Workshop)
	doCivicBeginTurnEvents();	// OnBeginTurn of the civics (added by Trait Workshop)
	doEnemyAttrition();	// EnemyAttrition/iPercent of the traits (added by Trait Workshop)
	checkIndependenceWar();	// FoundingOverlord of the traits (added by Trait Workshop): any way out of the vassal state
	doHireWars();	// HireWar of the traits (added by Trait Workshop)
	doMarriages();	// Marriage of the traits (added by Trait Workshop)
	doTributes();	// PeaceTribute of the traits (added by Trait Workshop)
	dropWarTradeCities();	// bKeepTradeRoutesDuringWar of the traits (added by Trait Workshop)
	doTimeZones();	// PyOnTimeZones of the traits (added by Trait Workshop): for the cities that were not founded
	doHiddenTerritory();	// bHiddenTerritory of the civics (added by Trait Workshop)
	doBarbarianUnitsJoin();	// Barbarian/bUnitsJoin of the traits (added by Trait Workshop)
	doBarbarianTechShare();	// Barbarian/bShareMilitaryTech of the traits (added by Trait Workshop)
	updateBarbarianBonuses();	// Barbarian/bUseBonuses of the traits (added by Trait Workshop), before updateTradeRoutes
}

// The traits after a city is founded (added by Trait Workshop), at the end of CvPlayer::found
void CvPlayer::doCityFoundedTraits(CvCity* pCity)
{
	int iI;

	doTraitPythonHook(TRAIT_PYHOOK_CITY_FOUNDED, CvTraitHookArgs().addCity(pCity));	// PyOnCityFounded (added by Trait Workshop)
	doTimeZones();	// PyOnTimeZones of the traits (added by Trait Workshop)

	// PyOnOtherCityFounded of the traits of the other players alive (added by Trait Workshop): pCity is the city of this player
	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		if (iI != getID() && GET_PLAYER((PlayerTypes)iI).isAlive())
		{
			GET_PLAYER((PlayerTypes)iI).doTraitPythonHook(TRAIT_PYHOOK_OTHER_CITY_FOUNDED, CvTraitHookArgs().addCity(pCity));
		}
	}

	// CityFoundedUnits of the traits (added by Trait Workshop): the unit of the civilization of each class, in the city, if it meets
	// the CityCondition of the item. Ships only in a city on the coast of an ocean
	bool bCoastalCity = pCity->isCoastal(GC.getMIN_WATER_SIZE_FOR_OCEAN());
	for (iI = 0; iI < GC.getNumTraitInfos(); iI++)
	{
		if (!hasTrait((TraitTypes)iI))
		{
			continue;
		}

		CvTraitInfo& kTrait = GC.getTraitInfo((TraitTypes)iI);
		for (int iFounded = 0; iFounded < kTrait.getNumCityFoundedUnits(); iFounded++)
		{
			UnitTypes eFoundedUnit = (UnitTypes)getCivilizationUnit(kTrait.getCityFoundedUnitClass(iFounded));
			if (eFoundedUnit == NO_UNIT)
			{
				continue;
			}

			if (!pCity->isCityConditionMet(kTrait.getCityFoundedUnitCondition(iFounded)))
			{
				continue;
			}

			if (!bCoastalCity && GC.getUnitInfo(eFoundedUnit).getDomainType() == DOMAIN_SEA)
			{
				continue;
			}

			for (int iNum = 0; iNum < kTrait.getCityFoundedUnitNum(iFounded); iNum++)
			{
				initUnit(eFoundedUnit, pCity->getX_INLINE(), pCity->getY_INLINE());
			}
		}
	}

	doFoundingVassal(pCity);	// FoundingVassal of the traits (added by Trait Workshop): only for the first city
	doFoundingOverlord(pCity);	// FoundingOverlord of the traits (added by Trait Workshop): only for the first city
	doPersonalUnion(pCity);		// PersonalUnion of the traits (added by Trait Workshop): only for the first city
}

// PyOnReligionFounded of the traits of the founder (added by Trait Workshop), with the holy city, after the free units. Also
// for a religion given without the free units (CvGame::doHolyCity). Not in the world builder nor before the game
// starts, as the other hooks
void CvPlayer::doReligionFoundedTraits(ReligionTypes eReligion, CvCity* pBestCity)
{
	if (GC.getGameINLINE().isFinalInitialized() && !gDLL->GetWorldBuilderMode())
	{
		doTraitPythonHook(TRAIT_PYHOOK_RELIGION_FOUNDED, CvTraitHookArgs().addCity(pBestCity).addInt(eReligion));
		doReligionEvent(eReligion, RELIGION_EVENT_FOUNDED, pBestCity);	// OnFounded of the religion (added by Trait Workshop)

		// bOtherReligionsToCapital and PyOnOtherReligionFounded of the traits of the other players alive (added by this
		// mod): the religion spreads to their capital (not for the religions founded before), then the hook with the
		// holy city, the religion and the founder
		for (int iOther = 0; iOther < MAX_PLAYERS; iOther++)
		{
			CvPlayer& kOther = GET_PLAYER((PlayerTypes)iOther);
			if (iOther == getID() || !kOther.isAlive())
			{
				continue;
			}

			if (kOther.isOtherReligionsToCapital())
			{
				CvCity* pOtherCapital = kOther.getCapitalCity();
				if (pOtherCapital != NULL && !pOtherCapital->isHasReligion(eReligion))
				{
					pOtherCapital->setHasReligion(eReligion, true, true, true);
				}
			}

			kOther.doTraitPythonHook(TRAIT_PYHOOK_OTHER_RELIGION_FOUNDED, CvTraitHookArgs().addCity(pBestCity).addInt(eReligion).addInt(getID()));
		}
	}
}

// iAnarchyGoldenAgePercent of the traits (added by Trait Workshop): a golden age after the anarchy of a change of
// civics or religion, from the turns spent in it (not more than those changes gave: the anarchy from
// espionage does not count). No anarchy, no golden age (Spiritual, Christo Redentor). The game speed scales
// golden ages as BtS does: the anarchy turns lose iAnarchyPercent of the speed and get its iGoldenAgePercent
// (in hundredths of turns, rounded at the end)
void CvPlayer::doAnarchyGoldenAge()
{
	int iAnarchyTurns = std::min(m_iRevolutionAnarchyTurns, m_iAnarchyTurnsSpent);
	m_iRevolutionAnarchyTurns = 0;
	m_iAnarchyTurnsSpent = 0;
	if (iAnarchyTurns > 0 && getAnarchyGoldenAgePercent() > 0)
	{
		CvGameSpeedInfo& kSpeed = GC.getGameSpeedInfo(GC.getGameINLINE().getGameSpeedType());
		int iGoldenAgeTimes100 = iAnarchyTurns * getAnarchyGoldenAgePercent();
		iGoldenAgeTimes100 = (iGoldenAgeTimes100 * kSpeed.getGoldenAgePercent()) / std::max(1, kSpeed.getAnarchyPercent());
		iGoldenAgeTimes100 = (iGoldenAgeTimes100 * std::max(0, 100 + getGoldenAgeModifier())) / 100;
		changeGoldenAgeTurns(std::max(1, (iGoldenAgeTimes100 + 50) / 100));
	}
}

// bGainTraitsOnElimination of the traits (added by Trait Workshop): the player who conquered our last city gets all our
// basic traits. The leader of this player is still set
void CvPlayer::doEliminationTraits()
{
	if (m_eLastConqueror != NO_PLAYER && m_eLastConqueror != getID())
	{
		if (GET_PLAYER(m_eLastConqueror).isAlive() && GET_PLAYER(m_eLastConqueror).hasTraitFlag(&CvTraitInfo::isGainTraitsOnElimination))
		{
			GET_PLAYER(m_eLastConqueror).gainBasicTraitsOf(getID(), true, "TXT_KEY_MISC_TRAIT_GAINED_BY_ELIMINATION");
		}
	}

	// PyOnPlayerEliminated of the traits of the player who conquered our last city (added by Trait Workshop)
	if (m_eLastConqueror != NO_PLAYER && m_eLastConqueror != getID() && GET_PLAYER(m_eLastConqueror).isAlive())
	{
		GET_PLAYER(m_eLastConqueror).doTraitPythonHook(TRAIT_PYHOOK_PLAYER_ELIMINATED, CvTraitHookArgs().addInt(getID()));
	}
	m_eLastConqueror = NO_PLAYER;
}

// The traits when the player enters another era (added by Trait Workshop)
void CvPlayer::doEraChangedTraits(EraTypes eOldEra)
{
	CvPlot* pLoopPlot;
	int iI;

	recordEraYears(eOldEra);	// BuildingEraChanges of the traits (added by Trait Workshop)

	// ConditionalFreeTraits (EraMin, EraMax; added by Trait Workshop)
	updateConditionalTraits();

	// TerrainYieldChangesPerEra of the traits (added by Trait Workshop): the plot yields in our territory
	for (iI = 0; iI < GC.getMapINLINE().numPlotsINLINE(); iI++)
	{
		pLoopPlot = GC.getMapINLINE().plotByIndexINLINE(iI);

		if (pLoopPlot->getOwnerINLINE() == getID())
		{
			pLoopPlot->updateYield();
		}
	}
}
