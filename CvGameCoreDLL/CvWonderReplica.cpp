// CvWonderReplica.cpp (added by Trait Workshop)
//
// WonderReplica of the traits: a world wonder that stands in a city of another civilization can be built once more by the player.
// The game counts a world wonder when it is built (CvGame::getBuildingClassCreatedCount), and BtS stops every other city then.
// isWorldWonderMaxedOut opens this limit for the player with the trait, one copy of each wonder and one city at a time; the rest of
// the rules (technology, terrain, wonders per city) stay. The copy is a building like the first one and has all of its effects.
// The AI builds copies through the same rules (CvPlayer::canConstruct) and sees their higher cost.

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvGameAI.h"
#include "CvTeamAI.h"
#include "CvPlayerAI.h"
#include "CvCity.h"
#include "CvGameCoreUtils.h"
#include "CvInfos.h"

// WonderReplica/bDefeatedOnly: only the wonders of defeated civilizations, when every trait with WonderReplica asks for it
bool CvPlayer::isWonderReplicaDefeatedOnly() const
{
	const std::vector<TraitTypes>& aeTraits = getHeldTraits();
	uint iI;

	for (iI = 0; iI < aeTraits.size(); iI++)
	{
		const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);
		if (kTrait.isWonderReplica() && !kTrait.isWonderReplicaDefeatedOnly())
		{
			return false;
		}
	}

	return true;
}

// Defeated by this player: a vassal of its team, or a city of ePlayer is now a city of this player
bool CvPlayer::hasDefeatedPlayer(PlayerTypes ePlayer) const
{
	CvCity* pLoopCity;
	int iLoop;

	if (GET_TEAM(GET_PLAYER(ePlayer).getTeam()).isVassal(getTeam()))
	{
		return true;
	}

	for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
	{
		if (pLoopCity->getOriginalOwner() == ePlayer || pLoopCity->getPreviousOwner() == ePlayer)
		{
			return true;
		}
	}

	return false;
}

// The world wonder stands in a city of another player that this team has seen, and this player has none. Not for the buildings of
// the votes (the Apostolic Palace, the United Nations): the game has one of each
bool CvPlayer::canReplicateWonder(BuildingClassTypes eBuildingClass) const
{
	CvCity* pLoopCity;
	int iLoop;
	int iI;

	if (!hasTraitFlag(&CvTraitInfo::isWonderReplica) || !isWorldWonderClass(eBuildingClass) || getBuildingClassCount(eBuildingClass) > 0)
	{
		return false;
	}

	BuildingTypes eBuilding = (BuildingTypes)getCivilizationBuilding(eBuildingClass);

	if (eBuilding == NO_BUILDING || GC.getBuildingInfo(eBuilding).getVoteSourceType() != NO_VOTESOURCE)
	{
		return false;
	}

	bool bDefeatedOnly = isWonderReplicaDefeatedOnly();

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		const CvPlayer& kLoopPlayer = GET_PLAYER((PlayerTypes)iI);

		if (iI == getID() || !kLoopPlayer.isAlive() || kLoopPlayer.getBuildingClassCount(eBuildingClass) <= 0)
		{
			continue;
		}

		if (bDefeatedOnly && !hasDefeatedPlayer((PlayerTypes)iI))
		{
			continue;
		}

		for (pLoopCity = kLoopPlayer.firstCity(&iLoop); pLoopCity != NULL; pLoopCity = kLoopPlayer.nextCity(&iLoop))
		{
			if (pLoopCity->hasBuildingOfClass(eBuildingClass) && pLoopCity->isRevealed(getTeam(), false))
			{
				return true;
			}
		}
	}

	return false;
}

// The limit of the world wonders (CvGame::isBuildingClassMaxedOut), without the ones this player can build once more. iMaking: how
// many other cities of the team are building it, only one can
bool CvPlayer::isWorldWonderMaxedOut(BuildingClassTypes eBuildingClass, int iMaking) const
{
	if (!GC.getGameINLINE().isBuildingClassMaxedOut(eBuildingClass, iMaking))
	{
		return false;
	}

	return (iMaking > 0 || !canReplicateWonder(eBuildingClass));
}

// The building of this player would be a copy of a wonder of another civilization
bool CvPlayer::isWonderReplica(BuildingTypes eBuilding) const
{
	BuildingClassTypes eBuildingClass = (BuildingClassTypes)GC.getBuildingInfo(eBuilding).getBuildingClassType();

	return (GC.getGameINLINE().isBuildingClassMaxedOut(eBuildingClass) && canReplicateWonder(eBuildingClass));
}

// WonderReplica/iCostModifier: the production cost % of the copy, 0 when the building is none
int CvPlayer::getWonderReplicaCostModifier(BuildingTypes eBuilding) const
{
	int iModifier = sumTraitValues(&CvTraitInfo::getWonderReplicaCostModifier);

	if (iModifier == 0 || !isWonderReplica(eBuilding))
	{
		return 0;
	}

	return iModifier;
}
