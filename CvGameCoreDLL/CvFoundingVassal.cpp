// CvFoundingVassal.cpp (added by Trait Workshop)
//
// FoundingVassal and FoundingOverlord of the traits: when the player founds its first city, an AI civilization joins the
// game in a free player slot as a member of its team or its vassal (CvPlayer::doFoundingVassal), or as its master
// (CvPlayer::doFoundingOverlord).
// The AI master demands resources (iTributeDemandTurns), and the vassal can win its independence in a war
// (CvPlayer::startIndependenceWar, CvTeamAI::AI_doIndependenceWar). A master stays a former master after that.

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
#include "CvArtFileMgr.h"
#include "CvDiploParameters.h"
#include "CvInitCore.h"
#include "CyArgsList.h"
#include "CvInfos.h"
#include "CvPopupInfo.h"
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
#include "CvDefines.h"
#include "CvTeam.h"

// FoundingVassal of the traits (added by Trait Workshop): the difficulty of the AI modifiers (AITrainPercent and the other AI
// values of CIV4HandicapInfo.xml) for this player. The difficulty of the game, or HandicapType of FoundingVassal for a
// player that joined a team by it
HandicapTypes CvPlayer::getAIHandicapType() const
{
	if (m_eAIHandicap != NO_HANDICAP)
	{
		return m_eAIHandicap;
	}

	return GC.getGameINLINE().getHandicapType();
}

// FoundingVassal of the traits (added by Trait Workshop): this player joined the team of another player by it. Its team does not
// count it for the research cost (TECH_COST_EXTRA_TEAM_MEMBER_MODIFIER) and the difficulty (CvTeam::getHandicapType)
bool CvPlayer::isFoundingVassal() const
{
	return m_bFoundingVassal;
}

// A leader or a civilization already used by a player that has ever been alive (as CvPlayer::getSplitEmpireLeaders)
bool CvPlayer::isLeaderInGame(LeaderHeadTypes eLeader)
{
	int iI;

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		CvPlayer& kLoopPlayer = GET_PLAYER((PlayerTypes)iI);
		if (kLoopPlayer.isEverAlive() && (kLoopPlayer.getLeaderType() == eLeader || kLoopPlayer.getPersonalityType() == eLeader))
		{
			return true;
		}
	}

	return false;
}

bool CvPlayer::isCivilizationInGame(CivilizationTypes eCiv)
{
	int iI;

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).isEverAlive() && GET_PLAYER((PlayerTypes)iI).getCivilizationType() == eCiv)
		{
			return true;
		}
	}

	return false;
}

// FoundingVassal of the traits (added by Trait Workshop): the starting plot of the new AI. A plot within iRange of pCity (at
// least iMinRange away when iRange allows it, 3 is out of the borders that grow soon), on land of the same area, passable, not owned,
// without units and goody huts. With eNewPlayer, the plot with the best AI_foundValue of that player as a starting
// location, or NULL when no plot has a value. With NO_PLAYER, the nearest such plot (any plot will do for the units)
CvPlot* CvPlayer::findFoundingVassalPlot(const CvCity* pCity, int iRange, PlayerTypes eNewPlayer, int iMinRange) const
{
	CvPlot* pLoopPlot;
	CvPlot* pBestPlot;
	int iBestValue;
	int iValue;
	int iDistance;
	int iMinDistance;
	int iDX, iDY;

	pBestPlot = NULL;
	iBestValue = 0;
	iMinDistance = std::min(iMinRange, iRange);

	for (iDX = -iRange; iDX <= iRange; iDX++)
	{
		for (iDY = -iRange; iDY <= iRange; iDY++)
		{
			pLoopPlot = plotXY(pCity->getX_INLINE(), pCity->getY_INLINE(), iDX, iDY);
			if (pLoopPlot == NULL)
			{
				continue;
			}

			iDistance = plotDistance(pCity->getX_INLINE(), pCity->getY_INLINE(), pLoopPlot->getX_INLINE(), pLoopPlot->getY_INLINE());
			if (iDistance < iMinDistance || iDistance > iRange)
			{
				continue;
			}

			if (pLoopPlot->area() != pCity->area() || pLoopPlot->isWater() || pLoopPlot->isImpassable() || pLoopPlot->isOwned() || pLoopPlot->getNumUnits() > 0 || pLoopPlot->isGoody())
			{
				continue;
			}

			if (eNewPlayer == NO_PLAYER)
			{
				// the nearest plot; the first one in this order among the plots at the same distance
				iValue = 1000 - iDistance;
			}
			else
			{
				iValue = GET_PLAYER(eNewPlayer).AI_foundValue(pLoopPlot->getX_INLINE(), pLoopPlot->getY_INLINE(), -1, true);
			}

			if (iValue > iBestValue)
			{
				iBestValue = iValue;
				pBestPlot = pLoopPlot;
			}
		}
	}

	return pBestPlot;
}

// FoundingVassal and FoundingOverlord of the traits (added by Trait Workshop): a free player slot for a new AI.
PlayerTypes CvPlayer::findJoiningPlayerSlot() const
{
	PlayerTypes eNewPlayer;
	int iI, iJ;

	// The player slot: one never in the game, then a dead player (as CvPlayer::getSplitEmpirePlayer). Its team must be dead
	// too, since CvGame::addPlayer initializes it
	eNewPlayer = NO_PLAYER;
	for (iJ = 0; iJ < 2 && eNewPlayer == NO_PLAYER; iJ++)
	{
		for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
		{
			CvPlayer& kLoopPlayer = GET_PLAYER((PlayerTypes)iI);
			if ((iJ == 0) ? kLoopPlayer.isEverAlive() : kLoopPlayer.isAlive())
			{
				continue;
			}

			if (kLoopPlayer.getTeam() == NO_TEAM || kLoopPlayer.getTeam() == getTeam() || GET_TEAM(kLoopPlayer.getTeam()).isAlive())
			{
				continue;
			}

			eNewPlayer = (PlayerTypes)iI;
			break;
		}
	}

	return eNewPlayer;
}

// FoundingVassal and FoundingOverlord of the traits (added by Trait Workshop): the civilization and the leader of a new AI. False
// when none is left. With bAllowUsedCiv (PersonalUnion) the civilization of the tag may be in the game already
bool CvPlayer::chooseJoiningCivAndLeader(CivilizationTypes eTagCiv, const std::vector<int>& aiCandidates, LeaderHeadTypes eTagLeader, CivilizationTypes& eCiv, LeaderHeadTypes& eLeader, bool bAllowUsedCiv) const
{
	int iValue;
	int iBestValue;
	int iI, iJ;

	// The civilization and the leader: the ones of the tag when no player has used them (any pair is allowed), otherwise
	// chosen as for a colony (CvPlayer::getSplitEmpireLeaders: an unused civilization, the DerivativeCiv first)
	eCiv = eTagCiv;
	if (eCiv != NO_CIVILIZATION && (eCiv == GC.getDefineINT("BARBARIAN_CIVILIZATION") || (!bAllowUsedCiv && isCivilizationInGame(eCiv))))
	{
		eCiv = NO_CIVILIZATION;
	}

	// CivilizationTypes: one of the candidates no player uses, at random
	if (eCiv == NO_CIVILIZATION && !aiCandidates.empty())
	{
		std::vector<CivilizationTypes> aeCandidates;
		for (iI = 0; iI < (int)aiCandidates.size(); iI++)
		{
			CivilizationTypes eLoopCiv = (CivilizationTypes)aiCandidates[iI];
			if (eLoopCiv != GC.getDefineINT("BARBARIAN_CIVILIZATION") && !isCivilizationInGame(eLoopCiv))
			{
				aeCandidates.push_back(eLoopCiv);
			}
		}

		if (!aeCandidates.empty())
		{
			eCiv = aeCandidates[GC.getGameINLINE().getSorenRandNum((int)aeCandidates.size(), "FoundingVassal civilization candidate")];
		}
	}

	eLeader = eTagLeader;
	if (eLeader != NO_LEADER && (eLeader == GC.getDefineINT("BARBARIAN_LEADER") || isLeaderInGame(eLeader)))
	{
		eLeader = NO_LEADER;
	}

	if (eCiv == NO_CIVILIZATION)
	{
		CivLeaderArray aLeaders;
		CivLeaderArray::iterator it;
		CivilizationTypes eBestCiv = NO_CIVILIZATION;
		LeaderHeadTypes eBestLeader = NO_LEADER;

		iBestValue = -1;
		if (getSplitEmpireLeaders(aLeaders))
		{
			for (it = aLeaders.begin(); it != aLeaders.end(); ++it)
			{
				iValue = (1 + GC.getGameINLINE().getSorenRandNum(100, "FoundingVassal civilization"));

				if (GC.getCivilizationInfo(getCivilizationType()).getDerivativeCiv() == it->first)
				{
					iValue += 1000;
				}

				if (iValue > iBestValue)
				{
					iBestValue = iValue;
					eBestCiv = it->first;
					eBestLeader = it->second;
				}
			}
		}

		if (eBestCiv == NO_CIVILIZATION)
		{
			return false;
		}

		eCiv = eBestCiv;
		if (eLeader == NO_LEADER)
		{
			eLeader = eBestLeader;
		}
	}

	if (eLeader == NO_LEADER)
	{
		// A leader of the civilization (any leader with Lead Any Civ), then any leader, not used by a player
		for (iJ = 0; iJ < 2 && eLeader == NO_LEADER; iJ++)
		{
			iBestValue = 0;
			for (iI = 0; iI < GC.getNumLeaderHeadInfos(); iI++)
			{
				if (iI == GC.getDefineINT("BARBARIAN_LEADER") || isLeaderInGame((LeaderHeadTypes)iI))
				{
					continue;
				}

				// The leaders of the civilization first, also with Lead Any Civ (a vassal prince keeps its own leader);
				// then any leader that is not reserved for a civilization nobody can choose
				if ((iJ == 0) ? !GC.getCivilizationInfo(eCiv).isLeaders(iI) : isReservedLeader((LeaderHeadTypes)iI))
				{
					continue;
				}

				iValue = (1 + GC.getGameINLINE().getSorenRandNum(100, "FoundingVassal leader"));
				if (iValue > iBestValue)
				{
					iBestValue = iValue;
					eLeader = (LeaderHeadTypes)iI;
				}
			}
		}

		if (eLeader == NO_LEADER)
		{
			return false;
		}
	}

	return true;
}

// Added by Trait Workshop: a leader of no civilization a human or a random AI can choose (bPlayable and bAIPlayable both 0), such
// as the leaders of the civilizations that join by FoundingVassal or FoundingOverlord, and the barbarian leader. Lead Any
// Civ must not give them to other civilizations
bool CvPlayer::isReservedLeader(LeaderHeadTypes eLeader)
{
	int iI;

	if (eLeader == NO_LEADER)
	{
		return false;
	}

	for (iI = 0; iI < GC.getNumCivilizationInfos(); iI++)
	{
		const CvCivilizationInfo& kCiv = GC.getCivilizationInfo((CivilizationTypes)iI);
		if (kCiv.isLeaders(eLeader) && (kCiv.isPlayable() || kCiv.isAIPlayable()))
		{
			return false;
		}
	}

	return true;
}

// Added by Trait Workshop: set by initJoiningPlayer while the new player is made
static bool g_bJoiningPlayer = false;

// Added by Trait Workshop: with Lead Any Civ, the game (the exe) may give a random AI a reserved leader (isReservedLeader) that
// its civilization does not have. Called by CvPlayer::init before the leader is used: the leader becomes a random unused
// one, a leader of the civilization first. Humans keep the leader they chose (unless it has a StartLeader), and the AIs of initJoiningPlayer the one
// of the trait (g_bJoiningPlayer)
void CvPlayer::replaceReservedLeader()
{
	std::vector<LeaderHeadTypes> aeCandidates;
	LeaderHeadTypes eLeader;
	bool bUsed;
	int iI, iJ, iPass;

	if (g_bJoiningPlayer || !GC.getGameINLINE().isOption(GAMEOPTION_LEAD_ANY_CIV) || isBarbarian())
	{
		return;
	}

	// StartLeader of the leader (CvLeaderChange.cpp), also for a human
	if (replaceByStartLeader(!GC.getInitCore().getHuman(getID())) || GC.getInitCore().getHuman(getID()))
	{
		return;
	}

	eLeader = getLeaderType();

	if (eLeader == NO_LEADER || getCivilizationType() == NO_CIVILIZATION)
	{
		return;
	}

	if (GC.getCivilizationInfo(getCivilizationType()).isLeaders(eLeader) || !isReservedLeader(eLeader))
	{
		return;
	}

	for (iPass = 0; iPass < 2 && aeCandidates.empty(); iPass++)
	{
		for (iI = 0; iI < GC.getNumLeaderHeadInfos(); iI++)
		{
			if (isReservedLeader((LeaderHeadTypes)iI))
			{
				continue;
			}

			if (iPass == 0 && !GC.getCivilizationInfo(getCivilizationType()).isLeaders(iI))
			{
				continue;
			}

			bUsed = false;
			for (iJ = 0; iJ < MAX_PLAYERS; iJ++)
			{
				if (iJ != getID() && GC.getInitCore().getLeader((PlayerTypes)iJ) == iI && (GC.getInitCore().getSlotStatus((PlayerTypes)iJ) == SS_TAKEN || GC.getInitCore().getSlotStatus((PlayerTypes)iJ) == SS_COMPUTER))
				{
					bUsed = true;
					break;
				}
			}

			if (!bUsed)
			{
				aeCandidates.push_back((LeaderHeadTypes)iI);
			}
		}
	}

	if (aeCandidates.empty())
	{
		return;
	}

	eLeader = aeCandidates[GC.getGameINLINE().getSorenRandNum((int)aeCandidates.size(), "Replace reserved leader")];
	GC.getInitCore().setLeader(getID(), eLeader);
	GC.getInitCore().setLeaderName(getID(), GC.getLeaderHeadInfo(eLeader).getTextKeyWide());
}

// FoundingVassal and FoundingOverlord of the traits (added by Trait Workshop): adds the new AI to the game, with its starting gold.
// Its own FoundingVassal and FoundingOverlord (if its leader has them) do not work. The caller places it and gives the units
void CvPlayer::initJoiningPlayer(PlayerTypes eNewPlayer, CivilizationTypes eCiv, LeaderHeadTypes eLeader, HandicapTypes eAIHandicap)
{
	int iI;

	// Remove leftover culture of a recycled player (as CvPlayer::splitEmpire)
	for (iI = 0; iI < GC.getMapINLINE().numPlotsINLINE(); iI++)
	{
		GC.getMapINLINE().plotByIndexINLINE(iI)->setCulture(eNewPlayer, 0, false, false);
	}

	// The own difficulty of an AI (a recycled slot may keep the one of a human)
	GC.getInitCore().setHandicap(eNewPlayer, (HandicapTypes)GC.getDefineINT("STANDARD_HANDICAP"));
	g_bJoiningPlayer = true;	// replaceReservedLeader
	GC.getGameINLINE().addPlayer(eNewPlayer, eLeader, eCiv);
	g_bJoiningPlayer = false;
	GC.getInitCore().setLeaderName(eNewPlayer, GC.getLeaderHeadInfo(eLeader).getTextKeyWide());

	CvPlayer& kNewPlayer = GET_PLAYER(eNewPlayer);
	kNewPlayer.m_bFoundingVassalDone = true;
	kNewPlayer.m_bFoundingOverlordDone = true;
	kNewPlayer.m_eAIHandicap = eAIHandicap;
	kNewPlayer.initFreeState();	// the starting gold
}

// FoundingVassal/bVassalState, FoundingOverlord and PersonalUnion of the traits (added by Trait Workshop): the free techs of the
// start of the game (as CvGame::initFreeState) for a player that joins during the game: of the difficulty, the eras before
// the start era and the civilization
void CvPlayer::addStartingTechs()
{
	const CvGame& kGame = GC.getGameINLINE();
	CvTeam& kTeam = GET_TEAM(getTeam());
	bool bValid;
	int iI;

	for (iI = 0; iI < GC.getNumTechInfos(); iI++)
	{
		bValid = (GC.getHandicapInfo(kGame.getHandicapType()).isFreeTechs(iI) || (!isHuman() && GC.getHandicapInfo(getAIHandicapType()).isAIFreeTechs(iI)));
		bValid = bValid || kGame.isStartEraTech((TechTypes)iI);
		bValid = bValid || GC.getCivilizationInfo(getCivilizationType()).isCivilizationFreeTechs(iI);
		if (bValid && !kTeam.isHasTech((TechTypes)iI))
		{
			kTeam.setHasTech((TechTypes)iI, true, NO_PLAYER, false, false);
		}
	}
}

// FoundingVassal of the traits (added by Trait Workshop): when the player founds its first city, an AI civilization joins the game
// near it and joins its team (a permanent alliance, CvTeam::addTeam), with the settlers and the defenders of the start of
// the game. With bVassalState it keeps its own team and becomes a vassal by agreement, with this player as its parent: the rules
// of a colony of BtS (CvPlayer::splitEmpire), so it does not leave because of its power (CvTeamAI::AI_surrenderTrade).
// Once per player (m_bFoundingVassalDone), with the first trait that has FoundingVassal. Nothing happens when no player
// slot is free (MAX_CIV_PLAYERS), when no civilization or leader is left, when no plot is near the city, or with
// bVassalState when there are no vassals (No Vassal States, or this team is a vassal itself)
void CvPlayer::doFoundingVassal(CvCity* pCity)
{
	CvPlot* pFallbackPlot;
	CvPlot* pStartPlot;
	PlayerTypes eNewPlayer;
	CivilizationTypes eCiv;
	LeaderHeadTypes eLeader;
	TraitTypes eTrait;
	bool bVassalState;
	int iRange;
	int iI;

	if (m_bFoundingVassalDone || pCity == NULL || isBarbarian() || isMinorCiv())
	{
		return;
	}

	eTrait = findTraitWithFlag(&CvTraitInfo::isFoundingVassal);
	if (eTrait == NO_TRAIT)
	{
		return;
	}

	m_bFoundingVassalDone = true;

	CvTraitInfo& kTrait = GC.getTraitInfo(eTrait);
	iRange = std::max(1, kTrait.getFoundingVassalRange());
	bVassalState = kTrait.isFoundingVassalState();

	if (bVassalState && (GC.getGameINLINE().isOption(GAMEOPTION_NO_VASSAL_STATES) || GC.getGameINLINE().isNoNewVassals() || GET_TEAM(getTeam()).isAVassal()))
	{
		return;
	}

	pFallbackPlot = findFoundingVassalPlot(pCity, iRange, NO_PLAYER);
	if (pFallbackPlot == NULL)
	{
		return;
	}

	eNewPlayer = findJoiningPlayerSlot();
	if (eNewPlayer == NO_PLAYER)
	{
		return;
	}

	if (!chooseJoiningCivAndLeader((CivilizationTypes)kTrait.getFoundingVassalCivilization(), kTrait.getFoundingVassalCivilizationsVector(), (LeaderHeadTypes)kTrait.getFoundingVassalLeader(), eCiv, eLeader))
	{
		return;
	}

	initJoiningPlayer(eNewPlayer, eCiv, eLeader, (HandicapTypes)kTrait.getFoundingVassalHandicap());

	CvPlayer& kNewPlayer = GET_PLAYER(eNewPlayer);
	kNewPlayer.m_bFoundingVassal = !bVassalState;	// a member of the team by the trait

	pStartPlot = findFoundingVassalPlot(pCity, iRange, eNewPlayer);
	if (pStartPlot == NULL)
	{
		pStartPlot = pFallbackPlot;
	}
	kNewPlayer.setStartingPlot(pStartPlot, true);

	if (bVassalState)
	{
		// As a colony: this player is the parent, and the agreement is a saved deal (CvTeam::assignVassal, as in doFoundingOverlord)
		kNewPlayer.addStartingTechs();
		kNewPlayer.setParent(getID());
		GET_TEAM(getTeam()).meet(kNewPlayer.getTeam(), false);
		GET_TEAM(getTeam()).assignVassal(kNewPlayer.getTeam(), false);
	}
	else
	{
		// The permanent alliance: the new team joins the team of this player (techs, contacts, wars and the map are shared)
		GET_TEAM(getTeam()).addTeam(kNewPlayer.getTeam());
	}

	// The units, with the techs of its team: all the starting units of an AI at the difficulty of its AI modifiers (the free
	// units of the civilization, defenders, workers, explorers), as at the start of the game without Advanced Start
	kNewPlayer.addStartingUnits();

	// RandomBasicTraits of its leader (the random basic trait of a vassal of the Holy Roman Empire) at once, not at its next turn
	kNewPlayer.doRandomBasicTraits();

	// The message, to the players that know this team (as CvPlayer::splitEmpire)
	CvWString szMessage = gDLL->getText(bVassalState ? "TXT_KEY_MISC_FOUNDING_VASSAL_JOINED_STATE" : "TXT_KEY_MISC_FOUNDING_VASSAL_JOINED", GC.getLeaderHeadInfo(eLeader).getTextKeyWide(), GC.getCivilizationInfo(eCiv).getShortDescriptionKey(), getNameKey());
	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).isAlive())
		{
			if (GET_PLAYER((PlayerTypes)iI).getTeam() == getTeam() || GET_TEAM(GET_PLAYER((PlayerTypes)iI).getTeam()).isHasMet(getTeam()))
			{
				gDLL->getInterfaceIFace()->addMessage((PlayerTypes)iI, false, GC.getEVENT_MESSAGE_TIME(), szMessage, "AS2D_REVOLTEND", MESSAGE_TYPE_MAJOR_EVENT, ARTFILEMGR.getInterfaceArtInfo("INTERFACE_CITY_BAR_CAPITAL_TEXTURE")->getPath(), (ColorTypes)GC.getInfoTypeForString("COLOR_HIGHLIGHT_TEXT"), pStartPlot->getX_INLINE(), pStartPlot->getY_INLINE(), true, true);
			}
		}
	}
	GC.getGameINLINE().addReplayMessage(REPLAY_MESSAGE_MAJOR_EVENT, getID(), szMessage, pStartPlot->getX_INLINE(), pStartPlot->getY_INLINE(), (ColorTypes)GC.getInfoTypeForString("COLOR_HIGHLIGHT_TEXT"));

	GC.getGameINLINE().updateScore(true);
}

// FoundingOverlord of the traits (added by Trait Workshop): the first trait of the player with FoundingOverlord, or NO_TRAIT
static TraitTypes getFoundingOverlordTrait(const CvPlayer& kPlayer)
{
	int iI;

	for (iI = 0; iI < GC.getNumTraitInfos(); iI++)
	{
		if (GC.getTraitInfo((TraitTypes)iI).isFoundingOverlord() && kPlayer.hasTrait((TraitTypes)iI))
		{
			return (TraitTypes)iI;
		}
	}

	return NO_TRAIT;
}

// FoundingOverlord of the traits (added by Trait Workshop): the starting plot of the master. Land that is passable, not owned,
// without units and goody huts. Plots on other areas (continents) than the one of pCity with at least
// FoundingOverlord/iMinAreaPlots land plots come first when there are some (no small islands). Among those plots, the
// ones at least half as far from pCity as the farthest one are far enough, and the best of them is chosen: the farthest plot
// alone was often a poor polar island. With eNewPlayer the value is its AI_foundValue as a starting location (plots without
// a value are left out); with NO_PLAYER every plot has the same value and the farthest wins (a check that a plot exists,
// and the fallback)
CvPlot* CvPlayer::findFoundingOverlordPlot(const CvCity* pCity, PlayerTypes eNewPlayer) const
{
	std::vector<CvPlot*> apPlots;
	std::vector<int> aiValues;
	std::vector<int> aiDistances;
	std::vector<bool> abOtherArea;
	CvPlot* pLoopPlot;
	CvPlot* pBestPlot;
	TraitTypes eTrait;
	bool bOtherArea;
	bool bUseOtherArea;
	int iValue;
	int iDistance;
	int iMaxDistance;
	int iBestValue;
	int iBestDistance;
	int iMinAreaPlots;
	int iI;

	eTrait = getFoundingOverlordTrait(*this);
	iMinAreaPlots = ((eTrait != NO_TRAIT) ? GC.getTraitInfo(eTrait).getFoundingOverlordMinAreaPlots() : 0);
	bUseOtherArea = false;

	for (iI = 0; iI < GC.getMapINLINE().numPlotsINLINE(); iI++)
	{
		pLoopPlot = GC.getMapINLINE().plotByIndexINLINE(iI);

		if (pLoopPlot->isWater() || pLoopPlot->isImpassable() || pLoopPlot->isOwned() || pLoopPlot->getNumUnits() > 0 || pLoopPlot->isGoody())
		{
			continue;
		}

		if (eNewPlayer == NO_PLAYER)
		{
			iValue = 1;
		}
		else
		{
			iValue = GET_PLAYER(eNewPlayer).AI_foundValue(pLoopPlot->getX_INLINE(), pLoopPlot->getY_INLINE(), -1, true);
		}

		if (iValue <= 0)
		{
			continue;
		}

		bOtherArea = (pLoopPlot->area() != pCity->area() && pLoopPlot->area()->getNumTiles() >= iMinAreaPlots);
		bUseOtherArea = bUseOtherArea || bOtherArea;

		apPlots.push_back(pLoopPlot);
		aiValues.push_back(iValue);
		aiDistances.push_back(plotDistance(pCity->getX_INLINE(), pCity->getY_INLINE(), pLoopPlot->getX_INLINE(), pLoopPlot->getY_INLINE()));
		abOtherArea.push_back(bOtherArea);
	}

	// The farthest candidate of the chosen group (the big other areas, or all the plots when they have none)
	iMaxDistance = -1;
	for (iI = 0; iI < (int)apPlots.size(); iI++)
	{
		if (!bUseOtherArea || abOtherArea[iI])
		{
			iMaxDistance = std::max(iMaxDistance, aiDistances[iI]);
		}
	}

	if (iMaxDistance < 0)
	{
		return NULL;
	}

	pBestPlot = NULL;
	iBestValue = 0;
	iBestDistance = -1;

	for (iI = 0; iI < (int)apPlots.size(); iI++)
	{
		if ((bUseOtherArea && !abOtherArea[iI]) || aiDistances[iI] * 2 < iMaxDistance)
		{
			continue;
		}

		iValue = aiValues[iI];
		iDistance = aiDistances[iI];
		if (iValue > iBestValue || (iValue == iBestValue && iDistance > iBestDistance))
		{
			iBestValue = iValue;
			iBestDistance = iDistance;
			pBestPlot = apPlots[iI];
		}
	}

	return pBestPlot;
}

// FoundingOverlord of the traits (added by Trait Workshop): when the player founds its first city, an AI civilization joins the
// game far away and the player becomes its vassal by a vassal agreement (so the player can cancel it after the peace treaty
// length, as any vassal agreement). Once per player, with the first trait that has FoundingOverlord. Nothing happens with No
// Vassal States, when no player slot is free, when no civilization or leader is left, or when no plot is found
void CvPlayer::doFoundingOverlord(CvCity* pCity)
{
	CvPlot* pFallbackPlot;
	CvPlot* pStartPlot;
	PlayerTypes eNewPlayer;
	CivilizationTypes eCiv;
	LeaderHeadTypes eLeader;
	TraitTypes eTrait;
	TeamTypes eNewTeam;
	int iJ;

	if (m_bFoundingOverlordDone || pCity == NULL || isBarbarian() || isMinorCiv())
	{
		return;
	}

	eTrait = getFoundingOverlordTrait(*this);
	if (eTrait == NO_TRAIT)
	{
		return;
	}

	m_bFoundingOverlordDone = true;

	if (GC.getGameINLINE().isOption(GAMEOPTION_NO_VASSAL_STATES) || GC.getGameINLINE().isNoNewVassals() || GET_TEAM(getTeam()).isAVassal())
	{
		return;
	}

	CvTraitInfo& kTrait = GC.getTraitInfo(eTrait);

	pFallbackPlot = findFoundingOverlordPlot(pCity, NO_PLAYER);
	if (pFallbackPlot == NULL)
	{
		return;
	}

	eNewPlayer = findJoiningPlayerSlot();
	if (eNewPlayer == NO_PLAYER)
	{
		return;
	}

	if (!chooseJoiningCivAndLeader((CivilizationTypes)kTrait.getFoundingOverlordCivilization(), kTrait.getFoundingOverlordCivilizationsVector(), (LeaderHeadTypes)kTrait.getFoundingOverlordLeader(), eCiv, eLeader))
	{
		return;
	}

	initJoiningPlayer(eNewPlayer, eCiv, eLeader, (HandicapTypes)kTrait.getFoundingOverlordHandicap());

	CvPlayer& kNewPlayer = GET_PLAYER(eNewPlayer);
	eNewTeam = kNewPlayer.getTeam();

	kNewPlayer.addStartingTechs();

	pStartPlot = findFoundingOverlordPlot(pCity, eNewPlayer);
	if (pStartPlot == NULL)
	{
		pStartPlot = pFallbackPlot;
	}
	kNewPlayer.setStartingPlot(pStartPlot, true);

	GET_TEAM(getTeam()).meet(eNewTeam, false);

	// The units: all the starting units of an AI at the difficulty of its AI modifiers, as for FoundingVassal
	kNewPlayer.addStartingUnits();
	kNewPlayer.doRandomBasicTraits();

	// The vassal agreement, as for a colony (CvTeam::assignVassal: the vassal state and a saved deal that the vassal can cancel
	// after the peace treaty length; a deal made through implementDeal would fail the trade checks for a human vassal)
	GET_TEAM(eNewTeam).assignVassal(getTeam(), false);

	if (GET_TEAM(getTeam()).isVassal(eNewTeam))
	{
		m_eFoundingOverlord = eNewPlayer;
		m_iIndependenceState = 1;
	}

	// The message, to the players that know the new team
	CvWString szMessage = gDLL->getText("TXT_KEY_MISC_FOUNDING_OVERLORD_JOINED", GC.getLeaderHeadInfo(eLeader).getTextKeyWide(), GC.getCivilizationInfo(eCiv).getShortDescriptionKey(), getNameKey());
	for (iJ = 0; iJ < MAX_CIV_PLAYERS; iJ++)
	{
		if (GET_PLAYER((PlayerTypes)iJ).isAlive() && GET_TEAM(GET_PLAYER((PlayerTypes)iJ).getTeam()).isHasMet(eNewTeam))
		{
			gDLL->getInterfaceIFace()->addMessage((PlayerTypes)iJ, false, GC.getEVENT_MESSAGE_TIME(), szMessage, "AS2D_REVOLTEND", MESSAGE_TYPE_MAJOR_EVENT, ARTFILEMGR.getInterfaceArtInfo("INTERFACE_CITY_BAR_CAPITAL_TEXTURE")->getPath(), (ColorTypes)GC.getInfoTypeForString("COLOR_HIGHLIGHT_TEXT"), pStartPlot->getX_INLINE(), pStartPlot->getY_INLINE(), true, true);
		}
	}
	GC.getGameINLINE().addReplayMessage(REPLAY_MESSAGE_MAJOR_EVENT, getID(), szMessage, pStartPlot->getX_INLINE(), pStartPlot->getY_INLINE(), (ColorTypes)GC.getInfoTypeForString("COLOR_HIGHLIGHT_TEXT"));

	GC.getGameINLINE().updateScore(true);
}

PlayerTypes CvPlayer::getFoundingOverlord() const
{
	return m_eFoundingOverlord;
}

int CvPlayer::getIndependenceState() const
{
	return m_iIndependenceState;
}

// FoundingOverlord of the traits (added by Trait Workshop): any end of the vassal state (a cancelled agreement, a refused demand,
// a freed vassal) means the war of independence. The master declares war unless the war is already on. Called after a deal
// is cancelled and at the start of the turn of the player
void CvPlayer::checkIndependenceWar()
{
	if (m_iIndependenceState != 1 || m_eFoundingOverlord == NO_PLAYER || !isAlive())
	{
		return;
	}

	CvPlayer& kOverlord = GET_PLAYER(m_eFoundingOverlord);
	if (!kOverlord.isAlive())
	{
		m_iIndependenceState = 3;
		return;
	}

	TeamTypes eOverlordTeam = kOverlord.getTeam();
	if (GET_TEAM(getTeam()).isVassal(eOverlordTeam))
	{
		return;
	}

	if (GET_TEAM(getTeam()).isAtWar(eOverlordTeam))
	{
		startIndependenceWar(eOverlordTeam);
		return;
	}

	if (GC.getGameINLINE().isNoNewWars())
	{
		return;	// Law/bNoNewWars of the votes (CvLaws.cpp): the war comes when the law is repealed
	}

	GET_TEAM(eOverlordTeam).declareWar(getTeam(), false, WARPLAN_TOTAL);
}

// FoundingOverlord of the traits (added by Trait Workshop): the player, still the vassal of its master, may declare war on it (the
// war of independence, CvTeam::canChangeWarPeace) once it may cancel the vassal agreement: after the peace treaty length
// (CvDeal::isCancelable of the deal with TRADE_VASSAL). Without that deal (cancelled in another way) it may at once
bool CvPlayer::canDeclareIndependenceWar() const
{
	CvDeal* pLoopDeal;
	CLLNode<TradeData>* pNode;
	int iLoop;

	if (m_iIndependenceState != 1 || m_eFoundingOverlord == NO_PLAYER || !GET_PLAYER(m_eFoundingOverlord).isAlive())
	{
		return false;
	}

	if (GC.getGameINLINE().isNoNewWars())	// Law/bNoNewWars of the votes (CvLaws.cpp)
	{
		return false;
	}

	if (!GET_TEAM(getTeam()).isVassal(GET_PLAYER(m_eFoundingOverlord).getTeam()))
	{
		return false;
	}

	for (pLoopDeal = GC.getGameINLINE().firstDeal(&iLoop); pLoopDeal != NULL; pLoopDeal = GC.getGameINLINE().nextDeal(&iLoop))
	{
		if (!((pLoopDeal->getFirstPlayer() == getID() && pLoopDeal->getSecondPlayer() == m_eFoundingOverlord) || (pLoopDeal->getFirstPlayer() == m_eFoundingOverlord && pLoopDeal->getSecondPlayer() == getID())))
		{
			continue;
		}

		bool bVassalDeal = false;
		for (pNode = pLoopDeal->headFirstTradesNode(); pNode != NULL; pNode = pLoopDeal->nextFirstTradesNode(pNode))
		{
			bVassalDeal = bVassalDeal || (pNode->m_data.m_eItemType == TRADE_VASSAL);
		}
		for (pNode = pLoopDeal->headSecondTradesNode(); pNode != NULL; pNode = pLoopDeal->nextSecondTradesNode(pNode))
		{
			bVassalDeal = bVassalDeal || (pNode->m_data.m_eItemType == TRADE_VASSAL);
		}

		if (bVassalDeal)
		{
			return pLoopDeal->isCancelable(getID());
		}
	}

	return true;
}

// FoundingOverlord of the traits (added by Trait Workshop): a war between the team of the player and eOtherTeam began. When it is
// the master of FoundingOverlord and the player was its vassal, the war of independence begins
void CvPlayer::startIndependenceWar(TeamTypes eOtherTeam)
{
	if (m_iIndependenceState != 1 || m_eFoundingOverlord == NO_PLAYER || GET_PLAYER(m_eFoundingOverlord).getTeam() != eOtherTeam)
	{
		return;
	}

	m_iIndependenceState = 2;
	m_iIndependenceWarTurn = GC.getGameINLINE().getGameTurn();

	CvWString szMessage = gDLL->getText("TXT_KEY_MISC_INDEPENDENCE_WAR_BEGINS", GET_PLAYER(m_eFoundingOverlord).getCivilizationShortDescriptionKey());
	gDLL->getInterfaceIFace()->addMessage(getID(), isTurnActive(), GC.getEVENT_MESSAGE_TIME(), szMessage, "AS2D_DECLAREWAR", MESSAGE_TYPE_MAJOR_EVENT, NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_WARNING_TEXT"));
}

// FoundingOverlord of the traits (added by Trait Workshop): the war with eOtherTeam ends, by peace (CvTeam::makePeace, before the
// war success is reset) or because the master is destroyed (bEliminated, CvPlayer::setAlive). Once per player: the golden
// age of the result, in percent of the normal length (the values given to setIndependenceMaster, else the values of the first
// trait with FoundingOverlord)
// - the master destroyed while at war: iEliminateGoldenAgePercent
// - peace while the player holds a city it took from the master in this war (not one it founded): iCityGoldenAgePercent
// - peace while the war success of the team (CvTeamAI::AI_getWarSuccess) is higher than the one of the master: iPeaceGoldenAgePercent
// - otherwise no golden age
void CvPlayer::endIndependenceWar(TeamTypes eOtherTeam, bool bEliminated)
{
	CvCity* pLoopCity;
	TraitTypes eTrait;
	int iPercent;
	int iLoop;
	const char* szKey;

	if (m_eFoundingOverlord == NO_PLAYER || GET_PLAYER(m_eFoundingOverlord).getTeam() != eOtherTeam)
	{
		return;
	}

	if (m_iIndependenceState == 1 && bEliminated)
	{
		m_iIndependenceState = 3;	// the master is gone before any war of independence
		return;
	}

	if (m_iIndependenceState != 2)
	{
		return;
	}

	m_iIndependenceState = 3;

	eTrait = getFoundingOverlordTrait(*this);
	iPercent = 0;
	szKey = "TXT_KEY_MISC_INDEPENDENCE_NO_GOLDEN_AGE";

	if (bEliminated)
	{
		if (GET_TEAM(getTeam()).isAtWar(eOtherTeam))
		{
			iPercent = (m_iIndependenceEliminatePercent >= 0) ? m_iIndependenceEliminatePercent : ((eTrait != NO_TRAIT) ? GC.getTraitInfo(eTrait).getIndependenceEliminateGoldenAgePercent() : 0);
			szKey = "TXT_KEY_MISC_INDEPENDENCE_ELIMINATE";
		}
	}
	else
	{
		bool bHoldsCity = false;
		for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
		{
			if (pLoopCity->getPreviousOwner() == m_eFoundingOverlord && pLoopCity->getGameTurnAcquired() >= m_iIndependenceWarTurn && GET_PLAYER(pLoopCity->getOriginalOwner()).getTeam() != getTeam())
			{
				bHoldsCity = true;
				break;
			}
		}

		if (bHoldsCity)
		{
			iPercent = (m_iIndependenceCityPercent >= 0) ? m_iIndependenceCityPercent : ((eTrait != NO_TRAIT) ? GC.getTraitInfo(eTrait).getIndependenceCityGoldenAgePercent() : 0);
			szKey = "TXT_KEY_MISC_INDEPENDENCE_CITY";
		}
		else if (GET_TEAM(getTeam()).AI_getWarSuccess(eOtherTeam) > GET_TEAM(eOtherTeam).AI_getWarSuccess(getTeam()))
		{
			iPercent = (m_iIndependencePeacePercent >= 0) ? m_iIndependencePeacePercent : ((eTrait != NO_TRAIT) ? GC.getTraitInfo(eTrait).getIndependencePeaceGoldenAgePercent() : 0);
			szKey = "TXT_KEY_MISC_INDEPENDENCE_PEACE";
		}
	}

	if (iPercent <= 0)
	{
		szKey = "TXT_KEY_MISC_INDEPENDENCE_NO_GOLDEN_AGE";
	}

	CvWString szMessage = gDLL->getText(szKey, iPercent);
	gDLL->getInterfaceIFace()->addMessage(getID(), isTurnActive(), GC.getEVENT_MESSAGE_TIME(), szMessage, "AS2D_WELOVEKING", MESSAGE_TYPE_MAJOR_EVENT, NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_HIGHLIGHT_TEXT"));

	if (iPercent > 0)
	{
		changeGoldenAgeTurns(std::max(1, (getGoldenAgeLength() * iPercent) / 100));
	}
}

// The war of independence of Python (added by Trait Workshop, CyPlayer.setIndependenceMaster): eMaster, whose team this player's
// team is a vassal of, becomes the master of the war of independence, as the master made by FoundingOverlord: any end of the
// vassal state means the war of independence (checkIndependenceWar), an AI vassal prepares it (CvTeamAI::AI_doIndependenceWar)
// and the result gives a golden age (endIndependenceWar) of iPeacePercent, iCityPercent or iEliminatePercent of the normal
// length (-1: the value of the trait with FoundingOverlord, as before). It replaces the master of FoundingOverlord. Not during
// a war of independence. Returns whether it was set
bool CvPlayer::setIndependenceMaster(PlayerTypes eMaster, int iPeacePercent, int iCityPercent, int iEliminatePercent)
{
	if (!isAlive() || m_iIndependenceState == 2 || eMaster == NO_PLAYER || !GET_PLAYER(eMaster).isAlive())
	{
		return false;
	}

	TeamTypes eMasterTeam = GET_PLAYER(eMaster).getTeam();
	if (eMasterTeam == getTeam() || !GET_TEAM(getTeam()).isVassal(eMasterTeam))
	{
		return false;
	}

	m_eFoundingOverlord = eMaster;
	m_iIndependenceState = 1;
	m_iIndependenceWarTurn = -1;
	m_iIndependencePeacePercent = iPeacePercent;
	m_iIndependenceCityPercent = iCityPercent;
	m_iIndependenceEliminatePercent = iEliminatePercent;
	return true;
}

// The war of independence of Python (added by Trait Workshop, CyPlayer.declareIndependence): the vassal declares war on its master
// of the war of independence now, without waiting until it may cancel the vassal agreement (canDeclareIndependenceWar). The war
// cancels the agreement and begins the war of independence (CvTeam::declareWar, startIndependenceWar). Returns whether the
// war of independence began
bool CvPlayer::declareIndependence()
{
	if (!isAlive() || m_iIndependenceState != 1 || m_eFoundingOverlord == NO_PLAYER || !GET_PLAYER(m_eFoundingOverlord).isAlive())
	{
		return false;
	}

	TeamTypes eMasterTeam = GET_PLAYER(m_eFoundingOverlord).getTeam();
	if (!GET_TEAM(getTeam()).isVassal(eMasterTeam) || GET_TEAM(getTeam()).isAtWar(eMasterTeam) || GC.getGameINLINE().isNoNewWars())
	{
		return false;
	}

	GET_TEAM(getTeam()).declareWar(eMasterTeam, false, WARPLAN_TOTAL);
	return (m_iIndependenceState == 2);
}

// iTributeDemandTurns of the traits (added by Trait Workshop): the turns between two demands of resources by an AI master, scaled
// by the growth percent of the game speed (0 = no limit)
int CvPlayer::getTributeDemandTurns() const
{
	int iTurns = sumTraitValues(&CvTraitInfo::getTributeDemandTurns);

	if (iTurns > 0)
	{
		iTurns = std::max(1, (iTurns * GC.getGameSpeedInfo(GC.getGameINLINE().getGameSpeedType()).getGrowthPercent()) / 100);
	}

	return iTurns;
}

// An AI master does not demand a resource from this player now (CvPlayerAI::AI_doDiplo)
bool CvPlayer::isTributeDemandWaiting() const
{
	int iTurns = getTributeDemandTurns();

	return (iTurns > 0 && m_iLastTributeDemandTurn >= 0 && GC.getGameINLINE().getGameTurn() < m_iLastTributeDemandTurn + iTurns);
}

void CvPlayer::setTributeDemanded()
{
	m_iLastTributeDemandTurn = GC.getGameINLINE().getGameTurn();
}

// FoundingOverlord of the traits (added by Trait Workshop): a member of this team became the vassal of eMaster by it and may declare
// the war of independence now (CvPlayer::canDeclareIndependenceWar). A vassal can declare no other war
bool CvTeam::canDeclareIndependenceWar(TeamTypes eMaster) const
{
	int iI;

	if (!isVassal(eMaster))
	{
		return false;
	}

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).isAlive() && GET_PLAYER((PlayerTypes)iI).getTeam() == getID() && GET_PLAYER((PlayerTypes)iI).canDeclareIndependenceWar())
		{
			return true;
		}
	}

	return false;
}

// The former masters (added by Trait Workshop): this team was a vassal of eTeam and the vassal state has ended (CvTeam::setVassal).
// Kept after a new vassal state with the same team (isMasterOrFormerMaster counts both). Used by iFormerMasterCombatPercent
// of the promotions
bool CvTeam::isFormerMaster(TeamTypes eTeam) const
{
	FAssertMsg(eTeam >= 0, "eTeam is expected to be non-negative (invalid Index)");
	FAssertMsg(eTeam < MAX_TEAMS, "eTeam is expected to be within maximum bounds (invalid Index)");
	return m_abFormerMaster[eTeam];
}

bool CvTeam::isMasterOrFormerMaster(TeamTypes eTeam) const
{
	if (eTeam == NO_TEAM || eTeam == getID())
	{
		return false;
	}

	return (isVassal(eTeam) || isFormerMaster(eTeam));
}

// FoundingOverlord of the traits (added by Trait Workshop): an AI vassal that may declare the war of independence on its master
// (CvTeam::canDeclareIndependenceWar) prepares a total war once its power reaches the power of the master (both without
// vassals) and declares it after the preparation time of a total war in AI_doWar. It drops the plan when its power falls
// below 3/4 of the master's. AI_doWar does nothing else for a vassal
void CvTeamAI::AI_doIndependenceWar()
{
	int iI;

	for (iI = 0; iI < MAX_CIV_TEAMS; iI++)
	{
		TeamTypes eMaster = (TeamTypes)iI;

		if (!GET_TEAM(eMaster).isAlive() || !canDeclareIndependenceWar(eMaster))
		{
			continue;
		}

		int iOurPower = getPower(false);
		int iMasterPower = GET_TEAM(eMaster).getPower(false);

		if (AI_getWarPlan(eMaster) == NO_WARPLAN)
		{
			if (iOurPower >= iMasterPower)
			{
				AI_setWarPlan(eMaster, WARPLAN_PREPARING_TOTAL);
			}
		}
		else if (AI_getWarPlan(eMaster) == WARPLAN_PREPARING_TOTAL)
		{
			int iPrepareTurns = (10 * (50 + GC.getGameSpeedInfo(GC.getGameINLINE().getGameSpeedType()).getTrainPercent())) / 150;

			if (4 * iOurPower < 3 * iMasterPower)
			{
				AI_setWarPlan(eMaster, NO_WARPLAN);
			}
			else if (AI_getWarPlanStateCounter(eMaster) > iPrepareTurns)
			{
				declareWar(eMaster, true, WARPLAN_TOTAL);
			}
		}
	}
}
