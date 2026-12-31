// CvTimeZones.cpp (added by Trait Workshop)
//
// TimeZones of the traits: the map has iNumZones time zones from west to east, each as wide as the others. For each zone with a city of
// the player the capital gets the YieldModifiers and CommerceModifiers (in CvCity::getCityEffectYieldModifier). The number of these zones is kept
// (CvPlayer::getNumCityTimeZones, not saved) and counted again when the player gains, loses or moves a city (updateTimeZones).
//
// With TimeZones/iMinLandPlots a zone with little land is a sea zone: it also counts once a ship of the player has been in it
// (visitTimeZone, m_iSeaZonesVisited). isTimeZoneHeld is the test for a zone that counts.
//
// PyOnTimeZones of the traits (and OnTimeZones of their Actions) runs when the player has cities in more zones than ever before
// (doTimeZones, m_iTimeZoneRecord). The zones without land for a city count for it once the player has a city in all the others, so
// the whole number can be reached on any map.
//
// A player with the tag sees the zones as stripes while a settler is selected (CvGame::addTimeZoneColoredPlots), and the number of
// the zone in the help of the plots (CvGameTextMgr::setPlotHelpTimeZone).

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvGameAI.h"
#include "CvTeamAI.h"
#include "CvPlayerAI.h"
#include "CvMap.h"
#include "CvPlot.h"
#include "CvGameTextMgr.h"
#include "CvGameCoreUtils.h"
#include "CvInfos.h"
#include "CvDLLEngineIFaceBase.h"
#include "CvDLLInterfaceIFaceBase.h"


// --- CvPlayer

// How many time zones the map has for the player, the most of its traits. 0 without the tag
int CvPlayer::getNumTimeZones() const
{
	int iZones = 0;
	int iI;

	if (getLeaderType() == NO_LEADER)
	{
		return 0;
	}

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		iZones = std::max(iZones, GC.getTraitInfo(aeTraits[iI]).getNumTimeZones());
	}

	return iZones;
}

// The zone of the plots with this x, from 0 in the west. -1 without the tag
int CvPlayer::getTimeZone(int iX) const
{
	int iNumZones = getNumTimeZones();

	return ((iNumZones > 0) ? ((iX * iNumZones) / GC.getMapINLINE().getGridWidthINLINE()) : -1);
}

// A city of the player, not pIgnoreCity, is in the zone
bool CvPlayer::isCityTimeZone(int iZone, const CvCity* pIgnoreCity) const
{
	CvCity* pLoopCity;
	int iLoop;

	for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
	{
		if (pLoopCity != pIgnoreCity && getTimeZone(pLoopCity->getX_INLINE()) == iZone)
		{
			return true;
		}
	}

	return false;
}

// A zone with fewer land plots than iMinLandPlots of the traits (peaks not counted)
bool CvPlayer::isSeaTimeZone(int iZone) const
{
	int iNumZones = getNumTimeZones();
	int iMinLandPlots = 0;
	int iI;

	if (iNumZones == 0)
	{
		return false;
	}

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		iMinLandPlots = std::max(iMinLandPlots, GC.getTraitInfo(aeTraits[iI]).getSeaZoneLand());
	}
	if (iMinLandPlots == 0)
	{
		return false;
	}

	if ((int)m_aiTimeZoneLand.size() != iNumZones)
	{
		const CvMap& kMap = GC.getMapINLINE();

		m_aiTimeZoneLand.assign(iNumZones, 0);
		for (iI = 0; iI < kMap.numPlotsINLINE(); iI++)
		{
			CvPlot* pLoopPlot = kMap.plotByIndexINLINE(iI);

			if (!pLoopPlot->isWater() && !pLoopPlot->isPeak())
			{
				m_aiTimeZoneLand[getTimeZone(pLoopPlot->getX_INLINE())]++;
			}
		}
	}

	return (m_aiTimeZoneLand[iZone] < iMinLandPlots);
}

// The zone counts: a city of the player in it, or a sea zone a ship of the player has been in
bool CvPlayer::isTimeZoneHeld(int iZone, const CvCity* pIgnoreCity) const
{
	if ((m_iSeaZonesVisited & (1 << iZone)) != 0 && isSeaTimeZone(iZone))
	{
		return true;
	}

	return isCityTimeZone(iZone, pIgnoreCity);
}

// A ship of the player is on the plot
void CvPlayer::visitTimeZone(const CvPlot* pPlot)
{
	int iZone;

	if (getNumTimeZones() == 0)
	{
		return;
	}

	iZone = getTimeZone(pPlot->getX_INLINE());
	if ((m_iSeaZonesVisited & (1 << iZone)) != 0 || !isSeaTimeZone(iZone))
	{
		return;
	}

	m_iSeaZonesVisited |= (1 << iZone);
	updateTimeZones();

	gDLL->getInterfaceIFace()->addMessage(getID(), true, GC.getEVENT_MESSAGE_TIME(), gDLL->getText("TXT_KEY_MISC_SEA_ZONE_SAILED", iZone + 1), "AS2D_FIRST_TO_TECH", MESSAGE_TYPE_MINOR_EVENT);
}

// The zones that count for the player. Used for every yield of the capital, so the number is kept until updateTimeZones or until the
// traits have another number of zones
int CvPlayer::getNumCityTimeZones() const
{
	int iNumZones = getNumTimeZones();
	int iI;

	if (iNumZones == 0)
	{
		return 0;
	}

	if (m_bCityTimeZonesDirty || iNumZones != m_iCountedTimeZones)
	{
		m_iNumCityTimeZones = 0;
		for (iI = 0; iI < iNumZones; iI++)
		{
			if (isTimeZoneHeld(iI))
			{
				m_iNumCityTimeZones++;
			}
		}
		m_iCountedTimeZones = iNumZones;
		m_bCityTimeZonesDirty = false;
	}

	return m_iNumCityTimeZones;
}

// TimeZones/YieldModifiers: % of the yield rate of the capital now
int CvPlayer::getTimeZoneYieldModifier(YieldTypes eIndex) const
{
	int iModifier = sumTraitValues(&CvTraitInfo::getTimeZoneYieldModifier, (int)eIndex);

	return ((iModifier != 0) ? (iModifier * getNumCityTimeZones()) : 0);
}

// TimeZones/CommerceModifiers: % of the commerce rate of the capital now
int CvPlayer::getTimeZoneCommerceModifier(CommerceTypes eIndex, TraitTypes eTrait) const
{
	int iModifier = ((eTrait == NO_TRAIT) ? sumTraitValues(&CvTraitInfo::getTimeZoneCommerceModifier, (int)eIndex) : GC.getTraitInfo(eTrait).getTimeZoneCommerceModifier(eIndex));

	return ((iModifier != 0) ? (iModifier * getNumCityTimeZones()) : 0);
}

// The player has gained, lost or moved a city
void CvPlayer::updateTimeZones()
{
	CvCity* pCapital;
	int iOldZones = m_iNumCityTimeZones;

	m_bCityTimeZonesDirty = true;

	if (getNumTimeZones() == 0 || getNumCityTimeZones() == iOldZones)
	{
		return;
	}

	invalidateYieldRankCache();

	pCapital = getCapitalCity();
	if (pCapital != NULL)
	{
		pCapital->updateCommerce();
		pCapital->AI_setAssignWorkDirty(true);
		pCapital->setInfoDirty(true);
	}

	if (getID() == GC.getGameINLINE().getActivePlayer())
	{
		gDLL->getInterfaceIFace()->setDirty(ColoredPlots_DIRTY_BIT, true);	// the stripes
	}
}

// A city could stand on the plot, whoever owns it now (the terrain part of CvPlayer::canFoundPlot)
static bool isCityLand(const CvPlot* pPlot)
{
	const CvTerrainInfo& kTerrain = GC.getTerrainInfo(pPlot->getTerrainType());

	if (pPlot->isCity())
	{
		return true;
	}
	if (pPlot->isWater() || pPlot->isImpassable())
	{
		return false;
	}
	if (pPlot->getFeatureType() != NO_FEATURE && GC.getFeatureInfo(pPlot->getFeatureType()).isNoCity())
	{
		return false;
	}

	return (kTerrain.isFound() || (kTerrain.isFoundCoast() && pPlot->isCoastalLand()) || (kTerrain.isFoundFreshWater() && pPlot->isFreshWater()));
}

// PyOnTimeZones of the traits, when the player has cities in more zones than ever before. After a city is founded, and every turn: a
// conquered city counts when the player still has it at the end of the turn. The record counts only while the player has a trait for
// the event: a trait gained later starts at 0
void CvPlayer::doTimeZones()
{
	const CvMap& kMap = GC.getMapINLINE();
	int iNumZones = getNumTimeZones();
	int iZones = getNumCityTimeZones();
	int iOldZones = m_iTimeZoneRecord;
	int iI;

	if (iZones == 0 || iOldZones >= iNumZones || !hasTraitEvent(TRAIT_PYHOOK_TIME_ZONES))
	{
		return;
	}

	// All the zones, when no plot of the others has land for a city. Not with sea zones: those are sailed
	bool bSeaZones = false;
	for (iI = 0; iI < (int)getHeldTraits().size(); iI++)
	{
		if (GC.getTraitInfo(getHeldTraits()[iI]).getSeaZoneLand() > 0)
		{
			bSeaZones = true;
		}
	}
	if (iZones < iNumZones && !bSeaZones)
	{
		std::vector<bool> abCityZones(iNumZones, false);

		for (iI = 0; iI < iNumZones; iI++)
		{
			abCityZones[iI] = isCityTimeZone(iI);
		}
		for (iI = 0; iI < kMap.numPlotsINLINE(); iI++)
		{
			CvPlot* pLoopPlot = kMap.plotByIndexINLINE(iI);

			if (!abCityZones[getTimeZone(pLoopPlot->getX_INLINE())] && isCityLand(pLoopPlot))
			{
				break;
			}
		}
		if (iI == kMap.numPlotsINLINE())
		{
			iZones = iNumZones;
		}
	}

	if (iZones > iOldZones)
	{
		m_iTimeZoneRecord = iZones;
		doTraitPythonHook(TRAIT_PYHOOK_TIME_ZONES, CvTraitHookArgs().addInt(iZones).addInt(iOldZones));
	}
}

// The most zones doTimeZones has counted
int CvPlayer::getTimeZoneRecord() const
{
	return m_iTimeZoneRecord;
}


// --- CvPlayerAI

// AI_foundValue, and how much to keep a conquered city: a city in a zone without another city of ours. The value is for a site, where
// the sea next to it is worth 400
int CvPlayerAI::AI_timeZoneValue(int iX, const CvCity* pIgnoreCity) const
{
	int iPercent = 0;
	int iI;

	if (getNumTimeZones() == 0)
	{
		return 0;
	}

	for (iI = 0; iI < NUM_YIELD_TYPES; iI++)
	{
		iPercent += sumTraitValues(&CvTraitInfo::getTimeZoneYieldModifier, iI);
	}
	for (iI = 0; iI < NUM_COMMERCE_TYPES; iI++)
	{
		iPercent += sumTraitValues(&CvTraitInfo::getTimeZoneCommerceModifier, iI);
	}

	return ((iPercent != 0 && !isTimeZoneHeld(getTimeZone(iX), pIgnoreCity)) ? (iPercent * 40) : 0);
}


// --- the interface

// A settler is selected, or a ship with a settler on board
static bool isSettlerSelected(const CvUnit* pUnit)
{
	CLLNode<IDInfo>* pUnitNode;
	CvUnit* pLoopUnit;
	CvPlot* pPlot = pUnit->plot();

	if (gDLL->getInterfaceIFace()->canSelectionListFound())
	{
		return true;
	}

	if (pUnit->hasCargo())
	{
		for (pUnitNode = pPlot->headUnitNode(); pUnitNode != NULL; pUnitNode = pPlot->nextUnitNode(pUnitNode))
		{
			pLoopUnit = ::getUnit(pUnitNode->m_data);

			if (pLoopUnit->getTransportUnit() == pUnit && pLoopUnit->isFound())
			{
				return true;
			}
		}
	}

	return false;
}

// From updateColoredPlots, pUnit is the selected unit: the zones as stripes, on land and water. Yellow for the zones without a city of
// the player and green for the others, every second one darker
void CvGame::addTimeZoneColoredPlots(const CvUnit* pUnit)
{
	const CvPlayer& kPlayer = GET_PLAYER(pUnit->getOwnerINLINE());
	int iNumZones = kPlayer.getNumTimeZones();
	int iZone;
	int iI;

	if (iNumZones == 0 || !isSettlerSelected(pUnit))
	{
		return;
	}

	std::vector<bool> abCityZones(iNumZones, false);
	for (iI = 0; iI < iNumZones; iI++)
	{
		abCityZones[iI] = kPlayer.isTimeZoneHeld(iI);
	}

	for (iI = 0; iI < GC.getMapINLINE().numPlotsINLINE(); iI++)
	{
		CvPlot* pLoopPlot = GC.getMapINLINE().plotByIndexINLINE(iI);

		if (pLoopPlot->isRevealed(getActiveTeam(), true))
		{
			iZone = kPlayer.getTimeZone(pLoopPlot->getX_INLINE());

			NiColorA kColor(1.0f, 0.85f, 0.1f, ((iZone % 2) == 0) ? 0.2f : 0.45f);
			if (abCityZones[iZone])
			{
				kColor.r = 0.1f;
				kColor.g = 1.0f;
				kColor.b = 0.3f;
			}
			else if (kPlayer.isSeaTimeZone(iZone))	// blue: to be sailed
			{
				kColor.r = 0.2f;
				kColor.g = 0.5f;
				kColor.b = 1.0f;
			}
			gDLL->getEngineIFace()->addColoredPlot(pLoopPlot->getX_INLINE(), pLoopPlot->getY_INLINE(), kColor, PLOT_STYLE_BOX_FILL, PLOT_LANDSCAPE_LAYER_BASE);
		}
	}
}

// From setPlotHelpRegions: "Time Zone 7 (no city of yours yet)", for the active player
void CvGameTextMgr::setPlotHelpTimeZone(CvWStringBuffer& szString, CvPlot* pPlot)
{
	PlayerTypes eActivePlayer = GC.getGameINLINE().getActivePlayer();
	int iZone;

	if (eActivePlayer == NO_PLAYER)
	{
		return;
	}

	iZone = GET_PLAYER(eActivePlayer).getTimeZone(pPlot->getX_INLINE());
	if (iZone != -1)
	{
		szString.append(NEWLINE);
		const CvPlayer& kPlayer = GET_PLAYER(eActivePlayer);
		const char* szKey = "TXT_KEY_PLOT_TIME_ZONE";

		if (kPlayer.isCityTimeZone(iZone))
		{
			szKey = "TXT_KEY_PLOT_TIME_ZONE_CITY";
		}
		else if (kPlayer.isSeaTimeZone(iZone))
		{
			szKey = (kPlayer.isTimeZoneHeld(iZone) ? "TXT_KEY_PLOT_TIME_ZONE_SEA_SAILED" : "TXT_KEY_PLOT_TIME_ZONE_SEA");
		}
		szString.append(gDLL->getText(szKey, iZone + 1));
	}
}
