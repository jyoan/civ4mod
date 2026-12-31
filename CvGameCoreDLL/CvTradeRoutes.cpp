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
