// CvWarDiplomacy.cpp (added by Trait Workshop)
//
// iNonAggressionTurns of the traits: the non-aggression pact, a treaty of the trade screen (TRADE_NON_AGGRESSION) that a player
// with the trait can make with any civilization. For a number of turns neither side can declare war on the other. It uses the
// forced peace of the peace treaties of BtS (CvTeam::setForcePeace), so the AI, the bribes and the events keep to it, and it is a
// deal of its own that ends by itself (CvDeal::isPeaceDeal and verify). An ally that has a pact with the attacker does not join
// the war by a defensive pact (CvTeam::declareWar). The other wars of BtS that ask nobody (of vassals, by a vote) end the pact.
// ProvokeWar of the traits: the player makes an AI declare war on it, in the talk with its leader (CvDiplomacy.py and
// DIPLOEVENT_PROVOKE_WAR). The AI with the trait does it when it is about to declare war (CvSelectionGroup::groupDeclareWar).
// HireWar of the traits: the wars that an AI declares for the player in a deal (TRADE_WAR of BtS). The AI does not refuse because of
// its attitude, the price can change, and the deal is a contract: the first cities that the AI takes from the target go to the
// player that hired it. The contracts are saved with that player; it takes the cities at the start of its turn (doHireWars).
// Submission of the traits: the AI can capitulate (TRADE_SURRENDER of BtS) before a war starts, from fear and not from its attitude,
// and counts the power of the player higher. The AI with the trait asks for it when it plans a war (CvTeamAI::AI_doSubmission).

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvGameAI.h"
#include "CvTeamAI.h"
#include "CvPlayerAI.h"
#include "CvDeal.h"
#include "CvGameCoreUtils.h"
#include "CvGameTextMgr.h"
#include "CvGameTextMgrUtils.h"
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

// HireWar of the traits: the trait with the terms of the contract, the one with the most cities (-1: all)
TraitTypes CvPlayer::getHireWarTrait() const
{
	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	TraitTypes eBestTrait = NO_TRAIT;
	int iBestCities = 0;
	int iCities;
	int iI;

	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		iCities = GC.getTraitInfo(aeTraits[iI]).getHireWarMaxCities();
		if (iCities != 0 && (iBestCities == 0 || (iBestCities > 0 && (iCities < 0 || iCities > iBestCities))))
		{
			iBestCities = iCities;
			eBestTrait = aeTraits[iI];
		}
	}

	return eBestTrait;
}

int CvPlayer::getHireWarPriceModifier() const
{
	return sumTraitValues(&CvTraitInfo::getHireWarPriceModifier);
}

// CvDeal::startTrade: the war plan of eHired for the war that this player buys. NO_WARPLAN: CvTeam::declareWar chooses, as in BtS
WarPlanTypes CvPlayer::getHireWarPlan(PlayerTypes eHired) const
{
	if (!GET_PLAYER(eHired).isHuman() && hasTraitFlag(&CvTraitInfo::isHireWarTotal))
	{
		return WARPLAN_TOTAL;
	}

	return NO_WARPLAN;
}

// CvDeal::startTrade: eHired has declared war on eTarget for this player. A human that was hired keeps its cities
void CvPlayer::startHireWar(PlayerTypes eHired, TeamTypes eTarget)
{
	TraitTypes eTrait = getHireWarTrait();
	TeamTypes eHiredTeam = GET_PLAYER(eHired).getTeam();
	CvHireWar kHireWar;
	int iI;

	if (eTrait == NO_TRAIT || GET_TEAM(eHiredTeam).isHuman() || eHiredTeam == getTeam() || !atWar(eHiredTeam, eTarget))
	{
		return;
	}

	for (iI = (int)m_aHireWars.size() - 1; iI >= 0; iI--)
	{
		if (m_aHireWars[iI].eHired == eHiredTeam && m_aHireWars[iI].eTarget == eTarget)
		{
			m_aHireWars.erase(m_aHireWars.begin() + iI);
		}
	}

	kHireWar.eTrait = eTrait;
	kHireWar.eHired = eHiredTeam;
	kHireWar.eTarget = eTarget;
	kHireWar.iStartTurn = GC.getGameINLINE().getGameTurn();
	kHireWar.iCitiesLeft = GC.getTraitInfo(eTrait).getHireWarMaxCities();
	m_aHireWars.push_back(kHireWar);
}

// If the city is one that the hired team took from the target in the war of the contract and that goes to this player
bool CvPlayer::isHireWarCity(const CvHireWar& kHireWar, const CvCity* pCity) const
{
	PlayerTypes ePreviousOwner = pCity->getPreviousOwner();

	if (kHireWar.iCitiesLeft == 0 || !pCity->isAcquiredByConquest() || pCity->getGameTurnAcquired() < kHireWar.iStartTurn)
	{
		return false;
	}

	if (GET_PLAYER(pCity->getOwnerINLINE()).getTeam() != kHireWar.eHired || ePreviousOwner == NO_PLAYER || GET_PLAYER(ePreviousOwner).getTeam() != kHireWar.eTarget)
	{
		return false;
	}

	return pCity->isCityConditionMet(GC.getTraitInfo(kHireWar.eTrait).getHireWarCityCondition());
}

// If this player has just taken the city for a player that hired it (CvPlayerAI::AI_conquerCity)
bool CvPlayer::isPromisedCity(const CvCity* pCity) const
{
	int iI, iJ;

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		const CvPlayer& kPlayer = GET_PLAYER((PlayerTypes)iI);

		if (kPlayer.isAlive() && kPlayer.getTeam() != getTeam() && !atWar(kPlayer.getTeam(), getTeam()))
		{
			for (iJ = 0; iJ < (int)kPlayer.m_aHireWars.size(); iJ++)
			{
				if (kPlayer.isHireWarCity(kPlayer.m_aHireWars[iJ], pCity))
				{
					return true;
				}
			}
		}
	}

	return false;
}

int CvPlayer::getHireWarCitiesLeft(TeamTypes eHired, TeamTypes eTarget) const
{
	int iI;

	for (iI = 0; iI < (int)m_aHireWars.size(); iI++)
	{
		if (m_aHireWars[iI].eHired == eHired && m_aHireWars[iI].eTarget == eTarget)
		{
			return m_aHireWars[iI].iCitiesLeft;
		}
	}

	return 0;
}

const std::vector<CvHireWar>& CvPlayer::getHireWars() const
{
	return m_aHireWars;
}

// The start of the turn: the player takes the cities of its contracts, the oldest conquest first, and drops the contracts that are
// over: no city left to give, the war is over, the turns are over, or the player is at war with the hired team
void CvPlayer::doHireWars()
{
	std::vector<CvHireWar> aHireWars;
	CvWString szBuffer;
	CvCity* pLoopCity;
	CvCity* pBestCity;
	CvPlot* pPlot;
	int iLoop;
	int iI, iJ;

	if (m_aHireWars.empty())
	{
		return;
	}

	// A contract signed while the cities change hands goes into the empty list
	aHireWars.swap(m_aHireWars);

	for (iI = 0; iI < (int)aHireWars.size(); iI++)
	{
		CvHireWar kHireWar = aHireWars[iI];

		if (kHireWar.eTrait < 0 || kHireWar.eTrait >= GC.getNumTraitInfos())
		{
			continue;
		}

		const CvTraitInfo& kTrait = GC.getTraitInfo(kHireWar.eTrait);
		bool bEnemy = (kHireWar.eHired == getTeam() || atWar(getTeam(), kHireWar.eHired));

		while (!bEnemy && kHireWar.iCitiesLeft != 0 && canReceiveTradeCity())
		{
			pBestCity = NULL;
			for (iJ = 0; iJ < MAX_CIV_PLAYERS; iJ++)
			{
				const CvPlayer& kLoopPlayer = GET_PLAYER((PlayerTypes)iJ);

				// The last city of the hired player stays
				if (kLoopPlayer.isAlive() && kLoopPlayer.getTeam() == kHireWar.eHired && kLoopPlayer.getNumCities() > 1)
				{
					for (pLoopCity = kLoopPlayer.firstCity(&iLoop); pLoopCity != NULL; pLoopCity = kLoopPlayer.nextCity(&iLoop))
					{
						if (isHireWarCity(kHireWar, pLoopCity) && (pBestCity == NULL || pLoopCity->getGameTurnAcquired() < pBestCity->getGameTurnAcquired()))
						{
							pBestCity = pLoopCity;
						}
					}
				}
			}

			if (pBestCity == NULL)
			{
				break;
			}

			pPlot = pBestCity->plot();
			szBuffer = gDLL->getText("TXT_KEY_MISC_HIRE_WAR_CITY", GET_PLAYER(pBestCity->getOwnerINLINE()).getCivilizationDescriptionKey(), pBestCity->getNameKey(), getCivilizationDescriptionKey());
			for (iJ = 0; iJ < MAX_CIV_PLAYERS; iJ++)
			{
				if (GET_PLAYER((PlayerTypes)iJ).isAlive() && pBestCity->isRevealed(GET_PLAYER((PlayerTypes)iJ).getTeam(), false))
				{
					gDLL->getInterfaceIFace()->addMessage((PlayerTypes)iJ, false, GC.getEVENT_MESSAGE_TIME(), szBuffer, "AS2D_REVOLTEND", MESSAGE_TYPE_MAJOR_EVENT, ARTFILEMGR.getInterfaceArtInfo("WORLDBUILDER_CITY_EDIT")->getPath(), (ColorTypes)GC.getInfoTypeForString("COLOR_HIGHLIGHT_TEXT"), pPlot->getX_INLINE(), pPlot->getY_INLINE(), true, true);
				}
			}
			GC.getGameINLINE().addReplayMessage(REPLAY_MESSAGE_MAJOR_EVENT, getID(), szBuffer, pPlot->getX_INLINE(), pPlot->getY_INLINE(), (ColorTypes)GC.getInfoTypeForString("COLOR_HIGHLIGHT_TEXT"));

			acquireCity(pBestCity, false, true, true);	// deletes the city of the old owner

			pBestCity = pPlot->getPlotCity();
			if (pBestCity == NULL || pBestCity->getOwnerINLINE() != getID())
			{
				break;
			}
			for (iJ = 0; iJ < kTrait.getHireWarGarrison(); iJ++)
			{
				pBestCity->initConscriptedUnit();
			}

			if (kHireWar.iCitiesLeft > 0)
			{
				kHireWar.iCitiesLeft--;
			}
		}

		if (kHireWar.iCitiesLeft == 0)
		{
			continue;
		}

		int iTurns = (kTrait.getHireWarTurns() * GC.getGameSpeedInfo(GC.getGameINLINE().getGameSpeedType()).getGrowthPercent()) / 100;
		if (bEnemy || !GET_TEAM(kHireWar.eHired).isAlive() || !GET_TEAM(kHireWar.eTarget).isAlive() || !atWar(kHireWar.eHired, kHireWar.eTarget) || (iTurns > 0 && GC.getGameINLINE().getGameTurn() >= kHireWar.iStartTurn + iTurns))
		{
			szBuffer = gDLL->getText("TXT_KEY_MISC_HIRE_WAR_OVER", GET_TEAM(kHireWar.eHired).getName().GetCString(), GET_TEAM(kHireWar.eTarget).getName().GetCString());
			gDLL->getInterfaceIFace()->addMessage(getID(), false, GC.getEVENT_MESSAGE_TIME(), szBuffer, "AS2D_DEAL_CANCELLED", MESSAGE_TYPE_MINOR_EVENT, NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_HIGHLIGHT_TEXT"));
			continue;
		}

		m_aHireWars.push_back(kHireWar);
	}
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

// From AI_doDiplo, after the non-aggression pact: the AI with HireWar/iMaxCities hires the AI ePlayer for a war on a team it does not
// like, where a city of the contract is to be had. It pays with gold, and with a technology when the gold is not enough. One contract
// at a time; the chance and the pause are those of the leader for asking others to join a war
void CvPlayerAI::AI_doHireWarDiplo(PlayerTypes ePlayer)
{
	CvPlayerAI& kHired = GET_PLAYER(ePlayer);
	CvTeamAI& kHiredTeam = GET_TEAM(kHired.getTeam());
	CvTeamAI& kTeam = GET_TEAM(getTeam());
	TraitTypes eTrait = getHireWarTrait();
	CLinkList<TradeData> ourList;
	CLinkList<TradeData> theirList;
	TradeData item;
	CvCity* pLoopCity;
	TeamTypes eBestTeam = NO_TEAM;
	TechTypes eBestTech = NO_TECH;
	int iBestValue = 0;
	int iBestTechValue = 0;
	int iLoop;
	int iI, iJ;

	if (eTrait == NO_TRAIT || !m_aHireWars.empty() || kTeam.getLeaderID() != getID() || kHiredTeam.getLeaderID() != ePlayer || kHiredTeam.isHuman())
	{
		return;
	}

	if (AI_getContactTimer(ePlayer, CONTACT_JOIN_WAR) != 0 || GC.getGameINLINE().getSorenRandNum(std::max(1, GC.getLeaderHeadInfo(getPersonalityType()).getContactRand(CONTACT_JOIN_WAR)), "AI Diplo Hire War") != 0)
	{
		return;
	}

	for (iI = 0; iI < MAX_CIV_TEAMS; iI++)
	{
		CvTeamAI& kTarget = GET_TEAM((TeamTypes)iI);

		if (!kTarget.isAlive() || kTarget.isMinorCiv() || iI == getTeam() || iI == kHired.getTeam() || atWar(kHired.getTeam(), (TeamTypes)iI))
		{
			continue;
		}

		if (kTeam.isVassal((TeamTypes)iI) || kTarget.isVassal(getTeam()) || kTeam.isDefensivePact((TeamTypes)iI) || kTeam.AI_getAttitude((TeamTypes)iI) > ATTITUDE_CAUTIOUS)
		{
			continue;
		}

		setTradeItem(&item, TRADE_WAR, iI);
		if (!kHired.canTradeItem(getID(), item, true) || !kHiredTeam.AI_isLandTarget((TeamTypes)iI) || kHiredTeam.getPower(true) < kTarget.getDefensivePower())
		{
			continue;
		}

		// The cities of the target that this team knows and that the contract would give
		int iCities = 0;
		for (iJ = 0; iJ < MAX_CIV_PLAYERS; iJ++)
		{
			if (GET_PLAYER((PlayerTypes)iJ).isAlive() && GET_PLAYER((PlayerTypes)iJ).getTeam() == iI)
			{
				for (pLoopCity = GET_PLAYER((PlayerTypes)iJ).firstCity(&iLoop); pLoopCity != NULL; pLoopCity = GET_PLAYER((PlayerTypes)iJ).nextCity(&iLoop))
				{
					if (pLoopCity->isRevealed(getTeam(), false) && pLoopCity->isCityConditionMet(GC.getTraitInfo(eTrait).getHireWarCityCondition()))
					{
						iCities++;
					}
				}
			}
		}

		if (iCities > 0)
		{
			int iValue = iCities * 10 + (ATTITUDE_CAUTIOUS - kTeam.AI_getAttitude((TeamTypes)iI)) * 20 + 1 + GC.getGameINLINE().getSorenRandNum(20, "AI Hire War Target");
			if (iValue > iBestValue)
			{
				iBestValue = iValue;
				eBestTeam = (TeamTypes)iI;
			}
		}
	}

	if (eBestTeam == NO_TEAM)
	{
		return;
	}

	int iPrice = kTeam.AI_declareWarTradeVal(eBestTeam, kHired.getTeam());
	int iGoldPercent = kHired.AI_goldTradeValuePercent(getID());
	// The gold that the research of the next turns needs stays, as in AI_maxGoldTrade
	int iMaxGold = std::max(0, getGold() - std::max(0, (-calculateGoldRate() * 12 * GC.getGameSpeedInfo(GC.getGameINLINE().getGameSpeedType()).getResearchPercent()) / 100));

	if ((iMaxGold * iGoldPercent) / 100 < iPrice)
	{
		int iRest = iPrice - (iMaxGold * iGoldPercent) / 100;

		// The cheapest technology that is enough for the rest
		for (iI = 0; iI < GC.getNumTechInfos(); iI++)
		{
			setTradeItem(&item, TRADE_TECHNOLOGIES, iI);
			if (canTradeItem(ePlayer, item, true))
			{
				int iValue = kHiredTeam.AI_techTradeVal((TechTypes)iI, getTeam());
				if (iValue >= iRest && (eBestTech == NO_TECH || iValue < iBestTechValue))
				{
					iBestTechValue = iValue;
					eBestTech = (TechTypes)iI;
				}
			}
		}

		if (eBestTech == NO_TECH)
		{
			return;
		}

		setTradeItem(&item, TRADE_TECHNOLOGIES, eBestTech);
		ourList.insertAtEnd(item);
	}

	int iGold = std::min(iMaxGold, (std::max(0, iPrice - iBestTechValue) * 100 + iGoldPercent - 1) / iGoldPercent);
	if (iGold > 0)
	{
		setTradeItem(&item, TRADE_GOLD, iGold);
		if (!canTradeItem(ePlayer, item, true))
		{
			return;
		}
		ourList.insertAtEnd(item);
	}

	setTradeItem(&item, TRADE_WAR, eBestTeam);
	theirList.insertAtEnd(item);

	AI_changeContactTimer(ePlayer, CONTACT_JOIN_WAR, GC.getLeaderHeadInfo(getPersonalityType()).getContactDelay(CONTACT_JOIN_WAR));
	GC.getGameINLINE().implementDeal(getID(), ePlayer, &ourList, &theirList);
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

// "the first 1 city it takes (only: Coastal Cities)" for the texts of HireWar. iCities: -1 for all
CvWString CvGameTextMgr::getHireWarCitiesText(TraitTypes eTrait, int iCities) const
{
	const CityCondition& kCondition = GC.getTraitInfo(eTrait).getHireWarCityCondition();
	CvWString szCities = ((iCities < 0) ? gDLL->getText("TXT_KEY_HIRE_WAR_ALL_CITIES") : gDLL->getText("TXT_KEY_HIRE_WAR_CITIES", iCities));

	if (!kCondition.isEmpty())
	{
		szCities += gDLL->getText("TXT_KEY_HIRE_WAR_CITIES_CONDITION", getCityConditionNames(kCondition).GetCString());
	}

	return szCities;
}

// The trade screen, the war that eHired declares on eTarget for ePlayer: what it costs (as CvPlayerAI::AI_considerOffer counts it) and
// what the contract gives
void CvGameTextMgr::setHireWarTradeHelp(CvWStringBuffer& szBuffer, PlayerTypes eHired, PlayerTypes ePlayer, TeamTypes eTarget)
{
	const CvPlayer& kPlayer = GET_PLAYER(ePlayer);
	TeamTypes eHiredTeam = GET_PLAYER(eHired).getTeam();
	TraitTypes eTrait = kPlayer.getHireWarTrait();

	if (GET_TEAM(eHiredTeam).isHuman() || eHiredTeam == kPlayer.getTeam() || eHiredTeam == eTarget || atWar(eHiredTeam, eTarget))
	{
		return;
	}

	if (eTrait == NO_TRAIT && kPlayer.getHireWarPriceModifier() == 0 && !kPlayer.hasTraitFlag(&CvTraitInfo::isHireWarIgnoreAttitude))
	{
		return;
	}

	int iValue = GET_TEAM(kPlayer.getTeam()).AI_declareWarTradeVal(eTarget, eHiredTeam);
	int iGoldPercent = GET_PLAYER(eHired).AI_goldTradeValuePercent(ePlayer);
	szBuffer.append(NEWLINE);
	szBuffer.append(gDLL->getText("TXT_KEY_TRADE_CITY_PRICE", (iValue * 100 + iGoldPercent - 1) / iGoldPercent, iValue));

	if (eTrait != NO_TRAIT)
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_TRADE_HIRE_WAR", getHireWarCitiesText(eTrait, GC.getTraitInfo(eTrait).getHireWarMaxCities()).GetCString()));
	}
}

// "Hired against Rome: ..." under the name of a leader, for the contracts of the active player
void CvGameTextMgr::setHireWarHelp(CvWStringBuffer& szBuffer, TeamTypes eHired)
{
	const std::vector<CvHireWar>& aHireWars = GET_PLAYER(GC.getGameINLINE().getActivePlayer()).getHireWars();
	int iI;

	for (iI = 0; iI < (int)aHireWars.size(); iI++)
	{
		if (aHireWars[iI].eHired == eHired && aHireWars[iI].eTrait >= 0 && aHireWars[iI].eTrait < GC.getNumTraitInfos())
		{
			szBuffer.append(NEWLINE);
			szBuffer.append(gDLL->getText("TXT_KEY_MISC_HIRE_WAR_CONTRACT", GET_TEAM(aHireWars[iI].eTarget).getName().GetCString(), getHireWarCitiesText(aHireWars[iI].eTrait, aHireWars[iI].iCitiesLeft).GetCString()));
		}
	}
}


// --- Submission of the traits

// Submission/bBeforeWar: the others can capitulate to this team in peace (CvPlayer::canTradeItem, CvTeamAI::AI_surrenderTrade)
bool CvTeam::isSubmissionBeforeWar() const
{
	return hasPlayerTraitFlag(&CvTraitInfo::isSubmissionBeforeWar);
}

// Submission/iPowerModifier: the power of this team, in %, when an AI decides to capitulate to it or to become its vassal
int CvTeam::getSubmissionPowerModifier() const
{
	return sumPlayerTraitValues(&CvTraitInfo::getSubmissionPowerModifier);
}

// The AI with Submission/bBeforeWar asks the AI teams it plans to attack to capitulate first. A human target gets no demand
void CvTeamAI::AI_doSubmission()
{
	CLinkList<TradeData> ourList;
	CLinkList<TradeData> theirList;
	TradeData item;
	int iI;

	if (!isSubmissionBeforeWar())
	{
		return;
	}

	for (iI = 0; iI < MAX_CIV_TEAMS; iI++)
	{
		TeamTypes eTarget = (TeamTypes)iI;
		CvTeam& kTarget = GET_TEAM(eTarget);

		if (iI == getID() || !kTarget.isAlive() || kTarget.isHuman() || kTarget.isMinorCiv())
		{
			continue;
		}

		if (AI_getWarPlan(eTarget) == NO_WARPLAN || isAtWar(eTarget) || !canContact(eTarget))
		{
			continue;
		}

		setTradeItem(&item, TRADE_SURRENDER);

		if (GET_PLAYER(kTarget.getLeaderID()).canTradeItem(getLeaderID(), item, true))
		{
			ourList.clear();
			theirList.clear();
			theirList.insertAtEnd(item);

			GC.getGameINLINE().implementDeal(getLeaderID(), kTarget.getLeaderID(), &ourList, &theirList);

			if (kTarget.isVassal(getID()) && AI_getWarPlan(eTarget) != NO_WARPLAN)
			{
				AI_setWarPlan(eTarget, NO_WARPLAN);
			}
		}
	}
}
