// CvCultureVictory.cpp (added by Trait Workshop)
//
// CultureVictory of the traits: the player needs another number of cities (iNumCities) and another amount of culture in each
// (iCulturePercent, % of the culture level that the victory asks for) for the culture victory. A team wins by the rule of any of
// its players, with the cities of all of them. The victory, the AI and the victory screen ask the functions here.
//
// iVictoryLandPercentChange of the traits: the land % of a domination victory. A team counts the player with the best change.
//
// ExtraCultureLevels of the traits: more steps after the last culture level (Legendary), each with one more plot of borders. They
// are not culture levels of the game (CIV4CultureLevelInfo.xml): getCultureLevel() stays at the last one, so nothing that asks for
// it changes, and other players see no new levels. getExtraCultureLevel() counts the steps from the culture each time, not saved.

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvGameAI.h"
#include "CvTeamAI.h"
#include "CvPlayerAI.h"
#include "CvCity.h"
#include "CvInfos.h"
#include "CvDLLInterfaceIFaceBase.h"
#include <algorithm>


// --- CultureVictory

// The number of cities and the culture in each that the player needs, in place of iCities and iCulture. With several traits the rule
// with the least culture in all
void CvPlayer::applyCultureVictoryRule(int& iCities, int& iCulture) const
{
	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	int iBaseCities = iCities;
	int iBaseCulture = iCulture;
	bool bFound = false;
	int iI;

	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);

		if (kTrait.getCultureVictoryCities() > 0 || kTrait.getCultureVictoryPercent() > 0)
		{
			int iTraitCities = ((kTrait.getCultureVictoryCities() > 0) ? kTrait.getCultureVictoryCities() : iBaseCities);
			int iTraitCulture = ((kTrait.getCultureVictoryPercent() > 0) ? (iBaseCulture * kTrait.getCultureVictoryPercent() / 100) : iBaseCulture);

			if (!bFound || iTraitCities * iTraitCulture < iCities * iCulture)
			{
				iCities = iTraitCities;
				iCulture = iTraitCulture;
				bFound = true;
			}
		}
	}
}


// The cities that the player needs for this victory, 0 when it does not ask for the culture of cities
int CvPlayer::getCultureVictoryCities(VictoryTypes eVictory) const
{
	int iCities = GC.getVictoryInfo(eVictory).getNumCultureCities();
	int iCulture;

	if (GC.getVictoryInfo(eVictory).getCityCulture() == NO_CULTURELEVEL || iCities <= 0)
	{
		return 0;
	}

	iCulture = GC.getGameINLINE().getCultureThreshold((CultureLevelTypes)GC.getVictoryInfo(eVictory).getCityCulture());
	applyCultureVictoryRule(iCities, iCulture);

	return iCities;
}


// The culture that each of them needs, 0 as above
int CvPlayer::getCultureVictoryThreshold(VictoryTypes eVictory) const
{
	int iCities = GC.getVictoryInfo(eVictory).getNumCultureCities();
	int iCulture;

	if (GC.getVictoryInfo(eVictory).getCityCulture() == NO_CULTURELEVEL || iCities <= 0)
	{
		return 0;
	}

	iCulture = GC.getGameINLINE().getCultureThreshold((CultureLevelTypes)GC.getVictoryInfo(eVictory).getCityCulture());
	applyCultureVictoryRule(iCities, iCulture);

	return iCulture;
}


// The same for the culture victory of this game (culturalVictoryNumCultureCities), for the AI: 0 cities when there is none
int CvPlayer::getNumCultureVictoryCities() const
{
	int iCities = GC.getGameINLINE().culturalVictoryNumCultureCities();
	int iCulture;

	if (iCities > 0)
	{
		iCulture = GC.getGameINLINE().getCultureThreshold(GC.getGameINLINE().culturalVictoryCultureLevel());
		applyCultureVictoryRule(iCities, iCulture);
	}

	return iCities;
}


// Without a culture victory the last culture level, as BtS
int CvPlayer::getCultureVictoryGoal() const
{
	int iCities = GC.getGameINLINE().culturalVictoryNumCultureCities();
	int iCulture = GC.getGameINLINE().getCultureThreshold((CultureLevelTypes)(GC.getNumCultureLevelInfos() - 1));

	if (iCities > 0)
	{
		iCulture = GC.getGameINLINE().getCultureThreshold(GC.getGameINLINE().culturalVictoryCultureLevel());
		applyCultureVictoryRule(iCities, iCulture);
	}

	return iCulture;
}


// The traits ask for less culture in all than the victory of the game: the AI goes for it
bool CvPlayer::isEasierCultureVictory() const
{
	int iCities = GC.getGameINLINE().culturalVictoryNumCultureCities();

	if (iCities <= 0)
	{
		return false;
	}

	return (getNumCultureVictoryCities() * getCultureVictoryGoal() < iCities * GC.getGameINLINE().getCultureThreshold(GC.getGameINLINE().culturalVictoryCultureLevel()));
}


// The city has the culture that a culture victory asks for. At the culture level of the victory by the level, as BtS (none in
// occupation)
static bool isCultureVictoryCity(const CvCity* pCity, CultureLevelTypes eLevel, int iCulture)
{
	if (iCulture == GC.getGameINLINE().getCultureThreshold(eLevel))
	{
		return (pCity->getCultureLevel() >= eLevel);
	}

	return (!pCity->isOccupation() && pCity->getCultureTimes100(pCity->getOwnerINLINE()) / 100 >= iCulture);
}


// From CvGame::testVictory: one of the players of the team has its number of cities, among the cities of the team
bool CvTeam::hasCultureVictoryCities(VictoryTypes eVictory) const
{
	CultureLevelTypes eLevel = (CultureLevelTypes)GC.getVictoryInfo(eVictory).getCityCulture();
	CvCity* pLoopCity;
	int iLoop;
	int iI, iJ;

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		const CvPlayer& kRulePlayer = GET_PLAYER((PlayerTypes)iI);

		if (kRulePlayer.isAlive() && kRulePlayer.getTeam() == getID())
		{
			int iCulture = kRulePlayer.getCultureVictoryThreshold(eVictory);
			int iCount = 0;

			for (iJ = 0; iJ < MAX_CIV_PLAYERS; iJ++)
			{
				if (GET_PLAYER((PlayerTypes)iJ).isAlive() && GET_PLAYER((PlayerTypes)iJ).getTeam() == getID())
				{
					for (pLoopCity = GET_PLAYER((PlayerTypes)iJ).firstCity(&iLoop); pLoopCity != NULL; pLoopCity = GET_PLAYER((PlayerTypes)iJ).nextCity(&iLoop))
					{
						if (isCultureVictoryCity(pLoopCity, eLevel, iCulture))
						{
							iCount++;
						}
					}
				}
			}

			if (iCount >= kRulePlayer.getCultureVictoryCities(eVictory))
			{
				return true;
			}
		}
	}

	return false;
}


// --- iVictoryLandPercentChange

// The land % that the team needs for this victory, 0 when it does not ask for land
int CvTeam::getVictoryLandPercent(VictoryTypes eVictory) const
{
	int iPercent = GC.getGameINLINE().getAdjustedLandPercent(eVictory);
	int iBestChange = MAX_INT;
	int iI;

	if (iPercent <= 0)
	{
		return 0;
	}

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).isAlive() && GET_PLAYER((PlayerTypes)iI).getTeam() == getID())
		{
			iBestChange = std::min(iBestChange, GET_PLAYER((PlayerTypes)iI).sumTraitValues(&CvTraitInfo::getVictoryLandPercentChange));
		}
	}

	return ((iBestChange == MAX_INT) ? iPercent : std::min(100, std::max(1, iPercent + iBestChange)));
}


// --- ExtraCultureLevels

// The culture of each step after the last culture level, from the smallest on
void CvPlayer::getExtraCultureLevels(std::vector<int>& aiCultures) const
{
	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	int iLastLevel;
	int iI, iJ;

	aiCultures.clear();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);

		if (kTrait.getNumExtraCultureLevels() > 0)
		{
			iLastLevel = GC.getGameINLINE().getCultureThreshold((CultureLevelTypes)(GC.getNumCultureLevelInfos() - 1));
			for (iJ = 0; iJ < kTrait.getNumExtraCultureLevels(); iJ++)
			{
				aiCultures.push_back(iLastLevel * kTrait.getExtraCultureLevelPercent(iJ) / 100);
			}
		}
	}
	std::sort(aiCultures.begin(), aiCultures.end());
}


// How many of the steps the city has reached
int CvCity::getExtraCultureLevel() const
{
	std::vector<int> aiCultures;
	int iLevel = 0;

	if (getCultureLevel() == GC.getNumCultureLevelInfos() - 1)
	{
		GET_PLAYER(getOwnerINLINE()).getExtraCultureLevels(aiCultures);
		while (iLevel < (int)aiCultures.size() && getCultureTimes100(getOwnerINLINE()) / 100 >= aiCultures[iLevel])
		{
			iLevel++;
		}
	}

	return iLevel;
}


// For getCultureThreshold at the last culture level: the next step, then the culture of the culture victory when the traits ask for
// more than that level. 0 when there is none
int CvCity::getExtraCultureThreshold() const
{
	std::vector<int> aiCultures;
	int iCulture = getCultureTimes100(getOwnerINLINE()) / 100;
	int iI;

	GET_PLAYER(getOwnerINLINE()).getExtraCultureLevels(aiCultures);
	for (iI = 0; iI < (int)aiCultures.size(); iI++)
	{
		if (iCulture < aiCultures[iI])
		{
			return aiCultures[iI];
		}
	}

	if (GC.getGameINLINE().culturalVictoryValid())
	{
		return GET_PLAYER(getOwnerINLINE()).getCultureVictoryGoal();
	}

	return (aiCultures.empty() ? 0 : aiCultures.back());
}


// "Legendary", with the steps "Legendary Lv2" and so on
CvWString CvCity::getCultureLevelName() const
{
	int iExtraLevel;

	if (getCultureLevel() == NO_CULTURELEVEL)
	{
		return CvWString(L"");
	}

	iExtraLevel = getExtraCultureLevel();
	if (iExtraLevel > 0)
	{
		return gDLL->getText("TXT_KEY_CULTURE_LEVEL_EXTRA", GC.getCultureLevelInfo(getCultureLevel()).getTextKeyWide(), iExtraLevel + 1);
	}

	return GC.getCultureLevelInfo(getCultureLevel()).getDescription();
}


// From updateCultureLevel, which does nothing while the culture level stays the same: the borders and the messages of a new step
void CvCity::updateExtraCultureLevel(bool bUpdatePlotGroups)
{
	CvWString szBuffer;
	int iOldRange = getCultureRange();
	int iI;

	if (getCultureLevel() != GC.getNumCultureLevelInfos() - 1)
	{
		return;
	}

	updateCultureRange(bUpdatePlotGroups);

	if (getCultureRange() <= iOldRange || getExtraCultureLevel() <= 0 || !GC.getGameINLINE().isFinalInitialized())
	{
		return;
	}

	szBuffer = gDLL->getText("TXT_KEY_MISC_BORDERS_EXPANDED", getNameKey());
	gDLL->getInterfaceIFace()->addMessage(getOwnerINLINE(), false, GC.getEVENT_MESSAGE_TIME(), szBuffer, "AS2D_CULTUREEXPANDS", MESSAGE_TYPE_MINOR_EVENT, GC.getCommerceInfo(COMMERCE_CULTURE).getButton(), (ColorTypes)GC.getInfoTypeForString("COLOR_WHITE"), getX_INLINE(), getY_INLINE(), true, true);

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).isAlive())
		{
			if (isRevealed(GET_PLAYER((PlayerTypes)iI).getTeam(), false))
			{
				szBuffer = gDLL->getText("TXT_KEY_MISC_CULTURE_LEVEL", getNameKey(), getCultureLevelName().GetCString());
				gDLL->getInterfaceIFace()->addMessage(((PlayerTypes)iI), false, GC.getEVENT_MESSAGE_TIME(), szBuffer, "AS2D_CULTURELEVEL", MESSAGE_TYPE_MAJOR_EVENT, GC.getCommerceInfo(COMMERCE_CULTURE).getButton(), (ColorTypes)GC.getInfoTypeForString("COLOR_HIGHLIGHT_TEXT"), getX_INLINE(), getY_INLINE(), true, true);
			}
			else
			{
				szBuffer = gDLL->getText("TXT_KEY_MISC_CULTURE_LEVEL_UNKNOWN", getCultureLevelName().GetCString());
				gDLL->getInterfaceIFace()->addMessage(((PlayerTypes)iI), false, GC.getEVENT_MESSAGE_TIME(), szBuffer, "AS2D_CULTURELEVEL", MESSAGE_TYPE_MAJOR_EVENT, GC.getCommerceInfo(COMMERCE_CULTURE).getButton(), (ColorTypes)GC.getInfoTypeForString("COLOR_HIGHLIGHT_TEXT"));
			}
		}
	}
}
