# Trait tags: rules

Tags this mod adds to `TraitInfo` in `CIV4TraitInfos.xml` (the schema is `CIV4CivilizationsSchema.xml`) about civics, technology, obsolescence, unique units, hurrying, random events and some rules of the game. Every tag is optional and a tag you leave out is 0, false, or an empty list. Write the tags in the order of the schema. The common rules of the trait chapters (the values of all the traits are added up) are the same as in `trait-economy.md`. Python hooks and `ConditionalFreeTraits` are in `trait-hooks.md`, and diplomacy is in `trait-diplomacy.md`.

## Civics

A trait that forbids civics is written in the civics: [DisableTraits](improvement-civic.md#civicinfodisabletraits). (`ForbiddenCivics` of v1.0, written in the trait, was removed in v3.)

### TraitInfo/NoAnarchyCivics

- Value: a list of `<CivicType>`. Optional.
- A player who has the trait does not go into anarchy when changing to these civics: the `iAnarchyLength` of the civic is not added, and the change of the option is not counted (the base length and the part by the number of cities).
- If other civics are changed at the same time, the anarchy is only for them. A change of an option is not counted only when all the civics newly adopted in that option are in this list (a change that only drops a civic in an extra slot is counted).
- The anarchy length shown on the civics screen and the AI's decisions use the same rule.
- The text of the trait shows "Civics that can be changed without anarchy: Emancipation", and the text of the civic shows the traits (as for `NoTechCivics`).
- Python: `CvTraitInfo.isNoAnarchyCivic(i)`, `CyPlayer.isNoAnarchyCivic(eCivic)`.

### TraitInfo/CivicOptionExtraSlots

- Value: a list of `<CivicOptionExtraSlot>`, each with `<CivicOptionType>` and `<iExtraSlots>`. Optional.
- The player can adopt `1 + iExtraSlots` civics of that option at the same time (the sum of the traits; the most is `MAX_CIVIC_SLOTS`, 3). An option that is not written stays at 1.
- **Rules:** the same civic cannot be in two slots. The second and later slots may be empty (just after the trait is gained during the game they are empty). The upkeep is paid for each civic. Anarchy: when the set of civics of an option changes, it counts as a change of 1 option (only swapping the slots is not a change), and for each civic that was not adopted before, the `iAnarchyLength` of that civic is added. While a resolution forces the option, only slot 0 is used (the other slots are empty).
- If the player loses the trait, the civics of the slots that are gone are removed without anarchy (if a change of civics makes the player lose the trait of a `PrereqCivic`, the slots that were chosen in the same revolution are removed too).
- Diplomatic demands to change a civic, the popup after a technology, the AI, espionage and `setCivics` of Python put a civic in slot 0 if it is not already in some slot (if `setCivics` names a civic that is in the second slot, it is moved to slot 0 and the civic in slot 0 is removed). The AI does not use the second and later slots.
- **Screen:** an option with 2 or more slots shows "(2)" in its heading; click a civic to add or remove it (the last one cannot be removed; if the slots are full, the last slot is replaced). The help text shows the anarchy and the upkeep for the click.
- Python: `CyPlayer.getNumCivicSlots(eOption)`, `getCivicSlot(eOption, iSlot)`, `getMaxCivicSlots()`. The Python functions `getCivicAnarchyLength`, `getCivicUpkeep` and `sendUpdateCivics` take a list of all the slots (a list with one entry for each option leaves the other slots as they are). An older saved game has empty second and later slots.

```xml
<CivicOptionExtraSlots>
	<CivicOptionExtraSlot>
		<CivicOptionType>CIVICOPTION_LEGAL</CivicOptionType>
		<iExtraSlots>1</iExtraSlots>
	</CivicOptionExtraSlot>
</CivicOptionExtraSlots>
```

### TraitInfo/CivicRules

- A node with true/false rules that a civic gives to the whole civilization. The names are the same as in `CIV4CivicInfos.xml`. A rule is on if the civic or the trait has it (if both have it, losing one does not turn it off). The texts are those of the civic.

| Tag | Meaning |
|---|---|
| `bNoForeignTrade` | No trade routes with foreign cities. |
| `bNoCorporations` | Corporations have no effect. |
| `bNoForeignCorporations` | Foreign corporations have no effect. |
| `bNoNonStateReligionSpread` | Religions other than the state religion do not spread. |
| `bStateReligion` | The player can have a state religion. In the base game Paganism, Organized Religion, Theocracy and Pacifism allow a state religion, and only Free Religion does not; use this tag to give a state religion even with Free Religion. The text is "Can adopt a state religion". |

- If the player loses a trait that allows a state religion, and the civic does not, the effects of the state religion stop (as in the base game).
- Unlimited specialists (`SpecialistValids`) can be done with `-1` of `SpecialistSlotChanges`, so it is not in this node.
- Python: `CvTraitInfo.isCivicRuleByTag('bNoForeignTrade')`.

```xml
<CivicRules>
	<bStateReligion>1</bStateReligion>
</CivicRules>
```

### TraitInfo/RuleChanges (v3)

- Value: a list of `RuleChange`. Each has the name of a constant, `DefineName`, and the number to add, `iChange` (it can be negative).
- In the base game the constants of `GlobalDefines.xml` are the same for every civilization. This node changes them only for the player with the trait. The other civilizations keep the normal values.
- To change a value for every civilization, edit `GlobalDefines.xml`. The traits add to that value.
- If several traits change the same constant, the changes add up. The result stays in the range of the table.
- These 30 constants can be changed:

| Constant | Normal | Range | Meaning |
|---|---|---|---|
| `CITY_HEAL_RATE` | 20 | 0 to 100 | How much a unit in a city heals per turn (%). |
| `FRIENDLY_HEAL_RATE` | 15 | 0 to 100 | The same in friendly lands (%). |
| `NEUTRAL_HEAL_RATE` | 10 | 0 to 100 | The same in neutral lands (%). |
| `ENEMY_HEAL_RATE` | 5 | 0 to 100 | The same in enemy lands (%). |
| `MAX_FORTIFY_TURNS` | 5 | 0 to 100 | For how many turns the fortify bonus grows. The discount of a waiting spy grows for as long. |
| `FORTIFY_MODIFIER_PER_TURN` | 5 | 0 to 100 | The fortify bonus of each turn (%). |
| `RIVER_ATTACK_MODIFIER` | -25 | -100 to 100 | The modifier of an attack across a river (%). Above 0 it is a bonus. |
| `AMPHIB_ATTACK_MODIFIER` | -50 | -100 to 100 | The modifier of a land unit that attacks from a ship (%). |
| `MAX_WITHDRAWAL_PROBABILITY` | 90 | 0 to 100 | The highest withdrawal chance (%), also with promotions that are gained without a choice. The value for everyone is in the `GlobalDefinesAlt.xml` of the mod. |
| `MAX_EXPERIENCE_PER_COMBAT` | 10 | 1 to 1000 | The most experience a unit gets for one battle. |
| `WARLORD_EXTRA_EXPERIENCE_PER_UNIT_PERCENT` | 0 | 0 to 50 | How much the experience that a Great General gives to a stack grows for each unit after the first (%), at most +50% in all. 0 in the base game. |
| `SHIP_BLOCKADE_RANGE` | 3 | 1 to 10 | How far a ship blockades (tiles). |
| `MAX_CITY_DEFENSE_DAMAGE` | 100 | 0 to 100 | The most of the defense of your cities that bombarding can take away (%). At 0 they cannot be bombarded. |
| `CITY_DEFENSE_DAMAGE_HEAL_RATE` | 5 | 0 to 100 | How much of the bombarded defense of your cities comes back per turn (%). |
| `GREAT_PEOPLE_THRESHOLD_INCREASE` | 50 | 0 to 1000 | How much each great person raises the points for the next one (%), your own share. The share of the team (+50%) is added on top, and this constant does not change it. What was added before the player had the trait stays. |
| `GREAT_GENERALS_THRESHOLD` | 30 | 1 to 10000 | The base of the experience for a Great General, before the game speed and the rest. |
| `GREAT_GENERALS_THRESHOLD_INCREASE` | 50 | 0 to 1000 | How much each Great General raises the experience for the next one (%), your own share. The share of the team (+50%) is added on top, and this constant does not change it. What was added before stays. |
| `GOLDEN_AGE_UNITS_MULTIPLIER` | 1 | 0 to 100 | How many more great people the next golden age needs. At 0 one is always enough. |
| `FOOD_CONSUMPTION_PER_POPULATION` | 2 | 1 to 10 | The food that each citizen eats. |
| `CITY_GROWTH_MULTIPLIER` | 2 | 0 to 100 | How much the food for the growth of a city rises for each population, before the game speed. In the base game a city needs 20 + 2 for each population. |
| `HURRY_POP_ANGER` | 1 | 0 to 10 | How many citizens are unhappy for each time that the player hurries production with population. |
| `HURRY_ANGER_DIVISOR` | 10 | 1 to 1000 | How many turns this unhappiness lasts, at normal speed. |
| `MAXED_BUILDING_GOLD_PERCENT` | 100 | 0 to 1000 | How much gold the production of a lost wonder race gives (%). The same for the overflow of a building that is lost. |
| `UNIT_UPGRADE_COST_PER_PRODUCTION` | 3 | 0 to 100 | The gold of an upgrade for each point that the new unit costs more to build. |
| `OVERSEAS_TRADE_MODIFIER` | 100 | 0 to 10000 | The bonus of a trade route with a city on another landmass (%). The yield of the other city stays the same. |
| `TECH_COST_KNOWN_PREREQ_MODIFIER` | 20 | 0 to 1000 | The research bonus for each known technology among the prerequisites of which one is enough (%). |
| `MIN_REVOLUTION_TURNS` | 5 | 0 to 100 | The turns before the civics can change again, apart from the anarchy. At 0 it is still 1 turn. |
| `MIN_CONVERSION_TURNS` | 5 | 0 to 100 | The same for the state religion. |
| `VASSAL_HAPPINESS` | 1 | 0 to 10 | The happiness in your cities for each vassal. While you are a vassal yourself, it is unhappiness. |
| `ESPIONAGE_EACH_TURN_UNIT_COST_DECREASE` | 10 | 0 to 100 | The discount of the missions for each turn that the spy waits in the city (%), for up to `MAX_FORTIFY_TURNS` turns. The cost is never below 0. |

- The constants of battles work for the units of the player with the trait, wherever they are. `RIVER_ATTACK_MODIFIER` and `AMPHIB_ATTACK_MODIFIER` work only when such a unit attacks.
- The constants of cities work for the cities of the player with the trait. The two for the defense of cities are the same whoever attacks.
- In the base game each great person raises the points for the next one by 100% in all: 50% as your own share (`GREAT_PEOPLE_THRESHOLD_INCREASE`) and 50% as the share of the team. This node changes only your own share, so even an `iChange` of -50 still leaves +50%. Both are doubled from the 10th great person on and tripled from the 20th. It is the same for Great Generals (`GREAT_GENERALS_THRESHOLD_INCREASE`).
- A name that is not in the table shows an "XML Error" when the game starts, and the entry is ignored.
- **AI:** the same values work for the AI. It also uses them where it decides about citizens, city sites, hurried production, bombarding and so on.
- The text shows a line for each constant, such as "Units in a city heal 50% per turn (normally 20%)".
- Python: `CvTraitInfo.getRuleChangeByName('CITY_HEAL_RATE')`, `CyPlayer.getRuleValue('CITY_HEAL_RATE')`. For a constant that is not in the table, `getRuleValue` gives the value of the file.

In this example the penalty for attacks across rivers (-25%) is gone, and units in cities heal 50% instead of 20%.

```xml
<RuleChanges>
	<RuleChange>
		<DefineName>RIVER_ATTACK_MODIFIER</DefineName>
		<iChange>25</iChange>
	</RuleChange>
	<RuleChange>
		<DefineName>CITY_HEAL_RATE</DefineName>
		<iChange>30</iChange>
	</RuleChange>
</RuleChanges>
```

### TraitInfo/PeaceAnger

- Value: a node with `iPerTurn` (needed), `iDecayPerTurn` (optional) and `iMax` (needed).
- Peace makes cities unhappy (the opposite of war weariness). In each turn when you are not at war with any civilization (minor civilizations excluded), it grows by `iPerTurn`; in each turn at war it goes down by `iDecayPerTurn`. The upper limit is `iMax` (0 means no effect).
- The unit is the same as `iCivicPercentAnger` of civics, 0.1% of the population (50 is 5%). A war with barbarians does not count. The growth and the decay are divided by `iGrowthPercent` of the game speed (a third on marathon). It is not changed by the modifiers of war weariness. The values of several traits are added.
- The value is kept for each player and saved.
- The text shows a line, and the anger breakdown of a city shows a line for it.
- Python: `getPeaceAngerPercentAnger()`.

```xml
<PeaceAnger>
	<iPerTurn>2</iPerTurn>
	<iDecayPerTurn>10</iDecayPerTurn>
	<iMax>100</iMax>
</PeaceAnger>
```

### TraitInfo/GoldenAge/iAnarchyPercent

- Value: int (%), in the node `GoldenAge` (see `trait-economy.md`).
- When an anarchy caused by a change of civic or religion ends, a golden age begins whose length is this percent of the turns of that anarchy.
- The game speed is applied in the same ratio as the base game's golden age: the turns of anarchy are divided by the `iAnarchyPercent` of the speed to get the normal speed, and then multiplied by `iGoldenAgePercent` (Epic: anarchy 150%, golden age 125%; Quick: 67% and 80%). The golden age length modifier `iGoldenAgeModifier` is applied too. It is computed to 1/100 turn, rounded at the end, at least 1 turn.
- The map size, the number of cities and the start era work through the length of the anarchy (the trait has no modifier of its own).
- What is counted is the turns actually spent in anarchy, up to the turns that were added by the change of civic or religion (anarchy by an espionage mission is not counted). If there is no anarchy, there is no golden age (the Spiritual trait and the Statue of Zeus do not cause it).

### TraitInfo/BuildingEffects

- A node with values that a building gives to all the cities or to the player, given by a trait instead. The names and the format are the same as in `CIV4BuildingInfos.xml`. It replaces a dummy building placed in all cities. The values of the traits are summed. The texts are those of the building.

| Tag | Value | Meaning |
|---|---|---|
| `iAnarchyModifier` | int (%) | Length of anarchy and the waiting time for a change of civic or state religion. -100 is no anarchy. Unlike the building, it does not change the timer of a revolution or conversion in progress. |
| `iHurryAngerModifier` | int (%) | Length of the unhappiness from hurrying. |
| `iAirUnitCapacity` | int | Air units that a city can hold. |
| `iAirlift` | int | Airlifts. All the cities can be the start and the end of an airlift. |
| `Airlift` | node | The limits and the name of the airlifts of `iAirlift` (the table below, v3). |
| `bAllowsNukes` | boolean | Nuclear weapons can be used. It applies to all players as for buildings and projects, and does not go back if the trait is lost later. The technology of the nuclear unit is still needed. |
| `bNukeImmuneBuildings` | boolean | In the cities of this player that are hit by a nuclear attack, buildings are not destroyed (the building tag `bNukeImmune` for the whole city). Units and population are still affected. |
| `GlobalSeaPlotYieldChanges` | `<iYield>` list | Yield of the sea tiles of all cities (food, production, commerce). |
| `iGlobalSpaceProductionModifier` | int (%) | In all cities, a modifier added to the production of spaceship parts (projects with `bSpaceship`). It shows in the production help of a city. |

| Tag of `Airlift` | Value | Meaning |
|---|---|---|
| `iRange` | int | How many plots the airlifts reach. 0 or no tag is no limit. |
| `CityCondition` | node | A condition that both the start and the end must meet: the same node as in [CityEffects](trait-cities.md). With `bCoastal` they go only from one coastal city to another. |
| `bNoOcean` | boolean | They cannot cross an ocean. They reach islands that shallow water connects. |
| `OceanTech` | technology | With this technology they cross an ocean in spite of `bNoOcean`. |
| `Text`, `Help`, `Button` | text key, text key, picture | The name, the help and the button of the airlift action ([trait-cities.md](trait-cities.md)). |

- The values for each city (the unhappiness from hurrying, air units, airlifts) are summed each time, so they apply also to cities that you build after you get the trait, and when you lose it.
- The limits apply only to the airlifts of the trait. From a city with an airport (a building with `iAirlift`) there is no limit.
- If the limit of air units goes down, units over the limit are not forced out. The turns left of the unhappiness from hurrying are not adjusted when the trait is gained or lost.
- Python: `CvTraitInfo.getAnarchyModifier()`, `getHurryAngerModifier()`, `getAirUnitCapacity()`, `getAirlift()`, `getAirliftRange()`, `isAirliftNoOcean()`, `getAirliftOceanTech()`, `isAllowsNukes()`, `isNukeImmuneBuildings()`, `getGlobalSeaPlotYieldChange(i)`, `getGlobalSpaceProductionModifier()`.

```xml
<BuildingEffects>
	<iAnarchyModifier>-50</iAnarchyModifier>
	<GlobalSeaPlotYieldChanges>
		<iYield>0</iYield>
		<iYield>0</iYield>
		<iYield>1</iYield>
	</GlobalSeaPlotYieldChanges>
</BuildingEffects>
```

### TraitInfo/Spaceship

- A node for the launch of a spaceship (a victory that you get by completing the parts as projects, launching, and arriving). All the tags are optional. The values of the traits are summed, also over the living players of the same team. The modifier of the production of the parts is `iGlobalSpaceProductionModifier` of `BuildingEffects` above.

| Tag | Value | Meaning |
|---|---|---|
| `iLaunchDelayPercent` | int (%) | Change of the turns from the launch to the arrival (the victory). -50 is half, +50 is one and a half times. |
| `iLaunchSuccessChange` | int | Added to the success rate of the roll at the arrival (percentage points). The rate is at most 100%. A negative value lowers it. |

- Turns to arrive: multiplied with the result of the base calculation (the `VictoryDelayTurns` of the victory, times the game speed and the delay for missing engines and thrusters). It never gets below 10% of the base, and is at least 1 turn. A victory with 0 turns stays 0. It is fixed at the moment of the launch, and losing the trait afterwards does not change it. It shows in the estimated date of the launch confirmation and in the turns of the spaceship screen.
- Success rate: added to the base calculation (100% minus `iSuccessRate` for each missing casing and so on). Below the minimum number of parts it stays 0%. The roll is made once at the arrival, with the traits of the team at that time. It shows in the "success" of the spaceship screen.
- The AI uses the same calculation to decide the launch, so it launches with missing parts if the success rate is enough.
- The text shows a line for each.
- Python: `CvTraitInfo.getLaunchDelayPercent()`, `getLaunchSuccessChange()`.

```xml
<Spaceship>
	<iLaunchDelayPercent>-25</iLaunchDelayPercent>
	<iLaunchSuccessChange>20</iLaunchSuccessChange>
</Spaceship>
```

## Technology and research

### TraitInfo/KnownTechCost

- Value: a node with `iModifier`, `iLimit` and `iUnknownModifier` (v2). All of them are optional.
- The research cost (%). For each other team that has the technology, that you have met (alive; minor civilizations and barbarians excluded), the cost changes by `iModifier` (-10 is -10%). The total stops at `iLimit` (-75 stops at -75%). `iLimit` 0 is no limit (the research cost is at least 1).
- `iUnknownModifier`: the research cost (%) of a technology that none of the other teams you have met has yet (-15 is -15%). Before you meet anyone, it works for every technology.
- It is multiplied with the research cost of the team. The best discount among the members of the team is used.
- It works in addition to the base game's research speed by the number of teams that know the technology (that is added to the research rate).
- The text shows a line for each value.

```xml
<KnownTechCost>
	<iModifier>-10</iModifier>
	<iLimit>-75</iLimit>
	<iUnknownModifier>-15</iUnknownModifier>
</KnownTechCost>
```

### TraitInfo/TechShare (v3)

With this node the player gets technologies that other civilizations have. With `iTeams` alone it works as the project "The Internet" of the base game.

| Tag | Meaning |
|---|---|
| `iTeams` | The player gets a technology when this many of the civilizations it has met have it. The default is 1. |
| `AttitudeThreshold` | Only AI leaders whose attitude to the player is at least this one count (`ATTITUDE_PLEASED`, `ATTITUDE_FRIENDLY` and so on). Humans do not count. Without it everyone counts. |
| `iMaxPerTurn` | At most this many technologies each turn. No limit when left out, -1 or 0. |

- The prerequisites are not needed. The civilizations of one team count as one.
- With `iTeams` alone the technology comes at once: when someone gets it, when the player meets a new civilization, and when the player gets the trait. Among several traits, the players of a team and the Internet, the smallest number is used.
- With `AttitudeThreshold` or `iMaxPerTurn` the game checks at the start of the turn, and the cheapest technologies come first.
- An AI that is a voluntary vassal always has `ATTITUDE_FRIENDLY`.
- **AI:** it works without anything else.
- The text shows lines for the condition and the limit.
- Python: `CvTraitInfo.getTechShare()`, `getTechShareAttitude()`, `getTechShareMaxPerTurn()`.

```xml
<TechShare>
	<iTeams>2</iTeams>
	<AttitudeThreshold>ATTITUDE_FRIENDLY</AttitudeThreshold>
	<iMaxPerTurn>1</iMaxPerTurn>
</TechShare>
```

### TraitInfo/IgnoreTechPrereqs

- Value: a node with `iEras` (v2) and `<Techs>`, a list of `<TechType>` (v3). Both are optional.
- The technologies in `Techs` can be researched without their prerequisites in any era. The player can also get them in technology trades and as gifts. The rest of this section is about `iEras`.
- A technology can be researched without its prerequisites if its era is at most `iEras` eras after your current era (the latest era of the technologies you know). 1 means the technologies of the current era and the next one. When you get a technology of the next era, your current era goes up and you reach further. The research cost does not change.
- It works for the choice of a free technology (the Oracle and so on) and for the technology that a great person discovers. It does not work for technology trades and the technologies of goody huts.
- The research queue does not add the prerequisites of a technology whose prerequisites can be skipped. The AI uses it as it is.
- The text shows one line.
- Python: `CyPlayer.getIgnoreTechPrereqEras()`, `canIgnoreTechPrereqs(eTech)`, `isTechPrereqsKnown(eTech, bTrade)`, `CvTraitInfo.isIgnoreTechPrereq(eTech)` (`Techs`).

```xml
<IgnoreTechPrereqs>
	<iEras>1</iEras>
	<Techs>
		<TechType>TECH_IRON_WORKING</TechType>
	</Techs>
</IgnoreTechPrereqs>
```

### TraitInfo/RivalTechCosts

- Value: a list of `<RivalTechCost>` with `<TechType>` and `<iModifier>` (%) (v3).
- A secret technology. Until the civilization with this trait has the technology, its research cost changes by `iModifier`% for the other civilizations.
- It also works for civilizations that have not met it. It does not work for its own team.
- The normal cost comes back when the civilization with the trait gets the technology or is destroyed. If several civilizations have such a trait, only the highest value counts.
- Besides the text of the trait, the help of the technology shows, for example, "+100% research cost until Rome has this technology". A civilization that the player has not met is not named.
- The AI puts off a technology that costs a lot.
- Python: `CvTraitInfo.getRivalTechCostModifier(eTech)`.

```xml
<RivalTechCosts>
	<RivalTechCost>
		<TechType>TECH_IRON_WORKING</TechType>
		<iModifier>100</iModifier>
	</RivalTechCost>
</RivalTechCosts>
```

### TraitInfo/iTechCostModifier

- Value: int (%).
- The research cost of technologies, applied last (the average of the living members of the team). To make it work only in some eras (for example "-40% until the end of the Medieval era"), combine it with `EraMax` of `ConditionalFreeTraits`.

### TraitInfo/FreeTechs

- Value: a list of `<FreeTech>` with `<TechType>` and `<bFreeTech>`. The same format as `FreeTechs` of a civilization.
- At the start of the game the team gets the technologies (after `ConditionalFreeTraits` and before `PyOnGameStart`; traits that were gained at the start by conditions count too). As for the starting technologies of a civilization, the prerequisites are not checked. Traits gained during the game do not give them.
- The value of technologies changes with the start era (if the game starts in a later era, the player already has them).
- The text shows "Technologies at the start of the game: Wheel, Pottery" (links).
- Python: `CvTraitInfo.isFreeTech(eTech)`.

### TraitInfo/NoTechProcesses

- Value: a list of `<ProcessType>` (wealth, research, culture).
- Cities can choose that process without its `TechPrereq` (research without Alphabet, wealth without Currency).
- If the player loses the trait, the process is removed the next time the city checks whether it can continue (as in the base game).
- The text shows "Processes that can be chosen without technology: Wealth, Research" (also before the game, for example on the civilization selection screen).
- Python: `CyPlayer.isNoTechProcess(eProcess)`, `CvTraitInfo.isNoTechProcess(eProcess)`.

### TraitInfo/Abilities

- A node with the abilities of technologies that traits did not have. The names and the format are the same as in `CIV4TechInfos.xml`. The abilities are given to the team when the trait is gained, and removed when it is lost. If several players of the team have the same ability, the count goes up for each player (one player losing it does not remove it).
- Boolean tags (all optional; 1 turns it on):

| Tag | Meaning |
|---|---|
| `bOpenBordersTrading` | Trade open borders treaties. |
| `bDefensivePactTrading` | Defensive pacts. |
| `bPermanentAllianceTrading` | Permanent alliances (the game option `GAMEOPTION_PERMANENT_ALLIANCES` is needed too). |
| `bVassalStateTrading` | Trade vassals. |
| `bMapTrading` | Trade maps. |
| `bTechTrading` | Trade technologies. |
| `bGoldTrading` | Trade gold. |
| `bBridgeBuilding` | Roads can be built over rivers. |
| `bIrrigation` | Irrigation spreads from farm to farm. |
| `bIgnoreIrrigation` | Farms can be built without water. |
| `bWaterWork` | Water tiles can be worked. |
| `bExtraWaterSeeFrom` | Sight on water +1. |
| `bRiverTrade` | Rivers join the trade network. |

- `iFeatureProductionModifier`: production (%) that workers get from cutting a forest (the same as the technology tag).
- `DomainExtraMoves`: a list of `<DomainExtraMove>` with `<DomainType>` and `<iExtraMoves>`. Extra movement of the team's units of each domain.
- `CommerceFlexible`: four `<bFlexible>`, in the order gold, research, culture, espionage. With 1, the slider of that commerce can be adjusted.
- `TerrainTrades` is an older tag and stays outside this node (`TraitInfo/TerrainTrades`, in `trait-territory.md`).
- The texts are those of the technologies.
- Technology abilities that happen once (`bMapCentering`, `bMapVisible`, and the free units and techs for the first to get a technology) are not in this node; write them with a hook.
- The AI follows the same rules, as the conditions of a trade use the team's functions.
- If teams join (a vassal joins, a permanent alliance), the values of the traits of the player move to the new team.
- Python: `CvTraitInfo.isAbilityByTag('bIrrigation')`, `getDomainExtraMoves(eDomain)`, `isCommerceFlexible(eCommerce)`, `getFeatureProductionModifier()`.

```xml
<Abilities>
	<bBridgeBuilding>1</bBridgeBuilding>
	<DomainExtraMoves>
		<DomainExtraMove>
			<DomainType>DOMAIN_SEA</DomainType>
			<iExtraMoves>1</iExtraMoves>
		</DomainExtraMove>
	</DomainExtraMoves>
</Abilities>
```

## Religion

### TraitInfo/iReligionSpreadChange, iCorporationSpreadChange

- Value: ints (%).
- Added to the chance that a missionary spreads a religion, and that an executive spreads a corporation. The chance of the base game (the unit's `ReligionSpreads` and `CorporationSpreads`, half in a city of another team, higher when the city has fewer religions or corporations) is computed first, and this is added, so 100 always succeeds.
- The cost of spreading a corporation is as in the base game. The natural spread of a religion from city to city is not affected. The chance is not shown on the screen (as in the base game).
- The text shows "always succeeds" for 100 or more, and the change otherwise.

### TraitInfo/bNoCorporationCompetition (v3)

- Value: boolean. Default false.
- In the base game, corporations that share a resource compete and cannot be in the same city. With this tag they do not compete in the cities of the player: a city can have any number of corporations, and any number of headquarters. Each corporation counts the shared resources in full.
- It works in the **cities** of the player with the trait, also when an executive of another civilization comes there. In the cities of others, the corporations of the player compete as usual.
- Each corporation has its own maintenance. The extra cost of spreading to a city with a competing corporation does not apply.
- When a city changes its owner, or the player loses the trait, the corporations that are together stay. A competing corporation that comes later pushes them out as usual.
- Python: `CvTraitInfo.isNoCorporationCompetition()`.

```xml
<bNoCorporationCompetition>1</bNoCorporationCompetition>
```

### TraitInfo/bClaimLastReligion, PyOnLastReligionClaimed

- Value: `bClaimLastReligion` is a boolean. `PyOnLastReligionClaimed` is a Python expression (a hook).
- The target is the religions that are founded by a technology, whose slot is still free and whose technology no team has yet. When another team founds a religion and only **one** remains, the player who has the trait gets that technology for free and founds that religion. It is founded as usual (the holy city, a free missionary, `PyOnReligionFounded`), and then `PyOnLastReligionClaimed` is called.
- **Interruption:** when two remain and another team is the first to get the technology of one of them, the game decides whether the owner of the trait takes it first. If a player of a third team (not that team and not the team of the owner) is researching the technology of the other religion and is likely to finish within 1 turn (`getResearchTurnsLeft` is 1 and the research rate is positive), and the base research cost of the technology just obtained is higher, then the owner of the trait takes that religion first. The team that got the technology gets only the technology, not the religion. The other religion is founded as usual by the civilization that researched it. If the research cost is the same or lower, there is no interruption, and the owner takes the last one after it is founded as usual. This prediction can be wrong (a technology trade, a great person research, a change of research); then no interruption happens, or only the other religion remains after the owner has taken one.
- The technology is given after the "first to discover" bonus of that team, so the owner of the trait is the second to get it.
- If the one that remained is founded by the team of the owner itself, nothing happens. If several players have the trait, only the one with the smallest player number. Players without cities and barbarians are excluded.
- With the game option "Pick Religion", it counts slots (technologies), and the religion that is founded is chosen as the AI chooses; no popup is shown to a human. Nothing happens before the game is initialized and in the World Builder.
- The hook has the names `pPlayer`, `eTrait`, `pCity` (the holy city) and `eReligion`. The text of the hook is not shown automatically; write it in the `Help`.
- Example (a great prophet appears in the holy city; it does not count as a birth of a great person, so the points for the next one do not grow):

```xml
<bClaimLastReligion>1</bClaimLastReligion>
<PyOnLastReligionClaimed>createUnits(pPlayer, 'UNITCLASS_PROPHET', 1, pCity.plot())</PyOnLastReligionClaimed>
```

## Units, buildings and production

### TraitInfo/UniqueUnits, UniqueBuildings

- Values: lists of `<UniqueUnit>` (`<UnitClassType>`, `<UnitType>`) and `<UniqueBuilding>` (`<BuildingClassType>`, `<BuildingType>`), written for each class as in the XML of a civilization.
- The unique unit or building of a trait. The unit must belong to that class (if not, there is an error at the start).
- **A trait wins over the unique of the civilization.** If several traits have the same class, the first in the XML order is used. Great people and great generals can be unique too.
- It works everywhere that the player knows (Python's `CyPlayer` has functions with the same names). Displays by civilization, like the Civilopedia page of a civilization, stay as in the XML of the civilization.
- If a trait is gained during the game, production changes to the unique ones from then on. Existing units and buildings stay, and an item of the production queue that was the old one cannot be continued.
- In the base game a great general is chosen at random from all the units that have `iLeaderExperience` and so on; it is fixed so that it is converted to the player's unit (a unique great general of a civilization works too).
- The text of the trait shows a line for each. The text of the unit and the building shows the name of the trait.
- Not changed: the BtS Python files that are not in the mod (`CvAdvisorUtils`, `CvRandomEventInterface`, `CvTechSplashScreen`), and units that are captured (`getCaptureUnitType`) use the XML of the civilization.

```xml
<UniqueUnits>
	<UniqueUnit>
		<UnitClassType>UNITCLASS_SWORDSMAN</UnitClassType>
		<UnitType>UNIT_EXAMPLE_SWORDSMAN</UnitType>
	</UniqueUnit>
</UniqueUnits>
```

### TraitInfo/NoObsolescence

A node that stops obsolescence.

| Tag | Value | Meaning |
|---|---|---|
| `bAllBuildings` | boolean | No building becomes obsolete. |
| `BuildingClasses` | list of `<BuildingClassType>` | The buildings of these classes do not become obsolete (unique buildings too). |
| `SpecialBuildings` | list of `<SpecialBuildingType>` | The same, by special building. A monastery has a different building class for each religion, so write `SPECIALBUILDING_MONASTERY`. |
| `bAllBonuses` | boolean | No resource becomes obsolete. |
| `Bonuses` | list of `<BonusType>` | These resources do not become obsolete. |

- **Buildings:** in the cities of a player who has the trait, the building does not become obsolete. Both the `ObsoleteTech` of the building and that of its special building are ignored. A building that does not become obsolete can still be built after the technology. Obsolescence is for the team, but the effect is kept only in the cities of the members that have the trait. In the game, the building's "Becomes obsolete with X" and the technology's "Makes X obsolete" are not shown for the buildings that the trait ignores (the Civilopedia always shows them). Resources (`TechObsolete`, not used in the base game data) and events (`ObsoleteTechs`) are not covered.
- **Check it in a new game:** if you give the trait in an existing saved game, an effect that was already removed by obsolescence does not come back, and the value is off if that building is destroyed.
- **Resources:** the resources that become obsolete in the base game are Fur (Plastics), Ivory (Industrialism) and Whales (Combustion). Obsolescence is for the team, so if any living player of the team has the trait, the resource does not become obsolete for the whole team. When the trait is gained or lost during the game, the resources on the tiles of that team are counted again. A trade is as in the base game: it cannot be made if the resource is obsolete for the receiver.
- The text shows "Buildings do not become obsolete" or "Do not become obsolete: Castle, Great Library, Monastery" (links), and the same for resources.

```xml
<NoObsolescence>
	<BuildingClasses>
		<BuildingClassType>BUILDINGCLASS_CASTLE</BuildingClassType>
	</BuildingClasses>
	<SpecialBuildings>
		<SpecialBuildingType>SPECIALBUILDING_MONASTERY</SpecialBuildingType>
	</SpecialBuildings>
	<Bonuses>
		<BonusType>BONUS_IVORY</BonusType>
	</Bonuses>
</NoObsolescence>
```

### TraitInfo/iMaxNationalWondersPerCity, iMaxNationalWondersPerCityForOCC

- Value: ints.
- The most national wonders that one city can build. They **replace** `MAX_NATIONAL_WONDERS_PER_CITY` (normally 2) and `MAX_NATIONAL_WONDERS_PER_CITY_FOR_OCC` (for a human player in the One-City Challenge; normally 5) of `GlobalDefines.xml` for the player with the trait (a value smaller than the define works too).
- `-1` is no limit, and `0` (the default) means not set: the define is used. With several traits, the loosest is used (`-1` first, otherwise the largest).
- If the trait changes in the game it applies at once. Lowering the limit does not remove the national wonders that are already built.
- Python: `CyPlayer.getMaxNationalWondersPerCity()`.

### TraitInfo/Hurrys

- Value: a list of `<Hurry>`. Optional.
- It opens a kind of hurrying and changes it. Each item has `<HurryType>` and these optional tags:

| Tag | Meaning |
|---|---|
| `bUnitsOnly` | Only units. |
| `bBuildingsOnly` | Only buildings (all kinds). |
| `bWondersOnly` | Only wonders (world, team and national). |
| `bWorldWondersOnly` | Only world wonders. |
| `bNationalWondersOnly` | Only national wonders. |
| `iCostModifier` | The cost (%) of that hurry. |
| `bIgnoreCostModifier` | Ignore the extra cost of wonders and so on (`iHurryCostModifier`); discounts stay. |
| `iExperience` | Experience of a unit that is hurried by this method (nothing for other things, and no error). |

- If none of the five target tags is written, it covers units and all buildings; if several are written, any of them.
- If there is an item for the target, the player can use that hurry without a civic. The cost, the ignoring of extra cost and the experience also work for the hurry that a civic opened.
- The cost is applied with the kind of hurry, so hurrying by population also takes the production to completion. (Some of the AI's estimates do not pass the kind.)
- The experience goes to the next unit of the same kind that is completed in the city that was hurried.
- The text shows, for example, "Without the civic: Can Spend Gold to Finish Production in a City (units); cost -25%, +3 experience for a hurried unit".
- Python: `CvTraitInfo.getNumHurrys()`, `getHurryType(i)`, `getHurryCostModifier(i)`, `getHurryExperience(i)`, `CyPlayer.isTraitHurry(eHurry, eUnit, eBuilding)`, `getTraitHurryCostModifier(eHurry, eUnit, eBuilding)`, `getTraitHurryExperience(eHurry, eUnit)`.

```xml
<Hurrys>
	<Hurry>
		<HurryType>HURRY_GOLD</HurryType>
		<bUnitsOnly>1</bUnitsOnly>
		<iCostModifier>-25</iCostModifier>
		<iExperience>3</iExperience>
	</Hurry>
</Hurrys>
```

### TraitInfo/FoodProduction (also in CivicInfo, v3)

- Value: a node with these flags. Optional. You can write several; any of them is enough. The flags of `Hurry` (`bUnitsOnly` and so on) narrow what it is for; these flags add to it (without any, there is no effect).

| Tag | What is built with the surplus food |
|---|---|
| `bUnits` | All units. |
| `bBuildings` | All buildings (wonders too). |
| `bWorldWonders` | World wonders. |
| `bNationalWonders` | National wonders. |
| `bProjects` | Projects. |

- While a city builds one of these, its surplus food is added to the production, as the base game does for settlers and workers. Each food gives 1 production, and the production modifiers do not apply to it. The city does not grow meanwhile (the stored food stays).
- For military units only, use `bMilitaryFoodProduction` of the base game.
- The number of turns shown, the automatic assignment of the citizens and the estimates of the AI also count the food.
- With `bUnits` or `bBuildings`, a city never grows while it builds something. Limited to world wonders, for example, it becomes a choice of where and when to build.
- It is tested each time: when the player gains or loses the trait or changes the civic, it switches at once.
- A city of the AI does not begin a building or project with food while its population is below 4 and it can still grow. It puts off units with food only in peace, with a defender in the city and something else to build. The AI gives this tag of a civic no value (add some with `iAIWeight`).
- The text shows, for example, "Surplus food also goes into World Wonders (the city does not grow meanwhile)".
- Python: `isFoodProductionUnits()`, `isFoodProductionBuildings()`, `isFoodProductionWorldWonders()`, `isFoodProductionNationalWonders()` and `isFoodProductionProjects()` of `CvTraitInfo` and `CvCivicInfo`, `CyCity.isBuildingFoodProduction(iBuilding)`, `isProjectFoodProduction(iProject)`.

```xml
<FoodProduction>
	<bWorldWonders>1</bWorldWonders>
	<bProjects>1</bProjects>
</FoodProduction>
```

### TraitInfo/LockedImprovements

- Value: a list of `<ImprovementType>`. Optional.
- On the tiles of the player, these improvements cannot be replaced by other improvements (by anyone, including workers of the same team). A road, and a job that only removes a feature, are allowed.
- The owner's units cannot pillage a tile with that improvement (a road cannot be pillaged either). Pillaging by other players is as in the base game; after it is pillaged another improvement can be built.
- If a civic gives the trait by `FreeTraits`, the lock also ends when the civic is dropped.
- The text shows "Improvements that cannot be changed to another and cannot be pillaged by you: Workshop".
- Python: `CvTraitInfo.isLockedImprovement(eImprovement)`, `CyPlayer.isLockedImprovement(eImprovement)`.

```xml
<LockedImprovements>
	<ImprovementType>IMPROVEMENT_WORKSHOP</ImprovementType>
</LockedImprovements>
```

## Random events

### TraitInfo/Events

A node with seven tags.

| Tag | Value | Meaning |
|---|---|---|
| `bIgnore` | boolean | In the window of a random event, a choice "Ignore this event" is added. It is not added to an event that has no choice that can be picked (and so has no window). The XML of the events is not changed, and it appears also for good events. It is not added to a trigger with `bNoIgnore`. |
| `bAvoidBad` | boolean | A bad event (even its best choice has a negative value for the AI) is left out before the pick of a new event, so another event is picked instead. No window appears, and the chance of events does not go down. Not for the triggers that come at once (`iWeight` -1: quests done, the next parts of chains) or have `bNoIgnore`. Events whose effects are written in Python (such as the barbarian uprisings of BtS) do not get a negative value, so they are not left out. |
| `iChanceChange` | int | Added to the chance for a new event each turn (the `iEventChancePerTurn` of the era out of 100: Ancient 1 to Future 10). With 100 or more, the check passes every turn (then one trigger is chosen by weight from those that can happen). The first 20 turns (`FIRST_EVENT_DELAY_TURNS`) still have no events. |
| `bNoFirstDelay` | boolean | Removes the waiting time of the first 20 turns: events are checked from the start of the game. |
| `iChancePercent` | int | A % that multiplies the chance for a new event (the value of the era + `iChanceChange`). 200 makes it three times (Ancient 1% to 3%, Future 10% to 30%). Unlike `iChanceChange`, the factor is the same in every era. |
| `IgnoreButton` | text key | The text of the `bIgnore` choice (by default "Ignore this event (nothing happens)"). Write the color in the text. If several traits have one, the trait that comes first in the XML wins. |
| `IgnoreMessages` | list of `<IgnoreMessage>` (text keys) | Texts shown in a small window when an event is ignored. One is picked at random from the texts of all the traits of the player. |

- **Ignore:** nothing of the choices is applied, and the trigger counts as having happened, as when a choice is taken (a trigger that does not repeat never comes again; a global or team trigger also counts for other players; no world news; the `PythonCallback` of the trigger is called, though BtS triggers have none).
- What cannot be ignored: a quest (ignoring means declining it; choosing it on the reward window loses the reward), a follow-up event that was reserved by a previous choice (the countdown of `AdditionalEvent`; applied without a window), and effects caused by the choice of another nation.
- It is synchronized in multiplayer. The AI ignores an event when even its best choice has a negative value for it.
- The window of `IgnoreMessages` appears only on the computer of the player who ignored the event (it is only a display, not synchronized). It does not appear when the AI ignores an event.
- The text shows a line for each (`bNoFirstDelay` gives the value of `FIRST_EVENT_DELAY_TURNS`). `IgnoreButton` and `IgnoreMessages` have no line.
- Python: `CvTraitInfo.isIgnoreEvents()`, `isAvoidBadEvents()`, `getEventChanceChange()`, `isNoFirstEventDelay()`, `getEventChancePercent()`, `getIgnoreEventButton()`, `getNumIgnoreEventMessages()`, `getIgnoreEventMessage(i)`, `CyPlayer.isIgnoreEvents()`, `getEventChanceChange()`, `isNoFirstEventDelay()`, `getEventChancePercent()`, `ignoreEvent(iEventTriggeredId)` (call it on every computer in multiplayer).

```xml
<Events>
	<bIgnore>1</bIgnore>
	<iChanceChange>10</iChanceChange>
	<bNoFirstDelay>1</bNoFirstDelay>
	<iChancePercent>200</iChancePercent>
	<IgnoreButton>TXT_KEY_MY_IGNORE_EVENT</IgnoreButton>
	<IgnoreMessages>
		<IgnoreMessage>TXT_KEY_MY_IGNORE_EVENT_MESSAGE_1</IgnoreMessage>
		<IgnoreMessage>TXT_KEY_MY_IGNORE_EVENT_MESSAGE_2</IgnoreMessage>
	</IgnoreMessages>
</Events>
```

## Others

### TraitInfo/iInflationModifier

- Value: int (%).
- A modifier of the inflation rate: the sum of the traits is added to the modifier (as `iInflationModifier` of events). -50 is half, -100 is no inflation. It is added to the AI difficulty's `iAIInflationPercent`.
- It is computed each time, so it works for existing saved games and from the turn that the trait is gained or lost.
- Python: `CvTraitInfo.getInflationModifier()` (the inflation rate of the player is `CyPlayer.calculateInflationRate()` of the base game).

### TraitInfo/iAttitudeChange

- Value: int. The attitude of the other players (the AI) toward this player, +N. The diplomacy screen shows a line "impression by the trait" in the attitude list.

### TraitInfo/bGraphicalOnly (v2)

- Value: boolean. Write it right after `Help`.
- The trait is left out of the list of traits in the Civilopedia. Its effects do not change.
- Use it to hide a trait that no leader or civilization has while it stays in the XML. It is a tag common to the Infos of the base game; v2 lets traits have it too.
