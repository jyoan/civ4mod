// CvAqueduct.cpp (added by Trait Workshop)
//
// Water/LongAqueduct of the traits: the aqueduct of a city brings the water from the farthest peak, lake or oasis in range, or
// else from an adjacent hill. The plots on the straight line from the city to the source get yields, with the source. Those
// between the two, and the plots next to them, have fresh water. The city gets health for each plot of distance.
//
// The city keeps its source (m_iAqueductSourceX / Y, saved), the plots count the aqueducts that cross them (saved).
// CvCity::updateAqueduct brings both up to date: when a building of the city changes, when the owner gains or loses a trait,
// when the city moves, and at the start of the turn of the city (the land may have changed).
//
// The exe draws the aqueduct to a plot for which CvPlot::getAqueductSourceWeight is not 0. CIV4DetailManager.xml of the mod
// lets it look and draw that far, and makes the aqueduct straighter (AQUEDUCT_PLOT_SEARCH_DIST, AQUEDUCT_SOURCE_MAX_DIST,
// AQUEDUCT_SPLIT_NOISE_NORMAL).
//
// Also the plots of the other fresh water of the traits, bFreshWater and bAddsFreshWater of the CityEffects
// (CvCity::updateFreshWaterEffect in CvCityTags.cpp).
//
// The interface shows the aqueduct of a settler and of the selected city (CvGame::addAqueductColoredPlots).

#include "CvGameCoreDLL.h"
#include <algorithm>
#include "CvGlobals.h"
#include "CvCity.h"
#include "CvGameAI.h"
#include "CvMap.h"
#include "CvPlot.h"
#include "CvTeamAI.h"
#include "CvGameCoreUtils.h"
#include "CvPlayerAI.h"
#include "CvInfos.h"
#include "FAStarNode.h"
#include "CvDLLFAStarIFaceBase.h"
#include "CvDLLInterfaceIFaceBase.h"
#include "CvDLLEngineIFaceBase.h"

// The weight of a source in the base game (CvPlot::getAqueductSourceWeight of BtS)
static float getBaseAqueductSourceWeight(const CvPlot* pPlot)
{
	if (pPlot->isLake() || pPlot->isPeak() || (pPlot->getFeatureType() != NO_FEATURE && GC.getFeatureInfo(pPlot->getFeatureType()).isAddsFreshWater()))
	{
		return 1.0f;
	}

	return (pPlot->isHills() ? 0.67f : 0.0f);
}

//
// The traits
//

// LongAqueduct/iRange: the longest of the traits, 0 without the tag
int CvPlayer::getLongAqueductRange() const
{
	int iRange = 0;
	int iI;

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		if (GC.getTraitInfo(aeTraits[iI]).getLongAqueductRange() > iRange)
		{
			iRange = GC.getTraitInfo(aeTraits[iI]).getLongAqueductRange();
		}
	}

	return iRange;
}

//
// The plots
//

// The source of the aqueduct of a city of ePlayer on this plot, NULL without the trait or without a source in range: the
// peak, lake or oasis with the most plots on the way, then the straightest, then the first in the loop (west, then south).
// The aqueduct does not cross the sea. Without one the adjacent hill to which the short aqueduct is drawn. With eRevealedTeam only
// the plots the team has revealed count (the interface must not show the unknown map)
CvPlot* CvPlot::getLongAqueductSource(PlayerTypes ePlayer, TeamTypes eRevealedTeam) const
{
	std::vector<CvPlot*> apPlots;
	CvPlot* pBestPlot = NULL;
	CvPlot* pLoopPlot;
	bool bValid;
	int iRange;
	int iValue;
	int iBestValue = 0;
	int iDX, iDY;
	uint uiI;

	iRange = ((ePlayer != NO_PLAYER) ? GET_PLAYER(ePlayer).getLongAqueductRange() : 0);

	for (iDX = -(iRange); iDX <= iRange; iDX++)
	{
		for (iDY = -(iRange); iDY <= iRange; iDY++)
		{
			iValue = std::max(abs(iDX), abs(iDY)) * 100 - std::min(abs(iDX), abs(iDY));

			if (iValue > iBestValue && plotDistance(0, 0, iDX, iDY) <= iRange)
			{
				pLoopPlot = plotXY(getX_INLINE(), getY_INLINE(), iDX, iDY);

				// Not the hills, see below
				if (pLoopPlot != NULL && (eRevealedTeam == NO_TEAM || pLoopPlot->isRevealed(eRevealedTeam, false)) && getBaseAqueductSourceWeight(pLoopPlot) == 1.0f)
				{
					bValid = true;
					getAqueductPlots(pLoopPlot, apPlots);
					for (uiI = 0; uiI < apPlots.size(); uiI++)
					{
						if (apPlots[uiI]->isWater() && !apPlots[uiI]->isLake())
						{
							bValid = false;
							break;
						}
					}

					if (bValid)
					{
						pBestPlot = pLoopPlot;
						iBestValue = iValue;
					}
				}
			}
		}
	}

	if (pBestPlot == NULL && iRange > 0)
	{
		pLoopPlot = getShortAqueductPlot();

		if (pLoopPlot != NULL && pLoopPlot->isHills() && (eRevealedTeam == NO_TEAM || pLoopPlot->isRevealed(eRevealedTeam, false)))
		{
			pBestPlot = pLoopPlot;
		}
	}

	return pBestPlot;
}

// The plots on the straight line between this plot and pSource, without the two ends
void CvPlot::getAqueductPlots(const CvPlot* pSource, std::vector<CvPlot*>& apPlots) const
{
	CvPlot* pLoopPlot;
	int iDX = dxWrap(pSource->getX_INLINE() - getX_INLINE());
	int iDY = dyWrap(pSource->getY_INLINE() - getY_INLINE());
	int iLength = std::max(abs(iDX), abs(iDY));
	int iStepX, iStepY;
	int iI;

	apPlots.clear();

	for (iI = 1; iI < iLength; iI++)
	{
		iStepX = (2 * abs(iDX) * iI + iLength) / (2 * iLength);
		iStepY = (2 * abs(iDY) * iI + iLength) / (2 * iLength);
		pLoopPlot = plotXY(getX_INLINE(), getY_INLINE(), ((iDX < 0) ? -iStepX : iStepX), ((iDY < 0) ? -iStepY : iStepY));

		if (pLoopPlot != NULL)
		{
			apPlots.push_back(pLoopPlot);
		}
	}
}

// The adjacent plot to which the aqueduct of a city on this plot is drawn when it has no long aqueduct: the best source of the
// base game, or any plot without one (else the exe draws an aqueduct of a random length)
CvPlot* CvPlot::getShortAqueductPlot() const
{
	CvPlot* pBestPlot = NULL;
	CvPlot* pLoopPlot;
	float fWeight;
	float fBestWeight = 0.0f;
	int iI;

	for (iI = 0; iI < NUM_DIRECTION_TYPES; iI++)
	{
		pLoopPlot = plotDirection(getX_INLINE(), getY_INLINE(), ((DirectionTypes)((getX_INLINE() * 3 + getY_INLINE() + iI) % NUM_DIRECTION_TYPES)));

		if (pLoopPlot != NULL)
		{
			fWeight = getBaseAqueductSourceWeight(pLoopPlot);
			if (pBestPlot == NULL || fWeight > fBestWeight)
			{
				pBestPlot = pLoopPlot;
				fBestWeight = fWeight;
			}
		}
	}

	return pBestPlot;
}

// A long aqueduct crosses the plot or ends there
bool CvPlot::isAqueduct() const
{
	return (m_iAqueductCount > 0);
}

// A long aqueduct that gives fresh water crosses the plot (bFreshWater): CvPlot::isFreshWater
bool CvPlot::isFreshWaterAqueduct() const
{
	return (m_iFreshWaterAqueductCount > 0);
}

// Only CvCity::updateAqueduct calls this
void CvPlot::changeAqueductCount(int iChange, bool bFreshWater)
{
	m_iAqueductCount += iChange;
	FAssert(m_iAqueductCount >= 0);

	if (bFreshWater)
	{
		m_iFreshWaterAqueductCount += iChange;
		FAssert(m_iFreshWaterAqueductCount >= 0);
	}
}

// A long aqueduct of a city of ePlayer crosses the plot or ends there
bool CvPlot::isAqueductOfPlayer(PlayerTypes ePlayer) const
{
	std::vector<CvPlot*> apPlots;
	CvPlot* pLoopPlot;
	CvCity* pLoopCity;
	int iDX, iDY;

	if (!isAqueduct())
	{
		return false;
	}

	for (iDX = -(MAX_LONG_AQUEDUCT_RANGE); iDX <= MAX_LONG_AQUEDUCT_RANGE; iDX++)
	{
		for (iDY = -(MAX_LONG_AQUEDUCT_RANGE); iDY <= MAX_LONG_AQUEDUCT_RANGE; iDY++)
		{
			pLoopPlot = plotXY(getX_INLINE(), getY_INLINE(), iDX, iDY);
			pLoopCity = ((pLoopPlot != NULL) ? pLoopPlot->getPlotCity() : NULL);

			if (pLoopCity != NULL && pLoopCity->getOwnerINLINE() == ePlayer && pLoopCity->getAqueductSource() != NULL)
			{
				if (pLoopCity->getAqueductSource() == this)
				{
					return true;
				}

				pLoopPlot->getAqueductPlots(pLoopCity->getAqueductSource(), apPlots);
				if (std::find(apPlots.begin(), apPlots.end(), this) != apPlots.end())
				{
					return true;
				}
			}
		}
	}

	return false;
}

// LongAqueduct/PlotYieldChanges: the yield of a plot of ePlayer that its own aqueduct crosses or where it ends (several aqueducts
// count once). Not for a peak
int CvPlot::getAqueductYieldChange(YieldTypes eYield, PlayerTypes ePlayer) const
{
	int iChange;

	if (!isAqueduct() || isImpassable())
	{
		return 0;
	}

	iChange = GET_PLAYER(ePlayer).sumTraitValues(&CvTraitInfo::getLongAqueductPlotYieldChange, eYield);

	return ((iChange != 0 && isAqueductOfPlayer(ePlayer)) ? iChange : 0);
}

// The fresh water around the plot has changed: the plot and the farms connected to it get or lose the irrigation.
// CvPlot::updateIrrigated alone never dries a farm whose water is gone, as the water of the base game does not go away
void CvPlot::updateFreshWaterIrrigation()
{
	FAStar* pIrrigatedFinder;
	bool bFreshWater;
	bool bIrrigated;

	if (area() == NULL || !GC.getGameINLINE().isFinalInitialized())
	{
		return;
	}

	if (!isIrrigated())
	{
		updateIrrigated();
		return;
	}

	bFreshWater = false;
	pIrrigatedFinder = gDLL->getFAStarIFace()->create();
	gDLL->getFAStarIFace()->Initialize(pIrrigatedFinder, GC.getMapINLINE().getGridWidthINLINE(), GC.getMapINLINE().getGridHeightINLINE(), GC.getMapINLINE().isWrapXINLINE(), GC.getMapINLINE().isWrapYINLINE(), NULL, NULL, NULL, potentialIrrigation, NULL, checkFreshWater, &bFreshWater);
	gDLL->getFAStarIFace()->GeneratePath(pIrrigatedFinder, getX_INLINE(), getY_INLINE(), -1, -1);

	if (!bFreshWater)
	{
		bIrrigated = false;
		gDLL->getFAStarIFace()->Initialize(pIrrigatedFinder, GC.getMapINLINE().getGridWidthINLINE(), GC.getMapINLINE().getGridHeightINLINE(), GC.getMapINLINE().isWrapXINLINE(), GC.getMapINLINE().isWrapYINLINE(), NULL, NULL, NULL, potentialIrrigation, NULL, changeIrrigated, &bIrrigated);
		gDLL->getFAStarIFace()->GeneratePath(pIrrigatedFinder, getX_INLINE(), getY_INLINE(), -1, -1);
	}

	gDLL->getFAStarIFace()->destroy(pIrrigatedFinder);
}

// The city on the plot gives it fresh water, bAround: the plots around it, too (CityEffects of the traits)
bool CvPlot::isFreshWaterCity(bool bAround) const
{
	CvCity* pCity = getPlotCity();

	return (pCity != NULL && pCity->isFreshWaterCity(bAround));
}

// The fresh water of the plots within iRange has changed: their irrigation and yields, and the health and the CityEffects of the
// cities there
void CvPlot::updateFreshWater(int iRange)
{
	CvPlot* pLoopPlot;
	CvCity* pLoopCity;
	int iDX, iDY;

	for (iDX = -(iRange); iDX <= iRange; iDX++)
	{
		for (iDY = -(iRange); iDY <= iRange; iDY++)
		{
			pLoopPlot = plotXY(getX_INLINE(), getY_INLINE(), iDX, iDY);

			if (pLoopPlot != NULL)
			{
				pLoopPlot->updateFreshWaterIrrigation();
				pLoopPlot->updateYield();	// IrrigatedYieldChange: a farm with fresh water has it without the irrigation
				pLoopPlot->setLayoutDirty(true);

				pLoopCity = pLoopPlot->getPlotCity();
				if (pLoopCity != NULL)
				{
					pLoopCity->updateFreshWaterHealth();
					pLoopCity->updateCityEffectValues();	// CityCondition/bFreshWater
				}
			}
		}
	}
}

//
// The city
//

// The source of the long aqueduct of the city, NULL if it has none
CvPlot* CvCity::getAqueductSource() const
{
	return GC.getMapINLINE().plotSorenINLINE(m_iAqueductSourceX, m_iAqueductSourceY);
}

// The plots from the city to the source (1 for an adjacent source), 0 without a long aqueduct
int CvCity::getAqueductLength() const
{
	CvPlot* pSource = getAqueductSource();

	return ((pSource != NULL) ? stepDistance(getX_INLINE(), getY_INLINE(), pSource->getX_INLINE(), pSource->getY_INLINE()) : 0);
}

// LongAqueduct/iHealthPerPlot: health of the city for each plot to the source
int CvCity::getAqueductHealth() const
{
	int iLength = getAqueductLength();

	return ((iLength > 0) ? iLength * GET_PLAYER(getOwnerINLINE()).sumTraitValues(&CvTraitInfo::getLongAqueductHealthPerPlot) : 0);
}

// The same for eBuilding, which the city may not have yet (the help of the building and the AI): 0 if it gives no long aqueduct
int CvCity::getAqueductHealth(BuildingTypes eBuilding) const
{
	CvPlot* pSource;

	if (!GET_PLAYER(getOwnerINLINE()).hasTraitFlag(&CvTraitInfo::isLongAqueductBuildingClass, GC.getBuildingInfo(eBuilding).getBuildingClassType()))
	{
		return 0;
	}

	if (getAqueductSource() != NULL)
	{
		return getAqueductHealth();
	}

	pSource = plot()->getLongAqueductSource(getOwnerINLINE(), getTeam());

	return ((pSource != NULL) ? stepDistance(getX_INLINE(), getY_INLINE(), pSource->getX_INLINE(), pSource->getY_INLINE()) * GET_PLAYER(getOwnerINLINE()).sumTraitValues(&CvTraitInfo::getLongAqueductHealthPerPlot) : 0);
}

// Finds the source of the long aqueduct of the city again and moves the aqueduct there (see the top of this file). bRemove: the
// city leaves its plot
void CvCity::updateAqueduct(bool bRemove)
{
	const CvPlayer& kOwner = GET_PLAYER(getOwnerINLINE());
	std::vector<CvPlot*> apOldPlots;
	std::vector<CvPlot*> apNewPlots;
	std::vector<CvPlot*> apWaterPlots;
	CvPlot* pOldSource = getAqueductSource();
	CvPlot* pNewSource = NULL;
	bool bNewFreshWater;
	int iI;
	uint uiI;

	if (!bRemove && kOwner.getLongAqueductRange() > 0)
	{
		for (iI = 0; iI < GC.getNumBuildingInfos(); iI++)
		{
			if (getNumActiveBuilding((BuildingTypes)iI) > 0 && kOwner.hasTraitFlag(&CvTraitInfo::isLongAqueductBuildingClass, GC.getBuildingInfo((BuildingTypes)iI).getBuildingClassType()))
			{
				pNewSource = plot()->getLongAqueductSource(getOwnerINLINE(), NO_TEAM);
				break;
			}
		}
	}

	bNewFreshWater = (pNewSource != NULL && kOwner.hasTraitFlag(&CvTraitInfo::isLongAqueductFreshWater));

	if (pNewSource == pOldSource && bNewFreshWater == m_bAqueductFreshWater)
	{
		return;
	}

	if (pOldSource != NULL)
	{
		plot()->getAqueductPlots(pOldSource, apOldPlots);
		for (uiI = 0; uiI < apOldPlots.size(); uiI++)
		{
			apOldPlots[uiI]->changeAqueductCount(-1, m_bAqueductFreshWater);
		}
		if (m_bAqueductFreshWater)
		{
			apWaterPlots = apOldPlots;
		}

		// The source has the yields, but it gives no fresh water by itself
		pOldSource->changeAqueductCount(-1, false);
		apOldPlots.push_back(pOldSource);
	}

	m_iAqueductSourceX = ((pNewSource != NULL) ? pNewSource->getX_INLINE() : INVALID_PLOT_COORD);
	m_iAqueductSourceY = ((pNewSource != NULL) ? pNewSource->getY_INLINE() : INVALID_PLOT_COORD);
	m_bAqueductFreshWater = bNewFreshWater;

	if (pNewSource != NULL)
	{
		plot()->getAqueductPlots(pNewSource, apNewPlots);
		for (uiI = 0; uiI < apNewPlots.size(); uiI++)
		{
			apNewPlots[uiI]->changeAqueductCount(1, m_bAqueductFreshWater);
		}
		if (m_bAqueductFreshWater)
		{
			apWaterPlots.insert(apWaterPlots.end(), apNewPlots.begin(), apNewPlots.end());
		}

		pNewSource->changeAqueductCount(1, false);
		apNewPlots.push_back(pNewSource);
	}

	// PlotYieldChanges
	for (uiI = 0; uiI < apOldPlots.size(); uiI++)
	{
		apOldPlots[uiI]->updateYield();
	}
	for (uiI = 0; uiI < apNewPlots.size(); uiI++)
	{
		apNewPlots[uiI]->updateYield();
	}

	// bFreshWater: the aqueduct and the plots next to it
	for (uiI = 0; uiI < apWaterPlots.size(); uiI++)
	{
		apWaterPlots[uiI]->updateFreshWater(1);
	}

	// iHealthPerPlot, and the aqueduct is drawn again
	AI_setAssignWorkDirty(true);
	setInfoDirty(true);
	setLayoutDirty(true);

	if (getOwnerINLINE() == GC.getGameINLINE().getActivePlayer())
	{
		gDLL->getInterfaceIFace()->setDirty(ColoredPlots_DIRTY_BIT, true);
	}
}

//
// The graphics
//

// The exe asks for the plots around one city at a time, always in this order: x ascending, then y ascending, without the plot
// of the city, AQUEDUCT_PLOT_SEARCH_DIST (= MAX_LONG_AQUEDUCT_RANGE) plots in each direction. Returns the next plot from iStep
// on that exists and sets iStep to it, NULL at the end
static const CvPlot* getAqueductScanPlot(const CvPlot* pCityPlot, int& iStep)
{
	const int iWidth = 2 * MAX_LONG_AQUEDUCT_RANGE + 1;
	const CvPlot* pLoopPlot;

	for (; iStep < iWidth * iWidth; iStep++)
	{
		pLoopPlot = plotXY(pCityPlot->getX_INLINE(), pCityPlot->getY_INLINE(), iStep / iWidth - MAX_LONG_AQUEDUCT_RANGE, iStep % iWidth - MAX_LONG_AQUEDUCT_RANGE);

		if (pLoopPlot != NULL && pLoopPlot != pCityPlot)
		{
			return pLoopPlot;
		}
	}

	return NULL;
}

// The exe draws the aqueduct of a city to a plot with a weight, the nearest if there are several, but it does not say for which
// city it asks. The order of its calls tells (the static values are for the graphics only): each city gets a weight on one
// plot, its source or the plot of getShortAqueductPlot, so it is never drawn to the source of another city
float CvPlot::getAqueductSourceWeight() const
{
	static int iScanCityX = -1;
	static int iScanCityY = -1;
	static int iScanStep = 0;
	const CvPlot* pCityPlot = NULL;
	const CvPlot* pLoopPlot;
	const CvPlot* pSource;
	int iStep;
	int iDX, iDY;

	// The next plot of the city of the last call
	if (iScanCityX != -1)
	{
		pLoopPlot = GC.getMapINLINE().plotINLINE(iScanCityX, iScanCityY);

		if (pLoopPlot != NULL && pLoopPlot->isCity() && getAqueductScanPlot(pLoopPlot, iScanStep) == this)
		{
			pCityPlot = pLoopPlot;
		}
	}

	// The first plot of another city
	for (iDX = MAX_LONG_AQUEDUCT_RANGE; iDX >= 0 && pCityPlot == NULL; iDX--)
	{
		for (iDY = MAX_LONG_AQUEDUCT_RANGE; iDY >= 0 && pCityPlot == NULL; iDY--)
		{
			pLoopPlot = plotXY(getX_INLINE(), getY_INLINE(), iDX, iDY);

			if (pLoopPlot != NULL && pLoopPlot->isCity())
			{
				iStep = 0;
				if (getAqueductScanPlot(pLoopPlot, iStep) == this)
				{
					pCityPlot = pLoopPlot;
					iScanStep = iStep;
				}
			}
		}
	}

	// Not in the order: as in the base game
	if (pCityPlot == NULL)
	{
		iScanCityX = -1;
		iScanCityY = -1;
		return getBaseAqueductSourceWeight(this);
	}

	iScanCityX = pCityPlot->getX_INLINE();
	iScanCityY = pCityPlot->getY_INLINE();
	iScanStep++;

	pSource = pCityPlot->getPlotCity()->getAqueductSource();
	if (pSource == NULL)
	{
		pSource = pCityPlot->getShortAqueductPlot();
	}

	return ((pSource == this) ? 1.0f : 0.0f);
}

// Shows the long aqueduct of a city of ePlayer on pCityPlot (Water/LongAqueduct of the traits, added by Trait Workshop): the plots on
// the way are filled, the source has a target. pCityPlot may have no city yet. Without a source in range the plot of the short
// aqueduct, which has no effect, has a grey box
void CvGame::addAqueductColoredPlots(const CvPlot* pCityPlot, PlayerTypes ePlayer) const
{
	std::vector<CvPlot*> apPlots;
	TeamTypes eTeam = GET_PLAYER(ePlayer).getTeam();
	CvPlot* pSource = NULL;
	uint uiI;

	if (GET_PLAYER(ePlayer).getLongAqueductRange() == 0)
	{
		return;
	}

	if (pCityPlot->isCity())
	{
		pSource = pCityPlot->getPlotCity()->getAqueductSource();
	}
	if (pSource == NULL)
	{
		pSource = pCityPlot->getLongAqueductSource(ePlayer, eTeam);
	}

	if (pSource != NULL)
	{
		pCityPlot->getAqueductPlots(pSource, apPlots);
		for (uiI = 0; uiI < apPlots.size(); uiI++)
		{
			gDLL->getEngineIFace()->addColoredPlot(apPlots[uiI]->getX_INLINE(), apPlots[uiI]->getY_INLINE(), NiColorA(0.1f, 0.8f, 1.0f, 0.7f), PLOT_STYLE_BOX_FILL, PLOT_LANDSCAPE_LAYER_BASE);
		}
		gDLL->getEngineIFace()->addColoredPlot(pSource->getX_INLINE(), pSource->getY_INLINE(), NiColorA(0.1f, 0.8f, 1.0f, 1.0f), PLOT_STYLE_TARGET, PLOT_LANDSCAPE_LAYER_BASE);
	}
	else
	{
		pSource = pCityPlot->getShortAqueductPlot();
		if (pSource != NULL && pSource->isRevealed(eTeam, false))
		{
			gDLL->getEngineIFace()->addColoredPlot(pSource->getX_INLINE(), pSource->getY_INLINE(), NiColorA(0.6f, 0.6f, 0.6f, 0.9f), PLOT_STYLE_BOX_OUTLINE, PLOT_LANDSCAPE_LAYER_BASE);
		}
	}
}

// LongAqueduct of the traits (added by Trait Workshop): a settler shows the aqueduct of a city on the plot under the mouse
// (CvGameTextMgr::getPlotHelp asks for the update), or on its own plot
void CvGame::addSettlerAqueductColoredPlots(const CvUnit* pHeadSelectedUnit) const
{
	CvPlot* pLoopPlot;

	if (GET_PLAYER(pHeadSelectedUnit->getOwnerINLINE()).getLongAqueductRange() > 0 && gDLL->getInterfaceIFace()->canSelectionListFound())
	{
		pLoopPlot = gDLL->getInterfaceIFace()->getMouseOverPlot();
		if (pLoopPlot == NULL)
		{
			pLoopPlot = pHeadSelectedUnit->plot();
		}
		if (pLoopPlot->isRevealed(getActiveTeam(), false) && GET_PLAYER(pHeadSelectedUnit->getOwnerINLINE()).canFound(pLoopPlot->getX_INLINE(), pLoopPlot->getY_INLINE()))
		{
			gDLL->getEngineIFace()->addColoredPlot(pLoopPlot->getX_INLINE(), pLoopPlot->getY_INLINE(), NiColorA(1.0f, 1.0f, 1.0f, 0.8f), PLOT_STYLE_CIRCLE, PLOT_LANDSCAPE_LAYER_BASE);
			addAqueductColoredPlots(pLoopPlot, pHeadSelectedUnit->getOwnerINLINE());
		}
	}
}

// LongAqueduct of the traits (added by Trait Workshop): the aqueduct that a settler shows follows the mouse
// (CvGame::updateColoredPlots)
void updateAqueductUnderMouse(CvPlot* pMouseOverPlot)
{
	static CvPlot* pLastMouseOverPlot = NULL;
	if (pMouseOverPlot != pLastMouseOverPlot)
	{
		pLastMouseOverPlot = pMouseOverPlot;
		if (GC.getGameINLINE().getActivePlayer() != NO_PLAYER && GET_PLAYER(GC.getGameINLINE().getActivePlayer()).getLongAqueductRange() > 0)
		{
			if (gDLL->getInterfaceIFace()->getHeadSelectedUnit() != NULL && gDLL->getInterfaceIFace()->canSelectionListFound())
			{
				gDLL->getInterfaceIFace()->setDirty(ColoredPlots_DIRTY_BIT, true);
			}
		}
	}
}
