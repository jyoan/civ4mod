// CvExcommunication.cpp (added by Trait Workshop)
//
// Excommunication and crusades (Excommunication and Crusade of the votes, Excommunication of the traits): the vote passes
// against a player (CvPlayer::excommunicate, CvPlayer::startCrusade), the excommunication and its effects (unhappiness,
// the ban on trade, the attitude) wear off over the turns, and the crusaders have a promotion and traits while the crusade
// lasts. Python can excommunicate, lift an excommunication and start a crusade without a vote (CyPlayer).
//
// At the end: the parts of the votes of CvGame, of handleDiploEvent and of CvTeam::canChangeWarPeace.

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
#include "CvGame.h"
#include "CvMapGenerator.h"
#include "CvReplayMessage.h"
#include "CvReplayInfo.h"
#include <set>
#include "CvMessageControl.h"
#include "CvCity.h"
#include "CvUnit.h"
#include "FVariableSystem.h"

// Excommunication/AttitudeThreshold of the traits (added by Trait Workshop): the best (most lenient) one of the traits.
// NO_ATTITUDE: the player cannot excommunicate
AttitudeTypes CvPlayer::getExcommunicationAttitude() const
{
	int iBest = NO_ATTITUDE;
	int iI;

	if (getLeaderType() == NO_LEADER)
	{
		return NO_ATTITUDE;
	}

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		iBest = std::max(iBest, GC.getTraitInfo(aeTraits[iI]).getExcommunicationAttitude());
	}

	return (AttitudeTypes)iBest;
}

// Excommunication (added by Trait Workshop): eTarget is another living civilization of another team that this team has met, both
// have the same state religion, and the attitude of this player toward eTarget (getExcommunicationJudgeAttitude) is the
// threshold or worse. When the
// player is human, the demands of AI players on it are remembered as MEMORY_MADE_DEMAND (CvPlayer::handleDiploEvent)
bool CvPlayer::canExcommunicate(PlayerTypes eTarget) const
{
	AttitudeTypes eThreshold = getExcommunicationAttitude();

	if (eThreshold == NO_ATTITUDE || eTarget == NO_PLAYER || eTarget == getID())
	{
		return false;
	}

	const CvPlayerAI& kTarget = GET_PLAYER(eTarget);

	if (!isAlive() || !kTarget.isAlive() || kTarget.isBarbarian() || kTarget.isMinorCiv() || kTarget.getTeam() == getTeam())
	{
		return false;
	}

	if (!GET_TEAM(getTeam()).isHasMet(kTarget.getTeam()))
	{
		return false;
	}

	// Not again while it is excommunicated
	if (kTarget.getExcommunicationReligion() != NO_RELIGION)
	{
		return false;
	}

	if (getStateReligion() == NO_RELIGION || kTarget.getStateReligion() != getStateReligion())
	{
		return false;
	}

	return (getExcommunicationJudgeAttitude(eTarget) <= eThreshold);
}

// Excommunication (added by Trait Workshop): the attitude that decides it. An AI player: its usual attitude toward eTarget. A human
// player: only its memories of eTarget (CvPlayerAI::AI_getMemoryAttitude, with the values of its own leader), so that it
// starts at cautious with every civilization and only what eTarget did moves it
AttitudeTypes CvPlayer::getExcommunicationJudgeAttitude(PlayerTypes eTarget) const
{
	const CvPlayerAI& kThis = GET_PLAYER(getID());
	int iValue = 0;
	int iI;

	if (!isHuman())
	{
		return kThis.AI_getAttitude(eTarget);
	}

	for (iI = 0; iI < NUM_MEMORY_TYPES; iI++)
	{
		iValue += kThis.AI_getMemoryAttitude(eTarget, (MemoryTypes)iI);
	}

	return CvPlayerAI::AI_getAttitudeFromValue(range(iValue, -100, 100));
}

// Excommunication (added by Trait Workshop): the vote eVote (CvVoteInfo::isExcommunicate) of eVoteSource passed against this player.
// Anarchy, unhappiness in the cities with the religion of the vote source, attitude of the players with that state
// religion, the voting members stop trading with this team. The players of the team of the secretary general with the
// trait forget the demands of this player (MEMORY_MADE_DEMAND): it has paid for them
void CvPlayer::excommunicate(VoteTypes eVote, VoteSourceTypes eVoteSource, bool bMessage)
{
	const CvVoteInfo& kVote = GC.getVoteInfo(eVote);
	TeamTypes eSecretaryGeneral = GC.getGameINLINE().getSecretaryGeneral(eVoteSource);
	ReligionTypes eReligion = GC.getGameINLINE().getVoteSourceReligion(eVoteSource);
	int iAnarchyPercent = GC.getGameSpeedInfo(GC.getGameINLINE().getGameSpeedType()).getAnarchyPercent();
	int iTurns;
	int iI;

	if (eReligion == NO_RELIGION)
	{
		eReligion = getStateReligion();
	}

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		CvPlayerAI& kLoopPlayer = GET_PLAYER((PlayerTypes)iI);
		if (!kLoopPlayer.isAlive() || iI == getID())
		{
			continue;
		}

		if (kLoopPlayer.getTeam() == eSecretaryGeneral && kLoopPlayer.getExcommunicationAttitude() != NO_ATTITUDE)
		{
			kLoopPlayer.AI_changeMemoryCount(getID(), MEMORY_MADE_DEMAND, -kLoopPlayer.AI_getMemoryCount(getID(), MEMORY_MADE_DEMAND));
		}

	}

	// bStopTrading: unlike stopTradingWithTeam (bForceNoTrade), also the deals signed less than PEACE_TREATY_LENGTH turns
	// ago (open borders...). Not the peace deals nor the deals a vassal cannot cancel
	if (kVote.isExcommunicationStopTrading())
	{
		CvDeal* pLoopDeal;
		int iLoop;

		for (pLoopDeal = GC.getGameINLINE().firstDeal(&iLoop); pLoopDeal != NULL; pLoopDeal = GC.getGameINLINE().nextDeal(&iLoop))
		{
			PlayerTypes eOther;
			if (GET_PLAYER(pLoopDeal->getFirstPlayer()).getTeam() == getTeam())
			{
				eOther = pLoopDeal->getSecondPlayer();
			}
			else if (GET_PLAYER(pLoopDeal->getSecondPlayer()).getTeam() == getTeam())
			{
				eOther = pLoopDeal->getFirstPlayer();
			}
			else
			{
				continue;
			}

			if (GET_PLAYER(eOther).getTeam() == getTeam() || !GET_PLAYER(eOther).isVotingMember(eVoteSource) || pLoopDeal->isPeaceDeal())
			{
				continue;
			}

			if (pLoopDeal->isUncancelableVassalDeal(eOther) || pLoopDeal->isUncancelableVassalDeal(getID()))
			{
				continue;
			}

			pLoopDeal->kill();
		}
	}

	// rounded up, so that 2 turns stay 2 on the quick speed (67%)
	iTurns = (kVote.getExcommunicationAnarchyTurns() * iAnarchyPercent + 99) / 100;
	if (iTurns > 0)
	{
		changeAnarchyTurns(iTurns);
	}

	// Without a religion (only from Python: CyPlayer.excommunicate without the Apostolic Palace and a state religion) the
	// unhappiness and the attitude are not changed, so that an excommunication from another religion is kept
	if (eReligion != NO_RELIGION && (kVote.getExcommunicationUnhappiness() != 0 || kVote.getExcommunicationAttitudeChange() != 0))
	{
		if (m_eExcommunicationReligion != eReligion)
		{
			m_iExcommunicationUnhappiness = 0;
			m_iExcommunicationAttitude = 0;
		}
		m_eExcommunicationReligion = eReligion;
		m_eExcommunicationVote = eVote;
		m_eExcommunicationVoteSource = eVoteSource;
		m_iExcommunicationUnhappiness += kVote.getExcommunicationUnhappiness();
		m_iExcommunicationAttitude += kVote.getExcommunicationAttitudeChange();
		m_iExcommunicationDecayTurns = (kVote.getExcommunicationDecayTurns() > 0) ? std::max(1, (kVote.getExcommunicationDecayTurns() * iAnarchyPercent) / 100) : 0;
		m_iExcommunicationDecayTimer = m_iExcommunicationDecayTurns;
		AI_makeAssignWorkDirty();
	}

	// bMessage: from Python (CyPlayer.excommunicate), where no vote result tells the player
	if (bMessage && isAlive())
	{
		CvWString szBuffer = (eReligion != NO_RELIGION) ? gDLL->getText("TXT_KEY_MISC_EXCOMMUNICATED", GC.getReligionInfo(eReligion).getTextKeyWide()) : gDLL->getText("TXT_KEY_MISC_EXCOMMUNICATED_NO_RELIGION");
		gDLL->getInterfaceIFace()->addMessage(getID(), false, GC.getEVENT_MESSAGE_TIME(), szBuffer, "AS2D_DECLAREWAR", MESSAGE_TYPE_MAJOR_EVENT, NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_WARNING_TEXT"));
	}
}

// Excommunication (added by Trait Workshop): the excommunication of this player ends at once (CyPlayer.liftExcommunication):
// no unhappiness, attitude, ban on trade or vote of 0 any more. The anarchy and the deals that were cancelled stay. The
// player gets a message. Returns false if it was not excommunicated
bool CvPlayer::liftExcommunication()
{
	ReligionTypes eReligion = m_eExcommunicationReligion;

	if (eReligion == NO_RELIGION)
	{
		return false;
	}

	m_eExcommunicationReligion = NO_RELIGION;
	m_iExcommunicationUnhappiness = 0;
	m_iExcommunicationAttitude = 0;
	m_iExcommunicationDecayTurns = 0;
	m_iExcommunicationDecayTimer = 0;
	m_eExcommunicationVote = NO_VOTE;
	m_eExcommunicationVoteSource = NO_VOTESOURCE;
	AI_makeAssignWorkDirty();

	if (isAlive())
	{
		CvWString szBuffer = gDLL->getText("TXT_KEY_MISC_EXCOMMUNICATION_LIFTED", GC.getReligionInfo(eReligion).getTextKeyWide());
		gDLL->getInterfaceIFace()->addMessage(getID(), false, GC.getEVENT_MESSAGE_TIME(), szBuffer, "AS2D_WELOVEKING", MESSAGE_TYPE_MAJOR_EVENT, NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_HIGHLIGHT_TEXT"));
	}

	return true;
}

// Excommunication (added by Trait Workshop): every m_iExcommunicationDecayTurns turns, the unhappiness and the attitude move 1
// toward 0. When both are 0, the excommunication is over
void CvPlayer::doExcommunicationDecay()
{
	if (m_eExcommunicationReligion == NO_RELIGION)
	{
		return;
	}

	if (m_iExcommunicationDecayTurns > 0)
	{
		m_iExcommunicationDecayTimer--;
		if (m_iExcommunicationDecayTimer <= 0)
		{
			m_iExcommunicationDecayTimer = m_iExcommunicationDecayTurns;
			if (m_iExcommunicationUnhappiness != 0)
			{
				m_iExcommunicationUnhappiness += (m_iExcommunicationUnhappiness > 0) ? -1 : 1;
				AI_makeAssignWorkDirty();
			}
			if (m_iExcommunicationAttitude != 0)
			{
				m_iExcommunicationAttitude += (m_iExcommunicationAttitude > 0) ? -1 : 1;
			}
		}
	}

	if (m_iExcommunicationUnhappiness == 0 && m_iExcommunicationAttitude == 0)
	{
		m_eExcommunicationReligion = NO_RELIGION;
	}
}

// Excommunication (added by Trait Workshop): the religion this player is excommunicated from, NO_RELIGION if none
ReligionTypes CvPlayer::getExcommunicationReligion() const
{
	return m_eExcommunicationReligion;
}

// Excommunication (added by Trait Workshop): the unhappiness in each city of this player with the religion
int CvPlayer::getExcommunicationUnhappiness() const
{
	return (m_eExcommunicationReligion != NO_RELIGION) ? m_iExcommunicationUnhappiness : 0;
}

// Excommunication (added by Trait Workshop): the attitude of eFromPlayer toward this player, if eFromPlayer has the religion as
// its state religion and is of another team (CvPlayerAI::AI_getAttitudeVal)
int CvPlayer::getExcommunicatedAttitude(PlayerTypes eFromPlayer) const
{
	if (m_eExcommunicationReligion == NO_RELIGION || eFromPlayer == NO_PLAYER)
	{
		return 0;
	}

	if (GET_PLAYER(eFromPlayer).getTeam() == getTeam() || GET_PLAYER(eFromPlayer).getStateReligion() != m_eExcommunicationReligion)
	{
		return 0;
	}

	return m_iExcommunicationAttitude;
}

// Excommunication (added by Trait Workshop): this player is excommunicated by eVoteSource now, so it has no votes there (getVotes)
bool CvPlayer::isExcommunicated(VoteSourceTypes eVoteSource) const
{
	return (m_eExcommunicationReligion != NO_RELIGION && eVoteSource != NO_VOTESOURCE && m_eExcommunicationVoteSource == eVoteSource);
}

// Excommunication (added by Trait Workshop): no new deals between this player and eOther (canTradeItem), because one of them is
// excommunicated by a vote with bStopTrading and the other is a voting member of its vote source, of another team
bool CvPlayer::isExcommunicationTradeBanned(PlayerTypes eOther) const
{
	int iPass;

	if (eOther == NO_PLAYER || GET_PLAYER(eOther).getTeam() == getTeam())
	{
		return false;
	}

	for (iPass = 0; iPass < 2; iPass++)
	{
		const CvPlayer& kExcommunicated = GET_PLAYER((iPass == 0) ? getID() : eOther);
		const CvPlayer& kMember = GET_PLAYER((iPass == 0) ? eOther : getID());

		if (kExcommunicated.m_eExcommunicationReligion == NO_RELIGION || kExcommunicated.m_eExcommunicationVote == NO_VOTE ||
			kExcommunicated.m_eExcommunicationVoteSource == NO_VOTESOURCE)
		{
			continue;
		}

		if (GC.getVoteInfo(kExcommunicated.m_eExcommunicationVote).isExcommunicationStopTrading() &&
			kMember.isVotingMember(kExcommunicated.m_eExcommunicationVoteSource))
		{
			return true;
		}
	}

	return false;
}

// Excommunication (added by Trait Workshop): the turns until the unhappiness and the attitude are back to 0 (doExcommunicationDecay).
// -1: not excommunicated, or it never decays
int CvPlayer::getExcommunicationTurnsLeft() const
{
	int iSteps;

	if (m_eExcommunicationReligion == NO_RELIGION || m_iExcommunicationDecayTurns <= 0)
	{
		return -1;
	}

	iSteps = std::max(abs(m_iExcommunicationUnhappiness), abs(m_iExcommunicationAttitude));
	if (iSteps <= 0)
	{
		return -1;
	}

	return (iSteps - 1) * m_iExcommunicationDecayTurns + std::max(1, m_iExcommunicationDecayTimer);
}

// Crusade/CrusaderTraits and TargetTraits (added by Trait Workshop): ePlayer gains (iChange 1) or loses (-1) the traits of the
// crusade eVote, as a crusader or as the player the crusade is against (bTarget). The traits are counted (changeFreeTraitCount),
// so a trait the player has from elsewhere stays
static void changeCrusadeTraits(VoteTypes eVote, PlayerTypes ePlayer, bool bTarget, int iChange)
{
	const CvVoteInfo& kVote = GC.getVoteInfo(eVote);
	int iNum = bTarget ? kVote.getNumCrusadeTargetTraits() : kVote.getNumCrusaderTraits();
	int iI;

	for (iI = 0; iI < iNum; iI++)
	{
		TraitTypes eTrait = (TraitTypes)(bTarget ? kVote.getCrusadeTargetTraits(iI) : kVote.getCrusaderTraits(iI));
		if (eTrait != NO_TRAIT)
		{
			GET_PLAYER(ePlayer).changeFreeTraitCount(eTrait, iChange);
		}
	}
}

// Crusade (added by Trait Workshop): the vote kData (CvVoteInfo::isCrusade) passed against this player. The voting members that
// did not defy it (PLAYER_VOTE_NEVER) join it (beginCrusade, which declares their wars); the other voting members remember
// each defier as MEMORY_DENIED_JOIN_WAR, Crusade/iDefyMemoryCount times (humans too: the excommunication judges them by their
// memories). The religion of the crusade is the religion of the vote source
void CvPlayer::startCrusade(const VoteTriggeredData& kData)
{
	const CvVoteInfo& kVote = GC.getVoteInfo(kData.kVoteOption.eVote);
	bool abCandidate[MAX_CIV_PLAYERS];
	int iI;
	int iJ;

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		abCandidate[iI] = false;

		CvPlayerAI& kLoopPlayer = GET_PLAYER((PlayerTypes)iI);
		if (!kLoopPlayer.isAlive() || kLoopPlayer.getTeam() == getTeam() || !kLoopPlayer.isVotingMember(kData.eVoteSource))
		{
			continue;
		}

		if (GC.getGameINLINE().getPlayerVote((PlayerTypes)iI, kData.getID()) == PLAYER_VOTE_NEVER)
		{
			if (kVote.getCrusadeDefyMemoryCount() != 0)
			{
				for (iJ = 0; iJ < MAX_CIV_PLAYERS; iJ++)
				{
					CvPlayerAI& kJudge = GET_PLAYER((PlayerTypes)iJ);
					if (kJudge.isAlive() && kJudge.isVotingMember(kData.eVoteSource) && kJudge.getTeam() != kLoopPlayer.getTeam() && kJudge.getTeam() != getTeam())
					{
						kJudge.AI_changeMemoryCount((PlayerTypes)iI, MEMORY_DENIED_JOIN_WAR, kVote.getCrusadeDefyMemoryCount());
					}
				}
			}
			continue;
		}

		abCandidate[iI] = true;
	}

	beginCrusade(kData.kVoteOption.eVote, kData.eVoteSource, GC.getGameINLINE().getVoteSourceReligion(kData.eVoteSource), abCandidate, true, kVote.getCrusadeTurns());
}

// Crusade (added by Trait Workshop): a crusade of eVote against this player without a vote (CyPlayer.startCrusade, for the
// hooks). The candidates are eLeader, the voting members of eVoteSource, the players with eReligion as their state religion
// and, with bAtWar, the players at war with this player (NO_PLAYER, NO_VOTESOURCE, NO_RELIGION: none of them). The religion of
// the crusade is eReligion, or the religion of eVoteSource without it. iTurns -1 is Crusade/iTurns of the vote. With
// bCheckCooldown nothing happens while the Crusade/iCooldownTurns of an earlier crusade against this player run. The message
// szMessageKey (%s1 the civilization of this player; TXT_KEY_MISC_CRUSADE_BEGINS when empty) goes to this player and the
// crusaders. Returns whether the crusade began
bool CvPlayer::startCrusade(VoteTypes eVote, PlayerTypes eLeader, VoteSourceTypes eVoteSource, ReligionTypes eReligion, bool bAtWar, bool bDeclareWar, int iTurns, bool bCheckCooldown, const char* szMessageKey)
{
	bool abCandidate[MAX_CIV_PLAYERS];
	CvWString szBuffer;
	int iI;

	if (!isAlive() || eVote == NO_VOTE || !GC.getVoteInfo(eVote).isCrusade())
	{
		return false;
	}

	if (bCheckCooldown && m_iCrusadeCooldown > 0)
	{
		return false;
	}

	if (eReligion == NO_RELIGION && eVoteSource != NO_VOTESOURCE)
	{
		eReligion = GC.getGameINLINE().getVoteSourceReligion(eVoteSource);
	}

	if (iTurns < 0)
	{
		iTurns = GC.getVoteInfo(eVote).getCrusadeTurns();
	}

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		const CvPlayer& kLoopPlayer = GET_PLAYER((PlayerTypes)iI);

		abCandidate[iI] = (iI == eLeader);
		abCandidate[iI] = abCandidate[iI] || (eVoteSource != NO_VOTESOURCE && kLoopPlayer.isVotingMember(eVoteSource));
		abCandidate[iI] = abCandidate[iI] || (eReligion != NO_RELIGION && kLoopPlayer.getStateReligion() == eReligion);
		abCandidate[iI] = abCandidate[iI] || (bAtWar && kLoopPlayer.isAlive() && atWar(kLoopPlayer.getTeam(), getTeam()));
	}

	if (!beginCrusade(eVote, eVoteSource, eReligion, abCandidate, bDeclareWar, iTurns))
	{
		return false;
	}

	szBuffer = gDLL->getText((szMessageKey != NULL && szMessageKey[0] != '\0') ? szMessageKey : "TXT_KEY_MISC_CRUSADE_BEGINS", getCivilizationShortDescriptionKey());
	gDLL->getInterfaceIFace()->addMessage(getID(), false, GC.getEVENT_MESSAGE_TIME(), szBuffer, "AS2D_DECLAREWAR", MESSAGE_TYPE_MAJOR_EVENT, NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_WARNING_TEXT"));
	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		if (m_abCrusader[iI] && GET_PLAYER((PlayerTypes)iI).isAlive())
		{
			gDLL->getInterfaceIFace()->addMessage((PlayerTypes)iI, false, GC.getEVENT_MESSAGE_TIME(), szBuffer, "AS2D_DECLAREWAR", MESSAGE_TYPE_MAJOR_EVENT, NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_HIGHLIGHT_TEXT"));
		}
	}

	return true;
}

// Crusade (added by Trait Workshop): a crusade of eVote against this player, from a vote (startCrusade with the vote data) or
// from Python. Each candidate of abCandidates (one for each civ player) declares war on this player when bDeclareWar and
// when it can (not the team of the secretary general of eVoteSource with Crusade/bSecretaryGeneralNoWar); the candidates at
// war with this player then are the crusaders. The crusade lasts iTurns turns (times iAnarchyPercent of the game speed):
// the promotion and the traits of the crusaders, the traits of this player, the attitude and no peace (doCrusade,
// endCrusade). With iTurns 0 the crusaders only declare war. eReligion is the religion of the crusade (Crusade/bEndOnConversion).
// An earlier crusade against this player ends first. Returns whether the crusade began
bool CvPlayer::beginCrusade(VoteTypes eVote, VoteSourceTypes eVoteSource, ReligionTypes eReligion, const bool* abCandidates, bool bDeclareWar, int iTurns)
{
	const CvVoteInfo& kVote = GC.getVoteInfo(eVote);
	int iAnarchyPercent = GC.getGameSpeedInfo(GC.getGameINLINE().getGameSpeedType()).getAnarchyPercent();
	TeamTypes eNoWarTeam = NO_TEAM;
	int iI;

	if (m_eCrusadeVote != NO_VOTE)
	{
		endCrusade();
	}

	if (kVote.isCrusadeSecretaryGeneralNoWar() && eVoteSource != NO_VOTESOURCE)
	{
		eNoWarTeam = GC.getGameINLINE().getSecretaryGeneral(eVoteSource);
	}

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		m_abCrusader[iI] = false;
	}

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		CvPlayerAI& kLoopPlayer = GET_PLAYER((PlayerTypes)iI);
		if (!abCandidates[iI] || !kLoopPlayer.isAlive() || kLoopPlayer.getTeam() == getTeam())
		{
			continue;
		}

		CvTeam& kLoopTeam = GET_TEAM(kLoopPlayer.getTeam());
		if (bDeclareWar && kLoopPlayer.getTeam() != eNoWarTeam && !kLoopTeam.isAtWar(getTeam()) && kLoopTeam.canDeclareWar(getTeam()))
		{
			kLoopTeam.declareWar(getTeam(), false, WARPLAN_DOGPILE);
		}

		m_abCrusader[iI] = kLoopTeam.isAtWar(getTeam());
	}

	if (iTurns <= 0 || !isAlive())
	{
		for (iI = 0; iI < MAX_PLAYERS; iI++)
		{
			m_abCrusader[iI] = false;
		}
		return false;
	}

	m_eCrusadeVote = eVote;
	m_iCrusadeTurns = std::max(1, (iTurns * iAnarchyPercent) / 100);
	m_eCrusadeReligion = eReligion;

	changeCrusadeTraits(eVote, getID(), true, 1);
	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		if (m_abCrusader[iI])
		{
			if (kVote.getCrusadePromotion() != NO_PROMOTION)
			{
				GET_PLAYER((PlayerTypes)iI).setCrusadePromotion((PromotionTypes)kVote.getCrusadePromotion(), true);
			}
			changeCrusadeTraits(eVote, (PlayerTypes)iI, false, 1);
		}
	}

	return true;
}

// Crusade (added by Trait Workshop): the crusade against this player is over. The crusaders lose the promotion unless another
// crusade gives it to them, and the traits of the crusade (Crusade/CrusaderTraits, TargetTraits). The state is cleared before
// the traits change, because a hook of a trait may start another crusade
void CvPlayer::endCrusade()
{
	VoteTypes eVote = m_eCrusadeVote;
	PromotionTypes ePromotion;
	CvWString szBuffer;
	bool abCrusader[MAX_PLAYERS];
	int iI;

	if (eVote == NO_VOTE)
	{
		return;
	}

	ePromotion = (PromotionTypes)GC.getVoteInfo(eVote).getCrusadePromotion();
	m_eCrusadeVote = NO_VOTE;
	m_iCrusadeTurns = 0;
	m_eCrusadeReligion = NO_RELIGION;
	m_iCrusadeCooldown = (GC.getVoteInfo(eVote).getCrusadeCooldownTurns() * GC.getGameSpeedInfo(GC.getGameINLINE().getGameSpeedType()).getAnarchyPercent()) / 100;
	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		abCrusader[iI] = m_abCrusader[iI];
		m_abCrusader[iI] = false;
	}

	szBuffer = gDLL->getText("TXT_KEY_MISC_CRUSADE_OVER", getCivilizationShortDescriptionKey());

	changeCrusadeTraits(eVote, getID(), true, -1);
	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		if (!abCrusader[iI])
		{
			continue;
		}

		CvPlayer& kCrusader = GET_PLAYER((PlayerTypes)iI);
		if (ePromotion != NO_PROMOTION && !kCrusader.hasCrusadePromotion(ePromotion))
		{
			kCrusader.setCrusadePromotion(ePromotion, false);
		}
		changeCrusadeTraits(eVote, (PlayerTypes)iI, false, -1);

		if (kCrusader.isAlive())
		{
			gDLL->getInterfaceIFace()->addMessage((PlayerTypes)iI, false, GC.getEVENT_MESSAGE_TIME(), szBuffer, "AS2D_NEW_ERA", MESSAGE_TYPE_MAJOR_EVENT, NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_HIGHLIGHT_TEXT"));
		}
	}

	if (isAlive())
	{
		gDLL->getInterfaceIFace()->addMessage(getID(), false, GC.getEVENT_MESSAGE_TIME(), szBuffer, "AS2D_NEW_ERA", MESSAGE_TYPE_MAJOR_EVENT, NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_HIGHLIGHT_TEXT"));
	}
}

// Crusade (added by Trait Workshop), every turn for every player (CvGame::doTurn, also for the dead ones): a crusader no longer at
// war with this player leaves the crusade (and loses its traits); the crusade ends after its turns, when this player is dead,
// or with Crusade/bEndOnConversion when this player has the religion of the crusade as its state religion
void CvPlayer::doCrusade()
{
	VoteTypes eVote = m_eCrusadeVote;
	PromotionTypes ePromotion;
	int iI;

	if (m_eCrusadeVote == NO_VOTE)
	{
		// Crusade/iCooldownTurns: the turns until a new crusade against this player
		if (m_iCrusadeCooldown > 0)
		{
			m_iCrusadeCooldown--;
		}
		return;
	}

	if (!isAlive())
	{
		endCrusade();
		return;
	}

	ePromotion = (PromotionTypes)GC.getVoteInfo(m_eCrusadeVote).getCrusadePromotion();

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		if (m_abCrusader[iI] && (!GET_PLAYER((PlayerTypes)iI).isAlive() || !atWar(GET_PLAYER((PlayerTypes)iI).getTeam(), getTeam())))
		{
			m_abCrusader[iI] = false;
			if (ePromotion != NO_PROMOTION && !GET_PLAYER((PlayerTypes)iI).hasCrusadePromotion(ePromotion))
			{
				GET_PLAYER((PlayerTypes)iI).setCrusadePromotion(ePromotion, false);
			}
			changeCrusadeTraits(eVote, (PlayerTypes)iI, false, -1);
			if (m_eCrusadeVote != eVote)
			{
				return;	// a hook of a lost trait changed the crusade
			}
		}
	}

	if (GC.getVoteInfo(eVote).isCrusadeEndOnConversion() && m_eCrusadeReligion != NO_RELIGION && getStateReligion() == m_eCrusadeReligion)
	{
		endCrusade();
		return;
	}

	m_iCrusadeTurns--;
	if (m_iCrusadeTurns <= 0)
	{
		endCrusade();
	}
}

// Crusade (added by Trait Workshop): the crusade vote against this player, NO_VOTE if none
VoteTypes CvPlayer::getCrusadeVote() const
{
	return m_eCrusadeVote;
}

// Crusade (added by Trait Workshop): the religion of the crusade against this player (Crusade/bEndOnConversion), NO_RELIGION if
// none
ReligionTypes CvPlayer::getCrusadeReligion() const
{
	return m_eCrusadeReligion;
}

// Crusade/iCooldownTurns (added by Trait Workshop): the turns left until a new crusade against this player can be voted
int CvPlayer::getCrusadeCooldown() const
{
	return m_iCrusadeCooldown;
}

// Crusade (added by Trait Workshop): the turns left of the crusade against this player
int CvPlayer::getCrusadeTurns() const
{
	return m_iCrusadeTurns;
}

// Crusade (added by Trait Workshop): ePlayer is on the crusade against this player
bool CvPlayer::isCrusader(PlayerTypes ePlayer) const
{
	return (m_eCrusadeVote != NO_VOTE && ePlayer > NO_PLAYER && ePlayer < MAX_PLAYERS && m_abCrusader[ePlayer]);
}

// Crusade/iAttitudeChange (added by Trait Workshop): the attitude of eFromPlayer toward this player, if eFromPlayer is on the
// crusade against it (CvPlayerAI::AI_getAttitudeVal)
int CvPlayer::getCrusadeAttitude(PlayerTypes eFromPlayer) const
{
	return isCrusader(eFromPlayer) ? GC.getVoteInfo(m_eCrusadeVote).getCrusadeAttitudeChange() : 0;
}

// Crusade/bNoPeace (added by Trait Workshop): ePlayer is on the crusade against this player and cannot make peace with it
bool CvPlayer::isCrusadeNoPeace(PlayerTypes ePlayer) const
{
	return (isCrusader(ePlayer) && GC.getVoteInfo(m_eCrusadeVote).isCrusadeNoPeace());
}

// Crusade/PromotionType (added by Trait Workshop): this player is on a crusade that gives ePromotion
bool CvPlayer::hasCrusadePromotion(PromotionTypes ePromotion) const
{
	int iI;

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		const CvPlayer& kHeathen = GET_PLAYER((PlayerTypes)iI);
		if (kHeathen.isCrusader(getID()) && GC.getVoteInfo(kHeathen.getCrusadeVote()).getCrusadePromotion() == ePromotion)
		{
			return true;
		}
	}

	return false;
}

// Crusade/PromotionType (added by Trait Workshop): gives ePromotion to the units of this player with a unit combat, or takes it
// from all its units
void CvPlayer::setCrusadePromotion(PromotionTypes ePromotion, bool bNewValue)
{
	CvUnit* pLoopUnit;
	int iLoop;

	for (pLoopUnit = firstUnit(&iLoop); pLoopUnit != NULL; pLoopUnit = nextUnit(&iLoop))
	{
		if (!bNewValue || pLoopUnit->getUnitCombatType() != NO_UNITCOMBAT)
		{
			pLoopUnit->setHasPromotion(ePromotion, bNewValue);
		}
	}
}

// Crusade/PromotionType (added by Trait Workshop): a new unit of this player gets the promotions of its crusades (CvUnit::init)
void CvPlayer::applyCrusadePromotions(CvUnit* pUnit) const
{
	int iI;

	if (pUnit == NULL || pUnit->getUnitCombatType() == NO_UNITCOMBAT)
	{
		return;
	}

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		const CvPlayer& kHeathen = GET_PLAYER((PlayerTypes)iI);
		if (kHeathen.isCrusader(getID()) && GC.getVoteInfo(kHeathen.getCrusadeVote()).getCrusadePromotion() != NO_PROMOTION)
		{
			pUnit->setHasPromotion((PromotionTypes)GC.getVoteInfo(kHeathen.getCrusadeVote()).getCrusadePromotion(), true);
		}
	}
}

// Excommunication (added by Trait Workshop): a player of the team of the secretary general of eVoteSource that can excommunicate
// eTarget (CvPlayer::canExcommunicate), or NO_PLAYER
PlayerTypes CvGame::getExcommunicationJudge(VoteSourceTypes eVoteSource, PlayerTypes eTarget) const
{
	TeamTypes eSecretaryGeneral = getSecretaryGeneral(eVoteSource);
	int iI;

	if (eSecretaryGeneral == NO_TEAM || eTarget == NO_PLAYER)
	{
		return NO_PLAYER;
	}

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		const CvPlayer& kLoopPlayer = GET_PLAYER((PlayerTypes)iI);
		if (kLoopPlayer.isAlive() && kLoopPlayer.getTeam() == eSecretaryGeneral && kLoopPlayer.canExcommunicate(eTarget))
		{
			return (PlayerTypes)iI;
		}
	}

	return NO_PLAYER;
}

// Excommunication (added by Trait Workshop): the owner is excommunicated from a religion that the city has
int CvCity::getExcommunicationUnhappiness() const
{
	const CvPlayer& kOwner = GET_PLAYER(getOwnerINLINE());
	ReligionTypes eReligion = kOwner.getExcommunicationReligion();

	return ((eReligion != NO_RELIGION && isHasReligion(eReligion)) ? kOwner.getExcommunicationUnhappiness() : 0);
}

// The vote of the AI on an excommunication or a crusade against a player (AI_diploVote): the target votes no and never
// votes for it; for a crusade, a member that has not met the heathen abstains, and one that likes it defies the
// resolution. NO_PLAYER_VOTE: no special vote, AI_diploVote goes on
PlayerVoteTypes CvPlayerAI::AI_excommunicationVote(const VoteSelectionSubData& kVoteData, VoteSourceTypes eVoteSource, bool bPropose)
{
	VoteTypes eVote = kVoteData.eVote;
	TeamTypes eSecretaryGeneral = GC.getGameINLINE().getSecretaryGeneral(eVoteSource);

	// Excommunication (added by Trait Workshop): the target never votes for it, even when friendly to the secretary general
	if (GC.getVoteInfo(eVote).isExcommunicate() && kVoteData.ePlayer != NO_PLAYER && GET_PLAYER(kVoteData.ePlayer).getTeam() == getTeam())
	{
		return PLAYER_VOTE_NO;
	}

	// Crusade (added by Trait Workshop): the heathen votes no. A member that has not met the heathen abstains. A member that likes the heathen (pleased or better), is not at war
	// with it and is not friendly to the secretary general defies it
	if (GC.getVoteInfo(eVote).isCrusade() && kVoteData.ePlayer != NO_PLAYER)
	{
		TeamTypes eHeathenTeam = GET_PLAYER(kVoteData.ePlayer).getTeam();

		if (eHeathenTeam == getTeam())
		{
			return PLAYER_VOTE_NO;
		}

		// A member that has not met the heathen abstains: it cannot declare war on it, so it has no say
		if (!GET_TEAM(getTeam()).isHasMet(eHeathenTeam))
		{
			return PLAYER_VOTE_ABSTAIN;
		}

		if (!bPropose && eSecretaryGeneral != getTeam() && !GET_TEAM(getTeam()).isAtWar(eHeathenTeam) && AI_getAttitude(kVoteData.ePlayer) >= ATTITUDE_PLEASED)
		{
			if (eSecretaryGeneral == NO_TEAM || GET_TEAM(getTeam()).AI_getAttitude(eSecretaryGeneral) < ATTITUDE_FRIENDLY)
			{
				if (canDefyResolution(eVoteSource, kVoteData))
				{
					return PLAYER_VOTE_NEVER;
				}
			}
		}
	}

	return NO_PLAYER_VOTE;
}

// Excommunication of the traits of ePlayer (added by Trait Workshop): the human player ePlayer remembers the demand of this AI
// player for tribute, help (maps, technologies, resources), its religion, its civic, joining its war or stopping trade
// (accepted or refused) as MEMORY_MADE_DEMAND, which BtS records only for AI players. It lowers the attitude of ePlayer
// toward this player (CvPlayer::canExcommunicate). The other memories (war, razed cities, nukes, spies...) are recorded
// by BtS for human players too
void CvPlayer::rememberDemand(PlayerTypes ePlayer, DiploEventTypes eDiploEvent)
{
	if (GET_PLAYER(ePlayer).getExcommunicationAttitude() != NO_ATTITUDE)
	{
		switch (eDiploEvent)
		{
		case DIPLOEVENT_GIVE_HELP:
		case DIPLOEVENT_REFUSED_HELP:
		case DIPLOEVENT_JOIN_WAR:
		case DIPLOEVENT_NO_JOIN_WAR:
		case DIPLOEVENT_STOP_TRADING:
		case DIPLOEVENT_NO_STOP_TRADING:
		case DIPLOEVENT_ACCEPT_DEMAND:
		case DIPLOEVENT_REJECTED_DEMAND:
		case DIPLOEVENT_CONVERT:
		case DIPLOEVENT_NO_CONVERT:
		case DIPLOEVENT_REVOLUTION:
		case DIPLOEVENT_NO_REVOLUTION:
			GET_PLAYER(ePlayer).AI_changeMemoryCount(getID(), MEMORY_MADE_DEMAND, 1);
			break;
		default:
			break;
		}
	}
}

// Crusade/bNoPeace (added by Trait Workshop): a crusader and its heathen at war cannot make peace during the crusade. This also
// ends the diplomacy between them (CvPlayer::canContact)
bool CvTeam::isCrusadePeaceBanned(TeamTypes eTeam) const
{
	if (isAtWar(eTeam))
	{
		for (int iPlayer1 = 0; iPlayer1 < MAX_CIV_PLAYERS; ++iPlayer1)
		{
			if (GET_PLAYER((PlayerTypes)iPlayer1).getTeam() != getID() && GET_PLAYER((PlayerTypes)iPlayer1).getTeam() != eTeam)
			{
				continue;
			}

			for (int iPlayer2 = 0; iPlayer2 < MAX_CIV_PLAYERS; ++iPlayer2)
			{
				TeamTypes eOtherTeam = (GET_PLAYER((PlayerTypes)iPlayer1).getTeam() == getID()) ? eTeam : getID();
				if (GET_PLAYER((PlayerTypes)iPlayer2).getTeam() == eOtherTeam && GET_PLAYER((PlayerTypes)iPlayer1).isCrusadeNoPeace((PlayerTypes)iPlayer2))
				{
					return true;
				}
			}
		}
	}

	return false;
}

// Excommunication (added by Trait Workshop): against a full member of another team than the secretary general's, that a player
// of that team can excommunicate
bool CvGame::isValidReligiousVote(VoteSourceTypes eVoteSource, const VoteSelectionSubData& kData) const
{
	if (GC.getVoteInfo(kData.eVote).isExcommunicate())
	{
		if (NO_PLAYER == kData.ePlayer || !GET_PLAYER(kData.ePlayer).isFullMember(eVoteSource))
		{
			return false;
		}

		return (getExcommunicationJudge(eVoteSource, kData.ePlayer) != NO_PLAYER);
	}

	// Crusade (added by Trait Workshop): against a heathen. Not a full member, not a vassal, its state religion is not the religion
	// of the vote source (no state religion: only with Crusade/bNoStateReligion), no crusade against it yet nor recently (Crusade/iCooldownTurns), and a full
	// member of another team has met it and is at war with it or can declare war on it (not the secretary general with
	// Crusade/bSecretaryGeneralNoWar)
	if (GC.getVoteInfo(kData.eVote).isCrusade())
	{
		ReligionTypes eReligion = getVoteSourceReligion(eVoteSource);

		if (NO_PLAYER == kData.ePlayer || NO_RELIGION == eReligion)
		{
			return false;
		}

		CvPlayer& kHeathen = GET_PLAYER(kData.ePlayer);
		if (kHeathen.isFullMember(eVoteSource) || GET_TEAM(kHeathen.getTeam()).isAVassal() || kHeathen.getCrusadeVote() != NO_VOTE || kHeathen.getCrusadeCooldown() > 0)
		{
			return false;
		}

		if (kHeathen.getStateReligion() == eReligion || (kHeathen.getStateReligion() == NO_RELIGION && !GC.getVoteInfo(kData.eVote).isCrusadeNoStateReligion()))
		{
			return false;
		}

		// Crusade/bSecretaryGeneralNoWar: another full member than the team of the secretary general
		TeamTypes eNoWarTeam = GC.getVoteInfo(kData.eVote).isCrusadeSecretaryGeneralNoWar() ? getSecretaryGeneral(eVoteSource) : NO_TEAM;

		for (int iTeam = 0; iTeam < MAX_CIV_TEAMS; ++iTeam)
		{
			CvTeam& kLoopTeam = GET_TEAM((TeamTypes)iTeam);
			if (iTeam != kHeathen.getTeam() && iTeam != eNoWarTeam && kLoopTeam.isAlive() && kLoopTeam.isFullMember(eVoteSource) && kLoopTeam.isHasMet(kHeathen.getTeam()))
			{
				if (kLoopTeam.isAtWar(kHeathen.getTeam()) || kLoopTeam.canDeclareWar(kHeathen.getTeam()))
				{
					return true;
				}
			}
		}

		return false;
	}

	return false;
}

// Excommunication (added by Trait Workshop): one option for each player that can be excommunicated
void CvGame::addReligiousVoteOptions(VoteSourceTypes eVoteSource, VoteSelectionSubData& kData, VoteSelectionData* pData)
{
	if (GC.getVoteInfo(kData.eVote).isExcommunicate())
	{
		for (int iPlayer1 = 0; iPlayer1 < MAX_CIV_PLAYERS; ++iPlayer1)
		{
			kData.ePlayer = (PlayerTypes)iPlayer1;

			if (isValidVoteSelection(eVoteSource, kData))
			{
				kData.szText = gDLL->getText("TXT_KEY_POPUP_ELECTION_EXCOMMUNICATE", GET_PLAYER(kData.ePlayer).getNameKey(), GET_PLAYER(kData.ePlayer).getCivilizationShortDescriptionKey(), getVoteRequired(kData.eVote, eVoteSource), countPossibleVote(kData.eVote, eVoteSource));
				pData->aVoteOptions.push_back(kData);
			}
		}
	}
	// Crusade (added by Trait Workshop): one option for each heathen
	else if (GC.getVoteInfo(kData.eVote).isCrusade())
	{
		for (int iPlayer1 = 0; iPlayer1 < MAX_CIV_PLAYERS; ++iPlayer1)
		{
			kData.ePlayer = (PlayerTypes)iPlayer1;

			if (isValidVoteSelection(eVoteSource, kData))
			{
				kData.szText = gDLL->getText("TXT_KEY_POPUP_ELECTION_CRUSADE", GET_PLAYER(kData.ePlayer).getCivilizationShortDescriptionKey(), getVoteRequired(kData.eVote, eVoteSource), countPossibleVote(kData.eVote, eVoteSource));
				pData->aVoteOptions.push_back(kData);
			}
		}
	}
}
