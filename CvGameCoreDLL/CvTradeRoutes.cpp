// CvTradeRoutes.cpp (added by Trait Workshop)
//
// iTradeRouteCulturePercent of the traits: a part of the culture of a city also goes, each turn, to the foreign cities on its
// trade routes and to the land around them, as far as the culture of the player reaches there. The city itself loses nothing.
//
// iTradeRouteCultureToCapitalPercent of the traits: a part of the culture that the foreign cities on the trade routes of all the
// cities make also goes to the capital of the player. Those cities lose nothing. It is not a part of the commerce rate of the
// capital: no building or trait multiplies it, and two players with it do not add to each other.
//
// bKeepTradeRoutesDuringWar of the traits: a war does not cut the trade routes with foreign cities. CvTeam::declareWar notes the
// foreign cities on the routes before anything is cancelled (for every player, saved), and CvCity::updateTradeRoutes may choose
// them although there is neither free trade nor a network with them. No other city of the enemy can be added. A peace leaves the
// notes, as the open borders are gone then: they end when there is free trade again. A blockade, bNoForeignTrade of either side
// and a better route still replace such a route, and only the side with the trait keeps its own.
//
// TransitTrade of the traits: the player gets something from the trade between two other teams when it can trade with both
// (canHaveTradeRoutesWith: open borders and no bNoForeignTrade). iTradeRoutePercent: this % of the commerce that the trade routes
// between them make, in both directions, as gold, at most iMaxGold. The two lose nothing. bSupplyBonuses: the resources that one of
// them gives to the other in a deal also come to the capital, at most iMaxBonuses of each kind. They cannot be traded away
// (getNumTradeableBonuses), so two players with the trait do not add to each other. Both are counted at the start of the turn of
// the player and when a deal begins or ends (open borders, a vassal and peace are deals, a war ends the deals), and kept
// (m_iTransitTradeGold, m_paiTransitBonus, saved), as the game asks for the gold of a turn very often.
//
// IncomingTradeRoutes of the traits: the trade routes of the cities of other teams to the cities of the player. bPreferred: a
// city that can trade with the player gives its routes with other foreign cities to cities of the player instead, as long as one is
// free (a foreign city is on one route of each player at most), the route that earns least first. The routes inside its own team
// stay, and so do those with another player who has bPreferred. iTradeRoutePercent: this % of the commerce that these routes make for
// the others, as gold, at most iMaxGold; they lose nothing. The gold is counted together with that of TransitTrade
// (m_iIncomingTradeGold, saved).

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvGameAI.h"
#include "CvTeamAI.h"
#include "CvMap.h"
#include "CvPlot.h"
#include "CvCity.h"
#include "CvPlayerAI.h"
#include "CvInfos.h"


// --- iTradeRouteCulturePercent

// What each foreign city on the trade routes gets a turn
int CvCity::getTradeRouteCultureTimes100() const
{
	return std::max(0, getCommerceRateTimes100(COMMERCE_CULTURE) * GET_PLAYER(getOwnerINLINE()).sumTraitValues(&CvTraitInfo::getTradeRouteCulturePercent) / 100);
}


// From doTurn, after the culture of the city itself
void CvCity::doTradeRouteCulture()
{
	std::vector<CvCity*> apCities;	// the routes can change while the culture spreads
	int iCultureTimes100 = getTradeRouteCultureTimes100();
	int iI;

	if (getTradeRouteCultureIncomeTimes100() > 0)
	{
		receiveTradeCulture(getOwnerINLINE(), getTradeRouteCultureIncomeTimes100());
	}

	if (iCultureTimes100 <= 0)
	{
		return;
	}

	for (iI = 0; iI < GC.getDefineINT("MAX_TRADE_ROUTES"); iI++)
	{
		CvCity* pTradeCity = getTradeCity(iI);

		if (pTradeCity != NULL && pTradeCity->getOwnerINLINE() != getOwnerINLINE())
		{
			apCities.push_back(pTradeCity);
		}
	}

	for (iI = 0; iI < (int)apCities.size(); iI++)
	{
		apCities[iI]->receiveTradeCulture(getOwnerINLINE(), iCultureTimes100);
	}
}


// What the capital gets a turn from the foreign cities on the trade routes of all the cities, 0 in the other cities
int CvCity::getTradeRouteCultureIncomeTimes100() const
{
	const CvPlayer& kOwner = GET_PLAYER(getOwnerINLINE());
	CvCity* pLoopCity;
	int iPercent = (isCapital() ? kOwner.sumTraitValues(&CvTraitInfo::getTradeRouteCultureToCapitalPercent) : 0);
	int iCultureTimes100 = 0;
	int iLoop;
	int iI;

	if (iPercent <= 0)
	{
		return 0;
	}

	for (pLoopCity = kOwner.firstCity(&iLoop); pLoopCity != NULL; pLoopCity = kOwner.nextCity(&iLoop))
	{
		for (iI = 0; iI < GC.getDefineINT("MAX_TRADE_ROUTES"); iI++)
		{
			CvCity* pTradeCity = pLoopCity->getTradeCity(iI);

			if (pTradeCity != NULL && pTradeCity->getOwnerINLINE() != getOwnerINLINE())
			{
				iCultureTimes100 += std::max(0, pTradeCity->getCommerceRateTimes100(COMMERCE_CULTURE)) * iPercent / 100;
			}
		}
	}

	return iCultureTimes100;
}


// The culture that the city gets a turn, for the screens
int CvCity::getCultureIncomeTimes100() const
{
	return (getCommerceRateTimes100(COMMERCE_CULTURE) + getTradeRouteCultureIncomeTimes100());
}


// Culture from trade routes, of ePlayer, into the city and the plots around it. Unlike doPlotCulture without the free culture that a city
// gives to its plots: those get what the city got, no more
void CvCity::receiveTradeCulture(PlayerTypes ePlayer, int iCultureTimes100)
{
	CvPlot* pLoopPlot;
	int iOldCulture = getCultureTimes100(ePlayer) / 100;
	int iRange = 0;
	int iPlotCulture;
	int iDX, iDY;
	int iI;

	changeCultureTimes100(ePlayer, iCultureTimes100, false, true);

	iPlotCulture = getCultureTimes100(ePlayer) / 100 - iOldCulture;
	if (iPlotCulture <= 0)
	{
		return;		// less than 1 so far: the city keeps the hundredths
	}

	if (ePlayer == getOwnerINLINE())
	{
		iRange = getCultureRange();
	}
	for (iI = (GC.getNumCultureLevelInfos() - 1); iI > 0 && ePlayer != getOwnerINLINE(); iI--)
	{
		if (getCultureTimes100(ePlayer) >= 100 * GC.getGameINLINE().getCultureThreshold((CultureLevelTypes)iI))
		{
			iRange = iI;
			break;
		}
	}

	for (iDX = -iRange; iDX <= iRange; iDX++)
	{
		for (iDY = -iRange; iDY <= iRange; iDY++)
		{
			if (cultureDistance(iDX, iDY) <= iRange)
			{
				pLoopPlot = GC.getMapINLINE().plotXYForUnits(ePlayer, getX_INLINE(), getY_INLINE(), iDX, iDY);

				if (pLoopPlot != NULL && (pLoopPlot->isPotentialCityWorkForArea(area(), getPlotRadius()) || pLoopPlot->isPotentialCityWorkAcrossEdges(ePlayer, area()->getID(), getPlotRadius())))
				{
					pLoopPlot->changeCulture(ePlayer, iPlotCulture, !(pLoopPlot->isOwned()));
				}
			}
		}
	}
}


// --- bKeepTradeRoutesDuringWar

// From declareWar, for both sides
void CvTeam::noteWarTradeCities(TeamTypes eTeam)
{
	int iI;

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).isAlive())
		{
			if (GET_PLAYER((PlayerTypes)iI).getTeam() == getID())
			{
				GET_PLAYER((PlayerTypes)iI).noteWarTradeCities(eTeam);
			}
			else if (GET_PLAYER((PlayerTypes)iI).getTeam() == eTeam)
			{
				GET_PLAYER((PlayerTypes)iI).noteWarTradeCities(getID());
			}
		}
	}
}


// From CvTeam::declareWar, before the deals are cancelled: the cities of the other team on the trade routes. For all players, so
// that a trait gained by the war (ConditionalFreeTraits) finds them, too
void CvPlayer::noteWarTradeCities(TeamTypes eEnemy)
{
	std::vector<IDInfo> aTradeCities;
	CvCity* pLoopCity;
	int iLoop;
	int iI;

	for (iI = 0; iI < (int)m_aWarTradeCities.size(); iI++)
	{
		if (GET_PLAYER(m_aWarTradeCities[iI].eOwner).getTeam() != eEnemy)
		{
			aTradeCities.push_back(m_aWarTradeCities[iI]);
		}
	}

	for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
	{
		for (iI = 0; iI < GC.getDefineINT("MAX_TRADE_ROUTES"); iI++)
		{
			CvCity* pTradeCity = pLoopCity->getTradeCity(iI);

			if (pTradeCity != NULL && pTradeCity->getTeam() == eEnemy)
			{
				aTradeCities.push_back(pTradeCity->getIDInfo());
			}
		}
	}

	m_aWarTradeCities = aTradeCities;
}


// Once a turn: with free trade again, the routes are those of BtS, and they end as in BtS
void CvPlayer::dropWarTradeCities()
{
	std::vector<IDInfo> aTradeCities;
	int iI;

	for (iI = 0; iI < (int)m_aWarTradeCities.size(); iI++)
	{
		PlayerTypes eOwner = m_aWarTradeCities[iI].eOwner;

		if (::getCity(m_aWarTradeCities[iI]) != NULL && !GET_TEAM(getTeam()).isFreeTrade(GET_PLAYER(eOwner).getTeam()) && !canHaveTradeRoutesWith(eOwner))
		{
			aTradeCities.push_back(m_aWarTradeCities[iI]);
		}
	}

	m_aWarTradeCities = aTradeCities;
}


bool CvPlayer::isWarTradeCity(const CvCity* pCity) const
{
	int iI;

	for (iI = 0; iI < (int)m_aWarTradeCities.size(); iI++)
	{
		if (m_aWarTradeCities[iI] == pCity->getIDInfo())
		{
			return (hasTraitFlag(&CvTraitInfo::isKeepTradeRoutesDuringWar) && !isNoForeignTrade() && !GET_PLAYER(pCity->getOwnerINLINE()).isNoForeignTrade());
		}
	}

	return false;
}


// For CvCity::updateTradeRoutes: with free trade a city of the network, as in BtS, without it only a city noted at the war
bool CvCity::isTradeRoutePossible(const CvCity* pCity) const
{
	if (GET_PLAYER(getOwnerINLINE()).canHaveTradeRoutesWith(pCity->getOwnerINLINE()))
	{
		return (pCity->plotGroup(getOwnerINLINE()) == plotGroup(getOwnerINLINE()) || GC.getDefineINT("IGNORE_PLOT_GROUP_FOR_TRADE_ROUTES"));
	}

	return GET_PLAYER(getOwnerINLINE()).isWarTradeCity(pCity);
}


// --- IncomingTradeRoutes/bPreferred

// Another team that the player can trade with, and whose cities come before those of the other foreign players
bool CvPlayer::isPreferredTradePartner(PlayerTypes ePlayer) const
{
	return (GET_PLAYER(ePlayer).getTeam() != getTeam() && canHaveTradeRoutesWith(ePlayer) && GET_PLAYER(ePlayer).hasTraitFlag(&CvTraitInfo::isIncomingTradeRoutesPreferred));
}

// From updateTradeRoutes, after the choice by the income, before the cities are marked (setTradeRoute)
void CvCity::preferTradeCities()
{
	const CvPlayer& kOwner = GET_PLAYER(getOwnerINLINE());
	bool abPreferred[MAX_PLAYERS];
	bool bForeign = false;
	bool bPreferred = false;
	int iMaxRoutes = GC.getDefineINT("MAX_TRADE_ROUTES");
	int iI;

	for (iI = 0; iI < iMaxRoutes; iI++)
	{
		CvCity* pTradeCity = getTradeCity(iI);
		bForeign = bForeign || (pTradeCity != NULL && pTradeCity->getTeam() != getTeam());
	}
	if (!bForeign)
	{
		return;
	}

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		abPreferred[iI] = kOwner.isPreferredTradePartner((PlayerTypes)iI);
		bPreferred = bPreferred || abPreferred[iI];
	}
	if (!bPreferred)
	{
		return;
	}

	while (true)
	{
		CvCity* pBestCity = NULL;
		CvCity* pLoopCity;
		int iWorstRoute = -1;
		int iWorstProfit = MAX_INT;
		int iBestProfit = 0;
		int iProfit;
		int iLoop;
		int iJ;

		// The route with another foreign city that earns least
		for (iI = 0; iI < iMaxRoutes; iI++)
		{
			CvCity* pTradeCity = getTradeCity(iI);

			if (pTradeCity != NULL && pTradeCity->getTeam() != getTeam() && !abPreferred[pTradeCity->getOwnerINLINE()])
			{
				iProfit = calculateTradeProfit(pTradeCity);
				if (iProfit < iWorstProfit)
				{
					iWorstProfit = iProfit;
					iWorstRoute = iI;
				}
			}
		}
		if (iWorstRoute == -1)
		{
			return;
		}

		// The best city of the preferred players that is on no route of this player yet
		for (iI = 0; iI < MAX_PLAYERS; iI++)
		{
			if (!abPreferred[iI])
			{
				continue;
			}

			for (pLoopCity = GET_PLAYER((PlayerTypes)iI).firstCity(&iLoop); pLoopCity != NULL; pLoopCity = GET_PLAYER((PlayerTypes)iI).nextCity(&iLoop))
			{
				bool bFree = (!pLoopCity->isTradeRoute(getOwnerINLINE()) && isTradeRoutePossible(pLoopCity));

				for (iJ = 0; iJ < iMaxRoutes && bFree; iJ++)
				{
					bFree = (getTradeCity(iJ) != pLoopCity);
				}
				if (bFree)
				{
					iProfit = calculateTradeProfit(pLoopCity);
					if (iProfit > iBestProfit)
					{
						iBestProfit = iProfit;
						pBestCity = pLoopCity;
					}
				}
			}
		}
		if (pBestCity == NULL)
		{
			return;
		}

		m_paTradeCities[iWorstRoute] = pBestCity->getIDInfo();
	}
}


// --- TransitTrade

// Another team that the player can trade with. Not the barbarians of Barbarian/bTrade
bool CvPlayer::isTransitTradePartner(PlayerTypes ePlayer) const
{
	return (GET_PLAYER(ePlayer).isAlive() && !GET_PLAYER(ePlayer).isBarbarian() && GET_PLAYER(ePlayer).getTeam() != getTeam() && canHaveTradeRoutesWith(ePlayer));
}

// The commerce of a turn that the cities of ePlayer make from their trade routes with the cities of other teams whose owner is in abOwner
static int countRouteCommerce(PlayerTypes ePlayer, const bool* abOwner)
{
	CvCity* pLoopCity;
	CvCity* pTradeCity;
	int iCommerce = 0;
	int iProfit;
	int iLoop;
	int iI;

	for (pLoopCity = GET_PLAYER(ePlayer).firstCity(&iLoop); pLoopCity != NULL; pLoopCity = GET_PLAYER(ePlayer).nextCity(&iLoop))
	{
		iProfit = 0;
		for (iI = 0; iI < GC.getDefineINT("MAX_TRADE_ROUTES"); iI++)
		{
			pTradeCity = pLoopCity->getTradeCity(iI);
			if (pTradeCity != NULL && abOwner[pTradeCity->getOwnerINLINE()] && pTradeCity->getTeam() != pLoopCity->getTeam())
			{
				iProfit += pLoopCity->calculateTradeProfit(pTradeCity);
			}
		}
		iCommerce += pLoopCity->calculateTradeYield(YIELD_COMMERCE, iProfit);
	}

	return iCommerce;
}

// The commerce of a turn that the trade routes between the partners make, in both directions. With bIncoming instead that of their
// routes to the cities of this player (IncomingTradeRoutes)
int CvPlayer::countTransitCommerce(bool bIncoming) const
{
	bool abPartner[MAX_PLAYERS];
	bool abOwner[MAX_PLAYERS];
	int iCommerce = 0;
	int iI;

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		abPartner[iI] = isTransitTradePartner((PlayerTypes)iI);
		abOwner[iI] = (bIncoming ? (iI == getID()) : abPartner[iI]);
	}

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		if (abPartner[iI])
		{
			iCommerce += countRouteCommerce((PlayerTypes)iI, abOwner);
		}
	}

	return iCommerce;
}

// A % of the commerce, at most iMaxGold (-1: no limit)
static int getTradeGold(int iCommerce, int iPercent, int iMaxGold)
{
	int iGold = iCommerce * std::max(0, iPercent) / 100;

	return ((iMaxGold >= 0) ? std::min(iGold, iMaxGold) : iGold);
}

// The resources in aiBonuses for each deal where one partner gives them to another one
static void countTransitBonuses(const CvPlayer& kPlayer, std::vector<int>& aiBonuses)
{
	CLLNode<TradeData>* pNode;
	CvDeal* pDeal;
	int iLoop;

	for (pDeal = GC.getGameINLINE().firstDeal(&iLoop); pDeal != NULL; pDeal = GC.getGameINLINE().nextDeal(&iLoop))
	{
		if (pDeal->getFirstPlayer() == NO_PLAYER || pDeal->getSecondPlayer() == NO_PLAYER
			|| GET_PLAYER(pDeal->getFirstPlayer()).getTeam() == GET_PLAYER(pDeal->getSecondPlayer()).getTeam()
			|| !kPlayer.isTransitTradePartner(pDeal->getFirstPlayer()) || !kPlayer.isTransitTradePartner(pDeal->getSecondPlayer()))
		{
			continue;
		}

		for (pNode = pDeal->headFirstTradesNode(); pNode != NULL; pNode = pDeal->nextFirstTradesNode(pNode))
		{
			if (pNode->m_data.m_eItemType == TRADE_RESOURCES)
			{
				aiBonuses[pNode->m_data.m_iData]++;
			}
		}
		for (pNode = pDeal->headSecondTradesNode(); pNode != NULL; pNode = pDeal->nextSecondTradesNode(pNode))
		{
			if (pNode->m_data.m_eItemType == TRADE_RESOURCES)
			{
				aiBonuses[pNode->m_data.m_iData]++;
			}
		}
	}
}

// TransitTrade and IncomingTradeRoutes. Each trait gives its % of the commerce, at most its iMaxGold. For the resources the largest
// iMaxBonuses counts
void CvPlayer::updateTransitTrade()
{
	std::vector<int> aiBonuses(GC.getNumBonusInfos(), 0);
	int iCommerce = 0;
	int iGold = 0;
	int iMaxBonuses = 0;
	int iI;

	m_iIncomingTradeGold = 0;
	if (isAlive() && sumTraitValues(&CvTraitInfo::getIncomingTradeRoutePercent) > 0)
	{
		const std::vector<TraitTypes>& aeTraits = getHeldTraits();

		iCommerce = countTransitCommerce(true);
		for (iI = 0; iI < (int)aeTraits.size(); iI++)
		{
			CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);
			m_iIncomingTradeGold += getTradeGold(iCommerce, kTrait.getIncomingTradeRoutePercent(), kTrait.getIncomingTradeMaxGold());
		}
		iCommerce = 0;
	}

	if (isAlive() && hasTraitFlag(&CvTraitInfo::isTransitTrade))
	{
		const std::vector<TraitTypes>& aeTraits = getHeldTraits();

		if (sumTraitValues(&CvTraitInfo::getTransitTradeRoutePercent) > 0)
		{
			iCommerce = countTransitCommerce(false);
		}

		for (iI = 0; iI < (int)aeTraits.size(); iI++)
		{
			CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);

			if (!kTrait.isTransitTrade())
			{
				continue;
			}

			iGold += getTradeGold(iCommerce, kTrait.getTransitTradeRoutePercent(), kTrait.getTransitTradeMaxGold());

			if (kTrait.isTransitTradeSupplyBonuses())
			{
				iMaxBonuses = std::max(iMaxBonuses, (kTrait.getTransitTradeMaxBonuses() < 0) ? MAX_INT : kTrait.getTransitTradeMaxBonuses());
			}
		}

		if (iMaxBonuses > 0)
		{
			countTransitBonuses(*this, aiBonuses);
			for (iI = 0; iI < GC.getNumBonusInfos(); iI++)
			{
				aiBonuses[iI] = std::min(aiBonuses[iI], iMaxBonuses);
			}
		}
	}

	m_iTransitTradeGold = iGold;
	setCapitalBonuses(m_paiTransitBonus, aiBonuses);
}

int CvPlayer::getTransitTradeGold() const
{
	return m_iTransitTradeGold;
}

int CvPlayer::getIncomingTradeGold() const
{
	return m_iIncomingTradeGold;
}

int CvPlayer::getTransitBonus(BonusTypes eBonus) const
{
	FAssertMsg(eBonus >= 0, "eBonus is expected to be non-negative (invalid Index)");
	FAssertMsg(eBonus < GC.getNumBonusInfos(), "eBonus is expected to be within maximum bounds (invalid Index)");
	return m_paiTransitBonus[eBonus];
}

// New numbers of resources that the capital counts without a deal of the player (paiBonuses: m_paiUnionBonus or m_paiTransitBonus,
// counted in CvPlot::updatePlotGroupBonus), as changeBonusImport
void CvPlayer::setCapitalBonuses(int* paiBonuses, const std::vector<int>& aiNewBonuses)
{
	CvCity* pCapital;
	bool bChange = false;
	int iI;

	for (iI = 0; iI < GC.getNumBonusInfos(); iI++)
	{
		bChange = bChange || (paiBonuses[iI] != aiNewBonuses[iI]);
	}
	if (!bChange)
	{
		return;
	}

	pCapital = getCapitalCity();
	if (pCapital != NULL)
	{
		pCapital->plot()->updatePlotGroupBonus(false);
	}
	for (iI = 0; iI < GC.getNumBonusInfos(); iI++)
	{
		paiBonuses[iI] = aiNewBonuses[iI];
	}
	if (pCapital != NULL)
	{
		pCapital->plot()->updatePlotGroupBonus(true);
	}
}

// When a deal begins or ends (CvDeal)
void CvGame::updateTransitTrade()
{
	int iI;

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		GET_PLAYER((PlayerTypes)iI).updateTransitTrade();
	}
}
