// CvMarriage.cpp (added by Trait Workshop)
//
// Marriage of the traits: a royal marriage, a treaty of the trade screen (TRADE_MARRIAGE) that a player with the trait (the heir) can
// make once with every civilization. For iTurns turns the attitude of both sides is better. Then the heir gets iMaxCities cities of
// the other side, the ones closest to its own capital, never the capital. With bExtinction the heir gets all the cities that are left
// when somebody else conquers the capital of the other side (an AI) during the marriage. A war between the two ends the marriage.
// The marriages are saved with the heir (CvPlayer::m_aMarriages), also the ones that are over: they do not come back. The cities
// change hands at the start of the turn of the heir (doMarriages), as those of HireWar (CvWarDiplomacy.cpp).

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvGameAI.h"
#include "CvTeamAI.h"
#include "CvPlayerAI.h"
#include "CvMap.h"
#include "CvGameCoreUtils.h"
#include "CvGameTextMgr.h"
#include "CvInfos.h"
#include "CvDiploParameters.h"
#include "CvDLLInterfaceIFaceBase.h"


// The turns of a marriage by the trait, scaled by the growth percent of the game speed
static int getScaledMarriageTurns(TraitTypes eTrait)
{
	return std::max(1, (GC.getTraitInfo(eTrait).getMarriageTurns() * GC.getGameSpeedInfo(GC.getGameINLINE().getGameSpeedType()).getGrowthPercent()) / 100);
}

// A message about a marriage for the two players and for everybody who knows both of them, and for the replay
static void sendMarriageMessage(PlayerTypes eHeir, PlayerTypes eSpouse, const CvWString& szBuffer, const TCHAR* szSound, const CvPlot* pPlot)
{
	TeamTypes eHeirTeam = GET_PLAYER(eHeir).getTeam();
	TeamTypes eSpouseTeam = GET_PLAYER(eSpouse).getTeam();
	int iX = (pPlot != NULL) ? pPlot->getX_INLINE() : -1;
	int iY = (pPlot != NULL) ? pPlot->getY_INLINE() : -1;
	int iI;

	GC.getGameINLINE().addReplayMessage(REPLAY_MESSAGE_MAJOR_EVENT, eHeir, szBuffer, iX, iY, (ColorTypes)GC.getInfoTypeForString("COLOR_HIGHLIGHT_TEXT"));

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		const CvPlayer& kPlayer = GET_PLAYER((PlayerTypes)iI);

		if (kPlayer.isAlive() && GET_TEAM(kPlayer.getTeam()).isHasMet(eHeirTeam) && GET_TEAM(kPlayer.getTeam()).isHasMet(eSpouseTeam))
		{
			bool bShowPlot = (pPlot != NULL && pPlot->isRevealed(kPlayer.getTeam(), false));
			gDLL->getInterfaceIFace()->addMessage((PlayerTypes)iI, false, GC.getEVENT_MESSAGE_TIME(), szBuffer, szSound, MESSAGE_TYPE_MAJOR_EVENT, bShowPlot ? ARTFILEMGR.getInterfaceArtInfo("WORLDBUILDER_CITY_EDIT")->getPath() : NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_HIGHLIGHT_TEXT"), bShowPlot ? iX : -1, bShowPlot ? iY : -1, bShowPlot, bShowPlot);
		}
	}
}


// --- CvPlayer

// The trait that lets the player marry and inherit, NO_TRAIT if none
TraitTypes CvPlayer::getMarriageTrait() const
{
	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	int iI;

	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		if (GC.getTraitInfo(aeTraits[iI]).getMarriageTurns() > 0)
		{
			return aeTraits[iI];
		}
	}

	return NO_TRAIT;
}

// The marriage that lets this player inherit from eSpouse, NULL if there is none (any more)
const CvMarriage* CvPlayer::getMarriage(PlayerTypes eSpouse) const
{
	int iI;

	for (iI = 0; iI < (int)m_aMarriages.size(); iI++)
	{
		const CvMarriage& kMarriage = m_aMarriages[iI];

		if (kMarriage.eSpouse == eSpouse && kMarriage.bActive && kMarriage.eTrait >= 0 && kMarriage.eTrait < GC.getNumTraitInfos())
		{
			return &kMarriage;
		}
	}

	return NULL;
}

// If a marriage made now would let this player inherit from ePlayer: the trait, the first marriage of the two, enough cities there,
// and this player may get cities at all (not in the One City Challenge)
bool CvPlayer::canInheritByMarriage(PlayerTypes ePlayer) const
{
	TraitTypes eTrait = getMarriageTrait();
	int iI;

	if (eTrait == NO_TRAIT || !canReceiveTradeCity())
	{
		return false;
	}

	for (iI = 0; iI < (int)m_aMarriages.size(); iI++)
	{
		if (m_aMarriages[iI].eSpouse == ePlayer)
		{
			return false;
		}
	}

	return (GET_PLAYER(ePlayer).getNumCities() >= std::max(2, GC.getTraitInfo(eTrait).getMarriageMinCities()));
}

// If the marriage is on the table of the trade screen (canTradeItem). The trait of one of the two is enough
bool CvPlayer::canMarry(PlayerTypes ePlayer) const
{
	const CvPlayer& kPlayer = GET_PLAYER(ePlayer);

	if (!isAlive() || !kPlayer.isAlive() || getTeam() == kPlayer.getTeam() || atWar(getTeam(), kPlayer.getTeam()))
	{
		return false;
	}

	if (isBarbarian() || isMinorCiv() || kPlayer.isBarbarian() || kPlayer.isMinorCiv())
	{
		return false;
	}

	return (canInheritByMarriage(ePlayer) || kPlayer.canInheritByMarriage(getID()));
}

bool CvPlayer::isMarried(PlayerTypes ePlayer) const
{
	return (getMarriage(ePlayer) != NULL || GET_PLAYER(ePlayer).getMarriage(getID()) != NULL);
}

// The turns until a marriage between the two ends, or how long one made now would last. 0 = neither
int CvPlayer::getMarriageTurns(PlayerTypes ePlayer) const
{
	const CvMarriage* pOurs = getMarriage(ePlayer);
	const CvMarriage* pTheirs = GET_PLAYER(ePlayer).getMarriage(getID());
	int iTurns = 0;

	if (pOurs != NULL || pTheirs != NULL)
	{
		if (pOurs != NULL)
		{
			iTurns = std::max(iTurns, pOurs->iStartTurn + getScaledMarriageTurns(pOurs->eTrait) - GC.getGameINLINE().getGameTurn());
		}
		if (pTheirs != NULL)
		{
			iTurns = std::max(iTurns, pTheirs->iStartTurn + getScaledMarriageTurns(pTheirs->eTrait) - GC.getGameINLINE().getGameTurn());
		}
		return std::max(1, iTurns);
	}

	if (canInheritByMarriage(ePlayer))
	{
		iTurns = getScaledMarriageTurns(getMarriageTrait());
	}
	if (GET_PLAYER(ePlayer).canInheritByMarriage(getID()))
	{
		iTurns = std::max(iTurns, getScaledMarriageTurns(GET_PLAYER(ePlayer).getMarriageTrait()));
	}

	return iTurns;
}

// What the marriage adds to the attitude, the same for both sides
int CvPlayer::getMarriageAttitude(PlayerTypes ePlayer) const
{
	const CvMarriage* pOurs = getMarriage(ePlayer);
	const CvMarriage* pTheirs = GET_PLAYER(ePlayer).getMarriage(getID());
	int iOurs = (pOurs != NULL) ? GC.getTraitInfo(pOurs->eTrait).getMarriageAttitudeChange() : 0;
	int iTheirs = (pTheirs != NULL) ? GC.getTraitInfo(pTheirs->eTrait).getMarriageAttitudeChange() : 0;

	return (iOurs != 0 && iTheirs != 0) ? std::max(iOurs, iTheirs) : (iOurs + iTheirs);
}

// The city that this player inherits next from eSpouse: the closest one to its own capital. The capital of eSpouse only with
// bCapital, and as the last one, so that eSpouse does not move its palace again and again
CvCity* CvPlayer::getMarriageCity(PlayerTypes eSpouse, bool bCapital) const
{
	CvCity* pCapital = getCapitalCity();
	CvCity* pLoopCity;
	CvCity* pBestCity = NULL;
	int iBestDistance = 0;
	int iLoop;

	for (pLoopCity = GET_PLAYER(eSpouse).firstCity(&iLoop); pLoopCity != NULL; pLoopCity = GET_PLAYER(eSpouse).nextCity(&iLoop))
	{
		if (!pLoopCity->isCapital())
		{
			int iDistance = (pCapital != NULL) ? plotDistance(pCapital->getX_INLINE(), pCapital->getY_INLINE(), pLoopCity->getX_INLINE(), pLoopCity->getY_INLINE()) : 0;

			if (pBestCity == NULL || iDistance < iBestDistance)
			{
				iBestDistance = iDistance;
				pBestCity = pLoopCity;
			}
		}
	}

	return (pBestCity == NULL && bCapital) ? GET_PLAYER(eSpouse).getCapitalCity() : pBestCity;
}

// From CvDeal::startTrade, once for each of the two: the player with the trait keeps the marriage
void CvPlayer::startMarriage(PlayerTypes eSpouse)
{
	CvMarriage kMarriage;

	if (!canInheritByMarriage(eSpouse))
	{
		return;
	}

	bool bMarried = isMarried(eSpouse);	// both have the trait, and the other one was first

	kMarriage.eTrait = getMarriageTrait();
	kMarriage.eSpouse = eSpouse;
	kMarriage.iStartTurn = GC.getGameINLINE().getGameTurn();
	kMarriage.bActive = true;
	kMarriage.bExtinct = false;
	m_aMarriages.push_back(kMarriage);

	if (!bMarried)
	{
		sendMarriageMessage(getID(), eSpouse, gDLL->getText("TXT_KEY_MISC_MARRIAGE_SIGNED", getCivilizationDescriptionKey(), GET_PLAYER(eSpouse).getCivilizationDescriptionKey()), "AS2D_WELOVEKING", NULL);
	}
}

// From CvTeam::declareWar: a war with the team ends the marriages with its players, and nothing is inherited
void CvPlayer::endMarriages(TeamTypes eTeam)
{
	int iI;

	for (iI = 0; iI < (int)m_aMarriages.size(); iI++)
	{
		if (m_aMarriages[iI].bActive && GET_PLAYER(m_aMarriages[iI].eSpouse).getTeam() == eTeam)
		{
			PlayerTypes eSpouse = m_aMarriages[iI].eSpouse;

			m_aMarriages[iI].bActive = false;
			sendMarriageMessage(getID(), eSpouse, gDLL->getText("TXT_KEY_MISC_MARRIAGE_WAR", getCivilizationDescriptionKey(), GET_PLAYER(eSpouse).getCivilizationDescriptionKey()), "AS2D_DEAL_CANCELLED", NULL);
		}
	}
}

// From CvPlayer::acquireCity: somebody has conquered the capital of this player. With Marriage/bExtinction the heirs get the rest of
// its cities at the start of their next turn. Not from a human, who would lose the game with it
void CvPlayer::startExtinctions()
{
	int iI, iJ;

	if (isHuman())
	{
		return;
	}

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		CvPlayer& kHeir = GET_PLAYER((PlayerTypes)iI);

		for (iJ = 0; iJ < (int)kHeir.m_aMarriages.size(); iJ++)
		{
			CvMarriage& kMarriage = kHeir.m_aMarriages[iJ];

			if (kMarriage.eSpouse == getID() && kHeir.isAlive() && kHeir.getMarriage(getID()) == &kMarriage && !kMarriage.bExtinct && GC.getTraitInfo(kMarriage.eTrait).isMarriageExtinction())
			{
				kMarriage.bExtinct = true;
			}
		}
	}
}

// The cities of the spouse go to this player, as in a trade: with their buildings, without a revolt. bAll: every city, else
// Marriage/iMaxCities
void CvPlayer::inheritCities(const CvMarriage& kMarriage, bool bAll)
{
	const CvTraitInfo& kTrait = GC.getTraitInfo(kMarriage.eTrait);
	CvPlayer& kSpouse = GET_PLAYER(kMarriage.eSpouse);
	int iCitiesLeft = bAll ? -1 : kTrait.getMarriageMaxCities();
	int iCities = 0;
	CvPlot* pPlot = NULL;
	CvCity* pCity;
	int iI;

	if (!bAll && kSpouse.getNumCities() < std::max(2, kTrait.getMarriageMinCities()))
	{
		iCitiesLeft = 0;
	}

	while (iCitiesLeft != 0 && canReceiveTradeCity())
	{
		pCity = getMarriageCity(kMarriage.eSpouse, bAll);
		if (pCity == NULL)
		{
			break;
		}

		pPlot = pCity->plot();
		if (!bAll)
		{
			sendMarriageMessage(getID(), kMarriage.eSpouse, gDLL->getText("TXT_KEY_MISC_MARRIAGE_CITY", getCivilizationDescriptionKey(), pCity->getNameKey(), kSpouse.getCivilizationDescriptionKey()), "AS2D_REVOLTEND", pPlot);
		}

		acquireCity(pCity, false, true, true);	// deletes the city of the old owner

		pCity = pPlot->getPlotCity();
		if (pCity == NULL || pCity->getOwnerINLINE() != getID())
		{
			break;
		}

		for (iI = 0; iI < kTrait.getMarriageGarrison(); iI++)
		{
			pCity->initConscriptedUnit();
		}

		iCities++;
		if (iCitiesLeft > 0)
		{
			iCitiesLeft--;
		}
	}

	if (iCities == 0)
	{
		sendMarriageMessage(getID(), kMarriage.eSpouse, gDLL->getText("TXT_KEY_MISC_MARRIAGE_NOTHING", getCivilizationDescriptionKey(), kSpouse.getCivilizationDescriptionKey()), "AS2D_DEAL_CANCELLED", NULL);
	}
	else if (bAll)
	{
		sendMarriageMessage(getID(), kMarriage.eSpouse, gDLL->getText("TXT_KEY_MISC_MARRIAGE_EXTINCT", kSpouse.getCivilizationDescriptionKey(), getCivilizationDescriptionKey(), iCities), "AS2D_REVOLTEND", pPlot);
	}
}

// From CvPlayer::doTurn, at the start of the turn of the heir
void CvPlayer::doMarriages()
{
	int iI;

	for (iI = 0; iI < (int)m_aMarriages.size(); iI++)
	{
		if (!m_aMarriages[iI].bActive)
		{
			continue;
		}

		CvMarriage kMarriage = m_aMarriages[iI];	// a copy: the cities that change hands may call anything
		bool bValid = (getMarriage(kMarriage.eSpouse) != NULL && GET_PLAYER(kMarriage.eSpouse).isAlive());
		TeamTypes eSpouseTeam = GET_PLAYER(kMarriage.eSpouse).getTeam();

		if (!bValid || eSpouseTeam == getTeam() || atWar(getTeam(), eSpouseTeam))
		{
			m_aMarriages[iI].bActive = false;
		}
		else if (kMarriage.bExtinct || GC.getGameINLINE().getGameTurn() >= kMarriage.iStartTurn + getScaledMarriageTurns(kMarriage.eTrait))
		{
			m_aMarriages[iI].bActive = false;
			inheritCities(kMarriage, kMarriage.bExtinct);
		}
	}
}


// --- CvTeam

// If a player of this team is going to inherit from a player of eTeam
bool CvTeam::isMarriageHeir(TeamTypes eTeam) const
{
	int iI, iJ;

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).isAlive() && GET_PLAYER((PlayerTypes)iI).getTeam() == getID())
		{
			for (iJ = 0; iJ < MAX_CIV_PLAYERS; iJ++)
			{
				if (GET_PLAYER((PlayerTypes)iJ).getTeam() == eTeam && GET_PLAYER((PlayerTypes)iI).getMarriage((PlayerTypes)iJ) != NULL)
				{
					return true;
				}
			}
		}
	}

	return false;
}


// --- the AI

// What the marriage with ePlayer is worth for this player in a deal: half of the city that an AI expects from it. Nothing for the
// other side, so the AI does not ask for gold: its attitude decides (AI_marriageTrade)
int CvPlayerAI::AI_marriageTradeVal(PlayerTypes ePlayer) const
{
	CvCity* pCity;
	int iValue;

	if (isHuman() || !canInheritByMarriage(ePlayer))
	{
		return 0;
	}

	pCity = getMarriageCity(ePlayer, false);
	if (pCity == NULL)
	{
		return 0;
	}

	iValue = AI_cityTradeVal(pCity) / 2;

	return (iValue - (iValue % GC.getDefineINT("DIPLOMACY_VALUE_REMAINDER")));
}

// Why the AI does not marry ePlayer: a war that it plans, its worst enemy, and Marriage/AttitudeThreshold of the trait of ePlayer. An
// AI that is the heir itself marries everybody but those it hates
DenialTypes CvPlayerAI::AI_marriageTrade(PlayerTypes ePlayer) const
{
	const CvPlayer& kPlayer = GET_PLAYER(ePlayer);
	const CvTeamAI& kTeam = GET_TEAM(getTeam());
	AttitudeTypes eAttitude;

	FAssertMsg(ePlayer != getID(), "shouldn't call this function on ourselves");

	if (isHuman())
	{
		return NO_DENIAL;
	}

	if (kTeam.AI_getWarPlan(kPlayer.getTeam()) != NO_WARPLAN)
	{
		return DENIAL_NO_GAIN;
	}

	if (kTeam.AI_getWorstEnemy() == kPlayer.getTeam())
	{
		return DENIAL_WORST_ENEMY;
	}

	eAttitude = AI_getAttitude(ePlayer);

	if (eAttitude == ATTITUDE_FURIOUS)
	{
		return DENIAL_ATTITUDE;
	}

	if (kPlayer.canInheritByMarriage(getID()) && eAttitude < GC.getTraitInfo(kPlayer.getMarriageTrait()).getMarriageAttitudeThreshold())
	{
		return DENIAL_ATTITUDE;
	}

	return NO_DENIAL;
}

// From AI_doDiplo, after the non-aggression pact: the AI with the trait proposes a marriage to ePlayer, about once in 10 turns. A human
// gets a dowry in gold with it, as far as the AI trades gold with it, and has a pause as after a request for a defensive pact.
// abContacted: the teams of humans that got a message this turn
void CvPlayerAI::AI_doMarriageDiplo(PlayerTypes ePlayer, bool* abContacted)
{
	CvPlayerAI& kPlayer = GET_PLAYER(ePlayer);
	CLinkList<TradeData> ourList;
	CLinkList<TradeData> theirList;
	CvDiploParameters* pDiplo;
	TradeData item;

	if (!canMarry(ePlayer) || !canInheritByMarriage(ePlayer) || AI_getContactTimer(ePlayer, CONTACT_DEFENSIVE_PACT) != 0)
	{
		return;
	}

	if (GC.getGameINLINE().getSorenRandNum(10, "AI Diplo Marriage") != 0)
	{
		return;
	}

	setTradeItem(&item, TRADE_MARRIAGE);

	if (!canTradeItem(ePlayer, item, true) || !kPlayer.canTradeItem(getID(), item, true))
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
		int iGold = std::min(AI_maxGoldTrade(ePlayer), (AI_marriageTradeVal(ePlayer) * 100) / std::max(1, AI_goldTradeValuePercent(ePlayer)));
		if (iGold > 0)
		{
			setTradeItem(&item, TRADE_GOLD, iGold);
			if (canTradeItem(ePlayer, item, true))
			{
				ourList.insertAtEnd(item);
			}
		}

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


// --- CvGameTextMgr

// "Austria inherits Pecs from Hungary" for both directions, as the map is now. A city that the active player does not know has no name
void CvGameTextMgr::setMarriageCityHelp(CvWStringBuffer& szBuffer, PlayerTypes eHeir, PlayerTypes eSpouse)
{
	const CvPlayer& kHeir = GET_PLAYER(eHeir);
	const CvMarriage* pMarriage = kHeir.getMarriage(eSpouse);
	TraitTypes eTrait = (pMarriage != NULL) ? pMarriage->eTrait : (kHeir.canInheritByMarriage(eSpouse) ? kHeir.getMarriageTrait() : NO_TRAIT);

	if (eTrait == NO_TRAIT)
	{
		return;
	}

	if (GC.getTraitInfo(eTrait).getMarriageMaxCities() != 0)
	{
		CvCity* pCity = kHeir.getMarriageCity(eSpouse, false);
		if (pCity != NULL && pCity->isRevealed(GC.getGameINLINE().getActiveTeam(), false))
		{
			szBuffer.append(NEWLINE);
			szBuffer.append(gDLL->getText("TXT_KEY_TRADE_MARRIAGE_CITY", kHeir.getCivilizationShortDescriptionKey(), pCity->getNameKey()));
		}
	}

	if (GC.getTraitInfo(eTrait).isMarriageExtinction() && !GET_PLAYER(eSpouse).isHuman())
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_TRADE_MARRIAGE_EXTINCTION", kHeir.getCivilizationShortDescriptionKey(), GET_PLAYER(eSpouse).getCivilizationShortDescriptionKey()));
	}
}

// Under the name of the leader ePlayer, for the marriage with the active player: the turns left and what is inherited
void CvGameTextMgr::setMarriageHelp(CvWStringBuffer& szBuffer, PlayerTypes ePlayer)
{
	PlayerTypes eActivePlayer = GC.getGameINLINE().getActivePlayer();

	if (eActivePlayer == NO_PLAYER || eActivePlayer == ePlayer || !GET_PLAYER(eActivePlayer).isMarried(ePlayer))
	{
		return;
	}

	szBuffer.append(NEWLINE);
	szBuffer.append(gDLL->getText("TXT_KEY_MISC_MARRIAGE_LEFT", GET_PLAYER(eActivePlayer).getMarriageTurns(ePlayer)));

	if (GET_PLAYER(eActivePlayer).getMarriage(ePlayer) != NULL)
	{
		setMarriageCityHelp(szBuffer, eActivePlayer, ePlayer);
	}
	if (GET_PLAYER(ePlayer).getMarriage(eActivePlayer) != NULL)
	{
		setMarriageCityHelp(szBuffer, ePlayer, eActivePlayer);
	}
}
