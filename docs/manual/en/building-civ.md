# Building, civilization and leader tags

Tags this mod adds to `BuildingInfo` in `CIV4BuildingInfos.xml` (the schema is `CIV4BuildingsSchema.xml`), to `CivilizationInfo` in `CIV4CivilizationInfos.xml` and to `LeaderHeadInfo` in `CIV4LeaderHeadInfos.xml` (the schema of both is `CIV4CivilizationsSchema.xml`). Every tag is optional. Write the tags in the order of the schema. Several of them are tags that also exist in traits or civics; where that is so, it is noted.

A building has an effect only while it is not obsolete, unless it says otherwise. "A building of the class" means any building of the building class, so a unique building counts too.

Related tags are in other chapters: the building tags for founding and conquering cities (`iNewCityPopulation`, `bNewCityStateReligion`, `NewCityCultureLevel`, `iOccupationTimeModifier`, `iOccupationTimeModifierPerCity`) are described with the trait tags in `trait-cities.md`; `FreeTraits` of a building is in `improvement-civic.md`; `CityPrereqs` has the same tags for units (`unit.md`).

## Buildings

### BuildingInfo/iPlotRadius, PlotRadiusCultureLevel

- Value: `iPlotRadius` is an int (the largest is 4); `PlotRadiusCultureLevel` is a `CULTURELEVEL_...` (optional).
- A city that has the building uses `iPlotRadius` as the radius of its city area. If the radius of the owner (see `iCityRadiusChange` in `trait-cities.md`) is larger, that is used. It does not stop the building from being built.
- With `PlotRadiusCultureLevel`, it works only when the culture level of the city is at least that level.
- The text shows "City radius 3", and with the culture level "City radius 3 with Fledgling culture or more". It has the same name as the tag in Fall from Heaven 2.

```xml
<iPlotRadius>3</iPlotRadius>
<PlotRadiusCultureLevel>CULTURELEVEL_DEVELOPING</PlotRadiusCultureLevel>
```

### AngryYieldChanges, AngryCommerceChanges, UnhealthyYieldChanges, UnhealthyCommerceChanges

- Value: `<iYield>` lists (food, production, commerce) and `<iCommerce>` lists (gold, research, culture, espionage). The tags are in `BuildingInfo`, `TraitInfo` and `CivicInfo`.
- The city gets this yield or commerce for each angry citizen, or for each point of unhealthiness (the food that is lost by it). A negative value is a loss.
- A building gives it only to its own city (it counts the number of the building and obsolescence); a trait or a civic gives it to all the cities.
- It is added to the base value, so the modifiers of the yield and the commerce of the city apply to it.
- It is calculated at the start of the city's turn (before growth and production), and when the work of a city of a human player changes. It is also calculated again when something that changes anger or unhealthiness also makes the game assign the citizens again (population, buildings, civics, happiness and so on). A change that does not (for example a change of the health of a feature) shows from the next turn. The cities of the AI are calculated only at the start of the turn.
- The city screen shows it as a line in the list of buildings. The breakdown of the yield or commerce has separate lines for anger and for unhealthiness.
- The text shows "Per angry citizen: +1[production]" and "Per point of unhealthiness: ...".
- Python: `CyCity.getMiseryYieldByBuilding(eBuilding, eYield)`, `getMiseryCommerceByBuilding(eBuilding, eCommerce)`.

```xml
<AngryYieldChanges>
	<iYield>0</iYield>
	<iYield>1</iYield>
</AngryYieldChanges>
<UnhealthyCommerceChanges>
	<iCommerce>0</iCommerce>
	<iCommerce>1</iCommerce>
</UnhealthyCommerceChanges>
```

### BuildingInfo/WorldWonderYieldChanges, WorldWonderCommerceChanges, GlobalWorldWonderYieldChanges, GlobalWorldWonderCommerceChanges

- Value: `<iYield>` and `<iCommerce>` lists. The same tags are in `TraitInfo` (`trait-economy.md`).
- An effect that grows with the number of world wonders. `WorldWonder...` gives it for each world wonder in the city, `GlobalWorldWonder...` for each world wonder in all the cities of the owner. `...YieldChanges` add to the yield of the city, and `...CommerceChanges` add to the commerce of the building.
- Obsolete world wonders count (the same way the base game counts the limit of world wonders in a city). The building that has the effect works only while it is not obsolete.
- If you add the tag to a building in a saved game, the yield part is added the next time the number of world wonders or the buildings with the effect changes.
- The text shows "Per World Wonder in the city: +4[commerce]" and "Per World Wonder you own: +1[culture]".
- Python: `CyPlayer.getNumWorldWonders()`.

```xml
<WorldWonderCommerceChanges>
	<iCommerce>0</iCommerce>
	<iCommerce>0</iCommerce>
	<iCommerce>4</iCommerce>
</WorldWonderCommerceChanges>
```

### BuildingInfo/iHappinessPercentPerPopulation, iHealthPercentPerPopulation

- Value: int (%, a negative value is allowed).
- Happiness and health that grow with the population of the city: population x N / 100, rounded toward 0, for each building. 50 gives +1 for each 2 population; -25 gives +1 unhappiness (or unhealthiness) for each 4 population.
- It is calculated again when the population changes and when the building is built, destroyed or becomes obsolete.
- The text shows "Per 2 population: +1[happy]". A value that 100 cannot be divided by shows "Per 100 population: +30[happy]".

### BuildingInfo/GlobalBuildingExtraCommerces

- Value: a list of `<GlobalBuildingExtraCommerce>`, each with `<BuildingClassType>` and `<CommerceChanges>` (integers, in the order gold, research, culture, espionage).
- While the player has this building, the buildings of the given class in **all the cities** of the player give +N commerce each. Several of this building add up. The affected building also has to be not obsolete.
- The city screen shows it in the list of buildings.
- The text shows "Library in all cities: +1[research]" (a class for which the civilization has no building is not shown).
- Python: `CyPlayer.getBuildingClassExtraCommerce(eBuildingClass, eCommerce)`, `CvBuildingInfo.getNumGlobalBuildingExtraCommerces()`, `getGlobalBuildingExtraCommerceClass(i)`, `getGlobalBuildingExtraCommerceType(i)`, `getGlobalBuildingExtraCommerceValue(i)`.

```xml
<GlobalBuildingExtraCommerces>
	<GlobalBuildingExtraCommerce>
		<BuildingClassType>BUILDINGCLASS_LIBRARY</BuildingClassType>
		<CommerceChanges>
			<iCommerce>0</iCommerce>
			<iCommerce>1</iCommerce>
		</CommerceChanges>
	</GlobalBuildingExtraCommerce>
</GlobalBuildingExtraCommerces>
```

### BuildingInfo/FeatureYieldChanges (v3)

- Value: a list of `<FeatureYieldChange>`, each with `<FeatureType>` and `<YieldChanges>` (in the order food, production, commerce; negative values are allowed).
- The tiles with that feature (forest and so on) in the radius of the city with this building give more yield. It works as `RiverPlotYieldChanges` of the base game does for river tiles: the city gets the yield of the tiles that its citizens work. Impassable tiles are left out. An obsolete building has no effect.
- When a tile is in the radius of two cities, only the buildings of the city that the tile is assigned to count. The effect adds to `FeatureEffects/YieldChangeList` of the traits.
- The AI values the building more for each tile with the feature in the city radius. Whether its workers chop a forest does not change.
- The text shows "Forest Tiles: +1[production]".
- Python: `CvBuildingInfo.isFeatureYieldChange()`, `getFeatureYieldChange(iFeature, iYield)`, `CyCity.getFeaturePlotYield(eFeature, eYield)`.

```xml
<FeatureYieldChanges>
	<FeatureYieldChange>
		<FeatureType>FEATURE_FOREST</FeatureType>
		<YieldChanges>
			<iYield>0</iYield>
			<iYield>1</iYield>
		</YieldChanges>
	</FeatureYieldChange>
</FeatureYieldChanges>
```

### Building effects that grow

These tags make a building stronger when something happens: a technology is learned, or a resource is available. The effect is for each building (not obsolete), and each has a list of items. Commerce here is an integer like the base game (1 is +1 commerce).

#### BuildingInfo/TechChanges

- Value: a node with five lists. Each item is for one technology; while the team has the technology, the effect is added.

| List | Item | Effect |
|---|---|---|
| `Commerces` | `<TechCommerceChange>`: `<TechType>`, `<CommerceChanges>` | Commerce of the building. |
| `Yields` | `<TechYieldChange>`: `<TechType>`, `<YieldChanges>` | Yield of the city. |
| `Happiness` | `<TechHappinessChange>`: `<TechType>`, `<iHappiness>` | Happiness (a negative value is allowed). |
| `Health` | `<TechHealthChange>`: `<TechType>`, `<iHealth>` | Health (a negative value is allowed). |
| `Specialists` | `<TechSpecialistChange>`: `<TechType>`, `<SpecialistType>`, `<iSpecialistCount>` | Specialist slots. |

- The effect is calculated again when buildings come, go or become obsolete, and when the technologies of the team change.
- The yield is part of the "buildings" subtotal in the breakdown of the yield of the city screen.
- The text always shows all items: "With Pottery: +2[gold] +1[research]", "With Writing: Scientist slots +1".
- Python: `CvBuildingInfo.getNumBuildingChanges()` and, for item `i`, `getBuildingChangeSourceType(i)`, `getBuildingChangeSource(i)`, `getBuildingChangeEffect(i)`, `getBuildingChangeIndex(i)`, `getBuildingChangeValue(i)`.

```xml
<TechChanges>
	<Commerces>
		<TechCommerceChange>
			<TechType>TECH_POTTERY</TechType>
			<CommerceChanges>
				<iCommerce>2</iCommerce>
				<iCommerce>1</iCommerce>
			</CommerceChanges>
		</TechCommerceChange>
	</Commerces>
	<Specialists>
		<TechSpecialistChange>
			<TechType>TECH_WRITING</TechType>
			<SpecialistType>SPECIALIST_SCIENTIST</SpecialistType>
			<iSpecialistCount>1</iSpecialistCount>
		</TechSpecialistChange>
	</Specialists>
</TechChanges>
```

#### BuildingInfo/BonusCommerceChanges, BonusYieldChanges, VicinityBonusYieldChanges

- Value: lists of `<BonusCommerceChange>` (`<BonusType>`, `<CommerceChanges>`), `<BonusYieldChange>` and `<VicinityBonusYieldChange>` (`<BonusType>`, `<YieldChanges>`).
- `BonusCommerceChanges` and `BonusYieldChanges` work when the city can use the resource (it is in the trade network). `VicinityBonusYieldChanges` works when the resource is in the city area and developed (the same test as `CityPrereqs/VicinityBonuses`; a connection to the trade network is not needed).
- It is added for each building (not obsolete).
- The effect is calculated again when the resources change and when buildings come or go. The resources of the city area are also calculated at the start of each turn, so a new improvement or a lost tile shows **in the next turn**. But when a change makes the city able (or unable) to use a resource, and the same building depends on that resource in `BonusCommerceChanges` or `BonusYieldChanges`, everything is calculated again at once, so the part for the city area changes then too.
- The text shows "With Copper: +2[gold]" and "With Iron developed in the city radius: +2[food]".

```xml
<BonusYieldChanges>
	<BonusYieldChange>
		<BonusType>BONUS_COPPER</BonusType>
		<YieldChanges>
			<iYield>0</iYield>
			<iYield>1</iYield>
		</YieldChanges>
	</BonusYieldChange>
</BonusYieldChanges>
<VicinityBonusYieldChanges>
	<VicinityBonusYieldChange>
		<BonusType>BONUS_IRON</BonusType>
		<YieldChanges>
			<iYield>2</iYield>
		</YieldChanges>
	</VicinityBonusYieldChange>
</VicinityBonusYieldChanges>
```

### Conditions to build

The conditions below are checked for the city that builds. A different tag must be met in addition to the other conditions of the building; the items in a list mean "any one of them" where it says so. In the production list, a building whose condition is not met is shown in gray (except where it says otherwise), and in the Civilopedia the conditions are always shown (in the game only the conditions that are not met). They are checked each time, so they work in existing saved games. They do not apply to free buildings, and a building that is already built does not go away when the condition is lost.

For a condition that is checked during production: if the city stops meeting it while the building is in the production queue, the building is removed from the queue (the production stays in the building).

#### BuildingInfo/PrereqAndSettledSpecialists, PrereqOrSettledSpecialists

- Value: lists of `<PrereqAndSettledSpecialist>` / `<PrereqOrSettledSpecialist>`, each with `<SpecialistType>` and `<iNumSettled>` (optional, default 1).
- `PrereqAndSettledSpecialists`: the city needs at least N settled great people of **every** listed kind. `PrereqOrSettledSpecialists`: **any one** kind (if you write both, both are needed).
- Only settled great people count (the free specialists that a building gives do not).
- Settled great people stay with the city when it is conquered and do not decrease, so a building is removed from the queue only if Python or an event decreases them.
- The text shows "Requires: 1 settled Great Merchant and 1 settled Great Artist" and "Requires: 1 settled Great Scientist or 2 settled Great Engineers".

```xml
<PrereqAndSettledSpecialists>
	<PrereqAndSettledSpecialist>
		<SpecialistType>SPECIALIST_GREAT_MERCHANT</SpecialistType>
	</PrereqAndSettledSpecialist>
</PrereqAndSettledSpecialists>
<PrereqOrSettledSpecialists>
	<PrereqOrSettledSpecialist>
		<SpecialistType>SPECIALIST_GREAT_SCIENTIST</SpecialistType>
	</PrereqOrSettledSpecialist>
	<PrereqOrSettledSpecialist>
		<SpecialistType>SPECIALIST_GREAT_ENGINEER</SpecialistType>
		<iNumSettled>2</iNumSettled>
	</PrereqOrSettledSpecialist>
</PrereqOrSettledSpecialists>
```

#### BuildingInfo/PrereqOrBuildingClasses, PrereqNotInCityBuildingClasses

- Value: lists of `<BuildingClassType>`.
- `PrereqOrBuildingClasses`: the city has **any one** of the buildings. `PrereqNotInCityBuildingClasses`: the city has **none** of the buildings.
- They work in one direction. To make two buildings exclude each other, write the tag in both.
- Like `BuildingClassNeededs` of the base game, they use building classes, so a unique building counts, an obsolete building counts as present, and a class for which the civilization has no building is ignored (if no class can be used in `PrereqOrBuildingClasses`, there is no condition).
- If both of two exclusive buildings are in the queue, the other is removed when one is completed.
- The text shows "Requires: Barracks or Granary" and "Cannot be built in a city with: Barracks, Castle".
- (`PrereqInCityBuildings` of Caveman2Cosmos is the same as `BuildingClassNeededs` of the base game, so this mod does not have it.)

```xml
<PrereqOrBuildingClasses>
	<BuildingClassType>BUILDINGCLASS_BARRACKS</BuildingClassType>
	<BuildingClassType>BUILDINGCLASS_GRANARY</BuildingClassType>
</PrereqOrBuildingClasses>
<PrereqNotInCityBuildingClasses>
	<BuildingClassType>BUILDINGCLASS_CASTLE</BuildingClassType>
</PrereqNotInCityBuildingClasses>
```

#### BuildingInfo/CityPrereqs

- Conditions on the city that builds the building. The node and the tags are the same as `UnitInfo/CityPrereqs` and work in the same way; see `unit.md` for the tags (`iPopulation`, `CultureLevel`, `OrTerrains`, `OrFeatures`, `RawVicinityBonuses`, `VicinityBonuses`, `OrImprovements`).
- Points that are special for buildings:
  - `iPopulation` is checked only when the building is put in the production queue (the population falling by slavery or starvation does not remove it). The others are checked during production too.
  - A building that is hidden when the terrain, feature or undeveloped-resource condition is not met does not appear in the list (these conditions are hard to change in a city). Developed resources, improvements, culture level and population are shown in gray.
  - The conditions are not part of the test of whether a building can stay in a city, so a conquered city keeps its buildings.
  - The text shows, for example, "Requires a city population of 3 or more", "Requires Fledgling culture or more", "Requires in the city radius: Forest or Jungle" and "Requires developed in the city radius: Iron or Copper".

#### BuildingInfo/PrereqAndCivics, PrereqOrCivics

- Value: lists of `<CivicType>`.
- `PrereqAndCivics`: the player must have adopted **all** the listed civics. `PrereqOrCivics`: **any one** of them.
- The effect of a building that is already built stays when the civics change (there is no tag like `bRequiresActiveCivics` of Caveman2Cosmos).
- A wrong name is reported as an XML error in the log.
- The text shows "Requires: Tribalism and Animism" and "Requires: Hereditary Rule or Representation".

```xml
<PrereqOrCivics>
	<CivicType>CIVIC_HEREDITARY_RULE</CivicType>
	<CivicType>CIVIC_REPRESENTATION</CivicType>
</PrereqOrCivics>
```

#### BuildingInfo/bPrereqMetAllCivs (v3)

- Value: boolean. The player can start the building only after meeting every civilization that is still alive.
- The barbarians and the civilizations that are gone do not count. Vassals do.
- It is checked only when the building is put into the production queue. A new civilization (such as a freed colony) that appears after that does not remove the building from the queue.
- While the condition is not met, the text shows "There are civilizations you have not met yet". It does not show how many or which ones.
- Python: `CvBuildingInfo.isPrereqMetAllCivs()`, `CyTeam.hasMetAllCivs()`.

```xml
<bPrereqMetAllCivs>1</bPrereqMetAllCivs>
```

### BuildingInfo/ExtraTrainedUnits (v4)

A unit that the city with this building trains comes with more units of the same type. It is written like the tag of the traits with the same name ([trait-military.md](trait-military.md)). `iEveryTimes` counts for each city.

### BuildingInfo/PyOnBuilt, PyOnBeginTurn, PyOnCityAcquired, PyOnCityLost (v3)

- Value: a Python expression (a hook). The same events can be written without Python as `Actions` ([actions.md](actions.md#the-events-of-buildings-techs-and-civics)).
- `PyOnCityAcquired` / `PyOnCityLost`: when the player gets / loses a city that has the building (conquest, trade, culture). Names: `pCity` (the city of the new owner), `pPlayer`, `eBuilding`, and `iOldOwner` (`iNewOwner` for the loss), `bConquest`, `bTrade`.
- `PyOnBuilt`: when a city completes the building by production (not for free buildings, events or buildings that Python placed).
- `PyOnBeginTurn`: every turn, for each city that has the building (not obsolete), before growth and production. Once for each kind of building in the city.
- The names you can use: `pCity`, `pPlayer` (the owner) and `eBuilding`. Do not delete the city in a hook. A hook is not called in the World Builder.
- The common functions of `CvHookUtils.py` can be called (`gainGold`, `createUnits`, `addPromotion`, `healUnit`, `addCulture`, `isOnFeature` and so on; the same functions as the hooks of traits, see `trait-hooks.md`). The top of `EntryPoints\CvHookInterface.py` lists the hooks of all the kinds with when each is called, the names and samples.
- The text does not show what a hook does. Write it in the `Help` of the building.

```xml
<PyOnBuilt>gainGold(pPlayer, 30)</PyOnBuilt>
<PyOnBeginTurn>isEveryTurns(5) and addCulture(pCity, 10)</PyOnBeginTurn>
```

## Civilizations

### CivilizationInfo/Traits

- Value: a list of `<TraitType>`, the same format as `<Traits>` of a leader.
- The traits that the civilization has. A player has a trait if the leader **or** the civilization has it. If both have the same trait, the effect is only once.
- The list of leaders in the custom game setup shows the short names of the traits of the leader and also of the civilization. If a leader belongs to several civilizations, only the traits common to all of them are shown. If you combine a leader with another civilization by "Lead Any Civ", the short names stay those of the original civilization.

```xml
<Traits>
	<Trait>
		<TraitType>TRAIT_EXAMPLE</TraitType>
		<bTrait>1</bTrait>
	</Trait>
</Traits>
```

### CivilizationInfo/UniqueBuilds

- Value: a list of `<UniqueBuild>`, each with `<BuildType>` and `<bUniqueBuild>`.
- The worker jobs (improvements) that are special to the civilization. A player of that civilization can do the jobs that are written.
- Together with `PrereqOrTraits` of the `BuildInfo`, either of the two is enough.
- A job that is written in no civilization and has no `PrereqOrTraits` can be done by everyone, as before. **A job that is written in some civilization can be done only by that civilization** (and the traits of `PrereqOrTraits`).
- If the job has `ReplacedBuild`, it takes the place of the original job for that civilization. `UnitsFromBuild`, `ReplacedImprovement` and so on work as before. (They are described in `improvement-civic.md`.)
- Jobs are loaded before civilizations, so the names can be written as they are.
- The text of the civilization shows the unique improvements (only for civilizations that have them; the improvements of the traits of the civilization count, but not those of the traits of the leader). The text of the improvement shows the civilizations. The Civilopedia page of the civilization has a section "Unique improvements" (a civilization without them looks the same as before).
- A job that is not an improvement, such as a road, can be written too, but it is not in the text or the Civilopedia.
- Python: `CvCivilizationInfo.isUniqueBuild(i)`, `isBuildOfCivilization(i)`.

```xml
<UniqueBuilds>
	<UniqueBuild>
		<BuildType>BUILD_EXAMPLE_TERRACE</BuildType>
		<bUniqueBuild>1</bUniqueBuild>
	</UniqueBuild>
</UniqueBuilds>
```

### Start position bias

The start position of each player is the tile where a city is the most valuable (found value). These tags add a percent to that value for the tiles that the civilization or the traits like (if the total is below -100%, it is 0). The civilization uses the tags written with `StartBias...`; a trait writes the same things in a node `StartBias` without the prefix.

| In `CivilizationInfo` | In `TraitInfo/StartBias` | Meaning |
|---|---|---|
| `iStartBiasCoastal` | `iCoastal` | The start tile touches the ocean (not a lake; `MIN_WATER_SIZE_FOR_OCEAN`). |
| `iStartBiasRiver` | `iRiver` | The start tile is next to a river. |
| `StartBiasLatitudes` (v4): `<StartBiasLatitude>` (`<iMinLatitude>`, `<iMaxLatitude>`, `<iStartBias>`) | `Latitudes`: `<StartBiasLatitude>` | When the latitude of the start tile is in this range (both ends included). The south is negative and the north positive (-90 to 90). `iMinLatitude` is -90 when left out, `iMaxLatitude` 90: for the whole southern hemisphere write only `iMaxLatitude` -1. A tile in several ranges adds them up. A positive value only counts on land of 21 tiles or more, and on maps that choose the continent first (Continents and so on) the average of the tiles of the continent counts too. No effect on a map without these latitudes. |
| `iStartBiasLake` | `iLake` | For each lake tile in the city area (the 21 tiles of the default radius). Lakes and the coast of the sea have the same terrain (`TERRAIN_COAST`), so `StartBiasTerrains` cannot tell them apart. |
| `StartBiasTerrains`: `<StartBiasTerrain>` (`<TerrainType>`, `<iStartBias>`) | `Terrains`: `<StartBiasTerrain>` | For each such tile in the city area (the 21 tiles of the default radius). |
| `StartBiasFeatures`: `<StartBiasFeature>` (`<FeatureType>`, `<iStartBias>`) | `Features`: `<StartBiasFeature>` | The same, for features. |
| `StartBiasBonuses`: `<StartBiasBonus>` (`<BonusType>`, `<iStartBias>`) | `BonusBiases`: `<StartBiasBonus>` | The same, for resources. (The trait uses `BonusBiases` because `Bonuses` is already the name of an element of `NoObsolescence`.) |

- A hill counts as `TERRAIN_HILL` and also as its base terrain; a peak counts as `TERRAIN_PEAK`.
- The values of the civilization and of the traits of the player (leader, civilization and the traits at the start) are added up. A negative value avoids the place. A large value almost always decides.
- The node `StartBias` of a trait also has `SeaStart` (see `trait-territory.md`).
- **After the start position is decided,** the base game adjusts the start area: `normalizeRemoveBadFeatures` removes all the features that give neither food nor production (jungle and so on) in the city area and about half of them in the 2 tiles outside, `normalizeRemoveBadTerrain` changes terrain with little food (desert and so on), and `normalizeRemovePeaks` changes the peaks within 3 tiles to hills. So in the base game the bias for jungle, desert or peaks hardly worked. With this mod, the features, terrains and peaks that the bias of the player wants (a positive value) are not removed or changed.
- **Maps:** many map scripts that decide the start position in Python (Pangaea, Terra, Earth2, Tectonics, Archipelago, Highlands and so on) call the common `CvMapGeneratorUtil.findStartingPlot`, which applies the same bias (`CyPlayer.hasStartBias()`, `getStartBiasValue(pPlot, iFoundValue)`; `CvMapGeneratorUtil.py` is a copy of the one of Warlords (J)). The bias does not work for map scripts that decide in their own way (Inland Sea, some that override `assignStartingPlots`), or that replace the adjustments above in Python. The start position of the DLL (Continents, Fractal and so on) first chooses a continent with `findStartingArea` and applies the bias only inside it (if the chosen continent has no tile that the player likes, it does not work). The swap of start positions that brings teammates near each other may undo it.
- The text of a trait shows a line "Start bias: Coast 500%, Grassland 10% per tile", and the text of a civilization shows it under the heading "Start Bias" (not on the start screen).

```xml
<iStartBiasCoastal>500</iStartBiasCoastal>
<StartBiasTerrains>
	<StartBiasTerrain>
		<TerrainType>TERRAIN_GRASS</TerrainType>
		<iStartBias>10</iStartBias>
	</StartBiasTerrain>
</StartBiasTerrains>
```

```xml
<StartBiasLatitudes>
	<StartBiasLatitude>	<!-- 10 to 45 degrees south -->
		<iMinLatitude>-45</iMinLatitude>
		<iMaxLatitude>-10</iMaxLatitude>
		<iStartBias>200</iStartBias>
	</StartBiasLatitude>
</StartBiasLatitudes>
```

And in a trait:

```xml
<StartBias>
	<iCoastal>500</iCoastal>
	<Terrains>
		<StartBiasTerrain>
			<TerrainType>TERRAIN_GRASS</TerrainType>
			<iStartBias>10</iStartBias>
		</StartBiasTerrain>
	</Terrains>
</StartBias>
```

## Leaders

### LeaderHeadInfo/DislikedCivics, DislikedReligions, BonusPreferences

What a leader likes and dislikes when the AI plays it (v3): civics and religions it dislikes, and resources it likes or dislikes. Write them after `FavoriteReligion`, in this order. They do nothing for a leader that a human plays.

The items of the three lists are `<DislikedCivic>`, `<DislikedReligion>` and `<BonusPreference>`. They have the same form.

| Tag | Type | Default | Meaning |
|---|---|---|---|
| `CivicType`, `ReligionType`, `BonusType` | name | (required) | The civic, the religion or the resource. |
| `iAttitude` | int | 0 | Added to the attitude of this leader toward a player that uses the civic, has the state religion or has the resource. Negative for a dislike. |
| `iValuePercent` | int (%) | 100 | How much it is worth to this leader: 50 is half, 200 is double, 0 is worth nothing (a negative number counts as 0). |

When the attitude is added:

- Civic: while the other player uses it and this leader does not. A unique civic (`ReplacedCivic`) counts as the civic it replaces.
- Religion: while it is the state religion of the other player and not of this leader.
- Resource: while a city of the other player has it (a traded resource too). It does not matter whether this leader has it.
- The breakdown of the attitude shows a line for each item, for example "-2: They use a civic we dislike (Slavery)".
- An attitude of 3 or more is Pleased, 10 or more Friendly, -3 or less Annoyed, -10 or less Furious. For one item, -1 to -4 is a good size.

What the value changes:

- Civic: the value when the AI chooses its civics.
- Religion: the value when the AI chooses its state religion. The AI also avoids founding it, unless no other religion is left.
- Resource: the price in a trade, the choice of city sites, the order in which the workers connect resources and so on. The AI does not avoid a disliked resource, it only thinks less of it.

The page of the leader in the Civilopedia lists them under the traits. With the game option "Random Personalities", the leader has the likes and dislikes of the leader whose personality it got.

Python: `CvLeaderHeadInfo.getNumPreferences(iList)`, `getPreferenceType(iList, i)`, `getPreferenceAttitude(iList, i)`, `getPreferenceValuePercent(iList, iType)`. `iList` is 0 for the disliked civics, 1 for the disliked religions and 2 for the resources.

```xml
<FavoriteCivic>CIVIC_THEOCRACY</FavoriteCivic>
<FavoriteReligion>RELIGION_ISLAM</FavoriteReligion>
<DislikedCivics>
	<DislikedCivic>
		<CivicType>CIVIC_FREE_RELIGION</CivicType>
		<iAttitude>-2</iAttitude>
		<iValuePercent>50</iValuePercent>
	</DislikedCivic>
</DislikedCivics>
<BonusPreferences>
	<BonusPreference>
		<BonusType>BONUS_PIG</BonusType>
		<iAttitude>-1</iAttitude>
		<iValuePercent>50</iValuePercent>
	</BonusPreference>
</BonusPreferences>
```

### LeaderHeadInfo/Agendas, LiberateAttitudeThreshold (v4)

What a leader the AI plays likes or dislikes in what the others do. Written after `BonusPreferences`, before `Traits`, in this order. `Agendas` is a list of `Agenda`, with at most one of each type.

| Element of `Agenda` | Type | Default | Meaning |
|---|---|---|---|
| `AgendaType` | name | needed | What is counted: see the table below. |
| `iAttitudeChange` | int | needed | Added to the attitude toward a civilization for each one. Negative to dislike it. |
| `iMaxAttitudeChange` | int | -1 | The most in all, a positive number (with `4` it goes no higher than +4 and no lower than -4). No limit when left out or -1. |
| `AttitudeText` | text key | none | A line of the attitude of its own for this leader. `%D1` is the value, `%s2` the names of the cities. |
| `PediaText` | text key | none | A line of its own in the Civilopedia. `%D1` is the value for each one, `%D2` the limit (0 without one). |

| `AgendaType` | What is counted |
|---|---|
| `AGENDA_LIBERATED_CITIES` | The cities the other civilization conquered and gave back. |
| `AGENDA_OCCUPIED_CITIES` | The cities it holds that it took by conquest from an enemy it is at war with. Not any more once there is peace. |

With `LiberateAttitudeThreshold` (the name of an attitude), the AI gives back a city it conquers to a player it likes this much or more.

- The attitude shows the cities behind it, such as "+3: You gave cities back to their people (Delhi, Timbuktu)" and "-3: You are occupying the cities of others (Gao) until peace".
- The page of the leader in the Civilopedia says it among the likes and dislikes, such as "Likes the liberation of cities (+2 for each city, up to +3)".
- The AI gives a city back only to whom a human could give it (the same team, a vassal, or a player with open borders). With open borders it needs `LiberateAttitudeThreshold`. An AI with a trait that reacts to a liberation (`OnCityLiberated` and the like) does it from cautious on, even without `LiberateAttitudeThreshold`.

```xml
<Agendas>
	<Agenda>
		<AgendaType>AGENDA_LIBERATED_CITIES</AgendaType>
		<iAttitudeChange>1</iAttitudeChange>
		<iMaxAttitudeChange>3</iMaxAttitudeChange>
	</Agenda>
	<Agenda>
		<AgendaType>AGENDA_OCCUPIED_CITIES</AgendaType>
		<iAttitudeChange>-1</iAttitudeChange>
		<iMaxAttitudeChange>4</iMaxAttitudeChange>
	</Agenda>
</Agendas>
<LiberateAttitudeThreshold>ATTITUDE_CAUTIOUS</LiberateAttitudeThreshold>
```

### LeaderHeadInfo/StartLeader (v3)

- Value: the name of a leader (`LEADER_...`). Write it after `FavoriteReligion` and before `DislikedCivics`.
- This tag is for a leader who takes over during the game with [LeaderType of the Actions](actions.md#effects-on-the-player). Write the first leader here.
- A later leader who is not in the `Leaders` of a civilization cannot be chosen at the start of a game. The game option that lets any leader lead any civilization offers all the leaders, though. If someone chooses a later leader there, the game begins with its `StartLeader`.
- The pedia lists the leader with the civilization of its `StartLeader`, on the page of the civilization too.
- Python: `CvLeaderHeadInfo.getStartLeader()` (an empty string if there is none).

```xml
<Type>LEADER_MY_SECOND_KING</Type>
...
<FavoriteReligion>NONE</FavoriteReligion>
<StartLeader>LEADER_MY_FIRST_KING</StartLeader>
```
