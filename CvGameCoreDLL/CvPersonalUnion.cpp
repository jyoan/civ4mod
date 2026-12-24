// CvPersonalUnion.cpp (added by Trait Workshop)
//
// PersonalUnion of the traits: one ruler of two civilizations. When the player founds its first city, a second civilization joins the
// game in a free player slot as a member of its team (CvPlayer::doPersonalUnion), so the two share the research and are never at war.
// The player with the trait is the head of the union (m_bUnionHead), and both know each other by m_eUnionPlayer.
//
// bPlayBoth: a human plays both in a single player game (m_bUnionHuman). The second civilization is human for the DLL
// (CvPlayer::updateHuman), while its slot stays the one of a computer player. Its turn comes right after the turn of the head
// (CvPlayer::getNextTurnPlayer), and the active player of the interface changes with it, as in a hot seat game
// (CvGame::updateUnionActivePlayer). During the turns of the others the head is the active player.
//
// bShareGold: while a trade network connects the two capitals, the gold of a player is the sum of the two purses
// (CvPlayer::getUnionGold in getGold), and what one purse lacks comes from the other one (payFromUnionGold in setGold).
// bShareBonuses: while they are connected, the capital of each one counts the resources of the other network, like imported ones
// (m_paiUnionBonus in CvPlot::updatePlotGroupBonus), made again at the start of the turns of the two (updateUnionBonuses).

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvGameAI.h"
#include "CvTeamAI.h"
#include "CvPlayerAI.h"
#include "CvInitCore.h"
#include "CvMap.h"
#include "CvPlot.h"
#include "CvArtFileMgr.h"
#include "CvGameCoreUtils.h"
#include "CvInfos.h"
#include "CvDLLInterfaceIFaceBase.h"


// --- The start of the union

// When the player founds its first city. Once per player, with the first trait that has PersonalUnion. Nothing happens when no player
// slot is free, when no leader is left, or when no plot is near the city
void CvPlayer::doPersonalUnion(CvCity* pCity)
{
	CvPlot* pFallbackPlot;
	CvPlot* pStartPlot;
	PlayerTypes eNewPlayer;
	CivilizationTypes eCiv;
	LeaderHeadTypes eLeader;
	TraitTypes eTrait;
	std::vector<int> aiNoCandidates;
	int iRange;
	int iMinRange;
	int iI;

	if (m_bPersonalUnionDone || pCity == NULL || isBarbarian() || isMinorCiv())
	{
		return;
	}

	eTrait = findTraitWithFlag(&CvTraitInfo::isPersonalUnion);
	if (eTrait == NO_TRAIT)
	{
		return;
	}

	m_bPersonalUnionDone = true;

	CvTraitInfo& kTrait = GC.getTraitInfo(eTrait);
	iRange = std::max(1, kTrait.getPersonalUnionRange());
	iMinRange = range(kTrait.getPersonalUnionMinRange(), 1, iRange);

	// Closer than iMinRange only when there is no other place
	pFallbackPlot = findFoundingVassalPlot(pCity, iRange, NO_PLAYER, iMinRange);
	if (pFallbackPlot == NULL)
	{
		iMinRange = std::min(3, iRange);
		pFallbackPlot = findFoundingVassalPlot(pCity, iRange, NO_PLAYER, iMinRange);
		if (pFallbackPlot == NULL)
		{
			return;
		}
	}

	eNewPlayer = findJoiningPlayerSlot();
	if (eNewPlayer == NO_PLAYER)
	{
		return;
	}

	// The civilization may be in the game twice (another ruler plays it already)
	if (!chooseJoiningCivAndLeader((CivilizationTypes)kTrait.getPersonalUnionCivilization(), aiNoCandidates, (LeaderHeadTypes)kTrait.getPersonalUnionLeader(), eCiv, eLeader, true))
	{
		return;
	}

	initJoiningPlayer(eNewPlayer, eCiv, eLeader, NO_HANDICAP);

	CvPlayer& kNewPlayer = GET_PLAYER(eNewPlayer);
	kNewPlayer.m_bPersonalUnionDone = true;
	kNewPlayer.m_bFoundingVassalDone = false;	// its civilization keeps all its own abilities
	kNewPlayer.m_bFoundingOverlordDone = false;
	kNewPlayer.m_eUnionPlayer = getID();
	kNewPlayer.m_bUnionHead = false;
	m_eUnionPlayer = eNewPlayer;
	m_bUnionHead = true;

	if (kTrait.isPersonalUnionPlayBoth() && isHuman() && !GC.getGameINLINE().isGameMultiPlayer())
	{
		m_bUnionHuman = true;
		kNewPlayer.m_bUnionHuman = true;
		kNewPlayer.updateHuman();

		// The same difficulty, with its starting gold
		GC.getInitCore().setHandicap(eNewPlayer, getHandicapType());
		kNewPlayer.initFreeState();
	}

	pStartPlot = findFoundingVassalPlot(pCity, iRange, eNewPlayer, iMinRange);
	if (pStartPlot == NULL)
	{
		pStartPlot = pFallbackPlot;
	}
	kNewPlayer.setStartingPlot(pStartPlot, true);

	// One team, with the starting techs of both civilizations, as in a team game
	kNewPlayer.addStartingTechs();
	GET_TEAM(getTeam()).addTeam(kNewPlayer.getTeam());

	kNewPlayer.addStartingUnits();
	kNewPlayer.doRandomBasicTraits();

	// The message, to the players that know this team (as doFoundingVassal)
	CvWString szMessage = gDLL->getText("TXT_KEY_MISC_PERSONAL_UNION_JOINED", GC.getLeaderHeadInfo(eLeader).getTextKeyWide(), GC.getCivilizationInfo(eCiv).getShortDescriptionKey(), getNameKey());
	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).isAlive() && (GET_PLAYER((PlayerTypes)iI).getTeam() == getTeam() || GET_TEAM(GET_PLAYER((PlayerTypes)iI).getTeam()).isHasMet(getTeam())))
		{
			gDLL->getInterfaceIFace()->addMessage((PlayerTypes)iI, false, GC.getEVENT_MESSAGE_TIME(), szMessage, "AS2D_REVOLTEND", MESSAGE_TYPE_MAJOR_EVENT, ARTFILEMGR.getInterfaceArtInfo("INTERFACE_CITY_BAR_CAPITAL_TEXTURE")->getPath(), (ColorTypes)GC.getInfoTypeForString("COLOR_HIGHLIGHT_TEXT"), pStartPlot->getX_INLINE(), pStartPlot->getY_INLINE(), true, true);
		}
	}
	GC.getGameINLINE().addReplayMessage(REPLAY_MESSAGE_MAJOR_EVENT, getID(), szMessage, pStartPlot->getX_INLINE(), pStartPlot->getY_INLINE(), (ColorTypes)GC.getInfoTypeForString("COLOR_HIGHLIGHT_TEXT"));

	GC.getGameINLINE().updateScore(true);
}

// A human who played both plays only this one from now on, and an AI the other one (the slots as in CvGame::nextActivePlayer)
void CvPlayer::endUnionHuman()
{
	if (!m_bUnionHuman)
	{
		return;
	}

	CvPlayer& kOther = GET_PLAYER(m_eUnionPlayer);

	// While both are human
	GC.getGameINLINE().setActivePlayer(getID(), true);

	if (!m_bUnionHead)
	{
		GC.getInitCore().setSlotStatus(kOther.getID(), SS_COMPUTER);
		GC.getInitCore().setSlotStatus(getID(), SS_TAKEN);
	}

	m_bUnionHuman = false;
	kOther.m_bUnionHuman = false;
	updateHuman();
	kOther.updateHuman();
}

// One of the two dies (setAlive): the other one goes on alone
void CvPlayer::endPersonalUnion()
{
	std::vector<int> aiNoBonuses(GC.getNumBonusInfos(), 0);

	if (m_eUnionPlayer == NO_PLAYER)
	{
		return;
	}

	CvPlayer& kOther = GET_PLAYER(m_eUnionPlayer);

	setUnionBonuses(aiNoBonuses);
	kOther.setUnionBonuses(aiNoBonuses);
	kOther.endUnionHuman();

	m_eUnionPlayer = NO_PLAYER;
	m_bUnionHead = false;
	m_bUnionLinked = false;
	kOther.m_eUnionPlayer = NO_PLAYER;
	kOther.m_bUnionHead = false;
	kOther.m_bUnionLinked = false;
}

PlayerTypes CvPlayer::getUnionPlayer() const
{
	return m_eUnionPlayer;
}

bool CvPlayer::isUnionHead() const
{
	return m_bUnionHead;
}

bool CvPlayer::isUnionHuman() const
{
	return m_bUnionHuman;
}


// --- The two turns

// The second civilization of a human: its turn is not in the order of the players but right after the turn of the head
bool CvPlayer::isUnionSecondTurn() const
{
	return (m_bUnionHuman && !m_bUnionHead && m_eUnionPlayer != NO_PLAYER && GET_PLAYER(m_eUnionPlayer).isAlive());
}

// The one of the two that the human does not play at the moment: the talks of the others open for the active player only (canContact).
// The active player decides here about the game, which is safe as a human plays both only in single player games
bool CvPlayer::isUnionWaiting() const
{
	return (m_bUnionHuman && GC.getGameINLINE().getActivePlayer() != getID());
}

// The player whose turn comes after the turn of this one, MAX_PLAYERS when there is none
int CvPlayer::getNextTurnPlayer() const
{
	int iLast = getID();
	int iI;

	if (m_bUnionHuman && m_eUnionPlayer != NO_PLAYER && GET_PLAYER(m_eUnionPlayer).isAlive())
	{
		if (m_bUnionHead)
		{
			return m_eUnionPlayer;
		}
		iLast = m_eUnionPlayer;
	}

	for (iI = iLast + 1; iI < MAX_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).isAlive() && !GET_PLAYER((PlayerTypes)iI).isUnionSecondTurn())
		{
			return iI;
		}
	}

	return MAX_PLAYERS;
}

// The active player of the interface is the one of the two whose turn it is, and the head during the turns of the others. Called when a
// turn begins or ends, and by CvGame::update for a game loaded during the second turn
void CvGame::updateUnionActivePlayer()
{
	PlayerTypes eActive = getActivePlayer();

	if (eActive == NO_PLAYER || !GET_PLAYER(eActive).isUnionHuman())
	{
		return;
	}

	PlayerTypes eOther = GET_PLAYER(eActive).getUnionPlayer();
	PlayerTypes eHead = GET_PLAYER(eActive).isUnionHead() ? eActive : eOther;
	PlayerTypes eSecond = GET_PLAYER(eActive).isUnionHead() ? eOther : eActive;
	PlayerTypes eWanted = GET_PLAYER(eSecond).isTurnActive() ? eSecond : eHead;

	if (eWanted != eActive)
	{
		setActivePlayer(eWanted, true);
	}
}

// The turn of one of the two begins (setTurnActive)
void CvPlayer::startPersonalUnionTurn(bool bDoTurn)
{
	CvCity* pCapital;
	CvPlot* pPlot;

	if (m_eUnionPlayer == NO_PLAYER)
	{
		return;
	}

	GC.getGameINLINE().updateUnionActivePlayer();

	if (!bDoTurn)
	{
		return;
	}

	updatePersonalUnion();

	// The human sees whose turn it is
	if (m_bUnionHuman && GC.getGameINLINE().getActivePlayer() == getID())
	{
		pCapital = getCapitalCity();
		pPlot = (pCapital != NULL) ? pCapital->plot() : getStartingPlot();
		if (pPlot != NULL && GC.IsGraphicsInitialized())
		{
			gDLL->getInterfaceIFace()->lookAt(pPlot->getPoint(), CAMERALOOKAT_NORMAL);
		}
		gDLL->getInterfaceIFace()->addMessage(getID(), true, GC.getEVENT_MESSAGE_TIME(), gDLL->getText("TXT_KEY_MISC_PERSONAL_UNION_TURN", getNameKey(), getCivilizationShortDescriptionKey()), NULL, MESSAGE_TYPE_DISPLAY_ONLY, NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_HIGHLIGHT_TEXT"));
	}
}


// --- What the two share

// A trade network connects the two capitals
bool CvPlayer::isUnionLinked() const
{
	CvCity* pCapital;
	CvCity* pOtherCapital;

	if (m_eUnionPlayer == NO_PLAYER || !isAlive() || !GET_PLAYER(m_eUnionPlayer).isAlive())
	{
		return false;
	}

	pCapital = getCapitalCity();
	pOtherCapital = GET_PLAYER(m_eUnionPlayer).getCapitalCity();

	return (pCapital != NULL && pOtherCapital != NULL && pCapital->plot()->isConnectedTo(pOtherCapital));
}

// The traits of the head decide what is shared
bool CvPlayer::hasUnionFlag(bool (CvTraitInfo::*pGetter)() const) const
{
	if (m_eUnionPlayer == NO_PLAYER)
	{
		return false;
	}

	return m_bUnionHead ? hasTraitFlag(pGetter) : GET_PLAYER(m_eUnionPlayer).hasTraitFlag(pGetter);
}

// The purse of the other civilization, 0 while it is not shared (getGold)
int CvPlayer::getUnionGold() const
{
	if (m_eUnionPlayer == NO_PLAYER || !isUnionLinked() || !hasUnionFlag(&CvTraitInfo::isPersonalUnionShareGold))
	{
		return 0;
	}

	return GET_PLAYER(m_eUnionPlayer).m_iGold;
}

// The own purse is empty: the other one pays (setGold)
void CvPlayer::payFromUnionGold()
{
	int iPaid;

	if (m_iGold < 0 && m_eUnionPlayer != NO_PLAYER)
	{
		iPaid = std::min(-m_iGold, getUnionGold());
		if (iPaid > 0)
		{
			GET_PLAYER(m_eUnionPlayer).m_iGold -= iPaid;
			m_iGold += iPaid;
		}
	}
}

// The resources of the other civilization that the capital counts (CvPlot::updatePlotGroupBonus). Less than 0 when the other one has
// traded away more than its own
int CvPlayer::getUnionBonus(BonusTypes eBonus) const
{
	FAssertMsg(eBonus >= 0, "eBonus is expected to be non-negative (invalid Index)");
	FAssertMsg(eBonus < GC.getNumBonusInfos(), "eBonus is expected to be within maximum bounds (invalid Index)");
	return m_paiUnionBonus[eBonus];
}

void CvPlayer::setUnionBonuses(const std::vector<int>& aiBonuses)
{
	CvCity* pCapital;
	bool bChange = false;
	int iI;

	for (iI = 0; iI < GC.getNumBonusInfos(); iI++)
	{
		bChange = bChange || (m_paiUnionBonus[iI] != aiBonuses[iI]);
	}
	if (!bChange)
	{
		return;
	}

	// As changeBonusImport
	pCapital = getCapitalCity();
	if (pCapital != NULL)
	{
		pCapital->plot()->updatePlotGroupBonus(false);
	}
	for (iI = 0; iI < GC.getNumBonusInfos(); iI++)
	{
		m_paiUnionBonus[iI] = aiBonuses[iI];
	}
	if (pCapital != NULL)
	{
		pCapital->plot()->updatePlotGroupBonus(true);
	}
}

// Each capital gets what the network of the other one has without the union, so both count the same sum
void CvPlayer::updateUnionBonuses(bool bShare)
{
	std::vector<int> aiOurs(GC.getNumBonusInfos(), 0);
	std::vector<int> aiTheirs(GC.getNumBonusInfos(), 0);
	int iI;

	CvPlayer& kOther = GET_PLAYER(m_eUnionPlayer);

	if (bShare)
	{
		for (iI = 0; iI < GC.getNumBonusInfos(); iI++)
		{
			aiOurs[iI] = getNumAvailableBonuses((BonusTypes)iI) - getUnionBonus((BonusTypes)iI);
			aiTheirs[iI] = kOther.getNumAvailableBonuses((BonusTypes)iI) - kOther.getUnionBonus((BonusTypes)iI);
		}
	}

	setUnionBonuses(aiTheirs);
	kOther.setUnionBonuses(aiOurs);
}

// At the start of the turns of the two: the shared resources, and a message when the connection is made or lost
void CvPlayer::updatePersonalUnion()
{
	bool bLinked = isUnionLinked();
	bool bShareGold = hasUnionFlag(&CvTraitInfo::isPersonalUnionShareGold);
	bool bShareBonuses = hasUnionFlag(&CvTraitInfo::isPersonalUnionShareBonuses);

	updateUnionBonuses(bLinked && bShareBonuses);

	if (bLinked != m_bUnionLinked)
	{
		m_bUnionLinked = bLinked;
		GET_PLAYER(m_eUnionPlayer).m_bUnionLinked = bLinked;

		if (bShareGold || bShareBonuses)
		{
			gDLL->getInterfaceIFace()->addMessage(getID(), false, GC.getEVENT_MESSAGE_TIME(), gDLL->getText(bLinked ? "TXT_KEY_MISC_PERSONAL_UNION_LINKED" : "TXT_KEY_MISC_PERSONAL_UNION_UNLINKED"), NULL, MESSAGE_TYPE_MINOR_EVENT, NULL, (ColorTypes)GC.getInfoTypeForString(bLinked ? "COLOR_GREEN" : "COLOR_RED"));
		}
	}
}
