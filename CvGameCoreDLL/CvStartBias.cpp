// CvStartBias.cpp (added by Trait Workshop)
//
// The start bias of the civilizations and the traits (iStartBiasCoastal, iStartBiasSouth, StartBiasTerrains...): the % it adds to the found
// value of a plot, for CvPlayer::findStartingPlot and for the map scripts that look for the plot in Python.

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvArea.h"
#include "CvGameCoreUtils.h"
#include "CvInfos.h"
#include "CvMap.h"
#include "CvPlayerAI.h"
#include "CvPlot.h"
#include "CvStartBias.h"

// SeaStart of the traits (added by Trait Workshop): whether the map has an ocean (a water area that is not a lake) to start in
static bool hasSeaStartOcean()
{
	CvArea* pLoopArea;
	int iLoop;

	for (pLoopArea = GC.getMapINLINE().firstArea(&iLoop); pLoopArea != NULL; pLoopArea = GC.getMapINLINE().nextArea(&iLoop))
	{
		if (pLoopArea->isWater() && pLoopArea->getNumTiles() >= GC.getMIN_WATER_SIZE_FOR_OCEAN())
		{
			return true;
		}
	}

	return false;
}

// False without any bias
bool buildStartBias(const CvPlayer& kPlayer, StartBias& kBias)
{
	bool bAny = false;
	int iI, iJ;

	kBias.iCoastal = 0;
	kBias.iRiver = 0;
	kBias.iLake = 0;
	kBias.iSouth = 0;
	kBias.iHillTerrain = getHillTerrain();
	kBias.iPeakTerrain = getPeakTerrain();
	kBias.aiTerrain.assign(GC.getNumTerrainInfos(), 0);
	kBias.aiFeature.assign(GC.getNumFeatureInfos(), 0);
	kBias.aiBonus.assign(GC.getNumBonusInfos(), 0);

	if (kPlayer.getLeaderType() == NO_LEADER)
	{
		return false;
	}

	// SeaStart of the traits: no bias when the player will start at sea (it starts on land, with its bias, on a map without
	// an ocean)
	if (kPlayer.isSeaStart() && hasSeaStartOcean())
	{
		return false;
	}

	// -1: the civilization, then the traits
	for (iI = -1; iI < GC.getNumTraitInfos(); iI++)
	{
		if (iI == -1)
		{
			if (kPlayer.getCivilizationType() == NO_CIVILIZATION)
			{
				continue;
			}
			CvCivilizationInfo& kCiv = GC.getCivilizationInfo(kPlayer.getCivilizationType());
			kBias.iCoastal += kCiv.getStartBiasCoastal();
			kBias.iRiver += kCiv.getStartBiasRiver();
			kBias.iLake += kCiv.getStartBiasLake();
			kBias.iSouth += kCiv.getStartBiasSouth();
			for (iJ = 0; iJ < GC.getNumTerrainInfos(); iJ++)
			{
				kBias.aiTerrain[iJ] += kCiv.getStartBiasTerrain(iJ);
			}
			for (iJ = 0; iJ < GC.getNumFeatureInfos(); iJ++)
			{
				kBias.aiFeature[iJ] += kCiv.getStartBiasFeature(iJ);
			}
			for (iJ = 0; iJ < GC.getNumBonusInfos(); iJ++)
			{
				kBias.aiBonus[iJ] += kCiv.getStartBiasBonus(iJ);
			}
		}
		else if (kPlayer.hasTrait((TraitTypes)iI))
		{
			CvTraitInfo& kTrait = GC.getTraitInfo((TraitTypes)iI);
			kBias.iCoastal += kTrait.getStartBiasCoastal();
			kBias.iRiver += kTrait.getStartBiasRiver();
			kBias.iLake += kTrait.getStartBiasLake();
			kBias.iSouth += kTrait.getStartBiasSouth();
			for (iJ = 0; iJ < GC.getNumTerrainInfos(); iJ++)
			{
				kBias.aiTerrain[iJ] += kTrait.getStartBiasTerrain(iJ);
			}
			for (iJ = 0; iJ < GC.getNumFeatureInfos(); iJ++)
			{
				kBias.aiFeature[iJ] += kTrait.getStartBiasFeature(iJ);
			}
			for (iJ = 0; iJ < GC.getNumBonusInfos(); iJ++)
			{
				kBias.aiBonus[iJ] += kTrait.getStartBiasBonus(iJ);
			}
		}
	}

	bAny = (kBias.iCoastal != 0 || kBias.iRiver != 0 || kBias.iLake != 0 || kBias.iSouth != 0);
	for (iJ = 0; iJ < GC.getNumTerrainInfos() && !bAny; iJ++)
	{
		bAny = (kBias.aiTerrain[iJ] != 0);
	}
	for (iJ = 0; iJ < GC.getNumFeatureInfos() && !bAny; iJ++)
	{
		bAny = (kBias.aiFeature[iJ] != 0);
	}
	for (iJ = 0; iJ < GC.getNumBonusInfos() && !bAny; iJ++)
	{
		bAny = (kBias.aiBonus[iJ] != 0);
	}

	return bAny;
}

// South of the equator: the latitude of CvPlot::getLatitude, before it takes the absolute value
static bool isSouthernPlot(const CvPlot* pPlot)
{
	CvMap& kMap = GC.getMapINLINE();
	bool bAlongY = (kMap.isWrapXINLINE() || !(kMap.isWrapYINLINE()));
	int iPosition = (bAlongY ? pPlot->getY_INLINE() : pPlot->getX_INLINE());
	int iSize = (bAlongY ? kMap.getGridHeightINLINE() : kMap.getGridWidthINLINE());
	double fLatitude = (iPosition * 1.0) / (iSize - 1) * (kMap.getTopLatitude() - kMap.getBottomLatitude());

	return (((int)(fLatitude + 0.5) + kMap.getBottomLatitude()) < 0);
}

// A bonus for the south only on land that can hold a city, so that a small island is not chosen for it
static bool isSouthBiasArea(const CvArea* pArea, const StartBias& kBias)
{
	return (kBias.iSouth < 0 || pArea->getNumTiles() >= NUM_DEFAULT_CITY_PLOTS);
}

// The % the bias adds to the found value of a plot: coast (an ocean, not a lake) and river at the plot; lakes, terrains (hills and
// peaks count as TERRAIN_HILL and TERRAIN_PEAK, hills also as the terrain below), features and bonuses for each plot of the
// default city radius; south of the equator at the plot
int getStartBiasPercent(const CvPlot* pPlot, const StartBias& kBias)
{
	int iBias = 0;
	int iI;

	if (kBias.iCoastal != 0 && pPlot->isCoastalLand(GC.getMIN_WATER_SIZE_FOR_OCEAN()))
	{
		iBias += kBias.iCoastal;
	}
	if (kBias.iRiver != 0 && pPlot->isRiver())
	{
		iBias += kBias.iRiver;
	}

	if (kBias.iSouth != 0 && isSouthernPlot(pPlot) && isSouthBiasArea(pPlot->area(), kBias))
	{
		iBias += kBias.iSouth;
	}

	for (iI = 0; iI < NUM_DEFAULT_CITY_PLOTS; iI++)
	{
		CvPlot* pLoopPlot = plotCity(pPlot->getX_INLINE(), pPlot->getY_INLINE(), iI);
		if (pLoopPlot == NULL)
		{
			continue;
		}

		if (kBias.iLake != 0 && pLoopPlot->isLake())
		{
			iBias += kBias.iLake;
		}

		if (pLoopPlot->isPeak())
		{
			if (kBias.iPeakTerrain > -1)
			{
				iBias += kBias.aiTerrain[kBias.iPeakTerrain];
			}
		}
		else
		{
			iBias += kBias.aiTerrain[pLoopPlot->getTerrainType()];
			if (pLoopPlot->isHills() && kBias.iHillTerrain > -1)
			{
				iBias += kBias.aiTerrain[kBias.iHillTerrain];
			}
		}

		if (pLoopPlot->getFeatureType() != NO_FEATURE)
		{
			iBias += kBias.aiFeature[pLoopPlot->getFeatureType()];
		}
		if (pLoopPlot->getBonusType() != NO_BONUS)
		{
			iBias += kBias.aiBonus[pLoopPlot->getBonusType()];
		}
	}

	return iBias;
}

// The start bias for map scripts that find the starting plot in Python (CvMapGeneratorUtil.findStartingPlot, added by this
// mod): whether the player has one, and the found value with it, as in CvPlayer::findStartingPlot
bool CvPlayer::hasStartBias() const
{
	StartBias kStartBias;
	return buildStartBias(*this, kStartBias);
}

int CvPlayer::getStartBiasValue(const CvPlot* pPlot, int iFoundValue) const
{
	StartBias kStartBias;
	if (pPlot == NULL || iFoundValue <= 0 || !buildStartBias(*this, kStartBias))
	{
		return iFoundValue;
	}

	return (iFoundValue * std::max(0, 100 + getStartBiasPercent(pPlot, kStartBias))) / 100;
}

// The value of a land area for CvPlayer::findStartingArea, which chooses the continent before the plot: the bias to the south
// or the north times the share of the area south of the equator
int CvPlayer::getStartBiasAreaValue(const CvArea* pArea, int iValue) const
{
	StartBias kStartBias;
	if (!buildStartBias(*this, kStartBias) || kStartBias.iSouth == 0 || !isSouthBiasArea(pArea, kStartBias))
	{
		return iValue;
	}

	int iSouthTiles = 0;
	for (int iI = 0; iI < GC.getMapINLINE().numPlotsINLINE(); iI++)
	{
		CvPlot* pLoopPlot = GC.getMapINLINE().plotByIndexINLINE(iI);
		if (pLoopPlot->getArea() == pArea->getID() && isSouthernPlot(pLoopPlot))
		{
			iSouthTiles++;
		}
	}

	return (iValue * std::max(0, 100 + (kStartBias.iSouth * iSouthTiles) / std::max(1, pArea->getNumTiles()))) / 100;
}
