// CvInterfaceTags.cpp (added by Trait Workshop)
//
// The parts of the interface added by Trait Workshop, moved out of the files of BtS: the clicks and the help of the
// widgets (CvDLLWidgetData), the popups (CvDLLButtonPopup), the messages between the computers (CvNetModNetMessage) and
// the plots picked for a build (bFromAdjacentPlot of the builds, CvGame).

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvCity.h"
#include "CvDLLButtonPopup.h"
#include "CvDLLEngineIFaceBase.h"
#include "CvDLLInterfaceIFaceBase.h"
#include "CvDLLPythonIFaceBase.h"
#include "CvDLLUtilityIFaceBase.h"
#include "CvDLLWidgetData.h"
#include "CvGameAI.h"
#include "CvGameCoreUtils.h"
#include "CvGameTextMgr.h"
#include "CvInfos.h"
#include "CvMap.h"
#include "CvMessageControl.h"
#include "CvMessageData.h"
#include "CvPlayerAI.h"
#include "CvPlot.h"
#include "CvPopupInfo.h"
#include "CvPopupReturn.h"
#include "CvSelectionGroup.h"
#include "CvTeamAI.h"
#include "CvUnit.h"
#include "CyArgsList.h"

void CvDLLWidgetData::doPediaTraitJump(CvWidgetDataStruct &widgetDataStruct)
{
	CyArgsList argsList;
	argsList.add(widgetDataStruct.m_iData1);
	gDLL->getPythonIFace()->callFunction(PYScreensModule, "pediaJumpToTrait", argsList.makeFunctionArgs());
}

void CvDLLWidgetData::doPediaSpellJump(CvWidgetDataStruct &widgetDataStruct)
{
	CyArgsList argsList;
	argsList.add(widgetDataStruct.m_iData1);
	gDLL->getPythonIFace()->callFunction(PYScreensModule, "pediaJumpToSpell", argsList.makeFunctionArgs());
}

// Clicking the icon of a settled great person on the city screen (bUnsettleGreatPeople of the traits, added by this
// mod): asks for confirmation, then CvDLLButtonPopup sends MOD_NET_MESSAGE_UNSETTLE_GREAT_PERSON
void CvDLLWidgetData::doUnsettleGreatPerson(CvWidgetDataStruct &widgetDataStruct)
{
	CvCity* pHeadSelectedCity = gDLL->getInterfaceIFace()->getHeadSelectedCity();
	SpecialistTypes eSpecialist = (SpecialistTypes)widgetDataStruct.m_iData1;

	if (pHeadSelectedCity == NULL || NO_SPECIALIST == eSpecialist)
	{
		return;
	}

	if (pHeadSelectedCity->getOwnerINLINE() != GC.getGameINLINE().getActivePlayer() || !pHeadSelectedCity->canUnsettleGreatPerson(eSpecialist))
	{
		return;
	}

	UnitTypes eUnit = GET_PLAYER(pHeadSelectedCity->getOwnerINLINE()).getGreatPersonUnit(eSpecialist);

	CvPopupInfo* pInfo = new CvPopupInfo(BUTTONPOPUP_PYTHON, pHeadSelectedCity->getID(), eSpecialist);
	pInfo->setText(gDLL->getText("TXT_KEY_POPUP_UNSETTLE_GREAT_PERSON", GC.getUnitInfo(eUnit).getTextKeyWide(), pHeadSelectedCity->getNameKey()));
	pInfo->setOnClickedPythonCallback("claudeUnsettleGreatPerson");
	pInfo->addPythonButton(gDLL->getText("TXT_KEY_POPUP_YES"), "");
	pInfo->addPythonButton(gDLL->getText("TXT_KEY_POPUP_NO"), "");
	gDLL->getInterfaceIFace()->addPopup(pInfo, GC.getGameINLINE().getActivePlayer(), true);
}

// Clicking the great people bar of the city screen (GreatPeopleHurry of the traits, added by Trait Workshop): asks for
// confirmation, then CvDLLButtonPopup sends MOD_NET_MESSAGE_HURRY_GREAT_PEOPLE. Nothing happens when the purchase is not
// possible (the help says why)
void CvDLLWidgetData::doHurryGreatPeople()
{
	CvCity* pHeadSelectedCity = gDLL->getInterfaceIFace()->getHeadSelectedCity();

	if (pHeadSelectedCity == NULL || pHeadSelectedCity->getOwnerINLINE() != GC.getGameINLINE().getActivePlayer())
	{
		return;
	}

	if (!pHeadSelectedCity->canHurryGreatPeople())
	{
		return;
	}

	UnitTypes eUnit = GET_PLAYER(pHeadSelectedCity->getOwnerINLINE()).getGreatPeopleHurryUnit();
	CvWString szUnit = (eUnit != NO_UNIT) ? CvWString(GC.getUnitInfo(eUnit).getDescription()) : gDLL->getText("TXT_KEY_GREAT_PEOPLE_HURRY_BY_SHARES");

	CvPopupInfo* pInfo = new CvPopupInfo(BUTTONPOPUP_PYTHON, pHeadSelectedCity->getID());
	pInfo->setText(gDLL->getText("TXT_KEY_POPUP_HURRY_GREAT_PEOPLE", pHeadSelectedCity->getNameKey(), pHeadSelectedCity->getGreatPeopleHurryPoints(), pHeadSelectedCity->getGreatPeopleHurryCost(), szUnit.GetCString()));
	pInfo->setOnClickedPythonCallback("claudeHurryGreatPeople");
	pInfo->addPythonButton(gDLL->getText("TXT_KEY_POPUP_YES"), "");
	pInfo->addPythonButton(gDLL->getText("TXT_KEY_POPUP_NO"), "");
	gDLL->getInterfaceIFace()->addPopup(pInfo, GC.getGameINLINE().getActivePlayer(), true);
}

// m_iData1: TraitTypes
void CvDLLWidgetData::parseTraitHelp(CvWidgetDataStruct &widgetDataStruct, CvWStringBuffer &szBuffer)
{
	if (widgetDataStruct.m_iData1 > -1 && widgetDataStruct.m_iData1 < GC.getNumTraitInfos())
	{
		GAMETEXT.parseTraits(szBuffer, (TraitTypes)widgetDataStruct.m_iData1, NO_CIVILIZATION, false);
	}
}

// m_iData1: SpellTypes; m_iData2: 0 for no help (as the promotions, for the list of the Civilopedia page)
void CvDLLWidgetData::parseSpellHelp(CvWidgetDataStruct &widgetDataStruct, CvWStringBuffer &szBuffer)
{
	if (widgetDataStruct.m_iData2 != 0 && widgetDataStruct.m_iData1 > -1 && widgetDataStruct.m_iData1 < GC.getNumSpellInfos())
	{
		GAMETEXT.setSpellHelp(szBuffer, (SpellTypes)widgetDataStruct.m_iData1);
	}
}

// Limits on the number of the improvement (added by Trait Workshop): why the build cannot start here
void CvDLLWidgetData::parseImprovementLimit(ImprovementTypes eImprovement, const CvPlot* pMissionPlot, PlayerTypes ePlayer, CvWStringBuffer &szBuffer)
{
	if (eImprovement != NO_IMPROVEMENT)
	{
		CvWString szLimit;
		switch (pMissionPlot->getImprovementLimit(eImprovement, ePlayer))
		{
		case IMPROVEMENT_LIMIT_RANGE:
			szLimit = gDLL->getText("TXT_KEY_IMPROVEMENT_UNIQUE_RANGE", GC.getImprovementInfo(eImprovement).getUniqueRange());
			break;
		case IMPROVEMENT_LIMIT_CITY:
			szLimit = gDLL->getText("TXT_KEY_IMPROVEMENT_MAX_PER_CITY", GC.getImprovementInfo(eImprovement).getMaxPerCity());
			break;
		case IMPROVEMENT_LIMIT_PLAYER:
			szLimit = gDLL->getText("TXT_KEY_IMPROVEMENT_MAX_PER_PLAYER", GC.getImprovementInfo(eImprovement).getMaxPerPlayer());
			break;
		default:
			break;
		}

		// Outpost of the improvements: where it may stand
		if (szLimit.empty())
		{
			switch (pMissionPlot->getOutpostSiteLimit(eImprovement, ePlayer))
			{
			case OUTPOST_SITE_CITY_RADIUS:
				szLimit = gDLL->getText("TXT_KEY_IMPROVEMENT_OUTPOST_OUTSIDE_RADIUS");
				break;
			case OUTPOST_SITE_TOO_FAR:
				szLimit = gDLL->getText("TXT_KEY_IMPROVEMENT_OUTPOST_MAX_DISTANCE", GC.getImprovementInfo(eImprovement).getOutpostMaxCityDistance());
				break;
			case OUTPOST_SITE_FOREIGN_CITY:
				szLimit = gDLL->getText("TXT_KEY_IMPROVEMENT_OUTPOST_FOREIGN_CITY", GC.getImprovementInfo(eImprovement).getOutpostForeignCityExclusionRange());
				break;
			default:
				break;
			}
		}

		if (!szLimit.empty())
		{
			szBuffer.append(NEWLINE);
			szBuffer.append(CvWString::format(SETCOLR L"%s" ENDCOLR, TEXT_COLOR("COLOR_WARNING_TEXT"), szLimit.GetCString()));
		}
	}
}

// BuildingEffects/Airlift/Help of the traits (added by Trait Workshop): another help line for the airlift
CvWString CvDLLWidgetData::getAirliftHelpText(const CvUnit* pHeadSelectedUnit, int iAction)
{
	CvWString szAirliftHelp;
	if (pHeadSelectedUnit != NULL && GC.getActionInfo(iAction).getInterfaceModeType() == INTERFACEMODE_AIRLIFT)
	{
		CvCity* pAirliftCity = pHeadSelectedUnit->plot()->getPlotCity();
		TraitTypes eAirliftTrait = (pAirliftCity != NULL) ? pAirliftCity->getAirliftTrait() : NO_TRAIT;
		if (eAirliftTrait != NO_TRAIT && GC.getTraitInfo(eAirliftTrait).getAirliftHelp()[0] != '\0')
		{
			szAirliftHelp = gDLL->getText(GC.getTraitInfo(eAirliftTrait).getAirliftHelp());
		}
	}

	return szAirliftHelp;
}

// The price in gold of a city of an AI (added by Trait Workshop): as in CvPlayerAI::AI_considerOffer, the receiver puts the
// value on the city (AI_cityTradeVal, with Deals/iCityValueModifier) and the AI on the gold of the receiver
// (AI_goldTradeValuePercent, with Deals/iGoldValueModifier). At war, the value of ending the war is added to the deal
void CvDLLWidgetData::parseTradeCityPrice(PlayerTypes eWhoFrom, PlayerTypes eWhoTo, int iCityId, CvWStringBuffer &szBuffer)
{
	if (!GET_PLAYER(eWhoFrom).isHuman() && GET_PLAYER(eWhoFrom).getTeam() != GET_PLAYER(eWhoTo).getTeam())
	{
		CvCity* pTradeCity = GET_PLAYER(eWhoFrom).getCity(iCityId);
		if (pTradeCity != NULL)
		{
			int iCityValue = GET_PLAYER(eWhoTo).AI_cityTradeVal(pTradeCity);
			int iGoldPercent = GET_PLAYER(eWhoFrom).AI_goldTradeValuePercent(eWhoTo);
			int iPrice = (iCityValue * 100 + iGoldPercent - 1) / iGoldPercent;
			szBuffer.append(NEWLINE);
			szBuffer.append(gDLL->getText("TXT_KEY_TRADE_CITY_PRICE", iPrice, iCityValue));
		}
	}
}

// The city plot radius, and the culture level that widens it (added by Trait Workshop)
void CvDLLWidgetData::parseCityRadius(const CvCity* pHeadSelectedCity, CvWStringBuffer &szBuffer)
{
	int iRadius = pHeadSelectedCity->getPlotRadius();
	int iNextCultureLevel;

	for (iNextCultureLevel = pHeadSelectedCity->getCultureLevel() + 1; iNextCultureLevel < GC.getNumCultureLevelInfos(); iNextCultureLevel++)
	{
		if (pHeadSelectedCity->calculatePlotRadius((CultureLevelTypes)iNextCultureLevel) > iRadius)
		{
			break;
		}
	}

	szBuffer.append(NEWLINE);
	if (iNextCultureLevel < GC.getNumCultureLevelInfos())
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_CITY_RADIUS_CULTURE", iRadius, GC.getCultureLevelInfo((CultureLevelTypes)iNextCultureLevel).getTextKeyWide(), pHeadSelectedCity->calculatePlotRadius((CultureLevelTypes)iNextCultureLevel)));
	}
	else
	{
		szBuffer.append(gDLL->getText("TXT_KEY_MISC_CITY_RADIUS", iRadius));
	}
}

// GreatPeopleHurry of the traits (added by Trait Workshop): the price, or the reason the purchase is not possible
void CvDLLWidgetData::parseGreatPeopleHurry(CvCity* pHeadSelectedCity, CvWStringBuffer &szBuffer)
{
	if (pHeadSelectedCity->getOwnerINLINE() == GC.getGameINLINE().getActivePlayer())
	{
		const char* szDenial = pHeadSelectedCity->getGreatPeopleHurryDenial();
		if (szDenial == NULL)
		{
			UnitTypes eUnit = GET_PLAYER(pHeadSelectedCity->getOwnerINLINE()).getGreatPeopleHurryUnit();
			CvWString szUnit = (eUnit != NO_UNIT) ? CvWString(GC.getUnitInfo(eUnit).getDescription()) : gDLL->getText("TXT_KEY_GREAT_PEOPLE_HURRY_BY_SHARES");
			szBuffer.append(NEWLINE);
			szBuffer.append(gDLL->getText("TXT_KEY_GREAT_PEOPLE_HURRY_CLICK", pHeadSelectedCity->getGreatPeopleHurryCost(), pHeadSelectedCity->getGreatPeopleHurryPoints(), szUnit.GetCString()));
		}
		else if (szDenial[0] != '\0')
		{
			szBuffer.append(NEWLINE);
			szBuffer.append(gDLL->getText(szDenial, pHeadSelectedCity->getGreatPeopleHurryCost()));
		}
	}
}

// The confirmation of bUnsettleGreatPeople of the traits (added by Trait Workshop): data1 city ID, data2 specialist
bool CvDLLButtonPopup::onTraitWorkshopPopup(PopupReturn* pPopupReturn, CvPopupInfo& info)
{
	if (info.getOnClickedPythonCallback() == "claudeUnsettleGreatPerson")
	{
		if (pPopupReturn->getButtonClicked() == 0)
		{
			CvMessageControl::getInstance().sendModNetMessage(MOD_NET_MESSAGE_UNSETTLE_GREAT_PERSON, GC.getGameINLINE().getActivePlayer(), info.getData1(), info.getData2(), 0);
		}
		return true;
	}

	// The confirmation of GreatPeopleHurry of the traits (added by Trait Workshop): data1 city ID
	if (info.getOnClickedPythonCallback() == "claudeHurryGreatPeople")
	{
		if (pPopupReturn->getButtonClicked() == 0)
		{
			CvMessageControl::getInstance().sendModNetMessage(MOD_NET_MESSAGE_HURRY_GREAT_PEOPLE, GC.getGameINLINE().getActivePlayer(), info.getData1(), 0, 0);
		}
		return true;
	}

	// The popup of ProductionTransfer of the processes (added by Trait Workshop): data1 city ID (CvProductionTransfer.cpp)
	if (info.getOnClickedPythonCallback() == "claudeProductionTarget")
	{
		GET_PLAYER(GC.getGameINLINE().getActivePlayer()).sendProductionTarget(info, pPopupReturn->getButtonClicked());
		return true;
	}

	// The popup of LendLease of the traits (added by Trait Workshop): the flags keep which players the buttons are, in their
	// order (the last button cancels). The selected units are joined into one group first, as for a move, and the
	// group of the head unit goes (CvPlayer::lendLease)
	if (info.getOnClickedPythonCallback() == "claudeLendLease")
	{
		int iButton = 0;
		for (int iPlayer = 0; iPlayer < MAX_CIV_PLAYERS; iPlayer++)
		{
			if (info.getFlags() & (1 << iPlayer))
			{
				if (iButton == pPopupReturn->getButtonClicked())
				{
					CvUnit* pHeadSelectedUnit = gDLL->getInterfaceIFace()->getHeadSelectedUnit();
					if (pHeadSelectedUnit != NULL && pHeadSelectedUnit->getOwnerINLINE() == GC.getGameINLINE().getActivePlayer())
					{
						if (!(gDLL->getInterfaceIFace()->mirrorsSelectionGroup()))
						{
							GC.getGameINLINE().selectionListGameNetMessage(GAMEMESSAGE_JOIN_GROUP);
						}
						CvMessageControl::getInstance().sendModNetMessage(MOD_NET_MESSAGE_LEND_LEASE, GC.getGameINLINE().getActivePlayer(), iPlayer, pHeadSelectedUnit->getID(), 0);
					}
					break;
				}
				iButton++;
			}
		}
		return true;
	}

	// The popup of Conquest/Knowledge of the traits (added by Trait Workshop): the buttons are the techs
	if (info.getOnClickedPythonCallback() == "claudeConquestTech")
	{
		GET_PLAYER(GC.getGameINLINE().getActivePlayer()).sendConquestTech(info, (TechTypes)pPopupReturn->getButtonClicked());
		return true;
	}

	// The popup of Commander of the traits (added by Trait Workshop): the buttons are the tactics, the last one is "later"
	if (info.getOnClickedPythonCallback() == "claudeSpreadTactic")
	{
		GET_PLAYER(GC.getGameINLINE().getActivePlayer()).sendSpreadTactic(pPopupReturn->getButtonClicked());
		return true;
	}

	// The popup of bChooseGoody (added by Trait Workshop): the choice goes to every computer, Python is not called
	if (info.getOnClickedPythonCallback() == "claudeChooseGoody")
	{
		int iButton = 0;
		for (int iGoody = 0; iGoody < GC.getNumGoodyInfos() && iGoody < 31; iGoody++)
		{
			if (info.getFlags() & (1 << iGoody))
			{
				if (iButton == pPopupReturn->getButtonClicked())
				{
					CvMessageControl::getInstance().sendModNetMessage(MOD_NET_MESSAGE_CHOOSE_GOODY, GC.getGameINLINE().getActivePlayer(), info.getData1(), info.getData2(), iGoody);
					break;
				}
				iButton++;
			}
		}
		return true;
	}

	return false;
}

// JustWar of the traits (added by Trait Workshop): whether the war of the vote would be just
CvWString CvDLLButtonPopup::getVoteBody(const VoteTriggeredData* pVoteTriggered) const
{
	VoteTypes eVote = pVoteTriggered->kVoteOption.eVote;

	CvWString szBody = pVoteTriggered->kVoteOption.szText;
	if ((GC.getVoteInfo(eVote).isForceWar() || GC.getVoteInfo(eVote).isCrusade()) && pVoteTriggered->kVoteOption.ePlayer != NO_PLAYER)
	{
		CvWStringBuffer szJustWar;
		GAMETEXT.setJustWarHelp(szJustWar, GET_PLAYER(pVoteTriggered->kVoteOption.ePlayer).getTeam());
		if (!szJustWar.isEmpty())
		{
			szBody += szJustWar.getCString();
		}
	}
	// Laws (added by Trait Workshop, CvLaws.cpp): what the law does
	if (GC.getVoteInfo(eVote).isLaw())
	{
		CvWStringBuffer szLaw;
		GAMETEXT.setLawHelp(szLaw, eVote);
		szBody += szLaw.getCString();
	}

	return szBody;
}

// bNoForcedCivics (added by Trait Workshop): why the missions that force civics are missing, when the player has one
void CvDLLButtonPopup::appendNoForcedCivics(CvWString& szBuffer, const CvPlot* pPlot, const CvUnit* pUnit) const
{
	PlayerTypes eTargetPlayer = pPlot->getOwnerINLINE();
	if (eTargetPlayer != NO_PLAYER && GET_PLAYER(eTargetPlayer).getTeam() != pUnit->getTeam() && GET_PLAYER(eTargetPlayer).isNoForcedCivics())
	{
		bool bHasMission = false;
		int iMission;
		for (iMission = 0; iMission < GC.getNumEspionageMissionInfos(); iMission++)
		{
			CvEspionageMissionInfo& kMission = GC.getEspionageMissionInfo((EspionageMissionTypes)iMission);
			if (!kMission.isPassive() && kMission.getSwitchCivicCostFactor() > 0 && kMission.getCost() != -1 && GET_PLAYER(pUnit->getOwnerINLINE()).isEspionageMissionAllowed((EspionageMissionTypes)iMission))
			{
				bHasMission = true;
				break;
			}
		}

		CivicTypes eNoForcedCivic = NO_CIVIC;
		int iEntry;
		for (iEntry = 0; iEntry < GET_PLAYER(eTargetPlayer).getNumCivicEntries(); iEntry++)
		{
			CivicTypes eLoopCivic = GET_PLAYER(eTargetPlayer).getCivicByEntry(iEntry);
			if (eLoopCivic != NO_CIVIC && GC.getCivicInfo(eLoopCivic).isNoForcedCivics())
			{
				eNoForcedCivic = eLoopCivic;
				break;
			}
		}

		if (bHasMission && eNoForcedCivic != NO_CIVIC)
		{
			szBuffer += NEWLINE;
			szBuffer += gDLL->getText("TXT_KEY_ESPIONAGE_NO_FORCED_CIVICS", GET_PLAYER(eTargetPlayer).getNameKey(), GC.getCivicInfo(eNoForcedCivic).getTextKeyWide());
		}
	}
}

// bChooseGoody (added by Trait Workshop): player, plot index, unit ID, goody
bool CvNetModNetMessage::executeTraitWorkshop() const
{
	if (m_iData1 == MOD_NET_MESSAGE_CHOOSE_GOODY)
	{
		if (m_iData2 >= 0 && m_iData2 < MAX_PLAYERS)
		{
			GET_PLAYER((PlayerTypes)m_iData2).receiveChosenGoody(m_iData3, m_iData4, (GoodyTypes)m_iData5);
		}
		return true;
	}

	// bUnsettleGreatPeople of the traits (added by Trait Workshop): player, city ID, specialist
	if (m_iData1 == MOD_NET_MESSAGE_UNSETTLE_GREAT_PERSON)
	{
		if (m_iData2 >= 0 && m_iData2 < MAX_PLAYERS)
		{
			CvCity* pCity = GET_PLAYER((PlayerTypes)m_iData2).getCity(m_iData3);
			if (pCity != NULL)
			{
				pCity->unsettleGreatPerson((SpecialistTypes)m_iData4);
			}
		}
		return true;
	}

	// GreatPeopleHurry of the traits (added by Trait Workshop): player, city ID
	if (m_iData1 == MOD_NET_MESSAGE_HURRY_GREAT_PEOPLE)
	{
		if (m_iData2 >= 0 && m_iData2 < MAX_PLAYERS)
		{
			CvCity* pCity = GET_PLAYER((PlayerTypes)m_iData2).getCity(m_iData3);
			if (pCity != NULL)
			{
				pCity->hurryGreatPeople();
			}
		}
		return true;
	}

	// bIgnoreEvents of the traits (added by Trait Workshop): player, ID of the triggered data
	if (m_iData1 == MOD_NET_MESSAGE_IGNORE_EVENT)
	{
		if (m_iData2 >= 0 && m_iData2 < MAX_PLAYERS)
		{
			GET_PLAYER((PlayerTypes)m_iData2).ignoreEvent(m_iData3);
		}
		return true;
	}

	// LendLease of the traits (added by Trait Workshop): player, receiver, head unit ID
	if (m_iData1 == MOD_NET_MESSAGE_LEND_LEASE)
	{
		if (m_iData2 >= 0 && m_iData2 < MAX_CIV_PLAYERS)
		{
			GET_PLAYER((PlayerTypes)m_iData2).lendLease((PlayerTypes)m_iData3, m_iData4);
		}
		return true;
	}

	// ProductionTransfer of the processes (added by Trait Workshop): player, city ID, ID of the city that receives
	if (m_iData1 == MOD_NET_MESSAGE_PRODUCTION_TARGET)
	{
		if (m_iData2 >= 0 && m_iData2 < MAX_PLAYERS)
		{
			CvCity* pCity = GET_PLAYER((PlayerTypes)m_iData2).getCity(m_iData3);
			if (pCity != NULL)
			{
				pCity->setProductionTarget(m_iData4);
			}
		}
		return true;
	}

	// Conquest/Knowledge of the traits (added by Trait Workshop): player, old owner of the city, tech, research without a tech
	if (m_iData1 == MOD_NET_MESSAGE_CONQUEST_TECH)
	{
		if (m_iData2 >= 0 && m_iData2 < MAX_PLAYERS)
		{
			GET_PLAYER((PlayerTypes)m_iData2).receiveConquestKnowledge((TechTypes)m_iData4, (PlayerTypes)m_iData3, m_iData5);
		}
		return true;
	}

	// Commander of the traits (added by Trait Workshop): player, trait of the tactic
	if (m_iData1 == MOD_NET_MESSAGE_SPREAD_TACTIC)
	{
		if (m_iData2 >= 0 && m_iData2 < MAX_PLAYERS && m_iData3 >= 0 && m_iData3 < GC.getNumTraitInfos())
		{
			GET_PLAYER((PlayerTypes)m_iData2).spreadCommanderTactic((TraitTypes)m_iData3);
		}
		return true;
	}

	return false;
}

// bFromAdjacentPlot of the builds (added by Trait Workshop): the build waiting for the player to pick its plot. Interface only, not
// synchronized: the picked plot is sent as the iData2 of MISSION_BUILD
BuildTypes CvGame::s_ePickBuild = NO_BUILD;

// bFromAdjacentPlot of the builds (added by Trait Workshop): pPlot can be picked for the waiting build of the selected group
bool CvGame::isBuildPickPlot(const CvPlot* pPlot) const
{
	CvSelectionGroup* pSelectionList = gDLL->getInterfaceIFace()->getSelectionList();

	if (s_ePickBuild == NO_BUILD || pSelectionList == NULL || pSelectionList->getNumUnits() == 0)
	{
		return false;
	}

	return pSelectionList->canStartMission(MISSION_BUILD, s_ePickBuild, GC.getMapINLINE().plotNumINLINE(pPlot->getX_INLINE(), pPlot->getY_INLINE()), pSelectionList->plot());
}

// The plot picked in INTERFACEMODE_PYTHON_PICK_PLOT (CvEventReporter::plotPicked): the build waiting for it starts there.
// False when no build waits (the pick is for Python)
bool CvGame::handleBuildPlotPicked(CvPlot* pPlot)
{
	BuildTypes eBuild = s_ePickBuild;

	if (eBuild == NO_BUILD)
	{
		return false;
	}

	if (pPlot != NULL && isBuildPickPlot(pPlot))
	{
		selectionListGameNetMessage(GAMEMESSAGE_PUSH_MISSION, MISSION_BUILD, eBuild, GC.getMapINLINE().plotNumINLINE(pPlot->getX_INLINE(), pPlot->getY_INLINE()), 0, false, gDLL->shiftKey());
		s_ePickBuild = NO_BUILD;
		gDLL->getInterfaceIFace()->setInterfaceMode(INTERFACEMODE_SELECTION);
	}

	return true;
}

// bFromAdjacentPlot of the builds (added by Trait Workshop): the plots that can be picked. The build is forgotten when the player
// leaves the mode
void CvGame::addBuildPickColoredPlots() const
{
	CvPlot* pLoopPlot;
	int iDX;
	int iDY;

	if (s_ePickBuild != NO_BUILD)
	{
		if (gDLL->getInterfaceIFace()->getInterfaceMode() != INTERFACEMODE_PYTHON_PICK_PLOT || gDLL->getInterfaceIFace()->getHeadSelectedUnit() == NULL)
		{
			s_ePickBuild = NO_BUILD;
		}
		else
		{
			CvPlot* pGroupPlot = gDLL->getInterfaceIFace()->getHeadSelectedUnit()->plot();
			for (iDX = -1; iDX <= 1; iDX++)
			{
				for (iDY = -1; iDY <= 1; iDY++)
				{
					pLoopPlot = plotXY(pGroupPlot->getX_INLINE(), pGroupPlot->getY_INLINE(), iDX, iDY);
					if (pLoopPlot != NULL && isBuildPickPlot(pLoopPlot))
					{
						gDLL->getEngineIFace()->addColoredPlot(pLoopPlot->getX_INLINE(), pLoopPlot->getY_INLINE(), NiColorA(0.1f, 1.0f, 0.2f, 0.6f), PLOT_STYLE_BOX_FILL, PLOT_LANDSCAPE_LAYER_BASE);
					}
				}
			}
		}
	}
}
