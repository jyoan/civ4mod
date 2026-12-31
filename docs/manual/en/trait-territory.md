# Trait tags: territory and terrain

Tags this mod adds to `TraitInfo` in `CIV4TraitInfos.xml` (the schema is `CIV4CivilizationsSchema.xml`) about terrain, features, cities, borders, movement, barbarians and the discovery of resources. Every tag is optional and a tag you leave out is 0, false, or an empty list. Write the tags in the order of the schema. The common rules of the trait chapters (the values of all the traits are added up, the order of `<iYield>` and `<iCommerce>`) are the same as in `trait-economy.md`.

Several nodes are shared with other chapters: `Borders` (also in `trait-military.md`), `Conquest` (also in `trait-military.md` and `trait-economy.md`), `StartBias` (also in `building-civ.md`) and `FeatureEffects/YieldChangeList` (see `trait-economy.md`).

## Regions

Some tags use the **regions** of this mod. A region is a group of land and shallow water (coast and lakes) that are joined in the 8 directions. The borders of a region are the open ocean and water that cannot be passed (polar ice). The early ships (like the galley) cannot enter the open ocean, so another region is a place that you can reach only with an ocean-going ship. Islands that are joined by shallow water are one region. This is different from the continent (area) of the base game.

- A region with fewer than `REGION_MIN_LAND_PLOTS` land tiles (`GlobalDefinesAlt.xml`, 10) joins the nearest large region.
- Regions are computed once when the game starts and are saved, so they do not change when the terrain changes later.
- **New World**: a region where no player (barbarians excluded) starts the game.
- **Home**: the region of the capital of the player (if there is no capital, the region of the starting position). If the capital moves, the home moves. **Overseas** is every other region.
- **Distant**: a tile whose distance from the capital is at least `REGION_DISTANT_PERCENT`% (`GlobalDefinesAlt.xml`, 30) of the largest distance of the map. It does not use the regions, and it includes the open ocean.
- The open ocean and impassable water belong to no region, so they are not New World or overseas.
- The Civilopedia has the concept "Regions" that explains this. The globe view has a "Region" layer, and the help text of a tile shows "New World", "Overseas" and "Distant".
- Python: `CyPlot.getRegion()`, `isNewWorld()`, `isOverseas(ePlayer)`, `isDistant(ePlayer)`, `CyMap.getNumRegions()`, `isRegionNewWorld(i)`.

### TraitInfo/Regions

A node with four tags.

| Tag | Value | Meaning |
|---|---|---|
| `iNewWorldCityPopulation` | int | Population of a city that you found in the New World, +N. |
| `iOverseasCityPopulation` | int | Population of a city that you found overseas (not in the home region), +N. |
| `iOverseasMaintenanceModifier` | int (%) | Maintenance of overseas cities. It applies to the maintenance by distance, by number of cities, of colonies and of corporations. |
| `iDistantTradeRouteModifier` | int (%) | Income of trade routes with distant cities: the distance between the two cities is at least `REGION_DISTANT_PERCENT`% of the largest distance of the map. The capital does not matter. It works for your own cities and for foreign cities. |

- The population is added only when the city is founded (it is added to `iNewCityPopulation`). The first city is the capital, so it is never overseas.
- The city screen shows a line for the overseas maintenance in the explanation of the maintenance, and the trade route text shows a line for the distant trade route. When the capital moves, whether a city is overseas changes and the maintenance is computed again.
- The colony maintenance of the base game (a land mass different from the capital) is not changed.

```xml
<Regions>
	<iNewWorldCityPopulation>1</iNewWorldCityPopulation>
	<iOverseasMaintenanceModifier>-25</iOverseasMaintenanceModifier>
	<iDistantTradeRouteModifier>50</iDistantTradeRouteModifier>
</Regions>
```

### TraitInfo/ExplorationRewards

- Value: a list of `<ExplorationReward>`, each with `<ExplorePlotType>`, `<CommerceType>` and `<iPercent>`. Optional.
- A reward for exploring. The tiles that are revealed to the team for the first time during the turn are counted by kind. At the end of the turn of the player, the player gets (number x `iPercent` / 100) of the commerce. For each pair of kind and commerce, `iPercent` of all the traits is summed. A fraction below 1 is carried to the next turn. A line with `iPercent` of 0 or less is ignored.
- The kinds (`ExplorePlotType`):

| Kind | Tiles |
|---|---|
| `EXPLORE_PLOT_WATER` | All water tiles (ocean, coast, lakes). |
| `EXPLORE_PLOT_HOME` | Land in your home region. |
| `EXPLORE_PLOT_OVERSEAS_OLD_WORLD` | Overseas land that is not New World. |
| `EXPLORE_PLOT_OVERSEAS_NEW_WORLD` | Overseas land in the New World. |

- Home comes first. If the capital is in the New World, that region is your home (it happens easily with a civilization that starts at sea). The kind is decided when the tile is revealed.
- The rewards: gold goes to the treasury. Research goes to the technology that is researched (if none, to the overflow research; the research modifier is applied when it is used, so the value is divided by it when it is put in). Culture goes to the capital. Espionage is divided among the other players by the usual weights (with the option No Espionage it becomes culture).
- The rewards before the first city are not lost. Research is kept and is used when the first city is founded. Culture is carried until there is a capital (in v1.0 the culture without a capital was lost).
- Espionage before the first contact with another civilization is lost, as the espionage of the original game, and is not in the message. With `bStockEspionageBeforeContact` of the traits it is kept until the first contact (see [trait-diplomacy.md](trait-diplomacy.md)).
- A human player gets one message, "Exploration reward: +3 gold". Before the first city it also shows how much research is kept.
- **Not counted:** before the game starts (the view at the start), tiles from another team (a map trade, merging by a permanent alliance, independence of a colony), terrain only (`bMapVisible` of a technology, the view bought in Advanced Start), and a player in Advanced Start.
- A map from a tribal village and the growth of the borders are counted (the growth of the borders happens during the turn change, so it counts in the next turn).
- The counters are kept for all players, whatever their traits, and are saved.
- The text shows a line for each reward, for example "+1 gold for each 10 water tiles (sea, lake) revealed in a turn" (if `iPercent` divides 100, "for each N tiles"; otherwise "for each tile +2.5"), and a note about what is not counted, the carry-over, and a link to the concept "Regions".
- Python: `CvTraitInfo.getNumExplorationRewards()`, `getExplorationRewardPlotType(i)`, `getExplorationRewardCommerceType(i)`, `getExplorationRewardPercent(i)`, `getExplorationRewardPercentFor(ePlotType, eCommerce)`, `CyPlayer.getExploredPlotCount(ePlotType)`.

With `bOverseasByLandmass` (boolean, directly under `TraitInfo`, after `ExplorationRewards`; v3) set to 1, land that is not joined to the capital by land also counts as overseas (Old World) for the exploration rewards. It is meant for maps such as archipelagos, where shallow water joins the islands. Python: `CvTraitInfo.isOverseasByLandmass()`.

```xml
<ExplorationRewards>
	<ExplorationReward>
		<ExplorePlotType>EXPLORE_PLOT_WATER</ExplorePlotType>
		<CommerceType>COMMERCE_GOLD</CommerceType>
		<iPercent>10</iPercent>
	</ExplorationReward>
</ExplorationRewards>
```

## Features

### TraitInfo/FeatureEffects

A node with effects of features. `YieldChangeList` is in `trait-economy.md`. All the lists below have items with a `<FeatureType>` and a number. The values of all the traits are summed.

| Tag | Item | Meaning |
|---|---|---|
| `ProductionChanges` | `<FeatureProductionChange>`: `<iProductionChange>` | Production that you get when a worker removes that feature (cuts it). It is added after the reduction by the distance to the city and before `iFeatureProductionModifier`, the game speed and the population modifier. The trait of the owner of the city that receives the production is used. A jungle gives production too (in the base game it gives none). |
| `GrowthChanges` | `<FeatureGrowthChange>`: `<iGrowthChange>` | The chance that the feature spreads (the unit of the base game's `iGrowth`: 1/10000; added for each neighboring tile with the same feature; forest is 8 and jungle is 16 in the base game). The trait of the owner of the tile is used, so it works **only in your territory**. Features that do not spread in the base game (flood plains and so on) spread too, but only where they could be placed. The game speed modifier applies too. |
| `HealthChanges` | `<FeatureHealthChange>`: `<iHealthPercent>` | Health of that feature in the area of a city, added to the base game's `iHealthPercent` (1/100: forest +50, jungle -25, flood plains -40, fallout -50). The result counts as health if positive and unhealthiness if negative (jungle +25 gives 0, +50 gives +0.25 like the forest). The trait of the owner of the city is used. |
| `HealChanges` | `<FeatureHealChange>`: `<iHealChange>` | Healing (%) of units on a tile with the feature, in any territory. |
| `Maintain` | `<MaintainFeature>`: `<bMaintain>` | See below. |
| `Routes` | `<FeatureRoute>`: `<RouteType>` | See below. |
| `Conversions` | `<FeatureConversion>`: `<ConvertFeatureType>`, `<iConversionChance>` | See below. |

- The text shows a line for each, for example "Production from cutting a jungle +30", and the chances and the health are shown as decimals.
- Python: `CvTraitInfo` and `CyPlayer`: `getFeatureProductionChange(eFeature)`, `getFeatureGrowthChange(eFeature)`, `getFeatureHealthChange(eFeature)`; `CvTraitInfo.getFeatureHealChange(eFeature)`.

```xml
<FeatureEffects>
	<ProductionChanges>
		<FeatureProductionChange>
			<FeatureType>FEATURE_JUNGLE</FeatureType>
			<iProductionChange>30</iProductionChange>
		</FeatureProductionChange>
	</ProductionChanges>
	<HealthChanges>
		<FeatureHealthChange>
			<FeatureType>FEATURE_JUNGLE</FeatureType>
			<iHealthPercent>25</iHealthPercent>
		</FeatureHealthChange>
	</HealthChanges>
</FeatureEffects>
```

### FeatureEffects/Maintain

- In your territory, building an improvement does not remove the feature (forest, jungle and so on); it stays under the improvement. The owner of the tile decides whose trait is used (the same as FFH2). The same format as the tag of the civilization in FFH2.
- A tile that nobody owns, and a job without an improvement (only cutting), work as before.
- When the feature is kept, the time to remove it is not added (FFH2 adds it), there is no production from cutting, and the technology that is needed to remove it (Bronze Working and so on) is not needed (as in FFH2).
- The yield of the feature is added, and the health (forest +0.5, jungle -0.25) stays.
- The help text of the worker action says "The forest stays", and the forecast of the yield uses the kept feature.
- An improvement that is placed in Advanced Start does not remove the feature.
- The AI's decisions about jobs are not changed.
- The text shows "Stays when an improvement is built: Forest, Jungle".

```xml
<Maintain>
	<MaintainFeature>
		<FeatureType>FEATURE_FOREST</FeatureType>
		<bMaintain>1</bMaintain>
	</MaintainFeature>
</Maintain>
```

### FeatureEffects/Routes

- In your territory, a tile with that feature is treated as a road of the type `RouteType`, even without a road (for example, the forests and jungles of your territory are treated as roads).
- **Movement:** only units of the same team (workers and settlers too) can move at the cost of the route; if the tile also has a real road, the better one is used. To cross a river a bridge technology is needed, as for a real road. Unlike a real road, units of other teams cannot use it.
- **Trade network:** it connects the cities and the resources of the team (a resource in a forest joins the network without a road).
- When the feature of a tile changes, the trade network is computed again.
- No road is drawn on the map, and the yield that a road gives (a railroad with a mine and so on) is only for real roads.
- The AI's decisions about jobs are not changed.
- The text shows "Treated as a road in your territory (movement and trade network): Forest, Jungle".

```xml
<Routes>
	<FeatureRoute>
		<FeatureType>FEATURE_FOREST</FeatureType>
		<RouteType>ROUTE_ROAD</RouteType>
	</FeatureRoute>
</Routes>
```

### FeatureEffects/Conversions

- In your territory, each turn a tile with the feature changes to another feature with the chance `iConversionChance` (1/10000).
- A tile does not change if the new feature cannot be placed on its terrain (`isTerrain`, `bNoCoast`, `bNoRiver`), on a peak, in a city, or when an improvement needs the original feature (a lumbermill for a forest, and so on).
- The text shows, for example, "Each turn a forest in your territory becomes a jungle with a chance of 1%".
- Python: `CvTraitInfo.getNumFeatureConversions()`, `getFeatureConversionFrom(i)`, `getFeatureConversionTo(i)`, `getFeatureConversionChance(i)`.

```xml
<Conversions>
	<FeatureConversion>
		<FeatureType>FEATURE_FOREST</FeatureType>
		<ConvertFeatureType>FEATURE_JUNGLE</ConvertFeatureType>
		<iConversionChance>100</iConversionChance>
	</FeatureConversion>
</Conversions>
```

## Borders and movement

### TraitInfo/Borders

A node with tags about your territory. `iEnemyMoveCost` and `EnemyAttrition` are in `trait-military.md`.

| Tag | Value | Meaning |
|---|---|---|
| `bNoPillage` | boolean | Units of other teams (barbarians too) cannot pillage in your territory, neither improvements nor roads. The owner of the tile decides whose trait is used. Your own units are as before. The AI too. |
| `bNoGlobalWarming` | boolean | Global warming does nothing on the tiles of your territory (no loss of a feature, no change into desert, no destruction of an improvement). Global warming works on a land tile chosen at random; if the tile is in your territory, nothing happens for that time and it does not move on to another tile (so other civilizations do not suffer more). The random numbers used are the same as in the base game. Fallout from nuclear weapons is not affected. |
| `iRouteMovementModifier` | int (%) | The movement cost (%) of a road or a railroad between two tiles in the territory of your team. -50 makes it twice as fast: in the base game a road lets a unit with 1 move go 2 tiles, with -50 it is 4 tiles. A railroad with 0 cost is not changed. The path finding too. |
| `PassableTerrains` | list of `<TerrainType>` | Units can enter these impassable tiles in the territory of your team. `TERRAIN_PEAK` is a peak tile. |
| `PassableFeatures` | list of `<FeatureType>` | The same, for features. |
| `Wall` (v3) | node | A wall on the land border (see below). It has `iGateEdges` (int): one edge in so many stays open as a gate. 4 when left out, 0 for no gates. |
| `Occupation` (v3) | node | At war, your units occupy enemy land, which becomes your territory (see below). It has `iTurnsAfterPeace` (int): the turns from the peace until the land goes back. When left out it is as long as a peace treaty, 10 (`PEACE_TREATY_LENGTH` of `GlobalDefines.xml`). 0 gives it back at once, -1 never. With `iTurnsWithoutUnit` (int) a tile goes back after that many turn ends in a row without a unit of yours on it (never when left out or 0). With `bRetakeOnEnter` (boolean) a tile is retaken as soon as an enemy unit enters it. |
| `ExtendAlong` (v4) | node | The borders of your cities go on along forests or roads, beyond the culture range (see below). It holds `Features` (a list of `<FeatureType>`), `Routes` (a list of `<RouteType>`) and `iRange` (an integer: how many tiles beyond the culture range; left out or 0, as far again as the culture range of the city). |

- `PassableTerrains` and `PassableFeatures`: checked in the same order as the base game (peak, feature, terrain). Only for the tiles of the territory of the team, and there is **no damage and no extra movement cost** (the same as `iDamagePercent` 0 of `Movement/ImpassablePlotPassages` of a promotion). All land units can use it (also workers without a unit combat type). The promotion `Movement/ImpassablePlotPassages` lets a unit enter outside the territory too, but with damage.
- `Wall`: a wall stands on each edge between a land tile of yours and a land tile of another civilization or of nobody, but not next to water or peaks. Units at war with you (barbarians too) can neither move nor attack across it and have to use the gates. Air units fly over it, and all other units pass freely. Each part of your land has at least one gate.
  - The wall is built anew on the border of the moment each turn. The place of an edge decides whether it is a gate, so the gates stay when the border moves elsewhere.
  - The wall is drawn as the Great Wall or as lines ([labyrinth-walls.md](labyrinth-walls.md)).
  - When the player loses the trait, the wall of that moment stays and moves no more. The walls of a tile go when the tile changes its owner.
  - With several traits, the smallest `iGateEdges` is used.
- `Occupation`: when a land combat unit ends the turn in the territory of a civilization you are at war with, it occupies the tile. The tile becomes your territory, whatever the culture says, and stays yours when the unit leaves (unless `iTurnsWithoutUnit` gives it back).
  - It is like any other land of yours: your cities can work it, its resource and its road join your trade network, your units heal as in your own territory, and it counts for the domination victory. The cities of the enemy cannot use it.
  - Tiles that cannot be occupied: cities, water, land of nobody, and tiles with the walls of a labyrinth (`raiseLabyrinth` in `trait-hooks.md`).
  - The tile goes back to its owner when only enemy combat units of the occupier stand on it at the end of the turn. They do not need the trait.
  - After a peace the land goes back in `iTurnsAfterPeace` turns. If there is war again before that, the count starts anew. An enemy that capitulates and becomes a vassal counts as at peace.
  - A city you found on occupied land stays yours. If you lose the trait, all the occupied land goes back.
  - With several traits, the longest `iTurnsAfterPeace` is used.
  - **AI:** an AI with the trait spreads its units over the land of the enemy. An AI without it also takes its own land back.
- `ExtendAlong`: the borders of a city go on along these tiles while they are joined to the city (in 8 directions). Features and routes can be mixed (road, forest, road). For railroads write `ROUTE_RAILROAD` as well as `ROUTE_ROAD`.
  - Culture decides the owner, as with any border. The borders do not enter the land of another civilization until your culture is higher there. They grow from the next turn on.
  - When a forest is cut, a road is destroyed, the city is gone or the trait is lost, the land beyond is lost at once. A city in revolt, or one just founded, does not extend its borders.
  - With several traits, the features and routes are those of all of them, and `iRange` is the longest.
- The texts show a line for each, for example "Units of other nations cannot pillage in your territory".
- Python: `CyPlayer.isNoGlobalWarmingInBorders()`, `CvTraitInfo.isNoGlobalWarmingInBorders()`, `CvTraitInfo.isPassableTerrainInBorders(i)`, `isPassableFeatureInBorders(i)`, `CvTraitInfo.isBorderWall()`, `getBorderWallGateEdges()`, `CyPlayer.getBorderWallGateEdges()` (-1 without such a trait), `CyPlayer.hasBorderWalls()`, `CvTraitInfo.isOccupation()`, `getOccupationKeepTurns()`, `getOccupationUnheldTurns()`, `isOccupationRetakeOnEnter()`, `CyPlot.getOccupier()` (the player that occupies the tile, -1 for none), `CyPlot.getOccupationTurns()`.

```xml
<Borders>
	<bNoPillage>1</bNoPillage>
	<iRouteMovementModifier>-50</iRouteMovementModifier>
	<PassableTerrains>
		<TerrainType>TERRAIN_PEAK</TerrainType>
	</PassableTerrains>
</Borders>
```

### TraitInfo/bInlandCanals

- Value: boolean. Default false.
- The ships of the player can enter a fort (`bActsAsCity`) or a city that does not touch water.
- In the base game a ship can enter a land tile only if it is treated as a friendly city (a fort in the territory of your team, or of a team with open borders or a vassal's, with no enemy unit) and has water in the 8 tiles around it; so a canal made of forts is not possible where the land is 3 or more tiles wide. This tag removes only the second condition.
- A ship can also enter a fort **outside your own territory** (as long as the ship can enter that territory: with open borders or at war): a fort in nobody's territory, and a fort in another nation's territory. It must not be a city and must have no enemy unit. The ship does not attack.
- The first condition and the need for a city that can build ships (a city next to water) are as in the base game.
- The trait of the owner of the ship is used.
- The AI's ships also take the forts and cities that they can enter as targets. The AI's workers do not build forts to make an inland canal.
- Python: `CyPlayer.isInlandCanals()`.

### TraitInfo/iWorkerSpeedModifier

- Value: int (%). The speed of the work of workers (for the whole civilization, applied once). Existing saves: start.

### TraitInfo/bImprovementUpgradeUnworked

- Value: boolean. Default false.
- Improvements in your culture area (the owner of the tile is the player) grow each turn even if no citizen works them (a cottage, a hamlet, a village, a town, and the like: the improvements that have `ImprovementUpgrade`). It includes tiles outside the area of a city.
- The speed is the same as the base game (`iImprovementUpgradeRateModifier` works too). A tile that is not worked is advanced at the turn change of the tile; a worked tile is advanced as in the base game by its city (not when that city is in disorder).
- Python: `CyPlayer.isImprovementUpgradeUnworked()`.

### TraitInfo/TerrainTrades

- Value: a list of `<TerrainTrade>` with `<TerrainType>` and `<bTerrainTrade>`. The same format as the tag of a technology.
- The terrain joins the trade network of the team (like rivers and the sea, resources and trade routes are joined without a road).
- `TERRAIN_HILL` and `TERRAIN_PEAK` mean hill tiles and peak tiles (as in `TerrainYieldChanges`). With `TERRAIN_PEAK`, a peak does not stop the network even though it cannot be passed.
- It is added to the team count of the technology, so the network is computed again at once. Existing saves: start. When teams join by a permanent alliance, the traits of the side that joins are not counted again.
- The text shows "Terrains that join the trade network: Desert".

### TraitInfo/TerritoryRoutes

- Value: a list of `<TerritoryRoute>` with `<TerrainType>` and `<RouteType>`.
- When a tile of that terrain becomes your territory (a city is founded, the culture grows, conquest, a trade), a road of that type is built on it, once. No technology is needed. A better road that is already there stays. A road that was pillaged is not repaired.
- A hill counts as `TERRAIN_HILL` and as the terrain under it; a peak counts as `TERRAIN_PEAK`.
- The text shows "A road is built on tiles that become your territory: Hills".
- Python: `CvTraitInfo.getTerritoryRouteType(eTerrain)`.

```xml
<TerritoryRoutes>
	<TerritoryRoute>
		<TerrainType>TERRAIN_HILL</TerrainType>
		<RouteType>ROUTE_ROAD</RouteType>
	</TerritoryRoute>
</TerritoryRoutes>
```

### TraitInfo/MapWrap

- Value: a node with seven flags, all optional.
- The edges of the map. On a normal map (a cylinder) the east and west edges are connected for everyone from the start, and the north and south edges are not. On a flat map neither is.
- `bWrapX`, `bWrapY`: connect the east and west edges, or the north and south edges, **for everyone in the game**. When a new map is made, the traits of the leaders and civilizations that take part decide it. A trait gained during the game connects them while a player who has it is alive. Movement, sight, city tiles, borders, trade routes and distances all cross the edge.
- `bMeltIce`: while `bWrapX` or `bWrapY` connects an edge during the game, all the ice of the map melts. When the edge is disconnected the ice comes back, and ships that it would shut in move to the open sea.
- `bOwnerWrapX`, `bOwnerWrapY`: **only this player** crosses the east and west edges, or the north and south edges. The names say units, but it is not only the units: the borders, city tiles and trade network cross too.
  - What crosses: the movement of the units, attacks and landings across the edge, and the sight of the units. The city tiles and the culture (borders) of the cities of this player. The trade network of this player (roads, railways, coast and sea). The edges look connected on the screen of this player.
  - The maintenance for the distance to the capital takes the shorter way across the edge.
  - What does not: trade connections by rivers, the sight of cities, the distance for the profit of trade routes, the continents (colony maintenance), and the range of aircraft.
  - The units, city tiles, borders and trade network of the other players cannot cross. Their units cannot strike back across the edge.
  - On a normal map the sea at the north and south edges is all ice. To let ships cross it, give them a promotion that can enter ice (`ImpassablePlotPassages`, [promotion.md](promotion.md)) with `FreePromotionSets` ([trait-military.md](trait-military.md)).
  - The AI crosses with its ships. Apart from its own city tiles (improvements by workers), its land units usually do not choose targets beyond the edge.
- `bNoWrapX`, `bNoWrapY`: disconnect the east and west edges, or the north and south edges, **for everyone in the game**. Together with `bOwnerWrapX` and `bOwnerWrapY` they make a world where only the holder can cross the edges.
  - When a new map is made and a leader who has the trait takes part, the map is made without the connection from the start. For slots with a random leader and for scenarios, the edges are cut when the game starts (a continent that lies across the edge is split). An edge that was cut stays cut, also after the holder dies.
  - On the first turn a human player who cannot cross is told that the edges of the map are not connected, and by which leader and trait (a message in the event log and a popup with "OK").
  - A trait with `bWrapX` or `bWrapY` in the same game connects the edges again.
  - On a map that is connected neither east and west nor north and south, there is no circumnavigation bonus (not even after every tile is revealed, and not for a holder of `bOwnerWrapX` or `bOwnerWrapY` either). While one direction is still connected, that direction decides it.
- To change `bWrapX` and `bWrapY` from Python, use `CyMap.setExtraWrap` ([python-api.md](python-api.md)).

```xml
<MapWrap>
	<bOwnerWrapX>1</bOwnerWrapX>
	<bOwnerWrapY>1</bOwnerWrapY>
	<bNoWrapX>1</bNoWrapX>
	<bNoWrapY>1</bNoWrapY>
</MapWrap>
```

## Barbarians

### TraitInfo/Barbarian

A node with fourteen tags. `bNoAIBonus` and `bNoCityFlip` work for the whole world if any living player has the trait. The others work for the whole team if any player of the team has it.

| Tag | Value | Meaning |
|---|---|---|
| `bAlly` | boolean | Peace with the barbarians (the same name as FFH2). At the start of the game, the barbarians do not declare war. If the player gains the trait during the game, peace is made with the barbarians; if the player loses it, the barbarians declare war. The team and the barbarians can enter each other's territory. Animals are barbarians too, so they do not attack (they do not enter owned land, as in the base game). Because there is peace, you cannot attack barbarian cities and units. New players that appear in the middle of a game, such as colonies, are as in the base game. |
| `bVision` | boolean | You share the vision of the barbarians: you see the tiles that barbarian units (animals too) and cities see (not invisible units). It uses the "stolen vision" mechanism of the base game (the effect of the Espionage mission "Steal plans" in the expansion). It is turned on at once when the trait is gained, is kept up, and when the trait is lost it stops (also the vision that a spy stole from a barbarian city). If the player dies and the trait is gone, it stops within 2 turns. |
| `bPermanentAlliance` | boolean | Used with `bAlly`. Neither side can declare war (no war comes from vassals, defensive pacts, events or Python either). |
| `bNoAIBonus` | boolean | The AI loses its combat bonus against the barbarians (+25% at every difficulty). The bonus against animals stays as in the base game, and so does the number of free wins. |
| `bNoCityFlip` | boolean | Barbarian cities never revolt or flip because of culture (not even to the culture of the owner of the trait). |
| `bHeal` | boolean | While at peace with the barbarians, units heal in barbarian lands and cities as in their own. |
| `bHandOverCities` | boolean | Used with `bAlly`. When you capture a city, you can hand it to the barbarians (barbarian defenders are placed in it). The AI hands over the cities that it would raze, and the captured cities of population 4 or less or more than 8 plots from its capital (it keeps holy cities, cities with a world wonder, cities it founded and its only city). |
| `bCityView` | boolean | You can open the screen of a barbarian city you have found (view only). |
| `bUnitsJoin` | boolean | Used with `bAlly`. Barbarian units in your own territory (not animals) join you at the start of your turn. |
| `iGatherRange` | integer | Used with `bAlly`. Barbarians with nothing to raid nearby come to your cities within this distance. |
| `bShareMilitaryTech` | boolean | Used with `bAlly`. At the start of your turn, the barbarians learn your military techs (the prerequisites of combat units and the techs to use their resources). |
| `bTrade` | boolean | Used with `bAlly`. Trade routes with barbarian cities connected by roads, rivers or coasts (not with no foreign trade). |
| `bUseBonuses` | boolean | Used with `bAlly`. You use the resources in barbarian lands that the barbarian cities connected to your capital can work (no improvement needed). |
| `bSpawnInSight` | boolean | Used with `bAlly`. Barbarian units can also appear in your sight (your territory too) and near your units. |

- Python: `CyTeam.isBarbarianAlly()`, `CvTraitInfo.isBarbarianVision()`, `CyTeam.isBarbarianVision()`, `CvTraitInfo.isBarbarianPermanentAlliance()`, `isBarbarianNoAIBonus()`, `isBarbarianNoCityFlip()`, `isBarbarianHeal()`, `isBarbarianHandOverCities()`, `isBarbarianCityView()`, `isBarbarianUnitsJoin()`, `getBarbarianGatherRange()`, `isBarbarianShareMilitaryTech()`, `isBarbarianTrade()`, `isBarbarianUseBonuses()`, `isBarbarianSpawnInSight()`, `CyCity.getRevoltTestProbability(ePlayer)`.

```xml
<Barbarian>
	<bAlly>1</bAlly>
	<bVision>1</bVision>
	<bPermanentAlliance>1</bPermanentAlliance>
	<bNoAIBonus>1</bNoAIBonus>
	<bNoCityFlip>1</bNoCityFlip>
	<bHeal>1</bHeal>
	<bHandOverCities>1</bHandOverCities>
	<bCityView>1</bCityView>
	<bUnitsJoin>1</bUnitsJoin>
	<iGatherRange>8</iGatherRange>
	<bShareMilitaryTech>1</bShareMilitaryTech>
	<bTrade>1</bTrade>
	<bUseBonuses>1</bUseBonuses>
	<bSpawnInSight>1</bSpawnInSight>
</Barbarian>
```

## Resources

### TraitInfo/Reveal/Bonuses

- Value: a list of `<BonusType>`. It is in the node `Reveal`, which has other tags in `trait-diplomacy.md`.
- The team of a player who has the trait can see those resources without the technology of `TechReveal` (the same as the discovery of a resource by a random event).
- The tile gives the yield of the resource (and of an improvement with the resource), and an improvement like a mine can discover the resource.
- To use the resource (to connect it to the trade network) the technology `TechCityTrade` is still needed.
- It works only while the player has the trait (unlike the discovery by an event, nothing is recorded in the team). The message "resource discovered" is not shown when the player gets the technology of `TechReveal` later.
- The text shows "Resources that can be seen without technology: Oil, Uranium" (links).
- Python: `CyPlayer.isTraitRevealBonus(eBonus)`, `CvTraitInfo.isRevealBonus(eBonus)`.

```xml
<Reveal>
	<Bonuses>
		<BonusType>BONUS_OIL</BonusType>
	</Bonuses>
</Reveal>
```

## Conquest and civics

### TraitInfo/Conquest/bStateReligion, ReligionBuildings

- Both are in the node `Conquest` and work only when a city is conquered.
- `bStateReligion` (boolean): your state religion spreads to the conquered city.
- `ReligionBuildings`: a list of `<SpecialBuildingType>` (`SPECIALBUILDING_TEMPLE`, `_MONASTERY`, `_CATHEDRAL`). In the conquered city, the buildings of the state religion of those special building types are built (the unique building of the civilization, if there is one), **but only if the conditions for building are met** (technology, the religion in the city, the number of temples that a cathedral needs, and so on; all conditions except the cost). It is tried twice, so that a temple built here is counted for the cathedral.

```xml
<Conquest>
	<bStateReligion>1</bStateReligion>
	<ReligionBuildings>
		<SpecialBuildingType>SPECIALBUILDING_TEMPLE</SpecialBuildingType>
		<SpecialBuildingType>SPECIALBUILDING_MONASTERY</SpecialBuildingType>
	</ReligionBuildings>
</Conquest>
```

### TraitInfo/NoTechCivics

- Value: a list of `<CivicType>`. Optional.
- The civics that the player can adopt **without the technology**. The text of the civic also shows the name of the trait.

## Start of the game

### TraitInfo/StartBias/SeaStart

- Value: a node with `ShipUnitClass` (needed; `NONE` is no ship) and the distance of the start from land, `iMinLandDistance` and `iMaxLandDistance` (tiles, 2 and 5 when left out, v3). If it is written, it is on. It is inside the node `StartBias`, which has the other start bias tags (in `building-civ.md`).
- The player **starts at sea**, and the starting units (including the extra units of the AI by the difficulty) are on a ship of the class `ShipUnitClass`. The ship is the civilization's unit (a unique unit replaces it). A class that is not a ship, or a class that the civilization does not have, is the same as no ship.
- **Starting position:** after the land starting positions are assigned and adjusted as in the base game, the position is moved to a sea tile. The candidates are tiles that are not a lake, can be passed (no ice), that ships can enter, with no unit, and that are not another starting position. The open ocean is tried first, then the coast, chosen at random. The conditions are loosened in this order: `iMinLandDistance` to `iMaxLandDistance` tiles from land (from 1 for coast) and at least `startingPlotRange()` from other starting positions; then 1 to `iMaxLandDistance` + 3 tiles and at least half of that distance; then anywhere. If no ocean or coast tile can be chosen, the player starts on land as usual.
- The land starting position that was assigned first becomes empty, and in the regions it can be a New World where nobody started. The sea starting position belongs to no region. The camera at the start shows the sea position.
- **Bias:** this player does not use the biases of the civilization and traits, unless the map has no sea (water that is not a lake), in which case the player starts on land and the biases work.
- **The ship:** all land units are put on the start tile, and as many ships as are needed for the units that can board (`iCargo`, `SpecialCargo`, `DomainCargo`) are made, and the units board. Units that cannot board (a settler on a caravel) stay at sea without a ship (like a unit put in the World Builder; if next to land it can land, and if a declaration of war or a change of borders makes the game check the tile, it is moved to the nearest land). If no unit can board, one ship is still made. The ship's UnitAI is `UNITAI_SETTLER_SEA` if it can carry land units.
- **The AI:** while the player has no city, a ship with a settler goes to a city site at once (in the base game it waits until it is full, so the AI did not found a city). If it knows no site, it moves one turn toward unexplored tiles and water next to visible land, and looks for a site again each turn. A site is a visible tile where the value of founding a city is above `AI_getMinFoundValue` (on a continent without a city, only coastal tiles).
- **Domination victory:** a player who started at sea and has not yet founded the first city blocks a domination victory like a team that has cities (in the base game it was enough that no other team had a city, so if a human founded a city before the AI landed, he won).
- The units that boarded have movement points left, so they can land in the first turn.
- **Does not work:** with Advanced Start (`GAMEOPTION_ADVANCED_START`), and in a scenario where the starting positions are decided (a World Builder map that includes the players). Only the traits of the leader and the civilization count (traits that are gained by `TraitGain/RandomBasic` or `ConditionalFreeTraits` come after the starting units). With several traits, the ship of the trait with the lowest number is used.
- Python: `CvTraitInfo.isSeaStart()`, `getSeaStartUnitClass()`, `getSeaStartMinLandDistance()`, `getSeaStartMaxLandDistance()`.

```xml
<StartBias>
	<SeaStart>
		<ShipUnitClass>UNITCLASS_GALLEY</ShipUnitClass>
	</SeaStart>
</StartBias>
```
