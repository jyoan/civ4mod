# Trait tags: military

Tags this mod adds to `TraitInfo` in `CIV4TraitInfos.xml` (the schema is `CIV4CivilizationsSchema.xml`) about units, combat, conquest, promotions, experience and upkeep. Every tag is optional and a tag you leave out is 0, false, or an empty list. Write the tags in the order of the schema. The common rules of the trait chapters (values of all the traits are added up, the order of `<iYield>` and `<iCommerce>`) are the same as in `trait-economy.md`.

Several nodes are shared with other chapters: `Conquest` and `Borders` have more tags in `trait-territory.md` and `trait-economy.md`, and `GoldenAge` is in `trait-economy.md`.

## Promotions of units

### TraitInfo/FreePromotionSets

- Value: a list of `<FreePromotionSet>`. Optional.
- A trait gives promotions to the units that it trains or gets (a unit that is created; it also works in existing saved games for new units). It can be used together with `FreePromotions` and `FreePromotionUnitCombats` of the trait.
- Each set has `<FreePromotions>` (needed, a list of promotion types) and a way to say **which units** get them. All of these are optional:

| Tag | Meaning |
|---|---|
| `FreePromotionUnitCombats` | A list of unit combat types (the same format as the existing tag). |
| `FreePromotionUnitClasses` | A list of `<UnitClassType>`. A unit without a unit combat type, like a worker or a settler, can be given too. |
| `bFreePromotionNoUnitCombat` | All the units that have no unit combat type: workers, settlers, missionaries, executives, great people, spies, work boats and so on. |
| `bFreePromotionAllUnitCombats` | All the units that have a unit combat type (the combat units). |
| `FreePromotionDomains` | A list of `<DomainType>`. If it is written, only the units of those domains get the promotions (this works with the other tags too). `bFreePromotionAllUnitCombats` without domains means all domains: land, sea and air. |

- A unit gets all the promotions of the set if it matches any one of the ways.
- It is not checked whether the unit could take the promotion by itself.
- Use `bFreePromotionAllUnitCombats` to give an effect to all the combat units, for example a combat strength modifier of a promotion.

```xml
<FreePromotionSets>
	<FreePromotionSet>
		<FreePromotions>
			<PromotionType>PROMOTION_EXAMPLE</PromotionType>
		</FreePromotions>
		<bFreePromotionAllUnitCombats>1</bFreePromotionAllUnitCombats>
		<FreePromotionDomains>
			<DomainType>DOMAIN_LAND</DomainType>
		</FreePromotionDomains>
	</FreePromotionSet>
</FreePromotionSets>
```

### TraitInfo/StackPromotions

- Value: a list of `<StackPromotion>`. Optional.
- Units get a promotion while another unit of yours stands on the same tile (an escort: a great general that gives his army promotions, for example). Each set has:

| Tag | Meaning |
|---|---|
| `StackUnitClasses` | Needed. A list of `<UnitClassType>`. The set is active when at least one of your units of these classes is on the tile. |
| `StackPromotionTypes` | Needed. A list of `<PromotionType>`. All the promotions are given. |
| `StackUnitCombats` | A list of `<UnitCombatType>`: the units that get the promotions. If it is left out, all the units that have a unit combat type. |
| `bStackHeldOnly` (v4) | If 1, the units on the tile get only the promotions that a unit of `StackUnitClasses` has itself. Its own promotions do not change. |
| `bStackUnitsToo` | If 1, the units of `StackUnitClasses` also get the promotions while an other unit of yours that the set applies to is on the tile (so it works for a great general, who has no unit combat type, to keep him in step with the army). |

- A target unit has the promotions while a unit of those classes (not the unit itself) is on the same tile, and loses them when it is not.
- If the same promotion is in several sets, it is kept while any set applies.
- The promotions are updated each time a unit enters or leaves a tile (also when a unit is created or dies), and for all units when the trait is gained or lost. When a stack moves, the update is made after all the units have moved.
- The cost of a move is paid before moving, so the step that leaves the tile of the set unit is still helped by the promotion (movement, `bEnemyRoute`, `iMoveDiscountChange`), and the promotion is removed on arrival. The step onto the tile of the set unit is not helped; it is given after arriving.
- The promotions are removed whatever way they were given, so use a promotion that is only for this (an empty `UnitCombats`).
- The text shows one line for each set, for example "Units on the same tile as Great General: Escort".

```xml
<StackPromotions>
	<StackPromotion>
		<StackUnitClasses>
			<UnitClassType>UNITCLASS_GREAT_GENERAL</UnitClassType>
		</StackUnitClasses>
		<StackPromotionTypes>
			<PromotionType>PROMOTION_ESCORT</PromotionType>
		</StackPromotionTypes>
		<bStackUnitsToo>1</bStackUnitsToo>
	</StackPromotion>
</StackPromotions>
```

- Python: `CvTraitInfo.getNumStackPromotionSets()`, `getStackPromotionSetNumUnitClasses(i)`, `getStackPromotionSetUnitClass(i, j)`, `getStackPromotionSetNumPromotions(i)`, `getStackPromotionSetPromotion(i, j)`, `getStackPromotionSetNumUnitCombats(i)`, `getStackPromotionSetUnitCombat(i, j)`, `isStackPromotionSetStackUnitsToo(i)`.
- The AI keeps one great general or commander (a unit that does not fight) of each class in `StackUnitClasses` with its main attacking army, instead of spending it.

### TraitInfo/CombatLevel (v4)

- Value: a node. Optional. All your units have more combat strength for each combat level of the civilization.

| Tag | Meaning |
|---|---|
| `iCombatPercent` | Needed. +X% combat strength of all units for each level. |
| `iMaxLevel` | The highest level. Left out or -1: no cap. |
| `bGreatGenerals` | If 1, each great general is a level. |
| `bNoGreatGeneralUnit` | With `bGreatGenerals`. If 1, no great general appears when the level goes up. |
| `bAfterTactics` | With `bGreatGenerals`. If 1, only the great generals that do not become a right of `Commander` to spread a tactic count. |

- `iCombatLevel` of the `Actions` ([actions.md](actions.md)) raises or lowers the level too, at any event: a technology, a victory, a building. With several traits that have `CombatLevel`, `iCombatLevel` counts for all of them.

```xml
<CombatLevel>
	<iCombatPercent>5</iCombatPercent>
	<bGreatGenerals>1</bGreatGenerals>
	<bNoGreatGeneralUnit>1</bNoGreatGeneralUnit>
</CombatLevel>
```

- Python: `CyPlayer.getCombatLevel()`, `getCombatLevelPercent()`, `CvTraitInfo.getCombatLevelPercent()`, `getMaxCombatLevel()`, `isCombatLevelGreatGenerals()`, `isCombatLevelNoGreatGeneralUnit()`, `isCombatLevelAfterTactics()`.

### TraitInfo/Commander (v4)

- Value: a node. Optional. Instead of great generals, the tactics that a commander unit has learned spread to the whole army.

| Tag | Meaning |
|---|---|
| `UnitClassType` | Needed. The unit class of the commander. |
| `iMaxExperiencePerCombat` | The commander gets the experience that your land units on its tile get in combat, at most this much for one combat. Left out or -1: no cap. 0: none. |
| `TacticTraits` | Needed. A list of `<TraitType>`. One tactic is one trait, and the promotions of its `FreePromotionSets` are the promotions of the tactic. |

- The commander has learned a tactic when it has all the promotions of it. When a great general would be born, the civilization gets a right to spread a tactic instead. Using the right gives it the trait of a tactic that is learned. A human chooses it on a screen, the AI follows the order of the list. When no tactic is left to spread, great generals are born as normally.
- With `bFreePromotionExistingUnits` 1 in the `FreePromotionSet` of the tactic, the units you already have get the promotions too when it spreads.
- To let the tactic work first for the units on the tile of the commander only, write its unit class and the promotions of the tactic in `StackPromotions`, with `bStackHeldOnly` 1.
- You give the commander yourself, for example with `UnitClasses` of the `Actions`. If you make a unit combat type for the commander alone and write it in the `UnitCombats` of the promotions, no other unit can choose them.

```xml
<Commander>
	<UnitClassType>UNITCLASS_EXAMPLE_COMMANDER</UnitClassType>
	<iMaxExperiencePerCombat>1</iMaxExperiencePerCombat>
	<TacticTraits>
		<TraitType>TRAIT_EXAMPLE_SIEGE_TACTIC</TraitType>
		<TraitType>TRAIT_EXAMPLE_HOME_TACTIC</TraitType>
	</TacticTraits>
</Commander>
```

- Python: `CyPlayer.isCommanderPlayer()`, `getCommanderRights()`, `countCommanderTacticsLeft()`, `countCommanderTacticsReady()`, `showCommanderPopup()`.

## Experience, production and upgrades by unit type

### TraitInfo/UnitCombatFreeExperiences, UnitCombatProductionModifiers

- The same tag `UnitCombatProductionModifiers` exists in `CivicInfo` (`CIV4CivicInfos.xml`).
- `UnitCombatFreeExperiences`: a list of `<UnitCombatFreeExperience>` with `<UnitCombatType>` and `<iExperience>` (the same format as the building tag). The experience of new units of that unit combat type. Only units that are trained in cities.
- `UnitCombatProductionModifiers`: a list of `<UnitCombatProductionModifier>` with `<UnitCombatType>` and `<iProductionModifier>`. The production (%) of units of that unit combat type.
- They are added on top of `iFreeExperience` and `iMilitaryProductionModifier`.
- The values are summed each time over the traits of the player and the civics that the player has now, so a change of civics counts at once, and existing saved games work.
- In the production breakdown, the part of the traits is in the line of the traits, and the part of the civics has its own line.

```xml
<UnitCombatProductionModifiers>
	<UnitCombatProductionModifier>
		<UnitCombatType>UNITCOMBAT_ARCHER</UnitCombatType>
		<iProductionModifier>25</iProductionModifier>
	</UnitCombatProductionModifier>
</UnitCombatProductionModifiers>
```

### TraitInfo/ExtraTrainedUnits (v4)

A unit that a city trains comes with more units of the same type. The same tag exists in `BuildingInfo` (`CIV4BuildingInfos.xml`), where it works only in the city with the building.

The value is a list of `<ExtraTrainedUnit>` with these tags:

| Tag | Value | Meaning |
|---|---|---|
| `UnitCombats` | list of `<UnitCombatType>` | The unit combat types it works for |
| `UnitClasses` | list of `<UnitClassType>` | The unit classes it works for, with the unique units of the class |
| `UnitTypes` | list of `<UnitType>` | The units themselves: this can name a unique unit alone |
| `Domains` | list of `<DomainType>` | Besides, only units of these domains |
| `iExtraUnits` | int | How many units come along. 1 when left out |
| `iEveryTimes` | int | Only with every N-th trained unit. Every time when left out |
| `iCostPercent` | int (%) | Change of the production cost of these units |
| `iExperiencePercent` | int (%) | The share of the experience from the city that the extra units get. 0 when left out |

- A unit counts when it is in any of the three lists `UnitCombats`, `UnitClasses` and `UnitTypes`. Without the three, every unit counts.
- Units of a limited class (world and national units, also missionaries) bring nothing, and neither do units that are drafted or come from events or `Actions`.
- `iEveryTimes` counts the units of all the cities of the player for a trait, and those of the city for a building. `iCostPercent` also raises the cost of the units that bring nothing.
- The extra units can move from the next turn on. They get the free promotions of the city whatever `iExperiencePercent` is. The events of trained units (`OnUnitBuilt`, `PyOnUnitBuilt`) happen for the trained unit only.
- For a unit of another type, use `OnUnitBuilt` of the `Actions` ([actions.md](actions.md)).
- The AI values the units and the building more for what comes along.
- Python: `CyCity.getNextExtraTrainedUnits(eUnit)` (how many come with the next one) and `getExtraTrainedUnitsPercent(eUnit)` (how many for 100 trained units).

```xml
<ExtraTrainedUnits>
	<ExtraTrainedUnit>
		<UnitCombats>
			<UnitCombatType>UNITCOMBAT_MOUNTED</UnitCombatType>
		</UnitCombats>
		<iExperiencePercent>50</iExperiencePercent>
	</ExtraTrainedUnit>
</ExtraTrainedUnits>
```

### TraitInfo/DomainFreeExperiences, DomainProductionModifiers, iHealRateChange

The trait versions of the building tags with the same names. They work in all the cities.

- `DomainFreeExperiences`: a list of `<DomainFreeExperience>` with `<DomainType>` and `<iExperience>`. Experience of new units of that domain.
- `DomainProductionModifiers`: a list of `<DomainProductionModifier>` with `<DomainType>` and `<iProductionModifier>`. Production (%) of units of that domain; it is added to the "xx units" line of the production breakdown.
- `iHealRateChange`: int (%). Healing of the units in a city.

### TraitInfo/UnitCombatUpgradeDiscounts

- The same tag exists in `CivicInfo`.
- Value: a list of `<UnitCombatUpgradeDiscount>` with `<UnitCombatType>` and `<iUpgradeDiscount>` (percent; a negative value raises the cost).
- The unit combat type is that of the unit that is **upgraded from**.
- This discount is **added** to the discount of the promotions of the unit (and `UnitInfo/iUpgradeDiscount`), and the total is taken off once. A total of 100% or more is free.
- The values are summed each time over the traits and the civics, so it works for existing saved games.
- The text shows it as a change of the cost, for example "-50%".

### TraitInfo/UpgradeAnywhereUnitCombats

- The same tag exists in `CivicInfo` and `BuildingInfo`.
- Value: a list of `<UpgradeAnywhereUnitCombat>` with `<UnitCombatType>`, `<bUpgradeAnywhere>` and `<bExcludeEnemyTerritory>` (optional, default 0).
- Units of that unit combat type (the unit that is upgraded from) **can be upgraded outside the territory of their own team**. With `bExcludeEnemyTerritory` 1 it is not allowed in the territory of a team that you are at war with.
- It is active when the player has the trait, adopts the civic, or has the building (not obsolete) in any city. If several allow it and any one of them allows enemy territory, it is allowed there.
- Only two conditions are loosened: that the unit is in its own territory, and that the nearest city is on the same continent or body of water. The movement points, the cost, and the need for a city of your own team near the unit that can train the new unit (a coastal city for ships) are as in the base game.

```xml
<UpgradeAnywhereUnitCombats>
	<UpgradeAnywhereUnitCombat>
		<UnitCombatType>UNITCOMBAT_NAVAL</UnitCombatType>
		<bUpgradeAnywhere>1</bUpgradeAnywhere>
		<bExcludeEnemyTerritory>1</bExcludeEnemyTerritory>
	</UpgradeAnywhereUnitCombat>
</UpgradeAnywhereUnitCombats>
```

### TraitInfo/iMaxExperienceAfterUpgrade, iExpOutsideBordersChange

- `iMaxExperienceAfterUpgrade` (int): the most experience that a unit keeps after it is upgraded. In the base game it is cut to `MAX_EXPERIENCE_AFTER_UPGRADE` (`GlobalDefines.xml`, 10); a unit that has a great general joined to it is not cut. This value replaces it. `-1` is no cut (all the experience stays), and `0` (the default) uses the define. With several traits, `-1` wins, and otherwise the largest value is used.
- `iExpOutsideBordersChange` (int): added to the experience of a combat when the combat tile (the tile of the defender) is not in your own territory. It works like `iExpInBorderModifier` of the base game: for all the experience of combat (a win, a withdrawal, an interception), and the Leadership percent is applied to it. The limit of the experience from barbarians is as in the base game. It does not count for great general points.

### TraitInfo/bUpgradeKeepMoves, bUpgradeWithoutMoves

- `bUpgradeKeepMoves` (0/1): a unit keeps its movement points when it is upgraded (in the base game it uses them all). It has as many left as before the upgrade, so it can be upgraded again in the same turn (each upgrade costs gold).
- `bUpgradeWithoutMoves` (0/1): a unit with no movement points left can be upgraded. The territory, the cost and the city that can train the new unit are as in the base game.
- Either works if any of your traits has it. The AI's upgrades follow it too.

### TraitInfo/iUnitCostModifier, iBuildingCostModifier

- Value: int (%).
- The production cost of all units, or of all buildings (wonders too). It is applied after the modifiers of the base game (game speed, start era, AI difficulty, and for units the extra cost of settlers and so on). -100 or less makes the cost 0, but not below 1.
- The cost of upgrades and of buying with gold, which are computed from the production cost, changes too.
- It is a different value from the speed of production (`iMilitaryProductionModifier` and so on).
- The text shows, for example, "Production cost of units -20%".

### TraitInfo/BuildingCosts (v3)

- Value: a list of `<BuildingCost>`, each with `BuildingType` and `iCost` (1 or more). Optional.
- For the players with the trait, the production cost of the building is `iCost` (at normal speed). It can be lower or higher than the cost of the building itself. With several traits, the lowest one counts.
- A building without a cost of its own (`iCost` -1: what great people build, such as the headquarters of the corporations, the shrines, the academy and the military academy) can then be constructed with production. Great people can still build it.
- The other conditions do not change: technologies, resources, religions, limits of number and so on. The headquarters of a corporation needs its technology and a resource of the corporation in the city.
- The modifiers of the game speed and so on, and `iBuildingCostModifier`, are applied after it. The headquarters count as world wonders, so the production modifiers for wonders work too.
- The text shows, for example, "Can construct for 600: Cereal Mills, ...". The page of a building without a cost shows the traits that can construct it.
- Python: `CvTraitInfo.getBuildingProductionCost(iBuilding)` (0 if none), `CyPlayer.getBuildingProductionCost(iBuilding)` (-1 if it cannot be constructed).

```xml
<BuildingCosts>
	<BuildingCost>
		<BuildingType>BUILDING_ACADEMY</BuildingType>
		<iCost>240</iCost>
	</BuildingCost>
</BuildingCosts>
```

## Conscription and unit upkeep

### TraitInfo/Conscription

A node with the conditions of conscription. The conditions come from `GlobalDefines.xml`, and these tags add to or subtract from them (with several traits the values are summed).

| Tag | Value | Meaning |
|---|---|---|
| `iMaxConscript` | int | The number of units that can be drafted each turn (adjusted by `iMaxConscriptModifier` of the map size, as for civics). A player can draft even without a civic like Nationhood. Applied at the start of the game ("start"). |
| `iPopulationModifier` | int (%) | Changes the production cost of the unit that is used to compute the population lost (the cost is divided by `CONSCRIPT_POPULATION_PER_COST`, 60; at least 1 citizen is still lost). |
| `iMinCityPopulationChange` | int | Added to the base population a city needs, `CONSCRIPT_MIN_CITY_POPULATION` (5); not below 0. The needed population is this plus the population lost. |
| `iMinCulturePercentChange` | int | Added to the percent of your culture that the city tile needs, `CONSCRIPT_MIN_CULTURE_PERCENT` (10); between 0 and 100. |
| `iPopAngerChange` | int | Added to the number of unhappy citizens for one draft, `CONSCRIPT_POP_ANGER` (3); not below 0. With 0 there is no unhappiness. |
| `iAngerLengthPercent` | int (%) | Changes the length of that unhappiness, `CONSCRIPT_ANGER_DIVISOR` (10 turns x game speed); at least 1 turn. |
| `bNoExperiencePenalty` | boolean | A drafted unit gets all the experience of the city (barracks and so on) instead of half. |

- The help text of the draft button and the decisions of the AI use the same values.
- Python: `CvTraitInfo.getConscriptPopulationModifier()`, `getConscriptMinCityPopulationChange()`, `getConscriptMinCulturePercentChange()`, `getConscriptPopAngerChange()`, `getConscriptAngerLengthPercent()`, `isNoConscriptExperiencePenalty()`, `CyPlayer.isNoConscriptExperiencePenalty()`.

```xml
<Conscription>
	<iMaxConscript>2</iMaxConscript>
	<iPopAngerChange>-3</iPopAngerChange>
	<bNoExperiencePenalty>1</bNoExperiencePenalty>
</Conscription>
```

### TraitInfo/bMilitaryFoodProduction

- Value: boolean. The trait version of the civic tag: spare food goes to the production of military units. Applied at the start of the game ("start"). For other units, buildings, world wonders and projects, see `FoodProduction` ([trait-rules.md](trait-rules.md)).

### TraitInfo/iBaseFreeUnits, iBaseFreeMilitaryUnits, iFreeUnitsPopulationPercent, iFreeMilitaryUnitsPopulationPercent, iGoldPerUnit, iGoldPerMilitaryUnit, iCorporationMaintenanceModifier, iMaintenanceModifier

The trait versions of the tags with the same names in civics and buildings.

| Tag | Value | Meaning |
|---|---|---|
| `iBaseFreeUnits` | int | Units that are supported for free. |
| `iBaseFreeMilitaryUnits` | int | Military units that are supported for free. |
| `iFreeUnitsPopulationPercent` | int (%) | Units supported for free, as a percent of the total population. |
| `iFreeMilitaryUnitsPopulationPercent` | int (%) | The same for military units. |
| `iGoldPerUnit` | int | Gold for each unit over the free number (the difficulty's `iUnitCostPercent` is applied). |
| `iGoldPerMilitaryUnit` | int | The same for each military unit. |
| `iCorporationMaintenanceModifier` | int (%) | Maintenance of corporations (-100 or less: none). |
| `iMaintenanceModifier` | int (%) | Maintenance of cities, all cities. Computed each time. |

- All except `iMaintenanceModifier` are applied at the start of the game ("start").

### TraitInfo/iUnitUpkeepModifier

- Value: int (%). Changes the unit cost (the upkeep of units, without the supply of the units abroad). -50 halves it; -100 or less makes it free. Computed each time.

### TraitInfo/iUnitSupplyModifier

- Value: int (%). Changes the supply cost of the units abroad. -50 halves it; -100 or less makes it free. Computed each time.

## Combat

### TraitInfo/bStackCityDefense

- Value: boolean. Default false.
- For the defense of a city, the defense by culture (`iCityDefenseModifier` of the culture level) and the defense by buildings (walls and so on) are **added**, instead of using the larger one as in the base game. The defense of the whole player (like Chichen Itza) is added as before.
- Units that ignore the defense of buildings (gunpowder and later) face only the defense by culture, as in the base game.
- The city defense is higher, so more bombardment is needed to make it 0.
- It is active if any trait has it. The AI does not reduce the value of defense buildings because of the culture defense.

### TraitInfo/Borders/iEnemyMoveCost

- Value: int. It is inside the node `Borders`, which has other tags in `trait-territory.md`.
- A land unit of a team at war with you pays this much more movement cost to enter a tile of your territory (added to the cost of the terrain, up to the whole movement of the unit; it is treated like the cost of crossing a river). An enemy cannot use your roads, so roads do not avoid it. The path finding takes it into account.

### TraitInfo/Borders/EnemyAttrition

- Value: a node with `iPercent` (needed) and `iLimit` (optional), inside `Borders`.
- Attrition for enemy units in your territory. At the start of your turn, units of teams that are at war with you (barbarians too) lose `iPercent`% of their maximum HP when they are in your territory (land, sea and air).
- The damage does not go past `iLimit` (default 100): with 50 the HP stops at 50%.
- With 100, a unit that has no HP left dies, and the player who caused the attrition is the one who killed it.
- With several traits, the attrition is summed and the limit is the largest of the traits that have attrition.

```xml
<Borders>
	<iEnemyMoveCost>1</iEnemyMoveCost>
	<EnemyAttrition>
		<iPercent>10</iPercent>
		<iLimit>50</iLimit>
	</EnemyAttrition>
</Borders>
```

### TraitInfo/Siege (v3)

Your units surround an enemy city and starve it out. The city is besieged when units and ships close the 8 tiles around it.

| Tag | When left out | Meaning |
|---|---|---|
| `iMaxOpenPlots` | 1 | How many tiles side by side may stay open. With 1, every second tile is enough: 4 tiles for a city on open land. With 0, all 8 tiles. |
| `iFoodPercent` | 0 | The food that comes into a besieged city (%). With 0, none at all. |
| `iSurrenderTurns` | 5 | The turns without food until the city surrenders, longer or shorter with the game speed. With 0, it never does. |
| `iGarrisonDamage` | 10 | The HP the garrison loses each turn without food (% of the maximum HP). |
| `iGarrisonDamageLimit` | 90 | The most damage the garrison takes this way (% of the maximum HP). With 100, units can starve to death. |

- A tile is closed when a unit at war with the owner of the city stands on it (units of your allies too), when ships blockade it, and when it is impassable (a peak), a lake or the edge of the map. The sea is closed by ships.
- At least one land combat unit of yours has to stand there.
- A besieged city works only its own tile, and its units do not heal. Without food it loses 1 population each turn.
- When the city surrenders, the garrison is disbanded. You conquer the city, but it keeps the population that is left and its buildings. The strongest unit beside it marches in.
- The siege is over, and the turns start from 0 again, when there is a gap larger than `iMaxOpenPlots`. The owner of the city has its own turn to break it.
- The mouse over a city shows who besieges it and the turns until it surrenders. A player with the trait also sees how many tiles are still open around the cities of its enemies.
- With several traits, all the numbers of the one that makes the city surrender first are used.
- **AI:** an AI with the trait spreads its army around a city it cannot storm, and waits. The garrison of a besieged AI city fights its way out.
- Python: `CvTraitInfo.isSiege()`, `getSiegeMaxGap()`, `getSiegeFoodPercent()`, `getSiegeSurrenderTurns()`, `getSiegeGarrisonDamage()`, `getSiegeGarrisonDamageLimit()`, `CyCity.getBesieger()` (-1 for none), `CyCity.getSiegeTurns()`, `CyCity.getSiegeTurnsLeft()` (-1 if it never surrenders), `CyCity.getSiegeGap()`.

```xml
<Siege>
	<iMaxOpenPlots>1</iMaxOpenPlots>
	<iSurrenderTurns>5</iSurrenderTurns>
	<iGarrisonDamage>10</iGarrisonDamage>
</Siege>
```

### TraitInfo/iEnemyWarWearinessModifier

- The same as the building tag with the same name.
- Value: int (%). The war weariness that a team at war with yours gets from this war changes by this percent.
- If the team changes by a permanent alliance, the value moves to the new team.

### TraitInfo/iSummonDuration

- Value: int (turns). Added to the number of turns before a unit that was summoned by a spell disappears. The same name as in FFH2.

### TraitInfo/GoldenAge/iLandMovesChange, iSeaMovesChange

- Values: ints. They are in the node `GoldenAge` (see `trait-economy.md`).
- While the player is in a golden age, the movement of land units (`iLandMovesChange`) or ships (`iSeaMovesChange`), also of non-combat units, grows by this value.
- Movement points that were used are counted, so it grows from the middle of the turn in which the golden age begins and goes back when it ends.
- Units with 0 movement and air units (they move by range) are not affected.
- The movement in the text of the unit includes it.
- Python: `CyPlayer.getGoldenAgeMovesChange(eDomain)`.

## Conquest

All of these are in the node `Conquest`, which also has tags in the other chapters. They work when a city is taken by conquest (not by a deal or by culture flip).

```xml
<Conquest>
	<iCulturePercent>50</iCulturePercent>
	<iBuildingSurviveModifier>25</iBuildingSurviveModifier>
	<bNoPopulationLoss>1</bNoPopulationLoss>
	<bNoAutoRaze>1</bNoAutoRaze>
	<bLearnUniqueUnits>1</bLearnUniqueUnits>
	<bLearnUniqueBuildings>1</bLearnUniqueBuildings>
	<bHeal>1</bHeal>
</Conquest>
```

### Conquest/iCulturePercent

- Value: int (%, 0 to 100, summed over the traits).
- The culture of all the other players in the city, and the culture of the former owner on the tiles of the city area, are partly moved to the conqueror: this percent of it.
- It is done before the length of the revolt is computed (from the share of the culture of your team), so the revolt becomes shorter.

### Conquest/iBuildingSurviveModifier

- Value: int (%, summed).
- A modifier of the chance that a building survives (`iConquestProbability` of the building in the base game): the chance is multiplied by (100 + value) / 100 and kept between 0 and 100. A negative value makes buildings break more easily.
- A building with a chance of 0 (the palace and so on) and `bNeverCapture` buildings are not changed. When a city is taken back, all the buildings stay, as in the base game.

### Conquest/bNoPopulationLoss

- Value: boolean.
- The city does not lose 1 population when it is conquered (in the base game it loses 1, except when taken back). The rule that destroys a city of population 1 that never grew is removed by `bNoAutoRaze`.

### Conquest/bNoAutoRaze

- Value: boolean.
- A conquered city is not destroyed automatically even if it has never had a population of 2 or more (the record of the highest population is taken over from the former owner). The conqueror's trait is checked.
- A human player gets the usual window to destroy the city or keep it, and the AI decides by itself.
- In a game with a limit on the number of cities that can be removed, and for a human player in a one-city challenge, the base game rule is not changed.
- Python: `CyPlayer.getConquestCulturePercent()`, `getConquestBuildingSurviveModifier()`, `isNoConquestPopulationLoss()`, `isNoAutoRaze()`, and the functions with the same names in `CvTraitInfo`.

### Conquest/bLearnUniqueUnits, bLearnUniqueBuildings

- Value: booleans.
- When a city is conquered (not by cession, culture flip, or from barbarians), the player learns the unique units and the unique buildings of the civilization that lost it (of the civilization XML; the unique things of the other player's traits are not counted).
- Only for kinds where the player has no unique one. The unit or building of a kind is chosen in this order: the trait's `UniqueUnits` / `UniqueBuildings`, the unique of the civilization, the learned one, the normal one.
- If the same kind is learned again, the later one replaces the earlier one (after China's pavilion, conquering Byzantium gives the Hippodrome in the slot of the theater).
- The learned things are saved for each player and used only while the player has the trait.
- Units that exist are not changed. In all your cities, buildings of that kind are rebuilt as the learned building (the builder and the time are kept; the conditions of location like coastal are not checked). Free buildings are not changed. Units and buildings in a production queue become the learned ones and the production stays. The buildings of the conquered city itself are handed over after learning, so they are the learned ones too.
- A message is shown when something is learned.
- Python: `CyPlayer.isConquestLearnUniqueUnits()`, `isConquestLearnUniqueBuildings()`, `getLearnedUnit(eUnitClass)`, `getLearnedBuilding(eBuildingClass)` (-1 if none).

### Conquest/Knowledge (v3)

A conquered city gives a technology of its civilization, or research. Once for each city.

| Tag | Default | Meaning |
|---|---|---|
| `bTech` | 1 | You get one technology that the other civilization knows and that you could research now (you have its prerequisites). With two or more, you choose in a window. The AI takes the one with the most research left. |
| `bTechFromBarbarians` | 0 | With 1, the cities of the barbarians give technologies too. With 0 they give only research. |
| `iResearchPerPopulation` | 20 | Without a technology to take: the research for each population before the conquest. It scales with the game speed. |
| `iResearchBuildingCostPercent` | 20 | Without a technology to take: the percent of the cost (`iCost`) of the buildings that are left which becomes research. It scales with the game speed. |
| `iResearchCulturePercent` | 10 | Without a technology to take: the percent of the culture in the city (of all players) which becomes research. |

```xml
<Conquest>
	<Knowledge>
		<bTech>1</bTech>
		<iResearchPerPopulation>20</iResearchPerPopulation>
		<iResearchBuildingCostPercent>20</iResearchBuildingCostPercent>
		<iResearchCulturePercent>10</iResearchCulturePercent>
	</Knowledge>
</Conquest>
```

- A city you have ever owned gives nothing: one you founded, one you conquered before, or one you got by a deal or by culture.
- You also get it when you destroy the city. A city that surrendered to a `Siege` keeps all its buildings, so it gives more research.
- The research goes to the technology you are researching.
- For research only, set `bTech` to 0.
- The mouse over text of a foreign city shows what it would give.
- With several traits the numbers are added up, and one trait is enough for the booleans.
- **AI:** it prefers the cities that give a technology or much research as its targets.
- Python: `CvTraitInfo.isConquestKnowledge()`, `isConquestTech()`, `isConquestTechFromBarbarians()`, `getConquestResearchPerPopulation()`, `getConquestResearchBuildingCostPercent()`, `getConquestResearchCulturePercent()`.

### Conquest/bLearnFromVassals, bStackUniques

- Value: booleans (v3). Write them together with `bLearnUniqueUnits` and `bLearnUniqueBuildings`.
- `bLearnFromVassals`: the player also learns the uniques of a civilization that becomes its vassal (by capitulation, by treaty, or a colony that the player set free). They stay when the vassal leaves.
- `bStackUniques`: learned uniques are used **beside** the player's own unique and the ones learned before.
  - For a kind that has a unique, of the civilization or learned, the new unique is added and both can be made. The first one learned for a kind without a unique replaces the normal one, as before.
  - Unique buildings of the same kind can stand in one city. Their effects add up. For the number of buildings that another building needs, the city counts as one. Happiness and health that a civic or a building gives to a kind of building go to only one of them.
  - World, team and national wonders do not stand side by side.
  - When the city is taken, the buildings become the one building of the new owner.
  - When the trait is lost, the added uniques can no longer be made. The ones that exist stay.
- The AI compares the added uniques too when it chooses what to produce.
- Python: `CyPlayer.isLearnFromVassals()`, `isStackUniques()`, `getNumTrainableUnits()`, `getTrainableUnit(i)`, `getNumConstructableBuildings()`, `getConstructableBuilding(i)`. `i` is the number of the class, and after the classes come the added uniques (-1 if none). If your mod changes the city screen, use these instead of `getCivilizationUnit(i)` to list the added uniques.

### Conquest/bHeal

- Value: boolean.
- When a city is conquered, all the units of the player are fully healed (the owner of the unit that conquered is checked).

## Gaining traits

A trait can give the player other traits during the game. The gained trait is not lost.

### TraitInfo/bBasicTrait

- Value: boolean.
- Marks a basic trait. The 11 leader traits of the base game (Aggressive, Protective, Charismatic, Imperialistic, Financial, Organized, Creative, Industrious, Philosophical, Expansive, Spiritual) and the Maritime, Agricultural and Equestrian traits of this mod ([misc.md](misc.md)) have `1`. Do not write it for unique traits of civilizations and leaders.

### TraitInfo/TraitGain/bOnCapitalCapture, bOnElimination

- `bOnCapitalCapture`: when you take the capital of an enemy in a war (the city that was the capital when it was taken, even if you destroy it at once), you gain one of the enemy's basic traits that you do not have, chosen at random.
- `bOnElimination`: when an enemy is eliminated, the player who took the last city of the enemy gains all the basic traits of the enemy that he does not have. The rule for elimination is as in the base game (with the complete kill option, when the last unit is killed, the player who took the last city gains them).
- The candidates are the traits of the enemy's leader and civilization (traits that the enemy gained during the game are not included). If there are none, nothing is gained.
- If the capital is the last city, the player gains one trait for the capital, and the rest by the elimination.
- The player gets a message, for example "You took the capital of Tokugawa Ieyasu and gained the Aggressive trait!".
- The text of the trait shows a line about it; the basic trait itself shows nothing.
- Python: `CvTraitInfo.isBasicTrait()`, `isGainTraitOnCapitalCapture()`, `isGainTraitsOnElimination()`.

```xml
<TraitGain>
	<bOnCapitalCapture>1</bOnCapitalCapture>
	<bOnElimination>1</bOnElimination>
</TraitGain>
```

### TraitInfo/TraitGain/RandomBasic

- Value: a node with `iTurns` and `iCount` (both needed; if the node is there it is on).
- While the player has a trait with `iCount` of 1 or more, at the start of the game and at the start of a turn, when `iTurns` turns have passed since the last change, the player gains `iCount` basic traits at random (no duplicates) in place of the traits gained last time.
- `iTurns` changes with the game speed (multiplied by `iGrowthPercent` / 100, at least 1; 3 on normal becomes 4 on epic, 9 on marathon, 2 on quick).
- The first time (at the start of the game, or at the start of the turn after the player got this trait during the game) the traits are gained at once.
- With `iTurns` 0, the traits are gained the first time and are not replaced. With several traits, the interval is the shortest of the values of 1 or more; if all are 0 nothing is replaced. The text says "gains one basic trait at random (does not change)".
- The candidates are the basic traits that the player does not have in other ways (leader, civilization, conditions, civics and so on), and the traits gained last time are candidates again. If there are not enough, as many as possible are given. If the same trait is chosen again it is kept, and its effects and `PyOnLost` / `PyOnGained` do not run.
- If the player loses this trait, all the gained traits are removed at the start of the next turn.
- With several traits, the counts are summed and the interval is the shortest.
- The player gets a message with the traits that were gained.
- The text shows, for example, "Every 3 turns you gain 3 basic traits at random (they replace the traits gained last time)"; the number of turns reflects the game speed.
- Python: `CvTraitInfo.isRandomBasicTraits()`, `getRandomBasicTraitTurns()` (`iTurns`, before the game speed), `getRandomBasicTraitCount()`, `CyPlayer.isRandomBasicTrait(eTrait)`, `getRandomBasicTraitTurn()`.

```xml
<TraitGain>
	<RandomBasic>
		<iTurns>3</iTurns>
		<iCount>2</iCount>
	</RandomBasic>
</TraitGain>
```

### TraitInfo/TraitGain/OnFriendly

- Value: a node with `bAll` (optional, default 0). If the node is there it is on.
- At the start of your turn, for each AI player that you have met (living, not human, not barbarian) whose true attitude toward you is Friendly (the automatic Friendly of a teammate or vassal does not count), you gain basic traits of that leader and civilization that you do not have. `bAll` 0 gives one at random, `bAll` 1 gives all.
- **Only once for each AI:** it is marked when the AI becomes Friendly, and if the AI stops being Friendly and becomes Friendly again, nothing is gained again. It is marked also when all the candidates were duplicates and nothing was gained.
- If you get the trait while an AI is already Friendly, you gain at the start of the next turn.
- With several traits, if any has `bAll` 1, all are gained.
- The player gets a message, for example "You became friends with Tokugawa Ieyasu and gained the Aggressive trait!".
- Python: `CvTraitInfo.isGainTraitsOnFriendly()`, `isGainTraitsOnFriendlyAll()`, `CyPlayer.isFriendlyTraitGainedFrom(ePlayer)`.

```xml
<TraitGain>
	<OnFriendly>
		<bAll>1</bAll>
	</OnFriendly>
</TraitGain>
```
