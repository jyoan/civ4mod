// CvStartBias.cpp (added by Trait Workshop)
//
// The start bias of the civilizations and the traits (iStartBiasCoastal, StartBiasLatitudes, StartBiasTerrains...): the % it adds to the found
// value of a plot, for CvPlayer::findStartingPlot and for the map scripts that look for the plot in Python.

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvArea.h"
#include "CvDLLXMLIFaceBase.h"
#include "CvGameCoreUtils.h"
#include "CvGameTextMgr.h"
#include "CvInfos.h"
#include "CvMap.h"
#include "CvPlayerAI.h"
#include "CvPlot.h"
#include "CvStartBias.h"
#include "CvXMLLoadUtility.h"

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
	kBias.aLatitudes.clear();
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
			kBias.aLatitudes.insert(kBias.aLatitudes.end(), kCiv.getStartBiasLatitudes().begin(), kCiv.getStartBiasLatitudes().end());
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
			kBias.aLatitudes.insert(kBias.aLatitudes.end(), kTrait.getStartBiasLatitudes().begin(), kTrait.getStartBiasLatitudes().end());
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

	bAny = (kBias.iCoastal != 0 || kBias.iRiver != 0 || kBias.iLake != 0 || !kBias.aLatitudes.empty());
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

// The latitude of CvPlot::getLatitude before it takes the absolute value: south of the equator is negative
static int getSignedLatitude(const CvPlot* pPlot)
{
	CvMap& kMap = GC.getMapINLINE();
	bool bAlongY = (kMap.isWrapXINLINE() || !(kMap.isWrapYINLINE()));
	int iPosition = (bAlongY ? pPlot->getY_INLINE() : pPlot->getX_INLINE());
	int iSize = (bAlongY ? kMap.getGridHeightINLINE() : kMap.getGridWidthINLINE());
	double fLatitude = (iPosition * 1.0) / (iSize - 1) * (kMap.getTopLatitude() - kMap.getBottomLatitude());

	return ((int)(fLatitude + 0.5) + kMap.getBottomLatitude());
}

// The % of the latitudes for a plot. A bonus only on land that can hold a city, so that a small island is not chosen for it
static int getLatitudePercent(const CvPlot* pPlot, const CvArea* pArea, const StartBias& kBias)
{
	int iLatitude;
	int iPercent = 0;
	uint uiI;

	if (kBias.aLatitudes.empty())
	{
		return 0;
	}

	iLatitude = getSignedLatitude(pPlot);
	for (uiI = 0; uiI < kBias.aLatitudes.size(); uiI++)
	{
		const StartBiasLatitude& kLatitude = kBias.aLatitudes[uiI];

		if (iLatitude >= kLatitude.iMin && iLatitude <= kLatitude.iMax && (kLatitude.iPercent < 0 || pArea->getNumTiles() >= NUM_DEFAULT_CITY_PLOTS))
		{
			iPercent += kLatitude.iPercent;
		}
	}

	return iPercent;
}

// The % the bias adds to the found value of a plot: coast (an ocean, not a lake) and river at the plot; lakes, terrains (hills and
// peaks count as TERRAIN_HILL and TERRAIN_PEAK, hills also as the terrain below), features and bonuses for each plot of the
// default city radius; the latitude of the plot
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

	iBias += getLatitudePercent(pPlot, pPlot->area(), kBias);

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

// The value of a land area for CvPlayer::findStartingArea, which chooses the continent before the plot: the bias of the latitudes
// is the average of its plots
int CvPlayer::getStartBiasAreaValue(const CvArea* pArea, int iValue) const
{
	StartBias kStartBias;
	if (!buildStartBias(*this, kStartBias) || kStartBias.aLatitudes.empty())
	{
		return iValue;
	}

	int iPercent = 0;
	for (int iI = 0; iI < GC.getMapINLINE().numPlotsINLINE(); iI++)
	{
		CvPlot* pLoopPlot = GC.getMapINLINE().plotByIndexINLINE(iI);
		if (pLoopPlot->getArea() == pArea->getID())
		{
			iPercent += getLatitudePercent(pLoopPlot, pArea, kStartBias);
		}
	}

	return (iValue * std::max(0, 100 + iPercent / std::max(1, pArea->getNumTiles()))) / 100;
}


// The list szList under the current node: StartBiasLatitude with iMinLatitude (-90), iMaxLatitude (90) and iStartBias
void StartBiasLatitude::read(CvXMLLoadUtility* pXML, const char* szList, const char* szOwner, std::vector<StartBiasLatitude>& aLatitudes)
{
	char szMessage[1024];

	aLatitudes.clear();
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), szList))
	{
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "StartBiasLatitude"))
		{
			do
			{
				StartBiasLatitude kLatitude;
				pXML->GetChildXmlValByName(&kLatitude.iMin, "iMinLatitude", -90);
				pXML->GetChildXmlValByName(&kLatitude.iMax, "iMaxLatitude", 90);
				pXML->GetChildXmlValByName(&kLatitude.iPercent, "iStartBias");

				if (kLatitude.iMin > kLatitude.iMax)
				{
					sprintf(szMessage, "%s of %s: iMinLatitude %d is north of iMaxLatitude %d (the south is negative)", szList, szOwner, kLatitude.iMin, kLatitude.iMax);
					gDLL->MessageBox(szMessage, "XML Error");
				}
				else if (kLatitude.iPercent != 0)
				{
					aLatitudes.push_back(kLatitude);
				}
			}
			while (gDLL->getXMLIFace()->LocateNextSiblingNodeByTagName(pXML->GetXML(), "StartBiasLatitude"));

			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

static CvWString getLatitudeText(int iLatitude)
{
	if (iLatitude == 0)
	{
		return gDLL->getText("TXT_KEY_LATITUDE_EQUATOR");
	}

	return gDLL->getText((iLatitude < 0) ? "TXT_KEY_LATITUDE_SOUTH" : "TXT_KEY_LATITUDE_NORTH", abs(iLatitude));
}

// "Southern hemisphere +200%", "10 S to 45 S +200%": the end that is nearer to the equator comes first in the south
CvWString CvGameTextMgr::getStartBiasLatitudeText(int iMin, int iMax, int iPercent)
{
	CvWString szRange;

	if (iMin <= -90 && (iMax == 0 || iMax == -1))
	{
		szRange = gDLL->getText("TXT_KEY_LATITUDE_SOUTHERN_HEMISPHERE");
	}
	else if (iMax >= 90 && (iMin == 0 || iMin == 1))
	{
		szRange = gDLL->getText("TXT_KEY_LATITUDE_NORTHERN_HEMISPHERE");
	}
	else
	{
		CvWString szMin = getLatitudeText(iMin);
		CvWString szMax = getLatitudeText(iMax);
		bool bSouth = (iMax <= 0);
		szRange = gDLL->getText("TXT_KEY_LATITUDE_RANGE", (bSouth ? szMax : szMin).GetCString(), (bSouth ? szMin : szMax).GetCString());
	}

	return gDLL->getText("TXT_KEY_START_BIAS_LATITUDE", szRange.GetCString(), iPercent);
}
