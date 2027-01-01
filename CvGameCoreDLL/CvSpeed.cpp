// CvSpeed.cpp (added by Trait Workshop)
//
// Shorter turns of the computer players, without any change of what happens in the game.
//
// From FastBtS(Mikado_ex) v3, with thanks for the permission. Changed for the rules of this mod. What Mikado_ex
// says about it: the repeated update, the check before an upgrade and the index of the units were written by Mikado_ex after the
// description of Sloptimized SDK (https://github.com/cmdupuis3/beyond-the-sword-sdk), without code of it.
//   CvGame::update, isNextUpdateReady: the exe waits between two calls of update. While a computer player moves there is nothing to
//     wait for, so the next updates run right away
//   getPathValidFrom: the part of pathValid that depends on the plot the group leaves is worked out once for its 8 neighbours
//   CvUnit::getUpgradeUnits: the AI weighs only the unit types that a unit can be upgraded to
//   CvPlot::isEnemyUnitNear: how many units each player has in each block of 8 x 8 plots, so that AI_getPlotDanger looks at the units
//     only where there can be an enemy
//   findDefineEntry: where a value of GlobalDefines was found the last time (CvGlobals::getDefineINT)
//   getRouteBuilds (not from FastBtS): the builds that make a route, for CvPlayer::getBestRoute, which the search for the path of a route
//     asks at every plot
//   isValidListIndex: no speed; a wrong name in a list of the XML is skipped with a line in xml.log instead of overwriting memory
// Left out: the units of a group that move alike count once (the tags of this mod add too many things the moves depend on).

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvGameAI.h"
#include "CvTeamAI.h"
#include "CvPlayerAI.h"
#include "CvMap.h"
#include "CvPlot.h"
#include "CvUnit.h"
#include "CvSelectionGroup.h"
#include "CvInfos.h"
#include "CvGameCoreUtils.h"
#include "FAStarNode.h"
#include "FVariableSystem.h"
#include "CvDLLUtilityIFaceBase.h"
#include "CvDLLInterfaceIFaceBase.h"
#include "CvDLLFAStarIFaceBase.h"

// --- The update of the game

// Milliseconds of update() without a return to the exe, which keeps the window alive
#define MAX_UPDATE_MILLISECONDS (1000)

// The update of BtS is updateOnce. Always back to the exe after the start of a game turn: the exe saves the game then
void CvGame::update()
{
	DWORD dwStart = timeGetTime();
	int iGameTurn = getGameTurn();

	do
	{
		updateOnce();
	}
	while (getGameTurn() == iGameTurn && isNextUpdateReady() && timeGetTime() - dwStart < MAX_UPDATE_MILLISECONDS);
}

// Whether the next update would only go on with the turn of a computer player, or start the next game turn, in a single player game
bool CvGame::isNextUpdateReady() const
{
	PlayerTypes eActive = NO_PLAYER;
	int iI;

	if (isGameMultiPlayer() || isMPOption(MPOPTION_SIMULTANEOUS_TURNS) || getGameState() != GAMESTATE_ON || isPaused())
	{
		return false;
	}

	if (gDLL->GetWorldBuilderMode() || gDLL->isDiplomacy() || gDLL->getInterfaceIFace()->isInAdvancedStart())
	{
		return false;
	}

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).isTurnActive())
		{
			if (eActive != NO_PLAYER)
			{
				return false;
			}
			eActive = (PlayerTypes)iI;
		}
	}

	return (eActive == NO_PLAYER || (!GET_PLAYER(eActive).isHuman() && !GET_PLAYER(eActive).hasBusyUnit()));
}

// --- The path finder

// The last answer of pathValidFrom. Forgotten at the start of every search (resetPathValid), so it never outlives a change of the game
static FAStar* s_pPathValidFinder = NULL;
static const void* s_pPathValidGroup = NULL;
static int s_iPathValidX = -1;
static int s_iPathValidY = -1;
static int s_iPathValidData1 = -1;
static int s_iPathValidData2 = -1;
static int s_iPathValidResult = FALSE;

void resetPathValid()
{
	s_pPathValidFinder = NULL;
}

// pathValidFrom for the path finder of the groups, which asks for each of the 8 neighbours of the plot it leaves
int getPathValidFrom(FAStarNode* parent, CvPlot* pFromPlot, CvSelectionGroup* pSelectionGroup, FAStar* finder)
{
	if (finder != &GC.getPathFinder())
	{
		return pathValidFrom(parent, pFromPlot, pSelectionGroup, finder);
	}

	if (s_pPathValidFinder != finder || s_pPathValidGroup != pSelectionGroup || s_iPathValidX != parent->m_iX || s_iPathValidY != parent->m_iY || s_iPathValidData1 != parent->m_iData1 || s_iPathValidData2 != parent->m_iData2)
	{
		s_iPathValidResult = pathValidFrom(parent, pFromPlot, pSelectionGroup, finder);
		s_pPathValidFinder = finder;
		s_pPathValidGroup = pSelectionGroup;
		s_iPathValidX = parent->m_iX;
		s_iPathValidY = parent->m_iY;
		s_iPathValidData1 = parent->m_iData1;
		s_iPathValidData2 = parent->m_iData2;
	}

	return s_iPathValidResult;
}

// --- The upgrades

// The unit types CvUnit::canUpgrade can say yes to for this unit, by number: those of the classes upgradeAvailable finds, if they are
// units of the player. All the unit types while the strategy of the AI for this turn is not known: AI_unitValue can be what works it
// out, so leaving out its calls would do that later
void CvUnit::getUpgradeUnits(std::vector<UnitTypes>& aeUnits) const
{
	const CvPlayerAI& kPlayer = GET_PLAYER(getOwnerINLINE());
	bool bAll = !kPlayer.AI_isStrategyHashCached();
	std::vector<bool> abClasses(GC.getNumUnitClassInfos(), false);
	std::vector<UnitTypes> aeOpen(1, getUnitType());
	int iI;

	while (!bAll && !aeOpen.empty())
	{
		const CvUnitInfo& kUnit = GC.getUnitInfo(aeOpen.back());
		aeOpen.pop_back();
		for (iI = 0; iI < GC.getNumUnitClassInfos(); iI++)
		{
			if (!abClasses[iI] && kUnit.getUpgradeUnitClass(iI))
			{
				abClasses[iI] = true;
				if (kPlayer.getCivilizationUnit(iI) != NO_UNIT)
				{
					aeOpen.push_back((UnitTypes)kPlayer.getCivilizationUnit(iI));
				}
			}
		}
	}

	aeUnits.clear();
	for (iI = 0; iI < GC.getNumUnitInfos(); iI++)
	{
		if (bAll || (abClasses[GC.getUnitInfo((UnitTypes)iI).getUnitClassType()] && kPlayer.isCivilizationUnit((UnitTypes)iI)))
		{
			aeUnits.push_back((UnitTypes)iI);
		}
	}
}

// --- The index of the units

// The units of every player in each block of 8 x 8 plots, and in a slot of their own the units that can be hostile to everybody, which
// do not follow the wars of their owner (isUnitIndexHostile). Made when it is first asked for, and kept up to date by addUnit and
// removeUnit. Forgotten with the map (CvMap::reset) and when a unit begins or ends to hide its nationality
#define UNIT_INDEX_SHIFT (3)
#define UNIT_INDEX_SLOTS (MAX_PLAYERS + 1)
static std::vector<int> s_aiUnitIndex;

static int getUnitIndexBlocks(int iPlots)
{
	return ((iPlots + (1 << UNIT_INDEX_SHIFT) - 1) >> UNIT_INDEX_SHIFT);
}

static int* getUnitIndexBlock(int iX, int iY)
{
	return &s_aiUnitIndex[((iY >> UNIT_INDEX_SHIFT) * getUnitIndexBlocks(GC.getMapINLINE().getGridWidthINLINE()) + (iX >> UNIT_INDEX_SHIFT)) * UNIT_INDEX_SLOTS];
}

// Whether CvUnit::isAlwaysHostile can be true for the unit on some plot, in some game: what depends on the plot, the transport and
// the votes is left out, so that the answer changes only with the promotions
bool CvUnit::isUnitIndexHostile() const
{
	return (m_pUnitInfo->isAlwaysHostile() || m_pUnitInfo->isHiddenNationality() || m_iHiddenNationalityCount > 0);
}

void CvPlot::changeUnitIndex(const CvUnit* pUnit, int iChange) const
{
	if (!s_aiUnitIndex.empty())
	{
		getUnitIndexBlock(getX_INLINE(), getY_INLINE())[pUnit->isUnitIndexHostile() ? MAX_PLAYERS : pUnit->getOwnerINLINE()] += iChange;
	}
}

void CvPlot::resetUnitIndex()
{
	s_aiUnitIndex.clear();
}

// False only if no unit up to iRange plots away (as a square) can be an enemy of eTeam
bool CvPlot::isEnemyUnitNear(int iRange, TeamTypes eTeam) const
{
	const CvMap& kMap = GC.getMapINLINE();
	bool abEnemy[UNIT_INDEX_SLOTS];
	int iLastX, iLastY;
	int iX, iY;
	int iDX, iDY;
	int iI;

	if (s_aiUnitIndex.empty())
	{
		s_aiUnitIndex.resize(getUnitIndexBlocks(kMap.getGridWidthINLINE()) * getUnitIndexBlocks(kMap.getGridHeightINLINE()) * UNIT_INDEX_SLOTS, 0);

		for (iI = 0; iI < kMap.numPlotsINLINE(); iI++)
		{
			const CvPlot* pLoopPlot = kMap.plotByIndexINLINE(iI);
			CLLNode<IDInfo>* pUnitNode = pLoopPlot->headUnitNode();
			while (pUnitNode != NULL)
			{
				pLoopPlot->changeUnitIndex(::getUnit(pUnitNode->m_data), 1);
				pUnitNode = pLoopPlot->nextUnitNode(pUnitNode);
			}
		}
	}

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		abEnemy[iI] = atWar(GET_PLAYER((PlayerTypes)iI).getTeam(), eTeam);
	}
	abEnemy[MAX_PLAYERS] = true;

	iLastY = -1;
	for (iDY = -iRange; iDY <= iRange; iDY++)
	{
		iY = coordRange(getY_INLINE() + iDY, kMap.getGridHeightINLINE(), kMap.isWrapYINLINE());
		if (iY < 0 || iY >= kMap.getGridHeightINLINE() || (iY >> UNIT_INDEX_SHIFT) == iLastY)
		{
			continue;
		}
		iLastY = (iY >> UNIT_INDEX_SHIFT);

		iLastX = -1;
		for (iDX = -iRange; iDX <= iRange; iDX++)
		{
			iX = coordRange(getX_INLINE() + iDX, kMap.getGridWidthINLINE(), kMap.isWrapXINLINE());
			if (iX < 0 || iX >= kMap.getGridWidthINLINE() || (iX >> UNIT_INDEX_SHIFT) == iLastX)
			{
				continue;
			}
			iLastX = (iX >> UNIT_INDEX_SHIFT);

			const int* aiBlock = getUnitIndexBlock(iX, iY);
			for (iI = 0; iI < UNIT_INDEX_SLOTS; iI++)
			{
				if (aiBlock[iI] > 0 && abEnemy[iI])
				{
					return true;
				}
			}
		}
	}

	return false;
}

// --- GlobalDefines

// getDefineINT gets the same string literals over and over: where each name was found, by the address of the literal. An entry stays in
// its place when its value changes. They go away only when the variable system is emptied (resetDefineEntries)
#define NUM_DEFINE_ENTRIES (4096)
static const FVariableHash::value_type* s_apDefineEntries[NUM_DEFINE_ENTRIES];

const FVariableHash::value_type* findDefineEntry(const char* szName)
{
	const FVariableHash::value_type*& pEntry = s_apDefineEntries[(((unsigned int)szName) >> 2) % NUM_DEFINE_ENTRIES];

	if (pEntry == NULL || strcmp(pEntry->first.c_str(), szName) != 0)
	{
		pEntry = GC.getDefinesVarSystem()->GetEntry(szName);
	}

	return pEntry;
}

void resetDefineEntries()
{
	memset(s_apDefineEntries, 0, sizeof(s_apDefineEntries));
}

// --- The builds that make a route

// In the order of the XML. The infos do not change after the start: the list is made once. Not a vector in the declaration: one more
// template in CvGameCoreUtils.h is over the limit of the compiler for CyInfoInterface3.cpp (C1204)
const BuildTypes* getRouteBuilds(int& iNumBuilds)
{
	static std::vector<BuildTypes> aeBuilds;
	static int iNumInfos = 0;
	int iI;

	if (iNumInfos != GC.getNumBuildInfos())
	{
		iNumInfos = GC.getNumBuildInfos();
		aeBuilds.clear();
		for (iI = 0; iI < iNumInfos; iI++)
		{
			if (GC.getBuildInfo((BuildTypes)iI).getRoute() != NO_ROUTE)
			{
				aeBuilds.push_back((BuildTypes)iI);
			}
		}
	}

	iNumBuilds = (int)aeBuilds.size();
	return (aeBuilds.empty() ? NULL : &aeBuilds[0]);
}

// --- The lists of the XML

// A name of another kind (a unit class in a list of specialists) can have a number past the end of the list
bool isValidListIndex(int iIndex, int iLength, const TCHAR* szType)
{
	if (iIndex >= iLength)
	{
		gDLL->logMsg("xml.log", CvString::format("%s does not belong in this list, entry skipped. Current XML file is: %s\n", szType, GC.getCurrentXMLFile().GetCString()).c_str());
		return false;
	}

	return (iIndex != -1);
}
