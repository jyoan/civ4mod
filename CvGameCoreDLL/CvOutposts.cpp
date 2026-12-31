// CvOutposts.cpp (added by Trait Workshop)
//
// Outpost of the improvements: an improvement built away from the cities that claims its plot (the outback of Australia).
// iCityDistance: it is built outside the city radius of the builder, at most this far (plotDistance) from one of its cities
// (CvPlot::isOutpostSite in canBuild). On which plots, the XML tags of BtS say: only BonusTypeStructs means only on bonuses.
// The plot remembers the player that built it (m_eOutpostPlayer). That plot counts as within its culture range
// (isImprovementCultureRange), so the player owns it without a city near, and a road connects its bonus as any other one.
// iForeignCityDistance and iLostGold: a city of another team (not of the barbarians) founded or moved within this distance
// removes the outpost, as does another team whose culture takes the plot. The builder gets iLostGold, scaled by the game speed.
// A pillage removes it as any improvement, without gold.
// The whole upgrade line of an outpost needs the Outpost node: an improvement without it ends the claim.

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvGameAI.h"
#include "CvTeamAI.h"
#include "CvPlayerAI.h"
#include "CvMap.h"
#include "CvPlot.h"
#include "CvCity.h"
#include "CvUnitAI.h"
#include "CvSelectionGroup.h"
#include "CvGameCoreUtils.h"
#include "CvInfos.h"
#include "CvGameTextMgr.h"
#include "CvDLLInterfaceIFaceBase.h"


// iLostGold for the game speed. Before a game the value of the XML
static int getOutpostGold(ImprovementTypes eImprovement)
{
	int iGold = GC.getImprovementInfo(eImprovement).getOutpostLostGold();

	if (GC.getGameINLINE().isFinalInitialized())
	{
		iGold *= GC.getGameSpeedInfo(GC.getGameINLINE().getGameSpeedType()).getTrainPercent();
		iGold /= 100;
	}

	return iGold;
}

// No terrain, feature, hill or water makes the improvement valid: only the bonuses of its BonusTypeStructs
static bool isOnlyOnBonuses(ImprovementTypes eImprovement)
{
	const CvImprovementInfo& kImprovement = GC.getImprovementInfo(eImprovement);
	int iI;

	if (kImprovement.isHillsMakesValid() || kImprovement.isFreshWaterMakesValid() || kImprovement.isRiverSideMakesValid())
	{
		return false;
	}

	for (iI = 0; iI < GC.getNumTerrainInfos(); iI++)
	{
		if (kImprovement.getTerrainMakesValid(iI))
		{
			return false;
		}
	}

	for (iI = 0; iI < GC.getNumFeatureInfos(); iI++)
	{
		if (kImprovement.getFeatureMakesValid(iI))
		{
			return false;
		}
	}

	return true;
}


// --- CvPlot

PlayerTypes CvPlot::getOutpostPlayer() const
{
	return m_eOutpostPlayer;
}

// canBuild: whether ePlayer may build the outpost here. True for the other improvements
bool CvPlot::isOutpostSite(ImprovementTypes eImprovement, PlayerTypes ePlayer) const
{
	const CvImprovementInfo& kImprovement = GC.getImprovementInfo(eImprovement);
	CvCity* pLoopCity;
	bool bNearOwnCity = false;
	int iLoop;
	int iI;

	if (!kImprovement.isOutpost() || ePlayer == NO_PLAYER)
	{
		return true;
	}

	if (isPlayerCityRadius(ePlayer))
	{
		return false;
	}

	for (pLoopCity = GET_PLAYER(ePlayer).firstCity(&iLoop); pLoopCity != NULL; pLoopCity = GET_PLAYER(ePlayer).nextCity(&iLoop))
	{
		if (GC.getMapINLINE().getUnitsPlotDistance(ePlayer, pLoopCity->getX_INLINE(), pLoopCity->getY_INLINE(), getX_INLINE(), getY_INLINE()) <= kImprovement.getOutpostCityDistance())
		{
			bNearOwnCity = true;
			break;
		}
	}

	if (!bNearOwnCity)
	{
		return false;
	}

	// Not where a city that is already there would have removed it
	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		const CvPlayer& kPlayer = GET_PLAYER((PlayerTypes)iI);

		if (!kPlayer.isAlive() || kPlayer.getTeam() == GET_PLAYER(ePlayer).getTeam())
		{
			continue;
		}

		for (pLoopCity = kPlayer.firstCity(&iLoop); pLoopCity != NULL; pLoopCity = kPlayer.nextCity(&iLoop))
		{
			if (plotDistance(getX_INLINE(), getY_INLINE(), pLoopCity->getX_INLINE(), pLoopCity->getY_INLINE()) <= kImprovement.getOutpostForeignCityDistance())
			{
				return false;
			}
		}
	}

	return true;
}

// CvUnit::build: the unit of ePlayer finished eBuild
void CvPlot::claimOutpost(BuildTypes eBuild, PlayerTypes ePlayer)
{
	ImprovementTypes eImprovement = (ImprovementTypes)GC.getBuildInfo(eBuild).getImprovement();

	if (eImprovement == NO_IMPROVEMENT || eImprovement != getImprovementType() || !GC.getImprovementInfo(eImprovement).isOutpost())
	{
		return;
	}

	bool bUnowned = !isOwned();

	m_eOutpostPlayer = ePlayer;
	changeCulture(ePlayer, std::max(1, GC.getImprovementInfo(eImprovement).getCulture()), false);
	updateCulture(true, true);

	// setImprovementType reports OnImprovementChanged of the traits only for a plot with an owner: report it now
	if (bUnowned && getOwnerINLINE() == ePlayer)
	{
		GET_PLAYER(ePlayer).doImprovementChangedPythonHook(this, NO_IMPROVEMENT, eImprovement);
	}
}

// doImprovementChanged: an outpost put here another way belongs to the owner of the plot, another improvement ends the claim
void CvPlot::updateOutpost()
{
	ImprovementTypes eImprovement = getImprovementType();

	if (eImprovement == NO_IMPROVEMENT || !GC.getImprovementInfo(eImprovement).isOutpost())
	{
		if (m_eOutpostPlayer != NO_PLAYER)
		{
			m_eOutpostPlayer = NO_PLAYER;
			updateCulture(true, true);
		}
	}
	else if (m_eOutpostPlayer == NO_PLAYER && isOwned())
	{
		m_eOutpostPlayer = getOwnerINLINE();
	}
}

// doTurn: the outposts of a dead player go, and the builder takes back a plot that nobody owns
void CvPlot::doOutpost()
{
	if (m_eOutpostPlayer == NO_PLAYER)
	{
		return;
	}

	if (!GET_PLAYER(m_eOutpostPlayer).isAlive())
	{
		m_eOutpostPlayer = NO_PLAYER;
		setImprovementType(NO_IMPROVEMENT);
		updateCulture(true, true);
		return;
	}

	if (!isOwned() && getImprovementType() != NO_IMPROVEMENT)
	{
		changeCulture(m_eOutpostPlayer, std::max(1, GC.getImprovementInfo(getImprovementType()).getCulture()), false);
		updateCulture(true, true);
	}
}

// setOwner: the culture of another team took the plot. No gold when the barbarians took it
void CvPlot::checkOutpost()
{
	if (m_eOutpostPlayer == NO_PLAYER || !isOwned() || !GET_PLAYER(m_eOutpostPlayer).isAlive())
	{
		return;
	}

	if (getTeam() != GET_PLAYER(m_eOutpostPlayer).getTeam())
	{
		if (GET_PLAYER(getOwnerINLINE()).isBarbarian())
		{
			loseOutpost(false, "TXT_KEY_MISC_OUTPOST_LOST_BARBARIAN");
		}
		else
		{
			loseOutpost(true, "TXT_KEY_MISC_OUTPOST_LOST_CULTURE");
		}
	}
}

void CvPlot::loseOutpost(bool bGold, const char* szTextKey)
{
	PlayerTypes eHolder = m_eOutpostPlayer;
	ImprovementTypes eImprovement = getImprovementType();
	CvWString szBuffer;
	int iGold;

	if (eHolder == NO_PLAYER || eImprovement == NO_IMPROVEMENT)
	{
		return;
	}

	iGold = (bGold ? getOutpostGold(eImprovement) : 0);

	// Cleared first: the changes below set the owner of the plot again
	m_eOutpostPlayer = NO_PLAYER;

	GET_PLAYER(eHolder).changeGold(iGold);

	szBuffer = gDLL->getText(szTextKey, GC.getImprovementInfo(eImprovement).getTextKeyWide(), iGold);
	gDLL->getInterfaceIFace()->addMessage(eHolder, false, GC.getEVENT_MESSAGE_TIME(), szBuffer, "AS2D_PILLAGED", MESSAGE_TYPE_MINOR_EVENT, GC.getImprovementInfo(eImprovement).getButton(), (ColorTypes)GC.getInfoTypeForString("COLOR_WARNING_TEXT"), getX_INLINE(), getY_INLINE(), true, true);

	setImprovementType(NO_IMPROVEMENT);
	updateCulture(true, true);
}


// --- CvPlayer

// This player puts a city on iX, iY (CvPlayer::found, CvCity::relocate): the outposts of other teams near it are lost
void CvPlayer::removeOutpostsNear(int iX, int iY)
{
	CvPlot* pLoopPlot;
	PlayerTypes eHolder;
	ImprovementTypes eImprovement;
	int iI;

	if (isBarbarian())
	{
		return;
	}

	for (iI = 0; iI < GC.getMapINLINE().numPlotsINLINE(); iI++)
	{
		pLoopPlot = GC.getMapINLINE().plotByIndexINLINE(iI);
		eHolder = pLoopPlot->getOutpostPlayer();
		eImprovement = pLoopPlot->getImprovementType();

		if (eHolder != NO_PLAYER && eImprovement != NO_IMPROVEMENT && GET_PLAYER(eHolder).getTeam() != getTeam()
			&& plotDistance(iX, iY, pLoopPlot->getX_INLINE(), pLoopPlot->getY_INLINE()) <= GC.getImprovementInfo(eImprovement).getOutpostForeignCityDistance())
		{
			pLoopPlot->loseOutpost(true, "TXT_KEY_MISC_OUTPOST_LOST_CITY");
		}
	}
}


// --- CvUnitAI

// AI_workerMove: an outpost on a bonus away from the cities. AI_connectBonus builds the road to it afterwards
bool CvUnitAI::AI_outpost()
{
	PROFILE_FUNC();

	CvPlayerAI& kPlayer = GET_PLAYER(getOwnerINLINE());
	std::vector<BuildTypes> aeBuilds;
	CvPlot* pLoopPlot;
	CvPlot* pBestPlot = NULL;
	BuildTypes eBestBuild = NO_BUILD;
	BonusTypes eBonus;
	ImprovementTypes eImprovement;
	int iBestValue = 0;
	int iValue;
	int iPathTurns;
	int iI;
	uint uiI;

	for (iI = 0; iI < GC.getNumBuildInfos(); iI++)
	{
		eImprovement = (ImprovementTypes)GC.getBuildInfo((BuildTypes)iI).getImprovement();

		if (eImprovement != NO_IMPROVEMENT && GC.getImprovementInfo(eImprovement).isOutpost() && getUnitInfo().getBuilds(iI) && kPlayer.canBuildByTraits((BuildTypes)iI))
		{
			aeBuilds.push_back((BuildTypes)iI);
		}
	}

	if (aeBuilds.empty())
	{
		return false;
	}

	for (iI = 0; iI < GC.getMapINLINE().numPlotsINLINE(); iI++)
	{
		pLoopPlot = GC.getMapINLINE().plotByIndexINLINE(iI);
		eBonus = pLoopPlot->getNonObsoleteBonusType(getTeam());

		if (eBonus == NO_BONUS || !AI_plotValid(pLoopPlot) || !pLoopPlot->isRevealed(getTeam(), false))
		{
			continue;
		}

		eImprovement = pLoopPlot->getImprovementType();
		if (eImprovement != NO_IMPROVEMENT && GC.getImprovementInfo(eImprovement).isOutpost())
		{
			continue;
		}

		for (uiI = 0; uiI < aeBuilds.size(); uiI++)
		{
			if (!canBuild(pLoopPlot, aeBuilds[uiI]))
			{
				continue;
			}

			if (pLoopPlot->isVisibleEnemyUnit(this) || kPlayer.AI_plotTargetMissionAIs(pLoopPlot, MISSIONAI_BUILD, getGroup()) > 0)
			{
				continue;
			}

			if (!getGroup()->canDefend() && kPlayer.AI_getPlotDanger(pLoopPlot, 2) > 0)
			{
				continue;
			}

			if (!generatePath(pLoopPlot, MOVE_SAFE_TERRITORY, true, &iPathTurns))
			{
				continue;
			}

			iValue = ((1 + std::max(0, kPlayer.AI_bonusVal(eBonus))) * 1000) / (iPathTurns + 1);

			if (iValue > iBestValue)
			{
				iBestValue = iValue;
				pBestPlot = pLoopPlot;
				eBestBuild = aeBuilds[uiI];
			}
		}
	}

	if (pBestPlot == NULL)
	{
		return false;
	}

	if (!atPlot(pBestPlot))
	{
		getGroup()->pushMission(MISSION_MOVE_TO, pBestPlot->getX_INLINE(), pBestPlot->getY_INLINE(), MOVE_SAFE_TERRITORY, false, false, MISSIONAI_BUILD, pBestPlot);
	}
	getGroup()->pushMission(MISSION_BUILD, eBestBuild, -1, 0, (getGroup()->getLengthMissionQueue() > 0), false, MISSIONAI_BUILD, pBestPlot);

	return true;
}


// --- CvGameTextMgr

// setImprovementHelp: the lines of Outpost and bUpgradeUnworked
void CvGameTextMgr::setOutpostHelp(CvWStringBuffer &szBuffer, ImprovementTypes eImprovement)
{
	const CvImprovementInfo& kImprovement = GC.getImprovementInfo(eImprovement);

	if (kImprovement.isOutpost())
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_IMPROVEMENT_OUTPOST_SITE", kImprovement.getOutpostCityDistance()));
		if (isOnlyOnBonuses(eImprovement))
		{
			szBuffer.append(NEWLINE);
			szBuffer.append(gDLL->getText("TXT_KEY_IMPROVEMENT_OUTPOST_BONUS_ONLY"));
		}
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_IMPROVEMENT_OUTPOST_CLAIM"));
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_IMPROVEMENT_OUTPOST_LOST", kImprovement.getOutpostForeignCityDistance(), getOutpostGold(eImprovement)));
	}

	if (kImprovement.isUpgradeUnworked())
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_IMPROVEMENT_UPGRADE_UNWORKED"));
	}
}
