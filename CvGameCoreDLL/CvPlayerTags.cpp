// CvPlayerTags.cpp (added by Trait Workshop)
//
// The other functions of CvPlayer added by Trait Workshop, moved out of CvPlayer.cpp (those of the traits are in
// CvPlayerTraits.cpp): the starting units, the goody of your choice, the plots where a city can be founded, the prereqs
// of the builds and the techs, the forced and the hidden civics, the espionage points stocked before contact, the
// espionage missions against great people, the votes and the projects with a stock per era.
//
// At the end: parts of canCreate, getProductionNeeded and the espionage missions.

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvArea.h"
#include "CvGameAI.h"
#include "CvMap.h"
#include "CvPlot.h"
#include "CvRandom.h"
#include "CvTeamAI.h"
#include "CvGameCoreUtils.h"
#include "CvPlayerAI.h"
#include "CvPlayer.h"
#include "CvArtFileMgr.h"
#include "CvDiploParameters.h"
#include "CvInitCore.h"
#include "CyArgsList.h"
#include "CvInfos.h"
#include "CvPopupInfo.h"
#include "FProfiler.h"
#include "CvGameTextMgr.h"
#include "CyCity.h"
#include "CyPlot.h"
#include "CyUnit.h"
#include "CyPlayer.h"
#include "CvEventReporter.h"
#include "CvDLLInterfaceIFaceBase.h"
#include "CvDLLEntityIFaceBase.h"
#include "CvDLLEngineIFaceBase.h"
#include "CvDLLFAStarIFaceBase.h"
#include "CvDLLPythonIFaceBase.h"

// The starting units without Advanced Start, on the starting plot: the free units of the civilization, the defenders, the
// workers and the explorers, with the multipliers of the start era and of the difficulty (the AI values for an AI). A part of
// initFreeUnits, also used for an AI that joins the game by FoundingVassal of the traits (added by Trait Workshop)
void CvPlayer::addStartingUnits()
{
	UnitTypes eLoopUnit;
	int iFreeCount;
	int iI, iJ;

	for (iI = 0; iI < GC.getNumUnitClassInfos(); iI++)
	{
		eLoopUnit = (UnitTypes)getCivilizationUnit(iI);

		if (eLoopUnit != NO_UNIT)
		{
			iFreeCount = GC.getCivilizationInfo(getCivilizationType()).getCivilizationFreeUnitsClass(iI);

			iFreeCount *= (GC.getEraInfo(GC.getGameINLINE().getStartEra()).getStartingUnitMultiplier() + ((!isHuman()) ? GC.getHandicapInfo(getAIHandicapType()).getAIStartingUnitMultiplier() : 0));

			for (iJ = 0; iJ < iFreeCount; iJ++)
			{
				addFreeUnit(eLoopUnit);
			}
		}
	}

	iFreeCount = GC.getEraInfo(GC.getGameINLINE().getStartEra()).getStartingDefenseUnits();
	iFreeCount += GC.getHandicapInfo(getHandicapType()).getStartingDefenseUnits();

	if (!isHuman())
	{
		iFreeCount += GC.getHandicapInfo(getAIHandicapType()).getAIStartingDefenseUnits();
	}

	if (iFreeCount > 0)
	{
		addFreeUnitAI(UNITAI_CITY_DEFENSE, iFreeCount);
	}

	iFreeCount = GC.getEraInfo(GC.getGameINLINE().getStartEra()).getStartingWorkerUnits();
	iFreeCount += GC.getHandicapInfo(getHandicapType()).getStartingWorkerUnits();

	if (!isHuman())
	{
		iFreeCount += GC.getHandicapInfo(getAIHandicapType()).getAIStartingWorkerUnits();
	}

	if (iFreeCount > 0)
	{
		addFreeUnitAI(UNITAI_WORKER, iFreeCount);
	}

	iFreeCount = GC.getEraInfo(GC.getGameINLINE().getStartEra()).getStartingExploreUnits();
	iFreeCount += GC.getHandicapInfo(getHandicapType()).getStartingExploreUnits();

	if (!isHuman())
	{
		iFreeCount += GC.getHandicapInfo(getAIHandicapType()).getAIStartingExploreUnits();
	}

	if (iFreeCount > 0)
	{
		addFreeUnitAI(UNITAI_EXPLORE, iFreeCount);
	}

	loadSeaStartUnits();	// SeaStart of the traits (added by Trait Workshop)
}

// The reward of a goody hut, chosen at random from the list of the handicap (the loop of doGoody, moved here by Trait Workshop)
void CvPlayer::doRandomGoody(CvPlot* pPlot, CvUnit* pUnit)
{
	for (int iI = 0; iI < GC.getDefineINT("NUM_DO_GOODY_ATTEMPTS"); iI++)
	{
		if (GC.getHandicapInfo(getHandicapType()).getNumGoodies() > 0)
		{
			GoodyTypes eGoody = (GoodyTypes)GC.getHandicapInfo(getHandicapType()).getGoodies(GC.getGameINLINE().getSorenRandNum(GC.getHandicapInfo(getHandicapType()).getNumGoodies(), "Goodies"));

			FAssert(eGoody >= 0);
			FAssert(eGoody < GC.getNumGoodyInfos());

			if (canReceiveGoody(pPlot, eGoody, pUnit))
			{
				receiveGoody(pPlot, eGoody, pUnit);

				// Python Event
				CvEventReporter::getInstance().goodyReceived(getID(), pPlot, pUnit, eGoody);
				doTraitPythonHook(TRAIT_PYHOOK_GOODY_RECEIVED, CvTraitHookArgs().addPlot(pPlot).addInt(eGoody));	// PyOnGoodyReceived (added by Trait Workshop)
				break;
			}
		}
	}
}

// The text of a button of the popup of bChooseGoody (added by Trait Workshop): "12-52 gold", "Settler", "New technology"
static CvWString getChooseGoodyText(const CvPlayer& kPlayer, GoodyTypes eGoody)
{
	CvGoodyInfo& kGoody = GC.getGoodyInfo(eGoody);
	int iGrowthPercent = GC.getGameSpeedInfo(GC.getGameINLINE().getGameSpeedType()).getGrowthPercent();
	int iMinGold = (kGoody.getGold() * iGrowthPercent) / 100;
	int iMaxGold = ((kGoody.getGold() + std::max(0, kGoody.getGoldRand1() - 1) + std::max(0, kGoody.getGoldRand2() - 1)) * iGrowthPercent) / 100;
	CvWString szText;

	if (iMaxGold > 0)
	{
		szText += gDLL->getText("TXT_KEY_CHOOSE_GOODY_GOLD", iMinGold, iMaxGold);
	}
	if (kGoody.getUnitClassType() != NO_UNITCLASS)
	{
		UnitTypes eUnit = (UnitTypes)kPlayer.getCivilizationUnit(kGoody.getUnitClassType());
		if (eUnit != NO_UNIT)
		{
			szText += (szText.empty() ? L"" : L", ");
			szText += GC.getUnitInfo(eUnit).getDescription();
		}
	}
	if (kGoody.isTech())
	{
		szText += (szText.empty() ? L"" : L", ");
		szText += gDLL->getText("TXT_KEY_CHOOSE_GOODY_TECH");
	}
	if (kGoody.getMapRange() > 0)
	{
		szText += (szText.empty() ? L"" : L", ");
		szText += gDLL->getText("TXT_KEY_CHOOSE_GOODY_MAP");
	}
	if (kGoody.getExperience() > 0)
	{
		szText += (szText.empty() ? L"" : L", ");
		szText += gDLL->getText("TXT_KEY_CHOOSE_GOODY_EXPERIENCE", kGoody.getExperience());
	}
	if (kGoody.getHealing() > 0)
	{
		szText += (szText.empty() ? L"" : L", ");
		szText += gDLL->getText("TXT_KEY_CHOOSE_GOODY_HEALING");
	}
	if (szText.empty())
	{
		szText = kGoody.getDescription();
	}

	return szText;
}

// bChooseGoody (added by Trait Workshop): a popup with the rewards the player can receive here, without the bad ones. The flags
// keep which goodies the buttons are, in their order. Only one: given at once. None: false, doGoody gives one at random
bool CvPlayer::launchChooseGoodyPopup(CvPlot* pPlot, CvUnit* pUnit)
{
	CvPopupInfo* pInfo;
	GoodyTypes eGoody;
	GoodyTypes eOnlyGoody = NO_GOODY;
	int iFlags = 0;
	int iCount = 0;
	int iI;

	if (GC.getNumGoodyInfos() > 31)
	{
		return false;
	}

	for (iI = 0; iI < GC.getHandicapInfo(getHandicapType()).getNumGoodies(); iI++)
	{
		eGoody = (GoodyTypes)GC.getHandicapInfo(getHandicapType()).getGoodies(iI);
		if (!(iFlags & (1 << eGoody)) && !GC.getGoodyInfo(eGoody).isBad() && canReceiveGoody(pPlot, eGoody, pUnit))
		{
			iFlags |= (1 << eGoody);
			eOnlyGoody = eGoody;
			iCount++;
		}
	}

	if (iCount == 0)
	{
		return false;
	}

	if (iCount == 1)
	{
		receiveGoody(pPlot, eOnlyGoody, pUnit);
		CvEventReporter::getInstance().goodyReceived(getID(), pPlot, pUnit, eOnlyGoody);
		doTraitPythonHook(TRAIT_PYHOOK_GOODY_RECEIVED, CvTraitHookArgs().addPlot(pPlot).addInt(eOnlyGoody));	// PyOnGoodyReceived (added by Trait Workshop)
		return true;
	}

	// On every computer; the popup only shows for this player
	pInfo = new CvPopupInfo(BUTTONPOPUP_PYTHON, GC.getMapINLINE().plotNumINLINE(pPlot->getX_INLINE(), pPlot->getY_INLINE()), pUnit->getID(), -1, iFlags);
	pInfo->setText(gDLL->getText("TXT_KEY_POPUP_CHOOSE_GOODY"));
	pInfo->setOnClickedPythonCallback("claudeChooseGoody");
	for (iI = 0; iI < GC.getNumGoodyInfos(); iI++)
	{
		if (iFlags & (1 << iI))
		{
			pInfo->addPythonButton(getChooseGoodyText(*this, (GoodyTypes)iI), "");
		}
	}
	gDLL->getInterfaceIFace()->addPopup(pInfo, getID());

	return true;
}

// The reward chosen in the popup of bChooseGoody, sent to every computer as a ModNetMessage (added by Trait Workshop). If it
// cannot be received any more (the unit died), one at random as usual
void CvPlayer::receiveChosenGoody(int iPlotIndex, int iUnitID, GoodyTypes eGoody)
{
	CvPlot* pPlot = GC.getMapINLINE().plotByIndexINLINE(iPlotIndex);
	CvUnit* pUnit = getUnit(iUnitID);
	bool bOffered = false;
	int iI;

	if (pPlot == NULL || eGoody < 0 || eGoody >= GC.getNumGoodyInfos())
	{
		return;
	}

	if (pUnit != NULL && pUnit->isDelayedDeath())
	{
		pUnit = NULL;
	}

	for (iI = 0; iI < GC.getHandicapInfo(getHandicapType()).getNumGoodies(); iI++)
	{
		if (GC.getHandicapInfo(getHandicapType()).getGoodies(iI) == eGoody)
		{
			bOffered = true;
		}
	}

	if (bOffered && !GC.getGoodyInfo(eGoody).isBad() && canReceiveGoody(pPlot, eGoody, pUnit))
	{
		receiveGoody(pPlot, eGoody, pUnit);
		CvEventReporter::getInstance().goodyReceived(getID(), pPlot, pUnit, eGoody);
		doTraitPythonHook(TRAIT_PYHOOK_GOODY_RECEIVED, CvTraitHookArgs().addPlot(pPlot).addInt(eGoody));	// PyOnGoodyReceived (added by Trait Workshop)
	}
	else
	{
		doRandomGoody(pPlot, pUnit);
	}
}

// The plot part of canFound (added by Trait Workshop): the terrain, the owner and the distance to the other cities, without the
// limits on the number of cities. pIgnoreCity (a city moved by RelocateDirection of a project) does not count for the
// distance
bool CvPlayer::canFoundPlot(int iX, int iY, bool bTestVisible, const CvCity* pIgnoreCity) const
{
	CvPlot* pPlot;
	CvPlot* pLoopPlot;
	bool bValid;
	int iRange;
	int iDX, iDY;

	pPlot = GC.getMapINLINE().plotINLINE(iX, iY);

	long lResult=0;
	if(GC.getUSE_CANNOT_FOUND_CITY_CALLBACK())
	{
		CyArgsList argsList;
		argsList.add((int)getID());
		argsList.add(iX);
		argsList.add(iY);
		gDLL->getPythonIFace()->callFunction(PYGameModule, "cannotFoundCity", argsList.makeFunctionArgs(), &lResult);

		if (lResult == 1)
		{
			return false;
		}
	}

	if (pPlot->isImpassable())
	{
		return false;
	}

	// A city would remove a landmark (iUniqueChance, added by Trait Workshop)
	if (pPlot->getImprovementType() != NO_IMPROVEMENT && GC.getImprovementInfo(pPlot->getImprovementType()).getUniqueChance() > 0)
	{
		return false;
	}

	if (pPlot->getFeatureType() != NO_FEATURE)
	{
		if (GC.getFeatureInfo(pPlot->getFeatureType()).isNoCity())
		{
			return false;
		}
	}

	// bFoundInForeignTerritory of the traits (added by Trait Workshop). The city plot becomes ours, the others go by culture
	if (pPlot->isOwned() && (pPlot->getOwnerINLINE() != getID()) && !isFoundInForeignTerritory())
	{
		return false;
	}

	bValid = false;

	if (!bValid)
	{
		if (GC.getTerrainInfo(pPlot->getTerrainType()).isFound())
		{
			bValid = true;
		}
	}

	if (!bValid)
	{
		if (GC.getTerrainInfo(pPlot->getTerrainType()).isFoundCoast())
		{
			if (pPlot->isCoastalLand())
			{
				bValid = true;
			}
		}
	}

	if (!bValid)
	{
		if (GC.getTerrainInfo(pPlot->getTerrainType()).isFoundFreshWater())
		{
			if (pPlot->isFreshWater())
			{
				bValid = true;
			}
		}
	}

/************************************************************************************************/
/* UNOFFICIAL_PATCH                       02/16/10                    EmperorFool & jdog5000    */
/*                                                                                              */
/* Bugfix                                                                                       */
/************************************************************************************************/
	// EF: canFoundCitiesOnWater callback handling was incorrect and ignored isWater() if it returned true
	if (pPlot->isWater())
	{
	if(GC.getUSE_CAN_FOUND_CITIES_ON_WATER_CALLBACK())
	{
			bValid = false;

		CyArgsList argsList2;
		argsList2.add(iX);
		argsList2.add(iY);
		lResult=0;
		gDLL->getPythonIFace()->callFunction(PYGameModule, "canFoundCitiesOnWater", argsList2.makeFunctionArgs(), &lResult);

	if (lResult == 1)
	{
		bValid = true;
	}
		}
	}
/************************************************************************************************/
/* UNOFFICIAL_PATCH                        END                                                  */
/************************************************************************************************/

	// SeaCities of the traits (added by Trait Workshop): the ocean, where an island rises (CvSeaCities.cpp)
	if (!bValid && !isOceanCityPlot(pPlot))
	{
		return false;
	}

	if (!bTestVisible)
	{
		// bNoInlandCities of SeaCities (added by Trait Workshop)
		if (isInlandCityForbidden(pPlot))
		{
			return false;
		}

		iRange = getMinCityRange();	// iMinCityRangeChange of the traits (added by Trait Workshop)

		for (iDX = -(iRange); iDX <= iRange; iDX++)
		{
			for (iDY = -(iRange); iDY <= iRange; iDY++)
			{
				pLoopPlot	= GC.getMapINLINE().plotXYForUnits(getID(), pPlot->getX_INLINE(), pPlot->getY_INLINE(), iDX, iDY);	// changed by Trait Workshop: MapWrap/bUnitsWrapX

				if (pLoopPlot != NULL)
				{
					if (pLoopPlot->isCity() && (pLoopPlot->getPlotCity() != pIgnoreCity))
					{
						if (pLoopPlot->area() == pPlot->area() || pPlot->isWater() || GC.getMapINLINE().isAreaAcrossEdges(getID(), pPlot->getArea(), pLoopPlot->getArea()))	// a new island keeps the distance from every city (SeaCities, added by Trait Workshop)	// changed by Trait Workshop: MapWrap/bUnitsWrapX
						{
							return false;
						}
					}
				}
			}
		}
	}

	return true;
}

// PrereqOrTraits of the build or UniqueBuilds of the civilization (added by Trait Workshop): a build with neither is for everyone
bool CvPlayer::hasBuildPrereq(BuildTypes eBuild) const
{
	CvBuildInfo& kBuild = GC.getBuildInfo(eBuild);

	if (kBuild.isCivilizationUnique())
	{
		if (getCivilizationType() != NO_CIVILIZATION && GC.getCivilizationInfo(getCivilizationType()).isUniqueBuild(eBuild))
		{
			return true;
		}

		return (kBuild.getNumPrereqOrTraits() > 0 && hasPrereqOrTrait(kBuild.getPrereqOrTraitsVector()));
	}

	return hasPrereqOrTrait(kBuild.getPrereqOrTraitsVector());
}

// PrereqOrTraits, UniqueBuilds, ReplacedBuild and DisableTraits of the builds (added by Trait Workshop): the player has the build,
// no trait of the player disables it, and no build of the player takes its place. A replacing build without traits or
// civilizations takes its place for all the players.
bool CvPlayer::canBuildByTraits(BuildTypes eBuild) const
{
	int iI;

	if (!hasBuildPrereq(eBuild))
	{
		return false;
	}

	if (hasDisableTrait(GC.getBuildInfo(eBuild).getDisableTraitsVector()))
	{
		return false;
	}

	for (iI = 0; iI < GC.getNumBuildInfos(); iI++)
	{
		if (GC.getBuildInfo((BuildTypes)iI).getReplacedBuild() == eBuild && hasBuildPrereq((BuildTypes)iI))
		{
			return false;
		}
	}

	return true;
}

// For the list of the advanced start, which asks without a plot (added by Trait Workshop): whether the player has a build for
// eImprovement (canBuildByTraits). True for an improvement that no build makes
bool CvPlayer::canBuildImprovementByTraits(ImprovementTypes eImprovement) const
{
	bool bHasBuild = false;
	int iI;

	for (iI = 0; iI < GC.getNumBuildInfos(); iI++)
	{
		if (GC.getBuildInfo((BuildTypes)iI).getImprovement() == eImprovement)
		{
			if (canBuildByTraits((BuildTypes)iI))
			{
				return true;
			}
			bHasBuild = true;
		}
	}

	return !bHasBuild;
}

// The prereq part of canResearch, moved here by Trait Workshop (IgnoreTechPrereqs of the traits): whether the team has the prereqs
// of eTech. With bTrade, a prereq the team got in a trade that it cannot trade on (no tech brokering) does not count
bool CvPlayer::isTechPrereqsKnown(TechTypes eTech, bool bTrade) const
{
	bool bFoundPossible;
	bool bFoundValid;
	int iI;

	bFoundPossible = false;
	bFoundValid = false;

	// A prereq that DisableTraits takes away from the team does not exist for it (added by Trait Workshop)
	for (iI = 0; iI < GC.getNUM_OR_TECH_PREREQS(); iI++)
	{
		TechTypes ePrereq = (TechTypes)GC.getTechInfo(eTech).getPrereqOrTechs(iI);
		if (ePrereq != NO_TECH && !GET_TEAM(getTeam()).isTechDisabled(ePrereq))
		{
			bFoundPossible = true;

			if (GET_TEAM(getTeam()).isHasTech(ePrereq))
			{
				if (!bTrade || GC.getGameINLINE().isOption(GAMEOPTION_NO_TECH_BROKERING) || !GET_TEAM(getTeam()).isNoTradeTech(ePrereq))
				{
					bFoundValid = true;
					break;
				}
			}
		}
	}

	if (bFoundPossible && !bFoundValid)
	{
		return false;
	}

	for (iI = 0; iI < GC.getNUM_AND_TECH_PREREQS(); iI++)
	{
		TechTypes ePrereq = (TechTypes)GC.getTechInfo(eTech).getPrereqAndTechs(iI);
		if (ePrereq != NO_TECH && !GET_TEAM(getTeam()).isTechDisabled(ePrereq))
		{
			if (!GET_TEAM(getTeam()).isHasTech(ePrereq))
			{
				return false;
			}
			
			if (bTrade && !GC.getGameINLINE().isOption(GAMEOPTION_NO_TECH_BROKERING) && GET_TEAM(getTeam()).isNoTradeTech(ePrereq))
			{
				return false;
			}
		}
	}

	return true;
}

// bNoForcedCivics (added by Trait Workshop): the player runs a civic with it
bool CvPlayer::isNoForcedCivics() const
{
	int iI;

	for (iI = 0; iI < getNumCivicEntries(); iI++)
	{
		if (getCivicByEntry(iI) != NO_CIVIC && GC.getCivicInfo(getCivicByEntry(iI)).isNoForcedCivics())
		{
			return true;
		}
	}

	return false;
}

// A civic the player runs has the flag (added by Trait Workshop)
bool CvPlayer::hasCivicFlag(bool (CvCivicInfo::*pGetter)() const) const
{
	int iI;

	for (iI = 0; iI < getNumCivicEntries(); iI++)
	{
		if (getCivicByEntry(iI) != NO_CIVIC && (GC.getCivicInfo(getCivicByEntry(iI)).*pGetter)())
		{
			return true;
		}
	}

	return false;
}

// bHiddenTerritory of the civics (added by Trait Workshop): the plots of this player that another team does not see now become
// unrevealed for that team (the cities on them too). Not for this team, its vassals and master (isFriendlyTerritory), the
// barbarians, and the teams that know a tech with bMapVisible
void CvPlayer::doHiddenTerritory()
{
	PROFILE_FUNC();

	bool abChanged[MAX_TEAMS];
	bool abHideFrom[MAX_TEAMS];
	bool bAny;
	CvPlot* pLoopPlot;
	int iI;
	int iJ;

	if (!hasCivicFlag(&CvCivicInfo::isHiddenTerritory))
	{
		return;
	}

	bAny = false;
	for (iI = 0; iI < MAX_TEAMS; iI++)
	{
		abChanged[iI] = false;
		abHideFrom[iI] = (iI != getTeam() && GET_TEAM((TeamTypes)iI).isAlive() && !GET_TEAM((TeamTypes)iI).isBarbarian() &&
			!GET_TEAM((TeamTypes)iI).isFriendlyTerritory(getTeam()) && !GET_TEAM((TeamTypes)iI).hasMapVisibleTech());
		bAny = (bAny || abHideFrom[iI]);
	}

	if (!bAny)
	{
		return;
	}

	for (iJ = 0; iJ < GC.getMapINLINE().numPlotsINLINE(); iJ++)
	{
		pLoopPlot = GC.getMapINLINE().plotByIndexINLINE(iJ);

		if (pLoopPlot->getOwnerINLINE() == getID())
		{
			for (iI = 0; iI < MAX_TEAMS; iI++)
			{
				if (abHideFrom[iI] && pLoopPlot->isRevealed((TeamTypes)iI, false) && !pLoopPlot->isVisible((TeamTypes)iI, false))
				{
					pLoopPlot->setRevealed((TeamTypes)iI, false, false, NO_TEAM, false);
					abChanged[iI] = true;
				}
			}
		}
	}

	// The trade networks of the players of the teams pass only revealed plots
	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).isAlive() && abChanged[GET_PLAYER((PlayerTypes)iI).getTeam()])
		{
			GET_PLAYER((PlayerTypes)iI).updatePlotGroups();
		}
	}
}

// The resolutions force a civic of the civic option on this player (added by Trait Workshop): CvGame::isForceCivicOption, unless
// the player runs a civic with bNoForcedCivics
bool CvPlayer::isForcedCivicOption(CivicOptionTypes eCivicOption) const
{
	return (GC.getGameINLINE().isForceCivicOption(eCivicOption) && !isNoForcedCivics());
}

// The plot whose region is the home of the player (added by Trait Workshop): the capital, or the starting plot before the first
// city. Moving the capital moves the home
CvPlot* CvPlayer::getHomePlot() const
{
	CvCity* pCapitalCity = getCapitalCity();

	if (pCapitalCity != NULL)
	{
		return pCapitalCity->plot();
	}

	return getStartingPlot();
}

// The percent of unhappiness the war weariness of our team against the team of ePlayer would cause (added by Trait Workshop, for
// iWarWearinessCombatPercent of the promotions). CvTeam::getWarWeariness keeps counting when the unhappiness is 0, falls
// slowly during the war and by 99% at peace. As updateWarWearinessPercentAnger, but for one team, without
// iEnemyWarWearinessModifier of the other team and before the iWarWearinessModifier of the traits, civics and buildings (so
// -100% still counts); in percent of the population, not in PERCENT_ANGER_DIVISOR
int CvPlayer::getWarWearinessAngerPercentAgainst(PlayerTypes ePlayer) const
{
	int iAnger;

	if (ePlayer == NO_PLAYER || ePlayer == getID() || isBarbarian() || isMinorCiv() || GET_PLAYER(ePlayer).isBarbarian() || GET_PLAYER(ePlayer).isMinorCiv() || GET_PLAYER(ePlayer).getTeam() == getTeam())
	{
		return 0;
	}

	iAnger = getModifiedWarWearinessPercentAnger(GET_TEAM(getTeam()).getWarWeariness(GET_PLAYER(ePlayer).getTeam()) / 100);
	return (iAnger * 100) / std::max(1, GC.getPERCENT_ANGER_DIVISOR());
}

// The number of units of the class this player has completed in its cities, also those that are dead or settled. Used by
// iCostGrowthPercent of the units (added by Trait Workshop)
int CvPlayer::getUnitClassTrained(UnitClassTypes eIndex) const
{
	FAssertMsg(eIndex >= 0, "eIndex is expected to be non-negative (invalid Index)");
	FAssertMsg(eIndex < GC.getNumUnitClassInfos(), "eIndex is expected to be within maximum bounds (invalid Index)");
	return m_paiUnitClassTrained[eIndex];
}

void CvPlayer::changeUnitClassTrained(UnitClassTypes eIndex, int iChange)
{
	FAssertMsg(eIndex >= 0, "eIndex is expected to be non-negative (invalid Index)");
	FAssertMsg(eIndex < GC.getNumUnitClassInfos(), "eIndex is expected to be within maximum bounds (invalid Index)");
	m_paiUnitClassTrained[eIndex] += iChange;
}

// Added by Trait Workshop: the espionage points of the turn (the commerce, ExplorationRewards of the traits). Without contact they
// are lost as in BtS (returns false), or kept until the player has met a team with bStockEspionageBeforeContact of the traits
bool CvPlayer::receiveEspionage(int iPoints)
{
	GET_TEAM(getTeam()).changeEspionagePointsEver(iPoints);

	if (divideEspionage(iPoints))
	{
		return true;
	}

	if (hasTraitFlag(&CvTraitInfo::isStockEspionageBeforeContact))
	{
		m_iStockedEspionage += iPoints;
		return true;
	}

	return false;
}

int CvPlayer::getStockedEspionage() const
{
	return m_iStockedEspionage;
}

// Divide up Espionage between Teams: the loop of BtS for any number of points (added by Trait Workshop). False if the player has met
// no living team: nothing is given
bool CvPlayer::divideEspionage(int iPoints)
{
	bool bMet = false;

	for (int iLoop = 0; iLoop < MAX_CIV_TEAMS; iLoop++)
	{
		if (getTeam() != iLoop)
		{
			if (GET_TEAM((TeamTypes)iLoop).isAlive())
			{
				if (GET_TEAM(getTeam()).isHasMet((TeamTypes)iLoop))
				{
					int iSpending = getEspionageSpending((TeamTypes)iLoop, iPoints);

					if (iSpending > 0)
					{
						GET_TEAM(getTeam()).changeEspionagePointsAgainstTeam((TeamTypes)iLoop, iSpending);
					}

					bMet = true;
				}
			}
		}
	}

	return bMet;
}

int CvPlayer::getBaseVotes(VoteTypes eVote, VoteSourceTypes eVoteSource) const
{
	int iVotes = 0;

	ReligionTypes eReligion = GC.getGameINLINE().getVoteSourceReligion(eVoteSource);

	if (NO_VOTE == eVote)
	{
		if (NO_RELIGION != eReligion)
		{
			iVotes = getReligionPopulation(eReligion);
		}
		else
		{
			iVotes = getTotalPopulation();
		}
	}
	else
	{
		if (!GC.getVoteInfo(eVote).isVoteSourceType(eVoteSource))
		{
			return 0;
		}

		if (GC.getVoteInfo(eVote).isCivVoting())
		{
			if (NO_RELIGION == eReligion || getHasReligionCount(eReligion) > 0)
			{
				iVotes = 1;
			}
		}
		else if (GC.getVoteInfo(eVote).isCityVoting())
		{
			if (NO_RELIGION != eReligion)
			{
				iVotes = getHasReligionCount(eReligion);
			}
			else
			{
				iVotes = getNumCities();
			}
		}
		else
		{
			if (NO_RELIGION == eReligion)
			{
				iVotes = getTotalPopulation();
			}
			else
			{
				iVotes = getReligionPopulation(eReligion);
			}
		}

		if (NO_RELIGION != eReligion && getStateReligion() == eReligion)
		{
			iVotes *= (100 + GC.getVoteInfo(eVote).getStateReligionVotePercent());
			iVotes /= 100;
		}
	}

	return iVotes;
}

// PrereqOrTraits and DisableTraits of the espionage missions (added by Trait Workshop): a mission with PrereqOrTraits needs one
// of the traits, a mission with DisableTraits is off for a player with one of the traits
bool CvPlayer::isEspionageMissionAllowed(EspionageMissionTypes eMission) const
{
	CvEspionageMissionInfo& kMission = GC.getEspionageMissionInfo(eMission);

	if (getLeaderType() == NO_LEADER)
	{
		return kMission.getPrereqOrTraitsVector().empty();
	}

	if (!hasPrereqOrTrait(kMission.getPrereqOrTraitsVector()))
	{
		return false;
	}

	if (hasDisableTrait(kMission.getDisableTraitsVector()))
	{
		return false;
	}

	return true;
}

// The settled great person that bKillGreatPerson or bKidnapGreatPerson targets in pCity (added by Trait Workshop): iExtraData
// is the specialist the player chose, -1 for the first one. Settled great persons are the free specialists a great
// person unit settles as, without those of the buildings (CvCity::getAddedFreeSpecialistCount). NO_SPECIALIST when
// there is none
SpecialistTypes CvPlayer::getSpyGreatPersonTarget(const CvCity* pCity, int iExtraData) const
{
	int iI;

	if (NULL == pCity)
	{
		return NO_SPECIALIST;
	}

	if (iExtraData >= 0)
	{
		if (iExtraData < GC.getNumSpecialistInfos() && ::getGreatPersonUnitClass((SpecialistTypes)iExtraData) != NO_UNITCLASS
			&& pCity->getAddedFreeSpecialistCount((SpecialistTypes)iExtraData) > 0)
		{
			return (SpecialistTypes)iExtraData;
		}
		return NO_SPECIALIST;
	}

	for (iI = 0; iI < GC.getNumSpecialistInfos(); iI++)
	{
		if (::getGreatPersonUnitClass((SpecialistTypes)iI) != NO_UNITCLASS && pCity->getAddedFreeSpecialistCount((SpecialistTypes)iI) > 0)
		{
			return (SpecialistTypes)iI;
		}
	}

	return NO_SPECIALIST;
}

// The great person unit of this player that settles as eSpecialist (added by Trait Workshop: bKidnapGreatPerson). The unique
// units of the civilization and the traits count. NO_UNIT when there is none
UnitTypes CvPlayer::getGreatPersonUnit(SpecialistTypes eSpecialist) const
{
	UnitClassTypes eUnitClass = ::getGreatPersonUnitClass(eSpecialist);

	if (eUnitClass == NO_UNITCLASS)
	{
		return NO_UNIT;
	}

	return (UnitTypes)getCivilizationUnit(eUnitClass);
}

// Times that the cities of this player have completed the project (added by Trait Workshop: iStockPerEra and iCostGrowthPercent of the
// projects). The count of the team (CvTeam::getProjectCount) has no projects with RelocateDirection and is shared with the allies
int CvPlayer::getProjectsCreated(ProjectTypes eProject) const
{
	FAssertMsg(eProject >= 0 && eProject < GC.getNumProjectInfos(), "eProject is expected to be within maximum bounds (invalid Index)");
	return m_paiProjectsCreated[eProject];
}

void CvPlayer::changeProjectsCreated(ProjectTypes eProject, int iChange)
{
	FAssertMsg(eProject >= 0 && eProject < GC.getNumProjectInfos(), "eProject is expected to be within maximum bounds (invalid Index)");
	m_paiProjectsCreated[eProject] += iChange;
}

// iStockPerEra of the projects (added by Trait Workshop): how many times the player can still create the project. Each era from the one
// in which the game started up to the current one gives iStockPerEra, and what was not used stays. -1 without the tag: no such limit
int CvPlayer::getProjectStock(ProjectTypes eProject) const
{
	int iStockPerEra = GC.getProjectInfo(eProject).getStockPerEra();

	if (iStockPerEra <= 0)
	{
		return -1;
	}

	int iEras = std::max(0, (int)getCurrentEra() - (int)GC.getGameINLINE().getStartEra()) + 1;
	return std::max(0, iStockPerEra * iEras - getProjectsCreated(eProject));
}

// For canCreate: the cities can make at the same time as many as there are in stock
bool CvPlayer::isProjectInStock(ProjectTypes eProject, bool bContinue, bool bTestVisible) const
{
	int iStock = getProjectStock(eProject);

	if (iStock < 0)
	{
		return true;
	}

	return (iStock > (bTestVisible ? 0 : GET_TEAM(getTeam()).getProjectMaking(eProject) + (bContinue ? -1 : 0)));
}

// iCostGrowthPercent of the projects (added by Trait Workshop), for getProductionNeeded: x(100 + percent)% for each one created
int CvPlayer::growProjectCost(ProjectTypes eProject, int iCost) const
{
	int iPercent = GC.getProjectInfo(eProject).getCostGrowthPercent();
	int iI;

	if (iPercent != 0)
	{
		for (iI = 0; iI < getProjectsCreated(eProject) && iCost < MAX_INT / 10000; iI++)
		{
			iCost = iCost * (100 + iPercent) / 100;
		}
	}

	return iCost;
}

// PrereqOrTechs and PrereqOrTraits of the project (added by Trait Workshop)
bool CvPlayer::hasProjectPrereqs(ProjectTypes eProject) const
{
	int iI;

	if (GC.getProjectInfo(eProject).getNumPrereqOrTechs() > 0)
	{
		bool bOrTech = false;
		for (iI = 0; iI < GC.getProjectInfo(eProject).getNumPrereqOrTechs(); iI++)
		{
			if (GET_TEAM(getTeam()).isHasTech((TechTypes)GC.getProjectInfo(eProject).getPrereqOrTechs(iI)))
			{
				bOrTech = true;
				break;
			}
		}

		if (!bOrTech)
		{
			return false;
		}
	}

	if (getLeaderType() == NO_LEADER ? !GC.getProjectInfo(eProject).getPrereqOrTraitsVector().empty() : !hasPrereqOrTrait(GC.getProjectInfo(eProject).getPrereqOrTraitsVector()))
	{
		return false;
	}

	return true;
}

// iCostGrowthPercent of the unit (added by Trait Workshop): x(100 + percent)% for every unit of CostGrowthUnitClasses completed
int CvPlayer::getGrownUnitCost(UnitTypes eUnit, int iProductionNeeded) const
{
	if (GC.getUnitInfo(eUnit).getCostGrowthPercent() != 0)
	{
		const std::vector<int>& aiClasses = GC.getUnitInfo(eUnit).getCostGrowthUnitClassesVector();
		int iTrained = 0;
		int iGrowth;
		for (iGrowth = 0; iGrowth < (int)aiClasses.size(); iGrowth++)
		{
			iTrained += getUnitClassTrained((UnitClassTypes)aiClasses[iGrowth]);
		}
		for (iGrowth = 0; iGrowth < iTrained; iGrowth++)
		{
			iProductionNeeded *= 100 + GC.getUnitInfo(eUnit).getCostGrowthPercent();
			iProductionNeeded /= 100;
		}
	}

	return iProductionNeeded;
}

// bKillGreatPerson and bKidnapGreatPerson (added by Trait Workshop): a settled great person of the city (iExtraData: the
// specialist, -1 for the first one). Kidnapping needs a capital, where the unit appears. The cost: iCost, as the
// missions without a cost factor
int CvPlayer::getGreatPersonMissionCost(EspionageMissionTypes eMission, const CvCity* pCity, int iExtraData, int iBaseMissionCost) const
{
	CvEspionageMissionInfo& kMission = GC.getEspionageMissionInfo(eMission);

	SpecialistTypes eSpecialist = getSpyGreatPersonTarget(pCity, iExtraData);
	if (NO_SPECIALIST != eSpecialist)
	{
		if (!kMission.isKidnapGreatPerson() || (getCapitalCity() != NULL && getGreatPersonUnit(eSpecialist) != NO_UNIT))
		{
			return (iBaseMissionCost * GC.getGameSpeedInfo(GC.getGameINLINE().getGameSpeedType()).getResearchPercent()) / 100;
		}
	}

	return -1;
}

// bKillGreatPerson and bKidnapGreatPerson of the espionage missions (added by Trait Workshop): true if it happened, with the
// message for the target in szBuffer
bool CvPlayer::doGreatPersonMission(EspionageMissionTypes eMission, CvPlot* pPlot, int iExtraData, CvWString& szBuffer)
{
	CvEspionageMissionInfo& kMission = GC.getEspionageMissionInfo(eMission);

	if (kMission.isKillGreatPerson() || kMission.isKidnapGreatPerson())
	{
		if (NULL != pPlot)
		{
			CvCity* pCity = pPlot->getPlotCity();
			SpecialistTypes eSpecialist = getSpyGreatPersonTarget(pCity, iExtraData);

			if (NULL != pCity && NO_SPECIALIST != eSpecialist)
			{
				CvCity* pCapital = getCapitalCity();
				UnitTypes eUnit = getGreatPersonUnit(eSpecialist);

				if (kMission.isKidnapGreatPerson())
				{
					if (NULL != pCapital && NO_UNIT != eUnit)
					{
						szBuffer = gDLL->getText("TXT_KEY_ESPIONAGE_TARGET_GREAT_PERSON_KIDNAPPED", GC.getSpecialistInfo(eSpecialist).getTextKeyWide(), pCity->getNameKey()).GetCString();
						pCity->changeFreeSpecialistCount(eSpecialist, -1);
						initUnit(eUnit, pCapital->getX_INLINE(), pCapital->getY_INLINE(), NO_UNITAI);
						gDLL->getInterfaceIFace()->addMessage(getID(), false, GC.getEVENT_MESSAGE_TIME(), gDLL->getText("TXT_KEY_ESPIONAGE_GREAT_PERSON_KIDNAPPED_TO", GC.getUnitInfo(eUnit).getTextKeyWide(), pCapital->getNameKey()), "AS2D_POSITIVE_DINK", MESSAGE_TYPE_INFO, GC.getUnitInfo(eUnit).getButton(), (ColorTypes)GC.getInfoTypeForString("COLOR_GREEN"), pCapital->getX_INLINE(), pCapital->getY_INLINE());
						return true;
					}
				}
				else
				{
					szBuffer = gDLL->getText("TXT_KEY_ESPIONAGE_TARGET_GREAT_PERSON_KILLED", GC.getSpecialistInfo(eSpecialist).getTextKeyWide(), pCity->getNameKey()).GetCString();
					pCity->changeFreeSpecialistCount(eSpecialist, -1);
					return true;
				}
			}
		}
	}

	return false;
}
