// CvOccupation.cpp (added by Trait Workshop)
//
// Borders/Occupation of the traits: a land unit that stands on enemy land when the turn ends occupies the plot. It becomes
// territory of the player (the occupier), whatever the culture says: its cities can work it, its bonus and its road belong to the
// network of the player, it heals the units as own land does and counts for the domination victory. The culture of the plot does
// not change, so the owner by culture is known all the time (calculateCulturalOwner(false)).
//
// CvPlot keeps the occupier and the turns the plot stays after the peace (both saved). CvMap::doOccupation goes through the plots
// once a turn, when every player has moved (CvMap::doTurn):
// - Not occupied: water, cities, unowned land and the plots with a labyrinth (a border wall is no hindrance).
// - An enemy of the occupier that stands there alone ends the occupation, with or without the trait. An enemy with the trait that
//   is also at war with the owner by culture takes the plot for itself. With bRetakeOnEnter it is enough that the enemy
//   enters the plot (doOccupationEntered, from CvUnit::setXY).
// - With iTurnsWithoutUnit it goes back when the turn ends so many times in a row without a unit of the occupier on it.
// - At war with the owner by culture, the plot stays. In peace it goes back after iTurnsAfterPeace turns (-1: never, 0: at once).
// - It ends without a word when the occupier is the owner by culture, or of its team, or when a city stands on the plot.

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvGameAI.h"
#include "CvMap.h"
#include "CvPlot.h"
#include "CvCity.h"
#include "CvSelectionGroup.h"
#include "CvTeamAI.h"
#include "CvPlayerAI.h"
#include "CvUnitAI.h"
#include "CvGameCoreUtils.h"
#include "CvGameTextMgr.h"
#include "CvInfos.h"
#include "CvDLLInterfaceIFaceBase.h"
#include "FAStarNode.h"
#include "CvDLLFAStarIFaceBase.h"

// The plots of a turn that went from one player to another, for one message each: how many, and one of them
struct OccupationCount
{
	OccupationCount() : iCount(0), pPlot(NULL) {}
	void add(CvPlot* pNewPlot) { iCount++; pPlot = pNewPlot; }

	int iCount;
	CvPlot* pPlot;
};

typedef std::map<std::pair<int, int>, OccupationCount> OccupationCounts;


// --- CvUnit

// The unit can occupy land and take it back, and march into a city that was bought (BuyCity/bArmy)
bool CvUnit::canOccupyLand() const
{
	return (getDomainType() == DOMAIN_LAND && canFight() && !isAnimal() && !isNoCapture() && !isHiddenNationality() && !isCargo() && !isDelayedDeath());
}


// --- CvPlayer

bool CvPlayer::isOccupation() const
{
	return hasTraitFlag(&CvTraitInfo::isOccupation);
}


// The turns the occupied land stays after the peace: the longest of the traits, -1 for ever. 0 without the trait
int CvPlayer::getOccupationKeepTurns() const
{
	int iTurnsAfterPeace = 0;
	int iI;

	if (getLeaderType() == NO_LEADER)
	{
		return 0;
	}

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);

		if (kTrait.isOccupation())
		{
			if (kTrait.getOccupationKeepTurns() < 0)
			{
				return -1;
			}

			iTurnsAfterPeace = std::max(iTurnsAfterPeace, kTrait.getOccupationKeepTurns());
		}
	}

	return iTurnsAfterPeace;
}


// 0 (never) when one of the traits has no limit, else the longest
int CvPlayer::getOccupationUnheldTurns() const
{
	int iTurns = 0;
	int iI;

	if (getLeaderType() == NO_LEADER)
	{
		return 0;
	}

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);

		if (kTrait.isOccupation())
		{
			if (kTrait.getOccupationUnheldTurns() <= 0)
			{
				return 0;
			}

			iTurns = std::max(iTurns, kTrait.getOccupationUnheldTurns());
		}
	}

	return iTurns;
}


// Every trait with the occupation has bRetakeOnEnter
bool CvPlayer::isOccupationRetakeOnEnter() const
{
	bool bRetake = false;
	int iI;

	if (getLeaderType() == NO_LEADER)
	{
		return false;
	}

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);

		if (kTrait.isOccupation())
		{
			if (!kTrait.isOccupationRetakeOnEnter())
			{
				return false;
			}

			bRetake = true;
		}
	}

	return bRetake;
}


// --- CvPlot

// The player that occupies the plot. NO_PLAYER: nobody, or a city stands on it
PlayerTypes CvPlot::getOccupier() const
{
	return ((m_eOccupier != NO_PLAYER && !isCity() && GET_PLAYER(m_eOccupier).isAlive()) ? m_eOccupier : NO_PLAYER);
}


// The turns the plot stays occupied after the peace, as they are counted. -1: for ever
int CvPlot::getOccupationTurns() const
{
	return m_iOccupationTurns;
}


void CvPlot::setOccupier(PlayerTypes eOccupier)
{
	m_eOccupier = eOccupier;
	m_iOccupationTurns = ((eOccupier != NO_PLAYER) ? GET_PLAYER(eOccupier).getOccupationKeepTurns() : 0);
	m_iOccupationUnheldTurns = 0;
	updateCulture(true, true);
}


// A plot that a player with the trait can occupy when it is at war with the owner
bool CvPlot::isOccupiable() const
{
	return (isOwned() && !isWater() && !isCity() && !hasLabyrinthWalls());
}


// The end of the turn on one plot
static void doPlotOccupation(CvPlot* pPlot, const std::vector<bool>& abHolder, OccupationCounts& kTaken, OccupationCounts& kRegained, OccupationCounts& kReturned)
{
	CLLNode<IDInfo>* pUnitNode;
	CvUnit* pLoopUnit;
	PlayerTypes eOccupier = pPlot->getOccupier();
	PlayerTypes eNaturalOwner;
	PlayerTypes eEnemy = NO_PLAYER;
	PlayerTypes eBestHolder = NO_PLAYER;
	int aiUnits[MAX_PLAYERS];
	bool bHeld = false;
	bool bWar;
	int iI;

	if (eOccupier == NO_PLAYER)
	{
		if (pPlot->isOccupied())	// a city stands on it now, or the occupier is gone
		{
			pPlot->setOccupier(NO_PLAYER);
		}

		if (pPlot->getNumUnits() == 0 || !pPlot->isOccupiable())
		{
			return;
		}

		eNaturalOwner = pPlot->getOwnerINLINE();
	}
	else
	{
		eNaturalOwner = pPlot->calculateCulturalOwner(false);

		if (eNaturalOwner != NO_PLAYER && GET_PLAYER(eNaturalOwner).getTeam() == GET_PLAYER(eOccupier).getTeam())
		{
			pPlot->setOccupier(NO_PLAYER);
			return;
		}
	}

	// Who stands here: the occupier, or enemies of the player that has the plot now
	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		aiUnits[iI] = 0;
	}

	pUnitNode = pPlot->headUnitNode();
	while (pUnitNode != NULL)
	{
		pLoopUnit = ::getUnit(pUnitNode->m_data);
		pUnitNode = pPlot->nextUnitNode(pUnitNode);

		if (pLoopUnit != NULL && pLoopUnit->canOccupyLand())
		{
			if (pLoopUnit->getOwnerINLINE() == eOccupier)
			{
				bHeld = true;
			}
			else if (::atWar(pLoopUnit->getTeam(), pPlot->getTeam()))
			{
				aiUnits[pLoopUnit->getOwnerINLINE()]++;
			}
		}
	}

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		if (aiUnits[iI] > 0)
		{
			if (eEnemy == NO_PLAYER || aiUnits[iI] > aiUnits[eEnemy])
			{
				eEnemy = (PlayerTypes)iI;
			}

			// It takes the plot for itself: with the trait, and at war with the owner by culture
			if (abHolder[iI] && eNaturalOwner != NO_PLAYER && ::atWar(GET_PLAYER((PlayerTypes)iI).getTeam(), GET_PLAYER(eNaturalOwner).getTeam()))
			{
				if (eBestHolder == NO_PLAYER || aiUnits[iI] > aiUnits[eBestHolder])
				{
					eBestHolder = (PlayerTypes)iI;
				}
			}
		}
	}

	if (eEnemy != NO_PLAYER && !bHeld)
	{
		if (eBestHolder != NO_PLAYER)
		{
			kTaken[std::make_pair((int)eBestHolder, (int)pPlot->getOwnerINLINE())].add(pPlot);
			pPlot->setOccupier(eBestHolder);
			return;
		}

		if (eOccupier != NO_PLAYER)
		{
			kRegained[std::make_pair((int)eNaturalOwner, (int)eOccupier)].add(pPlot);
			pPlot->setOccupier(NO_PLAYER);
			return;
		}
	}

	if (eOccupier == NO_PLAYER)
	{
		return;
	}

	bWar = (eNaturalOwner != NO_PLAYER && ::atWar(GET_PLAYER(eNaturalOwner).getTeam(), GET_PLAYER(eOccupier).getTeam()));

	bool bUnheld = pPlot->countOccupationUnheld(bHeld);

	if (!abHolder[eOccupier] || bUnheld || (!bWar && pPlot->getOccupationTurns() == 0))
	{
		kReturned[std::make_pair((int)eNaturalOwner, (int)eOccupier)].add(pPlot);
		pPlot->setOccupier(NO_PLAYER);
	}
	else
	{
		pPlot->countOccupation(bWar);
	}
}


// The occupier is there, or was (getOccupier)
bool CvPlot::isOccupied() const
{
	return (m_eOccupier != NO_PLAYER);
}


// At war the turns start anew, in peace they run down
void CvPlot::countOccupation(bool bWar)
{
	if (bWar)
	{
		m_iOccupationTurns = GET_PLAYER(m_eOccupier).getOccupationKeepTurns();
	}
	else if (m_iOccupationTurns > 0)
	{
		m_iOccupationTurns--;
	}
}


bool CvPlot::countOccupationUnheld(bool bHeld)
{
	int iLimit = GET_PLAYER(m_eOccupier).getOccupationUnheldTurns();

	m_iOccupationUnheldTurns = (bHeld ? 0 : (m_iOccupationUnheldTurns + 1));
	return (iLimit > 0 && m_iOccupationUnheldTurns >= iLimit);
}


int CvPlot::getOccupationUnheldTurns() const
{
	return m_iOccupationUnheldTurns;
}


static void addOccupationMessage(PlayerTypes ePlayer, const CvWString& szMessage, const CvPlot* pPlot, bool bGood);

// bRetakeOnEnter: an enemy of the occupier has entered the plot. Not when the owner by culture is a third player at peace with
// the unit, which would then stand in closed land
void CvPlot::doOccupationEntered(CvUnit* pUnit)
{
	PlayerTypes eOccupier = getOccupier();
	PlayerTypes eNaturalOwner;

	if (eOccupier == NO_PLAYER || pUnit->getOwnerINLINE() == eOccupier || !pUnit->canOccupyLand() || !::atWar(pUnit->getTeam(), getTeam())
		|| !GET_PLAYER(eOccupier).isOccupationRetakeOnEnter())
	{
		return;
	}

	eNaturalOwner = calculateCulturalOwner(false);
	if (eNaturalOwner != NO_PLAYER && GET_PLAYER(eNaturalOwner).getTeam() != pUnit->getTeam() && !::atWar(pUnit->getTeam(), GET_PLAYER(eNaturalOwner).getTeam()))
	{
		return;
	}

	setOccupier(NO_PLAYER);

	addOccupationMessage(eNaturalOwner, gDLL->getText("TXT_KEY_MISC_OCCUPATION_REGAINED", GET_PLAYER(eOccupier).getCivilizationShortDescriptionKey(), 1), this, true);
	addOccupationMessage(eOccupier, gDLL->getText("TXT_KEY_MISC_OCCUPATION_LOST", 1), this, false);
}


// --- CvMap

static void addOccupationMessage(PlayerTypes ePlayer, const CvWString& szMessage, const CvPlot* pPlot, bool bGood)
{
	if (ePlayer != NO_PLAYER && GET_PLAYER(ePlayer).isAlive())
	{
		// At once for the player whose unit has just entered the land
		gDLL->getInterfaceIFace()->addMessage(ePlayer, GET_PLAYER(ePlayer).isTurnActive(), GC.getEVENT_MESSAGE_TIME(), szMessage, "AS2D_CULTUREEXPANDS", MESSAGE_TYPE_MINOR_EVENT, NULL, (ColorTypes)GC.getInfoTypeForString(bGood ? "COLOR_GREEN" : "COLOR_RED"), pPlot->getX_INLINE(), pPlot->getY_INLINE(), true, true);
	}
}


void CvMap::doOccupation()
{
	OccupationCounts kTaken;	// (the occupier, the player that had the plot)
	OccupationCounts kRegained;	// (the owner by culture, the occupier)
	OccupationCounts kReturned;	// (the owner by culture, the occupier)
	OccupationCounts::const_iterator it;
	std::vector<bool> abHolder(MAX_PLAYERS, false);
	bool bHolder = false;
	int iI;

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).isAlive() && GET_PLAYER((PlayerTypes)iI).isOccupation())
		{
			abHolder[iI] = true;
			bHolder = true;
		}
	}

	for (iI = 0; iI < numPlotsINLINE(); iI++)
	{
		CvPlot* pLoopPlot = plotByIndexINLINE(iI);

		if (bHolder || pLoopPlot->isOccupied())
		{
			doPlotOccupation(pLoopPlot, abHolder, kTaken, kRegained, kReturned);
		}
	}

	for (it = kTaken.begin(); it != kTaken.end(); ++it)
	{
		PlayerTypes eOccupier = (PlayerTypes)it->first.first;
		PlayerTypes eLoser = (PlayerTypes)it->first.second;

		addOccupationMessage(eOccupier, gDLL->getText("TXT_KEY_MISC_OCCUPATION_TAKEN", GET_PLAYER(eLoser).getCivilizationShortDescriptionKey(), it->second.iCount), it->second.pPlot, true);
		addOccupationMessage(eLoser, gDLL->getText("TXT_KEY_MISC_OCCUPATION_TAKEN_FROM_US", GET_PLAYER(eOccupier).getCivilizationShortDescriptionKey(), it->second.iCount), it->second.pPlot, false);
	}

	for (it = kRegained.begin(); it != kRegained.end(); ++it)
	{
		PlayerTypes eOwner = (PlayerTypes)it->first.first;
		PlayerTypes eOccupier = (PlayerTypes)it->first.second;

		addOccupationMessage(eOwner, gDLL->getText("TXT_KEY_MISC_OCCUPATION_REGAINED", GET_PLAYER(eOccupier).getCivilizationShortDescriptionKey(), it->second.iCount), it->second.pPlot, true);
		addOccupationMessage(eOccupier, gDLL->getText("TXT_KEY_MISC_OCCUPATION_LOST", it->second.iCount), it->second.pPlot, false);
	}

	for (it = kReturned.begin(); it != kReturned.end(); ++it)
	{
		PlayerTypes eOwner = (PlayerTypes)it->first.first;
		PlayerTypes eOccupier = (PlayerTypes)it->first.second;

		addOccupationMessage(eOwner, gDLL->getText("TXT_KEY_MISC_OCCUPATION_RETURNED_TO_US", GET_PLAYER(eOccupier).getCivilizationShortDescriptionKey(), it->second.iCount), it->second.pPlot, true);
		addOccupationMessage(eOccupier, gDLL->getText("TXT_KEY_MISC_OCCUPATION_RETURNED", it->second.iCount), it->second.pPlot, false);
	}
}


// --- CvUnitAI

// The plot belongs to the team of the unit by culture, and an enemy occupies it
bool CvUnitAI::AI_isOccupiedOwnLand(const CvPlot* pPlot) const
{
	PlayerTypes eNaturalOwner;

	if (pPlot->getOccupier() == NO_PLAYER || !::atWar(getTeam(), pPlot->getTeam()))
	{
		return false;
	}

	eNaturalOwner = pPlot->calculateCulturalOwner(false);
	return (eNaturalOwner != NO_PLAYER && GET_PLAYER(eNaturalOwner).getTeam() == getTeam());
}


// Returns true if a mission was pushed...
// Land within iRange turns to end the turn on: own land that an enemy occupies, and with the trait the land of the enemy. Good land,
// that of a city first, where the group is not outnumbered. One group for a plot
bool CvUnitAI::AI_occupyLand(int iRange)
{
	PROFILE_FUNC();

	CvPlot* pLoopPlot;
	CvPlot* pBestPlot = NULL;
	CvPlot* pBestTargetPlot = NULL;
	bool bHolder = GET_PLAYER(getOwnerINLINE()).isOccupation();
	bool bOwnLand;
	BonusTypes eBonus;
	int iSearchRange = AI_searchRange(iRange);
	int iBestValue = 0;
	int iPathTurns;
	int iValue;
	int iDX, iDY;

	if (isBarbarian() || !canOccupyLand() || GET_TEAM(getTeam()).getAtWarCount(false) == 0)
	{
		return false;
	}

	for (iDX = -(iSearchRange); iDX <= iSearchRange; iDX++)
	{
		for (iDY = -(iSearchRange); iDY <= iSearchRange; iDY++)
		{
			pLoopPlot = plotXY(getX_INLINE(), getY_INLINE(), iDX, iDY);

			if (pLoopPlot == NULL || !pLoopPlot->isOccupiable() || !isEnemy(pLoopPlot->getTeam()) || !AI_plotValid(pLoopPlot))
			{
				continue;
			}

			bOwnLand = AI_isOccupiedOwnLand(pLoopPlot);

			if ((!bHolder && !bOwnLand) || pLoopPlot->isVisibleEnemyUnit(this))
			{
				continue;
			}

			if (GET_PLAYER(getOwnerINLINE()).AI_plotTargetMissionAIs(pLoopPlot, MISSIONAI_PILLAGE, getGroup()) > 0)
			{
				continue;
			}

			// What the plot gives, and whether a city can use it
			iValue = 10 + 5 * (pLoopPlot->getYield(YIELD_FOOD) + pLoopPlot->getYield(YIELD_PRODUCTION)) + 3 * pLoopPlot->getYield(YIELD_COMMERCE);

			eBonus = pLoopPlot->getNonObsoleteBonusType(getTeam());
			if (eBonus != NO_BONUS)
			{
				iValue += 20 + GET_PLAYER(getOwnerINLINE()).AI_bonusVal(eBonus);
			}

			if (pLoopPlot->isBeingWorked())
			{
				iValue += 15;
			}

			if (pLoopPlot->getPlayerCityRadiusCount(getOwnerINLINE()) > 0)
			{
				iValue += 15;
			}

			if (bOwnLand)
			{
				iValue *= 2;
			}

			iValue += pLoopPlot->defenseModifier(getTeam(), false) / 5;
			iValue *= 1000;

			if (atPlot(pLoopPlot))
			{
				iPathTurns = 0;
			}
			else
			{
				if (iValue / 2 <= iBestValue || !generatePath(pLoopPlot, 0, true, &iPathTurns))
				{
					continue;
				}

				if (iPathTurns > iRange)
				{
					continue;
				}
			}

			iValue /= (iPathTurns + 1);

			if (iValue > iBestValue && GET_PLAYER(getOwnerINLINE()).AI_getPlotDanger(pLoopPlot, 2) <= getGroup()->getNumUnits())
			{
				iBestValue = iValue;
				pBestPlot = (atPlot(pLoopPlot) ? pLoopPlot : getPathEndTurnPlot());
				pBestTargetPlot = pLoopPlot;
			}
		}
	}

	if (pBestPlot == NULL)
	{
		return false;
	}

	if (atPlot(pBestPlot))	// it stands there: the end of the turn does the rest
	{
		getGroup()->pushMission(MISSION_SKIP, -1, -1, 0, false, false, MISSIONAI_PILLAGE, pBestTargetPlot);
	}
	else
	{
		getGroup()->pushMission(MISSION_MOVE_TO, pBestPlot->getX_INLINE(), pBestPlot->getY_INLINE(), 0, false, false, MISSIONAI_PILLAGE, pBestTargetPlot);
	}

	return true;
}


// --- CvGameTextMgr

// Whose land it is by culture, and when it goes back
void CvGameTextMgr::setPlotHelpOccupation(CvWStringBuffer& szString, CvPlot* pPlot)
{
	PlayerTypes eOccupier = pPlot->getOccupier();
	PlayerTypes eNaturalOwner;

	if (eOccupier == NO_PLAYER || GC.getGameINLINE().getActiveTeam() == NO_TEAM || pPlot->getRevealedOwner(GC.getGameINLINE().getActiveTeam(), true) != eOccupier)
	{
		return;
	}

	eNaturalOwner = pPlot->calculateCulturalOwner(false);

	szString.append(NEWLINE);
	if (eNaturalOwner != NO_PLAYER)
	{
		szString.append(gDLL->getText("TXT_KEY_PLOT_OCCUPIED", GET_PLAYER(eNaturalOwner).getCivilizationShortDescriptionKey()));
	}
	else
	{
		szString.append(gDLL->getText("TXT_KEY_PLOT_OCCUPIED_NO_OWNER"));
	}

	if (pPlot->getOccupationTurns() >= 0 && (eNaturalOwner == NO_PLAYER || !::atWar(GET_PLAYER(eNaturalOwner).getTeam(), GET_PLAYER(eOccupier).getTeam())))
	{
		szString.append(gDLL->getText("TXT_KEY_PLOT_OCCUPIED_TURNS", pPlot->getOccupationTurns() + 1));
	}

	int iTurnsWithoutUnit = GET_PLAYER(eOccupier).getOccupationUnheldTurns();
	if (iTurnsWithoutUnit > 0 && pPlot->getOccupationUnheldTurns() > 0)
	{
		szString.append(gDLL->getText("TXT_KEY_PLOT_OCCUPIED_UNHELD", std::max(1, iTurnsWithoutUnit - pPlot->getOccupationUnheldTurns())));
	}
}
