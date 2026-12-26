#include "CvGameCoreDLL.h"
#include "CyPlayer.h"

//
// Python interface for CyPlayer, continued (added by Trait Workshop): CyPlayerInterface1.cpp and CyPlayerInterface2.cpp are at
// the limit of MSVC 7.1 (fatal error C1067: compiler limit : debug information module size exceeded), so the functions added
// later go here
//

void CyPlayerPythonInterface3(python::class_<CyPlayer>& x)
{
	OutputDebugString("Python Extension Module - CyPlayerPythonInterface3\n");

	x
		// Functions that set the mechanisms of the mod going. They change the game: call them where the code runs on every
		// computer of a multiplayer game (the hooks and the events), not from a screen
		.def("clearLabyrinth", &CyPlayer::clearLabyrinth, "void () - removes the walls on the plots of the player")
		.def("getBorderWallGateEdges", &CyPlayer::getBorderWallGateEdges, "int () - Borders/Wall of the traits: one edge in so many is a gate, 0 for none, -1 without the wall")
		.def("hasBorderWalls", &CyPlayer::hasBorderWalls, "bool () - a wall of Borders/Wall stands on the land of the player")
		.def("changeLeader", &CyPlayer::changeLeader, "void (int /*LeaderHeadTypes*/ eNewLeader) - a new leader with its traits, name and personality; game state, call it on every computer")
		.def("excommunicate", &CyPlayer::excommunicate, "void (int eVote, int eVoteSource) - the excommunication of the vote eVote of eVoteSource, without the vote: the tags of Excommunication of the vote give the effects; the player gets a message")
		.def("liftExcommunication", &CyPlayer::liftExcommunication, "bool () - ends the excommunication of this player at once (False if it was not excommunicated); the player gets a message")
		.def("startCrusade", &CyPlayer::startCrusade, "bool (int eVote, int eLeader, int eVoteSource, int eReligion, bool bAtWar, bool bDeclareWar, int iTurns, bool bCheckCooldown, string szMessageKey) - a crusade of the vote eVote (its tags of Crusade) against this player without a vote; the candidates are eLeader, the voting members of eVoteSource, the players with the state religion eReligion and with bAtWar the players at war with it (-1: none); with bDeclareWar they declare war; iTurns -1 for the turns of the vote; szMessageKey empty for the default message")
		.def("getCrusadeReligion", &CyPlayer::getCrusadeReligion, "int () - the religion of the crusade against this player (Crusade/bEndOnConversion), -1 if none")
		.def("endCrusade", &CyPlayer::endCrusade, "void () - ends the crusade against this player now; the cooldown of the vote starts")
		.def("lendLease", &CyPlayer::lendLease, "void (int ePlayer, int iUnitID) - lends the group of the unit to ePlayer as the button of Lend-Lease does, with the same checks")
		.def("changeLiberationAttitude", &CyPlayer::changeLiberationAttitude, "void (int ePlayer, int iChange) - changes the lasting attitude of this player toward ePlayer (getLiberationAttitude)")
		.def("gainBasicTraitsOf", &CyPlayer::gainBasicTraitsOf, "void (int ePlayer, bool bAll, string szMessageKey) - one (bAll false, at random) or all of the basic traits of the leader and the civilization of ePlayer that this player does not have, for good; the message szMessageKey has %s1 the leader and %s2 the trait")
		.def("setIndependenceMaster", &CyPlayer::setIndependenceMaster, "bool (int eMaster, int iPeacePercent, int iCityPercent, int iEliminatePercent) - eMaster, the master of this vassal, becomes the master of the war of independence (as FoundingOverlord); the golden ages in percent of the normal length, -1 for the values of the trait with FoundingOverlord")
		.def("declareIndependence", &CyPlayer::declareIndependence, "bool () - the vassal declares the war of independence on its master now")

		.def("getDebtLimit", &CyPlayer::getDebtLimit, "int () - how far the treasury can go below 0 at the end of a turn without a strike (iDebtTurns of the traits)")
		.def("getNonAggressionTurns", &CyPlayer::getNonAggressionTurns, "int (int ePlayer) - the turns of a non-aggression pact made now between the two players (iNonAggressionTurns of the traits of either, scaled by the game speed), 0 if neither has the trait")
		.def("canProvokeWar", &CyPlayer::canProvokeWar, "bool (int eTarget) - if the player can make the AI eTarget declare war on it now (ProvokeWar of the traits)")
		.def("provokeWar", &CyPlayer::provokeWar, "void (int eTarget) - the AI eTarget declares war on the player if canProvokeWar allows it")
		.def("getProvokeWarOptionKey", &CyPlayer::getProvokeWarOptionKey, "wstring () - the text key of the option of the talk for ProvokeWar")
		.def("getHireWarPriceModifier", &CyPlayer::getHireWarPriceModifier, "int () - % to the price of the wars that AIs declare for the player in deals (HireWar of the traits)")
		.def("getHireWarCitiesLeft", &CyPlayer::getHireWarCitiesLeft, "int (int (TeamTypes) eHired, int (TeamTypes) eTarget) - the cities that still go to the player from the war it hired eHired for (HireWar of the traits): 0 without a contract, -1 for all")
		.def("canMarry", &CyPlayer::canMarry, "bool (int (PlayerTypes) ePlayer) - the two can make a marriage in the trade screen now (Marriage of the traits)")
		.def("isMarried", &CyPlayer::isMarried, "bool (int (PlayerTypes) ePlayer) - there is a marriage between the two (Marriage of the traits)")
		.def("getMarriageTurns", &CyPlayer::getMarriageTurns, "int (int (PlayerTypes) ePlayer) - the turns left of the marriage of the two, or of one that they make now; 0 if there can be none")
		.def("getFarthestVoyage", &CyPlayer::getFarthestVoyage, "int () - how far a ship of the player has been from the capital, in % of the largest distance on the map (PyOnFarthestVoyage of the traits); 0 while no trait has the event")
		.def("getTributePaymentsLeft", &CyPlayer::getTributePaymentsLeft, "int (int (PlayerTypes) ePayer) - how often ePayer still pays a tribute to the player (PeaceTribute of the traits), 0 for none")
		.def("getTributeTurnsLeft", &CyPlayer::getTributeTurnsLeft, "int (int (PlayerTypes) ePayer) - the turns until the next payment of ePayer, 0 without a tribute")
		.def("getTributeWarSuccessLeft", &CyPlayer::getTributeWarSuccessLeft, "int (int (TeamTypes) eTeam) - the war success missing for a tribute if there was peace with eTeam now, 0: enough, -1: no war or no trait")
		.def("hasJustWarTrait", &CyPlayer::hasJustWarTrait, "bool () - a trait of the player has JustWar")
		.def("getJustWarCauses", &CyPlayer::getJustWarCauses, "int (int (TeamTypes) eTeam) - the causes against eTeam now, also before a war: 1 defense, 2 recovery, 4 punishment, added up")
		.def("isJustWar", &CyPlayer::isJustWar, "bool (int (TeamTypes) eTeam) - the war with eTeam that goes on is just")
		.def("getJustWarCombatPercent", &CyPlayer::getJustWarCombatPercent, "int (int (TeamTypes) eTeam) - the combat % of the promotions of the traits against eTeam in a war of now")
		.def("getJustWarCausesText", &CyPlayer::getJustWarCausesText, "wstring (int (TeamTypes) eTeam) - the causes against eTeam now, empty without one")
		.def("getNumTimeZones", &CyPlayer::getNumTimeZones, "int () - how many time zones the map has for the player (TimeZones of the traits), 0 without the tag")
		.def("getTimeZone", &CyPlayer::getTimeZone, "int (int iX) - the time zone of the plots with this x, from 0 in the west; -1 without the tag")
		.def("isCityTimeZone", &CyPlayer::isCityTimeZone, "bool (int iZone) - the player has a city in the time zone")
		.def("isSeaTimeZone", &CyPlayer::isSeaTimeZone, "bool (int iZone) - the zone has less land than TimeZones/iSeaZoneLand")
		.def("isTimeZoneHeld", &CyPlayer::isTimeZoneHeld, "bool (int iZone) - the zone counts: a city, or a sea zone sailed")
		.def("getNumCityTimeZones", &CyPlayer::getNumCityTimeZones, "int () - the time zones with a city of the player")
		.def("getTimeZoneRecord", &CyPlayer::getTimeZoneRecord, "int () - the most time zones the player has had (PyOnTimeZones of the traits); 0 while no trait has the event")
		.def("isFoundInOcean", &CyPlayer::isFoundInOcean, "bool () - settlers found cities in the ocean, on an island that rises for them (SeaCities of the traits)")
		.def("isNoInlandCities", &CyPlayer::isNoInlandCities, "bool () - no new cities on land without a coast of an ocean (SeaCities of the traits)")
		.def("getUnionPlayer", &CyPlayer::getUnionPlayer, "int (PlayerTypes) () - the other civilization of a personal union (PersonalUnion of the traits), or -1")
		.def("isUnionHead", &CyPlayer::isUnionHead, "bool () - the player whose trait made the personal union")
		.def("isUnionHuman", &CyPlayer::isUnionHuman, "bool () - a human plays both civilizations of the personal union")
		.def("isUnionLinked", &CyPlayer::isUnionLinked, "bool () - a trade network connects the two capitals of the personal union")
		.def("getUnionBonus", &CyPlayer::getUnionBonus, "int (int (BonusTypes) eBonus) - how many of the resource the player has from the other civilization of the personal union")
		.def("isReexport", &CyPlayer::isReexport, "bool () - the player can trade imported resources away (Deals/bReexport of the traits)")
		.def("getBuildingProductionCost", &CyPlayer::getBuildingProductionCost, "int (int (BuildingTypes) eBuilding) - the cost in the XML for this player, with BuildingCosts of its traits; -1 if it cannot be constructed")
		.def("getSmuggledBonus", &CyPlayer::getSmuggledBonus, "int (int (BonusTypes) eBonus) - the number of the resource brought home by the missions with SmuggleBonuses")
		.def("getProductionTransferPercent", &CyPlayer::getProductionTransferPercent, "int (int /*ProcessTypes*/ iProcess) - the % of the production that a city sends with the process now (added by Trait Workshop)")
		.def("isProcessTraitAllowed", &CyPlayer::isProcessTraitAllowed, "bool (int /*ProcessTypes*/ iProcess) - PrereqOrTraits of the process (added by Trait Workshop)")
		.def("isLearnFromVassals", &CyPlayer::isLearnFromVassals, "bool () - learns the uniques of the civilizations that become vassals too (traits, added by Trait Workshop)")
		.def("isStackUniques", &CyPlayer::isStackUniques, "bool () - the learned uniques stand beside the others of their class (traits, added by Trait Workshop)")
		.def("getNumTrainableUnits", &CyPlayer::getNumTrainableUnits, "int () - the unit classes and the learned units beside them (added by Trait Workshop)")
		.def("getTrainableUnit", &CyPlayer::getTrainableUnit, "int (int iIndex) - the unit of the class (as getCivilizationUnit), after the classes the learned units beside them; can be -1 (added by Trait Workshop)")
		.def("getNumConstructableBuildings", &CyPlayer::getNumConstructableBuildings, "int () - the building classes and the learned buildings beside them (added by Trait Workshop)")
		.def("getConstructableBuilding", &CyPlayer::getConstructableBuilding, "int (int iIndex) - the building of the class (as getCivilizationBuilding), after the classes the learned buildings beside them; can be -1 (added by Trait Workshop)")
		.def("getProjectsCreated", &CyPlayer::getProjectsCreated, "int (int eProject) - times that the cities of the player have completed the project (added by Trait Workshop)")
		.def("getProjectStock", &CyPlayer::getProjectStock, "int (int eProject) - times that the player can still create the project, -1 without iStockPerEra (added by Trait Workshop)")
		.def("isNoStateReligion", &CyPlayer::isNoStateReligion, "bool () - a trait keeps the player from having a state religion (added by Trait Workshop)")
		.def("getRuleValue", &CyPlayer::getRuleValue, "int (string szDefineName) - a constant of GlobalDefines.xml with the RuleChanges of the traits of the player, e.g. CITY_HEAL_RATE (added by Trait Workshop)")
		.def("canReplicateWonder", &CyPlayer::canReplicateWonder, "bool (int /*BuildingClassTypes*/ eBuildingClass) - the player can build the world wonder of another civilization once more (WonderReplica of the traits, added by Trait Workshop)")
		.def("isWonderReplica", &CyPlayer::isWonderReplica, "bool (int /*BuildingTypes*/ eBuilding) - the building of the player would be such a copy now (added by Trait Workshop)")
		.def("isSplitSameArea", &CyPlayer::isSplitSameArea, "bool () - can grant independence to a city it chooses (SplitEmpire of the traits, added by Trait Workshop)")
		.def("isSplitColonyArea", &CyPlayer::isSplitColonyArea, "bool () - can have several colonies on one landmass (SplitEmpire of the traits, added by Trait Workshop)")
		.def("getSplitMaxColonies", &CyPlayer::getSplitMaxColonies, "int () - the most colonies at the same time, -1 for no limit (SplitEmpire of the traits, added by Trait Workshop)")
		.def("getNumColonies", &CyPlayer::getNumColonies, "int () - the living civilizations that came out of this one and are its vassals (added by Trait Workshop)")
		.def("canSplitCity", &CyPlayer::canSplitCity, "bool (CyCity* pCity) - can grant independence to the city, with SplitEmpire/bSameArea of the traits (added by Trait Workshop)")
		.def("splitEmpireCity", &CyPlayer::splitEmpireCity, "bool (CyCity* pCity) - grants independence to the city and the cities around it, when canSplitCity (added by Trait Workshop)")
		.def("getLastStateReligion", &CyPlayer::getLastStateReligion, "int () - the state religion, also while the civics or a trait keep it from having an effect; -1 if none (added by Trait Workshop)")
		.def("getMasterHappiness", &CyPlayer::getMasterHappiness, "int () - the happiness of every city from the masters (MultipleMasters of the traits, added by Trait Workshop)")
		.def("getMasterHealth", &CyPlayer::getMasterHealth, "int () - the health of every city from the masters (MultipleMasters of the traits, added by Trait Workshop)")
		.def("getMasterTradeCommerce", &CyPlayer::getMasterTradeCommerce, "int () - the commerce of the capital from the foreign trade of the masters (MultipleMasters of the traits, added by Trait Workshop)")
		;
}
