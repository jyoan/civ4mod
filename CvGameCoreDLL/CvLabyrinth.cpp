// CvLabyrinth.cpp (added by this mod)
//
// The labyrinth: walls on the edges between plots. A plot keeps a bit for each of its four edges with a wall
// (CvPlot::m_iLabyrinthWalls, saved). A wall between two plots of the player is kept on both plots, a wall on the outer edge
// (to the land of others, to unowned land or to water) only on the plot of the player.
// Units of a team at war with the owner of the plot that keeps a wall cannot step across it (pathValid, and
// CvSelectionGroup::groupAttack for the direct attacks of the AI). Air units fly over. A diagonal step is blocked when a wall
// that blocks the unit stands on one of the four edges at its corner and neither way around the corner (two steps along the
// edges) is open, so that a line of walls cannot be crossed at a corner.
// The walls of a plot go when the plot changes owner (CvPlot::setOwner), all the walls of a player when its team is at peace
// with every civilization (CvTeam::setAtWar).
// CvPlayer::makeLabyrinth builds the walls (CvHookUtils.raiseLabyrinth calls it when a war is declared on the player). The
// game draws them with the walls of the Great Wall. Each edge and each corner tower is drawn by one plot
// (CvPlot::getEdgeWallPicture): the plot shows the bonus BONUS_EDGE_WALL_<parts> beside its improvement, or the improvement
// IMPROVEMENT_EDGEWALL_<parts> in its place when it shows a bonus (both only for the picture, bGraphicalOnly;
// CvPlot::getVisibleEdgeWallBonus). Each is one model of the whole picture in the middle of the plot
// (tools\make_edge_wall_nif.py): the game puts the model of a bonus without L-system art, or of an improvement the plot
// L-system cannot place, there. The improvements are not in the L-system: 31 names in its lists of improvements crashed
// the game (a buffer of about 1 KB in the exe).

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvGameAI.h"
#include "CvMap.h"
#include "CvPlot.h"
#include "CvPlayerAI.h"
#include "CvTeamAI.h"
#include "CvGameCoreUtils.h"
#include "CvDLLInterfaceIFaceBase.h"
#include "CvDLLEngineIFaceBase.h"

int CvPlot::getLabyrinthWalls() const
{
	return m_iLabyrinthWalls;
}


bool CvPlot::isLabyrinthWall(CardinalDirectionTypes eEdge) const
{
	return ((m_iLabyrinthWalls & (1 << eEdge)) != 0);
}


void CvPlot::setLabyrinthWall(CardinalDirectionTypes eEdge, bool bNewValue)
{
	if (isLabyrinthWall(eEdge) != bNewValue)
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
}


// The bit of the tower in CvPlot::getEdgeWallPicture, after the bits of the edges
#define EDGE_WALL_TOWER			(1 << NUM_CARDINALDIRECTION_TYPES)
#define NUM_EDGE_WALL_PICTURES	(EDGE_WALL_TOWER << 1)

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


// Each edge and each corner is drawn by one plot only: the models of two plots stand at the ground height of their middles, so
// the same tower or wall drawn by both would show twice, one above the other. A plot draws its north and west edges, its south
// and east edges only when the plot on the other side has no wall there (the outer walls of the labyrinth are on one side only),
// and the tower on its south west corner when one of the four edges that meet there has a wall, even with no wall of its own
int CvPlot::getEdgeWallPicture() const
{
	CvPlot* pWestPlot;
	CvPlot* pSouthPlot;
	CvPlot* pOtherPlot;
	int iPicture = 0;

	if (isLabyrinthWall(CARDINALDIRECTION_NORTH))
	{
		iPicture |= (1 << CARDINALDIRECTION_NORTH);
	}
	if (isLabyrinthWall(CARDINALDIRECTION_WEST))
	{
		iPicture |= (1 << CARDINALDIRECTION_WEST);
	}
	if (isLabyrinthWall(CARDINALDIRECTION_SOUTH))
	{
		pOtherPlot = plotCardinalDirection(getX_INLINE(), getY_INLINE(), CARDINALDIRECTION_SOUTH);
		if (pOtherPlot == NULL || !pOtherPlot->isLabyrinthWall(CARDINALDIRECTION_NORTH))
		{
			iPicture |= (1 << CARDINALDIRECTION_SOUTH);
		}
	}
	if (isLabyrinthWall(CARDINALDIRECTION_EAST))
	{
		pOtherPlot = plotCardinalDirection(getX_INLINE(), getY_INLINE(), CARDINALDIRECTION_EAST);
		if (pOtherPlot == NULL || !pOtherPlot->isLabyrinthWall(CARDINALDIRECTION_WEST))
		{
			iPicture |= (1 << CARDINALDIRECTION_EAST);
		}
	}

	pWestPlot = plotCardinalDirection(getX_INLINE(), getY_INLINE(), CARDINALDIRECTION_WEST);
	pSouthPlot = plotCardinalDirection(getX_INLINE(), getY_INLINE(), CARDINALDIRECTION_SOUTH);
	if (hasWallOnEdge(this, CARDINALDIRECTION_WEST) || hasWallOnEdge(this, CARDINALDIRECTION_SOUTH)
		|| hasWallOnEdge(pWestPlot, CARDINALDIRECTION_SOUTH) || hasWallOnEdge(pSouthPlot, CARDINALDIRECTION_WEST))
	{
		iPicture |= EDGE_WALL_TOWER;
	}

	return iPicture;
}


// The infos <szPrefix><parts> for each picture of CvPlot::getEdgeWallPicture in aiInfos (NUM_EDGE_WALL_PICTURES of them): the
// edges in the order north, east, south, west, then T for the tower (_N, _NESW, _NT, _T). -1 for none and for a picture the XML
// does not have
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
		if ((iPicture & EDGE_WALL_TOWER) != 0)
		{
			szType += "T";
		}
		aiInfos[iPicture] = GC.getInfoTypeForString(szType.c_str(), true);
	}
}


// The improvement IMPROVEMENT_EDGEWALL_<parts> and the bonus BONUS_EDGE_WALL_<parts> that draw the walls of the plot (only for
// the picture, bGraphicalOnly). NO_IMPROVEMENT and NO_BONUS when the plot draws no walls or the XML has no such infos. Looked up
// at the first call after the infos are loaded; the index of an info does not change while the game runs
ImprovementTypes CvPlot::getEdgeWallImprovement() const
{
	static int s_aiWall[NUM_EDGE_WALL_PICTURES];
	static bool s_bLoaded = false;

	if (!s_bLoaded)
	{
		findEdgeWallInfos("IMPROVEMENT_EDGEWALL_", s_aiWall);
		s_bLoaded = true;
	}

	return (ImprovementTypes)s_aiWall[getEdgeWallPicture()];
}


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
// On a plot where the active team sees no bonus, the walls are the bonus of the picture (CvPlot::getVisibleBonusState), so that
// the improvement still shows beside them; the plot L-system takes them for no bonus in the layout of the improvement
// (tools\make_plot_lsystem.ps1). Where it sees a bonus, they take the place of the improvement in the picture
// (CvPlot::getVisibleImprovementState): a bonus with no improvement shows with them, the improvement of an improved bonus does
// not. The plots the active team has not seen show no walls. A plot with no walls of its own may draw the tower of its corner
BonusTypes CvPlot::getVisibleEdgeWallBonus() const
{
	TeamTypes eActiveTeam = GC.getGameINLINE().getActiveTeam();

	if (eActiveTeam == NO_TEAM || !isRevealed(eActiveTeam, true) || getActiveVisibleBonusType() != NO_BONUS)
	{
		return NO_BONUS;
	}

	return getEdgeWallBonus();
}


ImprovementTypes CvPlot::getVisibleEdgeWallImprovement() const
{
	TeamTypes eActiveTeam = GC.getGameINLINE().getActiveTeam();

	if (eActiveTeam == NO_TEAM || !isRevealed(eActiveTeam, true) || getVisibleEdgeWallBonus() != NO_BONUS)
	{
		return NO_IMPROVEMENT;
	}

	return getEdgeWallImprovement();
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
// walls. Nothing when the player has walls already. Returns true if a wall was built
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
				if (pAdjacentPlot == NULL)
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
		if (pPlot->getLabyrinthWalls() != 0 && pPlot->getOwnerINLINE() == getID())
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

	for (iI = 0; iI < kMap.numPlotsINLINE(); iI++)
	{
		pPlot = kMap.plotByIndexINLINE(iI);
		if (pPlot->getLabyrinthWalls() != 0 && pPlot->getOwnerINLINE() == getID())
		{
			pPlot->clearLabyrinthWalls();
		}
	}
}
