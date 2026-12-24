// CvProductionTransfer.cpp (added by Trait Workshop)
//
// ProductionTransfer of the processes: a city that runs the process sends a part of its production to another city of its owner,
// which adds it to its own production after its modifiers, as the food of the settlers. Nothing is stored: the receiver looks for
// the cities that send to it (CvCity::getReceivedProduction from getProductionDifference).
//
// The target is a city ID, m_iProductionTarget. It is chosen by the value for the AI, by the player in a popup (doMaintain of
// CvDLLWidgetData, the message MOD_NET_MESSAGE_PRODUCTION_TARGET), and for a player who has not chosen, or whose target cannot
// receive any more, by the value too. Called from CvCity::processProcess (the process starts), canMaintain and
// getProductionDifference, CvPlayer::doTurn, CvCityAI::AI_processValue, the help of the processes and the city billboard.

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvGameAI.h"
#include "CvPlot.h"
#include "CvCity.h"
#include "CvTeamAI.h"
#include "CvPlayerAI.h"
#include "CvGameCoreUtils.h"
#include "CvGameTextMgr.h"
#include "CvGameTextMgrUtils.h"
#include "CvInfos.h"
#include "CvPopupInfo.h"
#include "CvMessageControl.h"
#include "CvDLLInterfaceIFaceBase.h"

#include <algorithm>


// --- CvProcessInfo

// ProductionTransfer/iPercent: the part of the production that reaches the other city, before TechPercents. For a player use
// CvPlayer::getProductionTransferPercent
int CvProcessInfo::getProductionTransferPercent() const
{
	return m_iProductionTransferPercent;
}

// ProductionTransfer/TechPercents: the % once the team has the tech, in place of iPercent. 0: nothing for this tech
int CvProcessInfo::getProductionTransferTechPercent(int iTech) const
{
	return ((iTech >= 0 && iTech < (int)m_aiProductionTransferTechPercent.size()) ? m_aiProductionTransferTechPercent[iTech] : 0);
}

// If the process sends production at all (with a tech that is still missing, too)
bool CvProcessInfo::isProductionTransfer() const
{
	return (m_iProductionTransferPercent > 0 || !m_aiProductionTransferTechPercent.empty());
}

// ProductionTransfer/bTradeNetwork: only between cities in the same trade network
bool CvProcessInfo::isProductionTransferTradeNetwork() const
{
	return m_bProductionTransferTradeNetwork;
}


// --- CvCity

// If this city can send production to pCity with eProcess. A city that runs a process itself cannot use the production
bool CvCity::canSendProduction(ProcessTypes eProcess, const CvCity* pCity) const
{
	if (eProcess == NO_PROCESS || !GC.getProcessInfo(eProcess).isProductionTransfer())
	{
		return false;
	}

	if (pCity == NULL || pCity == this || pCity->getOwnerINLINE() != getOwnerINLINE() || pCity->isProductionProcess())
	{
		return false;
	}

	if (GC.getProcessInfo(eProcess).isProductionTransferTradeNetwork() && plotGroup(getOwnerINLINE()) != pCity->plotGroup(getOwnerINLINE()))
	{
		return false;
	}

	return true;
}

// For canMaintain: a process with ProductionTransfer needs a city that can receive. True for the other processes
bool CvCity::isProductionTargetAvailable(ProcessTypes eProcess) const
{
	CvCity* pLoopCity;
	int iLoop;

	if (!GC.getProcessInfo(eProcess).isProductionTransfer())
	{
		return true;
	}

	if (GET_PLAYER(getOwnerINLINE()).getProductionTransferPercent(eProcess) <= 0)
	{
		return false;		// only TechPercents, and none of the techs
	}

	for (pLoopCity = GET_PLAYER(getOwnerINLINE()).firstCity(&iLoop); pLoopCity != NULL; pLoopCity = GET_PLAYER(getOwnerINLINE()).nextCity(&iLoop))
	{
		if (canSendProduction(eProcess, pLoopCity))
		{
			return true;
		}
	}

	return false;
}

// The city that receives the production of this city now, NULL for none
CvCity* CvCity::getProductionTarget() const
{
	CvCity* pCity;

	if (m_iProductionTarget == -1 || !isProductionProcess())
	{
		return NULL;
	}

	pCity = GET_PLAYER(getOwnerINLINE()).getCity(m_iProductionTarget);

	return (canSendProduction(getProductionProcess(), pCity) ? pCity : NULL);
}

// The production that this city would send each turn with eProcess
int CvCity::getProductionSentBy(ProcessTypes eProcess) const
{
	if (isDisorder())
	{
		return 0;
	}

	return ((getYieldRate(YIELD_PRODUCTION) * GET_PLAYER(getOwnerINLINE()).getProductionTransferPercent(eProcess)) / 100);
}

// The production that the other cities send to this city each turn
int CvCity::getReceivedProduction() const
{
	CvCity* pLoopCity;
	int iProduction = 0;
	int iLoop;

	for (pLoopCity = GET_PLAYER(getOwnerINLINE()).firstCity(&iLoop); pLoopCity != NULL; pLoopCity = GET_PLAYER(getOwnerINLINE()).nextCity(&iLoop))
	{
		if (pLoopCity->getProductionTarget() == this)
		{
			iProduction += pLoopCity->getProductionSentBy(pLoopCity->getProductionProcess());
		}
	}

	return iProduction;
}

// How good a target this city is: 100 for a building, more for what the others want too or the war needs. For the AI, compared in
// AI_processValue with the 100 for each % of a process that makes gold or research, and for the order of the popup
int CvCity::getProductionTargetValue() const
{
	int iValue = 100;

	if (isDisorder())
	{
		return 1;
	}

	if (!isProduction())
	{
		return 25;
	}

	if (isProductionBuilding())
	{
		BuildingClassTypes eBuildingClass = (BuildingClassTypes)GC.getBuildingInfo(getProductionBuilding()).getBuildingClassType();

		if (isWorldWonderClass(eBuildingClass))
		{
			iValue += 200;
		}
		else if (isLimitedWonderClass(eBuildingClass))
		{
			iValue += 100;
		}
	}
	else if (isProductionProject())
	{
		iValue += 200;
	}
	else if (isProductionUnit())
	{
		if (GC.getUnitInfo(getProductionUnit()).isMilitaryProduction() && GET_TEAM(getTeam()).getAtWarCount(true) > 0)
		{
			iValue += 100;
		}
		else
		{
			iValue -= 25;
		}
	}

	// Nearly done without help
	if (getProductionNeeded() - getProduction() <= 2 * (getCurrentProductionDifference(false, false) - getReceivedProduction()))
	{
		iValue /= 4;
	}

	return std::max(1, iValue);
}

// The city with the best value that can receive with eProcess, NULL for none. Of equal cities the one with more left to produce
CvCity* CvCity::getBestProductionTarget(ProcessTypes eProcess) const
{
	CvCity* pLoopCity;
	CvCity* pBestCity = NULL;
	int iBestValue = 0;
	int iValue;
	int iLoop;

	for (pLoopCity = GET_PLAYER(getOwnerINLINE()).firstCity(&iLoop); pLoopCity != NULL; pLoopCity = GET_PLAYER(getOwnerINLINE()).nextCity(&iLoop))
	{
		if (canSendProduction(eProcess, pLoopCity))
		{
			iValue = pLoopCity->getProductionTargetValue() * 10000;
			if (pLoopCity->isProduction())
			{
				iValue += range(pLoopCity->getProductionNeeded() - pLoopCity->getProduction(), 0, 9999);
			}

			if (iValue > iBestValue)
			{
				iBestValue = iValue;
				pBestCity = pLoopCity;
			}
		}
	}

	return pBestCity;
}

// The choice of the player (MOD_NET_MESSAGE_PRODUCTION_TARGET), or of updateProductionTarget
void CvCity::setProductionTarget(int iCityID)
{
	if (iCityID == getID() || iCityID == m_iProductionTarget)
	{
		return;
	}

	CvCity* pOldCity = GET_PLAYER(getOwnerINLINE()).getCity(m_iProductionTarget);
	CvCity* pNewCity = GET_PLAYER(getOwnerINLINE()).getCity(iCityID);

	m_iProductionTarget = ((pNewCity != NULL) ? iCityID : -1);

	// The billboards with the turns left
	setInfoDirty(true);
	if (pOldCity != NULL)
	{
		pOldCity->setInfoDirty(true);
	}
	if (pNewCity != NULL)
	{
		pNewCity->setInfoDirty(true);
	}

	if (getOwnerINLINE() == GC.getGameINLINE().getActivePlayer())
	{
		gDLL->getInterfaceIFace()->setDirty(InfoPane_DIRTY_BIT, true);
		gDLL->getInterfaceIFace()->setDirty(CityScreen_DIRTY_BIT, true);
	}
}

// When a process begins (processProcess) and at the start of the turn (CvPlayer::updateProductionTargets): the AI looks for the best
// target again, a player keeps the target that was chosen as long as it can receive. bMessage: tell the player about a new target
void CvCity::updateProductionTarget(bool bMessage)
{
	ProcessTypes eProcess = getProductionProcess();
	CvCity* pOldCity;
	CvCity* pNewCity;

	if (eProcess == NO_PROCESS || !GC.getProcessInfo(eProcess).isProductionTransfer())
	{
		return;
	}

	pOldCity = GET_PLAYER(getOwnerINLINE()).getCity(m_iProductionTarget);

	if (isHuman() && !isProductionAutomated() && canSendProduction(eProcess, pOldCity))
	{
		return;
	}

	pNewCity = getBestProductionTarget(eProcess);
	if (pNewCity == NULL)
	{
		return;		// canMaintain is false now: doCheckProduction ends the process
	}

	setProductionTarget(pNewCity->getID());

	if (bMessage && isHuman() && !isProductionAutomated())
	{
		CvWString szBuffer = gDLL->getText("TXT_KEY_MISC_PRODUCTION_TARGET_CHANGED", getNameKey(), pNewCity->getNameKey());
		gDLL->getInterfaceIFace()->addMessage(getOwnerINLINE(), false, GC.getEVENT_MESSAGE_TIME(), szBuffer, NULL, MESSAGE_TYPE_MINOR_EVENT, GC.getProcessInfo(eProcess).getButton(), (ColorTypes)GC.getInfoTypeForString("COLOR_WHITE"), getX_INLINE(), getY_INLINE(), true, true);
	}
}

// For CvCityAI::AI_processValue: what eProcess is worth with the best target, on the scale of the processes that make commerce
int CvCity::getProductionTransferValue(ProcessTypes eProcess) const
{
	CvCity* pCity;

	if (!GC.getProcessInfo(eProcess).isProductionTransfer())
	{
		return 0;
	}

	pCity = getBestProductionTarget(eProcess);

	return ((pCity != NULL) ? (GET_PLAYER(getOwnerINLINE()).getProductionTransferPercent(eProcess) * pCity->getProductionTargetValue()) / 100 : 0);
}


// --- CvPlayer

// The % of its production that a city of this player sends with eProcess now: iPercent, or the highest one of the techs of
// TechPercents that the team has
int CvPlayer::getProductionTransferPercent(ProcessTypes eProcess) const
{
	const CvProcessInfo& kProcess = GC.getProcessInfo(eProcess);
	int iPercent = kProcess.getProductionTransferPercent();
	int iI;

	if (kProcess.isProductionTransfer())
	{
		for (iI = 0; iI < GC.getNumTechInfos(); iI++)
		{
			if (kProcess.getProductionTransferTechPercent(iI) > iPercent && GET_TEAM(getTeam()).isHasTech((TechTypes)iI))
			{
				iPercent = kProcess.getProductionTransferTechPercent(iI);
			}
		}
	}

	return iPercent;
}

// PrereqOrTraits of the process: anyone, or a player with one of the traits
bool CvPlayer::isProcessTraitAllowed(ProcessTypes eProcess) const
{
	const std::vector<int>& aiPrereqOrTraits = GC.getProcessInfo(eProcess).getPrereqOrTraitsVector();

	return ((getLeaderType() == NO_LEADER) ? aiPrereqOrTraits.empty() : hasPrereqOrTrait(aiPrereqOrTraits));
}

// At the start of the turn, before the cities produce
void CvPlayer::updateProductionTargets()
{
	CvCity* pLoopCity;
	int iLoop;

	for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
	{
		if (pLoopCity->isProductionProcess())
		{
			pLoopCity->updateProductionTarget(true);
		}
	}
}

struct ProductionTargetEntry
{
	int iValue;
	int iCityID;
};

static bool isBetterProductionTarget(const ProductionTargetEntry& kFirst, const ProductionTargetEntry& kSecond)
{
	return ((kFirst.iValue != kSecond.iValue) ? (kFirst.iValue > kSecond.iValue) : (kFirst.iCityID < kSecond.iCityID));
}

// After the player clicked eProcess in the city screen or in the popup for the production (CvDLLWidgetData::doMaintain, only on the
// computer of the player): which city receives. iCityID: the city that sends, -1 for the selected one. The IDs of the cities are in
// the module string of the popup, in the order of the buttons (CvDLLButtonPopup sends the choice). Without a choice the best city
// receives; no popup when there is only one
void CvPlayer::launchProductionTargetPopup(ProcessTypes eProcess, int iCityID)
{
	std::vector<ProductionTargetEntry> aEntries;
	CvCity* pCity;
	CvCity* pLoopCity;
	CvPopupInfo* pInfo;
	CvWString szButton;
	CvString szCityIDs;
	CvString szArt;
	int iReceived;
	int iLoop;
	int iI;

	if (eProcess == NO_PROCESS || !GC.getProcessInfo(eProcess).isProductionTransfer())
	{
		return;
	}

	pCity = ((iCityID == -1) ? gDLL->getInterfaceIFace()->getHeadSelectedCity() : getCity(iCityID));
	if (pCity == NULL || pCity->getOwnerINLINE() != getID())
	{
		return;
	}

	for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
	{
		if (pCity->canSendProduction(eProcess, pLoopCity))
		{
			ProductionTargetEntry kEntry;
			kEntry.iValue = pLoopCity->getProductionTargetValue();
			kEntry.iCityID = pLoopCity->getID();
			aEntries.push_back(kEntry);
		}
	}

	if ((int)aEntries.size() < 2)
	{
		return;
	}

	std::sort(aEntries.begin(), aEntries.end(), isBetterProductionTarget);

	pInfo = new CvPopupInfo(BUTTONPOPUP_PYTHON, pCity->getID());
	pInfo->setOnClickedPythonCallback("claudeProductionTarget");
	pInfo->setText(gDLL->getText("TXT_KEY_POPUP_PRODUCTION_TARGET", pCity->getNameKey(), pCity->getProductionSentBy(eProcess), GC.getYieldInfo(YIELD_PRODUCTION).getChar()));

	for (iI = 0; iI < (int)aEntries.size(); iI++)
	{
		pLoopCity = getCity(aEntries[iI].iCityID);

		szArt = "";
		if (pLoopCity->isProductionUnit())
		{
			szArt = getUnitButton(pLoopCity->getProductionUnit());
		}
		else if (pLoopCity->isProductionBuilding())
		{
			szArt = GC.getBuildingInfo(pLoopCity->getProductionBuilding()).getButton();
		}
		else if (pLoopCity->isProductionProject())
		{
			szArt = GC.getProjectInfo(pLoopCity->getProductionProject()).getButton();
		}

		if (pLoopCity->isProduction())
		{
			szButton = gDLL->getText("TXT_KEY_PRODUCTION_TARGET_BUTTON", pLoopCity->getNameKey(), pLoopCity->getProductionNameKey(), pLoopCity->getProductionTurnsLeft());
		}
		else
		{
			szButton = pLoopCity->getName();
		}

		iReceived = pLoopCity->getReceivedProduction();
		if (iReceived > 0)
		{
			szButton += gDLL->getText("TXT_KEY_PRODUCTION_TARGET_RECEIVES", iReceived, GC.getYieldInfo(YIELD_PRODUCTION).getChar());
		}
		if (pCity->getProductionTarget() == pLoopCity)
		{
			szButton += gDLL->getText("TXT_KEY_PRODUCTION_TARGET_NOW");
		}

		pInfo->addPythonButton(szButton, szArt);

		if (iI > 0)
		{
			szCityIDs += ",";
		}
		szCityIDs += CvString::format("%d", aEntries[iI].iCityID);
	}

	pInfo->addPythonButton(gDLL->getText("TXT_KEY_PRODUCTION_TARGET_NO_CHOICE"), "");
	pInfo->setPythonModule(szCityIDs);
	gDLL->getInterfaceIFace()->addPopup(pInfo, getID(), true);
}

// The button iButton of the popup: the message to every computer. The last button leaves the target as it is
void CvPlayer::sendProductionTarget(const CvPopupInfo& kInfo, int iButton) const
{
	const char* szNext = kInfo.getPythonModule().GetCString();
	int iI;

	for (iI = 0; iI < iButton && szNext != NULL; iI++)
	{
		szNext = strchr(szNext, ',');
		if (szNext != NULL)
		{
			szNext++;
		}
	}

	if (iButton >= 0 && szNext != NULL && *szNext != '\0')
	{
		CvMessageControl::getInstance().sendModNetMessage(MOD_NET_MESSAGE_PRODUCTION_TARGET, getID(), kInfo.getData1(), atoi(szNext), 0);
	}
}


// --- CvGameTextMgr

// setProcessHelp: what the process sends, and where the production of the selected city goes now
void CvGameTextMgr::setProcessHelpTransfer(CvWStringBuffer& szBuffer, ProcessTypes eProcess)
{
	const CvProcessInfo& kProcess = GC.getProcessInfo(eProcess);
	PlayerTypes eActivePlayer = GC.getGameINLINE().getActivePlayer();
	CvCity* pHeadSelectedCity;
	int iPercent;
	int iI;

	if (!kProcess.isProductionTransfer())
	{
		return;
	}

	iPercent = ((eActivePlayer != NO_PLAYER) ? GET_PLAYER(eActivePlayer).getProductionTransferPercent(eProcess) : kProcess.getProductionTransferPercent());
	if (iPercent > 0)
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_PROCESS_TRANSFERS", iPercent, GC.getYieldInfo(YIELD_PRODUCTION).getChar()));
	}

	// The techs that make it more
	for (iI = 0; iI < GC.getNumTechInfos(); iI++)
	{
		if (kProcess.getProductionTransferTechPercent(iI) > iPercent)
		{
			szBuffer.append(NEWLINE);
			szBuffer.append(gDLL->getText("TXT_KEY_PROCESS_TRANSFER_TECH", kProcess.getProductionTransferTechPercent(iI), GC.getTechInfo((TechTypes)iI).getTextKeyWide()));
		}
	}

	if (GC.getProcessInfo(eProcess).isProductionTransferTradeNetwork())
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_PROCESS_TRANSFER_TRADE_NETWORK"));
	}

	if (!GC.getGameINLINE().isFinalInitialized())
	{
		return;
	}

	pHeadSelectedCity = gDLL->getInterfaceIFace()->getHeadSelectedCity();
	if (pHeadSelectedCity != NULL && pHeadSelectedCity->getProductionProcess() == eProcess && pHeadSelectedCity->getProductionTarget() != NULL)
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_PROCESS_TRANSFER_TARGET", pHeadSelectedCity->getProductionTarget()->getNameKey(), pHeadSelectedCity->getProductionSentBy(eProcess), GC.getYieldInfo(YIELD_PRODUCTION).getChar()));
	}
}

// The trait help, after the name of a unique process: " (sends production to another city: 50% with Steel, 100% with Railroad)"
CvWString CvGameTextMgr::getProcessTransferText(ProcessTypes eProcess)
{
	const CvProcessInfo& kProcess = GC.getProcessInfo(eProcess);
	TechTypes eTechPrereq = (TechTypes)kProcess.getTechPrereq();
	CvWString szPercents;
	int iI;

	if (!kProcess.isProductionTransfer())
	{
		return szPercents;
	}

	if (kProcess.getProductionTransferPercent() > 0)
	{
		if (eTechPrereq != NO_TECH)
		{
			szPercents = gDLL->getText("TXT_KEY_TRAIT_PROCESS_TRANSFER_TECH", kProcess.getProductionTransferPercent(), GC.getTechInfo(eTechPrereq).getTextKeyWide());
		}
		else
		{
			szPercents = gDLL->getText("TXT_KEY_TRAIT_PROCESS_TRANSFER_PERCENT", kProcess.getProductionTransferPercent());
		}
	}

	for (iI = 0; iI < GC.getNumTechInfos(); iI++)
	{
		if (kProcess.getProductionTransferTechPercent(iI) > 0)
		{
			if (!szPercents.empty())
			{
				szPercents += L", ";
			}
			szPercents += gDLL->getText("TXT_KEY_TRAIT_PROCESS_TRANSFER_TECH", kProcess.getProductionTransferTechPercent(iI), GC.getTechInfo((TechTypes)iI).getTextKeyWide());
		}
	}

	return gDLL->getText("TXT_KEY_TRAIT_PROCESS_TRANSFERS", GC.getYieldInfo(YIELD_PRODUCTION).getChar(), szPercents.GetCString());
}

// setTechHelp: the processes that send more with eTech. In a game only those that the active player can have
void CvGameTextMgr::parseProductionTransferTechHelp(CvWStringBuffer& szBuffer, TechTypes eTech, bool bPlayerContext)
{
	int iPercent;
	int iI;

	for (iI = 0; iI < GC.getNumProcessInfos(); iI++)
	{
		iPercent = GC.getProcessInfo((ProcessTypes)iI).getProductionTransferTechPercent(eTech);
		if (iPercent > 0 && isProcessInTechHelp((ProcessTypes)iI, bPlayerContext))
		{
			szBuffer.append(NEWLINE);
			szBuffer.append(gDLL->getText("TXT_KEY_TECH_PROCESS_TRANSFER", GC.getProcessInfo((ProcessTypes)iI).getTextKeyWide(), iPercent, GC.getYieldInfo(YIELD_PRODUCTION).getChar()));
		}
	}
}

// If the help of a tech shows the process: not in a game when it is for the traits of others (PrereqOrTraits)
bool CvGameTextMgr::isProcessInTechHelp(ProcessTypes eProcess, bool bPlayerContext) const
{
	PlayerTypes eActivePlayer = GC.getGameINLINE().getActivePlayer();

	return (!bPlayerContext || eActivePlayer == NO_PLAYER || GET_PLAYER(eActivePlayer).isProcessTraitAllowed(eProcess));
}

// setProductionHelp: a line for each city that sends production to kCity. Returns the sum
int CvGameTextMgr::setReceivedProductionHelp(CvWStringBuffer& szBuffer, const CvCity& kCity)
{
	CvCity* pLoopCity;
	int iTotal = 0;
	int iProduction;
	int iLoop;

	for (pLoopCity = GET_PLAYER(kCity.getOwnerINLINE()).firstCity(&iLoop); pLoopCity != NULL; pLoopCity = GET_PLAYER(kCity.getOwnerINLINE()).nextCity(&iLoop))
	{
		if (pLoopCity->getProductionTarget() == &kCity)
		{
			iProduction = pLoopCity->getProductionSentBy(pLoopCity->getProductionProcess());
			if (iProduction != 0)
			{
				szBuffer.append(gDLL->getText("TXT_KEY_MISC_HELP_PROD_RECEIVED", iProduction, GC.getYieldInfo(YIELD_PRODUCTION).getChar(), pLoopCity->getNameKey()));
				szBuffer.append(NEWLINE);
				iTotal += iProduction;
			}
		}
	}

	return iTotal;
}

// buildCityBillboardProductionString: the name of the process with the city that receives
void CvGameTextMgr::setProductionTargetName(CvWStringBuffer& szBuffer, const CvCity* pCity)
{
	if (pCity->getProductionTarget() != NULL)
	{
		szBuffer.assign(gDLL->getText("TXT_KEY_PRODUCTION_TARGET_NAME", pCity->getProductionNameKey(), pCity->getProductionTarget()->getNameKey()));
	}
}
