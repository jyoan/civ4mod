// CvGreatPeople.cpp (added by Trait Workshop)
//
// The great people of a city: bUnsettleGreatPeople of the traits (a settled great person becomes a unit again,
// CvCity::unsettleGreatPerson), GreatPeopleHurry (gold for the missing great people points, CvCity::hurryGreatPeople),
// iGreatPeopleToCapitalPercent (the points of the cities go to the bar of the capital, CvCity::doGreatPeoplePool and
// CvPlayer::doGreatPeoplePoolBirth) and the great person chosen from the stored points (CvCity::doGreatPeopleBirth,
// CvCity::chooseGreatPeopleUnit, CvCityAI::AI_chooseTraitGreatPerson).

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvCity.h"
#include "CvArea.h"
#include "CvGameAI.h"
#include "CvMap.h"
#include "CvPlot.h"
#include "CvTeamAI.h"
#include "CvGameCoreUtils.h"
#include "CvPlayerAI.h"
#include "CvUnit.h"
#include "CvInfos.h"
#include "CvRandom.h"
#include "CvArtFileMgr.h"
#include "CvPopupInfo.h"
#include "CyCity.h"
#include "CyArgsList.h"
#include "FProfiler.h"
#include "FVariableSystem.h"
#include "CvGameTextMgr.h"
#include "CvDLLEngineIFaceBase.h"
#include "CvDLLPythonIFaceBase.h"
#include "CvDLLEntityIFaceBase.h"
#include "CvDLLInterfaceIFaceBase.h"
#include "CvEventReporter.h"
#include "CvDiploParameters.h"
#include "CvInitCore.h"
#include "CvDLLFAStarIFaceBase.h"
#include "FAStarNode.h"
#include "CvCityAI.h"

// bUnsettleGreatPeople of the traits (added by Trait Workshop): a great person settled in this city as eSpecialist
// (getAddedFreeSpecialistCount: not the free specialists of buildings) can become the great person unit of the owner
bool CvCity::canUnsettleGreatPerson(SpecialistTypes eSpecialist) const
{
	if (eSpecialist < 0 || eSpecialist >= GC.getNumSpecialistInfos())
	{
		return false;
	}

	if (!GET_PLAYER(getOwnerINLINE()).canUnsettleSpecialist(eSpecialist))
	{
		return false;
	}

	if (getAddedFreeSpecialistCount(eSpecialist) <= 0)
	{
		return false;
	}

	return (GET_PLAYER(getOwnerINLINE()).getGreatPersonUnit(eSpecialist) != NO_UNIT);
}

// The settled great person becomes a unit in this city (added by Trait Workshop). Called on every computer
// (MOD_NET_MESSAGE_UNSETTLE_GREAT_PERSON)
bool CvCity::unsettleGreatPerson(SpecialistTypes eSpecialist)
{
	if (!canUnsettleGreatPerson(eSpecialist))
	{
		return false;
	}

	UnitTypes eUnit = GET_PLAYER(getOwnerINLINE()).getGreatPersonUnit(eSpecialist);

	changeFreeSpecialistCount(eSpecialist, -1);
	GET_PLAYER(getOwnerINLINE()).initUnit(eUnit, getX_INLINE(), getY_INLINE(), NO_UNITAI);

	return true;
}

// The great people points stored for each great person unit, added up (added by Trait Workshop). The shares of these points
// choose the great person (chooseGreatPeopleUnit)
int CvCity::getTotalGreatPeopleUnitProgress() const
{
	int iTotal = 0;
	int iI;

	for (iI = 0; iI < GC.getNumUnitInfos(); iI++)
	{
		iTotal += getGreatPeopleUnitProgress((UnitTypes)iI);
	}

	return iTotal;
}

// GreatPeopleHurry of the traits (added by Trait Workshop): the great people points missing until the next great person
int CvCity::getGreatPeopleHurryPoints() const
{
	return std::max(0, GET_PLAYER(getOwnerINLINE()).greatPeopleThreshold(false) - getGreatPeopleProgress());
}

// GreatPeopleHurry of the traits (added by Trait Workshop): the gold of the purchase, the missing points x iGoldPerPoint
int CvCity::getGreatPeopleHurryCost() const
{
	return getGreatPeopleHurryPoints() * std::max(0, GET_PLAYER(getOwnerINLINE()).getGreatPeopleHurryGold());
}

// GreatPeopleHurry of the traits (added by Trait Workshop): the text key of the reason the owner cannot buy the great person of
// this city now, or NULL. Without the trait, the empty string (nothing to show)
const char* CvCity::getGreatPeopleHurryDenial() const
{
	const CvPlayer& kOwner = GET_PLAYER(getOwnerINLINE());

	if (kOwner.getGreatPeopleHurryGold() <= 0)
	{
		return "";
	}

	// No stored points: no shares to give the points by. Buying empties the bar, so this also limits the purchase to once
	// per turn
	if (getTotalGreatPeopleUnitProgress() <= 0)
	{
		return "TXT_KEY_GREAT_PEOPLE_HURRY_DENIAL_NO_POINTS";
	}

	if (kOwner.getGold() < getGreatPeopleHurryCost())
	{
		return "TXT_KEY_GREAT_PEOPLE_HURRY_DENIAL_GOLD";
	}

	return NULL;
}

bool CvCity::canHurryGreatPeople() const
{
	return (getGreatPeopleHurryDenial() == NULL);
}

// GreatPeopleHurry of the traits (added by Trait Workshop): the owner pays the gold, the missing points fill the bar (all for the
// unit of UnitClassType, or by the shares of the stored points), and the great person is born at once. Called on every
// computer (MOD_NET_MESSAGE_HURRY_GREAT_PEOPLE)
bool CvCity::hurryGreatPeople()
{
	UnitTypes eHurryUnit;
	UnitTypes eLargestUnit;
	UnitTypes eGreatPeopleUnit;
	int iPoints;
	int iTotal;
	int iGiven;
	int iChange;
	int iI;

	if (!canHurryGreatPeople())
	{
		return false;
	}

	CvPlayer& kOwner = GET_PLAYER(getOwnerINLINE());
	iPoints = getGreatPeopleHurryPoints();
	eHurryUnit = kOwner.getGreatPeopleHurryUnit();

	CvWString szBuffer = gDLL->getText("TXT_KEY_GREAT_PEOPLE_HURRY_BOUGHT", getNameKey(), getGreatPeopleHurryCost(), iPoints);
	gDLL->getInterfaceIFace()->addMessage(getOwnerINLINE(), true, GC.getEVENT_MESSAGE_TIME(), szBuffer, NULL, MESSAGE_TYPE_INFO, NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_WHITE"), getX_INLINE(), getY_INLINE());
	// The AI observe mode also shows the purchases of the AI to the observer
	if (GC.getGameINLINE().isObserveMode() && GC.getGameINLINE().getActivePlayer() != getOwnerINLINE())
	{
		gDLL->getInterfaceIFace()->addMessage(GC.getGameINLINE().getActivePlayer(), false, GC.getEVENT_MESSAGE_TIME(), szBuffer, NULL, MESSAGE_TYPE_INFO, NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_WHITE"), getX_INLINE(), getY_INLINE());
	}

	kOwner.changeGold(-getGreatPeopleHurryCost());
	changeGreatPeopleProgress(iPoints);

	if (eHurryUnit != NO_UNIT)
	{
		changeGreatPeopleUnitProgress(eHurryUnit, iPoints);
		eGreatPeopleUnit = eHurryUnit;
	}
	else
	{
		// By the shares of the stored points; the rest of the rounding goes to the unit with the most points
		iTotal = getTotalGreatPeopleUnitProgress();
		iGiven = 0;
		eLargestUnit = NO_UNIT;
		for (iI = 0; iI < GC.getNumUnitInfos(); iI++)
		{
			if (getGreatPeopleUnitProgress((UnitTypes)iI) > 0)
			{
				if (eLargestUnit == NO_UNIT || getGreatPeopleUnitProgress((UnitTypes)iI) > getGreatPeopleUnitProgress(eLargestUnit))
				{
					eLargestUnit = (UnitTypes)iI;
				}
			}
		}
		for (iI = 0; iI < GC.getNumUnitInfos(); iI++)
		{
			iChange = (iPoints * getGreatPeopleUnitProgress((UnitTypes)iI)) / iTotal;
			if (iChange > 0)
			{
				changeGreatPeopleUnitProgress((UnitTypes)iI, iChange);
				iGiven += iChange;
			}
		}
		if (eLargestUnit != NO_UNIT && iPoints > iGiven)
		{
			changeGreatPeopleUnitProgress(eLargestUnit, iPoints - iGiven);
		}

		eGreatPeopleUnit = chooseGreatPeopleUnit();
	}

	if (eGreatPeopleUnit != NO_UNIT)
	{
		createGreatPeopleFromProgress(eGreatPeopleUnit);
	}

	return true;
}

// The great person of the stored points, chosen at random by the points of each unit (moved here from doGreatPeople by this
// mod). NO_UNIT when no points are stored
UnitTypes CvCity::chooseGreatPeopleUnit()
{
	int iTotalGreatPeopleUnitProgress = getTotalGreatPeopleUnitProgress();
	int iI;

	if (iTotalGreatPeopleUnitProgress <= 0)
	{
		return NO_UNIT;
	}

	int iGreatPeopleUnitRand = GC.getGameINLINE().getSorenRandNum(iTotalGreatPeopleUnitProgress, "Great Person");

	for (iI = 0; iI < GC.getNumUnitInfos(); iI++)
	{
		if (iGreatPeopleUnitRand < getGreatPeopleUnitProgress((UnitTypes)iI))
		{
			return ((UnitTypes)iI);
		}
		else
		{
			iGreatPeopleUnitRand -= getGreatPeopleUnitProgress((UnitTypes)iI);
		}
	}

	return NO_UNIT;
}

// The great person is born from the full bar: the threshold leaves the progress, the points of each unit go back to 0
// (moved here from doGreatPeople by Trait Workshop)
void CvCity::createGreatPeopleFromProgress(UnitTypes eGreatPersonUnit)
{
	int iI;

	changeGreatPeopleProgress(-(GET_PLAYER(getOwnerINLINE()).greatPeopleThreshold(false)));

	for (iI = 0; iI < GC.getNumUnitInfos(); iI++)
	{
		setGreatPeopleUnitProgress(((UnitTypes)iI), 0);
	}

	createGreatPeople(eGreatPersonUnit, true, false);
}

// Each turn, after the points of the turn: a full bar gives a great person (moved here from doGreatPeople by Trait Workshop)
void CvCity::doGreatPeopleBirth()
{
	if (getGreatPeopleProgress() >= GET_PLAYER(getOwnerINLINE()).greatPeopleThreshold(false))
	{
		UnitTypes eGreatPeopleUnit = chooseGreatPeopleUnit();

		if (eGreatPeopleUnit != NO_UNIT)
		{
			createGreatPeopleFromProgress(eGreatPeopleUnit);
		}
	}
}

// iGreatPeopleToCapitalPercent of the traits (added by Trait Workshop): the share of the points that reaches the capital
int CvPlayer::getGreatPeoplePoolPercent() const
{
	return std::max(0, sumTraitValues(&CvTraitInfo::getGreatPeoplePoolPercent));
}

// The city whose bar gets the great people points of this city, the capital. NULL when the city keeps them: without the trait, in
// the capital, or without a capital (added by Trait Workshop)
CvCity* CvCity::getGreatPeoplePoolCity() const
{
	if (GET_PLAYER(getOwnerINLINE()).getGreatPeoplePoolPercent() <= 0)
	{
		return NULL;
	}

	CvCity* pCapital = GET_PLAYER(getOwnerINLINE()).getCapitalCity();

	return ((pCapital == this) ? NULL : pCapital);
}

// The points stored in the bar that the points of this city go to, for the screens and the AI (added by Trait Workshop)
int CvCity::getGreatPeoplePoolProgress() const
{
	CvCity* pPoolCity = getGreatPeoplePoolCity();

	return ((pPoolCity != NULL) ? pPoolCity->getGreatPeopleProgress() : getGreatPeopleProgress());
}

// The points the bar of this city gets each turn: none when they go to the capital, and in the capital with the points of the
// other cities (added by Trait Workshop)
int CvCity::getGreatPeopleBarRate() const
{
	const CvPlayer& kOwner = GET_PLAYER(getOwnerINLINE());
	CvCity* pLoopCity;
	int iRate;
	int iLoop;

	if (getGreatPeoplePoolCity() != NULL)
	{
		return 0;
	}

	iRate = getGreatPeopleRate();

	int iPercent = kOwner.getGreatPeoplePoolPercent();
	if (iPercent > 0 && kOwner.getCapitalCity() == this)
	{
		for (pLoopCity = kOwner.firstCity(&iLoop); pLoopCity != NULL; pLoopCity = kOwner.nextCity(&iLoop))
		{
			if (pLoopCity != this)
			{
				iRate += (pLoopCity->getGreatPeopleRate() * iPercent) / 100;
			}
		}
	}

	return iRate;
}

// Each turn, instead of the bar of the city: its points and those stored in it before go to the capital, each kind to its own. What
// iGreatPeopleToCapitalPercent leaves out is lost. false when the city keeps its points (added by Trait Workshop)
bool CvCity::doGreatPeoplePool()
{
	CvCity* pPoolCity = getGreatPeoplePoolCity();
	int iPercent;
	int iPoints;
	int iI;

	if (pPoolCity == NULL)
	{
		return false;
	}

	iPercent = GET_PLAYER(getOwnerINLINE()).getGreatPeoplePoolPercent();

	pPoolCity->changeGreatPeopleProgress(((getGreatPeopleProgress() + getGreatPeopleRate()) * iPercent) / 100);
	changeGreatPeopleProgress(-getGreatPeopleProgress());

	for (iI = 0; iI < GC.getNumUnitInfos(); iI++)
	{
		iPoints = getGreatPeopleUnitProgress((UnitTypes)iI) + getGreatPeopleUnitRateWithTraits((UnitTypes)iI);
		if (iPoints > 0)
		{
			pPoolCity->changeGreatPeopleUnitProgress(((UnitTypes)iI), std::max(1, (iPoints * iPercent) / 100));
			setGreatPeopleUnitProgress(((UnitTypes)iI), 0);
		}
	}

	return true;
}

// Each turn after all cities, whose points are in the bar of the capital then: so the great person comes in the turn that the screens
// show (getGreatPeopleBarRate), however the cities are ordered (added by Trait Workshop)
void CvPlayer::doGreatPeoplePoolBirth()
{
	CvCity* pCapital = getCapitalCity();

	if (pCapital != NULL && getGreatPeoplePoolPercent() > 0 && !pCapital->isDisorder())
	{
		pCapital->doGreatPeopleBirth();
	}
}

// The help of the great people bar with iGreatPeopleToCapitalPercent of the traits (added by Trait Workshop)
void CvGameTextMgr::setGreatPeoplePoolHelp(CvWStringBuffer& szBuffer, const CvCity& kCity)
{
	CvCity* pPoolCity = kCity.getGreatPeoplePoolCity();

	if (pPoolCity != NULL)
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_GREAT_PEOPLE_POOL_CITY", pPoolCity->getNameKey()));
	}
	else if (kCity.getGreatPeopleBarRate() > kCity.getGreatPeopleRate())
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_GREAT_PEOPLE_POOL_CAPITAL", kCity.getGreatPeopleBarRate() - kCity.getGreatPeopleRate()));
	}
}

// GreatPeopleHurry of the traits (added by Trait Workshop): the AI buys the great people of its cities with the gold above its
// gold target (AI_goldTarget), the cheapest purchase first, and none while in financial trouble. Each purchase empties the
// bar of the city, so a city buys at most once per turn. Called on every computer like the rest of the AI turn
void CvPlayerAI::AI_doGreatPeopleHurry()
{
	CvCity* pLoopCity;
	CvCity* pBestCity;
	int iBestCost;
	int iCost;
	int iLoop;

	if (getGreatPeopleHurryGold() <= 0 || AI_isFinancialTrouble())
	{
		return;
	}

	while (true)
	{
		pBestCity = NULL;
		iBestCost = MAX_INT;

		for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
		{
			if (pLoopCity->canHurryGreatPeople())
			{
				iCost = pLoopCity->getGreatPeopleHurryCost();
				if (getGold() - iCost >= AI_goldTarget() && iCost < iBestCost)
				{
					iBestCost = iCost;
					pBestCity = pLoopCity;
				}
			}
		}

		if (pBestCity == NULL || !pBestCity->hurryGreatPeople())
		{
			return;
		}
	}
}

// A unit built with hammers that joins a city as a great person and needs a trait (PrereqOrTraits and GreatPeoples of the
// unit; e.g. the thinkers of the Hundred Schools, added by Trait Workshop). The BtS AI never trains the great person unit AIs
// (AI_unitValue gives them nothing). The cheapest one, with iOdds % chance. The unit then joins a city with its unit AI
// (AI_join of CvUnitAI)
bool CvCityAI::AI_chooseTraitGreatPerson(int iOdds)
{
	UnitTypes eBestUnit = NO_UNIT;
	int iBestCost = MAX_INT;
	int iI;
	int iJ;

	if (GC.getGameINLINE().getSorenRandNum(100, "AI choose trait great person") >= iOdds)
	{
		return false;
	}

	for (iI = 0; iI < GC.getNumUnitClassInfos(); iI++)
	{
		UnitTypes eUnit = (UnitTypes)GET_PLAYER(getOwnerINLINE()).getCivilizationUnit(iI);
		if (eUnit == NO_UNIT)
		{
			continue;
		}

		CvUnitInfo& kUnit = GC.getUnitInfo(eUnit);
		if (kUnit.getNumPrereqOrTraits() <= 0 || kUnit.getProductionCost() <= 0)
		{
			continue;
		}

		bool bJoins = false;
		for (iJ = 0; iJ < GC.getNumSpecialistInfos(); iJ++)
		{
			if (kUnit.getGreatPeoples(iJ))
			{
				bJoins = true;
				break;
			}
		}

		if (bJoins && canTrain(eUnit) && getProductionNeeded(eUnit) < iBestCost)
		{
			iBestCost = getProductionNeeded(eUnit);
			eBestUnit = eUnit;
		}
	}

	if (eBestUnit == NO_UNIT)
	{
		return false;
	}

	return AI_chooseUnit(eBestUnit, (UnitAITypes)GC.getUnitInfo(eBestUnit).getDefaultUnitAIType());
}
