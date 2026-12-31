// CvBorderFollow.cpp (added by Trait Workshop)
//
// Borders/ExtendAlong of the traits: the borders of a city go on beyond its culture range along the features and routes of the trait.
// A plot is reached when it has one of them and is joined to the city by such plots (8 directions). The plots within the culture
// range cost nothing; the city goes on so many plots beyond it: iRange, or its culture range when that is left out. The count
// starts at the culture range, not at the plots reached this way, so the borders do not chain.
//
// CvPlot keeps the players whose cities reach it (m_iFollowedBorders, one bit a player, saved). CvMap::updateFollowedBorders
// computes it anew when a feature, a route, a culture range or a trait changes, and once a turn; the owners of the plots that
// came into reach or left it are decided again at once. A plot in reach counts as within the culture range
// (CvPlot::isWithinCultureRange), and each city puts its culture on the plots it reaches (CvCity::doPlotCulture), so who owns
// the plot is decided by the culture as everywhere.

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvGameAI.h"
#include "CvMap.h"
#include "CvPlot.h"
#include "CvCity.h"
#include "CvPlayerAI.h"
#include "CvInfos.h"
#include <deque>


// --- CvPlayer

bool CvPlayer::isBorderFollower() const
{
	return hasTraitFlag(&CvTraitInfo::isFollowBorders);
}


// The borders follow a plot with this feature and route
bool CvPlayer::isFollowedByBorders(FeatureTypes eFeature, RouteTypes eRoute) const
{
	return ((eFeature != NO_FEATURE && hasTraitFlag(&CvTraitInfo::isFollowedBorderFeature, (int)eFeature))
		|| (eRoute != NO_ROUTE && hasTraitFlag(&CvTraitInfo::isFollowedBorderRoute, (int)eRoute)));
}


// The plots a city with this culture range goes on beyond it: the most of the traits
int CvPlayer::getFollowBorderSteps(int iCultureRange) const
{
	int iSteps = 0;
	int iI;

	if (getLeaderType() == NO_LEADER)
	{
		return 0;
	}

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);

		if (kTrait.isFollowBorders())
		{
			iSteps = std::max(iSteps, (kTrait.getFollowBorderRange() > 0) ? kTrait.getFollowBorderRange() : iCultureRange);
		}
	}

	return iSteps;
}


// --- CvCity

// The plots beyond the culture range that the borders of the city reach along the followed features and routes. In the order of
// the offsets, so the same on every computer. None for a city without borders yet or in revolt (culture range 0)
void CvCity::getFollowedBorderPlots(std::vector<CvPlot*>& apPlots) const
{
	CvPlot* pLoopPlot;
	int iCultureRange = getCultureRange();
	int iSteps;
	int iReach;
	int iWidth;
	int iDX, iDY;
	int iI;

	apPlots.clear();

	const CvPlayer& kOwner = GET_PLAYER(getOwnerINLINE());
	if (iCultureRange <= 0 || !kOwner.isBorderFollower())
	{
		return;
	}

	iSteps = kOwner.getFollowBorderSteps(iCultureRange);
	if (iSteps <= 0)
	{
		return;
	}

	// The fewest steps beyond the culture range to each plot: a search from the city over the followed plots, those that cost
	// no step first. The offsets are from the city
	iReach = iCultureRange + iSteps;
	iWidth = 2 * iReach + 1;
	std::vector<int> aiSteps(iWidth * iWidth, MAX_INT);
	std::deque< std::pair<int, int> > aOpen;

	aiSteps[iReach * iWidth + iReach] = 0;
	aOpen.push_back(std::make_pair(0, 0));

	while (!aOpen.empty())
	{
		int iFromX = aOpen.front().first;
		int iFromY = aOpen.front().second;
		int iFromSteps = aiSteps[(iFromY + iReach) * iWidth + (iFromX + iReach)];
		aOpen.pop_front();

		for (iI = 0; iI < NUM_DIRECTION_TYPES; iI++)
		{
			iDX = iFromX + GC.getPlotDirectionX()[iI];
			iDY = iFromY + GC.getPlotDirectionY()[iI];

			if (abs(iDX) > iReach || abs(iDY) > iReach)
			{
				continue;
			}

			pLoopPlot = GC.getMapINLINE().plotXYForUnits(getOwnerINLINE(), getX_INLINE(), getY_INLINE(), iDX, iDY);
			if (pLoopPlot == NULL || !kOwner.isFollowedByBorders(pLoopPlot->getFeatureType(), pLoopPlot->getRouteType()))
			{
				continue;
			}

			int iStep = ((cultureDistance(iDX, iDY) > iCultureRange) ? 1 : 0);
			int iIndex = (iDY + iReach) * iWidth + (iDX + iReach);

			if (iFromSteps + iStep > iSteps || iFromSteps + iStep >= aiSteps[iIndex])
			{
				continue;
			}

			aiSteps[iIndex] = iFromSteps + iStep;

			if (iStep == 0)
			{
				aOpen.push_front(std::make_pair(iDX, iDY));
			}
			else
			{
				aOpen.push_back(std::make_pair(iDX, iDY));
			}
		}
	}

	for (iDY = -iReach; iDY <= iReach; iDY++)
	{
		for (iDX = -iReach; iDX <= iReach; iDX++)
		{
			if (aiSteps[(iDY + iReach) * iWidth + (iDX + iReach)] != MAX_INT && cultureDistance(iDX, iDY) > iCultureRange)
			{
				apPlots.push_back(GC.getMapINLINE().plotXYForUnits(getOwnerINLINE(), getX_INLINE(), getY_INLINE(), iDX, iDY));
			}
		}
	}
}


// The culture of the city on the plots it reaches along the followed features and routes: as much as on the farthest plots of
// the culture range (from doPlotCulture)
void CvCity::doFollowedBorderCulture(bool bUpdate, PlayerTypes ePlayer, int iCultureRate)
{
	std::vector<CvPlot*> apPlots;
	int iI;

	if (ePlayer != getOwnerINLINE() || getCultureTimes100(ePlayer) <= 0)
	{
		return;
	}

	getFollowedBorderPlots(apPlots);

	for (iI = 0; iI < (int)apPlots.size(); iI++)
	{
		apPlots[iI]->changeCulture(ePlayer, iCultureRate + 1, (bUpdate || !(apPlots[iI]->isOwned())));
	}
}


// --- CvPlot

bool CvPlot::isFollowedBorder(PlayerTypes ePlayer) const
{
	return (ePlayer != NO_PLAYER && (m_iFollowedBorders & (1 << ePlayer)) != 0);
}


int CvPlot::getFollowedBorders() const
{
	return m_iFollowedBorders;
}


void CvPlot::setFollowedBorders(int iPlayers)
{
	m_iFollowedBorders = iPlayers;
}


// A feature or a route of the plot has changed: the borders are computed again when one of the players follows the plot
// differently now
void CvPlot::doBorderElementChanged(FeatureTypes eOldFeature, RouteTypes eOldRoute)
{
	int iI;

	if (!GC.getGameINLINE().isFinalInitialized())
	{
		return;
	}

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		const CvPlayer& kPlayer = GET_PLAYER((PlayerTypes)iI);

		if (kPlayer.isAlive() && kPlayer.isFollowedByBorders(eOldFeature, eOldRoute) != kPlayer.isFollowedByBorders(getFeatureType(), getRouteType()))
		{
			GC.getMapINLINE().updateFollowedBorders();
			return;
		}
	}
}


// --- CvMap

// Which plots the borders of each player reach along the followed features and routes, and the owners of the plots where that
// has changed. The new owner of a plot can lay a route on it (TerritoryRoutes), which comes back here: the next turn does it
void CvMap::updateFollowedBorders()
{
	std::vector<CvPlot*> apPlots;
	std::vector<CvPlot*> apChanged;
	CvCity* pLoopCity;
	int iLoop;
	int iI, iJ;

	if (!GC.getGameINLINE().isFinalInitialized() || m_bUpdatingFollowedBorders)
	{
		return;
	}

	std::vector<int> aiPlayers(numPlotsINLINE(), 0);

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		CvPlayer& kPlayer = GET_PLAYER((PlayerTypes)iI);

		if (!kPlayer.isAlive() || !kPlayer.isBorderFollower())
		{
			continue;
		}

		for (pLoopCity = kPlayer.firstCity(&iLoop); pLoopCity != NULL; pLoopCity = kPlayer.nextCity(&iLoop))
		{
			pLoopCity->getFollowedBorderPlots(apPlots);

			for (iJ = 0; iJ < (int)apPlots.size(); iJ++)
			{
				aiPlayers[plotNumINLINE(apPlots[iJ]->getX_INLINE(), apPlots[iJ]->getY_INLINE())] |= (1 << iI);
			}
		}
	}

	// All the plots first, then the owners
	for (iI = 0; iI < numPlotsINLINE(); iI++)
	{
		CvPlot* pLoopPlot = plotByIndexINLINE(iI);

		if (pLoopPlot->getFollowedBorders() != aiPlayers[iI])
		{
			pLoopPlot->setFollowedBorders(aiPlayers[iI]);
			apChanged.push_back(pLoopPlot);
		}
	}

	m_bUpdatingFollowedBorders = true;

	for (iI = 0; iI < (int)apChanged.size(); iI++)
	{
		apChanged[iI]->updateCulture(true, true);
	}

	m_bUpdatingFollowedBorders = false;
}
