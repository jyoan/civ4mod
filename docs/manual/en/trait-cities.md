# Trait tags: cities and culture

Tags this mod adds to `TraitInfo` in `CIV4TraitInfos.xml` (the schema is `CIV4CivilizationsSchema.xml`) about founding cities, the area of a city, borders, conquered cities and buildings in cities. Every tag is optional and a tag you leave out is 0, false, or an empty list. Write the tags in the order of the schema (the headings "Cities and culture" and "Buildings and wonders" show where they go). The common rules of the trait chapters (the values of all the traits are added up) are the same as in `trait-economy.md`.

Some tags have a building version with the same name; it is noted where it applies. The building tags are in `building-civ.md`.

## City area (radius)

### TraitInfo/iCityRadiusChange, CityRadiusCultureLevel

- Value: `iCityRadiusChange` is an int, `CityRadiusCultureLevel` is a `CULTURELEVEL_...` (optional).
- The radius of the city area grows by this value. In the base game every city has radius 2 (21 tiles). In this mod each city has its own radius: the default is 2 and the largest is 4 (57 tiles; the third and fourth rings are added). The radius of a city is the radius of its owner (2 plus the sum of `iCityRadiusChange` of the traits, between 1 and 4), or the `iPlotRadius` of a building that the city has if that is larger.
- With `CityRadiusCultureLevel`, the change works only for cities whose culture level is at least that level. (The culture level is used, not the culture points, because the thresholds differ with the game speed.) A city in revolt has culture level 0, so such a change does not work until the revolt ends. The base radius (2) does not depend on the culture level.
- New cities and conquered cities get the radius of the new owner. Existing cities change in their next turn (also in existing saved games). When the radius becomes smaller, the citizens on the tiles that fall out are removed from them.
- A tile of the third or fourth ring can be worked only inside your own borders, as in the base game. The borders grow to 3 tiles at culture level 3 (culture 100 on normal speed) and to 4 tiles at culture level 4 (culture 500).
- The culture bar of the city screen shows "City radius: 2 (3 at culture level Fledgling)" in its help text. When the city screen opens, the camera zooms out further for a city that can work a tile of the third or fourth ring.
- The text shows, for example, "+1 city radius (up to 4)".
- Python: `CyCity.getPlotRadius()`, `getNumCityPlots()`.

```xml
<iCityRadiusChange>1</iCityRadiusChange>
<CityRadiusCultureLevel>CULTURELEVEL_DEVELOPING</CityRadiusCultureLevel>
```

### TraitInfo/iCultureRangeChange

- Value: int (a negative value is fine).
- The reach of the culture (the borders) of all cities, +N. In the base game the culture level number is the reach, and this is added to it. A city that has culture never loses its neighboring tiles (culture level 1 or more means a reach of at least 1).
- When the value is positive, a city that has no culture yet (just founded) is counted as culture level 1, and when the city is founded the tiles inside the reach (beyond the neighboring tiles) get the same starting culture as the neighboring tiles (`FREE_CITY_ADJACENT_CULTURE`), so the borders grow at once when the city is founded (without this, they grew in the next turn).
- The thresholds of the culture levels and the radius of the city area (`iCityRadiusChange`) are not changed. The culture that is added to the tiles (`CITY_FREE_CULTURE_GROWTH_FACTOR`) grows too, because the reach is larger.
- The range in which the culture of other players spreads to the tile does not change (only the owner's).
- A tile that is newly in the reach becomes territory in the next turn, after the culture is added.
- Python: `CyCity.getCultureRange()`, `CyPlayer.getCultureRangeChange()`.

### TraitInfo/CultureVictory (v4)

- Node. Changes the number of cities and the culture that the player needs for a Cultural Victory. It takes the place of the rule of the game (in the base game 3 cities with Legendary culture).

| Tag | Meaning |
|---|---|
| `iNumCities` | The number of cities. Without the tag it stays as it is. |
| `iCulturePercent` | The culture that each city needs, in % of the threshold of the culture level of the victory (Legendary). Without the tag 100. |

- The amount of culture changes with the game speed. At normal speed Legendary is 50,000, so 200 is 100,000.
- In a team game the team wins when its cities together meet the rule of any of its members. With several such traits the rule with the least culture in all counts.
- The AI goes for the victory by its own rule, too. The victory screen shows the rule of each player.
- Python: `CyPlayer.getCultureVictoryCities(eVictory)`, `getCultureVictoryThreshold(eVictory)`, `hasCultureVictoryCities(eVictory)`.

### TraitInfo/iVictoryLandPercentChange (v4)

- Value: int (a negative value is fine). Added to the percentage of the land that a Domination Victory needs (with -10, 51% becomes 41%). The condition about the population does not change.
- Python: `CyPlayer.getVictoryLandPercent(eVictory)`.

### TraitInfo/ExtraCultureLevels (v4)

- Adds steps above the last culture level (Legendary). Each `ExtraCultureLevel` is one step; `iCulturePercent` is its culture in % of the threshold of Legendary (more than 100).
- Each step makes the borders of the city reach one plot further. The steps are called "Legendary Lv2", "Legendary Lv3" and so on. Everything else that depends on the culture level, such as the defense of the city, stays at Legendary.
- Python: `CyCity.getExtraCultureLevel()`, `CyCity.getCultureLevelName()`.

A trait that wins with 100,000 culture in one city, whose borders grow twice on the way:

```xml
<CultureVictory>
	<iNumCities>1</iNumCities>
	<iCulturePercent>200</iCulturePercent>
</CultureVictory>
<ExtraCultureLevels>
	<ExtraCultureLevel>
		<iCulturePercent>140</iCulturePercent>
	</ExtraCultureLevel>
	<ExtraCultureLevel>
		<iCulturePercent>170</iCulturePercent>
	</ExtraCultureLevel>
</ExtraCultureLevels>
```

## Founding cities

### TraitInfo/iMaxCities, iMaxCitiesPercent

- Value: ints. No limit when both are left out, -1 or 0.
- The most cities that the player can found. The limit is `iMaxCities` plus `iMaxCitiesPercent`% of `iTargetNumCities` of the map size (`CIV4WorldInfo.xml`: Duel and Tiny 4, Small and Standard 5, Large and Huge 6), rounded down, at least 1.
- With several traits the smallest limit is used.
- When the number of cities (conquered cities too) reaches the limit, the same things stop as in the One-City Challenge of the base game: founding a city (also not a candidate for the AI), training a settler (a unit with `bFound`; it disappears from the production list), a settler from a tribal village, and the settlers at the start of the game (the cities and settlers together are up to the limit).
- You can get cities over the limit by conquest, a trade or a culture flip. While you are over it, you cannot found cities. Settlers that were made before the limit was reached stay (but cannot found).
- The text shows "You can found up to 3 cities", and with `iMaxCitiesPercent` "(changes with the map size)"; the number is computed for the map size of the game.
- Python: `CyPlayer.getMaxCities()` (-1 is no limit), `isMaxCitiesReached()`.

```xml
<iMaxCities>2</iMaxCities>
<iMaxCitiesPercent>50</iMaxCitiesPercent>
```

### TraitInfo/bOneCityChallenge

- Value: boolean.
- A player with this trait is in the same position as with the game option "One City Challenge". **It applies to the AI as well**, and not to other players.
- They cannot found a second city, cannot receive one in a trade, and a city they capture is razed automatically. The other rules of the option (such as the limit of national wonders) apply too (the limit of national wonders can be changed with the trait tag `iMaxNationalWondersPerCityForOCC`).
- It takes effect at once when the trait is gained or lost during the game (cities they already have stay).
- Python: `CyPlayer.isOneCityChallenge()`.

### TraitInfo/iMinCityRangeChange, bFoundInForeignTerritory

- `iMinCityRangeChange` (int): added to the least distance between cities, `MIN_CITY_RANGE` (`GlobalDefines.xml`; 2 in the base game, which needs 2 tiles between cities). The sum of the traits; never below 0. -1 means 1 tile between cities, -2 means adjacent cities are allowed. A positive value makes it stricter. A city within the range still blocks founding (only cities on the same continent are counted), as in the base game. The text of the found button ("a city within N tiles") uses the value.
- `bFoundInForeignTerritory` (boolean): you can found a city also in the culture of another nation (also in peace, if your unit can enter that territory; in peace open borders are needed). The city tile becomes your territory, and the tiles around it go to the side with more culture, as in the base game. A culture flip can still happen.
- The AI does not aim to use these.
- The text shows the distance computed from the value of the trait only, and a line for `bFoundInForeignTerritory`.
- Python: `CyPlayer.getMinCityRange()`, `isFoundInForeignTerritory()`, `CvTraitInfo.getMinCityRangeChange()`, `isFoundInForeignTerritory()`.

### TraitInfo/iNewCityPopulation, bNewCityStateReligion

- The same tags exist in `BuildingInfo` (`CIV4BuildingInfos.xml`).
- `iNewCityPopulation` (int): population of a city that you found (with a settler and so on; not a conquered city) +N. At least 1 in total. In Advanced Start this population cannot be sold.
- `bNewCityStateReligion` (boolean): the state religion spreads to a city that you found (if you have a state religion; a message is shown).
- It is active when the player has the trait, or has the building (not obsolete) in any city. A building counts once whatever the number of cities that have it. Values are added up (the state religion works if any one has it).
- Computed each time, so it works for existing saved games.
- The text shows "Population of new cities +1" and the like. The same text is used for traits and buildings.

### TraitInfo/NewCityCultureLevel

- The same tag exists in `BuildingInfo`.
- Value: a `CULTURELEVEL_...`.
- The culture of a city that you found (not a conquered one) is raised to the threshold of that culture level (for the game speed). If it has more, nothing changes. The borders grow to the range of that culture level, and the growth of the city area that has a culture level condition (`CityRadiusCultureLevel` and so on) works from the start.
- It is active with the trait and with the building (not obsolete, in any city); the highest culture level is used.
- The text shows "New cities start at culture level Fledgling".

### TraitInfo/CityFoundedUnits

- Value: a list of `<CityFoundedUnit>`, each with `<UnitClassType>`, `<iNumUnits>` (optional, default 1) and `<CityCondition>` (v2, optional).
- A unit that you get each time you found a city. The unit is a unit of your civilization (a unique unit of the civilization or the trait replaces it). It appears in the new city after `PyOnCityFounded`.
- `CityCondition`: only when the new city meets every condition that is set. The conditions are those of [CityEffects](#traitinfocityeffects). They are checked after the new city has its population and its state religion. A city that you found never meets `bFormerCapital` or `bConquered`.
- A ship is given only to a city on the sea, even without a condition, because it cannot move in an inland city.
- The first city is counted too. A city that you conquered or got by a trade does not give it.
- The text shows a line for each unit (the unit name is that of the default unit). A condition is at the end of the line (" in Coastal Cities"; a ship always has this one).
- **`bCoastalOnly` of v1.0 was removed in v3**: write `bCoastal` of `CityCondition` instead. An XML file that still has it fails the schema check when the game loads it.
- Python: `CvTraitInfo.getNumCityFoundedUnits()`, `getCityFoundedUnitClass(i)`, `getCityFoundedUnitNum(i)`. Removed in v2: `isCityFoundedUnitCoastalOnly(i)`.

```xml
<CityFoundedUnits>
	<CityFoundedUnit>
		<UnitClassType>UNITCLASS_WORKER</UnitClassType>
		<iNumUnits>1</iNumUnits>
	</CityFoundedUnit>
	<CityFoundedUnit>
		<UnitClassType>UNITCLASS_ARCHER</UnitClassType>
		<CityCondition>
			<bCoastal>1</bCoastal>
		</CityCondition>
	</CityFoundedUnit>
</CityFoundedUnits>
```

### Text, Help and Button of TraitInfo/BuildingEffects/Airlift (v3)

- `Help` (a text key) replaces the help line under the name.
- Type: a text key and an art path. The name and the button the airlift action shows in a city that lifts by the trait (`iAirlift`). A city with an airport shows the normal airlift.

### TraitInfo/iDistantCityPlotHelp (v3)

- Type: int (plots from the capital). With a unit that can found a city selected, the help of a plot tells whether a city there would be distant (another landmass than the capital, or on the coast and at least this far from it, as `CvHookUtils.isDistantCity`). Display only. Write the same number as given to `grantNextBonus`. 0 (omitted): nothing is shown.

```xml
<iDistantCityPlotHelp>10</iDistantCityPlotHelp>
```

### TraitInfo/CityFoundedTerrains

Founding a city changes the terrain of its tile and of the tiles around it (v3).

- Value: `<iRange>` (how many tiles from the city, 1 if omitted) and a list of `<CityFoundedTerrain>` (`<TerrainType>` becomes `<NewTerrainType>`).
- Hills, features such as forests, resources and improvements stay. Peaks and tiles in the territory of another player do not change. Land cannot become water, or water land.
- The first city is counted too. A city that you conquered or got by a trade does not do it. The terrain does not change back later.
- The AI chooses the places for its cities with the yields after the change.
- Python: `CvTraitInfo.getCityFoundedTerrainRange()`, `getNumCityFoundedTerrains()`, `getCityFoundedTerrainFrom(i)`, `getCityFoundedTerrainTo(i)`.

```xml
<CityFoundedTerrains>
	<iRange>1</iRange>
	<CityFoundedTerrain>
		<TerrainType>TERRAIN_TUNDRA</TerrainType>
		<NewTerrainType>TERRAIN_GRASS</NewTerrainType>
	</CityFoundedTerrain>
</CityFoundedTerrains>
```

### TraitInfo/RelocateWaterRanges

A moving city (`ProjectInfo/RelocateDirection`) can cross water, depending on the techs (v2).

- Value: a list of `<RelocateWaterRange>` (`<TechType>` and `<iWaterPlots>`). The largest value among the known techs is used.
- When the adjacent tile in the direction is water, the city moves to the first land in that straight line past at most `iWaterPlots` water tiles. When it is land, the city moves one tile.
- Across water the destination must be a tile you have seen. The founding rules are the same as for a one-tile move.
- A city on another landmass than the capital pays the colony maintenance of the base game.
- Python: `CvTraitInfo.getRelocateWaterPlots(iTech)`.

```xml
<RelocateWaterRanges>
	<RelocateWaterRange>
		<TechType>TECH_SAILING</TechType>
		<iWaterPlots>1</iWaterPlots>
	</RelocateWaterRange>
</RelocateWaterRanges>
```

## Conquered cities and culture flip

### TraitInfo/iOccupationTimeModifier

- The same tag exists in `BuildingInfo`.
- Value: int (%). The length of the revolt (occupation) of a conquered city (the value of the conqueror). It is multiplied with the revolt length of the base game, (3 + 50% of the population) x (100 - the share of your team's culture)%. -100 or less means no revolt.
- If the conquered city was already in revolt (in a back-and-forth fight), the remaining turns are also multiplied by this percent (so that "no revolt" is -100). When the city is taken back (`bRecapture`) the remaining turns are not carried over, as in the base game. With a trade or a culture flip they are carried over unchanged.
- It is active with the trait, or with the building (not obsolete, in any city). Values are added up.
- The text shows, for example, "Revolt of conquered cities -50%".

### BuildingInfo/iOccupationTimeModifierPerCity (v3)

- Value: int (%). Like `iOccupationTimeModifier` it changes the length of the revolt of the cities you conquer, but it is added **for each** of your cities with the building (not obsolete). `iOccupationTimeModifier` counts once, however many cities have the building.
- Put it on a normal building for a civilization whose conquered cities calm down faster the more of them it builds. With -10 there is no revolt from 10 cities on.
- It is added to the `iOccupationTimeModifier` of the traits.
- The text shows, for example, "-10% revolt time in the cities you conquer for each of your cities with this building".
- Python: `CvBuildingInfo.getOccupationTimeModifierPerCity()`, the sum is `CyPlayer.getOccupationTimeModifier()`.

### TraitInfo/CultureFlip

A node about revolts and culture flips caused by culture. In the base game, a city that is not occupied and whose culture is beaten by another team (the cultural owner is another team) is tested each turn with the chance `REVOLT_TEST_PROB` x (100 - the revolt protection of units)%, and when `rand(cultureStrength) > cultureGarrison` it revolts (the defending units lose half of their HP). A city flips to the other side when: the "No city flipping" option is off, the other side is not the original owner (the "Flip after conquest" option ignores this), and that side has caused revolts at least `NUM_WARNING_REVOLTS` (1) times; if not, the count of revolts goes up by one and the city is occupied.

| Tag | Value | Who | Meaning |
|---|---|---|---|
| `bNoFlip` | boolean | The owner of the city | The city does not flip. Revolt, occupation and damage still happen. |
| `bNoRevoltAndNoFlip` | boolean | The owner of the city | The chance of a revolt is 0, so neither a revolt nor a flip happens. |
| `bInstantFlip` | boolean | The side with more culture | Removes only the condition of the number of revolts: the city flips at the first revolt. The option and the condition of the original owner remain. |
| `iRevoltChance` | int (%) | The side with more culture (summed) | Makes `REVOLT_TEST_PROB` (100 + value)% (before the revolt protection of units; never below 0). Also shown in the "chance of a revolt" in the help text of the culture on the city screen. |

- A barbarian city always flips, as in the base game.
- The text shows a line for each; if a trait has both `bNoFlip` and `bNoRevoltAndNoFlip`, only the latter is shown.
- Python: `CvTraitInfo.isNoCultureFlip()`, `isNoRevoltAndNoCultureFlip()`, `isInstantCultureFlip()`, `getCultureRevoltChance()`, and the functions with the same names in `CyPlayer`.

```xml
<CultureFlip>
	<bNoFlip>1</bNoFlip>
	<iRevoltChance>-50</iRevoltChance>
</CultureFlip>
```

## Buildings and wonders in cities

### TraitInfo/CityPlotBuildingProductionModifiers

- Value: a list of `<CityPlotBuildingProductionModifier>`. Optional.
- Production (%) of some buildings, for each terrain or feature tile in the city area.
- Each item has:
  - the tile: `TerrainType`, `FeatureType` (either, or both; with both, a tile that matches both);
  - the target, one of: `BuildingClassType`, `SpecialBuildingType`, `bReligiousBuildings` (all religious buildings: temples, monasteries, cathedrals and so on), `bWorldWonders` (all world wonders);
  - `iProductionModifier`.
- The counted tiles are the tiles of the city area that are in your territory. The city tile is not counted. It does not matter whether the tile is worked.
- A hill counts as `TERRAIN_HILL` and as the terrain under it; a peak counts as `TERRAIN_PEAK`. A feature that stays under an improvement (`FeatureEffects/Maintain`) is counted too.
- Counted each time, so it changes at once when the tiles change. The production breakdown has a line for it.
- Python: `CyCity.countCityPlots(eTerrain, eFeature)`, `getCityPlotBuildingProductionModifier(eBuilding)`.

```xml
<CityPlotBuildingProductionModifiers>
	<CityPlotBuildingProductionModifier>
		<TerrainType>TERRAIN_HILL</TerrainType>
		<bReligiousBuildings>1</bReligiousBuildings>
		<iProductionModifier>5</iProductionModifier>
	</CityPlotBuildingProductionModifier>
</CityPlotBuildingProductionModifiers>
```

### TraitInfo/iWonderGreatPeopleTurns, iWonderProductionCulturePercent

When a world wonder is completed by production in a city of the player:

- `iWonderGreatPeopleTurns` (int): the great person points of the wonder (`iGreatPeopleRateChange`) x N turns are added to the great person points of the city, and to the points of that kind of great person. No modifier is applied; the game speed's `iGreatPeoplePercent` is applied.
- `iWonderProductionCulturePercent` (int, %): N% of the production cost of the wonder (for the game speed) is added to the culture of the city.
- A wonder that you got by conquest, the holy shrine that a great prophet builds, and the headquarters of a corporation that is placed by founding are not completed by production, so they do not count.
- A message is shown in the event log for each.
- Python: the getters of `CvTraitInfo` with the same names.

### TraitInfo/NationalWonderMaxChanges

- Value: a list of `<NationalWonderMaxChange>` with `<BuildingClassType>` and `<iMaxChange>` (the number that is added; a negative value lowers it; the limit never goes below 0).
- Raises the number of national wonders that the player can build. It is added to `iMaxPlayerInstances` of the building class; it does not work for a building without a limit (-1).
- The AI uses the same check to build them. The text of the building ("You can build N more") uses the larger number; before the game starts (no player), it shows the number of the base game.
- If the player loses the trait while owning more than the limit, the buildings stay (no new ones can be built).
- If there are several buildings with `bGovernmentCenter`, the maintenance of far cities depends on the distance to the nearest government center (as in the base game).
- The text shows, for example, "You can build up to 3 Forbidden Palaces".
- Python: `CyPlayer.getMaxPlayerBuildingClassInstances(eBuildingClass)`, `CvTraitInfo.getNationalWonderMaxChange(eBuildingClass)`.

```xml
<NationalWonderMaxChanges>
	<NationalWonderMaxChange>
		<BuildingClassType>BUILDINGCLASS_FORBIDDEN_PALACE</BuildingClassType>
		<iMaxChange>2</iMaxChange>
	</NationalWonderMaxChange>
</NationalWonderMaxChanges>
```

### TraitInfo/WonderReplica (v3)

With this node the player can build one copy of each world wonder that stands in a city of another civilization. In the base game there is only one of each world wonder.

| Tag | Meaning |
|---|---|
| `iCostModifier` | The production cost of the copy (%). 50 is one and a half times. The default is the same cost as the original. |
| `bDefeatedOnly` | 1 for the wonders of defeated civilizations only: a vassal of the player, or a civilization from which the player has taken a city that it still holds. |

- The node also works without the tags in it, as `<WonderReplica/>`.
- The team of the player must have seen the city of the original. All other conditions, such as the technology and the terrain, are those of the base game.
- A wonder that was destroyed with its city cannot be built again. The Apostolic Palace and the United Nations cannot be copied.
- The copy is the same building as the original. The effects of completing it, such as a free technology or a golden age, happen too.
- If another civilization finishes a wonder first, the production does not turn into gold when the player has seen that city. It goes on as a copy.
- **AI:** it builds copies under the same conditions.
- The text of the building shows "Copy of a World Wonder".
- Python: `CvTraitInfo.isWonderReplica()`, `getWonderReplicaCostModifier()`, `isWonderReplicaDefeatedOnly()`, `CyPlayer.canReplicateWonder(eBuildingClass)`, `isWonderReplica(eBuilding)`.

```xml
<WonderReplica>
	<iCostModifier>50</iCostModifier>
	<bDefeatedOnly>1</bDefeatedOnly>
</WonderReplica>
```

## Effects by city condition (v2)

### TraitInfo/CityEffects

- Value: a list of `<CityEffect>`. Each item has a condition `<CityCondition>` and effect tags. Only the cities that meet the condition get the effects of the item.
- `CityCondition` (`iMinPopulation`, `iMaxPopulation` and `iMinReligions` are integers, the others are booleans; a city must meet every one that is set; without `CityCondition`, every city):
  - `bCapital`: the capital.
  - `bCoastal`: a city on the sea (the same check as for building a harbor; a small lake does not count).
  - `bFreshWater`: a city with fresh water (a river, a lake or an oasis; also the aqueduct of a trait and the fresh water effects below).
  - `bRiver`: a city on a river.
  - `bFormerCapital`: a city that was the capital of another civilization. Each city remembers the player who last made it a capital. The record is made when the capital is set, and it goes to the new owner when the city changes hands (conquest, a trade, a culture flip, liberation). A city counts if the record is a player other than the present owner. A captured capital counts, and an old capital of the enemy from before it moved its capital counts too. A capital that you left yourself by moving the capital does not count, and neither does your own capital that was taken and then taken back.
  - `bHills`: a city on hills.
  - `bOverseas`: an overseas city (in another region than the capital; the regions are described in [trait-territory.md](trait-territory.md)). When the capital moves, which cities are overseas changes too.
  - `bConquered`: a conquered city: the present owner took it by conquest, and another player (or the barbarians) founded it. A city from a trade, a gift or a culture flip does not count, and neither does a city that you founded, lost and then took back.
  - `bStateReligion`: a city that has the state religion of its owner. Without a state religion, no city meets it.
  - `iMinPopulation`: a city with a population of N or more (0 is no condition).
  - `iMaxPopulation` (v3): a city with a population of N or less (0 is no condition).
  - `iMinReligions` (v4): a city with N religions or more (0 is no condition).
- Effect tags (a tag with the name of a civic or building tag has the same effect). When a city meets several items with the same effect, the values are added:
  - `iHappiness` (integer): happiness. A negative sum is unhappiness.
  - `iHealth` (integer): health. A negative sum is unhealthiness.
  - `iFreeSpecialist` (integer): free specialists of any type. A negative value takes away other free specialists, such as those from buildings, but never citizens.
  - `iTradeRoutes` (integer): number of trade routes. `MAX_TRADE_ROUTES` still limits the total of the city.
  - `bFreshWater` (boolean, v3): the city tile has fresh water. The city gets the health of fresh water (+2 in the base game), and after Civil Service (the technology that spreads irrigation) the irrigation spreads from the city to the farms on its four sides (not from a city on hills, as in the base game). It is no river, so the condition `bRiver`, Watermills, Levees and the like do not follow it.
  - `bAddsFreshWater` (boolean, v3): the eight tiles next to the city have fresh water too, as next to an oasis. Farms can be built there even before Civil Service. Another city on one of them gets the health of fresh water as well, even a city of another civilization.
  - `bFreshWater` and `bAddsFreshWater` do nothing in an item whose `CityCondition` has `bFreshWater`.
  - `iFreeCitizen` (integer, v3): Free Citizens. They work tiles beyond the population of the city, eat no food and cause no unhappiness or unhealthiness. They never become specialists. A negative sum is none.
  - `FreeCitizenPlots` (v3): the tiles that the citizens of `iFreeCitizen` can work: `bUnimproved` (boolean; the tiles without an improvement, water too) or one of `Improvements` (a list of `<ImprovementType>`). Without the tag, any tile. When a city meets several items, their numbers are added, and the citizens can work the tiles of any of these items. The city puts its Free Citizens on the best tiles by itself. In the city screen, a click on a tile moves them like the other citizens.
  - `YieldChanges` (`<iYield>` list): flat yield of the city. The modifiers (%) of buildings and the like apply to it.
  - `CommerceChanges` (`<iCommerce>` list): flat commerce of the city. The modifiers (%) of buildings and the like apply to it.
  - `PopulationYieldPercents` (`<iYield>` list): yield for each population of the city, in 1/100 (50 is +1 for every 2 population), summed and then rounded down. Angry citizens count too.
  - `PopulationCommercePercents` (`<iCommerce>` list): commerce for each population of the city, in 1/100. The game keeps fractions of commerce, so it is not rounded.
  - `YieldModifiers` (`<iYield>` list): yield modifier (%).
  - `CommerceModifiers` (`<iCommerce>` list): commerce modifier (%).
  - `TerrainYieldPercents`: a list of `<TerrainYieldPercent>` with `<TerrainType>` and `<Yields>`, in 1/100. For each tile of that terrain in the area of the city (only in your territory; the city tile counts too), the city gets the yield, summed and then rounded down. The yield of the tiles themselves does not change. It is updated at the start of the turn, and when the trait or a condition of the city (the capital, the population, a religion and so on) changes.
  - `BuildingProductionModifiers`: a list of `<BuildingProductionModifier>` with `<BuildingClassType>` and `<iProductionModifier>`. Production (%) of the building class.
  - `NearbyCityCommerce`: the same as the tag directly under the trait ([economy](trait-economy.md#traitinfonearbycitycommerce)). Only the cities that meet the condition get it.
- It is computed each time, so it works in existing saved games, and it follows at once when the capital moves, a city is captured, or the population or a religion of a city changes. In an existing saved game, the fresh water starts on the next turn.
- The text has one line for each effect, ending with the condition (" in Capital", " in All Cities", " in Cities That Are All of: Coastal Cities, Cities on a River"). The city breakdowns have lines for it too.
- **Old tags of v1.0 (removed in v3)**: v2 read these tags as items of `CityEffects`; v3 no longer reads them, and an XML file that still has them fails the schema check when the game loads it. Write them as `CityEffects` (with `<TerrainYieldPercent>` for `<CapitalTerrainYieldPercent>` and `<BuildingProductionModifier>` for `<FormerCapitalBuildingProductionModifier>`). `bCoastalOnly` of [CityFoundedUnits](#traitinfocityfoundedunits) was removed too.
  - `CapitalYieldModifiers`, `CapitalCommerceModifiers`, `CapitalTerrainYieldPercents` → `YieldModifiers`, `CommerceModifiers`, `TerrainYieldPercents` in a `bCapital` item
  - `FormerCapitalBuildingProductionModifiers` → `BuildingProductionModifiers` in a `bFormerCapital` item
  - `bDoubleInCapital` of `NearbyCityCommerce` → one more `bCapital` item with the same `NearbyCityCommerce`
- A v1.0 saved game started with a trait that had `CapitalYieldModifiers` or `CapitalCommerceModifiers` counts the capital part twice when the trait is written as `CityEffects`. Start a new game.
- Python: `CvTraitInfo.getNumCityEffects()`, `CyCity.getCityEffectBuildingProductionModifier(eBuilding)`, `isFreshWaterCity(bAround)`, `getFreeCitizens()`, `getWorkingFreeCitizens()`, `isFreeCitizenPlot(pPlot)`, `getFormerCapitalOwner()`, `isFormerForeignCapital()`. Removed in v2: `CvTraitInfo.getCapitalYieldModifier(i)`, `getCapitalCommerceModifier(i)`, `getCapitalTerrainYieldPercent(iTerrain, iYield)`, `getFormerCapitalBuildingProductionModifier(iBuildingClass)`, `getNearbyCityRange()`, `getNearbyCityCommerce(i)`, `isNearbyCityDoubleInCapital()`, `CyCity.getFormerCapitalBuildingProductionModifier(eBuilding)`.

```xml
<CityEffects>
	<CityEffect>
		<CityCondition>
			<bCapital>1</bCapital>
		</CityCondition>
		<iHappiness>2</iHappiness>
		<iTradeRoutes>1</iTradeRoutes>
		<bFreshWater>1</bFreshWater>
		<YieldModifiers>
			<iYield>0</iYield>
			<iYield>25</iYield>
		</YieldModifiers>
		<TerrainYieldPercents>
			<TerrainYieldPercent>
				<TerrainType>TERRAIN_DESERT</TerrainType>
				<Yields>
					<iYield>50</iYield>
					<iYield>0</iYield>
					<iYield>100</iYield>
				</Yields>
			</TerrainYieldPercent>
		</TerrainYieldPercents>
	</CityEffect>
	<CityEffect>
		<CityCondition>
			<bCoastal>1</bCoastal>
			<bRiver>1</bRiver>
		</CityCondition>
		<CommerceModifiers>
			<iCommerce>0</iCommerce>
			<iCommerce>50</iCommerce>
		</CommerceModifiers>
	</CityEffect>
	<CityEffect>
		<iFreeCitizen>1</iFreeCitizen>
		<FreeCitizenPlots>
			<bUnimproved>1</bUnimproved>
			<Improvements>
				<ImprovementType>IMPROVEMENT_FARM</ImprovementType>
			</Improvements>
		</FreeCitizenPlots>
	</CityEffect>
	<CityEffect>
		<CityCondition>
			<bStateReligion>1</bStateReligion>
			<iMinPopulation>6</iMinPopulation>
		</CityCondition>
		<iFreeSpecialist>1</iFreeSpecialist>
		<PopulationCommercePercents>
			<iCommerce>0</iCommerce>
			<iCommerce>50</iCommerce>
		</PopulationCommercePercents>
		<CommerceModifiers>
			<iCommerce>10</iCommerce>
		</CommerceModifiers>
	</CityEffect>
	<CityEffect>
		<CityCondition>
			<bFormerCapital>1</bFormerCapital>
		</CityCondition>
		<BuildingProductionModifiers>
			<BuildingProductionModifier>
				<BuildingClassType>BUILDINGCLASS_GREAT_PALACE</BuildingClassType>
				<iProductionModifier>100</iProductionModifier>
			</BuildingProductionModifier>
		</BuildingProductionModifiers>
	</CityEffect>
</CityEffects>
```

### TraitInfo/TimeZones (v3)

Divides the map from west to east into "time zones" of the same width. The capital yields more for each time zone in which the player has a city.

| Child element | Meaning |
|---|---|
| `iNumZones` | How many time zones there are. 12 when left out |
| `iMinLandPlots` | A zone with fewer land tiles than this (peaks do not count) is a sea zone: it also counts once a ship of the player has been in it, without a city and for the rest of the game. 0 (no sea zones) when left out. With sea zones, `iNumZones` can be 31 at most |
| `YieldModifiers` | % added to the yield of the capital for each of these zones: `<iYield>` for food, production and commerce, in this order |
| `CommerceModifiers` | % added to the commerce of the capital for each of these zones: `<iCommerce>` for gold, research, culture and espionage, in this order |

- Several cities in one time zone count once. The bonus shrinks when a city is lost, and it follows the capital when the capital moves.
- The width of the map is divided, so the number of zones is the same on maps of all sizes. On a map of the standard size (84 tiles wide), one of 12 zones is 7 tiles wide.
- When a player with the trait selects a settler (or a ship with a settler on board), the zones appear as stripes on the revealed tiles: yellow for the zones without a city of the player, green for the zones that count, blue for the sea zones where no ship of the player has been. The help of a tile also shows the number of its zone.
- For something that happens when the player has cities in a certain number of zones, use `OnTimeZones` and `iTimeZones` of the [Actions](actions.md).
- The AI slightly prefers city sites in the zones where it has no city. It does not send ships into the sea zones on purpose.
- Python: `CvTraitInfo.getNumTimeZones()`, `getSeaZoneLand()`, `getTimeZoneYieldModifier(eYield)`, `getTimeZoneCommerceModifier(eCommerce)`, `CyPlayer.getNumTimeZones()`, `getTimeZone(iX)`, `isCityTimeZone(iZone)`, `isSeaTimeZone(iZone)`, `isTimeZoneHeld(iZone)` (the zone counts), `getNumCityTimeZones()`, `getTimeZoneRecord()`

Example: +5% production and commerce in the capital for each time zone, and one golden age for a city in each of the 12 zones.

```xml
<TimeZones>
	<iNumZones>12</iNumZones>
	<YieldModifiers>
		<iYield>0</iYield>
		<iYield>5</iYield>
		<iYield>5</iYield>
	</YieldModifiers>
</TimeZones>
<Actions>
	<Action>
		<When>OnTimeZones</When>
		<If>
			<iTimeZones>12</iTimeZones>
		</If>
		<Do>
			<iGoldenAgePercent>100</iGoldenAgePercent>
		</Do>
	</Action>
</Actions>
```

### TraitInfo/FoodSharing (v3)

The cities of the player in a trade network share their surplus food each turn. The surplus is the food that a city makes less what its citizens and its unhealthiness eat (the "+N" per turn on the city screen).

| Tag | Meaning |
|---|---|
| `iPercent` | The share (%) of the surplus food of the cities that is collected |
| `iFullCityPercent` | The same for the cities where another citizen would be angry. As `iPercent` if left out |
| `iDeliveryBonus` | The food that arrives is this % more: with 50, 10 given arrive as 15. 0 if left out |

- The food goes first to the cities that would starve, the smallest one before the others. The rest goes to the cities that can grow, the smallest one first, each no more than it needs to grow this turn.
- It is taken from the cities with the most surplus. The sum stays the same, and fractions are rounded down. What no city can take stays where it is.
- A city "can grow" unless another citizen would be angry, it is told to avoid growth, or it is building a settler or a worker.
- Cities in revolt or anarchy neither give nor get food.
- The food line of the city screen and the help of the population bar show what a city gets or gives.
- It works by itself for the AI, too. In the base game, the AI and the automated citizens stop making food in a city where another citizen would be angry. With this tag they count food as much as production there, while another city can use it.
- Python: `CvTraitInfo.getFoodSharingPercent()`, `getFoodSharingCappedPercent()`, `getFoodSharingDeliveryBonus()`, `CyCity.getSharedFood()` (below 0 for a city that gives)

```xml
<FoodSharing>
	<iPercent>30</iPercent>
	<iFullCityPercent>100</iFullCityPercent>
</FoodSharing>
```


### TraitInfo/SeaCities (v3)

Rules for the city sites of a nation of the sea.

| Tag | Meaning |
|---|---|
| `bFoundInOcean` | Boolean. Settlers on a ship can found cities in the ocean. The tile becomes an island, and the ocean around it becomes coast |
| `IslandTerrain` | The terrain of the island (e.g. `TERRAIN_PLAINS`). Grassland if left out |
| `bIslandHills` | Boolean. The island is a hill |
| `bNoInlandCities` | Boolean. No city can be founded on land that does not touch the sea |

- With the ship in the ocean, select the settler and not the ship: the button that founds a city appears. The ship and the rest of its cargo stay in the port of the new city.
- The result is an ordinary coastal city: it builds ships, lighthouses and harbors, and its trade routes earn more, as it is on a continent of its own. Most of its tiles are water, so it has little production.
- The tile must be ocean without ice, not beside land, and more than 2 tiles (changed by `iMinCityRangeChange`) from every other city, on any continent. A resource on the tile is lost.
- With `bNoInlandCities` you can still keep inland cities from conquest or trade. It does nothing on a map without a sea.
- The AI also founds cities in the ocean near its own, once it can build a ship that enters the ocean.
- For resources in the sea around a new city, use [`addCityBonuses`](trait-hooks.md) in `PyOnCityFounded`.
- Python: `CvTraitInfo.isFoundInOcean()`, `getIslandTerrain()`, `isIslandHills()`, `isNoInlandCities()`, `CyPlayer.isFoundInOcean()`, `isNoInlandCities()`

```xml
<SeaCities>
	<bFoundInOcean>1</bFoundInOcean>
	<IslandTerrain>TERRAIN_PLAINS</IslandTerrain>
	<bIslandHills>1</bIslandHills>
	<bNoInlandCities>1</bNoInlandCities>
</SeaCities>
<PyOnCityFounded>addCityBonuses(pCity, ['BONUS_FISH', 'BONUS_CRAB', 'BONUS_CLAM'], 2, 'IMPROVEMENT_FISHING_BOATS', 1)</PyOnCityFounded>
```
