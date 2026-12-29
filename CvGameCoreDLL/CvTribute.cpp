// CvTribute.cpp (added by Trait Workshop)
//
// PeaceTribute of the traits: a player with the trait that makes peace with the better of the war (its war success of BtS is iMinWarSuccess or
// more above that of the enemy) gets a tribute from every player of the other team: iPayments times, iTurns turns apart, iPopulation
// citizens of the biggest city of the payer move to the capital of the player. The first ones come at the start of the next turn of the
// player. A war between the two ends the tribute.
// The tributes are saved with the player that gets them (CvPlayer::m_aTributes).

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvGameAI.h"
#include "CvTeamAI.h"
#include "CvPlayerAI.h"
#include "CvGameCoreUtils.h"
#include "CvGameTextMgr.h"
#include "CvInfos.h"
#include "CvDLLInterfaceIFaceBase.h"


// The turns between two payments, scaled by the growth percent of the game speed
static int getScaledTributeTurns(TraitTypes eTrait)
{
	return std::max(1, (GC.getTraitInfo(eTrait).getPeaceTributeTurns() * GC.getGameSpeedInfo(GC.getGameINLINE().getGameSpeedType()).getGrowthPercent()) / 100);
}

// A message for the player that gets the tribute and the one that pays: at once for the one that makes peace or war in its turn.
// A city shows where on the map
static void sendTributeMessage(PlayerTypes eReceiver, PlayerTypes ePayer, const CvWString& szBuffer, const TCHAR* szSound, const CvCity* pReceiverCity, const CvCity* pPayerCity)
{
	gDLL->getInterfaceIFace()->addMessage(eReceiver, GET_PLAYER(eReceiver).isTurnActive(), GC.getEVENT_MESSAGE_TIME(), szBuffer, szSound, MESSAGE_TYPE_MAJOR_EVENT, (pReceiverCity != NULL) ? ARTFILEMGR.getInterfaceArtInfo("WORLDBUILDER_CITY_EDIT")->getPath() : NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_GREEN"), (pReceiverCity != NULL) ? pReceiverCity->getX_INLINE() : -1, (pReceiverCity != NULL) ? pReceiverCity->getY_INLINE() : -1, (pReceiverCity != NULL), (pReceiverCity != NULL));
	gDLL->getInterfaceIFace()->addMessage(ePayer, GET_PLAYER(ePayer).isTurnActive(), GC.getEVENT_MESSAGE_TIME(), szBuffer, szSound, MESSAGE_TYPE_MAJOR_EVENT, (pPayerCity != NULL) ? ARTFILEMGR.getInterfaceArtInfo("WORLDBUILDER_CITY_EDIT")->getPath() : NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_RED"), (pPayerCity != NULL) ? pPayerCity->getX_INLINE() : -1, (pPayerCity != NULL) ? pPayerCity->getY_INLINE() : -1, (pPayerCity != NULL), (pPayerCity != NULL));
}


// --- CvPlayer

// The trait that gets tributes, NO_TRAIT if none
TraitTypes CvPlayer::getTributeTrait() const
{
	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	int iI;

	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		if (GC.getTraitInfo(aeTraits[iI]).getPeaceTributePayments() > 0)
		{
			return aeTraits[iI];
		}
	}

	return NO_TRAIT;
}

// How much war success against the team is missing for a tribute, if this player made peace now. 0: enough, -1: no trait or no war
int CvPlayer::getTributeWarSuccessLeft(TeamTypes eTeam) const
{
	TraitTypes eTrait = getTributeTrait();
	int iSuccess;

	if (eTrait == NO_TRAIT || eTeam == getTeam() || !atWar(getTeam(), eTeam))
	{
		return -1;
	}

	iSuccess = GET_TEAM(getTeam()).AI_getWarSuccess(eTeam) - GET_TEAM(eTeam).AI_getWarSuccess(getTeam());

	return std::max(0, std::max(1, GC.getTraitInfo(eTrait).getPeaceTributeMinWarSuccess()) - iSuccess);
}

// The tribute that ePayer pays to this player, NULL if there is none
const CvTribute* CvPlayer::getTribute(PlayerTypes ePayer) const
{
	int iI;

	for (iI = 0; iI < (int)m_aTributes.size(); iI++)
	{
		if (m_aTributes[iI].ePayer == ePayer && m_aTributes[iI].eTrait >= 0 && m_aTributes[iI].eTrait < GC.getNumTraitInfos())
		{
			return &m_aTributes[iI];
		}
	}

	return NULL;
}

int CvPlayer::getTributePaymentsLeft(PlayerTypes ePayer) const
{
	const CvTribute* pTribute = getTribute(ePayer);

	return (pTribute != NULL) ? pTribute->iPaymentsLeft : 0;
}

// The turns until the next payment
int CvPlayer::getTributeTurnsLeft(PlayerTypes ePayer) const
{
	const CvTribute* pTribute = getTribute(ePayer);

	return (pTribute != NULL) ? std::max(1, pTribute->iNextTurn - GC.getGameINLINE().getGameTurn()) : 0;
}

// From CvTeam::startTributes: the peace with the team begins, and the war success of the war is still there
void CvPlayer::startTributes(TeamTypes eTeam)
{
	CvTribute kTribute;
	int iI;

	if (!isAlive() || isBarbarian() || isMinorCiv() || getTributeWarSuccessLeft(eTeam) != 0)
	{
		return;
	}

	endTributes(eTeam);	// none is left from before the war

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		const CvPlayer& kPayer = GET_PLAYER((PlayerTypes)iI);

		if (kPayer.isAlive() && kPayer.getTeam() == eTeam && !kPayer.isMinorCiv() && kPayer.getNumCities() > 0)
		{
			kTribute.eTrait = getTributeTrait();
			kTribute.ePayer = (PlayerTypes)iI;
			kTribute.iNextTurn = GC.getGameINLINE().getGameTurn();
			kTribute.iPaymentsLeft = GC.getTraitInfo(kTribute.eTrait).getPeaceTributePayments();
			m_aTributes.push_back(kTribute);

			CvWString szBuffer = gDLL->getText("TXT_KEY_MISC_TRIBUTE_BEGINS", kPayer.getCivilizationDescriptionKey(), getCivilizationDescriptionKey(), kTribute.iPaymentsLeft);
			sendTributeMessage(getID(), (PlayerTypes)iI, szBuffer, "AS2D_DEAL_CANCELLED", NULL, NULL);
			GC.getGameINLINE().addReplayMessage(REPLAY_MESSAGE_MAJOR_EVENT, getID(), szBuffer, -1, -1, (ColorTypes)GC.getInfoTypeForString("COLOR_HIGHLIGHT_TEXT"));
		}
	}
}

// From CvTeam::declareWar: the players of the team pay no more
void CvPlayer::endTributes(TeamTypes eTeam)
{
	int iI;

	for (iI = (int)m_aTributes.size() - 1; iI >= 0; iI--)
	{
		PlayerTypes ePayer = m_aTributes[iI].ePayer;

		if (GET_PLAYER(ePayer).getTeam() == eTeam)
		{
			m_aTributes.erase(m_aTributes.begin() + iI);
			sendTributeMessage(getID(), ePayer, gDLL->getText("TXT_KEY_MISC_TRIBUTE_WAR", GET_PLAYER(ePayer).getCivilizationDescriptionKey(), getCivilizationDescriptionKey()), "AS2D_DEAL_CANCELLED", NULL, NULL);
		}
	}
}

// The citizens of the biggest city of the payer move to the capital of this player. The city keeps one citizen at least
void CvPlayer::collectTribute(const CvTribute& kTribute)
{
	CvPlayer& kPayer = GET_PLAYER(kTribute.ePayer);
	CvCity* pCapital = getCapitalCity();
	CvCity* pLoopCity;
	CvCity* pCity = NULL;
	int iPopulation;
	int iLoop;

	for (pLoopCity = kPayer.firstCity(&iLoop); pLoopCity != NULL; pLoopCity = kPayer.nextCity(&iLoop))
	{
		if (pCity == NULL || pLoopCity->getPopulation() > pCity->getPopulation())
		{
			pCity = pLoopCity;
		}
	}

	iPopulation = (pCity != NULL) ? std::min(GC.getTraitInfo(kTribute.eTrait).getPeaceTributePopulation(), pCity->getPopulation() - 1) : 0;

	if (iPopulation <= 0)
	{
		sendTributeMessage(getID(), kTribute.ePayer, gDLL->getText("TXT_KEY_MISC_TRIBUTE_NOTHING", kPayer.getCivilizationDescriptionKey(), getCivilizationDescriptionKey(), kTribute.iPaymentsLeft), "AS2D_DEAL_CANCELLED", NULL, NULL);
		return;
	}

	pCity->changePopulation(-iPopulation);
	pCapital->changePopulation(iPopulation);

	sendTributeMessage(getID(), kTribute.ePayer, gDLL->getText("TXT_KEY_MISC_TRIBUTE_PAID", pCity->getNameKey(), pCapital->getNameKey(), iPopulation, kTribute.iPaymentsLeft), "AS2D_REVOLTEND", pCapital, pCity);
}

// From CvPlayer::doTurn, at the start of the turn of the player that gets the tributes
void CvPlayer::doTributes()
{
	int iI;

	for (iI = (int)m_aTributes.size() - 1; iI >= 0; iI--)
	{
		CvTribute kTribute = m_aTributes[iI];
		TeamTypes ePayerTeam = GET_PLAYER(kTribute.ePayer).getTeam();

		if (getTribute(kTribute.ePayer) == NULL || !GET_PLAYER(kTribute.ePayer).isAlive() || ePayerTeam == getTeam() || atWar(getTeam(), ePayerTeam))
		{
			m_aTributes.erase(m_aTributes.begin() + iI);
		}
		else if (GC.getGameINLINE().getGameTurn() >= kTribute.iNextTurn && getCapitalCity() != NULL)
		{
			kTribute.iPaymentsLeft--;
			kTribute.iNextTurn = GC.getGameINLINE().getGameTurn() + getScaledTributeTurns(kTribute.eTrait);

			if (kTribute.iPaymentsLeft > 0)
			{
				m_aTributes[iI] = kTribute;
			}
			else
			{
				m_aTributes.erase(m_aTributes.begin() + iI);
			}

			collectTribute(kTribute);
		}
	}
}


// --- CvTeam

// From makePeace, before the war success is reset, for both sides. A tribute from before the war ended with the war
void CvTeam::startTributes(TeamTypes eTeam)
{
	int iI;

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).getTeam() == getID())
		{
			GET_PLAYER((PlayerTypes)iI).startTributes(eTeam);
		}
		else if (GET_PLAYER((PlayerTypes)iI).getTeam() == eTeam)
		{
			GET_PLAYER((PlayerTypes)iI).startTributes(getID());
		}
	}
}


// --- CvGameTextMgr

// Under the name of the leader ePlayer: the tribute between it and the active player, and in a war of the active player with PeaceTribute if
// peace now would bring one
void CvGameTextMgr::setTributeHelp(CvWStringBuffer& szBuffer, PlayerTypes ePlayer)
{
	PlayerTypes eActivePlayer = GC.getGameINLINE().getActivePlayer();
	int iSuccessLeft;

	if (eActivePlayer == NO_PLAYER || eActivePlayer == ePlayer)
	{
		return;
	}

	const CvPlayer& kActivePlayer = GET_PLAYER(eActivePlayer);
	const CvPlayer& kPlayer = GET_PLAYER(ePlayer);

	if (kActivePlayer.getTributePaymentsLeft(ePlayer) > 0)
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_TRIBUTE_GET", kActivePlayer.getTributePaymentsLeft(ePlayer), kActivePlayer.getTributeTurnsLeft(ePlayer)));
	}
	if (kPlayer.getTributePaymentsLeft(eActivePlayer) > 0)
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_TRIBUTE_PAY", kPlayer.getTributePaymentsLeft(eActivePlayer), kPlayer.getTributeTurnsLeft(eActivePlayer)));
	}

	iSuccessLeft = kActivePlayer.getTributeWarSuccessLeft(kPlayer.getTeam());
	if (iSuccessLeft >= 0)
	{
		szBuffer.append(NEWLINE);
		szBuffer.append((iSuccessLeft == 0) ? gDLL->getText("TXT_KEY_MISC_TRIBUTE_READY") : gDLL->getText("TXT_KEY_MISC_TRIBUTE_SUCCESS_LEFT", iSuccessLeft));
	}
}
