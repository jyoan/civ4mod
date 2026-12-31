// CvFoodSharing.cpp (added by Trait Workshop)
//
// FoodSharing of the traits: the cities of the player that a trade network joins share their food, as the stores of a palace.
//
// What they give: the cities where another citizen would be angry give iFullCityPercent % of their surplus, the others iPercent % of theirs.
// Both are counted together and taken from the cities with the most surplus. The smallest city that can grow gives nothing.
// Who gets it: first the cities that would starve, then the cities that can grow, the smallest one before the others, each no more
// than it needs to grow this turn. What nobody needs stays where it is. With iDeliveryBonus what arrives is that much % more than what is
// given (rounded down for the whole network), else food only moves and the sum is the same as before.
//
// CvCity::foodDifference(true) (the growth, the city screen and the city bars) has the share. foodDifference(false), which the AI uses for
// the citizens and the buildings, has not. The share is worked out whenever it is asked for, as it depends on the citizens of all the
// cities. While the cities of a player grow one after the other (CvPlayer::doTurn) it stays as it was before the first one
// (fixSharedFood), so that no food is lost or comes twice.
//
// The AI and the automated citizens of BtS leave the food when another citizen would be angry. While another city can use the food
// (CvCity::m_bSharedFoodWanted, saved, updated after the cities of the player had their turn), AI_yieldValue counts it as much as
// production (AI_sharedFoodValue, CvCityAITags.cpp).

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvCity.h"
#include "CvPlot.h"
#include "CvPlayerAI.h"
#include "CvInfos.h"


// A city of the network, for CvPlayer::calculateSharedFood
struct SharedFoodCity
{
	CvCity* pCity;
	int iPopulation;
	int iSurplus;		// without the sharing, below 0 if the city would starve
	int iRoom;			// what it can take: the food that it lacks, or that it needs to grow this turn
	int iShare;			// what it gets, below 0 for what it gives
	bool bCapped;		// another citizen would be angry
	bool bGrows;		// not capped, not told to avoid growth, no settler or worker that uses up the surplus
};

static bool isCappedForSharedFood(const CvCity* pCity)
{
	return pCity->angryPopulation(1) > 0;
}

static bool isGrowingWithSharedFood(CvCity* pCity)
{
	return !pCity->isFoodProduction() && !pCity->AI_isEmphasizeAvoidGrowth() && !isCappedForSharedFood(pCity);
}

// Takes iFood from the capped cities or from the others, one by one from the city with the most surplus left, the bigger one of two
// equal ones. iFood is at most the surplus of all of them, so none goes below 0
static void takeSharedFood(std::vector<SharedFoodCity>& aCities, bool bCapped, int iSmallest, int iFood)
{
	int iBest;
	int iI;

	for (; iFood > 0; iFood--)
	{
		iBest = -1;
		for (iI = 0; iI < (int)aCities.size(); iI++)
		{
			if (iI != iSmallest && aCities[iI].bCapped == bCapped && aCities[iI].iSurplus > 0 && (iBest == -1 || aCities[iI].iSurplus + aCities[iI].iShare >= aCities[iBest].iSurplus + aCities[iBest].iShare))
			{
				iBest = iI;
			}
		}
		if (iBest == -1)
		{
			return;
		}
		aCities[iBest].iShare--;
	}
}


// --- CvPlayer

int CvPlayer::getFoodSharingPercent() const
{
	return range(sumTraitValues(&CvTraitInfo::getFoodSharingPercent), 0, 100);
}

int CvPlayer::getFoodSharingCappedPercent() const
{
	return range(sumTraitValues(&CvTraitInfo::getFoodSharingCappedPercent), 0, 100);
}

// What the city gets this turn from the other cities of its trade network, below 0 for what it gives
int CvPlayer::calculateSharedFood(const CvCity* pCity) const
{
	int iPercent = getFoodSharingPercent();
	int iFullCityPercent = getFoodSharingCappedPercent();
	std::vector<SharedFoodCity> aCities;
	SharedFoodCity kCity;
	CvPlotGroup* pNetwork;
	CvCity* pLoopCity;
	int iSmallest = -1;		// the smallest city that can grow
	int iCappedFood = 0;
	int iFood = 0;
	int iRoom = 0;
	int iNeed;
	int iDelivery;
	int iGet;
	int iPass;
	int iLoop;
	int iI;

	if ((iPercent <= 0 && iFullCityPercent <= 0) || getNumCities() < 2)
	{
		return 0;
	}

	pNetwork = pCity->plot()->getPlotGroup(getID());
	if (pNetwork == NULL)
	{
		return 0;
	}

	// The cities of the network, from the smallest to the biggest, equal ones in the order of the player. Not those in disorder: they
	// neither eat nor grow (foodDifference). Nor those under siege (Siege of the traits)
	for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
	{
		if (!pLoopCity->isDisorder() && !pLoopCity->isBesieged() && pLoopCity->plot()->getPlotGroup(getID()) == pNetwork)
		{
			kCity.pCity = pLoopCity;
			kCity.iPopulation = pLoopCity->getPopulation();
			kCity.iSurplus = pLoopCity->foodDifference(false);
			kCity.iShare = 0;
			kCity.bCapped = isCappedForSharedFood(pLoopCity);

			if (kCity.iPopulation == 1 && pLoopCity->getFood() == 0)
			{
				kCity.iSurplus = std::max(0, kCity.iSurplus);	// it cannot shrink, as in foodDifference
			}
			kCity.bGrows = (kCity.iSurplus >= 0 && isGrowingWithSharedFood(pLoopCity));

			kCity.iRoom = 0;
			if (kCity.iSurplus < 0)
			{
				// A capped city lives on its store first, as the AI does on purpose: it does not need it to grow
				kCity.iRoom = std::max(0, -(kCity.iSurplus) - (kCity.bCapped ? pLoopCity->getFood() : 0));
			}
			else if (kCity.bGrows)
			{
				kCity.iRoom = std::max(0, pLoopCity->growthThreshold() - pLoopCity->getFood() - kCity.iSurplus);
			}

			for (iI = (int)aCities.size(); iI > 0 && aCities[iI - 1].iPopulation > kCity.iPopulation; iI--)
			{
			}
			aCities.insert(aCities.begin() + iI, kCity);
		}
	}

	for (iI = 0; iI < (int)aCities.size() && iSmallest == -1; iI++)
	{
		if (aCities[iI].bGrows)
		{
			iSmallest = iI;
		}
	}

	for (iI = 0; iI < (int)aCities.size(); iI++)
	{
		iRoom += aCities[iI].iRoom;
		if (aCities[iI].iSurplus > 0 && iI != iSmallest)
		{
			(aCities[iI].bCapped ? iCappedFood : iFood) += aCities[iI].iSurplus;
		}
	}

	// No more is taken than it needs to fill the room with the bonus
	iDelivery = 100 + std::max(0, sumTraitValues(&CvTraitInfo::getFoodSharingDeliveryBonus));
	iNeed = (iRoom * 100 + iDelivery - 1) / iDelivery;

	iCappedFood = std::min(iNeed, (iCappedFood * iFullCityPercent) / 100);
	iFood = std::min(iNeed - iCappedFood, (iFood * iPercent) / 100);
	if (iCappedFood + iFood <= 0)
	{
		return 0;
	}

	takeSharedFood(aCities, true, iSmallest, iCappedFood);
	takeSharedFood(aCities, false, iSmallest, iFood);

	// The cities that would starve, then the cities that can grow
	iFood = ((iFood + iCappedFood) * iDelivery) / 100;
	for (iPass = 0; iPass < 2; iPass++)
	{
		for (iI = 0; iI < (int)aCities.size(); iI++)
		{
			if ((aCities[iI].iSurplus < 0) == (iPass == 0))
			{
				iGet = std::min(iFood, aCities[iI].iRoom);
				aCities[iI].iShare += iGet;
				iFood -= iGet;
			}
		}
	}

	for (iI = 0; iI < (int)aCities.size(); iI++)
	{
		if (aCities[iI].pCity == pCity)
		{
			return aCities[iI].iShare;
		}
	}

	return 0;
}

// Another citizen of the city would be angry, and another city of its trade network can grow with its surplus food
bool CvPlayer::isSharedFoodWanted(const CvCity* pCity) const
{
	CvPlotGroup* pNetwork;
	CvCity* pLoopCity;
	int iLoop;

	if (getFoodSharingCappedPercent() <= 0 || getNumCities() < 2 || pCity->isDisorder() || !isCappedForSharedFood(pCity))
	{
		return false;
	}

	pNetwork = pCity->plot()->getPlotGroup(getID());
	if (pNetwork == NULL)
	{
		return false;
	}

	for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
	{
		if (pLoopCity != pCity && !pLoopCity->isDisorder() && pLoopCity->plot()->getPlotGroup(getID()) == pNetwork && isGrowingWithSharedFood(pLoopCity))
		{
			return true;
		}
	}

	return false;
}

// From doTurn, before the cities (bFixed) and after them
void CvPlayer::fixSharedFood(bool bFixed)
{
	CvCity* pLoopCity;
	int iLoop;

	for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
	{
		pLoopCity->fixSharedFood(bFixed);
	}

	if (!bFixed)
	{
		for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
		{
			pLoopCity->updateSharedFoodWanted();
		}
	}
}


// --- CvCity

int CvCity::getSharedFood() const
{
	return (m_bSharedFoodFixed ? m_iSharedFood : GET_PLAYER(getOwnerINLINE()).calculateSharedFood(this));
}

void CvCity::fixSharedFood(bool bFixed)
{
	m_bSharedFoodFixed = false;
	m_iSharedFood = (bFixed ? getSharedFood() : 0);
	m_bSharedFoodFixed = bFixed;
}

bool CvCity::isSharedFoodWanted() const
{
	return m_bSharedFoodWanted;
}

// Once a turn. The citizens are placed again when it changes
void CvCity::updateSharedFoodWanted()
{
	bool bWanted = GET_PLAYER(getOwnerINLINE()).isSharedFoodWanted(this);

	if (bWanted != m_bSharedFoodWanted)
	{
		m_bSharedFoodWanted = bWanted;
		AI_setAssignWorkDirty(true);
	}
}
