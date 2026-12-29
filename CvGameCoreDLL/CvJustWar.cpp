// CvJustWar.cpp (added by Trait Workshop)
//
// JustWar of the traits: the causes the player has against an enemy, for each enemy on its own:
//   defense      the enemy declared its war on us
//   recovery     the enemy holds a city that was ours and that we did not give away
//   punishment   the enemy declared a war on somebody else and that war goes on. Not a war against one that began a war itself, and
//                not a war against our own enemy
// A master and its vassals are one side: the cause against one of them counts for all. Barbarians and minor civilizations have none.
// With a cause: ConditionalCombat/iJustWar of the promotions (for each cause), no war weariness from that enemy (bNoWarWeariness), and
// the friends of the enemy do not mind that we declared the war (bNoAttitudePenalty).
// The causes of the wars that go on are kept in CvPlayer::m_aiJustWarCauses (saved): CvGame::updateJustWars runs at every event that can
// change them, so all the computers of a multiplayer game have the same. The texts and the AI look at the situation of now
// (calculateJustWarCauses), which also works before a war.

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvGameAI.h"
#include "CvTeamAI.h"
#include "CvPlayerAI.h"
#include "CvGameCoreUtils.h"
#include "CvGameTextMgr.h"
#include "CvInfos.h"
#include "CvDLLInterfaceIFaceBase.h"


// The head of the side the team fights on: the master of a vassal, else the team itself
static TeamTypes getSideLeader(TeamTypes eTeam)
{
	int iI;

	for (iI = 0; iI < MAX_CIV_TEAMS; iI++)
	{
		if (iI != eTeam && GET_TEAM((TeamTypes)iI).isAlive() && GET_TEAM(eTeam).isVassal((TeamTypes)iI))
		{
			return (TeamTypes)iI;
		}
	}

	return eTeam;
}

static bool isOnSide(TeamTypes eTeam, TeamTypes eSideLeader)
{
	return (GET_TEAM(eTeam).isAlive() && !GET_TEAM(eTeam).isMinorCiv() && getSideLeader(eTeam) == eSideLeader);
}

// The team declared a war that goes on
static bool isAggressor(TeamTypes eTeam)
{
	int iI;

	for (iI = 0; iI < MAX_CIV_TEAMS; iI++)
	{
		if (iI != eTeam && GET_TEAM((TeamTypes)iI).isAlive() && !GET_TEAM((TeamTypes)iI).isMinorCiv())
		{
			if (atWar(eTeam, (TeamTypes)iI) && GET_TEAM(eTeam).isWarDeclaredOn((TeamTypes)iI))
			{
				return true;
			}
		}
	}

	return false;
}

// A team of the side declared the war with eTarget that goes on
static bool isWarDeclaredBySide(TeamTypes eSideLeader, TeamTypes eTarget)
{
	int iI;

	for (iI = 0; iI < MAX_CIV_TEAMS; iI++)
	{
		if (isOnSide((TeamTypes)iI, eSideLeader) && atWar((TeamTypes)iI, eTarget) && GET_TEAM((TeamTypes)iI).isWarDeclaredOn(eTarget))
		{
			return true;
		}
	}

	return false;
}

// The cities of the side that a player of our team had and did not give away. ppFirst: the first one, or NULL
static int countLostCities(TeamTypes eOurTeam, TeamTypes eSideLeader, const CvCity** ppFirst)
{
	const CvCity* pLoopCity;
	int iCount = 0;
	int iLoop;
	int iI, iJ;

	if (ppFirst != NULL)
	{
		*ppFirst = NULL;
	}

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		if (!GET_PLAYER((PlayerTypes)iI).isAlive() || !isOnSide(GET_PLAYER((PlayerTypes)iI).getTeam(), eSideLeader))
		{
			continue;
		}

		for (pLoopCity = GET_PLAYER((PlayerTypes)iI).firstCity(&iLoop); pLoopCity != NULL; pLoopCity = GET_PLAYER((PlayerTypes)iI).nextCity(&iLoop))
		{
			for (iJ = 0; iJ < MAX_CIV_PLAYERS; iJ++)
			{
				if (GET_PLAYER((PlayerTypes)iJ).getTeam() == eOurTeam && pLoopCity->isEverOwned((PlayerTypes)iJ) && !pLoopCity->isCededBy((PlayerTypes)iJ))
				{
					if (ppFirst != NULL && *ppFirst == NULL)
					{
						*ppFirst = pLoopCity;
					}
					iCount++;
					break;
				}
			}
		}
	}

	return iCount;
}

// The civilizations the side declared a war on that goes on, those that we know and that count for the punishment. peFirst: the
// first one, or NO_TEAM
static int countVictims(TeamTypes eOurTeam, TeamTypes eSideLeader, TeamTypes* peFirst)
{
	TeamTypes eOurLeader = getSideLeader(eOurTeam);
	int iCount = 0;
	int iI;

	if (peFirst != NULL)
	{
		*peFirst = NO_TEAM;
	}

	for (iI = 0; iI < MAX_CIV_TEAMS; iI++)
	{
		TeamTypes eVictim = (TeamTypes)iI;

		if (!GET_TEAM(eVictim).isAlive() || GET_TEAM(eVictim).isMinorCiv() || getSideLeader(eVictim) == eOurLeader || getSideLeader(eVictim) == eSideLeader)
		{
			continue;
		}

		if (GET_TEAM(eOurTeam).isHasMet(eVictim) && !atWar(eOurTeam, eVictim) && !isAggressor(eVictim) && isWarDeclaredBySide(eSideLeader, eVictim))
		{
			if (peFirst != NULL && *peFirst == NO_TEAM)
			{
				*peFirst = eVictim;
			}
			iCount++;
		}
	}

	return iCount;
}

static int countCauses(int iCauses)
{
	int iCount = 0;
	int iI;

	for (iI = 0; iI < NUM_JUST_WAR_TYPES; iI++)
	{
		if ((iCauses & (1 << iI)) != 0)
		{
			iCount++;
		}
	}

	return iCount;
}


// --- CvPlayer

// The causes against the team in the situation of now, as bits of JustWarTypes: also for a war that has not begun. 0: none, or no
// trait with JustWar
int CvPlayer::calculateJustWarCauses(TeamTypes eTeam) const
{
	TeamTypes eSideLeader;
	int iCauses = 0;

	if (eTeam < 0 || eTeam >= MAX_CIV_TEAMS || eTeam == getTeam() || !isAlive() || !hasTraitFlag(&CvTraitInfo::isJustWar))
	{
		return 0;
	}

	if (isBarbarian() || isMinorCiv() || !GET_TEAM(eTeam).isAlive() || GET_TEAM(eTeam).isMinorCiv())
	{
		return 0;
	}

	eSideLeader = getSideLeader(eTeam);
	if (eSideLeader == getSideLeader(getTeam()))
	{
		return 0;
	}

	if (hasTraitFlag(&CvTraitInfo::isJustWarDefense) && isWarDeclaredBySide(eSideLeader, getTeam()))
	{
		iCauses |= (1 << JUST_WAR_DEFENSE);
	}

	if (hasTraitFlag(&CvTraitInfo::isJustWarRecovery) && countLostCities(getTeam(), eSideLeader, NULL) > 0)
	{
		iCauses |= (1 << JUST_WAR_RECOVERY);
	}

	if (hasTraitFlag(&CvTraitInfo::isJustWarPunishment) && countVictims(getTeam(), eSideLeader, NULL) > 0)
	{
		iCauses |= (1 << JUST_WAR_PUNISHMENT);
	}

	return iCauses;
}

// The causes of the war with the team that goes on, 0 without a war
int CvPlayer::getJustWarCauses(TeamTypes eTeam) const
{
	return (eTeam >= 0 && eTeam < MAX_TEAMS) ? m_aiJustWarCauses[eTeam] : 0;
}

bool CvPlayer::isJustWar(TeamTypes eTeam) const
{
	return (getJustWarCauses(eTeam) != 0);
}

// The combat % a unit with the promotions of the traits has against the team in a war of now: for the texts
int CvPlayer::getJustWarCombatPercent(TeamTypes eTeam) const
{
	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	int iCauses = countCauses(calculateJustWarCauses(eTeam));
	int iPercent = 0;
	int iI, iJ, iSet;

	if (iCauses == 0)
	{
		return 0;
	}

	for (iI = 0; iI < GC.getNumPromotionInfos(); iI++)
	{
		if (GC.getPromotionInfo((PromotionTypes)iI).getJustWarCombatPercent() == 0)
		{
			continue;
		}

		bool bFree = false;
		for (iJ = 0; iJ < (int)aeTraits.size() && !bFree; iJ++)
		{
			const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iJ]);

			bFree = (kTrait.isFreePromotion(iI) != 0);
			for (iSet = 0; iSet < kTrait.getNumFreePromotionSets() && !bFree; iSet++)
			{
				bFree = kTrait.isFreePromotionSetPromotion(iSet, iI);
			}
		}

		if (bFree)
		{
			iPercent += GC.getPromotionInfo((PromotionTypes)iI).getJustWarCombatPercent();
		}
	}

	return iPercent * iCauses;
}

// The causes of now for the texts, as "defense (they declared war on you), recovery (they hold The Hague)". Empty: no cause
CvWString CvPlayer::getJustWarCausesText(TeamTypes eTeam) const
{
	CvWString szBuffer;
	CvWString szCause;
	CvWString szSeparator = gDLL->getText("TXT_KEY_JUST_WAR_SEPARATOR");
	int iCauses = calculateJustWarCauses(eTeam);
	int iCount;

	if ((iCauses & (1 << JUST_WAR_DEFENSE)) != 0)
	{
		szBuffer += gDLL->getText("TXT_KEY_JUST_WAR_DEFENSE");
	}

	if ((iCauses & (1 << JUST_WAR_RECOVERY)) != 0)
	{
		const CvCity* pCity = NULL;
		iCount = countLostCities(getTeam(), getSideLeader(eTeam), &pCity);
		if (pCity != NULL)
		{
			szCause = (iCount > 1) ? gDLL->getText("TXT_KEY_JUST_WAR_RECOVERY_CITIES", pCity->getNameKey(), iCount) : gDLL->getText("TXT_KEY_JUST_WAR_RECOVERY", pCity->getNameKey());
			szBuffer += (szBuffer.empty() ? CvWString(L"") : szSeparator) + szCause;
		}
	}

	if ((iCauses & (1 << JUST_WAR_PUNISHMENT)) != 0)
	{
		TeamTypes eVictim = NO_TEAM;
		iCount = countVictims(getTeam(), getSideLeader(eTeam), &eVictim);
		if (eVictim != NO_TEAM)
		{
			CvWString szVictim = GET_PLAYER(GET_TEAM(eVictim).getLeaderID()).getCivilizationShortDescription();
			szCause = (iCount > 1) ? gDLL->getText("TXT_KEY_JUST_WAR_PUNISHMENT_CIVS", szVictim.GetCString(), iCount) : gDLL->getText("TXT_KEY_JUST_WAR_PUNISHMENT", szVictim.GetCString());
			szBuffer += (szBuffer.empty() ? CvWString(L"") : szSeparator) + szCause;
		}
	}

	return szBuffer;
}

// bNoWarWeariness: the war with the team makes nobody angry. The war weariness of the team still adds up, and shows when the war is
// no longer just
bool CvPlayer::isNoWarWeariness(TeamTypes eTeam) const
{
	return (isJustWar(eTeam) && hasTraitFlag(&CvTraitInfo::isJustWarNoWarWeariness));
}

// bNoAttitudePenalty: the friends of the team do not mind that this player declares war on it now (MEMORY_DECLARED_WAR_ON_FRIEND)
bool CvPlayer::isNoWarDeclarationPenalty(TeamTypes eTeam) const
{
	return (hasTraitFlag(&CvTraitInfo::isJustWarNoAttitudePenalty) && calculateJustWarCauses(eTeam) != 0);
}

// Looks at the causes of the wars that go on again, and tells the player what has changed. See CvGame::updateJustWars
void CvPlayer::updateJustWars()
{
	CvWString szBuffer;
	bool bChanged = false;
	int iCauses;
	int iI;

	for (iI = 0; iI < MAX_CIV_TEAMS; iI++)
	{
		TeamTypes eEnemy = (TeamTypes)iI;
		bool bWar = (iI != getTeam() && atWar(getTeam(), eEnemy));

		iCauses = (bWar ? calculateJustWarCauses(eEnemy) : 0);
		if (iCauses == m_aiJustWarCauses[iI])
		{
			continue;
		}

		m_aiJustWarCauses[iI] = iCauses;
		bChanged = true;

		// No message for a war that is over, and only one for a master and its vassals
		TeamTypes eSideLeader = getSideLeader(eEnemy);
		if (!bWar || !isAlive() || !GET_TEAM(eEnemy).isAlive() || (eSideLeader != eEnemy && atWar(getTeam(), eSideLeader)))
		{
			continue;
		}

		CvWString szEnemy = GET_PLAYER(GET_TEAM(eEnemy).getLeaderID()).getCivilizationShortDescription();
		if (iCauses == 0)
		{
			szBuffer = gDLL->getText("TXT_KEY_MISC_JUST_WAR_END", szEnemy.GetCString());
		}
		else
		{
			CvWString szCauses = getJustWarCausesText(eEnemy);
			int iPercent = getJustWarCombatPercent(eEnemy);
			if (iPercent != 0)
			{
				szBuffer = gDLL->getText("TXT_KEY_MISC_JUST_WAR", szEnemy.GetCString(), iPercent, szCauses.GetCString());
			}
			else
			{
				szBuffer = gDLL->getText("TXT_KEY_MISC_JUST_WAR_NO_BONUS", szEnemy.GetCString(), szCauses.GetCString());
			}
		}
		// At once for a war that the player declares, otherwise at the start of its turn
		gDLL->getInterfaceIFace()->addMessage(getID(), isTurnActive(), GC.getEVENT_MESSAGE_TIME(), szBuffer, NULL, MESSAGE_TYPE_MAJOR_EVENT, NULL, (ColorTypes)GC.getInfoTypeForString((iCauses == 0) ? "COLOR_WARNING_TEXT" : "COLOR_HIGHLIGHT_TEXT"));
	}

	if (bChanged)
	{
		updateWarWearinessPercentAnger();
	}
}


// --- CvGame

// At every event that can change a cause: the beginning and the end of a war, a permanent alliance or a vassal, a city that changes hands
// or is razed, a trait gained or lost, and the turn of a player (for all the rest)
void CvGame::updateJustWars()
{
	int iI;

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		GET_PLAYER((PlayerTypes)iI).updateJustWars();
	}
}


// --- CvUnit

// ConditionalCombat/iJustWar of the promotions: combat % against the units of ePlayer for each cause of the war with its team. The
// barbarians, and with them the units that hide their nationality (getCombatOwner), have none
int CvUnit::getJustWarCombatModifier(PlayerTypes ePlayer) const
{
	if (m_iJustWarCombatPercent == 0 || getOwnerINLINE() == NO_PLAYER || ePlayer == NO_PLAYER || ePlayer == getOwnerINLINE())
	{
		return 0;
	}

	return m_iJustWarCombatPercent * countCauses(GET_PLAYER(getOwnerINLINE()).getJustWarCauses(GET_PLAYER(ePlayer).getTeam()));
}


// --- CvCity

// The player gave the city away (a trade, a gift, the independence of a colony) and has not had it since: no cause to take it back
bool CvCity::isCededBy(PlayerTypes ePlayer) const
{
	return (ePlayer >= 0 && ePlayer < MAX_PLAYERS && m_abCededBy[ePlayer]);
}

void CvCity::setCededBy(PlayerTypes ePlayer, bool bNewValue)
{
	if (ePlayer >= 0 && ePlayer < MAX_PLAYERS)
	{
		m_abCededBy[ePlayer] = bNewValue;
	}
}


// --- CvTeamAI

// The most causes an AI player of the team has against eTeam, -1 if none of them has a trait with JustWar
int CvTeamAI::AI_countJustWarCauses(TeamTypes eTeam) const
{
	int iCauses = -1;
	int iI;

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		const CvPlayer& kPlayer = GET_PLAYER((PlayerTypes)iI);

		if (kPlayer.isAlive() && kPlayer.getTeam() == getID() && !kPlayer.isHuman() && kPlayer.hasTraitFlag(&CvTraitInfo::isJustWar))
		{
			iCauses = std::max(iCauses, countCauses(kPlayer.calculateJustWarCauses(eTeam)));
		}
	}

	return iCauses;
}

// Part of AI_startWarVal: half the value of a war without a cause, more with each cause
int CvTeamAI::AI_justWarValue(TeamTypes eTeam, int iValue) const
{
	int iCauses = AI_countJustWarCauses(eTeam);

	if (iCauses < 0)
	{
		return iValue;
	}

	return (iCauses == 0) ? (iValue / 2) : (iValue * (1 + iCauses));
}

// Part of AI_declareWarTradeVal: a just war is cheaper to buy, any other one dearer
int CvTeamAI::AI_justWarPrice(TeamTypes eTeam, int iValue) const
{
	int iCauses = AI_countJustWarCauses(eTeam);

	if (iCauses < 0)
	{
		return iValue;
	}

	return (iCauses == 0) ? ((iValue * 3) / 2) : ((iValue * 2) / (2 + iCauses));
}


// --- CvGameTextMgr

// "Just war (+20% strength): ..." or "Not a just war" on a line of its own, if the active player has a trait with JustWar: where the
// player decides about a war with the team
void CvGameTextMgr::setJustWarHelp(CvWStringBuffer& szBuffer, TeamTypes eTeam)
{
	PlayerTypes ePlayer = GC.getGameINLINE().getActivePlayer();
	CvWString szCauses;
	int iPercent;

	if (ePlayer == NO_PLAYER || eTeam < 0 || eTeam >= MAX_CIV_TEAMS)
	{
		return;
	}

	const CvPlayer& kPlayer = GET_PLAYER(ePlayer);
	if (!kPlayer.isAlive() || GET_TEAM(eTeam).isMinorCiv() || getSideLeader(eTeam) == getSideLeader(kPlayer.getTeam()) || !kPlayer.hasTraitFlag(&CvTraitInfo::isJustWar))
	{
		return;
	}

	szCauses = kPlayer.getJustWarCausesText(eTeam);
	iPercent = kPlayer.getJustWarCombatPercent(eTeam);

	szBuffer.append(NEWLINE);
	if (szCauses.empty())
	{
		szBuffer.append(gDLL->getText("TXT_KEY_JUST_WAR_NOT"));
	}
	else if (iPercent != 0)
	{
		szBuffer.append(gDLL->getText("TXT_KEY_JUST_WAR", iPercent, szCauses.GetCString()));
	}
	else
	{
		szBuffer.append(gDLL->getText("TXT_KEY_JUST_WAR_NO_BONUS", szCauses.GetCString()));
	}
}
