// CvReligionSpread.cpp (added by Trait Workshop)
//
// Religion/NaturalSpread of the traits: in BtS a religion spreads by itself only into a city without a religion. With the trait
// it also spreads into a city that has one already:
//   bIntoOwnCities  every religion, into the cities of the player
//   bStateReligion  the state religion of the player, into the cities of everyone
// The rest is as in BtS: the trade network, the distance, bNoNonStateReligionSpread of the civics, one religion a turn at most.
// iMaxReligions: a city with so many religions gets no more this way. iChancePercent: added to the 100 % of the chance of BtS.

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvGameAI.h"
#include "CvMap.h"
#include "CvPlot.h"
#include "CvCity.h"
#include "CvPlayerAI.h"
#include "CvInfos.h"


// The % of the chance of BtS that the traits of this player give the religion in the city, 0 for none: the best of the traits
int CvPlayer::getNaturalSpreadPercent(const CvCity* pCity, ReligionTypes eReligion) const
{
	int iBestPercent = 0;
	int iI;

	if (getLeaderType() == NO_LEADER)
	{
		return 0;
	}

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);

		if ((kTrait.isNaturalSpreadIntoOwnCities() && pCity->getOwnerINLINE() == getID())
			|| (kTrait.isNaturalSpreadStateReligion() && getStateReligion() == eReligion))
		{
			if (kTrait.getNaturalSpreadMaxReligions() <= 0 || pCity->getReligionCount() < kTrait.getNaturalSpreadMaxReligions())
			{
				iBestPercent = std::max(iBestPercent, 100 + kTrait.getNaturalSpreadChancePercent());
			}
		}
	}

	return iBestPercent;
}


// How strongly the religion reaches this city from the cities of its trade network, against RELIGION_SPREAD_RAND. Taken out of
// doReligion, where BtS had it
int CvCity::calculateReligionSpread(ReligionTypes eReligion)
{
	CvCity* pLoopCity;
	int iBestSpread = 0;
	int iSpread;
	int iLoop;
	int iI;

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).isAlive())
		{
			for (pLoopCity = GET_PLAYER((PlayerTypes)iI).firstCity(&iLoop); pLoopCity != NULL; pLoopCity = GET_PLAYER((PlayerTypes)iI).nextCity(&iLoop))
			{
				if (pLoopCity->isConnectedTo(this))
				{
					iSpread = pLoopCity->getReligionInfluence(eReligion);

					iSpread *= GC.getReligionInfo(eReligion).getSpreadFactor();

					if (iSpread > 0)
					{
						iSpread /= std::max(1, (((GC.getDefineINT("RELIGION_SPREAD_DISTANCE_DIVISOR") * plotDistance(getX_INLINE(), getY_INLINE(), pLoopCity->getX_INLINE(), pLoopCity->getY_INLINE())) / GC.getMapINLINE().maxPlotDistance()) - 5));

						iBestSpread = std::max(iBestSpread, iSpread);
					}
				}
			}
		}
	}

	return iBestSpread;
}


// From doReligion, for a city that has a religion already
void CvCity::doNaturalSpread()
{
	int iPercent;
	int iI, iJ;

	for (iI = 0; iI < GC.getNumReligionInfos(); iI++)
	{
		if (!isHasReligion((ReligionTypes)iI) && (iI == GET_PLAYER(getOwnerINLINE()).getStateReligion() || !GET_PLAYER(getOwnerINLINE()).isNoNonStateReligionSpread()))
		{
			iPercent = 0;
			for (iJ = 0; iJ < MAX_PLAYERS; iJ++)
			{
				if (GET_PLAYER((PlayerTypes)iJ).isAlive())
				{
					iPercent = std::max(iPercent, GET_PLAYER((PlayerTypes)iJ).getNaturalSpreadPercent(this, (ReligionTypes)iI));
				}
			}

			// Without a trait no random number is drawn, so the game stays that of BtS
			if (iPercent > 0)
			{
				if (GC.getGameINLINE().getSorenRandNum(GC.getDefineINT("RELIGION_SPREAD_RAND"), "Natural Spread") < calculateReligionSpread((ReligionTypes)iI) * iPercent / 100)
				{
					setHasReligion(((ReligionTypes)iI), true, true, true);
					break;
				}
			}
		}
	}
}
