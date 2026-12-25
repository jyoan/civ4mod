// CvConquestKnowledge.cpp (added by Trait Workshop)
//
// Conquest/Knowledge of the traits: a player with the trait takes the knowledge of a city it conquers, once per city (a city the player
// ever owned gives nothing, CvCity::isEverOwned):
// - bTech: one technology the old owner has and the player could research now. A human player chooses it in a popup, the AI takes the
//   one with the most research left. Not from the barbarians without bTechFromBarbarians
// - without such a technology: research for the current one, iResearchPerPopulation for each citizen before the conquest and
//   iResearchBuildingCostPercent % of the cost of the buildings that are left (both by the game speed), and iResearchCulturePercent % of
//   the culture of all players in the city
//
// CvPlayer::acquireCity calls takeConquestKnowledge, before a city can be razed. The popup keeps the old owner and the research, and
// makes its list when it opens; the choice goes to every computer as a ModNetMessage (receiveConquestKnowledge), which looks again
// whether the technology can still be had.

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvGameAI.h"
#include "CvPlot.h"
#include "CvCity.h"
#include "CvTeamAI.h"
#include "CvPlayerAI.h"
#include "CvGameCoreUtils.h"
#include "CvGameTextMgr.h"
#include "CvInfos.h"
#include "CvPopupInfo.h"
#include "CvMessageControl.h"
#include "CvDLLInterfaceIFaceBase.h"


// --- CvTraitInfo

// iResearchPerPopulation by the game speed
int CvTraitInfo::getConquestScaledResearchPerPopulation() const
{
	int iResearch = getConquestResearchPerPopulation();

	if (GC.getGameINLINE().isFinalInitialized() && GC.getGameINLINE().getGameSpeedType() != NO_GAMESPEED)
	{
		iResearch = (iResearch * GC.getGameSpeedInfo(GC.getGameINLINE().getGameSpeedType()).getResearchPercent()) / 100;
	}

	return iResearch;
}


// --- CvPlayer

bool CvPlayer::isConquestKnowledge() const
{
	return hasTraitFlag(&CvTraitInfo::isConquestKnowledge);
}

// The player can take the technology from a city of ePlayer: known there, and the player could research it now
bool CvPlayer::canTakeTechFrom(TechTypes eTech, PlayerTypes ePlayer) const
{
	if (ePlayer == NO_PLAYER || eTech < 0 || eTech >= GC.getNumTechInfos())
	{
		return false;
	}

	if (GC.getTechInfo(eTech).isRepeat() || !GET_TEAM(GET_PLAYER(ePlayer).getTeam()).isHasTech(eTech))
	{
		return false;
	}

	if (!hasTraitFlag(&CvTraitInfo::isConquestTech))
	{
		return false;
	}

	if (GET_PLAYER(ePlayer).isBarbarian() && !hasTraitFlag(&CvTraitInfo::isConquestTechFromBarbarians))
	{
		return false;
	}

	return canResearch(eTech);
}

int CvPlayer::countTechsToTake(PlayerTypes ePlayer) const
{
	int iCount = 0;
	int iI;

	for (iI = 0; iI < GC.getNumTechInfos(); iI++)
	{
		if (canTakeTechFrom((TechTypes)iI, ePlayer))
		{
			iCount++;
		}
	}

	return iCount;
}

// The one with the most research left
TechTypes CvPlayer::getBestTechToTake(PlayerTypes ePlayer) const
{
	TechTypes eBestTech = NO_TECH;
	int iBestValue = -1;
	int iValue;
	int iI;

	for (iI = 0; iI < GC.getNumTechInfos(); iI++)
	{
		if (canTakeTechFrom((TechTypes)iI, ePlayer))
		{
			iValue = GET_TEAM(getTeam()).getResearchLeft((TechTypes)iI);
			if (iValue > iBestValue)
			{
				iBestValue = iValue;
				eBestTech = (TechTypes)iI;
			}
		}
	}

	return eBestTech;
}

// The research the city gives when there is no technology to take
int CvPlayer::getConquestResearch(const CvCity* pCity, int iPopulation) const
{
	int iPopulationResearch = sumTraitValues(&CvTraitInfo::getConquestResearchPerPopulation);
	int iBuildingPercent = sumTraitValues(&CvTraitInfo::getConquestResearchBuildingCostPercent);
	int iCulturePercent = sumTraitValues(&CvTraitInfo::getConquestResearchCulturePercent);
	int iResearch = iPopulation * iPopulationResearch;
	int iCost = 0;
	int iCulture = 0;
	int iI;

	if (iBuildingPercent != 0)
	{
		for (iI = 0; iI < GC.getNumBuildingInfos(); iI++)
		{
			if (pCity->getNumRealBuilding((BuildingTypes)iI) > 0)
			{
				iCost += pCity->getNumRealBuilding((BuildingTypes)iI) * std::max(0, GC.getBuildingInfo((BuildingTypes)iI).getProductionCost());
			}
		}

		iResearch += (iCost * iBuildingPercent) / 100;
	}

	iResearch = (iResearch * GC.getGameSpeedInfo(GC.getGameINLINE().getGameSpeedType()).getResearchPercent()) / 100;

	if (iCulturePercent != 0)
	{
		for (iI = 0; iI < MAX_PLAYERS; iI++)
		{
			iCulture += pCity->getCulture((PlayerTypes)iI);
		}

		iResearch += (iCulture / 100) * iCulturePercent + ((iCulture % 100) * iCulturePercent) / 100;
	}

	return std::max(0, iResearch);
}

// The player conquered the city from eOldOwner and never had it before. iPopulation: before the conquest
void CvPlayer::takeConquestKnowledge(const CvCity* pCity, PlayerTypes eOldOwner, int iPopulation)
{
	CvPopupInfo* pInfo;
	int iResearch;

	if (!isConquestKnowledge() || isBarbarian() || eOldOwner == NO_PLAYER)
	{
		return;
	}

	iResearch = getConquestResearch(pCity, iPopulation);

	if (isHuman() && countTechsToTake(eOldOwner) > 1)
	{
		// On every computer; the popup only shows for this player
		pInfo = new CvPopupInfo(BUTTONPOPUP_PYTHON, eOldOwner, iResearch);
		pInfo->setOnClickedPythonCallback("claudeConquestTech");
		pInfo->setText(gDLL->getText("TXT_KEY_POPUP_CONQUEST_TECH", pCity->getNameKey()));
		gDLL->getInterfaceIFace()->addPopup(pInfo, getID());
	}
	else
	{
		receiveConquestKnowledge(getBestTechToTake(eOldOwner), eOldOwner, iResearch);
	}
}

// The technology, or the research when there is none. Called on every computer
void CvPlayer::receiveConquestKnowledge(TechTypes eTech, PlayerTypes eOldOwner, int iResearch)
{
	CvWString szBuffer;

	if (!isAlive() || eOldOwner < 0 || eOldOwner >= MAX_PLAYERS)
	{
		return;
	}

	if (!canTakeTechFrom(eTech, eOldOwner))
	{
		// Known since the popup opened, or none was chosen
		eTech = getBestTechToTake(eOldOwner);
	}

	if (eTech != NO_TECH)
	{
		szBuffer = gDLL->getText("TXT_KEY_MISC_CONQUEST_TECH", GET_PLAYER(eOldOwner).getCivilizationShortDescriptionKey(), GC.getTechInfo(eTech).getTextKeyWide());
		gDLL->getInterfaceIFace()->addMessage(getID(), true, GC.getEVENT_MESSAGE_TIME(), szBuffer, NULL, MESSAGE_TYPE_MINOR_EVENT, GC.getTechInfo(eTech).getButton(), (ColorTypes)GC.getInfoTypeForString("COLOR_GREEN"));

		GET_TEAM(getTeam()).setHasTech(eTech, true, getID(), true, true);
		if (!GC.getGameINLINE().isMPOption(MPOPTION_SIMULTANEOUS_TURNS) && !GC.getGameINLINE().isOption(GAMEOPTION_NO_TECH_BROKERING))
		{
			GET_TEAM(getTeam()).setNoTradeTech(eTech, true);	// not traded on in the same turn, as after research
		}
	}
	else if (iResearch > 0)
	{
		szBuffer = gDLL->getText("TXT_KEY_MISC_CONQUEST_RESEARCH", GET_PLAYER(eOldOwner).getCivilizationShortDescriptionKey(), iResearch, GC.getCommerceInfo(COMMERCE_RESEARCH).getChar());
		gDLL->getInterfaceIFace()->addMessage(getID(), true, GC.getEVENT_MESSAGE_TIME(), szBuffer, NULL, MESSAGE_TYPE_MINOR_EVENT, NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_GREEN"));

		receiveResearch(iResearch);
	}
}

// The buttons of the popup, the technologies as they are now. None left: the research at once, without the popup
bool CvPlayer::launchConquestTechPopup(CvPopup* pPopup, const CvPopupInfo& kInfo) const
{
	PlayerTypes eOldOwner = (PlayerTypes)kInfo.getData1();
	CvWString szButton;
	int iCount = 0;
	int iI;

	for (iI = 0; iI < GC.getNumTechInfos(); iI++)
	{
		if (canTakeTechFrom((TechTypes)iI, eOldOwner))
		{
			if (iCount == 0)
			{
				gDLL->getInterfaceIFace()->popupSetBodyString(pPopup, kInfo.getText());
			}

			szButton.Format(L"%s (%d%c)", GC.getTechInfo((TechTypes)iI).getDescription(), GET_TEAM(getTeam()).getResearchLeft((TechTypes)iI), GC.getCommerceInfo(COMMERCE_RESEARCH).getChar());
			gDLL->getInterfaceIFace()->popupAddGenericButton(pPopup, szButton, GC.getTechInfo((TechTypes)iI).getButton(), iI, WIDGET_HELP_TECH_ENTRY, iI, 1, true, POPUP_LAYOUT_STRETCH, DLL_FONT_LEFT_JUSTIFY);
			iCount++;
		}
	}

	if (iCount == 0)
	{
		sendConquestTech(kInfo, NO_TECH);
		return false;
	}

	gDLL->getInterfaceIFace()->popupSetPopupType(pPopup, POPUPEVENT_TECHNOLOGY, ARTFILEMGR.getInterfaceArtInfo("INTERFACE_POPUPBUTTON_TECH")->getPath());
	gDLL->getInterfaceIFace()->popupLaunch(pPopup, false, POPUPSTATE_IMMEDIATE, ((iCount > 10) ? 400 : 0));

	return true;
}

void CvPlayer::sendConquestTech(const CvPopupInfo& kInfo, TechTypes eTech) const
{
	CvMessageControl::getInstance().sendModNetMessage(MOD_NET_MESSAGE_CONQUEST_TECH, getID(), kInfo.getData1(), eTech, kInfo.getData2());
}


// --- CvPlayerAI

// AI_targetCityValue: the turns of its own research the city would save the AI, up to 10
int CvPlayerAI::AI_conquestKnowledgeValue(const CvCity* pCity) const
{
	TechTypes eTech;
	int iResearch;

	if (!isConquestKnowledge() || pCity->isEverOwned(getID()))
	{
		return 0;
	}

	eTech = getBestTechToTake(pCity->getOwnerINLINE());
	iResearch = ((eTech != NO_TECH) ? GET_TEAM(getTeam()).getResearchLeft(eTech) : getConquestResearch(pCity, pCity->getPopulation()));

	return std::min(10, iResearch / std::max(1, calculateResearchRate()));
}


// --- CvGameTextMgr

// The city bar of a city the active player could still take the knowledge of
void CvGameTextMgr::setCityHelpConquestKnowledge(CvWStringBuffer& szString, CvCity* pCity)
{
	PlayerTypes eActivePlayer = GC.getGameINLINE().getActivePlayer();
	int iCount;

	if (eActivePlayer == NO_PLAYER || !GET_PLAYER(eActivePlayer).isConquestKnowledge())
	{
		return;
	}

	if (pCity->getTeam() == GET_PLAYER(eActivePlayer).getTeam() || pCity->isEverOwned(eActivePlayer))
	{
		return;
	}

	iCount = GET_PLAYER(eActivePlayer).countTechsToTake(pCity->getOwnerINLINE());
	szString.append(NEWLINE);

	if (iCount > 0)
	{
		szString.append(gDLL->getText("TXT_KEY_CITY_BAR_CONQUEST_TECH", iCount));
	}
	else if (pCity->plot()->isInvestigate(GET_PLAYER(eActivePlayer).getTeam()))
	{
		szString.append(gDLL->getText("TXT_KEY_CITY_BAR_CONQUEST_RESEARCH", GET_PLAYER(eActivePlayer).getConquestResearch(pCity, pCity->getPopulation()), GC.getCommerceInfo(COMMERCE_RESEARCH).getChar()));
	}
	else
	{
		szString.append(gDLL->getText("TXT_KEY_CITY_BAR_CONQUEST_RESEARCH_UNKNOWN"));
	}
}
