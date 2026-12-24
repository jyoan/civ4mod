// CvWarDiplomacy.cpp (added by Trait Workshop)
//
// iNonAggressionTurns of the traits: the non-aggression pact, a treaty of the trade screen (TRADE_NON_AGGRESSION) that a player
// with the trait can make with any civilization. For a number of turns neither side can declare war on the other. It uses the
// forced peace of the peace treaties of BtS (CvTeam::setForcePeace), so the AI, the bribes and the events keep to it, and it is a
// deal of its own that ends by itself (CvDeal::isPeaceDeal and verify). An ally that has a pact with the attacker does not join
// the war by a defensive pact (CvTeam::declareWar). The other wars of BtS that ask nobody (of vassals, by a vote) end the pact.
// ProvokeWar of the traits: the player makes an AI declare war on it, in the talk with its leader (CvDiplomacy.py and
// DIPLOEVENT_PROVOKE_WAR). The AI with the trait does it when it is about to declare war (CvSelectionGroup::groupDeclareWar).

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvGameAI.h"
#include "CvTeamAI.h"
#include "CvPlayerAI.h"
#include "CvDeal.h"
#include "CvGameCoreUtils.h"
#include "CvGameTextMgr.h"
#include "CvInfos.h"
#include "CvDiploParameters.h"
#include "CvDLLInterfaceIFaceBase.h"


// --- CvDeal

// The turns of the non-aggression pact, 0 = the deal is none
int CvDeal::getNonAggressionTurns() const
{
	CLLNode<TradeData>* pNode;

	for (pNode = headFirstTradesNode(); pNode != NULL; pNode = nextFirstTradesNode(pNode))
	{
		if (pNode->m_data.m_eItemType == TRADE_NON_AGGRESSION)
		{
			return std::max(1, pNode->m_data.m_iData);
		}
	}

	for (pNode = headSecondTradesNode(); pNode != NULL; pNode = nextSecondTradesNode(pNode))
	{
		if (pNode->m_data.m_eItemType == TRADE_NON_AGGRESSION)
		{
			return std::max(1, pNode->m_data.m_iData);
		}
	}

	return 0;
}

bool CvDeal::isBetweenTeams(TeamTypes eTeam1, TeamTypes eTeam2) const
{
	TeamTypes eFirstTeam = GET_PLAYER(getFirstPlayer()).getTeam();
	TeamTypes eSecondTeam = GET_PLAYER(getSecondPlayer()).getTeam();

	return ((eFirstTeam == eTeam1 && eSecondTeam == eTeam2) || (eFirstTeam == eTeam2 && eSecondTeam == eTeam1));
}

// If another deal keeps the two teams at peace when this one ends: a non-aggression pact, and with bPeaceTreaties also a peace
// treaty of BtS
bool CvDeal::isOtherForcedPeace(TeamTypes eTeam1, TeamTypes eTeam2, bool bPeaceTreaties) const
{
	CvDeal* pLoopDeal;
	int iLoop;

	for (pLoopDeal = GC.getGameINLINE().firstDeal(&iLoop); pLoopDeal != NULL; pLoopDeal = GC.getGameINLINE().nextDeal(&iLoop))
	{
		if (pLoopDeal != this && pLoopDeal->isBetweenTeams(eTeam1, eTeam2))
		{
			if (pLoopDeal->getNonAggressionTurns() > 0 || (bPeaceTreaties && pLoopDeal->isPeaceDeal()))
			{
				return true;
			}
		}
	}

	return false;
}

// The part of startTrade for the pact. The item of the trade screen (m_iData 0, on both sides) makes a deal of its own with the
// turns in m_iData, so that the end of the pact takes no other trade with it. True = the item stays in this deal
bool CvDeal::startNonAggression(const TradeData& kTrade, PlayerTypes eFromPlayer, PlayerTypes eToPlayer)
{
	CvTeamAI& kFromTeam = GET_TEAM(GET_PLAYER(eFromPlayer).getTeam());
	CvTeamAI& kToTeam = GET_TEAM(GET_PLAYER(eToPlayer).getTeam());
	CLinkList<TradeData> ourList;
	CLinkList<TradeData> theirList;
	TradeData item;
	int iTurns;
	int iI;

	if (kTrade.m_iData > 0)
	{
		kFromTeam.setForcePeace(kToTeam.getID(), true);

		// a war that was already decided is given up (setForcePeace gives up only the ones that are still prepared)
		if (!kFromTeam.isAtWar(kToTeam.getID()) && kFromTeam.AI_getWarPlan(kToTeam.getID()) != NO_WARPLAN)
		{
			kFromTeam.AI_setWarPlan(kToTeam.getID(), NO_WARPLAN);
		}

		return true;
	}

	iTurns = GET_PLAYER(eFromPlayer).getNonAggressionTurns(eToPlayer);

	if (iTurns <= 0 || kFromTeam.isNonAggressionPact(kToTeam.getID()))
	{
		return false;
	}

	setTradeItem(&item, TRADE_NON_AGGRESSION, iTurns);
	ourList.insertAtEnd(item);
	theirList.insertAtEnd(item);
	GC.getGameINLINE().implementDeal(eFromPlayer, eToPlayer, &ourList, &theirList, true);

	CvWString szBuffer = gDLL->getText("TXT_KEY_MISC_NON_AGGRESSION_SIGNED", kFromTeam.getName().GetCString(), kToTeam.getName().GetCString(), iTurns);
	GC.getGameINLINE().addReplayMessage(REPLAY_MESSAGE_MAJOR_EVENT, kFromTeam.getLeaderID(), szBuffer, -1, -1, (ColorTypes)GC.getInfoTypeForString("COLOR_HIGHLIGHT_TEXT"));

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		CvPlayer& kPlayer = GET_PLAYER((PlayerTypes)iI);

		if (kPlayer.isAlive() && kFromTeam.isHasMet(kPlayer.getTeam()) && kToTeam.isHasMet(kPlayer.getTeam()))
		{
			gDLL->getInterfaceIFace()->addMessage((PlayerTypes)iI, false, GC.getEVENT_MESSAGE_TIME(), szBuffer, "AS2D_WELOVEKING", MESSAGE_TYPE_MAJOR_EVENT, NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_HIGHLIGHT_TEXT"));
		}
	}

	return false;
}


// --- CvPlayer

// The turns of a non-aggression pact made now between the player and ePlayer, scaled by the growth percent of the game speed. The
// trait of one of them is enough (the longer of the two). 0 = neither has it
int CvPlayer::getNonAggressionTurns(PlayerTypes ePlayer) const
{
	int iTurns = std::max(sumTraitValues(&CvTraitInfo::getNonAggressionTurns), GET_PLAYER(ePlayer).sumTraitValues(&CvTraitInfo::getNonAggressionTurns));

	if (iTurns <= 0)
	{
		return 0;
	}

	return std::max(1, (iTurns * GC.getGameSpeedInfo(GC.getGameINLINE().getGameSpeedType()).getGrowthPercent()) / 100);
}

// If the pact is on the table of the trade screen (canTradeItem). Not with a vassal, whose master decides about war and peace, and
// not when war and peace cannot change anyway
bool CvPlayer::canSignNonAggression(PlayerTypes ePlayer) const
{
	const CvTeam& kTeam = GET_TEAM(getTeam());
	const CvTeam& kOtherTeam = GET_TEAM(GET_PLAYER(ePlayer).getTeam());

	if (getNonAggressionTurns(ePlayer) <= 0 || kTeam.getID() == kOtherTeam.getID() || kTeam.isAVassal() || kOtherTeam.isAVassal())
	{
		return false;
	}

	if (kTeam.isAtWar(kOtherTeam.getID()) || kTeam.isNonAggressionPact(kOtherTeam.getID()))
	{
		return false;
	}

	return (kTeam.canChangeWarPeace(kOtherTeam.getID()) && !GC.getGameINLINE().isOption(GAMEOPTION_ALWAYS_PEACE));
}

// If the player can make the AI eTarget declare war on it now. A human decides about its own wars, a vassal has none, and what
// forbids eTarget to declare war (a peace treaty, a tribute, a non-aggression pact, ...) forbids this too
bool CvPlayer::canProvokeWar(PlayerTypes eTarget) const
{
	if (eTarget == NO_PLAYER || GET_PLAYER(eTarget).getTeam() == getTeam() || !hasTraitFlag(&CvTraitInfo::isProvokeWar))
	{
		return false;
	}

	const CvPlayer& kTarget = GET_PLAYER(eTarget);
	const CvTeam& kTargetTeam = GET_TEAM(kTarget.getTeam());

	if (!isAlive() || !kTarget.isAlive() || kTarget.isBarbarian() || kTarget.isMinorCiv())
	{
		return false;
	}

	if (kTargetTeam.isHuman() || kTargetTeam.isAVassal() || GET_TEAM(getTeam()).isAVassal())
	{
		return false;
	}

	return kTargetTeam.canDeclareWar(getTeam());
}

// ProvokeWar: from handleDiploEvent (the human) and CvTeamAI::AI_provokeWar (the AI)
void CvPlayer::provokeWar(PlayerTypes eTarget)
{
	int iI;

	if (!canProvokeWar(eTarget))
	{
		return;
	}

	CvTeam& kTeam = GET_TEAM(getTeam());
	CvTeam& kTargetTeam = GET_TEAM(GET_PLAYER(eTarget).getTeam());
	CvWString szBuffer = gDLL->getText(getProvokeWarText(true), getNameKey(), GET_PLAYER(eTarget).getNameKey());

	GC.getGameINLINE().addReplayMessage(REPLAY_MESSAGE_MAJOR_EVENT, getID(), szBuffer, -1, -1, (ColorTypes)GC.getInfoTypeForString("COLOR_WARNING_TEXT"));

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		CvPlayer& kPlayer = GET_PLAYER((PlayerTypes)iI);

		if (kPlayer.isAlive() && kTeam.isHasMet(kPlayer.getTeam()) && kTargetTeam.isHasMet(kPlayer.getTeam()))
		{
			gDLL->getInterfaceIFace()->addMessage((PlayerTypes)iI, false, GC.getEVENT_MESSAGE_TIME(), szBuffer, "AS2D_THEIRDECLAREWAR", MESSAGE_TYPE_MAJOR_EVENT, NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_WARNING_TEXT"));
		}
	}

	kTargetTeam.declareWar(getTeam(), false, WARPLAN_LIMITED);
}

// The text key of ProvokeWar: MessageText (bMessage) or OptionText of the first trait of the player with ProvokeWar that has one,
// else the text of the mod
const TCHAR* CvPlayer::getProvokeWarText(bool bMessage) const
{
	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	uint iI;

	for (iI = 0; iI < aeTraits.size(); iI++)
	{
		const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);
		const TCHAR* szText = (bMessage ? kTrait.getProvokeWarMessageText() : kTrait.getProvokeWarOptionText());

		if (kTrait.isProvokeWar() && NULL != szText && szText[0] != '\0')
		{
			return szText;
		}
	}

	return (bMessage ? "TXT_KEY_MISC_PROVOKED_WAR" : "TXT_KEY_USER_DIPLO_PROVOKE_WAR_DEFAULT");
}


// --- CvTeam

// The turns left of the non-aggression pact with eTeam, 0 = none
int CvTeam::getNonAggressionTurnsLeft(TeamTypes eTeam) const
{
	CvDeal* pLoopDeal;
	int iTurns = 0;
	int iLoop;

	if (eTeam == getID() || !isForcePeace(eTeam))
	{
		return 0;
	}

	for (pLoopDeal = GC.getGameINLINE().firstDeal(&iLoop); pLoopDeal != NULL; pLoopDeal = GC.getGameINLINE().nextDeal(&iLoop))
	{
		if (pLoopDeal->getNonAggressionTurns() > 0 && pLoopDeal->isBetweenTeams(getID(), eTeam))
		{
			iTurns = std::max(iTurns, std::max(1, pLoopDeal->turnsToCancel()));
		}
	}

	return iTurns;
}

bool CvTeam::isNonAggressionPact(TeamTypes eTeam) const
{
	return (getNonAggressionTurnsLeft(eTeam) > 0);
}


// --- the AI

// What the pact is worth: between Open Borders and a Defensive Pact, the same for both sides
int CvTeamAI::AI_nonAggressionTradeVal(TeamTypes eTeam) const
{
	return ((getNumCities() + GET_TEAM(eTeam).getNumCities()) * 2);
}

// Why the AI does not make the pact with eTeam. A war that it plans and a much weaker neighbour that it does not like get the same
// answer, so the answer does not give the plan away
DenialTypes CvTeamAI::AI_nonAggressionTrade(TeamTypes eTeam) const
{
	AttitudeTypes eAttitude;
	int iOurPower;
	int iTheirPower;

	FAssertMsg(eTeam != getID(), "shouldn't call this function on ourselves");

	if (isHuman())
	{
		return NO_DENIAL;
	}

	if (AI_getWarPlan(eTeam) != NO_WARPLAN)
	{
		return DENIAL_NO_GAIN;
	}

	if (AI_getWorstEnemy() == eTeam)
	{
		return DENIAL_WORST_ENEMY;
	}

	eAttitude = AI_getAttitude(eTeam);
	iOurPower = std::max(1, getPower(true));
	iTheirPower = std::max(1, GET_TEAM(eTeam).getPower(true));

	if (eAttitude == ATTITUDE_FURIOUS)
	{
		return DENIAL_ATTITUDE;
	}

	// a team that it dislikes: only out of fear
	if (eAttitude == ATTITUDE_ANNOYED && iTheirPower * 10 < iOurPower * 11)
	{
		return DENIAL_ATTITUDE;
	}

	if (eAttitude == ATTITUDE_CAUTIOUS && iOurPower * 2 > iTheirPower * 3)
	{
		return DENIAL_NO_GAIN;
	}

	return NO_DENIAL;
}

// If the AI wants the pact enough to ask for it: its back is free for a war elsewhere, eTeam is a danger, or eTeam is a friend. A
// weaker neighbour that it does not like may still become a target
bool CvTeamAI::AI_isNonAggressionWanted(TeamTypes eTeam) const
{
	if (getAnyWarPlanCount(true) > 0 || AI_getAttitude(eTeam) >= ATTITUDE_PLEASED)
	{
		return true;
	}

	return (GET_TEAM(eTeam).getPower(true) * 10 >= getPower(true) * 11);
}

// From AI_doDiplo, after the defensive pact: the AI asks ePlayer for the pact, about once in 20 turns and no sooner after the last
// request than for a defensive pact. abContacted: the teams of humans that got a message this turn
void CvPlayerAI::AI_doNonAggressionDiplo(PlayerTypes ePlayer, bool* abContacted)
{
	CvPlayerAI& kPlayer = GET_PLAYER(ePlayer);
	CvTeamAI& kTeam = GET_TEAM(getTeam());
	CLinkList<TradeData> ourList;
	CLinkList<TradeData> theirList;
	CvDiploParameters* pDiplo;
	TradeData item;

	if (kTeam.getLeaderID() != getID() || AI_getContactTimer(ePlayer, CONTACT_DEFENSIVE_PACT) != 0 || !canSignNonAggression(ePlayer))
	{
		return;
	}

	if (GC.getGameINLINE().getSorenRandNum(20, "AI Diplo Non-Aggression Pact") != 0)
	{
		return;
	}

	setTradeItem(&item, TRADE_NON_AGGRESSION);

	if (!kTeam.AI_isNonAggressionWanted(kPlayer.getTeam()) || !canTradeItem(ePlayer, item, true) || !kPlayer.canTradeItem(getID(), item, true))
	{
		return;
	}

	ourList.insertAtEnd(item);
	theirList.insertAtEnd(item);

	if (!kPlayer.isHuman())
	{
		GC.getGameINLINE().implementDeal(getID(), ePlayer, &ourList, &theirList);
	}
	else if (!abContacted[kPlayer.getTeam()])
	{
		AI_changeContactTimer(ePlayer, CONTACT_DEFENSIVE_PACT, GC.getLeaderHeadInfo(getPersonalityType()).getContactDelay(CONTACT_DEFENSIVE_PACT));
		pDiplo = new CvDiploParameters(getID());
		FAssertMsg(pDiplo != NULL, "pDiplo must be valid");
		pDiplo->setDiploComment((DiploCommentTypes)GC.getInfoTypeForString("AI_DIPLOCOMMENT_OFFER_DEAL"));
		pDiplo->setAIContact(true);
		pDiplo->setOurOfferList(theirList);
		pDiplo->setTheirOfferList(ourList);
		gDLL->beginDiplomacy(pDiplo, ePlayer);
		abContacted[kPlayer.getTeam()] = true;
	}
}

// From CvSelectionGroup::groupDeclareWar: the AI is about to declare war on eTeam. With ProvokeWar eTeam declares it instead, so
// eTeam is the attacker for everyone else (attitude, defensive pacts). Our war plan stays (the attacked side gets a new one)
bool CvTeamAI::AI_provokeWar(TeamTypes eTeam)
{
	WarPlanTypes eWarPlan = AI_getWarPlan(eTeam);
	int iI;

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		CvPlayer& kPlayer = GET_PLAYER((PlayerTypes)iI);

		if (kPlayer.isAlive() && kPlayer.getTeam() == getID() && kPlayer.canProvokeWar(GET_TEAM(eTeam).getLeaderID()))
		{
			kPlayer.provokeWar(GET_TEAM(eTeam).getLeaderID());

			if (isAtWar(eTeam))
			{
				if (eWarPlan != NO_WARPLAN)
				{
					AI_setWarPlan(eTeam, eWarPlan);
				}
				return true;
			}
		}
	}

	return false;
}


// --- CvGameTextMgr

// "Non-Aggression Pact: 12 turns left" under the name of a leader, for the active player
void CvGameTextMgr::setNonAggressionHelp(CvWStringBuffer& szBuffer, TeamTypes eTeam)
{
	int iTurns = GET_TEAM(GC.getGameINLINE().getActiveTeam()).getNonAggressionTurnsLeft(eTeam);

	if (iTurns > 0)
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_NON_AGGRESSION_LEFT", iTurns));
	}
}
