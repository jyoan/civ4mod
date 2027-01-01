# Improvement, specialist, civic, resource, event and project tags

Tags this mod adds to the infos of improvements and worker jobs (`CIV4ImprovementInfos.xml`, `CIV4BuildInfos.xml`), specialists (`CIV4SpecialistInfos.xml`), civics (`CIV4CivicInfos.xml`), resources (`CIV4BonusInfos.xml`), event triggers, processes, projects, technologies and units. Every tag is optional. Write the tags in the order of the schemas (`CIV4TerrainSchema.xml` for improvements and resources, `CIV4UnitSchema.xml` for jobs and units, `CIV4GameInfoSchema.xml` for specialists, civics, processes and projects, `CIV4TechnologiesSchema.xml` for technologies).

The mod uses `PrereqOrTraits` in several infos. It is a list of `<TraitType>`: the player must have at least one of the traits (a list that is left out means everyone). Where it is used is noted in each section.

## Improvements

### ImprovementInfo/AdjacentPeakYieldChanges

- Value: an `<iYield>` list (food, production, commerce).
- The improvement gets this yield for each peak next to its tile (8 directions; as for the terraces of the Inca in Civ5).
- The prediction in the text of a job includes it.
- Peaks seldom change in a game, so if a next tile becomes a peak (in the World Builder, for example), the yield is not calculated again until the yield of the tile is calculated again.
- The text of the improvement shows "+1[food] (for each adjacent peak)".

```xml
<AdjacentPeakYieldChanges>
	<iYield>1</iYield>
	<iYield>0</iYield>
	<iYield>0</iYield>
</AdjacentPeakYieldChanges>
```

### ImprovementInfo/AdjacentImprovementYieldChanges, AdjacentFeatureYieldChanges

- Value: lists of `<AdjacentImprovementYieldChange>` (`<ImprovementType>`, `<Yields>`) and `<AdjacentFeatureYieldChange>` (`<FeatureType>`, `<Yields>`; `<Yields>` has `<iYield>` values). (A bonus like the adjacency bonus of Civ6.)
- The improvement gets the yield for each adjacent tile (8 directions) that has that improvement or feature, whoever owns the tile.
- An improvement counts the listed improvement and the ones that it grows into (for a cottage: hamlet, village and town), so for one line of improvements write only the lowest one (if you write both, both are added).
- You can write the improvement itself (the more you place together, the stronger).
- The prediction in the text of a job includes it. When an improvement or a feature changes, the yields of the improvements around it are calculated again.
- The text of the improvement and the Civilopedia show "(for each adjacent X)".

```xml
<AdjacentFeatureYieldChanges>
	<AdjacentFeatureYieldChange>
		<FeatureType>FEATURE_FOREST</FeatureType>
		<Yields>
			<iYield>0</iYield>
			<iYield>1</iYield>
			<iYield>0</iYield>
		</Yields>
	</AdjacentFeatureYieldChange>
</AdjacentFeatureYieldChanges>
```

### ImprovementInfo/iUniqueRange, iMaxPerCity, iMaxPerPlayer

- Value: ints. 0 is no limit. (`iUniqueRange` has the same name as in Caveman2Cosmos.)
- Limits on the number of improvements. They all count one line of improvements (the same final upgrade, such as a cottage and a hamlet). They are checked when the job starts and every turn while the job goes on. The button of the job stays shown but cannot be pressed, and the help of the button shows the reason in red. The growth of an improvement to its upgrade is not limited.
- `iUniqueRange`: it cannot be built within this distance of an improvement of the same line (1 is the 8 tiles next to it).
- `iMaxPerCity`: it cannot be built if each of your cities whose area includes the tile already has this many of the line in its area (where city areas overlap, every one of those cities needs a free place).
- `iMaxPerPlayer`: it cannot be built if your territory already has this many of the line (improvements outside your territory do not count).

```xml
<iUniqueRange>2</iUniqueRange>
<iMaxPerCity>2</iMaxPerCity>
<iMaxPerPlayer>10</iMaxPerPlayer>
```

### ImprovementInfo/iRange, iHealRateChange, iRangeDefenseModifier

- Value: ints. (The names are those of Fall from Heaven 2. There, `iHealRateChange` is only for the unit on the improvement; here it is widened to `iRange`.)
- An effect on the units within `iRange` tiles of the improvement (0 is the tile of the improvement only). It is for the units of **the team that owns the tile** of the improvement: healing (% per turn) and defense (%; it is added to the defense of the tile, so the odds of a combat and the text of the tile show it as part of the terrain defense, and it does not work for units that do not get defense bonuses).
- It does not work while an enemy unit is on the improvement. Effects of several improvements do not add up: the largest (positive) value is used. An improvement outside the territory (no owner) does nothing.

```xml
<iRange>1</iRange>
<iHealRateChange>10</iHealRateChange>
<iRangeDefenseModifier>25</iRangeDefenseModifier>
```

### ImprovementInfo/iPlotVisibilityChange

- Value: int.
- The owner of the tile of the improvement sees up to `PLOT_VISIBILITY_RANGE` (1) + this value tiles from the tile (a watchtower or a beacon). No unit is needed.
- It is different from `iVisibilityChange` of Fall from Heaven 2 and Caveman2Cosmos (the sight of a unit on the improvement).
- **If you change this value in the middle of a game, the sight of existing improvements goes out of step** (check it in a new game).

### ImprovementInfo/iCulture, iCultureRange

- Value: ints. (The names are the same as in Caveman2Cosmos, but the mechanism is different.)
- Each turn, the owner of the tile of the improvement gets `iCulture` culture on each tile within `iCultureRange` tiles (0 is the tile of the improvement only). It also goes onto tiles of other civilizations, so it pushes back their borders.
- The range counts as within the culture range of the owner when the owner of a tile is decided (in the base game, the owner is the civilization with the most culture that includes the tile in the culture range of a city). So borders can spread beyond the culture range of cities.
- **Only improvements in your own territory** do this (an improvement on a tile without an owner does nothing). If the owner of the tile changes, the range goes to the new owner (the surrounding tiles are decided again by the culture of the next turn). If the improvement disappears, the owners of the tiles in the range are decided again at once.
- If `iCulture` is 0, `iCultureRange` does nothing.

```xml
<iCulture>2</iCulture>
<iCultureRange>2</iCultureRange>
```

### ImprovementInfo/bClaimsPlot, Outpost, bUpgradeUnworked (v4)

- `bClaimsPlot` (boolean): if 1, the tile of the improvement becomes your territory, without a city near. To build it on neutral land, set `bOutsideBorders` to 1 as well.
- `Outpost`: a node that limits where the improvement can be built by the distance to cities, and sets the gold for one that is lost. Every child can be left out; only those you write apply. An improvement without `bClaimsPlot` can have it too.
- `bUpgradeUnworked` (boolean): if 1, the improvement grows into its `ImprovementUpgrade` without citizens working it.

| Element of `Outpost` | Type | Default | Meaning |
|---|---|---|---|
| `bOutsideCityRadius` | boolean | 0 | If 1, only outside the city radius of your cities. |
| `iMaxCityDistance` | int | -1 | At most this many tiles from one of your cities. No limit when left out or -1. |
| `iForeignCityExclusionRange` | int | 0 | Not within this many tiles of a city of another civilization (not of the barbarians). When such a city appears later, an improvement with `bClaimsPlot` is lost. 0 is no limit. |
| `iCompensationGold` | int | 0 | The gold you get when an improvement with `bClaimsPlot` is lost to a city or to the culture of another civilization. Scaled by the game speed. |

- An improvement with `bClaimsPlot` is lost when the culture of another civilization takes the tile. A pillaged one gives no gold.
- To allow it on resources only, write no `TerrainMakesValids` (or similar) and list the resources in `BonusTypeStructs` (with `bBonusMakesValid` and `bBonusTrade` set to 1). As any resource, the one of the tile can be used once a road or the like connects it to the capital.
- Give the upgraded improvement `bClaimsPlot` too, or the tile stops being your territory when it grows. How far the borders reach is set by the `iCulture` and `iCultureRange` of each improvement.
- When it is finished and the tile becomes territory, `OnImprovementChanged` (`PyOnImprovementChanged`) of the traits of the builder runs.
- The workers of the AI build an improvement with `bClaimsPlot` on resources outside the city radius.

```xml
<iCulture>20</iCulture>
<iCultureRange>0</iCultureRange>
<bClaimsPlot>1</bClaimsPlot>
<Outpost>
	<bOutsideCityRadius>1</bOutsideCityRadius>
	<iMaxCityDistance>6</iMaxCityDistance>
	<iForeignCityExclusionRange>2</iForeignCityExclusionRange>
	<iCompensationGold>50</iCompensationGold>
</Outpost>
<bUpgradeUnworked>1</bUpgradeUnworked>
```

### ImprovementInfo/bMakesPassable, iPassageMoveCost

- Value: `bMakesPassable` is a boolean, `iPassageMoveCost` is an int.
- An improvement that can be built on a tile that cannot be passed, such as a peak, and lets land units pass over it (a path over a mountain that units walk; for a tunnel through a mountain range see [bTunnel](#improvementinfobtunnel)). The terrain it can be built on is written in `TerrainMakesValids` (for a peak, `TERRAIN_PEAK`).
- Who may pass is decided by the usual rules of borders. `iPassageMoveCost` is an extra movement cost (up to the movement of the unit).
- Roads can be built, and trade routes and resources connect. The tile is still impassable in the other tests, so a city cannot be built and the yield of the tile stays 0.
- Before the improvement is built, only workers that can build it can enter the peak, so peaks in the area where it can be built are also used by the paths of workers.
- If it is pillaged it cannot be passed (units on it can leave). On a finished improvement, units do not take the damage of `Movement/ImpassablePlotPassages` of a promotion, and the movement cost is only `iPassageMoveCost`.
- **It can be used for a water improvement (`bWater` 1)** (like the polders of the Netherlands in Civ6). A lake and the coast are `TERRAIN_COAST`. Land units can walk on the tile and there is no penalty for landing. Citizens can work it without `isWaterWork`, and a blockade does not affect it. Before it is built, only workers can enter that water tile, and only **from land** or from a finished improvement of this kind (so that they cannot walk on the sea). The tiles in the middle of a lake are built one after another from the shore. The workers of the AI build them too. If it is pillaged, the land units on it move to land nearby. The tile is still water, so ships can pass it too.
- The text shows lines for these.

```xml
<bMakesPassable>1</bMakesPassable>
<iPassageMoveCost>2</iPassageMoveCost>
<TerrainMakesValids>
	<TerrainMakesValid>
		<TerrainType>TERRAIN_PEAK</TerrainType>
		<bMakesValid>1</bMakesValid>
	</TerrainMakesValid>
</TerrainMakesValids>
```

### ImprovementInfo/bRequiresLake (v3)

- Value: a boolean.
- An improvement that can only be built on lake tiles. Lakes and the coast of the sea have the same terrain (`TERRAIN_COAST`), so `TerrainMakesValids` cannot tell them apart.
- Also write `bWater` 1 and `TERRAIN_COAST` in `TerrainMakesValids`. Write `bMakesPassable` too if land units should walk on it.
- The text shows a line "Can only be built on a lake".

```xml
<bWater>1</bWater>
<TerrainMakesValids>
	<TerrainMakesValid>
		<TerrainType>TERRAIN_COAST</TerrainType>
		<bMakesValid>1</bMakesValid>
	</TerrainMakesValid>
</TerrainMakesValids>
<bMakesPassable>1</bMakesPassable>
<bRequiresLake>1</bRequiresLake>
```

### ImprovementInfo/iUniqueChance, PrereqOrTraits, bImpassable

- Value: `iUniqueChance` is an int (%), `PrereqOrTraits` is a list of `<TraitType>`, and `bImpassable` is a boolean.
- A landmark that appears once in the world (like the ancient sites of Fall from Heaven 2 and the natural wonders of Civ5).
- `iUniqueChance` is the chance (%) that one is placed when the map is made (100 always). (The `bUnique` of Fall from Heaven 2 has the same chance for all improvements; here it can be written for each improvement.)
- `PrereqOrTraits`: it is placed only if the game has a civilization or leader that has one of the traits (the same test as for resources; the map is made before the civilizations are chosen, so it looks at the civilization and leader of the player slots; a random slot counts as present). This keeps a landmark for a special civilization out of games that do not have it.
- Placement is done after the huts, so it also works when the map is generated again. It does not apply to the map of a scenario. The candidates are tiles without a resource or an improvement, with no improvement on the adjacent tiles, for which the improvement can be built; one is chosen at random. The feature on the tile is removed. A sign with the name is put on the map (not a landmark, whose Japanese text is garbled).
- To place it on a peak, write `TERRAIN_PEAK` in `TerrainMakesValids`. To stop pillaging and overwriting, also write `bPermanent` of the base game. A city cannot be founded on it.
- `bImpassable` makes the tile impassable (if it is in a city area it can still be worked). The yield of the tile is written in `YieldChanges`.
- The text shows lines for these.

```xml
<iUniqueChance>100</iUniqueChance>
<PrereqOrTraits>
	<TraitType>TRAIT_EXAMPLE</TraitType>
</PrereqOrTraits>
<bImpassable>1</bImpassable>
```

### ImprovementInfo/AdjacentPlotYieldChanges

- Value: list of `<AdjacentPlotYieldChange>` (`<TerrainType>` and `<Yields>`).
- Not the tile with the improvement but the tiles of the written terrain among its **eight neighbors** get the yields. `TERRAIN_HILL` and `TERRAIN_PEAK` mean hill tiles and peak tiles.
- The improvements and features of the neighbor do not matter. If there are several such improvements around it, each adds. Only when the improvement tile and the receiving tile have the same owner.
- It is useless unless citizens can work the receiving tile (a peak only when a trait gives it yields).
- The help reads like "+1 food (to adjacent peak tiles)". It is not in the forecast of worker jobs.
- Python: `CvImprovementInfo.getAdjacentPlotYieldChange(eTerrain, eYield)`.

```xml
<AdjacentPlotYieldChanges>
	<AdjacentPlotYieldChange>
		<TerrainType>TERRAIN_PEAK</TerrainType>
		<Yields>
			<iYield>1</iYield>
		</Yields>
	</AdjacentPlotYieldChange>
</AdjacentPlotYieldChanges>
```

### ImprovementInfo/bEnemyTerritory

- Value: boolean. Write it together with `bOutsideBorders` 1 of the base game.
- An improvement that can also be built in the territory of an enemy you are at war with (a base such as a castle built overnight). While it is in enemy territory, the units on its tile of a team at war with the tile owner still get `iDefenseModifier`, `iHealRateChange` and `iRangeDefenseModifier` (the range does not spread; only the tile). On neutral land they apply to the units on it too.
- The old improvement is destroyed (`bPermanent` improvements and those in the `LockedImprovements` of a trait cannot be replaced).
- In enemy territory it does not act as a city, so city healing, promotions and garrison effects do not apply. The AI does not pillage one that it can use itself.
- To let units with a combat class build it, use the promotion tag `Construction` (`promotion.md`).
- Python: `CvImprovementInfo.isEnemyTerritory()`.

### ImprovementInfo/bTunnel

- Value: boolean.
- The entrance of a tunnel through a mountain range. Write `TERRAIN_PEAK` in `TerrainMakesValids` and build it on a peak. Only workers that can build it can enter the peak before it is built.
- Peaks joined in any of eight directions make one range. When a range has two or more entrances:
  - Land units can pass its peaks (in the territory of a civilization you are at war with, only units that can use enemy roads). Other civilizations can use it too.
  - Moving inside the range costs the minimum (1/60). Entering an entrance and leaving the range cost the normal amount.
  - Units cannot stop inside. The only way in and out is through the entrances.
  - In the trade network it works as a road, joined to the tiles outside at the entrances.
- Units that could enter peaks without a tunnel (`bCanMoveImpassable`, the trait `PassableTerrains` and so on) work as before.
- The AI workers make entrances in ranges with fewer than two.
- The help appears. The help of a peak tile shows the number of entrances of its range.
- Python: `CvImprovementInfo.isTunnel()`.

### ImprovementInfo/Transform

- Value: a node. `iTurns` and `NewImprovementType` are required.
- When citizens have worked the tile for a total of `iTurns` turns, the improvement changes (for worn-out slash-and-burn fields, or for improvements that make the land better). Only worked turns count, and they go back to 0 when the improvement changes. `iTurns` scales with the game speed, like the growth of cottages.

| Tag | Value | Meaning |
|---|---|---|
| `iTurns` | int | Worked turns until the change. |
| `NewImprovementType` | improvement or `NONE` | The improvement after the change. `NONE` removes it. The same improvement stays and counts from 0 again. |
| `bAbsorbBonus` | boolean | The resource the improvement provides to the trade network disappears from the map, and the city that worked it absorbs it as a free resource. |
| `PlotChanges` | list of `<PlotChange>` (`PlotType` to `NewPlotType`) | Changes flatland and hills. `PLOT_LAND`, `PLOT_HILLS`, `PLOT_PEAK` (a peak only as the old type). |
| `TerrainChanges` | list of `<TerrainChange>` (`TerrainType` to `NewTerrainType`) | Changes a land terrain. |
| `FeatureChanges` | list of `<FeatureChange>` (`FeatureType` to `NewFeatureType`) | Changes a feature. `NewFeatureType` `NONE` removes it; `FeatureType` `NONE` places one on land without a feature. |

- The order is: absorbing the resource, flatland and hills, terrain, removing features that cannot stay, features, improvement. Each of the three lists uses only the first matching pair (one step per change).
- An improvement that cannot be built on the changed land disappears. The traits and technologies the job needs are not checked.
- It is a property of the improvement, so it happens whichever civilization works the tile. The owner gets a message. The tile help shows the turns left, and the improvement help what will happen.
- The AI works the tiles and rebuilds without taking the change into account.
- Python: `CvImprovementInfo.getTransformTurns()`, `getTransformImprovement()`, `isTransformAbsorbBonus()`, `getNumTransformPlotChanges()`, `getTransformPlotChangeFrom(i)`, `getTransformPlotChangeTo(i)` (the same for `Terrain` and `Feature`), `CyGame.getImprovementTransformTurns(eImprovement)`, `CyPlot.getTransformProgress()`, `getTransformTurnsLeft()`, `CyCity.getAbsorbedBonus(eBonus)`.

```xml
<Transform>
	<iTurns>10</iTurns>
	<NewImprovementType>NONE</NewImprovementType>
	<bAbsorbBonus>1</bAbsorbBonus>
	<TerrainChanges>
		<TerrainChange>
			<TerrainType>TERRAIN_GRASS</TerrainType>
			<NewTerrainType>TERRAIN_PLAINS</NewTerrainType>
		</TerrainChange>
	</TerrainChanges>
</Transform>
```

## Worker jobs

### BuildInfo/PrereqOrTraits, ReplacedBuild, UnitsFromBuild, ImprovementInfo/ReplacedImprovement

- Value: `PrereqOrTraits` is a list of `<TraitType>`; `ReplacedBuild`, `UnitsFromBuild` and `ReplacedImprovement` are names (a job, a unit and an improvement).
- A way to make unique improvements (jobs such as roads work in the same way).
- **A new job:** add an improvement and a job, and write `PrereqOrTraits` in the job. Only players who have one of the traits can do it. (To give it to a civilization, use `UniqueBuilds` in `building-civ.md`.)
- **A replacement:** also write `ReplacedBuild` in the job (for example `BUILD_FARM`). Then the original job is no longer offered to players who have the trait. A `ReplacedBuild` without a trait replaces the job for everyone. Even if the technology of the new job is later than the original's, the original job goes when the player has the trait (as for unique units). Write in `ReplacedBuild` and `UnitsFromBuild` only a job that is **written earlier in the same file**.
- `UnitsFromBuild` (for example `BUILD_FARM`): the units that can do that job can also do this job (so you need not change the `Builds` of the worker). `ReplacedBuild` works in the same way.
- `ReplacedImprovement` (in the improvement): the improvement also gets, as if it were the original, the `ImprovementYieldChanges` of civics and traits and the `ImprovementFreeSpecialists` of buildings written for the original improvement. In the `ImprovementsRequired` of events and the `CityPrereqs/OrImprovements` of buildings, it counts as the original improvement. The values of the improvement itself (`TechYieldChanges` too) are not inherited, so copy the entries of the original. It replaces only one step; it does not chain.
- **A job and an improvement are replaced by different tags.** If you write only the replacement of a job, the improvement does not get the civic effects of the original.
- Tiles that already exist stay: the original improvement stays (a job can overwrite it), and an enemy who conquers a unique improvement can use it (but cannot build it again). The same when the trait is gained or lost.
- The AI chooses from the jobs it can do.
- The text of a trait shows a line for the unique improvement and for what it replaces; the improvement shows what it replaces and the traits it needs. In the game, the texts of units, technologies and the resources on a tile, and the technology tree, show only the jobs of the player you are playing. The technology tree is redrawn when you open it after the traits changed.
- Python: `CyPlayer.canBuildByTraits(iBuild)`, `CvBuildInfo.getNumPrereqOrTraits()`, `getPrereqOrTraits(i)`, `getReplacedBuild()`, `getUnitsFromBuild()`, `CvImprovementInfo.getReplacedImprovement()`.

```xml
<BuildInfo>
	<Type>BUILD_EXAMPLE_TERRACE</Type>
	<PrereqOrTraits>
		<TraitType>TRAIT_EXAMPLE</TraitType>
	</PrereqOrTraits>
	<ReplacedBuild>BUILD_FARM</ReplacedBuild>
	<UnitsFromBuild>BUILD_FARM</UnitsFromBuild>
</BuildInfo>
<ImprovementInfo>
	<Type>IMPROVEMENT_EXAMPLE_TERRACE</Type>
	<ReplacedImprovement>IMPROVEMENT_FARM</ReplacedImprovement>
</ImprovementInfo>
```

(Only the tags that matter here are shown; a real info has all the other tags of the base game.)

### BuildInfo/RiverEdge, RiverFeature, iMaxPlotRiverEdges

- Value: `RiverEdge` is a direction (`DIRECTION_NORTH`, `DIRECTION_EAST`, `DIRECTION_SOUTH`, `DIRECTION_WEST`), `RiverFeature` is a feature (optional), `iMaxPlotRiverEdges` is an int (0 is no limit).
- A job that digs a river (a canal). When it is finished, a river appears on the edge `RiverEdge` of the tile where the worker is. It is not an improvement, so it can be there together with a farm and so on.
- **When the job can be done:** (a job that cannot be done has no button; if the technology is still missing, it is shown in gray like other jobs)
  - both sides of the edge are land and there is no river yet;
  - both sides are in the territory of the team of the player who works;
  - one of the two ends (corners) of the edge touches the edge of an existing river or a lake (the sea does not count);
  - `iMaxPlotRiverEdges`: after digging, neither of the two tiles has more river edges than this (natural rivers count). With 3, every tile can still be attacked from one edge without crossing a river (a city cannot be surrounded by a moat, and you cannot enclose open land and then found a city in it). A tile that is already surrounded by natural rivers stays as it is.
- **Direction of the flow:** toward the corner with a lake; if there is none, the corner where the river flows out (or reaches the sea); if there is none, the corner that has a river. If both ends are equal, the north or the west corner.
- `RiverFeature` (for example `FEATURE_FLOOD_PLAINS`): placed on those of the two tiles that are in the team's territory, have no feature, and can have the feature (flood plains need a desert on flat land). It is not placed on a tile where an improvement would become invalid.
- **After digging:** irrigation, the fresh water health of cities nearby and the trade network are updated. The attack penalty for crossing a river, the commerce of a river and river navigation of ships (`Movement/bRiverNavigation`) work as for natural rivers.
- Write the four directions as four jobs. Give them to workers with `UnitsFromBuild` (for example `BUILD_ROAD`), and limit them to some civilizations with `PrereqOrTraits`.
- The help of the button shows "Dig a river on this edge" and a line for `RiverFeature`. The text of a trait shows one line for all four directions: "With (technology), workers can dig rivers in your territory (from a river or a lake)".
- The progress of the job is one for each edge: the job on the south or east edge is stored as the job on the north or west edge of the next tile (the one with the opposite `RiverEdge` and the same `RiverFeature`, `iMaxPlotRiverEdges`, `iTime` and `PrereqTech`). The work of workers on both sides adds up, and the turns left count workers on both sides. Forced labor works too. In a saved game, work on a south or east edge that was half done returns to 0.
- The AI's workers dig after improving the cities' tiles and before roads. The value comes from the tiles in the city areas on both sides of the edge: a place for `RiverFeature`, flat land that gets fresh water and can have a farm, a city that gets fresh water, and the yield of the river (food 3, production 2, commerce 1, double for worked tiles). An edge that only gives river commerce is not dug. Half of the value of edges that can be dug after it is added (so they extend from a lake).
- Python: `CvBuildInfo.getRiverEdge()`, `getRiverFeature()`, `getMaxPlotRiverEdges()`, `CyPlot.isRiverEdge(iDirection)`.

```xml
<BuildInfo>
	<Type>BUILD_DIG_RIVER_NORTH</Type>
	<RiverEdge>DIRECTION_NORTH</RiverEdge>
	<RiverFeature>FEATURE_FLOOD_PLAINS</RiverFeature>
	<iMaxPlotRiverEdges>3</iMaxPlotRiverEdges>
	<UnitsFromBuild>BUILD_ROAD</UnitsFromBuild>
</BuildInfo>
```

### BuildInfo/bFromAdjacentPlot

- Value: boolean.
- A human player picks the tile to build on (the tile of the unit or one of its eight neighbors) before the job starts. Pressing the job button turns the tiles where it can be built green, and clicking one starts the job. A right click and the like cancel it.
- The chosen tile is sent with the order, so it is synchronized and saved. The AI (also automated workers) still works on the tile it is on.
- For improvements on impassable tiles (`bMakesPassable`, `bTunnel`). A human worker no longer enters the impassable tile for such a job.
- The help of the button has one line about it.

### BuildInfo/DisableTraits

- Value: list of `<TraitType>`.
- A player with one of the traits cannot do the job (checked after `PrereqOrTraits`). Improvements already on the map stay and can be used. The AI does not build it either.
- The trait help says "cannot build: ...", and the improvement help "a player with these traits cannot build it: ...".
- Python: `CvBuildInfo.getNumDisableTraits()`, `getDisableTraits(i)`.

## Specialists

Several tags in `SpecialistInfo` give a specialist the same effect as the building tag of the same name, in the city where the specialist is. They count both the specialists that work and the free specialists (settled great people and free specialists from buildings). They are counted when asked, so nothing is saved, and they work in existing saved games. (They were made so that a settled great person can be a "person stationed in the city".)

### SpecialistInfo/iHappiness, iHealth

- Value: ints (a negative value is unhappiness or unhealthiness).
- Happiness and health of the city for each specialist.
- The breakdowns of happiness, unhappiness, health and unhealthiness of the city show a line "by specialists". The text of the specialist and the Civilopedia show a line.

### SpecialistInfo/YieldModifiers, iMaintenanceModifier, iEspionageDefense, bNoUnhappiness, iGreatPeopleRateModifier, iDefense, iBombardDefense

- Value: `YieldModifiers` is an `<iYield>` list; `bNoUnhappiness` is a boolean; the rest are ints (%).
- For each specialist, the city gets the effect of the building tag of the same name: yield (%), maintenance (%), defense against espionage (%), no unhappiness, great person points (%), city defense (%) and resistance to bombardment (%).
- `iGreatPeopleRateModifier` is added to the other modifiers (-100 with another +50 is -50%). If the total is below -100%, it is 0.
- The text of the specialist shows the same texts as the building.
- Python: `CvSpecialistInfo.getYieldModifier(i)`, `getMaintenanceModifier()`, `getEspionageDefense()`, `isNoUnhappiness()`, `getGreatPeopleRateModifier()`, `getDefense()`, `getBombardDefense()`.

### SpecialistInfo/FeatureHappinessChanges, ExtraSpecialistCommerces, bNoAnarchyDisorder

- `FeatureHappinessChanges`: the same format as for civics (`<FeatureType>`, `<iHappinessChange>`). For each specialist, happiness for each such feature in the city area (it is in the breakdown of the happiness of features).
- `ExtraSpecialistCommerces`: an `<iCommerce>` list (gold, research, culture). Commerce for each specialist of this city (working and free, including itself). It is in the specialists line of the commerce breakdown of the city.
- `bNoAnarchyDisorder`: a boolean. Even if the owner is in anarchy, the city does not stop (food, production, commerce, great person points). A stop caused by occupation stays.
- The text shows lines for these.
- Python: `CvSpecialistInfo.getFeatureHappinessChange(i)`, `getExtraSpecialistCommerce(i)`, `isNoAnarchyDisorder()`, `CyCity.isNoAnarchyDisorder()`.

### SpecialistInfo/CommerceModifiers, FreeSpecialistCounts

- The same format and effect as the building tags of the same name (commerce %, free specialists), for each specialist in the city.
- `CommerceModifiers`: an `<iCommerce>` list (%). The commerce breakdown of the city shows a line "by specialists".
- `FreeSpecialistCounts`: a list of `<FreeSpecialistCount>` (`<SpecialistType>`, `<iFreeSpecialistCount>`). They are free specialists like those of a building: they are not great people, so they cannot go back to being units and cannot be killed or kidnapped by espionage. A specialist cannot name itself; a specialist that is loaded later can be named.
- Python: `CvSpecialistInfo.getCommerceModifier(i)`, `getFreeSpecialistCount(i)`.

### SpecialistInfo/bExclusiveSettle

- Value: boolean.
- A specialist with this flag can settle only once in a city: a city that already has a specialist with the flag (the same kind or another) cannot take another. With 0 they can settle together (switch it in the XML).
- The text shows a line.
- Python: `CvSpecialistInfo.isExclusiveSettle()`.

### SpecialistInfo/iDomesticGreatGeneralRateModifier

- Value: int (%).
- A one-city-area version of the Great Wall (the building tag of the same name is for your territory). For each specialist, the great general points that you get in combats on the tiles of the city area grow by this %.
- It looks at the tile where the fighting unit is, whether or not it is your territory. Where tiles are in several city areas, the values are added.
- Python: `CvSpecialistInfo.getDomesticGreatGeneralRateModifier()`.

```xml
<iHappiness>1</iHappiness>
<YieldModifiers>
	<iYield>0</iYield>
	<iYield>5</iYield>
	<iYield>0</iYield>
</YieldModifiers>
<bExclusiveSettle>1</bExclusiveSettle>
```

## Civics

### CivicInfo/ReplacedCivic

- Value: the name of a civic.
- A unique civic that replaces another. Write it with `PrereqOrTraits`, so that a player who has the trait gets this civic in place of the original. The original must be in the same civic option and **written earlier in the same file**.
- The original goes **only when the player can adopt the replacement**, so while the technology of the replacement is missing, the original can be adopted. If the player has the original and can then adopt the replacement, it is changed to the replacement without anarchy at the next turn. The starting civic is the replacement if there is one that needs no technology.
- For the prerequisites of buildings (`PrereqAndCivics`, `PrereqOrCivics`), the conditions of traits, events and the prerequisites of votes, the replacement counts as the original.
- The effects are not inherited, so copy them into the replacement.
- The civic that the AI likes and the civic forced by the United Nations stay the original.
- The screens, the technology tree and the texts of technologies show only the civics the player can use. The technology tree is redrawn when you open it after the traits changed. This also works for the icons of unique units, buildings and improvements.
- The text of the trait shows "Unique civic: X (replaces Y)", and the civic shows what it replaces.

```xml
<CivicInfo>
	<Type>CIVIC_EXAMPLE_LAW</Type>
	<PrereqOrTraits>
		<TraitType>TRAIT_EXAMPLE</TraitType>
	</PrereqOrTraits>
	<ReplacedCivic>CIVIC_DECENTRALIZATION</ReplacedCivic>
</CivicInfo>
```

### CivicInfo/DisableTraits

- Value: a list of `<TraitType>` (the same form as `PrereqOrTraits`). New in v2.
- A player who has one of the traits cannot adopt this civic. It is the counterpart of `PrereqOrTraits` (a player needs one of the traits to adopt the civic). To fix a civic option to one civic, write the trait in all the other civics of that option.
- The civics screen shows it as a civic that cannot be adopted. But a civic that replaces another (`ReplacedCivic`) is not shown: the original is shown in its place. The popup "Adopt X?" that appears when a technology is learned is not shown for it.
- If the player gains the trait during the game, at the start of the next turn the civic of that option is changed to the first one that can be adopted, without anarchy (if none can be adopted, it stays). The starting civics are not stopped.
- The text of the civic shows "Cannot be adopted with: ..." (the Civilopedia shows all the traits; in the game only your own traits), and the text of the trait shows "Cannot adopt: Slavery".
- `ForbiddenCivics` of v1.0, which was written in the trait, was removed in v3: write the trait here instead.
- Python: `CvCivicInfo.getNumDisableTraits()`, `getDisableTraits(i)`.

```xml
<!-- CIVIC_SLAVERY -->
<DisableTraits>
	<TraitType>TRAIT_EXAMPLE</TraitType>
</DisableTraits>
```

### CivicInfo/bNoForcedCivics

- Value: boolean.
- A player who has adopted the civic is not forced into civics, in any civic option.
- A resolution of the United Nations does not change the player's civic in the forced option, and the player can change it freely. The civic itself can be adopted even when its option is forced. A revolution is checked with the new set of civics, so a revolution that drops this civic must also set the forced options to the forced civics. Espionage (the missions that change the government, and the mission that forces any civic) cannot target this player. The list of espionage missions shows the reason (only when a mission that forces civics is available by the conditions of a trait). Forcing the state religion is not covered.
- The text shows a line.
- Python: `CvCivicInfo.isNoForcedCivics()`, `CyPlayer.isNoForcedCivics()`, `isForcedCivicOption(eCivicOption)`, `CyGame.changeForceCivicCount(eCivic, iChange)` (forces like a resolution; for tests and scenarios).

### CivicInfo/bClosedBorders, bHiddenTerritory

- Values: booleans.
- `bClosedBorders`: units of other teams cannot enter the territory of a team that has a player with this civic, even if there is an open borders treaty. They can enter if they are at war with the team, always invisible (spies and great spies), hide their nationality (privateers, the promotion `bHiddenNationality`), barbarians, or in the same team (or a vassal or master). A unit with only the promotion `bRivalTerritory` or the unit tag `bRivalTerritory` (such as ships of the Dutch East India Company) that is not invisible cannot enter. Great merchants, missionaries and executives cannot enter. When the civic is adopted, units of others that are inside are pushed out. It does not change your units entering other countries.
- `bHiddenTerritory`: each turn of the player, the tiles of the player that other teams cannot see now are set back to unexplored for those teams (the owner, improvements, roads and cities on them are no longer shown). Teams not covered: your own team, a vassal or master, barbarians and teams with a technology that has `bMapVisible` (satellites). The trade network passes only explored tiles, so trade networks and the trading of resources with other countries are easily cut. The AI chooses the cities to attack from explored cities, so the player is attacked less. The rewards of `ExplorationRewards` also count tiles that become explored again.
- The text shows a line for each.
- Python: `CvCivicInfo.isClosedBorders()`, `isHiddenTerritory()`.

```xml
<bClosedBorders>1</bClosedBorders>
<bHiddenTerritory>1</bHiddenTerritory>
```

### CivicInfo/FoodProduction (v3)

- While the civic is adopted, surplus food is also added to the production of what you list: units, buildings, world wonders, national wonders, projects. It is written like the tag of the traits with the same name ([trait-rules.md](trait-rules.md)).

## Resources

### BonusInfo/PrereqOrTraits

- Value: a list of `<TraitType>`.
- A unique resource (close to the pearls of a special civilization in Fall from Heaven 2). A team that has no player with one of the traits cannot see the resource, gets no yield from it, and cannot get it as a resource. (Fall from Heaven 2 makes a technology that cannot be researched into the `TechReveal`, but technologies before the start era are given to everyone, so here the test of showing includes the trait.)
- **It can be traded,** so it becomes an export for the civilization that has it.
- **Placement on the map:** only the resources of the traits of civilizations and leaders in the game are placed (it is tested when the resources are placed, so it works for regeneration too; a random slot counts as present). When the game starts, resources of traits that no living player has are removed from the map (when a random slot put it and another civilization was chosen; not for a scenario map). When a player with the trait appears later (the empire splits, `FreeTraits`), the resource is placed at the end of a turn if it is not yet on the map (not for a scenario map).
- Give `iPlacementOrder` a value larger than the largest in the base game (6), so that it does not take the places of other resources.
- It is not tested if a map script replaces `addBonuses` as a whole.
- The text shows a line for the trait.

```xml
<PrereqOrTraits>
	<TraitType>TRAIT_EXAMPLE</TraitType>
</PrereqOrTraits>
```

### BonusInfo: bModifierPerBonus, YieldModifiers, CommerceModifiers, iGreatPeopleRateModifier, iMaintenanceModifier, FreePromotion, iHealChange, iHealChangeEnemy, iDiscoverRandModifier

- The effects of the mana resources of Fall from Heaven 2 (the same names; `iResearchModifier` of Fall from Heaven 2 is made general as `YieldModifiers` and `CommerceModifiers`, with the same names as for buildings. `iBadAttitude`, `DamageType` and `iMutateChance` are not included).
- **Effects on a city** (for each city that has the resource):

| Tag | Value | Meaning |
|---|---|---|
| `YieldModifiers` | `<iYield>` list (%) | Yield of the city. |
| `CommerceModifiers` | `<iCommerce>` list (%) | Commerce of the city. |
| `iGreatPeopleRateModifier` | int (%) | Great person points of the city. |
| `iMaintenanceModifier` | int (%) | Maintenance of the city. |
| `FreePromotion` | a promotion | Units built in the city get the promotion (like `FreePromotion` of a building; once, however many you have). |

  The city screen shows the yield with the resource modifiers (a line "by resources"); commerce and great person points have a line "by resources" too. Maintenance is in the total % of the mouse-over of maintenance.
- **Effects on a player** (decided by the resource that the capital has, as in Fall from Heaven 2; 0 without a capital):

| Tag | Value | Meaning |
|---|---|---|
| `iHealChange` | int | Healing of units in your territory (% per turn). |
| `iHealChangeEnemy` | int | Healing of enemy units in your territory (a negative value slows it). |
| `iDiscoverRandModifier` | int (%) | The chance that an improvement finds a resource. +100 doubles the chance. |

- `bModifierPerBonus` (**cumulative**): the effect of the resource is counted as many times as the number that the city can use (the number in the trade network, including imports and what corporations produce). It covers happiness and health, the effects on a city and a player above, and the `BonusHappinessChanges`, `BonusHealthChanges` and `BonusYieldModifiers` of buildings and power (`FreePromotion` stays once). The tags that grow buildings in `building-civ.md` (such as `BonusCommerceChanges`) are not cumulative.
- **If you add `bModifierPerBonus` to a resource in an existing saved game, the counts go out of step** (check it in a new game).
- The text of the resource (the Civilopedia and the mouse-over) shows the effects.
- Python: the functions of the same names in `CvBonusInfo`, `CyPlayer.getBonusHealChange()`, `getBonusHealChangeEnemy()`, `getBonusDiscoverRandModifier()`.

```xml
<bModifierPerBonus>1</bModifierPerBonus>
<YieldModifiers>
	<iYield>0</iYield>
	<iYield>5</iYield>
	<iYield>0</iYield>
</YieldModifiers>
<iHealChange>5</iHealChange>
```

### BonusInfo/Wander

- Value: a node with `iTurns`, `iRange`, `SettleBonus`, `bStopTerritory`, `bStopUnit` and `bStopImprovement` (all optional). A resource that moves (like the famous horses of the Mongols).
- At the end of each turn, the game first checks the conditions to stop, and moves the resource if none is met. It moves only on turns that `iTurns` divides (all resources move on the same turn).
- **Destination:** a tile within `iRange` tiles in the same region (`plotDistance`) where the resource can be placed (terrain, flat land, hills, latitude and `iMinAreaSize` are the same tests as for placement). One is chosen at random in step with all computers. If there is none, it does not move. There is no flag for land or sea (the region decides). After it moves, the conditions to stop are checked again.
- **Conditions to stop** (meeting any one stops it):
  - `bStopTerritory`: the tile is inside the culture range of a civilization that can see the resource.
  - `bStopUnit`: a unit of a civilization that can see the resource is on the same tile at the end of the turn (passing through does not count).
  - `bStopImprovement`: the tile has an improvement that makes the resource work.
- "Can see" is the same as the usual test (the traits of `PrereqOrTraits` and `TechReveal`; `Reveal/Bonuses` of a trait counts too).
- A resource that has stopped changes into `SettleBonus`, and the players that could see it get a message. The new resource is an ordinary one, so if it changes outside the culture range, other civilizations can also cover it with their borders and take it. If `SettleBonus` is `NONE`, it does not change, and it only stays still while a condition is met.
- A resource that has `SettleBonus` is used up and is not placed again (even if a player with the trait appears in the middle of the game). Write for `SettleBonus` a resource that is **earlier in the file** than this resource.
- The text of the resource (the Civilopedia and the mouse-over) shows lines for the wandering, the change and the conditions.
- The AI has no code for it (the resource stops when the borders grow).
- Python: the functions with `Wander` at the front in `CvBonusInfo` (`getWanderTurns()`, `getWanderRange()`, `getWanderSettleBonus()`, `isWanderStop...()`).

```xml
<Wander>
	<iTurns>5</iTurns>
	<iRange>3</iRange>
	<SettleBonus>BONUS_HORSE</SettleBonus>
	<bStopTerritory>1</bStopTerritory>
	<bStopUnit>1</bStopUnit>
</Wander>
```

## Technologies

### TechInfo/DisableTraits

- Value: list of `<TraitType>`.
- For the team of a player with one of the traits the technology does not exist. It cannot be researched, traded, stolen or received from a hut and so on, and it is not a prerequisite of later technologies (it is removed from `AndPreReqs`, and counts as absent in `OrPreReqs`). Units, buildings and so on that require it still cannot be made.
- A technology they already have is not lost. It is per team, so other players of the same team cannot research it either.
- It is shown in the help of both the technology and the trait.
- Python: `CvTechInfo.getNumDisableTraits()`, `getDisableTraits(i)`.

## Traits from civics, buildings and technologies

### CivicInfo/FreeTraits (also in BuildingInfo and TechInfo)

- Value: a list of `<TraitType>` (the same format as `PrereqOrTraits`).
- The player has those traits: while the civic is adopted; while the player has the building (not obsolete) in any city (once for each building); or while the team has the technology.
- All the effects of traits can be used. For example, if a wonder's `FreeTraits` has a trait that ignores obsolescence, castles do not become obsolete only while that wonder exists. A trait that a building gives can stop another building from becoming obsolete, and that building can give another trait; such chains are handled (it is repeated until nothing changes). A building's trait goes when the building becomes obsolete or the city is taken.
- A technology gives the trait to all the players of the team (like the worker speed of technologies in the base game).
- The text shows "You get the traits: Financial" (the trait names are links), the same for the three.
- If you add `FreeTraits` to a civic, building or technology that the player already has in an existing saved game, it does not show (it is counted when the player gets it).
- The trait that the game shows as the player's present traits (the help of the flag, the settings on the victory screen, the description of other leaders) includes the traits gained like this. The Dawn of Man screen and the Civilopedia show only the traits of the leader and the civilization.
- Python: `CyGameTextMgr().parsePlayerLeaderTraits(iPlayer, bDawnOfMan)` gives the text of the present traits.

```xml
<FreeTraits>
	<TraitType>TRAIT_FINANCIAL</TraitType>
</FreeTraits>
```

## Event triggers, processes and projects

### EventTriggerInfo/PrereqOrTraits

- Value: a list of `<TraitType>`.
- The event can happen only to a player who has one of the traits. You add a new trigger and event; there is no replacing an existing event.
- The text does not show it.
- Python: `CvEventTriggerInfo.getNumPrereqOrTraits()`, `getPrereqOrTraits(i)`.

### EventTriggerInfo/bNoIgnore

- Value: boolean.
- The choice of `Events/bIgnore` of the traits does not appear for this trigger. An AI with `bIgnore` does not ignore it, and `Events/bAvoidBad` does not leave it out. The tag keeps a chain of events (a story) from stopping halfway.
- The choices taken in this trigger (and the links that they reserve in `EventTimes`) stay recorded for the rest of the game. In BtS the record of a choice that is not a quest is forgotten after 2 turns, so a part without `bNoIgnore` cannot be the condition of a part some turns later.
- The text does not show it. It is not exposed to Python.
- **How to make a chain of events** (with the tags of BtS):
  - Give the triggers from the second part on `PrereqEvents` (it happens when all the listed choices were taken) and `iWeight` -1 (it comes at once when the conditions are met).
  - Give every choice of the part before a "link" choice without effects in `EventTimes`. It is applied without a window some turns later (longer at slower game speeds) and is the condition of the next part, so any choice leads on. The window of the next part comes one turn after the link.
  - With `canDoUnchosen` in the `PythonCanDo` of a choice, it cannot be taken if the same thing was taken in another part (it stays gray). The same thing is the type without its number at the end (`EVENT_X_WISH_GOLD_1`, `_2` and `_3` are one wish in three parts).
  - The Python functions of events go in `EntryPoints\CvRandomEventInterface.py` (they cannot be found in other files).

### ProcessInfo/PrereqOrTraits

- Value: a list of `<TraitType>`.
- A unique kind of production (wealth, research and so on). Only a player who has one of the traits can choose it in a city (omitted: anyone). In a game with a civilization that cannot choose it, the texts of the technologies and the technology tree do not show it (v3).
- `CIV4ProcessInfo.xml` is the one of Warlords (J) (BtS (J) does not have it).
- If you set `TechPrereq` to `NONE`, it can be chosen without a technology (the base game did not consider `NONE`).
- The base game has no production of espionage points, but if you add a process with a value in the fourth entry of `ProductionToCommerceModifiers` (espionage), hammers can be turned into espionage points.
- The text of the trait shows "Unique process: Espionage (100% of [production] into [espionage])".

```xml
<ProcessInfo>
	<Type>PROCESS_EXAMPLE_ESPIONAGE</Type>
	<TechPrereq>NONE</TechPrereq>
	<PrereqOrTraits>
		<TraitType>TRAIT_EXAMPLE</TraitType>
	</PrereqOrTraits>
	<ProductionToCommerceModifiers>
		<iProductionToCommerceModifier>0</iProductionToCommerceModifier>
		<iProductionToCommerceModifier>0</iProductionToCommerceModifier>
		<iProductionToCommerceModifier>0</iProductionToCommerceModifier>
		<iProductionToCommerceModifier>100</iProductionToCommerceModifier>
	</ProductionToCommerceModifiers>
</ProcessInfo>
```

### ProcessInfo/ProductionTransfer (v3)

- Value: `<iPercent>` (int), `<TechPercents>` (a list of `<TechPercent>`, each with `TechType` and `iPercent`) and `<bTradeNetwork>` (boolean). Optional.
- A process that a city runs like Wealth or Research, but it **sends the production of the city to another of your cities**. `iPercent` is the part of the sending city's production that arrives. With a technology of `TechPercents` it becomes the percent written there (not added up: the highest one of the technologies you have). Cities that are running the process keep it and their target. With `bTradeNetwork` 1, it can only be sent to cities in the same trade network.
- The production that arrives is added after the production modifiers of the receiving city (such as the +25% of a forge), so modifiers are not applied twice. It can be used for units, buildings and projects.
- A city that runs a process itself (this one too) cannot receive. If no city can receive, the process cannot be chosen.
- **The target:** when the player chooses this process, a popup asks which city receives (it lists what each city is producing, the turns left, and what it already receives). Click the process again to change the target. If no choice is made, or the target can no longer receive, the production goes to a suitable city by itself, first of all to one that is producing a world wonder or a project. The AI chooses again every turn.
- It is shown in the text of the process, in the text of the technologies of `TechPercents`, in the name of the production on the city billboard ("Ruhr Industrial Region (to Berlin)"), in the production breakdown of the receiving city, and in the text of a trait with the unique process.
- Python: `CyCity.getProductionTargetID()`, `getReceivedProduction()`, `CyPlayer.getProductionTransferPercent(iProcess)`, `CvProcessInfo.getProductionTransferPercent()`, `getProductionTransferTechPercent(iTech)`, `isProductionTransferTradeNetwork()`.

```xml
<ProcessInfo>
	<Type>PROCESS_EXAMPLE_FREIGHT</Type>
	<TechPrereq>TECH_STEEL</TechPrereq>
	<ProductionToCommerceModifiers>
		<iProductionToCommerceModifier>0</iProductionToCommerceModifier>
		<iProductionToCommerceModifier>0</iProductionToCommerceModifier>
		<iProductionToCommerceModifier>0</iProductionToCommerceModifier>
	</ProductionToCommerceModifiers>
	<ProductionTransfer>
		<iPercent>50</iPercent>
		<TechPercents>
			<TechPercent>
				<TechType>TECH_RAILROAD</TechType>
				<iPercent>100</iPercent>
			</TechPercent>
		</TechPercents>
		<bTradeNetwork>1</bTradeNetwork>
	</ProductionTransfer>
</ProcessInfo>
```

### ProjectInfo/PrereqOrTechs, PrereqOrTraits

- Values: lists of `<TechType>` and `<TraitType>`.
- `PrereqOrTechs`: the team can build the project if it has **any one** of the technologies (`TechPrereq` is also needed if written; set it to `NONE` to use only the OR list).
- `PrereqOrTraits`: only a player who has one of the traits can build it (omitted: anyone).
- The line "can build projects" in the text of a technology and the technology tree also show the technologies of the OR list. The text of the project shows, when it is not met, "Requires: Optics or Paper" and "Requires: the X trait". The text of the trait shows "Unique project: X".
- Python: `CvProjectInfo.getNumPrereqOrTechs()`, `getPrereqOrTechs(i)`, `getNumPrereqOrTraits()`, `getPrereqOrTraits(i)`.

```xml
<PrereqOrTechs>
	<TechType>TECH_OPTICS</TechType>
	<TechType>TECH_PAPER</TechType>
</PrereqOrTechs>
<PrereqOrTraits>
	<TraitType>TRAIT_EXAMPLE</TraitType>
</PrereqOrTraits>
```

### ProjectInfo/bPrereqHolyCity

- Value: boolean (v3).
- Only the holy city of a religion can build the project. It is not on the production list of the other cities.
- The text shows "Requires the Holy City of a religion".
- Python: `CvProjectInfo.isPrereqHolyCity()`.

### ProjectInfo/iStockPerEra

- Value: int (v3). The default is 0, no limit.
- Each era lets a player create the project this many times more, and unused ones are kept for later eras. The starting era counts too: with 1, a game that starts in the Ancient era allows 2 in the Classical era.
- When none is left, the project leaves the production list and comes back in the next era. With 2 or more left, several cities can make it at the same time.
- Set `iMaxTeamInstances` and `iMaxGlobalInstances` to -1, and use `PrereqOrTraits` to choose which civilizations can use it.
- The text shows "Each era allows 1 more, and unused ones are kept". The production list of a city also shows how many are left.
- Python: `CvProjectInfo.getStockPerEra()`, `CyPlayer.getProjectStock(eProject)` and `getProjectsCreated(eProject)`, the number created.

### ProjectInfo/iCostGrowthPercent

- Value: int (%; v3).
- Each time the player creates the project, the next one costs this much more, compounding. With 50 and an `iCost` of 200 the costs are 200, 300, 450, 675 and so on. The tag of the units with the same name works in the same way.
- The text shows "Each one built raises the production cost of the next by 50% (compounding)".
- Python: `CvProjectInfo.getCostGrowthPercent()`.

### ProjectInfo/RelocateDirection

- Value: `DIRECTION_NORTH` to `DIRECTION_NORTHWEST`. Omitted: a normal project.
- When it is completed, the city that built it moves 1 tile in that direction (with the trait `RelocateWaterRanges`, across water to the land beyond). It stays the same city with new coordinates, so population, food, culture, buildings, settled great people and so on all stay.
- **Conditions to move:** a land tile with no visible enemy where a city can be founded (the distance between cities includes the trait `iMinCityRangeChange`). Directions that do not meet them are not on the production list.
- The units of your team in the city move with it. If the destination is not on the coast, the ships put out to the nearest sea instead. The old place does not become ruins.
- Select a city that is producing a move to see the destination and its city area in green.
- To build it again and again set `iMaxTeamInstances` and `iMaxGlobalInstances` to -1, and limit who can use it with `PrereqOrTraits`.
- The usual handling of a project (the announcement, the number of projects of the team) does not happen. The trait hook `PyOnProjectBuilt` is called.
- The AI uses it too when a direction is clearly better than where the city is. The automated production of a human city does not choose it.
- Python: `CvProjectInfo.getRelocateDirection()`, `CyCity.canRelocate(eDirection)`, `relocate(eDirection)` (call it on every computer).

```xml
<ProjectInfo>
	<Type>PROJECT_EXAMPLE_MOVE_NORTH</Type>
	<PrereqOrTraits>
		<TraitType>TRAIT_EXAMPLE</TraitType>
	</PrereqOrTraits>
	<iMaxGlobalInstances>-1</iMaxGlobalInstances>
	<iMaxTeamInstances>-1</iMaxTeamInstances>
	<RelocateDirection>DIRECTION_NORTH</RelocateDirection>
</ProjectInfo>
```

## Hooks of technologies, civics and units

Python expressions, like the hooks of traits (see `trait-hooks.md`). They are evaluated by `EntryPoints\CvHookInterface.py`; the top of that file lists the time each hook is called, the names and samples. The common functions of `CvHookUtils.py` can be called. They are not called in the World Builder. The text does not show what a hook does, so write it in the `Help`.

| Hook | Called | Names |
|---|---|---|
| `TechInfo/PyOnDiscovered` | When the team gets the technology (research, trade, huts and so on), once for each player of the team, at the end, after the effects of the technology. Not for the technologies the game starts with. | `pPlayer`, `eTech`, `bFirst` (1 if the team is the first to have it: the base game's `bFirst` and only one team has it; 0 for a trade) |
| `CivicInfo/PyOnAdopt`, `PyOnRevoke` | When the civic is adopted / dropped (dropping comes first). Not for the starting civics. | `pPlayer`, `eCivic` |
| `CivicInfo/PyOnBeginTurn` | Every turn of the owner while the civic is adopted. | `pPlayer`, `eCivic` |
| The 13 hooks of `UnitInfo`: `PyOnCreated`, `PyOnDeath`, `PyOnMove` and so on | When the event happens to a unit of that type. | See [the table of actions.md](actions.md#the-events-of-units-and-promotions) |

```xml
<PyOnDiscovered>gainGold(pPlayer, 50)</PyOnDiscovered>
<PyOnAdopt>gainTraitForTurns(pPlayer, 'TRAIT_EXAMPLE', 10)</PyOnAdopt>
<PyOnCreated>addPromotion(pUnit, 'PROMOTION_COMBAT1')</PyOnCreated>
```
