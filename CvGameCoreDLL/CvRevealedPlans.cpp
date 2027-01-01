// CvRevealedPlans.cpp (added by Trait Workshop)
//
// Reveal/bWonderProduction and Reveal/bWarPlans of the traits: the world wonders the other civilizations build and their
// war plans, in the help of their leaders (CvGameTextMgr::getRevealedPlansString), and the messages when a city starts a
// world wonder (CvCity::doRevealedWonderAnnouncement) and when an AI team plans a war (CvTeamAI::AI_announceWarPlan).
// The passive espionage missions with bSeeWonderProduction, bSeeWarPlans and bSeeHiddenAttitude show the same as Reveal of the
// traits, but only for the civilizations the player has enough espionage points against.

#include "CvGameCoreDLL.h"
#include "CvGameTextMgr.h"
#include "CvGameCoreUtils.h"
#include "CvDLLUtilityIFaceBase.h"
#include "CvDLLInterfaceIFaceBase.h"
#include "CvDLLSymbolIFaceBase.h"
#include "CvInfos.h"
#include "CvXMLLoadUtility.h"
#include "CvCity.h"
#include "CvPlayerAI.h"
#include "CvTeamAI.h"
#include "CvGameAI.h"
#include "CvSelectionGroup.h"
#include "CvMap.h"
#include "CvArea.h"
#include "CvPlot.h"
#include "CvPopupInfo.h"
#include "FProfiler.h"
#include "CyArgsList.h"
#include "CvDLLPythonIFaceBase.h"
#include "CvGameTextMgrUtils.h"
#include "CvGlobals.h"
#include "CvUnit.h"
#include "CvRandom.h"
#include "CvArtFileMgr.h"
#include "CyCity.h"
#include "FVariableSystem.h"
#include "CvDLLEngineIFaceBase.h"
#include "CvDLLEntityIFaceBase.h"
#include "CvEventReporter.h"

// added by Trait Workshop: kViewer has a passive espionage mission with this flag and the points for it against eTarget.
// canDoEspionageMission checks the contact, TechPrereq, PrereqOrTraits and DisableTraits too
static bool hasPassiveMission(const CvPlayer& kViewer, PlayerTypes eTarget, bool (CvEspionageMissionInfo::*pfFlag)() const)
{
	int iI;

	for (iI = 0; iI < GC.getNumEspionageMissionInfos(); iI++)
	{
		const CvEspionageMissionInfo& kMission = GC.getEspionageMissionInfo((EspionageMissionTypes)iI);
		if (kMission.isPassive() && (kMission.*pfFlag)() && kViewer.canDoEspionageMission((EspionageMissionTypes)iI, eTarget, NULL, -1, NULL))
		{
			return true;
		}
	}

	return false;
}

bool CvPlayer::canSeeWonderProduction(PlayerTypes eTarget) const
{
	return isRevealWonderProduction() || hasPassiveMission(*this, eTarget, &CvEspionageMissionInfo::isSeeWonderProduction);
}

bool CvPlayer::canSeeWarPlans(PlayerTypes eTarget) const
{
	return isRevealWarPlans() || hasPassiveMission(*this, eTarget, &CvEspionageMissionInfo::isSeeWarPlans) || GET_PLAYER(eTarget).hasPresenceOf(getID(), &CvPresence::bRevealWarPlans);
}

// The hidden parts of the attitude of eTarget toward any player
bool CvPlayer::canSeeHiddenAttitude(PlayerTypes eTarget) const
{
	return isRevealHiddenAttitude() || hasPassiveMission(*this, eTarget, &CvEspionageMissionInfo::isSeeHiddenAttitude) || GET_PLAYER(eTarget).hasPresenceOf(getID(), &CvPresence::bRevealHiddenAttitude);
}

// added by Trait Workshop: the world wonders ePlayer is building (bRevealWonderProduction) and the war plan of ePlayer
// (bRevealWarPlans), when the traits or the espionage of eViewer reveal them. Each line starts with a newline.
// Display only: AI_startWarVal skips the closeness (it refreshes caches) and AI_targetCityValue is not randomized
void CvGameTextMgr::getRevealedPlansString(CvWStringBuffer& szBuffer, PlayerTypes ePlayer, PlayerTypes eViewer)
{
	CvCity* pLoopCity;
	TeamTypes eViewerTeam;
	TeamTypes eTargetTeam;
	BuildingTypes eBuilding;
	int iLoop;

	if (NO_PLAYER == ePlayer || NO_PLAYER == eViewer || ePlayer == eViewer)
	{
		return;
	}

	// the screens before the game (no leaders yet) must not call hasTrait
	if (!GC.getGameINLINE().isFinalInitialized() || GET_PLAYER(eViewer).getLeaderType() == NO_LEADER)
	{
		return;
	}

	CvPlayerAI& kPlayer = GET_PLAYER(ePlayer);
	if (!kPlayer.isAlive())
	{
		return;
	}

	eViewerTeam = GET_PLAYER(eViewer).getTeam();
	if (!GET_TEAM(eViewerTeam).isHasMet(kPlayer.getTeam()))
	{
		return;
	}

	// "Building Pyramids: Kyoto" for each city whose current production is a world wonder
	if (GET_PLAYER(eViewer).canSeeWonderProduction(ePlayer))
	{
		for (pLoopCity = kPlayer.firstCity(&iLoop); pLoopCity != NULL; pLoopCity = kPlayer.nextCity(&iLoop))
		{
			eBuilding = pLoopCity->getProductionBuilding();
			if (eBuilding != NO_BUILDING && isWorldWonderClass((BuildingClassTypes)GC.getBuildingInfo(eBuilding).getBuildingClassType()))
			{
				szBuffer.append(NEWLINE);
				szBuffer.append(getRevealedWonderText(pLoopCity, eBuilding, eViewerTeam));
			}
		}
	}

	// "War plan Aztec: Tenochtitlan". Humans have no AI war plans
	if (GET_PLAYER(eViewer).canSeeWarPlans(ePlayer) && !kPlayer.isHuman())
	{
		eTargetTeam = getRevealedWarPlanTeam(ePlayer);
		if (eTargetTeam != NO_TEAM)
		{
			szBuffer.append(NEWLINE);
			szBuffer.append(getRevealedWarPlanText(eTargetTeam, getRevealedWarPlanCity(ePlayer, eTargetTeam), eViewerTeam));
		}
	}
}

// added by Trait Workshop: the name of the city, or "???" when eViewerTeam has not revealed its plot
CvWString CvGameTextMgr::getRevealedCityName(CvCity* pCity, TeamTypes eViewerTeam)
{
	if (pCity != NULL && pCity->isRevealed(eViewerTeam, false))
	{
		return pCity->getName();
	}
	return gDLL->getText("TXT_KEY_REVEALED_UNKNOWN");
}

// added by Trait Workshop: "Building Pyramids: Kyoto" (bRevealWonderProduction). Also used by the announcement (CvCity::doRevealedWonderAnnouncement)
CvWString CvGameTextMgr::getRevealedWonderText(CvCity* pCity, BuildingTypes eBuilding, TeamTypes eViewerTeam)
{
	return gDLL->getText("TXT_KEY_REVEALED_WONDER_PRODUCTION", GC.getBuildingInfo(eBuilding).getDescription(), getRevealedCityName(pCity, eViewerTeam).GetCString());
}

// added by Trait Workshop: among the teams the team of ePlayer has any war plan against, the one with the highest AI_startWarVal
// (without the closeness, which refreshes the caches of the cities). NO_TEAM when there is no war plan
TeamTypes CvGameTextMgr::getRevealedWarPlanTeam(PlayerTypes ePlayer)
{
	CvTeamAI& kTeam = GET_TEAM(GET_PLAYER(ePlayer).getTeam());
	TeamTypes eBestTeam = NO_TEAM;
	int iBestValue = 0;
	int iValue;
	int iI;

	for (iI = 0; iI < MAX_CIV_TEAMS; iI++)
	{
		if (iI != kTeam.getID() && GET_TEAM((TeamTypes)iI).isAlive() && kTeam.AI_getWarPlan((TeamTypes)iI) != NO_WARPLAN)
		{
			iValue = kTeam.AI_startWarVal((TeamTypes)iI, true);
			if (eBestTeam == NO_TEAM || iValue > iBestValue)
			{
				iBestValue = iValue;
				eBestTeam = (TeamTypes)iI;
			}
		}
	}

	return eBestTeam;
}

// added by Trait Workshop: the city of eTargetTeam with the highest AI_targetCityValue (not randomized) for ePlayer, or NULL
CvCity* CvGameTextMgr::getRevealedWarPlanCity(PlayerTypes ePlayer, TeamTypes eTargetTeam)
{
	CvPlayerAI& kPlayer = GET_PLAYER(ePlayer);
	CvCity* pLoopCity;
	CvCity* pBestCity = NULL;
	int iBestValue = 0;
	int iValue;
	int iLoop;
	int iI;

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).isAlive() && GET_PLAYER((PlayerTypes)iI).getTeam() == eTargetTeam)
		{
			for (pLoopCity = GET_PLAYER((PlayerTypes)iI).firstCity(&iLoop); pLoopCity != NULL; pLoopCity = GET_PLAYER((PlayerTypes)iI).nextCity(&iLoop))
			{
				iValue = kPlayer.AI_targetCityValue(pLoopCity, false);
				if (pBestCity == NULL || iValue > iBestValue)
				{
					iBestValue = iValue;
					pBestCity = pLoopCity;
				}
			}
		}
	}

	return pBestCity;
}

// added by Trait Workshop: "War plan Aztec: Tenochtitlan" (bRevealWarPlans). The civilization of the target city, or of the team
// leader when there is no city; "???" for a team eViewerTeam has not met or a city it has not revealed.
// Also used by the announcement (CvTeamAI::AI_announceWarPlan)
CvWString CvGameTextMgr::getRevealedWarPlanText(TeamTypes eTargetTeam, CvCity* pTargetCity, TeamTypes eViewerTeam)
{
	PlayerTypes eTargetPlayer;
	CvWString szCiv;

	eTargetPlayer = (pTargetCity != NULL) ? pTargetCity->getOwnerINLINE() : GET_TEAM(eTargetTeam).getLeaderID();
	if (eTargetPlayer != NO_PLAYER && (eTargetTeam == eViewerTeam || GET_TEAM(eViewerTeam).isHasMet(eTargetTeam)))
	{
		szCiv = GET_PLAYER(eTargetPlayer).getCivilizationShortDescription();
	}
	else
	{
		szCiv = gDLL->getText("TXT_KEY_REVEALED_UNKNOWN");
	}

	return gDLL->getText("TXT_KEY_REVEALED_WAR_PLAN", szCiv.GetCString(), getRevealedCityName(pTargetCity, eViewerTeam).GetCString());
}

// bRevealWonderProduction of the traits (added by Trait Workshop): when the world wonder at the head of the production has
// changed since the last turn, tells the human players whose traits or espionage reveal it: "Mongolia: Building Pyramids: Kyoto".
// Checked at the end of the turn of the city, not when the order queue changes: the AI clears its queue and pushes
// the orders again, and every order becomes the head for a moment
void CvCity::doRevealedWonderAnnouncement()
{
	BuildingTypes eBuilding;
	CvWString szBuffer;
	TeamTypes eLoopTeam;
	int iI;

	eBuilding = getProductionBuilding();
	if (eBuilding != NO_BUILDING && !isWorldWonderClass((BuildingClassTypes)GC.getBuildingInfo(eBuilding).getBuildingClassType()))
	{
		eBuilding = NO_BUILDING;
	}

	if (eBuilding == m_eRevealedWonderProduction)
	{
		return;
	}
	m_eRevealedWonderProduction = eBuilding;

	if (eBuilding == NO_BUILDING)
	{
		return;
	}

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		CvPlayer& kLoopPlayer = GET_PLAYER((PlayerTypes)iI);
		eLoopTeam = kLoopPlayer.getTeam();
		if (kLoopPlayer.isAlive() && kLoopPlayer.isHuman() && eLoopTeam != getTeam() && GET_TEAM(eLoopTeam).isHasMet(getTeam()) && kLoopPlayer.canSeeWonderProduction(getOwnerINLINE()))
		{
			szBuffer = gDLL->getText("TXT_KEY_REVEALED_ANNOUNCE", GET_PLAYER(getOwnerINLINE()).getCivilizationShortDescription(), GAMETEXT.getRevealedWonderText(this, eBuilding, eLoopTeam).GetCString());
			if (isRevealed(eLoopTeam, false))
			{
				gDLL->getInterfaceIFace()->addMessage(((PlayerTypes)iI), false, GC.getEVENT_MESSAGE_TIME(), szBuffer, NULL, MESSAGE_TYPE_INFO, GC.getBuildingInfo(eBuilding).getButton(), (ColorTypes)GC.getInfoTypeForString("COLOR_BUILDING_TEXT"), getX_INLINE(), getY_INLINE(), true, true);
			}
			else
			{
				gDLL->getInterfaceIFace()->addMessage(((PlayerTypes)iI), false, GC.getEVENT_MESSAGE_TIME(), szBuffer, NULL, MESSAGE_TYPE_INFO, GC.getBuildingInfo(eBuilding).getButton(), (ColorTypes)GC.getInfoTypeForString("COLOR_BUILDING_TEXT"));
			}
		}
	}
}

// bRevealWarPlans of the traits (added by Trait Workshop): tells the human players whose traits or espionage reveal it that this AI team
// has a new war plan against eTarget: "Mongolia: War plan Aztec: Tenochtitlan" (same text as the tooltip,
// CvGameTextMgr::getRevealedWarPlanText). The city is chosen for the team leader
void CvTeamAI::AI_announceWarPlan(TeamTypes eTarget)
{
	PlayerTypes eLeader;
	CvCity* pCity;
	CvWString szBuffer;
	TeamTypes eLoopTeam;
	int iI;

	if (!GC.getGameINLINE().isFinalInitialized() || isHuman() || isBarbarian() || eTarget >= MAX_CIV_TEAMS)
	{
		return;
	}

	eLeader = getLeaderID();
	if (eLeader == NO_PLAYER)
	{
		return;
	}

	pCity = NULL;
	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		CvPlayer& kLoopPlayer = GET_PLAYER((PlayerTypes)iI);
		eLoopTeam = kLoopPlayer.getTeam();
		if (kLoopPlayer.isAlive() && kLoopPlayer.isHuman() && eLoopTeam != getID() && GET_TEAM(eLoopTeam).isHasMet(getID()) && kLoopPlayer.canSeeWarPlans(eLeader))
		{
			if (pCity == NULL)
			{
				pCity = GAMETEXT.getRevealedWarPlanCity(eLeader, eTarget);
			}

			szBuffer = gDLL->getText("TXT_KEY_REVEALED_ANNOUNCE", GET_PLAYER(eLeader).getCivilizationShortDescription(), GAMETEXT.getRevealedWarPlanText(eTarget, pCity, eLoopTeam).GetCString());
			if (pCity != NULL && pCity->isRevealed(eLoopTeam, false))
			{
				gDLL->getInterfaceIFace()->addMessage(((PlayerTypes)iI), false, GC.getEVENT_MESSAGE_TIME(), szBuffer, NULL, MESSAGE_TYPE_INFO, NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_WARNING_TEXT"), pCity->getX_INLINE(), pCity->getY_INLINE(), true, true);
			}
			else
			{
				gDLL->getInterfaceIFace()->addMessage(((PlayerTypes)iI), false, GC.getEVENT_MESSAGE_TIME(), szBuffer, NULL, MESSAGE_TYPE_INFO, NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_WARNING_TEXT"));
			}
		}
	}
}
