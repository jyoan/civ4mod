# Trait tags: economy

Tags this mod adds to `TraitInfo` in `CIV4TraitInfos.xml` (the schema is `CIV4CivilizationsSchema.xml`) about yields, commerce, happiness, health, specialists, great people, golden ages and trade routes. Every tag is optional and a tag you leave out is 0, false, or an empty list. Write the tags in the order of the schema, which has headings (for example "Happiness and health" and "Yields and commerce") to show where a new tag goes.

Common rules:

- A trait comes from a leader or from a civilization, and the values of all the traits that a player has are added up.
- In a list of `<iYield>`, the order is food, production, commerce. In a list of `<iCommerce>`, the order is gold, research, culture, espionage. A list can be shorter than the number of entries; the rest is 0.
- Many tags are the trait versions of tags of civics or buildings, with the same name and the same effect. Their texts reuse the texts of the civic or the building.
- **Existing saved games:** a value that is added to the player when the game starts, or when the trait is gained (marked "start" in the tables below), is not given to a saved game that was started without it, so check these in a new game. A trait that the player gains during a game adds and removes these values correctly. All other values are computed each time, so they also work in existing saved games (except that the yield of a tile is saved in the game, so it is updated when the tile is calculated again).

## Tags that work like civic and building tags

The effect is the same as the tag with the same name in `CivicInfo` or `BuildingInfo`. They are applied to the whole civilization.

| Tag | Value | Meaning | Existing saves |
|---|---|---|---|
| `iFreeExperience` | int | Experience of new units. Only units that are trained in cities, not units that are given at the start of the game. | start |
| `iMilitaryProductionModifier` | int (%) | Production of military units. For the other units, see `iNonMilitaryProductionModifier` below. | start |
| `iImprovementUpgradeRateModifier` | int (%) | Growth speed of improvements like cottages. | start |
| `iDistanceMaintenanceModifier` | int (%) | Maintenance by distance to the capital. | start |
| `iNumCitiesMaintenanceModifier` | int (%) | Maintenance by the number of cities. | start |
| `iWarWearinessModifier` | int (%) | War weariness. | start |
| `iFreeSpecialist` | int | Free specialists in all cities. | start |
| `iTradeRoutes` | int | Trade routes of all cities. | start |
| `iExpInBorderModifier` | int (%) | Combat experience within your borders. | start |
| `YieldModifiers` | `<iYield>` list | Yield modifier (%) of all cities. | start |
| `SpecialistExtraCommerces` | `<iCommerce>` list | Commerce of each specialist (of any kind). | start |
| `SpecialistExtraYields` | `<iYield>` list | Yield of each specialist (of any kind). | start |
| `YieldChanges` | `<iYield>` list | Yield of all cities, flat. | live |
| `iGoldenAgeModifier` | int (%) | Length of golden ages. | start |
| `iStateReligionHappiness` | int | Happiness in cities where the state religion has spread. | start |
| `iStateReligionHealth` | int | Health in cities where the state religion has spread (a negative value is unhealthiness). | live |
| `iStateReligionGreatPeopleRateModifier` | int (%) | Great person rate in cities where the state religion has spread. | start |
| `iStateReligionUnitProductionModifier` | int (%) | Unit production in those cities. | start |
| `iStateReligionBuildingProductionModifier` | int (%) | Building production in those cities. | start |
| `iStateReligionFreeExperience` | int | Experience of units trained in those cities. | start |
| `iNonStateReligionHappiness` | int | Happiness for each religion in a city that is not the state religion. | live |
| `FeatureHappinessChanges` | list of `<FeatureHappinessChange>` (`<FeatureType>`, `<iHappinessChange>`) | Happiness for each such feature in the city area. | live |
| `iCoastalTradeRoutes` | int | Trade routes of all coastal cities. | start |
| `iTradeRouteModifier` | int (%) | Income of trade routes. | live |
| `iForeignTradeRouteModifier` | int (%) | Income of trade routes with foreign cities. | live |
| `iAllCityDefense` | int (%) | Defense of all cities. | start |
| `iBombardDefense` | int (%) | Reduces how much bombardment lowers the defense of the cities (as the building tag; it does not work against gunpowder units, as in the base game). | live |
| `iEspionageDefense` | int (%) | Defense against espionage. | live |
| `iLargestCityHappiness` | int | Happiness in the largest cities (by population, as many cities as the map allows). | start |
| `iHappyPerMilitaryUnit` | int | Happiness for each military unit in a city. | start |
| `bNoUnhealthyPopulation` | boolean | No unhealthiness from population. | start |
| `bBuildingOnlyHealthy` | boolean | No unhealthiness from buildings. | start |
| `iFoodKept` | int (%) | Food that is kept after a city grows, in all cities (with the buildings, up to 100). | live |

- The health of `iStateReligionHealth` is shown in the health breakdown as "by the state religion (trait)".
- `iTradeRouteModifier` is shown in the trade route text as "by the trait".
- The text of each tag is the text of the civic or building tag.

```xml
<YieldModifiers>
	<iYield>0</iYield>
	<iYield>10</iYield>
</YieldModifiers>
<iFreeExperience>2</iFreeExperience>
```

## Yields of tiles

These tags add to the yield of tiles in the territory of the player. They are computed together with the yield of improvements and roads, so they also count for the thresholds of the Financial trait and for the check of a golden age. The yield of a tile is saved in the game, so in an existing saved game it changes only when the tile is calculated again.

All the lists of `<Yields>` or `<ImprovementYields>` use the order food, production, commerce.

### TraitInfo/TerrainYieldChanges, FeatureEffects/YieldChangeList

- `TerrainYieldChanges`: a list of `<TerrainYieldChange>` with `<TerrainType>` and `<Yields>`.
- `FeatureEffects/YieldChangeList`: a list of `<FeatureYieldChange>` with `<FeatureType>` and `<Yields>`. It is inside the node `FeatureEffects`, which has other effects of features.
- `TERRAIN_HILL` and `TERRAIN_PEAK` mean **hill tiles and peak tiles** (they are not the terrain of a tile in the base game). A hill tile gets the value of its base terrain and the value of the hill.
- A tile that cannot be passed (a peak or ice) has no yield in the base game; for it only the value of the peak and of the feature that makes it impassable (ice) work, not the terrain below. If a tile has a yield, a city can work it, so **a city can work peaks and ice**.
- The terrain and the feature of a tile are both added.
- The text uses the text of the civics, for example "+1 production more than: Snow, Tundra".

```xml
<TerrainYieldChanges>
	<TerrainYieldChange>
		<TerrainType>TERRAIN_PEAK</TerrainType>
		<Yields>
			<iYield>0</iYield>
			<iYield>1</iYield>
		</Yields>
	</TerrainYieldChange>
</TerrainYieldChanges>
<FeatureEffects>
	<YieldChangeList>
		<FeatureYieldChange>
			<FeatureType>FEATURE_FOREST</FeatureType>
			<Yields>
				<iYield>0</iYield>
				<iYield>0</iYield>
				<iYield>1</iYield>
			</Yields>
		</FeatureYieldChange>
	</YieldChangeList>
</FeatureEffects>
```

### TraitInfo/TerrainYieldChangesPerEra

- Value: a list of `<TerrainYieldChangePerEra>` with `<TerrainType>` and `<Yields>`.
- The same as `TerrainYieldChanges`, but the value is multiplied by the present era of the player (Ancient 0, Classical 1, and so on) and added to the same tile. The yields are computed again when the era changes.
- The text is a separate line, "+1 commerce more than Peak for each era".
- Python: `CvTraitInfo.getTerrainYieldChangePerEra(eTerrain, eYield)`.

### TraitInfo/ImprovementYieldChanges, RiverPlotYieldChanges

- `ImprovementYieldChanges`: the same as the civic tag: a list of `<ImprovementYieldChange>` with `<ImprovementType>` and `<ImprovementYields>`. It is added to the yield of the improvement of the owner (also shown in the help text of a worker action, "+N with this improvement").
- `RiverPlotYieldChanges`: the same as the building tag: a list of `<iYield>`. It is added to passable tiles along a river, as for buildings.
- The text of the improvements is in the same line as the terrains and features. The river is shown as "River tiles: +1 food".

### TraitInfo/Water

A node with four tags for water.

| Tag | Value | Meaning |
|---|---|---|
| `RiverEdgeYieldPercents` | `<iYield>` list | Yield by the number of the edges of a tile along which a river flows (0 to 4; only the edges between land tiles). The value is the percent of the yield for each river edge; it is multiplied by the number of edges, divided by 100 and rounded down. 100 gives +1 for each edge, 34 gives +1 for 3 edges, 50 gives +1 for 2 edges. It is added to passable tiles along a river in the territory of the player. |
| `LakeYieldChanges` | `<iYield>` list | Yield of lake tiles in the territory of the player. A lake is a small body of water (not larger than `LAKE_MAX_AREA_SIZE`). |
| `LakeYieldChangesPerEra` | `<iYield>` list | The same as `LakeYieldChanges`, multiplied by the present era. |
| `LongAqueduct` | node | Aqueducts reach distant water sources (next section). |

- The text of `RiverEdgeYieldPercents` shows the values for 1, 2, 3 and 4 edges, for example "Tiles with 1, 2, 3, 4 river edges: 0, 0, +1, +1 food".
- Python: `CyPlot.getRiverEdgeCount()`, `CvTraitInfo.getRiverEdgeYieldPercent(i)`, `CyPlayer.getTraitRiverEdgeYieldPercent(eYield)`, `CvTraitInfo.getLakePlotYieldChangePerEra(eYield)`.

```xml
<Water>
	<RiverEdgeYieldPercents>
		<iYield>34</iYield>
	</RiverEdgeYieldPercents>
	<LakeYieldChanges>
		<iYield>0</iYield>
		<iYield>1</iYield>
	</LakeYieldChanges>
</Water>
```

#### TraitInfo/Water/LongAqueduct

The aqueduct of a city reaches a water source far away (v2).

| Tag | Value | Meaning |
|---|---|---|
| `BuildingClassType` | building class | It works only while the city has this building (not when obsolete). Only the aqueduct of the base game has the aqueduct graphics. |
| `iRange` | int (at most 4) | The distance searched for a water source. |
| `bFreshWater` | boolean | The tiles of the watercourse and the tiles next to them have fresh water, which counts for irrigation and the health of cities. |
| `iHealthPerPlot` | int | Health of the city per tile of distance to the source (the length is 1 to 4). |
| `PlotYieldChanges` | `<iYield>` list | Yields of your tiles on the watercourse and of the source tile at its end, once however many watercourses pass. Impassable tiles such as peaks get none. |

- The **source** is the farthest peak, lake or oasis (a feature that gives fresh water) within the range. Sources behind the sea are not chosen. If there is none, an adjacent hill is a source of length 1.
- The **watercourse** is the tiles on the straight line between the city and the source (without the two ends).
- With several traits, `iRange` is the largest, health and yields are added, and `bFreshWater` is on if any has it.
- Selecting a settler or your city shows the watercourse and the source on a lens. The AI counts it when it rates city sites and aqueducts.
- `CIV4DetailManager.xml` is changed so that the graphics can stretch. Keep `AQUEDUCT_PLOT_SEARCH_DIST` at 4, the same as the largest distance of the DLL.
- Python: `CvTraitInfo.getLongAqueductRange()`, `getLongAqueductBuildingClass()`, `isLongAqueductFreshWater()`, `getLongAqueductHealthPerPlot()`, `getLongAqueductPlotYieldChange(eYield)`, `CyCity.getAqueductLength()`, `CyPlot.isAqueduct()`.

```xml
<Water>
	<LongAqueduct>
		<BuildingClassType>BUILDINGCLASS_AQUEDUCT</BuildingClassType>
		<iRange>4</iRange>
		<bFreshWater>1</bFreshWater>
		<iHealthPerPlot>1</iHealthPerPlot>
		<PlotYieldChanges>
			<iYield>0</iYield>
			<iYield>0</iYield>
			<iYield>1</iYield>
		</PlotYieldChanges>
	</LongAqueduct>
</Water>
```

### TraitInfo/BonusCountYields

As with the corporations, the yields of a city grow with the number of copies of each resource it can use (v2).

- Value: a list of `<BonusCountYield>` (`<BonusType>` and `<YieldsProduced>`). The `<iYield>` values are food, production and commerce, in 1/100 as for the corporations (50 = 0.5).
- The count includes developed resources, resources connected through the trade network and imported, and resources absorbed by a changing improvement (`Transform`).
- Each yield is added up and then rounded up. There is no maintenance cost. The percentage modifiers of buildings apply.
- The help shows one line per yield and value. Python: `CvTraitInfo.getBonusCountYield(iBonus, iYield)`.

```xml
<BonusCountYields>
	<BonusCountYield>
		<BonusType>BONUS_WHEAT</BonusType>
		<YieldsProduced><iYield>50</iYield><iYield>0</iYield><iYield>0</iYield></YieldsProduced>
	</BonusCountYield>
</BonusCountYields>
```

### TraitInfo/BonusYieldChanges

- Value: a list of `<BonusYieldChange>` with `<BonusType>` and `<Yields>`.
- It is added to the yield of tiles in the territory of the player that have the resource. The resource must be visible to the owner of the tile (the owner has the technology that shows it); whether it can be used (improvement, technology) does not matter.
- The text is in the same line as the terrains, the features and the improvements.

### TraitInfo/ImprovedBonusYieldChanges

- Value: a list of `<ImprovedBonusYieldChange>` with `<BonusType>` and `<Yields>`.
- It is added to the yield of the improvement, when the tile has the resource and the improvement is one that uses it (a mine for gold, a farm for wheat). The owner of the improvement must have the trait, and the resource must be visible to the owner. It also appears in the help text of the worker action.
- `BonusYieldChanges` does not ask for an improvement.
- For a bonus that works only in peace, use `ConditionalFreeTraits` with `bAtPeace`.
- The text is, for example, "+3 commerce more than the following developed resources: Copper, ...", one line for each yield and value.

```xml
<ImprovedBonusYieldChanges>
	<ImprovedBonusYieldChange>
		<BonusType>BONUS_COPPER</BonusType>
		<Yields>
			<iYield>0</iYield>
			<iYield>0</iYield>
			<iYield>3</iYield>
		</Yields>
	</ImprovedBonusYieldChange>
</ImprovedBonusYieldChanges>
```

## Specialists and great people

### TraitInfo/SpecialistYieldChanges, SpecialistCommerceChanges

- Yield and commerce for **each kind** of specialist (`SpecialistExtraCommerces` is the same for all the specialists).
- `SpecialistYieldChanges`: a list of `<SpecialistYieldChange>` with `<SpecialistType>` and `<YieldChanges>` (the same format as the building tag).
- `SpecialistCommerceChanges`: a list of `<SpecialistCommerceChange>` with `<SpecialistType>` and `<CommerceChanges>`.
- It is added for each specialist of that kind, and for each great person settled in a city (a free specialist).
- The commerce is added to the base commerce of the city, and is shown in the commerce breakdown and in the estimate of the AI.
- The text is one line for each specialist, for example "Scientist: +1 food".
- Existing saves: start.
- Python: `CvTraitInfo.getSpecialistYieldChange(eSpecialist, eYield)`, `getSpecialistCommerceChange(eSpecialist, eCommerce)`, `CyPlayer.getSpecialistTypeExtraCommerce(eSpecialist, eCommerce)`.

```xml
<SpecialistCommerceChanges>
	<SpecialistCommerceChange>
		<SpecialistType>SPECIALIST_SCIENTIST</SpecialistType>
		<CommerceChanges>
			<iCommerce>0</iCommerce>
			<iCommerce>0</iCommerce>
			<iCommerce>2</iCommerce>
		</CommerceChanges>
	</SpecialistCommerceChange>
</SpecialistCommerceChanges>
```

### TraitInfo/SpecialistSlotChanges

- Value: a list of `<SpecialistSlotChange>` with `<SpecialistType>` and `<iSlots>`.
- All cities get this many more slots for that specialist (added to the slots of buildings, `SpecialistCounts`). The city screen, the AI and Python use it.
- `-1` (a negative value) is unlimited slots, as the Caste System civic. If any trait has `-1`, the slots are unlimited.
- If the trait is lost and the specialists are over the slots, they become citizens again, as in the base game.
- You cannot say "only in the capital".
- The text shows the slots that are added, and "unlimited" for `-1`.
- Python: `CyPlayer.getTraitSpecialistSlotChange(eSpecialist)`, `CvTraitInfo.getSpecialistSlotChange(i)`.

### TraitInfo/SpecialistGreatPeoplePoints

- Value: a list of `<SpecialistGreatPeoplePoint>` with `<SpecialistType>`, `<UnitClassType>` and `<iGreatPeoplePoints>` (v3).
- Each of these specialists gives the city points for that great person every turn. A normal specialist of the base game gives 3.
- In the base game, a great person who has joined a city gives no great people points. With this tag they can (for example, a settled Great Scientist attracts the next one).
- The names of the settled great people are `SPECIALIST_GREAT_PRIEST`, `SPECIALIST_GREAT_ARTIST`, `SPECIALIST_GREAT_SCIENTIST`, `SPECIALIST_GREAT_MERCHANT`, `SPECIALIST_GREAT_ENGINEER`, `SPECIALIST_GREAT_GENERAL` and `SPECIALIST_GREAT_SPY`.
- It also works for the normal specialists: the points are added to those of the base game.
- The modifiers (%) of the great people rate apply.
- If a trait is gained or lost during the game, the points of the specialists that are there are added or removed at once. If you change this value in the XML of a trait that a player already has, check it in a new game.
- The text is, for example, "Each settled Great Scientist: +3 points of Great Scientist". The help of the specialist shows it too.
- Python: `CvTraitInfo.getNumSpecialistGreatPeoplePoints()`, `getSpecialistGreatPeopleSpecialist(i)`, `getSpecialistGreatPeopleUnitClass(i)`, `getSpecialistGreatPeoplePoints(i)`.

```xml
<SpecialistGreatPeoplePoints>
	<SpecialistGreatPeoplePoint>
		<SpecialistType>SPECIALIST_GREAT_SCIENTIST</SpecialistType>
		<UnitClassType>UNITCLASS_SCIENTIST</UnitClassType>
		<iGreatPeoplePoints>3</iGreatPeoplePoints>
	</SpecialistGreatPeoplePoint>
</SpecialistGreatPeoplePoints>
```

### TraitInfo/ImprovementSpecialistThresholds

- Value: a list of `<ImprovementSpecialistThreshold>` with `<ImprovementType>` and `<iThreshold>` (v3).
- A city has one free specialist for every `iThreshold` of the improvement around it (rounded down). No building is needed.
- It counts the improvements on the plots that the city uses, also those where no citizen works.
- A unique improvement (`ReplacedImprovement`) also counts as the improvement it replaces. Each stage of an improvement that grows (cottage to town) is a different improvement.
- Each improvement is counted by itself. If several traits have the same improvement, their specialists are added.
- The workers of the AI like the improvement a little more.
- The text is, for example, "+1 Free Specialist for every 3 of this improvement around a city: Farm".
- Python: `CvTraitInfo.getImprovementSpecialistThreshold(iImprovement)` (0 if there is none).

```xml
<ImprovementSpecialistThresholds>
	<ImprovementSpecialistThreshold>
		<ImprovementType>IMPROVEMENT_FARM</ImprovementType>
		<iThreshold>3</iThreshold>
	</ImprovementSpecialistThreshold>
</ImprovementSpecialistThresholds>
```

### TraitInfo/CapitalBuildingEffects (v3)

A list of effects that the capital gets for each building of a class in the other cities.

| Tag of `CapitalBuildingEffect` | Meaning |
|---|---|
| `BuildingClassType` | The class of the buildings to count (required). A unique building counts as its class. |
| `iFreeSpecialist` | Free specialists in the capital (0 or more). |
| `iHappiness`, `iHealth` | Happiness and health in the capital (0 or more). |
| `YieldChanges` | Yields of the capital: a list of `<iYield>` (food, production, commerce). |
| `CommerceChanges` | Commerce of the capital: a list of `<iCommerce>` (gold, research, culture, espionage). |

- A building in the capital and an obsolete building do not count.
- When the capital moves, the effects move with it.
- **AI:** its other cities prefer the building.
- The text shows a line for each item.
- Python: `CvTraitInfo.getNumCapitalBuildingEffects()`, `getCapitalBuildingEffectClass(i)`, `getCapitalBuildingEffectSpecialist(i)`, `getCapitalBuildingEffectHappiness(i)`, `getCapitalBuildingEffectHealth(i)`, `getCapitalBuildingEffectYield(i, iYield)`, `getCapitalBuildingEffectCommerce(i, iCommerce)`.

```xml
<CapitalBuildingEffects>
	<CapitalBuildingEffect>
		<BuildingClassType>BUILDINGCLASS_CASTLE</BuildingClassType>
		<iFreeSpecialist>1</iFreeSpecialist>
		<iHappiness>1</iHappiness>
		<iHealth>1</iHealth>
	</CapitalBuildingEffect>
</CapitalBuildingEffects>
```

### TraitInfo/GreatPeopleClassRateModifiers

- Value: a list of `<GreatPeopleClassRateModifier>` with `<UnitClassType>` and `<iGreatPeopleRateModifier>`.
- The great person points that specialists and buildings give for a great person of that class are multiplied by this percent. It is used both for the chance that that great person is born, and for the total great person points of the city.
- The great person breakdown shows "by the modifier of the kind (trait)".

### TraitInfo/GoldenAge

A node about golden ages. All its tags are optional.

| Tag | Value | Meaning |
|---|---|---|
| `iGreatPeopleRateModifier` | int (%) | Great person points of all cities during a golden age, added to the +100% of the base game. It is shown in the breakdown as part of "by the golden age". |
| `UnitClasses` | list of `<UnitClassType>` | Units of these classes can start a golden age like great people. The action button, the number needed and the choice of the great people consumed are as in the base game. |
| `iUnitsChange` | int | Added to the number of great people that a golden age needs (the base game: 1 + the number of golden ages started by great people). At least 1. -1 gives 1, 1, 2, 3, ... |

- For `UnitClasses`: the check that the units are of different kinds is made by the unit type, so a great general counts as one kind, different from a great scientist (two great generals are not two kinds). It only works for units of the player who has the trait. The AI does not consider this tag.
- For `iUnitsChange`: golden ages that do not use great people (buildings, events) are not counted, as in the base game.
- Other tags of this node are in other chapters of the manual.

```xml
<GoldenAge>
	<iGreatPeopleRateModifier>50</iGreatPeopleRateModifier>
	<iUnitsChange>-1</iUnitsChange>
	<UnitClasses>
		<UnitClassType>UNITCLASS_GREAT_GENERAL</UnitClassType>
	</UnitClasses>
</GoldenAge>
```

### TraitInfo/GreatPeopleHurry

- Value: a node with `iGoldPerPoint` and `UnitClassType` (optional).
- The player can **buy a great person** with gold. Click the great person progress bar on the city screen (in the base game nothing happens), and a window asks for confirmation. When the player says yes, the missing great person points (the threshold minus the present points) are paid for in gold, and a great person is born at once.
- The price is the missing points times `iGoldPerPoint`. The points needed grow each time a great person is born, so the price grows too. The game speed is in the threshold.
- If `UnitClassType` is written, all the bought points go to the unit of that class of the civilization (so a unique great person works), and that great person is always the one that is born. The points of the other kinds are lost, as in a normal birth.
- If it is left out (or the civilization has no unit of that class), the points are divided by the shares of the present kinds, and the great person is chosen by the same lottery as in the base game.
- It cannot be used when the city has no points in any kind, or when the gold is not enough. The hover text of the bar shows the price or the reason.
- After buying, the bar is 0, so a city can buy once in a turn.
- It also works in a city in disorder.
- `iGoldPerPoint` is the sum of the traits (0 or less cannot use it). The class is that of the first trait that has a positive `iGoldPerPoint` and a class.
- It is synchronized in multiplayer. The AI does not use it.
- Python: `CvTraitInfo.getGreatPeopleHurryGold()`, `getGreatPeopleHurryUnitClass()`, `CyPlayer.getGreatPeopleHurryGold()`, `getGreatPeopleHurryUnit()` (-1 is by shares), `CyCity.getTotalGreatPeopleUnitProgress()`, `getGreatPeopleHurryPoints()`, `getGreatPeopleHurryCost()`, `canHurryGreatPeople()`, `hurryGreatPeople()` (call the last one on every computer in multiplayer).

```xml
<GreatPeopleHurry>
	<iGoldPerPoint>3</iGoldPerPoint>
	<UnitClassType>UNITCLASS_ARTIST</UnitClassType>
</GreatPeopleHurry>
```

### TraitInfo/iGreatPeopleToCapitalPercent (v3)

- Value: an integer (%). Several traits add up.
- Each turn this share of the great person points of the other cities goes to the capital, and the great people are born there. In the base game each city stores its own points.
- The points of each kind of great person move too, so the specialists and the wonders of the whole empire decide which kind is born.
- Below 100, the rest of the points is lost.
- The great person rate of a city, such as that of the National Epic, works on the points of that city only.
- While there is no capital, each city stores its own points as in the base game.
- The great person bar on the city screen shows the bar of the capital in every city. In the capital, the "+N/Turn" and the number of turns include the points of the other cities.
- **AI:** it looks at the bar of the capital when it chooses specialists.
- Python: `CvTraitInfo.getGreatPeoplePoolPercent()`, `CyCity.getGreatPeoplePoolProgress()`, `getGreatPeopleBarRate()`.

```xml
<iGreatPeopleToCapitalPercent>100</iGreatPeopleToCapitalPercent>
```

### TraitInfo/bUnsettleGreatPeople, UnsettleSpecialists

- `bUnsettleGreatPeople`: boolean. The player can turn a great person that is settled in a city back into a unit.
- `UnsettleSpecialists`: a list of `<SpecialistType>`. The same, but only for great people that settled as the specialists that are written. If either tag allows it, the player can do it.
- Click the icon of a settled specialist at the bottom right of the city screen (in the base game nothing happens). A window asks for confirmation; when the player says yes, one free specialist is removed and a great person unit appears in that city. The unit is the same as that of kidnapping (the unique unit of the civilization).
- The unit can move from that turn, and can be used for anything (a technology, a golden age, settling in another city) without limits.
- The number that can be turned back is the number of free specialists that do not come from buildings (those from events count).
- A world unit (`iMaxGlobalInstances`) can also be turned back. The limit of the base game counts the units that were built and does not go down, so a unit that settled cannot be built again, and turning it back does not change the count.
- It is synchronized in multiplayer. The AI does not use it.
- The text of `UnsettleSpecialists` is not shown when `bUnsettleGreatPeople` is set.
- Python: `CvTraitInfo.isUnsettleGreatPeople()`, `isUnsettleSpecialist(eSpecialist)`, `CyPlayer.isUnsettleGreatPeople()`, `canUnsettleSpecialist(eSpecialist)`, `CyCity.canUnsettleGreatPerson(eSpecialist)`, `unsettleGreatPerson(eSpecialist)` (call the last one on every computer in multiplayer).

```xml
<UnsettleSpecialists>
	<SpecialistType>SPECIALIST_ARTIST</SpecialistType>
</UnsettleSpecialists>
```

## Commerce, gold and production

### TraitInfo/GoldInterest

- Value: a node with `iPercent` (needed) and `iMax` (optional).
- Interest on the treasury. Each turn the player gets `iPercent`% of the gold in the treasury (rounded down), at most `iMax` gold in one turn (no limit when left out, -1 or 0).
- With several traits, the interest is computed for each trait and added. If the treasury is 0 or less, the interest is 0.
- It is part of the income of a turn, so it is in the gold per turn at the top of the screen and in the estimate of the AI. The Financial Advisor shows a line "Interest" in the income.
- The text is, for example, "Each turn you get 3% of the treasury as gold (at most 25)".

```xml
<GoldInterest>
	<iPercent>3</iPercent>
	<iMax>25</iMax>
</GoldInterest>
```

### TraitInfo/iTradeRouteCulturePercent (v4)

- Value: int (%). This part of the culture that a city makes each turn also goes, as the player's culture, to the foreign cities on the trade routes of the city. The city itself loses nothing.
- The land around the foreign city gets the same amount, as far as the level of the player's culture in that city reaches.
- The culture works by the rules of the base game: unhappiness from foreign culture, revolts and borders. The other side can stop it by ending the open borders, or with a civic that stops foreign trade (Mercantilism).
- The help of a trade route in the city screen shows how much culture goes to the other city.
- Python: `CvTraitInfo.getTradeRouteCulturePercent()`.

### TraitInfo/iTradeRouteCultureToCapitalPercent (v4)

- Value: int (%). This part of the culture that the foreign cities on the trade routes of all your cities make each turn also goes to your capital. Those cities lose nothing.
- The culture modifiers of the capital (cathedrals and so on) do not multiply it.
- The number of the culture in the city screen of the capital has it; the help of the culture bar and that of a trade route show where it comes from.
- Python: `CvTraitInfo.getTradeRouteCultureToCapitalPercent()`, `CyCity.getCultureIncomeTimes100()` (the culture a turn, with what goes to the capital).

### TraitInfo/bKeepTradeRoutesDuringWar (v4)

- Value: boolean. A war does not cut the trade routes with foreign cities that existed when it was declared. This holds only for the routes of the player with the trait; the other side loses its own.
- No new trade route with another city of the enemy starts during the war. After a peace the routes stay until there are open borders again.
- The game chooses trade routes by their income, as always, so a better route can take the place of such a route. They stop during a blockade of the port, during disorder, and while either side has Mercantilism.
- Python: `CvTraitInfo.isKeepTradeRoutesDuringWar()`.

```xml
<iTradeRouteCulturePercent>20</iTradeRouteCulturePercent>
<iTradeRouteCultureToCapitalPercent>20</iTradeRouteCultureToCapitalPercent>
<bKeepTradeRoutesDuringWar>1</bKeepTradeRoutesDuringWar>
```

### TraitInfo/TransitTrade (v4)

The player gains from the trade between two other civilizations when it can trade with both of them (open borders, and nobody has Mercantilism). The two lose nothing.

| Tag | Value | Meaning |
|---|---|---|
| `iTradeRoutePercent` | int (%) | This share of the commerce that the trade routes between the two make each turn, in both directions, comes as gold. |
| `iMaxGold` | int | The most gold of this kind in one turn. No limit when left out or -1. |
| `bSupplyBonuses` | boolean | The resources that one of the two gives to the other in a deal also come to your capital. |
| `iMaxBonuses` | int | The most of each kind of resource. No limit when left out or -1. |

- These resources cannot be traded to other civilizations.
- The effect changes at once when a deal begins or ends. The gold is also counted again at the start of your turn.
- With several traits the gold is added, and the largest limit counts for the resources.
- The Financial Advisor shows the gold as "Transit Trade".
- Python: `CyPlayer.getTransitTradeGold()`, `getTransitBonus(eBonus)`, and in `CvTraitInfo` `isTransitTrade()`, `getTransitTradeRoutePercent()`, `getTransitTradeMaxGold()`, `isTransitTradeSupplyBonuses()`, `getTransitTradeMaxBonuses()`.

```xml
<TransitTrade>
	<iTradeRoutePercent>10</iTradeRoutePercent>
	<bSupplyBonuses>1</bSupplyBonuses>
	<iMaxBonuses>1</iMaxBonuses>
</TransitTrade>
```

### TraitInfo/IncomingTradeRoutes (v4)

The trade routes of the cities of other civilizations to the cities of the player. In the base game only the city that chooses a partner gets the income of the route.

| Tag | Value | Meaning |
|---|---|---|
| `bPreferred` | boolean | The cities of a civilization that can trade with you (open borders, and nobody has Mercantilism) give their foreign trade routes to your cities before those of anyone else. Their routes inside their own country do not change. |
| `iTradeRoutePercent` | int (%) | This share of the commerce that other civilizations make each turn from their trade routes to your cities comes as gold. They lose nothing. |
| `iMaxGold` | int | The most gold of this kind in one turn. No limit when left out or -1. |

- A city is on one trade route of each other civilization at most. When you have too few cities, the other routes stay with other civilizations.
- `bPreferred` alone does not bring you any income: use it together with `iTradeRoutePercent`.
- The routes change when the other civilization chooses them again (at the start of its turn, with open borders and so on). The gold is counted at the start of your turn and when a deal begins or ends.
- With several traits the gold is added. Between two civilizations with `bPreferred` the income decides, as always.
- The help of the trade route in the city screen of the other civilization gives the reason. The Financial Advisor shows the gold as "Trade Routes of Others".
- Python: `CyPlayer.getIncomingTradeGold()`, and in `CvTraitInfo` `isIncomingTradeRoutesPreferred()`, `getIncomingTradeRoutePercent()`, `getIncomingTradeMaxGold()`.

```xml
<IncomingTradeRoutes>
	<bPreferred>1</bPreferred>
	<iTradeRoutePercent>25</iTradeRoutePercent>
</IncomingTradeRoutes>
```

### TraitInfo/iDebtTurns

- Value: int (turns) (v3). Without it 0, which is the rule of the base game.
- Debt. A loss at the end of a turn can take the treasury below 0. In the base game the treasury stops at 0 and the units go on strike.
- The limit is `iDebtTurns` turns of your expenses: the upkeep of the cities, the units and the civics, with inflation (the expenses of the Financial Advisor without the payments to other civilizations). It grows with the empire and the era. The tax rate does not change it.
- In a turn with a loss beyond the limit, the treasury stops at the limit and the strike of the base game starts (if it goes on, units are disbanded from the second turn).
- While the treasury is below 0, the player cannot pay for anything (rushing with gold, upgrades, trades). What costs no gold, such as rushing with population, still works.
- There is no interest. The debt stays until it is paid back, even if the player loses the trait during the game.
- The automatic change of the tax rate (the share of gold goes up when the treasury would fall below 0) also waits until the limit. The AI does not make debts on purpose: it only has no strike while it makes a loss.
- The gold at the top left of the screen shows the limit too, for example "-240/-300". The Financial Advisor shows the limit.
- The values of several traits are added.
- The text is, for example, "The treasury can go below 0 at the end of a turn without a strike, down to 3 turns of your expenses".
- Python: `CvTraitInfo.getDebtTurns()`, `CyPlayer.getDebtLimit()`.

```xml
<iDebtTurns>5</iDebtTurns>
```

### TraitInfo/iNonMilitaryProductionModifier

- Value: int (%) (v3).
- Production of the units that are not military (`bMilitaryProduction` of the `UnitInfo` is 0). In the base game these are the settler, the workers, the missionaries, the executives and the spy.
- The work boat, the scout and the explorer are military units in the base game (`iMilitaryProductionModifier` counts for them).
- It does not change the part of the production of settlers and workers that comes from food.
- The production breakdown shows "+25% for non-military units".
- Python: `CvTraitInfo.getNonMilitaryProductionModifier()`.

```xml
<iNonMilitaryProductionModifier>25</iNonMilitaryProductionModifier>
```

### TraitInfo/SpecialBuildingProductionModifiers

- Value: a list of `<SpecialBuildingProductionModifier>` with `<SpecialBuildingType>` and `<iProductionModifier>`.
- Production (%) of the buildings of a special building type (`SPECIALBUILDING_TEMPLE` and so on). It is the trait version of `ProductionTraits` of the special building in the base game, and it is added to that value. It appears in the production breakdown and in the trait text in the same line (for example "production speed x2").

### TraitInfo/iCapitalBuildingProductionModifier

- Value: int (%).
- Production of a building in a city that is not the capital, when the capital already has a building of that kind.

### TraitInfo/iPillageGoldModifier, Conquest/iGoldModifier

- `iPillageGoldModifier` (int, %): the gold from pillaging improvements.
- `Conquest/iGoldModifier` (int, %): the gold from conquering a city. It is in the node `Conquest`, which has other tags that are in another chapter.
- The value is multiplied with the result of the Python functions (`doPillageGold`, `doCityCaptureGold`); -100 or less makes it 0.

### TraitInfo/BonusProductionModifiers

- Value: a list of `<BonusProductionModifier>` with `<BonusType>`, `<iProductionModifier>` and `<bWorldWondersOnly>` (optional).
- Production (%) in the cities that can use the resource. Without `bWorldWondersOnly` it works for all units, buildings and projects; with it, only for world wonders (like a building "marble for wonders").
- The production breakdown shows "because it can use X (trait)".

### TraitInfo/FreeBonuses

- Value: a list of `<FreeBonus>` with `<BonusType>` and `<iNumBonuses>`.
- The player has that many of the resource. It is counted in the trade network of the capital like an imported resource, so it moves to a new capital and can be traded.

```xml
<FreeBonuses>
	<FreeBonus>
		<BonusType>BONUS_HORSE</BonusType>
		<iNumBonuses>1</iNumBonuses>
	</FreeBonus>
</FreeBonuses>
```

### TraitInfo/WorldWonderCommerceChanges, GlobalWorldWonderCommerceChanges, WorldWonderYieldChanges, GlobalWorldWonderYieldChanges

The trait versions of the building tags with the same names. The first two use `<iCommerce>` lists, the other two `<iYield>` lists.

- `WorldWonderCommerceChanges`, `WorldWonderYieldChanges`: in each city, for each world wonder in that city.
- `GlobalWorldWonderCommerceChanges`, `GlobalWorldWonderYieldChanges`: in all cities, for each world wonder that the player has.
- Obsolete wonders are counted.
- It is added to the base commerce or yield of the city, apart from the commerce of buildings. The breakdown shows "by the world wonders (trait)".
- The city screen shows the value of each world wonder in the list of buildings (for the per-city tags).

```xml
<WorldWonderCommerceChanges>
	<iCommerce>0</iCommerce>
	<iCommerce>0</iCommerce>
	<iCommerce>2</iCommerce>
</WorldWonderCommerceChanges>
```

### TraitInfo/BuildingEraChanges (v3)

- Value: a list of `<BuildingEraChange>`, each with `BuildingClassType` and one or both of `YieldChanges` (`<iYield>` list) and `CommerceChanges` (`<iCommerce>` list). Optional.
- The buildings of the class give these yields and this commerce again for each new era that the player enters after they were built. With research +2, a library built in the Ancient era gives +2 in the Classical era, +4 in the Medieval era and +6 in the Renaissance. One built in the Medieval era begins with +2 in the Renaissance. Building early and keeping the building pays off.
- It is part of the commerce of the building, so the modifiers of the city apply to it. An obsolete building gives none.
- The year a building was built stays when the city is captured. An old building in a captured city counts the eras that its new owner has entered since that year. A building that is destroyed and built again starts over. A building that is only there for free, by the effect of another building, gets nothing.
- In a save from before this feature, only the eras entered after loading count.
- The AI adds two more eras of it to the value of the building.
- The text shows "Each Library, for each new era since it was built: +2 research". For a player with the trait, the help of the building shows it, too.
- Python: `CvTraitInfo.getBuildingEraYieldChange(iBuildingClass, iYield)`, `getBuildingEraCommerceChange(iBuildingClass, iCommerce)`, `CyCity.getNumErasSinceBuilt(iBuilding)`.

```xml
<BuildingEraChanges>
	<BuildingEraChange>
		<BuildingClassType>BUILDINGCLASS_LIBRARY</BuildingClassType>
		<CommerceChanges>
			<iCommerce>0</iCommerce>
			<iCommerce>2</iCommerce>
		</CommerceChanges>
	</BuildingEraChange>
</BuildingEraChanges>
```

### TraitInfo/NearbyCityCommerce

- Value: a node with `iRange` (tiles) and `CommerceChanges` (`<iCommerce>` list).
- Each city of the player gets the commerce for each other city of the player within `iRange` tiles. The distance is the tile distance (the same shape as the city area; a range of 3 means 37 tiles). Cities across the sea or on another continent are counted. The city itself is not.
- Since v2 it can also be written in a `CityEffect` of [CityEffects](trait-cities.md#traitinfocityeffects). Then only the cities that meet the condition get it (the cities that are counted need not meet it).
- With several traits or items, each counts in its own range, and they are added.
- **`bDoubleInCapital` of v1.0 was removed in v3** (it doubled the value in the capital): write the same `NearbyCityCommerce` once more in a `CityEffect` with `bCapital`.
- It is computed each time, and it is updated when cities are founded or lost, when the capital moves and when the trait changes.
- The breakdown shows "nearby cities (trait)".

```xml
<NearbyCityCommerce>
	<iRange>3</iRange>
	<CommerceChanges>
		<iCommerce>0</iCommerce>
		<iCommerce>0</iCommerce>
		<iCommerce>1</iCommerce>
	</CommerceChanges>
</NearbyCityCommerce>
```

## Happiness and health

### TraitInfo/iWeLoveTheKingChance

- Value: int (%, 0 to 100).
- The chance of a "We Love the King Day". It is decided again each turn. A city that meets the conditions of the base game (not in disorder, no angry citizens, no unhealthiness, population at least `WE_LOVE_THE_KING_POPULATION_MIN_POPULATION`, 8) is first tested with this percent, and if it fails, the test of the base game is made.
- 100 is always (no random number is used). The value is the sum of the traits.

### TraitInfo/HappyYieldPercents, HappyCommercePercents, HealthyYieldPercents, HealthyCommercePercents

- Value: `<iYield>` lists for `HappyYieldPercents` and `HealthyYieldPercents`; `<iCommerce>` lists for `HappyCommercePercents` and `HealthyCommercePercents`.
- For each point of **spare happiness** (happiness minus unhappiness, when positive) or **spare health** (health minus unhealthiness, when positive), the city gets yield or commerce.
- The unit is 1/100: 100 is +1 for each point, 50 is +1 for each 2 points. The values of the traits are summed, multiplied by the spare points, divided by 100 and rounded down.
- It is the opposite of `AngryYieldChanges` and works in the same way. It is calculated at the start of the turn of the city, and when the work of a city of a human player changes.
- The breakdown shows "angry" when there are angry citizens and "spare happiness" when there are none (the same for health).
- It is only for traits (there is no such tag for buildings and civics).
- To make it work only in some eras, use `ConditionalFreeTraits` with `EraMax`.
- The text is, for example, "+1 gold for each spare happiness" and "+0.50 food for each spare health".

```xml
<HealthyYieldPercents>
	<iYield>50</iYield>
</HealthyYieldPercents>
```

### TraitInfo/BuildingHappinessChanges, BuildingHealthChanges

- Value: lists of `<BuildingHappinessChange>` (`<BuildingClassType>`, `<iHappinessChange>`) and `<BuildingHealthChange>` (`<BuildingClassType>`, `<iHealthChange>`).
- Happiness or health of the buildings of that building class. It is the trait version of the civic tag, but it uses the building class, so it works for unique buildings and for buildings of other civilizations that the player learned or conquered.

### TraitInfo/BonusHappinessChanges, BonusHealthChanges

- Value: lists of `<BonusHappinessChange>` (`<BonusType>`, `<iHappinessChange>`) and `<BonusHealthChange>` (`<BonusType>`, `<iHealthChange>`).
- Happiness or health in all the cities that have the resource. For each resource, a positive value is happiness and a negative value is unhappiness.
- The breakdown shows "by the resources (trait)", and the value is also in the resource list of the city screen.

### TraitInfo/iBonusStackLimit

- Value: int. A city with several of the same resource counts its happiness and health as many times as it has it. The value is the largest number counted (2 counts up to two). -1 means no limit, 0 (omitted) means one, as in the base game. With several traits the most generous value counts.
- Each resource after the first counts the whole value of one (of the resource itself, of `BonusHappinessChanges` and `BonusHealthChanges` of buildings, and of the trait tags of the same names).
- The number is what the city can use (in its trade network, including imports and corporations). Resources with `bModifierPerBonus` are not affected (they already count one by one).
- The extra is shown in the line "from resources (trait)". It is computed each time, so it works for old saves too.
- The AI takes into account whether it needs the extra (the room of happiness and health) when it sells and buys resources.
- Python: `CyPlayer.getBonusStackLimit()`.

### TraitInfo/CommerceHappinesses, CommerceHealths

- Value: `<iCommerce>` lists.
- Happiness (or health) by the commerce slider, like the building tag: the value is the happiness for each 100% of the slider (10 means +1 for each 10%). `CommerceHealths` is the health version, which is new in this mod.
- The happiness is added to the line of the base game in the breakdown. The health has its own line, "by the commerce slider (trait)", and is also shown at the slider on the city screen.
- Python: `CvTraitInfo.getCommerceHappiness(i)`, `getCommerceHealth(i)`, `CyPlayer.getTraitCommerceHealth(eCommerce)`.

```xml
<CommerceHappinesses>
	<iCommerce>0</iCommerce>
	<iCommerce>0</iCommerce>
	<iCommerce>10</iCommerce>
</CommerceHappinesses>
```
