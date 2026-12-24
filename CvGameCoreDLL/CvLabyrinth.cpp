// CvLabyrinth.cpp (added by Trait Workshop)
//
// The labyrinth: walls on the edges between plots. A plot keeps a bit for each of its four edges with a wall
// (CvPlot::m_iLabyrinthWalls, saved). A wall between two plots of the player is kept on both plots, a wall on the outer edge
// (to the land of others, to unowned land or to water) only on the plot of the player.
// Units of a team at war with the owner of the plot that keeps a wall cannot step across it (pathValid, and
// CvSelectionGroup::groupAttack for the direct attacks of the AI). Air units fly over. A diagonal step is blocked when a wall
// that blocks the unit stands on one of the four edges at its corner and neither way around the corner (two steps along the
// edges) is open, so that a line of walls cannot be crossed at a corner.
// The walls of a plot go when the plot changes owner (CvPlot::setOwner), all the walls of a labyrinth when the team of the player is
// at peace with every civilization (CvTeam::setAtWar).
// CvPlayer::makeLabyrinth builds the walls (CvHookUtils.raiseLabyrinth calls it when a war is declared on the player).
//
// Borders/Wall of the traits: the same walls on the land border of the player, with gates. They are other bits of m_iLabyrinthWalls
// (BORDER_WALL_SHIFT), as they stay in peace and when the player loses the trait. While the player has it, updateBorderWalls puts
// them on the border as it is, each turn (CvPlayer::doTurn) and when the traits change (updateTraitDependents). Where the gates are
// depends on the place alone (getBorderWallHash), so they do not move when the border changes elsewhere.
//
// As the XML of the mod has no picture for them, the game draws them as lines on the edges (CvGame::addLabyrinthColoredPlots).
// The module Assets\Modules\EdgeWalls (read with ModularLoading = 1 in the .ini) draws them with the walls of the Great Wall
// instead. Each edge and each corner tower is drawn by one plot without a bonus (CvPlot::getEdgeWallPicture): the plot shows
// the bonus BONUS_EDGE_WALL_<parts> beside its improvement (only for the picture, bGraphicalOnly;
// CvPlot::getVisibleEdgeWallBonus), and the walls on the edges of a plot with a bonus are drawn by the plots beside. Each
// picture is one model in the middle of the plot (tools\make_edge_wall_nif.py): the game puts the model of a bonus without
// L-system art there. (The improvement IMPROVEMENT_EDGEWALL_<parts> in place of the improvement of a plot with a bonus hid
// the improvement, and 31 improvements in the lists of the plot L-system crashed the game: a buffer of about 1 KB in the exe.)

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvGameAI.h"
#include "CvMap.h"
#include "CvPlot.h"
#include "CvPlayerAI.h"
#include "CvTeamAI.h"
#include "CvGameCoreUtils.h"
#include "CvGameTextMgr.h"
#include "CvDLLInterfaceIFaceBase.h"
#include "CvDLLEngineIFaceBase.h"

// The walls of Borders/Wall are the next bits of m_iLabyrinthWalls
#define BORDER_WALL_SHIFT	NUM_CARDINALDIRECTION_TYPES
#define EDGE_WALL_MASK		((1 << NUM_CARDINALDIRECTION_TYPES) - 1)

// The walls on the edges, of a labyrinth or on the border
int CvPlot::getLabyrinthWalls() const
{
	return ((m_iLabyrinthWalls | (m_iLabyrinthWalls >> BORDER_WALL_SHIFT)) & EDGE_WALL_MASK);
}


bool CvPlot::isLabyrinthWall(CardinalDirectionTypes eEdge) const
{
	return ((getLabyrinthWalls() & (1 << eEdge)) != 0);
}


bool CvPlot::hasLabyrinthWalls() const
{
	return ((m_iLabyrinthWalls & EDGE_WALL_MASK) != 0);
}


int CvPlot::getBorderWalls() const
{
	return ((m_iLabyrinthWalls >> BORDER_WALL_SHIFT) & EDGE_WALL_MASK);
}


void CvPlot::setBorderWalls(int iWalls)
{
	if (getBorderWalls() != iWalls)
	{
		m_iLabyrinthWalls = (short)((m_iLabyrinthWalls & EDGE_WALL_MASK) | ((iWalls & EDGE_WALL_MASK) << BORDER_WALL_SHIFT));
		setEdgeWallLayoutDirty();
	}
}


// A wall of a labyrinth
void CvPlot::setLabyrinthWall(CardinalDirectionTypes eEdge, bool bNewValue)
{
	if (((m_iLabyrinthWalls & (1 << eEdge)) != 0) != bNewValue)
	{
		if (bNewValue)
		{
			m_iLabyrinthWalls = (short)(m_iLabyrinthWalls | (1 << eEdge));
		}
		else
		{
			m_iLabyrinthWalls = (short)(m_iLabyrinthWalls & ~(1 << eEdge));
		}
		setEdgeWallLayoutDirty();
	}
}


// All of them, those of Borders/Wall too
void CvPlot::clearLabyrinthWalls()
{
	if (m_iLabyrinthWalls != 0)
	{
		m_iLabyrinthWalls = 0;
		setEdgeWallLayoutDirty();
	}
}


void CvPlot::setEdgeWallLayoutDirty()
{
	CvPlot* pAdjacentPlot;
	int iI;

	setLayoutDirty(true);
	for (iI = 0; iI < NUM_DIRECTION_TYPES; iI++)
	{
		pAdjacentPlot = plotDirection(getX_INLINE(), getY_INLINE(), (DirectionTypes)iI);
		if (pAdjacentPlot != NULL)
		{
			pAdjacentPlot->setLayoutDirty(true);
		}
	}
	// The lines of the walls without a picture
	gDLL->getInterfaceIFace()->setDirty(ColoredPlots_DIRTY_BIT, true);
}


// The pictures of CvPlot::getEdgeWallPicture: a bit for each edge (1 << CardinalDirectionTypes), then the towers on the south
// west and on the north east corner
#define EDGE_WALL_TOWER_SW		(1 << NUM_CARDINALDIRECTION_TYPES)
#define EDGE_WALL_TOWER_NE		(EDGE_WALL_TOWER_SW << 1)
#define NUM_EDGE_WALL_PICTURES	(EDGE_WALL_TOWER_NE << 1)

// A wall on the edge eEdge of pPlot, put on either side of the edge
static bool hasWallOnEdge(const CvPlot* pPlot, CardinalDirectionTypes eEdge)
{
	CvPlot* pOtherPlot;

	if (pPlot == NULL)
	{
		return false;
	}
	if (pPlot->isLabyrinthWall(eEdge))
	{
		return true;
	}
	pOtherPlot = plotCardinalDirection(pPlot->getX_INLINE(), pPlot->getY_INLINE(), eEdge);
	return (pOtherPlot != NULL && pOtherPlot->isLabyrinthWall(getOppositeCardinalDirection(eEdge)));
}


// How high a plot draws the walls: the model of a picture stands at the ground height of the middle of the plot that draws it,
// so a wall or tower drawn by a hill or a peak stood above the edge or corner (2026-12-16). 0 flat land, 1 hills, and water
// (its height is not checked), 2 peaks
static int getEdgeWallHeight(const CvPlot* pPlot)
{
	if (pPlot->isPeak())
	{
		return 2;
	}
	if (pPlot->isHills() || pPlot->isWater())
	{
		return 1;
	}
	return 0;
}


// The plot that draws the wall on the edge eEdge of pPlot, NULL when the edge has no wall. Each edge is drawn by one plot only:
// the models of two plots stand at the ground height of their middles, so the same wall drawn by both would show twice, one
// above the other. A wall on both sides (inside the labyrinth) is drawn by the plot whose north or west edge it is, a wall on
// one side (the outer walls) by the plot that has it. The picture of the walls is the bonus of the plot (CvPlot::getVisibleEdgeWallBonus),
// so when that plot has a bonus of its own, the plot on the other side draws the wall if it has none; it does also when it is
// lower (getEdgeWallHeight). The labyrinth puts no wall between two plots with bonuses (CvPlayer::makeLabyrinth); one that is
// there anyway shows as a line
static const CvPlot* getEdgeWallDrawer(const CvPlot* pPlot, CardinalDirectionTypes eEdge)
{
	const CvPlot* pOtherPlot = plotCardinalDirection(pPlot->getX_INLINE(), pPlot->getY_INLINE(), eEdge);
	const CvPlot* pFirst;
	const CvPlot* pSecond;
	bool bThis = pPlot->isLabyrinthWall(eEdge);
	bool bOther = (pOtherPlot != NULL && pOtherPlot->isLabyrinthWall(getOppositeCardinalDirection(eEdge)));

	if (!bThis && !bOther)
	{
		return NULL;
	}

	if (bThis && bOther)
	{
		pFirst = ((eEdge == CARDINALDIRECTION_NORTH || eEdge == CARDINALDIRECTION_WEST) ? pPlot : pOtherPlot);
	}
	else
	{
		pFirst = (bThis ? pPlot : pOtherPlot);
	}
	pSecond = ((pFirst == pPlot) ? pOtherPlot : pPlot);

	if (pSecond != NULL && pSecond->getBonusType() == NO_BONUS)
	{
		if (pFirst->getBonusType() != NO_BONUS || getEdgeWallHeight(pSecond) < getEdgeWallHeight(pFirst))
		{
			return pSecond;
		}
	}
	return pFirst;
}


// The plot that draws the tower on the corner that has pNorthEast to its north east and pSouthWest to its south west (NULL
// off the map): of the two without a bonus, the lower one (getEdgeWallHeight), pNorthEast, as its south west corner, when both
// are as high, else pSouthWest, as its north east corner. NULL when both have bonuses. Each corner is drawn by one plot only,
// as each edge. The labyrinth puts no wall at a corner that no plot can draw (CvPlayer::makeLabyrinth)
static const CvPlot* getCornerTowerDrawer(const CvPlot* pNorthEast, const CvPlot* pSouthWest)
{
	bool bNorthEast = (pNorthEast != NULL && pNorthEast->getBonusType() == NO_BONUS);
	bool bSouthWest = (pSouthWest != NULL && pSouthWest->getBonusType() == NO_BONUS);

	if (bSouthWest && (!bNorthEast || getEdgeWallHeight(pSouthWest) < getEdgeWallHeight(pNorthEast)))
	{
		return pSouthWest;
	}
	if (bNorthEast)
	{
		return pNorthEast;
	}
	return NULL;
}


// The labyrinth may put a wall on the edge eEdge of pPlot: the plots on the two sides do not both have bonuses (getEdgeWallDrawer)
// and a plot can draw the tower on each end of the edge (getCornerTowerDrawer), so that no wall or tower of the picture is missing
static bool canDrawEdgeWall(const CvPlot* pPlot, CardinalDirectionTypes eEdge)
{
	// The corners of a plot (south west, south east, north east, north west): the plot to their north east, from pPlot. The plot
	// to their south west is one step south west of it
	static const int aiCornerDX[4] = { 0, 1, 1, 0 };
	static const int aiCornerDY[4] = { 0, 0, 1, 1 };
	// The two corners at the ends of each edge (north, east, south, west)
	static const int aaiEdgeCorner[NUM_CARDINALDIRECTION_TYPES][2] = { { 3, 2 }, { 2, 1 }, { 1, 0 }, { 0, 3 } };
	CvPlot* pOtherPlot = plotCardinalDirection(pPlot->getX_INLINE(), pPlot->getY_INLINE(), eEdge);
	int iCorner;
	int iI;

	if (pOtherPlot != NULL && pPlot->getBonusType() != NO_BONUS && pOtherPlot->getBonusType() != NO_BONUS)
	{
		return false;
	}

	for (iI = 0; iI < 2; iI++)
	{
		iCorner = aaiEdgeCorner[eEdge][iI];
		if (getCornerTowerDrawer(plotXY(pPlot->getX_INLINE(), pPlot->getY_INLINE(), aiCornerDX[iCorner], aiCornerDY[iCorner]),
			plotXY(pPlot->getX_INLINE(), pPlot->getY_INLINE(), aiCornerDX[iCorner] - 1, aiCornerDY[iCorner] - 1)) == NULL)
		{
			return false;
		}
	}

	return true;
}


// The edges that the plot draws (getEdgeWallDrawer), and the towers on its south west and north east corners that it draws
// (getCornerTowerDrawer) when one of the four edges that meet there has a wall, even with no wall of its own. A plot with a
// bonus draws nothing: the plots beside draw its edges, and the plot south west of it the tower on its south west corner
int CvPlot::getEdgeWallPicture() const
{
	CvPlot* pNorthPlot = plotCardinalDirection(getX_INLINE(), getY_INLINE(), CARDINALDIRECTION_NORTH);
	CvPlot* pEastPlot = plotCardinalDirection(getX_INLINE(), getY_INLINE(), CARDINALDIRECTION_EAST);
	CvPlot* pSouthPlot = plotCardinalDirection(getX_INLINE(), getY_INLINE(), CARDINALDIRECTION_SOUTH);
	CvPlot* pWestPlot = plotCardinalDirection(getX_INLINE(), getY_INLINE(), CARDINALDIRECTION_WEST);
	int iPicture = 0;
	int iEdge;

	for (iEdge = 0; iEdge < NUM_CARDINALDIRECTION_TYPES; iEdge++)
	{
		if (getEdgeWallDrawer(this, (CardinalDirectionTypes)iEdge) == this)
		{
			iPicture |= (1 << iEdge);
		}
	}

	if (getCornerTowerDrawer(this, plotDirection(getX_INLINE(), getY_INLINE(), DIRECTION_SOUTHWEST)) == this)
	{
		if (hasWallOnEdge(this, CARDINALDIRECTION_WEST) || hasWallOnEdge(this, CARDINALDIRECTION_SOUTH)
			|| hasWallOnEdge(pWestPlot, CARDINALDIRECTION_SOUTH) || hasWallOnEdge(pSouthPlot, CARDINALDIRECTION_WEST))
		{
			iPicture |= EDGE_WALL_TOWER_SW;
		}
	}
	if (getCornerTowerDrawer(plotDirection(getX_INLINE(), getY_INLINE(), DIRECTION_NORTHEAST), this) == this)
	{
		if (hasWallOnEdge(this, CARDINALDIRECTION_NORTH) || hasWallOnEdge(this, CARDINALDIRECTION_EAST)
			|| hasWallOnEdge(pNorthPlot, CARDINALDIRECTION_EAST) || hasWallOnEdge(pEastPlot, CARDINALDIRECTION_NORTH))
		{
			iPicture |= EDGE_WALL_TOWER_NE;
		}
	}

	return iPicture;
}


// The infos <szPrefix><parts> for each picture of CvPlot::getEdgeWallPicture in aiInfos (NUM_EDGE_WALL_PICTURES of them): the
// edges in the order north, east, south, west, then T for the tower on the south west corner and U for the one on the north
// east corner (_N, _NESW, _NT, _T, _SU, _TU). -1 for none and for a picture the XML does not have
static void findEdgeWallInfos(const char* szPrefix, int* aiInfos)
{
	static const char* const aszEdge[NUM_CARDINALDIRECTION_TYPES] = { "N", "E", "S", "W" };
	CvString szType;
	int iPicture;
	int iEdge;

	aiInfos[0] = -1;
	for (iPicture = 1; iPicture < NUM_EDGE_WALL_PICTURES; iPicture++)
	{
		szType = szPrefix;
		for (iEdge = 0; iEdge < NUM_CARDINALDIRECTION_TYPES; iEdge++)
		{
			if ((iPicture & (1 << iEdge)) != 0)
			{
				szType += aszEdge[iEdge];
			}
		}
		if ((iPicture & EDGE_WALL_TOWER_SW) != 0)
		{
			szType += "T";
		}
		if ((iPicture & EDGE_WALL_TOWER_NE) != 0)
		{
			szType += "U";
		}
		aiInfos[iPicture] = GC.getInfoTypeForString(szType.c_str(), true);
	}
}


// The bonus BONUS_EDGE_WALL_<parts> that draws the walls of the plot (only for the picture, bGraphicalOnly). NO_BONUS when the
// plot draws no walls or the XML has no such infos. Looked up at the first call after the infos are loaded; the index of an
// info does not change while the game runs
BonusTypes CvPlot::getEdgeWallBonus() const
{
	static int s_aiWall[NUM_EDGE_WALL_PICTURES];
	static bool s_bLoaded = false;

	if (!s_bLoaded)
	{
		findEdgeWallInfos("BONUS_EDGE_WALL_", s_aiWall);
		s_bLoaded = true;
	}

	return (BonusTypes)s_aiWall[getEdgeWallPicture()];
}


// The walls in the picture of the active team. The plot builder of the game lays out one improvement and one bonus on a plot.
// The walls are the bonus of the picture of a plot without a bonus (CvPlot::getVisibleBonusState), so that the improvement
// still shows beside them; the plot L-system takes them for no bonus in the layout of the improvement
// (tools\make_plot_lsystem.ps1). A plot with a bonus, even one the active team cannot see yet, leaves its walls to the plots
// beside (getEdgeWallDrawer), which may have no walls of their own. The plots the active team has not seen show no walls
BonusTypes CvPlot::getVisibleEdgeWallBonus() const
{
	TeamTypes eActiveTeam = GC.getGameINLINE().getActiveTeam();

	if (eActiveTeam == NO_TEAM || !isRevealed(eActiveTeam, true) || getBonusType() != NO_BONUS)
	{
		return NO_BONUS;
	}

	return getEdgeWallBonus();
}


// The lines of the walls that have no picture, on the edges of the plots. The plot that would draw an edge with a picture
// draws its line (CvPlot::getEdgeWallPicture), so without the module EdgeWalls every wall is a line, and with it the walls
// between two plots with bonuses. The game has lines for the south and east edges of a plot only: the line of a north or
// west edge is that of the plot on the other side
void CvGame::addLabyrinthColoredPlots()
{
	CvMap& kMap = GC.getMapINLINE();
	TeamTypes eActiveTeam = getActiveTeam();
	NiColorA kColor(1.0f, 0.55f, 0.1f, 1.0f);
	CvPlot* pPlot;
	CvPlot* pOtherPlot;
	int iPicture;
	int iI;

	if (eActiveTeam == NO_TEAM)
	{
		return;
	}

	for (iI = 0; iI < kMap.numPlotsINLINE(); iI++)
	{
		pPlot = kMap.plotByIndexINLINE(iI);
		if (!pPlot->isRevealed(eActiveTeam, true))
		{
			continue;
		}
		// A plot with no bonus draws its walls as one
		if (pPlot->getBonusType() == NO_BONUS && pPlot->getEdgeWallBonus() != NO_BONUS)
		{
			continue;
		}

		iPicture = pPlot->getEdgeWallPicture();
		if ((iPicture & (1 << CARDINALDIRECTION_SOUTH)) != 0)
		{
			gDLL->getEngineIFace()->addColoredPlot(pPlot->getX_INLINE(), pPlot->getY_INLINE(), kColor, PLOT_STYLE_RIVER_SOUTH, PLOT_LANDSCAPE_LAYER_BASE);
		}
		if ((iPicture & (1 << CARDINALDIRECTION_EAST)) != 0)
		{
			gDLL->getEngineIFace()->addColoredPlot(pPlot->getX_INLINE(), pPlot->getY_INLINE(), kColor, PLOT_STYLE_RIVER_EAST, PLOT_LANDSCAPE_LAYER_BASE);
		}
		if ((iPicture & (1 << CARDINALDIRECTION_NORTH)) != 0)
		{
			pOtherPlot = plotCardinalDirection(pPlot->getX_INLINE(), pPlot->getY_INLINE(), CARDINALDIRECTION_NORTH);
			if (pOtherPlot != NULL)
			{
				gDLL->getEngineIFace()->addColoredPlot(pOtherPlot->getX_INLINE(), pOtherPlot->getY_INLINE(), kColor, PLOT_STYLE_RIVER_SOUTH, PLOT_LANDSCAPE_LAYER_BASE);
			}
		}
		if ((iPicture & (1 << CARDINALDIRECTION_WEST)) != 0)
		{
			pOtherPlot = plotCardinalDirection(pPlot->getX_INLINE(), pPlot->getY_INLINE(), CARDINALDIRECTION_WEST);
			if (pOtherPlot != NULL)
			{
				gDLL->getEngineIFace()->addColoredPlot(pOtherPlot->getX_INLINE(), pOtherPlot->getY_INLINE(), kColor, PLOT_STYLE_RIVER_EAST, PLOT_LANDSCAPE_LAYER_BASE);
			}
		}
	}
}


// The wall of pPlot on its edge eEdge stops the units of eTeam: the owner of the plot is at war with them
static bool isWallAgainst(const CvPlot* pPlot, CardinalDirectionTypes eEdge, TeamTypes eTeam)
{
	return (pPlot->isLabyrinthWall(eEdge) && pPlot->isOwned() && atWar(pPlot->getTeam(), eTeam));
}


// A wall stops the units of eTeam on the edge eEdge of pPlot, the edge to pOtherPlot (NULL at the edge of the map)
static bool isEdgeBlocked(const CvPlot* pPlot, const CvPlot* pOtherPlot, CardinalDirectionTypes eEdge, TeamTypes eTeam)
{
	if (isWallAgainst(pPlot, eEdge, eTeam))
	{
		return true;
	}
	return (pOtherPlot != NULL && isWallAgainst(pOtherPlot, getOppositeCardinalDirection(eEdge), eTeam));
}


// A step of a unit of eTeam from this plot to the adjacent pToPlot crosses a wall
bool CvPlot::isLabyrinthStepBlocked(const CvPlot* pToPlot, TeamTypes eTeam) const
{
	CvPlot* apMiddle[2];
	CardinalDirectionTypes aeFirst[2];
	CardinalDirectionTypes aeSecond[2];
	CardinalDirectionTypes eVertical;
	CardinalDirectionTypes eHorizontal;
	bool bWall;
	bool bOpen;
	int iI;

	if (pToPlot == NULL || pToPlot == this || eTeam == NO_TEAM)
	{
		return false;
	}

	switch (directionXY(this, pToPlot))
	{
	case DIRECTION_NORTH:
		return isEdgeBlocked(this, pToPlot, CARDINALDIRECTION_NORTH, eTeam);
	case DIRECTION_EAST:
		return isEdgeBlocked(this, pToPlot, CARDINALDIRECTION_EAST, eTeam);
	case DIRECTION_SOUTH:
		return isEdgeBlocked(this, pToPlot, CARDINALDIRECTION_SOUTH, eTeam);
	case DIRECTION_WEST:
		return isEdgeBlocked(this, pToPlot, CARDINALDIRECTION_WEST, eTeam);
	case DIRECTION_NORTHEAST:
		eVertical = CARDINALDIRECTION_NORTH;
		eHorizontal = CARDINALDIRECTION_EAST;
		break;
	case DIRECTION_SOUTHEAST:
		eVertical = CARDINALDIRECTION_SOUTH;
		eHorizontal = CARDINALDIRECTION_EAST;
		break;
	case DIRECTION_SOUTHWEST:
		eVertical = CARDINALDIRECTION_SOUTH;
		eHorizontal = CARDINALDIRECTION_WEST;
		break;
	case DIRECTION_NORTHWEST:
		eVertical = CARDINALDIRECTION_NORTH;
		eHorizontal = CARDINALDIRECTION_WEST;
		break;
	default:
		// Not adjacent
		return false;
	}

	// A diagonal step: the two ways around the corner, through the plot beside this one along each edge
	apMiddle[0] = plotCardinalDirection(getX_INLINE(), getY_INLINE(), eVertical);
	aeFirst[0] = eVertical;
	aeSecond[0] = eHorizontal;
	apMiddle[1] = plotCardinalDirection(getX_INLINE(), getY_INLINE(), eHorizontal);
	aeFirst[1] = eHorizontal;
	aeSecond[1] = eVertical;

	if (getLabyrinthWalls() == 0 && pToPlot->getLabyrinthWalls() == 0 && (apMiddle[0] == NULL || apMiddle[0]->getLabyrinthWalls() == 0) && (apMiddle[1] == NULL || apMiddle[1]->getLabyrinthWalls() == 0))
	{
		return false;
	}

	bWall = false;
	bOpen = false;
	for (iI = 0; iI < 2; iI++)
	{
		if (apMiddle[iI] == NULL)
		{
			continue;
		}
		if (isEdgeBlocked(this, apMiddle[iI], aeFirst[iI], eTeam) || isEdgeBlocked(apMiddle[iI], pToPlot, aeSecond[iI], eTeam))
		{
			bWall = true;
		}
		// The way is open if a unit could stand on the plot beside: not a peak, and land between two land plots (water between
		// two water plots)
		else if (!apMiddle[iI]->isImpassable() && (apMiddle[iI]->isWater() == isWater() || apMiddle[iI]->isWater() == pToPlot->isWater()))
		{
			bOpen = true;
		}
	}

	// Without a wall at the corner the step is as in BtS
	return (bWall && !bOpen);
}


// A plot inside the labyrinth of ePlayer: its land that a unit can enter (no peak, no water)
static bool isLabyrinthPlot(const CvPlot* pPlot, PlayerTypes ePlayer)
{
	return (pPlot != NULL && pPlot->getOwnerINLINE() == ePlayer && !pPlot->isWater() && !pPlot->isImpassable());
}


// Walls on the outer edges in aiEdges (plot index * NUM_CARDINALDIRECTION_TYPES + edge), but one in iGateEdges of them (at least
// one) stays open as a gate, picked at random. Returns true if a wall was built
static bool buildOuterWalls(std::vector<int>& aiEdges, int iGateEdges)
{
	CvMap& kMap = GC.getMapINLINE();
	int iSize = (int)aiEdges.size();
	int iGates;
	int iPick;
	int iTemp;
	int iI;

	if (iSize == 0)
	{
		return false;
	}

	iGates = iSize / iGateEdges;
	if (iGates < 1)
	{
		iGates = 1;
	}

	// The gates go to the front
	for (iI = 0; iI < iGates; iI++)
	{
		iPick = iI + GC.getGameINLINE().getSorenRandNum(iSize - iI, "Labyrinth gate");
		iTemp = aiEdges[iI];
		aiEdges[iI] = aiEdges[iPick];
		aiEdges[iPick] = iTemp;
	}

	for (iI = iGates; iI < iSize; iI++)
	{
		kMap.plotByIndexINLINE(aiEdges[iI] / NUM_CARDINALDIRECTION_TYPES)->setLabyrinthWall((CardinalDirectionTypes)(aiEdges[iI] % NUM_CARDINALDIRECTION_TYPES), true);
	}

	return (iGates < iSize);
}


// Walls on the land of the player. Each part of the land (its plots that touch across edges; peaks and water split it) gets a
// random spanning tree of ways, so that one way joins any two plots and no plot (a city) is shut in. The other edges between the
// plots get walls, but iOpenPercent % of them stay open (loops). The outer edges get walls too (to land a unit can enter and to
// water), with a gate on one in iGateEdges of them, at least one on land and one on the water of each part. iGateEdges 0: no outer
// walls. No wall goes between two plots with bonuses, nor at a corner whose plots to the north east and south west both have
// bonuses (those plots leave their walls and towers to the plots beside to draw, CvPlot::getEdgeWallPicture). Nothing when the
// player has walls already. Returns true if a wall was built
bool CvPlayer::makeLabyrinth(int iOpenPercent, int iGateEdges)
{
	CvMap& kMap = GC.getMapINLINE();
	CvGame& kGame = GC.getGameINLINE();
	int iNumPlots = kMap.numPlotsINLINE();
	std::vector<bool> abInPart(iNumPlots, false);
	std::vector<bool> abVisited(iNumPlots, false);
	std::vector<int> aiWays(iNumPlots, 0);
	std::vector<int> aiPart;
	std::vector<int> aiStack;
	std::vector<int> aiNext;
	std::vector<int> aiNextEdge;
	std::vector<int> aiLandEdges;
	std::vector<int> aiWaterEdges;
	CvPlot* pPlot;
	CvPlot* pAdjacentPlot;
	bool bWalls = false;
	int iIndex;
	int iAdjacent;
	int iPick;
	int iEdge;
	int iI;
	uint uiJ;

	if (hasLabyrinth())
	{
		return false;
	}

	for (iI = 0; iI < iNumPlots; iI++)
	{
		if (abInPart[iI] || !isLabyrinthPlot(kMap.plotByIndexINLINE(iI), getID()))
		{
			continue;
		}

		// A part of the land: the plots joined to this one across edges
		aiPart.clear();
		aiPart.push_back(iI);
		abInPart[iI] = true;
		for (uiJ = 0; uiJ < aiPart.size(); uiJ++)
		{
			pPlot = kMap.plotByIndexINLINE(aiPart[uiJ]);
			for (iEdge = 0; iEdge < NUM_CARDINALDIRECTION_TYPES; iEdge++)
			{
				pAdjacentPlot = plotCardinalDirection(pPlot->getX_INLINE(), pPlot->getY_INLINE(), (CardinalDirectionTypes)iEdge);
				if (isLabyrinthPlot(pAdjacentPlot, getID()))
				{
					iAdjacent = kMap.plotNumINLINE(pAdjacentPlot->getX_INLINE(), pAdjacentPlot->getY_INLINE());
					if (!abInPart[iAdjacent])
					{
						abInPart[iAdjacent] = true;
						aiPart.push_back(iAdjacent);
					}
				}
			}
		}

		// The ways: a random walk that goes on from the last plot while it can (long winding corridors), back when it cannot
		aiStack.clear();
		iIndex = aiPart[kGame.getSorenRandNum((int)aiPart.size(), "Labyrinth start")];
		abVisited[iIndex] = true;
		aiStack.push_back(iIndex);
		while (!aiStack.empty())
		{
			iIndex = aiStack.back();
			pPlot = kMap.plotByIndexINLINE(iIndex);
			aiNext.clear();
			aiNextEdge.clear();
			for (iEdge = 0; iEdge < NUM_CARDINALDIRECTION_TYPES; iEdge++)
			{
				pAdjacentPlot = plotCardinalDirection(pPlot->getX_INLINE(), pPlot->getY_INLINE(), (CardinalDirectionTypes)iEdge);
				if (isLabyrinthPlot(pAdjacentPlot, getID()))
				{
					iAdjacent = kMap.plotNumINLINE(pAdjacentPlot->getX_INLINE(), pAdjacentPlot->getY_INLINE());
					if (!abVisited[iAdjacent])
					{
						aiNext.push_back(iAdjacent);
						aiNextEdge.push_back(iEdge);
					}
				}
			}
			if (aiNext.empty())
			{
				aiStack.pop_back();
				continue;
			}
			iPick = kGame.getSorenRandNum((int)aiNext.size(), "Labyrinth way");
			aiWays[iIndex] |= (1 << aiNextEdge[iPick]);
			aiWays[aiNext[iPick]] |= (1 << getOppositeCardinalDirection((CardinalDirectionTypes)aiNextEdge[iPick]));
			abVisited[aiNext[iPick]] = true;
			aiStack.push_back(aiNext[iPick]);
		}

		// The walls between the plots of the part (each edge once, from the plot with the lower index), and the outer edges
		aiLandEdges.clear();
		aiWaterEdges.clear();
		for (uiJ = 0; uiJ < aiPart.size(); uiJ++)
		{
			iIndex = aiPart[uiJ];
			pPlot = kMap.plotByIndexINLINE(iIndex);
			for (iEdge = 0; iEdge < NUM_CARDINALDIRECTION_TYPES; iEdge++)
			{
				pAdjacentPlot = plotCardinalDirection(pPlot->getX_INLINE(), pPlot->getY_INLINE(), (CardinalDirectionTypes)iEdge);
				if (pAdjacentPlot == NULL || !canDrawEdgeWall(pPlot, (CardinalDirectionTypes)iEdge))
				{
					continue;
				}
				if (isLabyrinthPlot(pAdjacentPlot, getID()))
				{
					iAdjacent = kMap.plotNumINLINE(pAdjacentPlot->getX_INLINE(), pAdjacentPlot->getY_INLINE());
					if (iIndex < iAdjacent && (aiWays[iIndex] & (1 << iEdge)) == 0)
					{
						if (kGame.getSorenRandNum(100, "Labyrinth open") >= iOpenPercent)
						{
							pPlot->setLabyrinthWall((CardinalDirectionTypes)iEdge, true);
							pAdjacentPlot->setLabyrinthWall(getOppositeCardinalDirection((CardinalDirectionTypes)iEdge), true);
							bWalls = true;
						}
					}
				}
				// Peaks need no wall
				else if (!pAdjacentPlot->isImpassable())
				{
					if (pAdjacentPlot->isWater())
					{
						aiWaterEdges.push_back(iIndex * NUM_CARDINALDIRECTION_TYPES + iEdge);
					}
					else
					{
						aiLandEdges.push_back(iIndex * NUM_CARDINALDIRECTION_TYPES + iEdge);
					}
				}
			}
		}

		if (iGateEdges > 0)
		{
			if (buildOuterWalls(aiLandEdges, iGateEdges))
			{
				bWalls = true;
			}
			if (buildOuterWalls(aiWaterEdges, iGateEdges))
			{
				bWalls = true;
			}
		}
	}

	return bWalls;
}


bool CvPlayer::hasLabyrinth() const
{
	CvMap& kMap = GC.getMapINLINE();
	CvPlot* pPlot;
	int iI;

	for (iI = 0; iI < kMap.numPlotsINLINE(); iI++)
	{
		pPlot = kMap.plotByIndexINLINE(iI);
		if (pPlot->hasLabyrinthWalls() && pPlot->getOwnerINLINE() == getID())
		{
			return true;
		}
	}
	return false;
}


void CvPlayer::clearLabyrinth()
{
	CvMap& kMap = GC.getMapINLINE();
	CvPlot* pPlot;
	int iI;
	int iEdge;

	for (iI = 0; iI < kMap.numPlotsINLINE(); iI++)
	{
		pPlot = kMap.plotByIndexINLINE(iI);
		if (pPlot->hasLabyrinthWalls() && pPlot->getOwnerINLINE() == getID())
		{
			// The walls of Borders/Wall stay
			for (iEdge = 0; iEdge < NUM_CARDINALDIRECTION_TYPES; iEdge++)
			{
				pPlot->setLabyrinthWall((CardinalDirectionTypes)iEdge, false);
			}
		}
	}
}


// --- Borders/Wall of the traits

// One edge of the wall in so many is a gate, the smallest number of the traits (0 only when none has gates). -1 without the wall
int CvPlayer::getBorderWallGateEdges() const
{
	int iGateEdges = -1;
	int iI;

	if (getLeaderType() == NO_LEADER)
	{
		return -1;
	}

	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);

		if (kTrait.isBorderWall() && (iGateEdges <= 0 || (kTrait.getBorderWallGateEdges() > 0 && kTrait.getBorderWallGateEdges() < iGateEdges)))
		{
			iGateEdges = kTrait.getBorderWallGateEdges();
		}
	}

	return iGateEdges;
}


bool CvPlayer::hasBorderWalls() const
{
	CvMap& kMap = GC.getMapINLINE();
	CvPlot* pPlot;
	int iI;

	for (iI = 0; iI < kMap.numPlotsINLINE(); iI++)
	{
		pPlot = kMap.plotByIndexINLINE(iI);
		if (pPlot->getBorderWalls() != 0 && pPlot->getOwnerINLINE() == getID())
		{
			return true;
		}
	}
	return false;
}


// A number for an edge that depends on its place alone, the same from both sides: it says where the gates are
static int getBorderWallHash(const CvPlot* pPlot, CardinalDirectionTypes eEdge)
{
	int iX = pPlot->getX_INLINE();
	int iY = pPlot->getY_INLINE();
	uint uiHash;

	if (eEdge == CARDINALDIRECTION_SOUTH || eEdge == CARDINALDIRECTION_WEST)
	{
		pPlot = plotCardinalDirection(iX, iY, eEdge);
		if (pPlot != NULL)
		{
			iX = pPlot->getX_INLINE();
			iY = pPlot->getY_INLINE();
			eEdge = getOppositeCardinalDirection(eEdge);
		}
	}

	uiHash = ((uint)iX * 73856093U) ^ ((uint)iY * 19349663U) ^ ((uint)eEdge * 83492791U);
	uiHash = (uiHash ^ (uiHash >> 13)) * 1274126177U;
	return (int)((uiHash >> 16) & 0x7fff);
}


// Borders/Wall of the traits: walls on the edges between the land of the player and the land of others or of nobody. None to water, to
// peaks and to the land of the team. One edge in iGateEdges stays open as a gate, at least one for each part of the land (its plots that
// touch across edges). The walls on edges that are no border any more go. Nothing happens without the trait, so the walls the player
// built with it stay. No random numbers: the result is the same whenever it is counted
void CvPlayer::updateBorderWalls()
{
	CvMap& kMap = GC.getMapINLINE();
	int iGateEdges = getBorderWallGateEdges();
	int iNumPlots = kMap.numPlotsINLINE();
	CvPlot* pPlot;
	CvPlot* pAdjacentPlot;
	bool bOldWalls = false;
	bool bNewWalls = false;
	bool bGate;
	int iAdjacent;
	int iFirstGate;
	int iFirstHash;
	int iHash;
	int iEdge;
	int iI;
	uint uiJ;

	if (iGateEdges < 0 || !isAlive() || isBarbarian())
	{
		return;
	}

	std::vector<bool> abInPart(iNumPlots, false);
	std::vector<int> aiWalls(iNumPlots, 0);
	std::vector<int> aiPart;

	for (iI = 0; iI < iNumPlots; iI++)
	{
		if (abInPart[iI] || !isLabyrinthPlot(kMap.plotByIndexINLINE(iI), getID()))
		{
			continue;
		}

		// A part of the land and its outer edges
		bGate = false;
		iFirstGate = -1;
		iFirstHash = MAX_INT;
		aiPart.clear();
		aiPart.push_back(iI);
		abInPart[iI] = true;
		for (uiJ = 0; uiJ < aiPart.size(); uiJ++)
		{
			pPlot = kMap.plotByIndexINLINE(aiPart[uiJ]);
			for (iEdge = 0; iEdge < NUM_CARDINALDIRECTION_TYPES; iEdge++)
			{
				pAdjacentPlot = plotCardinalDirection(pPlot->getX_INLINE(), pPlot->getY_INLINE(), (CardinalDirectionTypes)iEdge);
				if (pAdjacentPlot == NULL)
				{
					continue;
				}
				if (isLabyrinthPlot(pAdjacentPlot, getID()))
				{
					iAdjacent = kMap.plotNumINLINE(pAdjacentPlot->getX_INLINE(), pAdjacentPlot->getY_INLINE());
					if (!abInPart[iAdjacent])
					{
						abInPart[iAdjacent] = true;
						aiPart.push_back(iAdjacent);
					}
					continue;
				}
				if (pAdjacentPlot->isWater() || pAdjacentPlot->isImpassable() || pAdjacentPlot->getTeam() == getTeam())
				{
					continue;
				}
				// An edge no plot can draw is open
				if (!canDrawEdgeWall(pPlot, (CardinalDirectionTypes)iEdge))
				{
					bGate = true;
					continue;
				}

				iHash = getBorderWallHash(pPlot, (CardinalDirectionTypes)iEdge);
				if (iGateEdges > 0 && iHash % iGateEdges == 0)
				{
					bGate = true;
					continue;
				}
				if (iHash < iFirstHash)
				{
					iFirstHash = iHash;
					iFirstGate = aiPart[uiJ] * NUM_CARDINALDIRECTION_TYPES + iEdge;
				}
				aiWalls[aiPart[uiJ]] |= (1 << iEdge);
			}
		}

		if (iGateEdges > 0 && !bGate && iFirstGate != -1)
		{
			aiWalls[iFirstGate / NUM_CARDINALDIRECTION_TYPES] &= ~(1 << (iFirstGate % NUM_CARDINALDIRECTION_TYPES));
		}
	}

	for (iI = 0; iI < iNumPlots; iI++)
	{
		pPlot = kMap.plotByIndexINLINE(iI);
		if (pPlot->getOwnerINLINE() == getID())
		{
			bOldWalls = (bOldWalls || pPlot->getBorderWalls() != 0);
			bNewWalls = (bNewWalls || aiWalls[iI] != 0);
			pPlot->setBorderWalls(aiWalls[iI]);
		}
	}

	if (bNewWalls && !bOldWalls)
	{
		gDLL->getInterfaceIFace()->addMessage(getID(), false, GC.getEVENT_MESSAGE_TIME(), gDLL->getText("TXT_KEY_MISC_BORDER_WALL_BUILT"), "AS2D_DISCOVERBONUS", MESSAGE_TYPE_MINOR_EVENT, NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_HIGHLIGHT_TEXT"));
	}
}


// The help of a plot with a wall on one of its edges
void CvGameTextMgr::setPlotHelpEdgeWall(CvWStringBuffer& szString, CvPlot* pPlot)
{
	int iEdge;

	if (GC.getGameINLINE().getActiveTeam() == NO_TEAM || !pPlot->isRevealed(GC.getGameINLINE().getActiveTeam(), true))
	{
		return;
	}

	for (iEdge = 0; iEdge < NUM_CARDINALDIRECTION_TYPES; iEdge++)
	{
		if (hasWallOnEdge(pPlot, (CardinalDirectionTypes)iEdge))
		{
			szString.append(NEWLINE);
			szString.append(gDLL->getText("TXT_KEY_PLOT_EDGE_WALL"));
			return;
		}
	}
}
