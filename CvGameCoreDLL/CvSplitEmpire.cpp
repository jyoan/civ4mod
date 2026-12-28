// CvSplitEmpire.cpp (added by Trait Workshop)
//
// SplitEmpire of the traits: the player can grant independence to a city it chooses, with its cities around it, also on the
// landmass of the capital, can found several colonies on one landmass, and can have civilizations of its own for them.
// CvPlayer::splitEmpire of BtS does the work: the id of an area is positive as in BtS, the negative id of a city is the chosen
// city (popup, network message and AI).
// VassalLoyalty of the traits: the vassals of the player cannot leave by themselves, or like their master better.

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvArea.h"
#include "CvGameAI.h"
#include "CvTeamAI.h"
#include "CvPlayerAI.h"
#include "CvMap.h"
#include "CvPlot.h"
#include "CvCity.h"
#include "CvUnit.h"
#include "CvDeal.h"
#include "CvArtFileMgr.h"
#include "CvGameCoreUtils.h"
#include "CvGameTextMgr.h"
#include "CvInfos.h"
#include "CvPopupInfo.h"
#include "CvDLLButtonPopup.h"
#include "CvMessageControl.h"
#include "CvDLLInterfaceIFaceBase.h"
#include "FProfiler.h"

// The second popup of BUTTONPOPUP_FREE_COLONY, with the cities to choose from: data1 of its CvPopupInfo, and the button of the
// first popup that opens it (the other buttons have the ids of areas and cities)
// A button of a city in the popup of the colonies: its ID with this bit. The other buttons of BtS are area IDs (above 0),
// cities to liberate (below 0) and 0 for none
#define SPLIT_CITY_FLAG				(0x40000000)

// The AI keeps this many cities, gives away at most one city out of three at a time, and only cities it has had for a while
#define AI_SPLIT_KEEP_CITIES		(4)
#define AI_SPLIT_CITIES_DIVISOR		(3)
#define AI_SPLIT_MIN_TURNS			(30)
#define AI_SPLIT_MAX_COLONIES		(3)

static bool isIdInList(int iId, const std::vector<int>& aiIds)
{
	uint iI;

	for (iI = 0; iI < aiIds.size(); iI++)
	{
		if (aiIds[iI] == iId)
		{
			return true;
		}
	}

	return false;
}

// SplitEmpire/bSameArea of the traits: any city but the capital can become the capital of a new colony (canSplitCity)
bool CvPlayer::isSplitSameArea() const
{
	return hasTraitFlag(&CvTraitInfo::isSplitSameArea);
}

// SplitEmpire/bColonyArea of the traits: a landmass with the capital of a colony of the player can have another colony
bool CvPlayer::isSplitColonyArea() const
{
	return hasTraitFlag(&CvTraitInfo::isSplitColonyArea);
}

// SplitEmpire/iRange of the traits with bSameArea, the longest one
int CvPlayer::getSplitRange() const
{
	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	int iRange = 0;
	uint iI;

	for (iI = 0; iI < aeTraits.size(); iI++)
	{
		const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);
		if (kTrait.isSplitSameArea())
		{
			iRange = std::max(iRange, kTrait.getSplitRange());
		}
	}

	return iRange;
}

// SplitEmpire/iMinCities of the traits: how many cities a colony needs to begin with, the smallest number that is set. iDefault
// without one: 2 for a landmass (BtS), 1 for a chosen city
int CvPlayer::getSplitMinCities(int iDefault) const
{
	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	int iMin = 0;
	uint iI;

	for (iI = 0; iI < aeTraits.size(); iI++)
	{
		int iValue = GC.getTraitInfo(aeTraits[iI]).getSplitMinCities();
		if (iValue > 0 && (iMin == 0 || iValue < iMin))
		{
			iMin = iValue;
		}
	}

	return (iMin > 0) ? iMin : iDefault;
}

// SplitEmpire/CivilizationTypes of the traits: what a new colony can be, the civilizations of the lists that nobody has used in
// this game, with their own leaders. They need not be in the selection screen. Without a list, or when all of it has been used, the
// civilizations of BtS (getSplitEmpireLeaders)
bool CvPlayer::getSplitCivLeaders(CivLeaderArray& aLeaders) const
{
	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	uint iI;
	uint iJ;
	int iK;

	aLeaders.clear();

	for (iI = 0; iI < aeTraits.size(); iI++)
	{
		const std::vector<int>& aiCivs = GC.getTraitInfo(aeTraits[iI]).getSplitCivilizationsVector();
		for (iJ = 0; iJ < aiCivs.size(); iJ++)
		{
			CivilizationTypes eCiv = (CivilizationTypes)aiCivs[iJ];

			if (eCiv == GC.getDefineINT("BARBARIAN_CIVILIZATION") || isCivilizationInGame(eCiv))
			{
				continue;
			}

			for (iK = 0; iK < GC.getNumLeaderHeadInfos(); iK++)
			{
				if (GC.getCivilizationInfo(eCiv).isLeaders(iK) && !isLeaderInGame((LeaderHeadTypes)iK))
				{
					aLeaders.push_back(std::make_pair(eCiv, (LeaderHeadTypes)iK));
				}
			}
		}
	}

	return (aLeaders.size() > 0) ? true : getSplitEmpireLeaders(aLeaders);
}

// SplitEmpire/iMaxColonies of the traits: how many colonies the player can have at the same time, -1 for no limit. With several
// traits that have SplitEmpire, the loosest wins
int CvPlayer::getSplitMaxColonies() const
{
	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	int iMax = -1;
	uint iI;

	for (iI = 0; iI < aeTraits.size(); iI++)
	{
		const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);
		if (kTrait.isSplitEmpire())
		{
			if (kTrait.getSplitMaxColonies() < 0)
			{
				return -1;
			}

			iMax = std::max(iMax, kTrait.getSplitMaxColonies());
		}
	}

	return iMax;
}

// The living civilizations that came out of this player (a colony, or bVassalState of FoundingVassal) and are still its vassals
int CvPlayer::getNumColonies() const
{
	int iCount = 0;
	int iI;

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		const CvPlayer& kLoopPlayer = GET_PLAYER((PlayerTypes)iI);
		if (kLoopPlayer.isAlive() && kLoopPlayer.getParent() == getID() && GET_TEAM(kLoopPlayer.getTeam()).isVassal(getTeam()))
		{
			iCount++;
		}
	}

	return iCount;
}

bool CvPlayer::isSplitLimitReached() const
{
	int iMax = getSplitMaxColonies();

	return (iMax >= 0 && getNumColonies() >= iMax);
}

// The cities that leave with pCity (its id is the first one): the cities of the player within iRange of it that are not closer to
// the capital, also over water. The capital never leaves
void CvPlayer::getSplitCities(const CvCity* pCity, std::vector<int>& aiCities) const
{
	const CvCity* pCapital = getCapitalCity();
	const CvCity* pLoopCity;
	int iRange = getSplitRange();
	int iLoop;

	aiCities.clear();
	aiCities.push_back(pCity->getID());

	if (iRange <= 0 || NULL == pCapital)
	{
		return;
	}

	for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
	{
		if (pLoopCity != pCity && pLoopCity != pCapital)
		{
			int iDistance = plotDistance(pLoopCity->getX_INLINE(), pLoopCity->getY_INLINE(), pCity->getX_INLINE(), pCity->getY_INLINE());
			if (iDistance <= iRange && iDistance < plotDistance(pLoopCity->getX_INLINE(), pLoopCity->getY_INLINE(), pCapital->getX_INLINE(), pCapital->getY_INLINE()))
			{
				aiCities.push_back(pLoopCity->getID());
			}
		}
	}
}

// The part of canSplitEmpire for a city: pCity can become the capital of a new colony
bool CvPlayer::canSplitCity(const CvCity* pCity) const
{
	const CvCity* pCapital = getCapitalCity();
	std::vector<int> aiCities;

	if (NULL == pCity || NULL == pCapital || pCity->getOwnerINLINE() != getID() || pCity == pCapital || !isSplitSameArea())
	{
		return false;
	}

	// a free player, and no other colony on the landmass without bColonyArea
	if (getSplitEmpirePlayer(pCity->area()->getID()) == NO_PLAYER)
	{
		return false;
	}

	getSplitCities(pCity, aiCities);

	return ((int)aiCities.size() >= getSplitMinCities(1));
}

bool CvPlayer::canSplitAnyCity() const
{
	const CvCity* pLoopCity;
	int iLoop;

	if (!isSplitSameArea())
	{
		return false;
	}

	for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
	{
		if (canSplitCity(pLoopCity))
		{
			return true;
		}
	}

	return false;
}

// Whether the plot goes to the colony of aiCities: the plot of one of them, or a plot of the player (or with its culture) that no
// city of the player works and whose nearest city is one of them. Before the cities change hands
bool CvPlayer::isSplitPlot(const CvPlot* pPlot, const std::vector<int>& aiCities) const
{
	const CvCity* pCity = pPlot->getWorkingCity();

	if (NULL == pCity || pCity->getOwnerINLINE() != getID())
	{
		const CvCity* pLoopCity;
		int iBestDistance = MAX_INT;
		int iLoop;

		if (pPlot->getOwnerINLINE() != getID() && pPlot->getCulture(getID()) <= 0)
		{
			return false;
		}

		pCity = NULL;
		for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
		{
			// on a tie the plot stays with the city that stays
			int iDistance = plotDistance(pPlot->getX_INLINE(), pPlot->getY_INLINE(), pLoopCity->getX_INLINE(), pLoopCity->getY_INLINE());
			if (iDistance < iBestDistance || (iDistance == iBestDistance && !isIdInList(pLoopCity->getID(), aiCities)))
			{
				iBestDistance = iDistance;
				pCity = pLoopCity;
			}
		}
	}

	return (NULL != pCity && isIdInList(pCity->getID(), aiCities));
}

// The part of splitEmpire that hands the cities over, as its loop for an area. The chosen city comes first, so it becomes the
// capital
void CvPlayer::giveSplitCities(PlayerTypes eNewPlayer, const std::vector<int>& aiCities)
{
	uint iI;
	int iJ;

	for (iI = 0; iI < aiCities.size(); iI++)
	{
		CvCity* pLoopCity = getCity(aiCities[iI]);
		if (NULL == pLoopCity)
		{
			continue;
		}

		int iCulture = pLoopCity->getCultureTimes100(getID());
		CvPlot* pPlot = pLoopCity->plot();

		GET_PLAYER(eNewPlayer).acquireCity(pLoopCity, false, true, false);

		CvCity* pNewCity = pPlot->getPlotCity();
		if (NULL != pNewCity)
		{
			pNewCity->setCultureTimes100(eNewPlayer, iCulture, false, false);

			for (iJ = 0; iJ < GC.getDefineINT("COLONY_NUM_FREE_DEFENDERS"); iJ++)
			{
				pNewCity->initConscriptedUnit();
			}
		}
	}
}

// The part of getLiberationPlayer for a player with SplitEmpire: its living colonies can share a landmass, and the city goes to the
// one with the nearest capital. NO_PLAYER for the rules of BtS (the first colony with its capital on the landmass)
PlayerTypes CvCity::getNearestColony() const
{
	const CvPlayer& kOwner = GET_PLAYER(getOwnerINLINE());
	PlayerTypes eBestPlayer = NO_PLAYER;
	int iBestDistance = MAX_INT;
	int iI;

	if (!kOwner.isSplitSameArea() && !kOwner.isSplitColonyArea())
	{
		return NO_PLAYER;
	}

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		const CvPlayer& kLoopPlayer = GET_PLAYER((PlayerTypes)iI);
		if (kLoopPlayer.isAlive() && kLoopPlayer.getParent() == getOwnerINLINE())
		{
			const CvCity* pLoopCapital = kLoopPlayer.getCapitalCity();
			if (NULL != pLoopCapital && pLoopCapital->area() == area())
			{
				int iDistance = plotDistance(getX_INLINE(), getY_INLINE(), pLoopCapital->getX_INLINE(), pLoopCapital->getY_INLINE());
				if (iDistance < iBestDistance)
				{
					iBestDistance = iDistance;
					eBestPlayer = (PlayerTypes)iI;
				}
			}
		}
	}

	return eBestPlayer;
}

// The cities of aiCities are all the cities of the player on a landmass that can be granted independence: the button of BtS for that
// landmass lists the same cities
static bool isSplitAreaGroup(const CvPlayer& kPlayer, const std::vector<int>& aiCities)
{
	const CvArea* pArea = kPlayer.getCity(aiCities[0])->area();
	uint iI;

	for (iI = 1; iI < aiCities.size(); iI++)
	{
		if (kPlayer.getCity(aiCities[iI])->area() != pArea)
		{
			return false;
		}
	}

	return (pArea->getCitiesPerPlayer(kPlayer.getID()) == (int)aiCities.size() && kPlayer.canSplitArea(pArea->getID()));
}

// The cities that can become the capital of a colony, each with the cities that leave with it, as buttons of the popup of the
// colonies. They are in that popup itself: a button that opened a second popup did nothing in the game.
// Each group of cities has one button: of the cities that lead to the same group, the one with the most people becomes the capital
// (the first of them on a tie). No button for a group that a landmass button of BtS already offers
void CvDLLButtonPopup::addSplitCityButtons(CvPopup* pPopup, PlayerTypes ePlayer)
{
	const CvPlayer& kPlayer = GET_PLAYER(ePlayer);
	const CvCity* pLoopCity;
	std::vector< std::vector<int> > aaiGroups;	// sorted city IDs, one entry for each button
	std::vector<int> aiCapitals;				// the capital of the colony of that button
	std::vector<int> aiCities;
	int iLoop;
	uint iI;
	uint iJ;

	for (pLoopCity = kPlayer.firstCity(&iLoop); pLoopCity != NULL; pLoopCity = kPlayer.nextCity(&iLoop))
	{
		if (!kPlayer.canSplitCity(pLoopCity))
		{
			continue;
		}

		kPlayer.getSplitCities(pLoopCity, aiCities);
		if (isSplitAreaGroup(kPlayer, aiCities))
		{
			continue;
		}

		std::sort(aiCities.begin(), aiCities.end());
		for (iI = 0; iI < aaiGroups.size(); iI++)
		{
			if (aaiGroups[iI] == aiCities)
			{
				break;
			}
		}

		if (iI == aaiGroups.size())
		{
			aaiGroups.push_back(aiCities);
			aiCapitals.push_back(pLoopCity->getID());
		}
		else if (pLoopCity->getPopulation() > kPlayer.getCity(aiCapitals[iI])->getPopulation())
		{
			aiCapitals[iI] = pLoopCity->getID();
		}
	}

	for (iI = 0; iI < aiCapitals.size(); iI++)
	{
		CvWString szCityList;

		kPlayer.getSplitCities(kPlayer.getCity(aiCapitals[iI]), aiCities);	// the capital comes first
		for (iJ = 0; iJ < aiCities.size(); iJ++)
		{
			if (!szCityList.empty())
			{
				szCityList += L", ";
			}
			szCityList += kPlayer.getCity(aiCities[iJ])->getName();
		}

		gDLL->getInterfaceIFace()->popupAddGenericButton(pPopup, gDLL->getText("TXT_KEY_SPLIT_EMPIRE", szCityList.GetCString()), ARTFILEMGR.getInterfaceArtInfo("INTERFACE_BUTTONS_CITYSELECTION")->getPath(), (aiCapitals[iI] | SPLIT_CITY_FLAG), WIDGET_GENERAL);
	}
}

// A click on one of those buttons. False for the buttons of BtS
bool CvDLLButtonPopup::clickSplitCity(int iButton)
{
	if (iButton <= 0 || (iButton & SPLIT_CITY_FLAG) == 0)
	{
		return false;
	}

	CvMessageControl::getInstance().sendEmpireSplit(GC.getGameINLINE().getActivePlayer(), -(iButton & ~SPLIT_CITY_FLAG));
	return true;
}

// AI_cityValue without its limits, and with the whole maintenance of the city and not only that of a colony: what the city brings
// in, less three times what it costs (as BtS for a colony)
static int getSplitCityValue(const CvCity* pCity)
{
	return pCity->getCommerceRateTimes100(COMMERCE_GOLD) + pCity->getCommerceRateTimes100(COMMERCE_RESEARCH) + 100 * pCity->getYieldRate(YIELD_PRODUCTION) - 3 * pCity->getMaintenanceTimes100();
}

// SplitEmpire/bSameArea for the AI, after AI_doSplit (which looks at whole landmasses): in peace it grants independence to the
// group of cities that costs it the most above what it brings in. Not to a holy city, a city with a world wonder, a city in revolt
// or one that it has not had for long
void CvPlayerAI::AI_doSplitCities()
{
	PROFILE_FUNC();

	const CvCity* pLoopCity;
	std::vector<int> aiCities;
	int iMinTurns = (AI_SPLIT_MIN_TURNS * GC.getGameSpeedInfo(GC.getGameINLINE().getGameSpeedType()).getGrowthPercent()) / 100;
	int iBestCity = -1;
	int iBestValue = 0;
	int iLoop;
	uint iI;

	if (!isSplitSameArea() || GET_TEAM(getTeam()).getAtWarCount(true) > 0 || getNumColonies() >= AI_SPLIT_MAX_COLONIES || !canSplitEmpire())
	{
		return;
	}

	for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
	{
		if (!canSplitCity(pLoopCity))
		{
			continue;
		}

		getSplitCities(pLoopCity, aiCities);
		if (getNumCities() - (int)aiCities.size() < AI_SPLIT_KEEP_CITIES || (int)aiCities.size() * AI_SPLIT_CITIES_DIVISOR > getNumCities())
		{
			continue;
		}

		int iValue = 0;
		bool bValid = true;
		for (iI = 0; iI < aiCities.size(); iI++)
		{
			const CvCity* pGroupCity = getCity(aiCities[iI]);
			if (pGroupCity->isHolyCity() || pGroupCity->getNumWorldWonders() > 0 || pGroupCity->isOccupation() || GC.getGameINLINE().getGameTurn() - pGroupCity->getGameTurnAcquired() < iMinTurns)
			{
				bValid = false;
				break;
			}

			iValue += getSplitCityValue(pGroupCity);
		}

		if (bValid && iValue < iBestValue)
		{
			iBestValue = iValue;
			iBestCity = pLoopCity->getID();
		}
	}

	if (iBestCity == -1)
	{
		return;
	}

	CvPlot* pCapitalPlot = getCity(iBestCity)->plot();
	if (splitEmpire(-iBestCity))
	{
		// the units on its land go with it, as in AI_doSplit
		PlayerTypes eColony = pCapitalPlot->getOwnerINLINE();
		CvUnit* pUnit;

		if (eColony != NO_PLAYER && eColony != getID())
		{
			for (pUnit = firstUnit(&iLoop); pUnit != NULL; pUnit = nextUnit(&iLoop))
			{
				if (pUnit->plot()->getOwnerINLINE() == eColony)
				{
					pUnit->gift();
				}
			}
		}
	}
}

// VassalLoyalty/bNoIndependence of the traits of a master: its vassals cannot leave by themselves (bAllVassals), or only its
// colonies (bColony: a civilization that came out of this one, CvTeam::isParent)
bool CvPlayer::isVassalNoIndependence(bool bColony) const
{
	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	uint iI;

	for (iI = 0; iI < aeTraits.size(); iI++)
	{
		const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);
		if (kTrait.isVassalNoIndependence() && (bColony || kTrait.isVassalLoyaltyAll()))
		{
			return true;
		}
	}

	return false;
}

// VassalLoyalty/iAttitude of the traits of ePlayer, for this player as its vassal
int CvPlayer::getVassalLoyaltyAttitude(PlayerTypes ePlayer) const
{
	TeamTypes eMaster = GET_PLAYER(ePlayer).getTeam();
	int iAttitude = 0;
	uint iI;

	if (!GET_TEAM(getTeam()).isVassal(eMaster))
	{
		return 0;
	}

	const std::vector<TraitTypes>& aeTraits = GET_PLAYER(ePlayer).getHeldTraits();
	for (iI = 0; iI < aeTraits.size(); iI++)
	{
		const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);
		if (kTrait.getVassalLoyaltyAttitude() != 0 && (kTrait.isVassalLoyaltyAll() || GET_TEAM(eMaster).isParent(getTeam())))
		{
			iAttitude += kTrait.getVassalLoyaltyAttitude();
		}
	}

	return iAttitude;
}

// This team is a vassal of eMaster and cannot leave it by itself (VassalLoyalty/bNoIndependence of the traits of eMaster). Not for
// the master of a war of independence (FoundingOverlord, setIndependenceMaster), which that vassal can always begin
bool CvTeam::isVassalNoIndependence(TeamTypes eMaster) const
{
	int iI;

	if (eMaster == NO_TEAM || !isVassal(eMaster))
	{
		return false;
	}

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		const CvPlayer& kLoopPlayer = GET_PLAYER((PlayerTypes)iI);
		if (kLoopPlayer.isAlive() && kLoopPlayer.getTeam() == getID() && kLoopPlayer.getIndependenceState() == 1 && kLoopPlayer.getFoundingOverlord() != NO_PLAYER)
		{
			if (GET_PLAYER(kLoopPlayer.getFoundingOverlord()).getTeam() == eMaster)
			{
				return false;
			}
		}
	}

	bool bColony = GET_TEAM(eMaster).isParent(getID());
	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		const CvPlayer& kLoopPlayer = GET_PLAYER((PlayerTypes)iI);
		if (kLoopPlayer.isAlive() && kLoopPlayer.getTeam() == eMaster && kLoopPlayer.isVassalNoIndependence(bColony))
		{
			return true;
		}
	}

	return false;
}

// The part of isUncancelableVassalDeal for a vassal that cannot leave by itself. The master cannot cancel the deal anyway (BtS)
bool CvDeal::isLoyalVassalDeal(PlayerTypes eByPlayer, CvWString* pszReason) const
{
	PlayerTypes eVassal = NO_PLAYER;
	PlayerTypes eMaster = NO_PLAYER;

	if (isVassalTrade(&m_firstTrades))
	{
		eVassal = getFirstPlayer();
		eMaster = getSecondPlayer();
	}
	else if (isVassalTrade(&m_secondTrades))
	{
		eVassal = getSecondPlayer();
		eMaster = getFirstPlayer();
	}

	if (eVassal == NO_PLAYER || eMaster == NO_PLAYER || eByPlayer == eMaster)
	{
		return false;
	}

	if (!GET_TEAM(GET_PLAYER(eVassal).getTeam()).isVassalNoIndependence(GET_PLAYER(eMaster).getTeam()))
	{
		return false;
	}

	if (pszReason)
	{
		CvWStringBuffer szBuffer;
		GAMETEXT.setVassalRevoltHelp(szBuffer, GET_PLAYER(eMaster).getTeam(), GET_PLAYER(eVassal).getTeam());
		*pszReason = szBuffer.getCString();
	}

	return true;
}
