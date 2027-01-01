# Unit tags

Tags this mod adds to `Assets\XML\Units\CIV4UnitInfos.xml`. The schema `CIV4UnitSchema.xml` is added to the mod for them; write the tags in the order of the schema. Every tag is optional, and a tag you leave out is 0, false, or "none".

## UnitInfo/PrereqOrTraits

The tag with the same name exists in `BuildingInfo` (`CIV4BuildingInfos.xml`) and `CivicInfo` (`CIV4CivicInfos.xml`) and works the same way.

- Value: a list of `<TraitType>` elements. Optional.
- Only a player who has **at least one** of the traits can train the unit, construct the building or adopt the civic. The trait may come from the leader or from the civilization.
- A unit or building does not appear in the production list of a player who does not meet the condition. A civic cannot be adopted and does not appear in the list of the civics screen.
- It stops only training, construction and adoption. Things that are given for free are not stopped: starting units, free buildings of a civilization, free units of a technology, free buildings of a wonder, and events.
- The unit you upgrade to, and the building that a great person constructs, go through the production check, so they are limited too.
- The text shows "Requires: A or B" (the trait names are links). The Civilopedia always shows it; in the game it is shown only while the condition is not met.
- It is checked each time, so it also works in existing saved games.
- Place it after `PrereqBonuses` in a unit or a building, and after `TechPrereq` in a civic.

```xml
<PrereqOrTraits>
	<TraitType>TRAIT_INDUSTRIOUS</TraitType>
	<TraitType>TRAIT_ORGANIZED</TraitType>
</PrereqOrTraits>
```

## UnitInfo/CityPrereqs

Conditions on the city that trains the unit. The same node and the same tags exist in `BuildingInfo`, with the same behavior.

Inside the node, a list means "any one of them", and separate tags must **all** hold.

| Tag | Value | Meaning |
|---|---|---|
| `iPopulation` | int | The city has at least this population. |
| `CultureLevel` | `CULTURELEVEL_...` | The city has at least this culture level. |
| `OrTerrains` | list of `<TerrainType>` | One of these terrains is in the city's area. `TERRAIN_HILL` and `TERRAIN_PEAK` mean hill and peak tiles (a hill tile counts as a hill even if its base terrain is something else; a peak tile only as `TERRAIN_PEAK`). |
| `OrFeatures` | list of `<FeatureType>` | One of these features is in the area. |
| `RawVicinityBonuses` | list of `<BonusType>` | One of these resources is in the area, developed or not. Only resources that the team can see count. |
| `VicinityBonuses` | list of `<BonusType>` | One of these resources is in the area and developed (its improvement is built and the team has the technology to use it). A connection to the trade network is not needed. |
| `OrImprovements` | list of `<ImprovementType>` | One of these improvements is in the area. |

- The area is the current work radius of the city (the third ring counts too), and only tiles of the city owner's team count. A tile that another city works counts too.
- A list that is empty or left out is not checked.
- Terrains, features and undeveloped resources are hidden from the production list until they are met. Developed resources, improvements, culture level and population are shown greyed out.
- The population is checked only when the unit is put in the production queue. The other conditions are checked during production too, and a unit that no longer meets them is removed from the queue.
- An upgrade needs a city that can train the new unit (as in the base game), so a unit that upgrades in or near a city needs a city that meets the conditions.
- The AI obeys the conditions.
- The text shows, for example, "Requires: Forest or Jungle in the city's area". The Civilopedia always shows it; in the game it shows only the conditions that are not met.
- It is checked each time, so it also works in existing saved games.

```xml
<CityPrereqs>
	<iPopulation>3</iPopulation>
	<CultureLevel>CULTURELEVEL_FLEDGLING</CultureLevel>
	<OrFeatures>
		<FeatureType>FEATURE_FOREST</FeatureType>
		<FeatureType>FEATURE_JUNGLE</FeatureType>
	</OrFeatures>
	<VicinityBonuses>
		<BonusType>BONUS_IRON</BonusType>
		<BonusType>BONUS_COPPER</BonusType>
	</VicinityBonuses>
</CityPrereqs>
```

## UnitInfo/iStationedAttitudeChange

- Value: int. Default 0.
- While the unit stands on a tile of a city of another player, the AI owner of that city likes the unit's owner more by this value (a negative value makes the attitude worse). Use it for an envoy.
- The values are added up for each city and each unit. Units that cannot be seen (like a spy) count too.
- The diplomacy screen shows it in the attitude list, as "+3: Impression by an envoy staying in the city".
- The text of the unit (Civilopedia, production list, unit on the map) shows "While in a city of another civilization: their attitude +3".

## UnitInfo/iUpgradeDiscount

- Value: int, percent. Default 0.
- The discount on the cost of upgrading **from** this unit. 100 makes it free; a negative value raises the cost.
- It is **added** to the discount of the promotions and to `UnitCombatUpgradeDiscounts` of traits and civics, and the total is taken off once. A total of 100% or more is free.
- Unlike `UnitCombatUpgradeDiscounts`, it also works for units that have no unit combat type (great people, for example).
- If the Python function `getUpgradePriceOverride` returns a value, that value wins (as in the base game).
- The text of the unit shows "Upgrade cost -100%".

## UnitInfo/iGreatWorkOccupationTurns

- Value: int. Default 0.
- What a great work (`iGreatWorkCulture`) does to the revolt (occupation) of the city. 0 is as in the base game: the revolt ends. A value N of 1 or more only shortens the revolt by N turns.
- The culture of the great work and the timer for the culture update are as in the base game.
- The text of the unit shows, under the line of the great work, "A great work does not end the revolt; it shortens it by N turns".
- The three missions of great people (`iBaseHurry`, `iBaseTrade`, `iGreatWorkCulture`) do not check whether the unit is a great person, even in the base game. Give them values and a unit that is not a great person, such as a worker, can use them. No new code is needed.

## UnitInfo/iCostGrowthPercent, CostGrowthUnitClasses

- Value: `iCostGrowthPercent` is an int (percent), `CostGrowthUnitClasses` is a list of `<UnitClassType>`. Both optional.
- Each time a unit of one of the listed classes is completed in a city, the production cost of this unit grows by `iCostGrowthPercent`% of itself, **compounded**: with 50 the cost is multiplied by 1.5 each time (a base cost of 40 becomes 60, 90, 135, ...).
- What is counted is the number of units each player has completed in cities. It does not go down when a unit dies or settles. Units that come from events, spells or purchases are not counted.
- Use it to count units of which only one can be built per class (like world units with `iMaxGlobalInstances` 1) as one series. `iInstanceCostModifier` cannot do this, because it counts the units that exist now.
- The text of the unit shows "The cost grows by 50% each time one is built (compounded)".

```xml
<iCostGrowthPercent>50</iCostGrowthPercent>
<CostGrowthUnitClasses>
	<UnitClassType>UNITCLASS_PHILOSOPHER_A</UnitClassType>
	<UnitClassType>UNITCLASS_PHILOSOPHER_B</UnitClassType>
</CostGrowthUnitClasses>
```

## UnitInfo/EraCombats (v3)

- Value: a list of `<EraCombat>`, each with an `<EraType>` and an `<iCombat>`.
- The strength of the unit is the value for the era that its owner is in now. When the owner enters a new era, all the units of the type get the new strength at once, without an upgrade.
- In an era that is not in the list, the strength is the normal `iCombat` of the unit. Write that one too, and not 0: a unit with `iCombat` 0 cannot fight.
- The text of the unit shows "Strength follows your era: Ancient 3, Classical 4".

```xml
<EraCombats>
	<EraCombat>
		<EraType>ERA_ANCIENT</EraType>
		<iCombat>3</iCombat>
	</EraCombat>
	<EraCombat>
		<EraType>ERA_CLASSICAL</EraType>
		<iCombat>4</iCombat>
	</EraCombat>
</EraCombats>
```

## UnitInfo/bAttackOnlyInOwnBorders (v3)

- Value: 0 or 1. Default 0.
- The unit can attack only on the tiles of its owner's territory. Outside of it, the unit cannot move onto a tile with an enemy unit or into an enemy city. It can go anywhere else, and it defends itself everywhere.
- The text of the unit shows "Cannot attack outside your borders".

```xml
<bAttackOnlyInOwnBorders>1</bAttackOnlyInOwnBorders>
```

## UnitInfo/bNoGrantedExperience (v4)

- Value: 0 or 1. Default 0.
- The unit takes no experience that others give: its share when a great general joins the units on a tile, and the experience of a goody hut. The great general does not count the unit, and the others share everything.
- The experience from combat, from `FreeXP` of the promotions, from `Actions` and from Python is not changed.
- Use it for a unit that cannot fight but takes promotions, such as a governor who grows with time. Without it, a great general alone with the unit on a tile gives it all of its experience.

```xml
<bNoGrantedExperience>1</bNoGrantedExperience>
```

## UnitInfo/RefugeImprovements (v3)

- Value: a list of `<RefugeImprovement>` (names of improvements).
- For the workers of the AI and the automated workers: when an enemy is within 2 tiles, the worker goes to the nearest of these improvements within 6 tiles, in its own territory, and stays in it. If there is none, it goes back to a city, as in the base game. A worker that a player moves by hand does not do it.
- Use it for a worker that can fight, together with the two tags above. Such a unit also needs these tags of the base game:
	- `iCombatLimit` 100. The workers of the base game have 0, and a unit with 0 never attacks.
	- All the roles except `UNITAI_WORKER` in `NotUnitAIs`. Otherwise the AI also uses the unit to fight and to explore, and such a unit cannot be automated.

```xml
<RefugeImprovements>
	<RefugeImprovement>IMPROVEMENT_FORT</RefugeImprovement>
</RefugeImprovements>
```

## UnitInfo/Actions and Python hooks (v3)

A unit type can do something when an event happens to a unit of that type: it is born, dies, wins or loses a combat, withdraws, begins a turn, moves one tile, finishes an improvement or a route, pillages, captures a city or gains a promotion. Write the effect in the XML as `UnitInfo/Actions`, or use a Python hook (`PyOnCreated` and so on). Both are in [actions.md](actions.md).

```xml
<Actions>
	<Action>
		<When>OnImprovementBuilt</When>
		<Do>
			<iGold>5</iGold>
		</Do>
	</Action>
</Actions>
```

## Python

- `CvUnitInfo.getPrereqPopulation()`, `getNumPrereqOrTerrains()`, `getPrereqOrTerrain(i)` and the same kind of functions for the other `CityPrereqs` lists.
- `CvUnitInfo.getStationedAttitudeChange()`, `getUpgradeDiscount()`, `getCostGrowthPercent()`.
