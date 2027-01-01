# Actions (effects at an event, without Python)

With `Actions` a trait, a unit, a promotion, a building, a tech, a civic, a religion, a corporation, a project or an improvement does something when an event happens in the game: units when you found a city, a trait for a few turns when war is declared, healing after a won combat, gold for a new improvement. You write only XML. The help text is made automatically. Actions are new in v3.

If this is your first time, start with [first-trait.md](first-trait.md) (make your first trait) and [samples.md](samples.md) (ten samples to copy). This chapter is the list of everything you can write.

| Where | File | Schema | Events |
|---|---|---|---|
| `TraitInfo/Actions` | `CIV4TraitInfos.xml` | `CIV4CivilizationsSchema.xml` | [The events of traits](#the-events-of-traits) (52) |
| `UnitInfo/Actions` | `CIV4UnitInfos.xml` | `CIV4UnitSchema.xml` | [The events of units and promotions](#the-events-of-units-and-promotions) (11) |
| `PromotionInfo/Actions` | `CIV4PromotionInfos.xml` | `CIV4UnitSchema.xml` | The same 11 |
| `BuildingInfo/Actions` | `CIV4BuildingInfos.xml` | `CIV4BuildingsSchema.xml` | [The events of buildings, techs and civics](#the-events-of-buildings-techs-and-civics) (4) |
| `TechInfo/Actions` | `CIV4TechInfos.xml` | `CIV4TechnologiesSchema.xml` | The same section (1) |
| `CivicInfo/Actions` | `CIV4CivicInfos.xml` | `CIV4GameInfoSchema.xml` | The same section (3) |
| `ReligionInfo/Actions` | `CIV4ReligionInfo.xml` | `CIV4GameInfoSchema.xml` | [The events of religions, corporations, projects and improvements](#the-events-of-religions-corporations-projects-and-improvements) (2) |
| `CorporationInfo/Actions` | `CIV4CorporationInfo.xml` | `CIV4GameInfoSchema.xml` | The same section (2) |
| `ProjectInfo/Actions` | `CIV4ProjectInfo.xml` | `CIV4GameInfoSchema.xml` | The same section (1) |
| `ImprovementInfo/Actions` | `CIV4ImprovementInfos.xml` | `CIV4TerrainSchema.xml` | The same section (3) |

When an Action is not enough, use a Python hook (traits: [trait-hooks.md](trait-hooks.md); units and promotions: the table below), or write only the effect in Python (`Python` below). A number that works all through the game (a yield, a combat strength, an upkeep) is a tag of the other chapters, not an Action.

## TraitInfo/Actions, UnitInfo/Actions, PromotionInfo/Actions

```xml
<Actions>
	<Action>
		<When>OnBuildingBuilt</When>
		<If>
			<BuildingClasses>
				<BuildingClassType>BUILDINGCLASS_GRANARY</BuildingClassType>
				<BuildingClassType>BUILDINGCLASS_AQUEDUCT</BuildingClassType>
			</BuildingClasses>
		</If>
		<Do>
			<iPopulation>1</iPopulation>
		</Do>
	</Action>
</Actions>
```

The help shows: "When you build Granary or Aqueduct: +1 population".

- Value: a list of `<Action>`, as many as you like. Each one has `When` (the event, one), `If` (the conditions, optional) and `Do` (the effects).
- **All** the conditions in `If` must hold. A list (`BuildingClasses`) holds when one of its types is the one of the event.
- **All** the effects in `Do` happen. The tags in `If` and `Do` can be in any order.
- For "A or B", write two Actions.
- The Actions of an event run in the order of the XML, before the Python hook of the same event.
- The AI gets the same effects. It does not plan for them. How much the AI wants a building or a promotion for them can be written with `iAIValue` (see "The value for the AI" below).
- An Action does not start again while it is running. For example, an Action of `OnCultureExpansion` that gives culture does not go on forever.

## When: the events

`When` is the name of a Python hook without `Py`: `OnCityFounded` is the event of `PyOnCityFounded`.

### The events of traits

When each one is called is written in [The hooks](trait-hooks.md#the-hooks). All 52 can be used:

| Field | Events |
|---|---|
| Time and the player | `OnGameStart`, `OnTurnStart` (v3), `OnBeginTurn`, `OnEndTurn`, `OnGained`, `OnLost` |
| Cities and buildings | `OnCityFounded`, `OnCityAcquired`, `OnCityLost`, `OnCityRazed`, `OnCityLiberated`, `OnOtherCityFounded`, `OnCityGrowth`, `OnCultureExpansion`, `OnCityHurry`, `OnBuildingBuilt`, `OnProjectBuilt`, `OnOtherWonderBuilt`, `OnImprovementChanged`, `OnTimeZones` (v3) |
| Units and combat | `OnUnitBuilt`, `OnUnitPromoted`, `OnGreatPersonBorn`, `OnCombatWon`, `OnCombatLost`, `OnUnitKilled`, `OnUnitLost`, `OnPillage`, `OnPillaged`, `OnGoodyReceived`, `OnCircumnavigated`, `OnFarthestVoyage` (v3) |
| Religion and corporations | `OnReligionFounded`, `OnLastReligionClaimed`, `OnOtherReligionFounded`, `OnReligionSpread`, `OnStateReligionChanged`, `OnCorporationFounded`, `OnCorporationSpread` |
| Technology, era and civics | `OnTechAcquired`, `OnEraChanged`, `OnCivicChanged`, `OnAnarchyStart`, `OnAnarchyEnd`, `OnGoldenAgeStart`, `OnGoldenAgeEnd` |
| Diplomacy and war | `OnFirstContact`, `OnWarDeclared`, `OnPeaceMade`, `OnVassalGained`, `OnVassalLost`, `OnBecameVassal`, `OnFreedFromMaster`, `OnPlayerEliminated` |

### The events of units and promotions

In `UnitInfo` they are about the units of that type, in `PromotionInfo` about the units with that promotion. The last column is for the Python hook of the same event (`PyOnCreated` and so on, a tag directly in `UnitInfo` or `PromotionInfo`): the names it can use besides `pUnit`, `pPlayer` (the owner) and `ePromotion` (promotions only).

| Event | When it happens | Names |
|---|---|---|
| `OnCreated` | The unit is born (trained, from Python, a great person and so on). For promotions: those it has then. | |
| `OnDeath` | The unit dies (killed, disbanded, used up and so on). It is still on its tile. Not for the units of a player who has been destroyed. | `iKiller` (the player who killed it, -1 if none) |
| `OnCombatWin` | The unit wins a normal combat (not an air strike, bombardment or interception). | `pOpponent`, `bAttacker` (1 if the unit attacked) |
| `OnCombatLoss` | The unit loses a normal combat (just before it disappears). | `pOpponent`, `bAttacker` |
| `OnWithdraw` | The unit attacked and both units survived. | `pOpponent` |
| `OnBeginTurn` | Once in each turn of the owner, after the unit heals. | |
| `OnMove` | The unit moves one tile by land or sea. It happens at **every step**. Not for air units, the cargo of a ship or a teleport. | `pPlot`, `pOldPlot` |
| `OnImprovementBuilt` | The unit finishes an improvement or a route. Not when it only clears a forest. | `pPlot`, `eImprovement`, `eRoute` (the one it did not build is -1) |
| `OnPillage` | The unit pillages an improvement or a route. | `pPlot`, `eImprovement`, `eRoute`, `iPlotOwner` (-1 if none) |
| `OnCityCaptured` | The unit moves into an enemy city and takes it (not when the city is razed at once). | `pCity`, `iOldOwner` |
| `OnPromoted` | The unit gains a promotion after it was created. In `PromotionInfo`: only this promotion. | `ePromotion` |
| `OnSpreadReligion` | A missionary or another unit spreads a religion to the city it is in (not when the attempt fails). The city has the religion by then. After this the unit is used up. It is not the `OnSpread` of the religion, which happens to the owner of the city that got it: this one happens to the side that spread it, also in a city of another civilization. | `pCity`, `eReligion` |
| `OnSpreadCorporation` | An executive or another unit spreads a corporation to the city it is in (not when the attempt fails). The rest is as `OnSpreadReligion`. | `pCity`, `eCorporation` |

- The Actions and the hook of the unit type come first, then those of the promotions. When the unit is about to die, the rest does not run.
- In a combat the promotions that the unit had **during** the combat count, also one that the combat removes.
- An upgrade, a gift and the `ConvertUnit` of a spell cause no `OnCreated`, `OnDeath` or `OnPromoted` (the unit is regarded as continuing). Nothing runs in the World Builder. A promotion that comes and goes with `StackPromotions` causes no `OnPromoted`.
- The owner of the unit can be the barbarians. They get no gold and no effect on a city, only the effects on the unit and the tile and the new units at the unit.
- `OnCombatWin` and `OnCombatLoss` of the units, and `OnCombatWon` and `OnCombatLost` of the traits, can be written with either spelling.

### The events of buildings, techs and civics

Written in `BuildingInfo`, `TechInfo` and `CivicInfo`. An event is about that building, tech or civic itself, so the conditions that name which one it is (`BuildingClasses`, `Techs`, `Civics`) cannot be used ("does not fit this event"). In an Action of `BuildingInfo`, `PrereqBuildingClass` of `If` cannot be used either (the schema of the buildings uses that name for the prerequisites of the building).

The right column is the Python hook of the same event (`PyOnBuilt` etc., tags of the info itself): the names it can use besides `pPlayer` and the info itself (`eBuilding`, `eTech`, `eCivic`).

| Info | Event | When | Names |
|---|---|---|---|
| Building | `OnBuilt` | A city completes it by production. Not when it is built free, by an event or by Python. | `pCity` |
| Building | `OnBeginTurn` | Each turn of the owner, once for each city with the building (not obsolete), before growth and production. | `pCity` |
| Building | `OnCityAcquired` | The player gets a city with the building (conquest, trade, culture). Only the buildings that stay. | `pCity`, `iOldOwner`, `bConquest`, `bTrade` |
| Building | `OnCityLost` | The player loses a city that had the building (also a city that is razed at once). Before it is razed. | `pCity` (the city of the new owner), `iNewOwner`, `bConquest`, `bTrade` |
| Tech | `OnDiscovered` | The team gets the tech (research, trade, hut, Python, ...). Once for each player of the team, after the effects of the tech. | `bFirst` (1 when the team is the first to have it) |
| Civic | `OnAdopt` | The player adopts it. | |
| Civic | `OnRevoke` | The player drops it (before what the same change adopts). | |
| Civic | `OnBeginTurn` | Each turn of the player while it is adopted. | |

- Nothing runs for the techs and civics a game starts with, nor in the World Builder.
- The counts (`iEveryTimes`, `iMaxTimes`, `bOncePerTurn`) of `OnBuilt` and `OnBeginTurn` of a building are for **each city** (a city that changes hands counts again as a new one). `OnCityAcquired`, `OnCityLost`, the techs and the civics count for each player.
- `CityCondition` is checked on the city of the event (the capital for techs and civics). New units appear in the city of the event (the capital for techs and civics).
- The AI gets the effects too. How much it wants the Info for them can be written with `iAIValue` (see "The value for the AI" below).

### The events of religions, corporations, projects and improvements

Written in `ReligionInfo`, `CorporationInfo`, `ProjectInfo` and `ImprovementInfo`. As with the buildings, an event is about that info itself, so the conditions that name which one it is (`Religions`, `Corporations`, `Projects`, `Improvements`) cannot be used. The files of all four are in the mod.

The right column is the Python hook of the same event (`PyOnFounded`, `PyOnSpread`, `PyOnBuilt`, `PyOnPillage` and `PyOnPillaged`, tags of the info itself): the names it can use besides `pPlayer` and the info itself (`eReligion`, `eCorporation`, `eProject`, `eImprovement`).

| Info | Event | When | Names |
|---|---|---|---|
| Religion | `OnFounded` | The player founds the religion. The player is the actor and the city is the holy city. After the free units. | `pCity` |
| Religion | `OnSpread` | The religion spreads to a city (only when it is announced: not a religion that a city keeps when it changes hands). Also for the holy city when it is founded. The owner of the city is the actor. | `pCity` |
| Corporation | `OnFounded` | The player founds the corporation. The city is the headquarters. | `pCity` |
| Corporation | `OnSpread` | The corporation spreads to a city. The owner of the city is the actor. | `pCity` |
| Project | `OnBuilt` | A city completes the project. | `pCity` |
| Improvement | `OnBuilt` | A unit (a worker etc.) finishes the improvement (not a job that only makes a route). The owner of the unit is the actor. | `pUnit`, `pPlot` |
| Improvement | `OnPillage` | A unit pillages the improvement. The pillager is the actor. | `pUnit`, `pPlot`, `iPlotOwner` |
| Improvement | `OnPillaged` | A unit of another player pillages the improvement on your territory. The owner of the plot is the actor. | `pPlot`, `iPillager` |

- In `OnBuilt` and `OnPillage` of an improvement, `UnitCondition` and the effects on the unit (`iExperience`, `iHeal`, ...) work. `OnPillaged` has no unit (it is the unit of another player).
- `OnBuilt` of the improvement runs after `OnImprovementBuilt` of the unit itself; `OnPillage` runs before `OnPillage` of the unit.
- Nothing runs before the game starts or in the World Builder. All the counts are for each player.
- `CityCondition` and the place of new units are those of the city of the event (the capital for an improvement).
- They run at the same place as `OnReligionFounded`, `OnReligionSpread`, `OnCorporationFounded`, `OnCorporationSpread` and `OnProjectBuilt` of the traits, after them.
- The AI gets the effects too. How much it wants the Info for them can be written with `iAIValue` (see "The value for the AI" below).

## If: the conditions

### About the event

These can be used only with an event that has the thing. With another event you get an error message, and the Action does not run.

| Tag | Meaning | Events |
|---|---|---|
| `BuildingClasses` | The building is one of these classes (a unique building counts as its class). | `OnBuildingBuilt`, `OnOtherWonderBuilt` |
| `UnitClasses` | The unit is one of these classes. For the events of a combat it is the unit of the player; for `OnUnitKilled` the killed unit. | `OnUnitBuilt`, `OnUnitPromoted`, `OnUnitKilled`, `OnUnitLost`, `OnCombatWon`, `OnCombatLost`, `OnPillage`, `OnGreatPersonBorn`, every event of units and promotions |
| `Techs` | The technology. | `OnTechAcquired` |
| `Religions` | The religion. | `OnReligionFounded`, `OnLastReligionClaimed`, `OnOtherReligionFounded`, `OnReligionSpread`, `OnStateReligionChanged` (the new one) |
| `Corporations` | The corporation. | `OnCorporationFounded`, `OnCorporationSpread` |
| `Projects` | The project. | `OnProjectBuilt` |
| `Civics` | The civic that is adopted. | `OnCivicChanged` |
| `Improvements` | The improvement. | `OnImprovementChanged` (the new one), `OnPillage`, `OnPillaged`, `OnImprovementBuilt` |
| `Routes` | The route (`ROUTE_ROAD` and so on). | `OnPillage`, `OnPillaged`, `OnImprovementBuilt` |
| `Promotions` | The promotion that is gained. | `OnUnitPromoted`, `OnPromoted` |
| `bConquest` | By conquest. | `OnCityAcquired`, `OnCityLost`, `OnCityLiberated` |
| `bTrade` | By trade. | `OnCityAcquired`, `OnCityLost` |
| `bFirst` | First in the world. | `OnTechAcquired`, `OnCircumnavigated` |
| `bAggressor` | Your side declared the war. | `OnWarDeclared` |
| `bDefensivePact` | The war comes from a defensive pact (the partner joining, and what follows from it), on either side. | `OnWarDeclared` |
| `bAttacker` | Your unit attacked. | `OnCombatWon`, `OnCombatLost`, `OnCombatWin`, `OnCombatLoss` |
| `bCapitulated` | By capitulation (not a peaceful agreement). | `OnVassalGained`, `OnBecameVassal` |
| `bBarbarian` | The other side is the barbarians. | Every event with another player |
| `iVoyagePercent` (v3) | One of your ships is, for the first time, this percentage (1 to 100) of the largest distance on the map away from your capital. Without the tag the Action happens each time the record grows. | `OnFarthestVoyage` |
| `iTimeZones` (v3) | For the first time, the player has cities in this many time zones ([TimeZones](trait-cities.md#traitinfotimezones-v3)). Without the tag the Action happens each time there are more than ever before. | `OnTimeZones` |

The seven yes or no tags have three states: `1` = it must be so, `0` = it must **not** be so, no tag = it does not matter. So `<bBarbarian>0</bBarbarian>` means "not against barbarians".

### About the player

All the conditions of [ConditionalFreeTraits](trait-hooks.md#traitinfoconditionalfreetraits) can be written directly in `If`: `bAtWar`, `bAtPeace`, `bDefensiveWar`, `bOutmatched`, `bInvaded`, `StateReligion`, `bNoStateReligion`, `EraMin`, `EraMax`, `PrereqCivic`, `bFavoriteCivic`, `iMinUnitsKilled`, `iMinCitiesConquered`, `PrereqTech`, `bGoldenAge`, `bNoGoldenAge`, `bAnarchy`, `bNoAnarchy`, `iMinCities`, `iMaxCities`, `PrereqBonus`, `PrereqBuildingClass`, `bVassal`, `bHasVassal`, `iMinScoreRank`, `PrereqAndTraits` (v4), `PyCondition` and `PyConditionText`. `PyCondition` has the same names as the hook of the event (`pPlayer`, `pCity`, `pUnit` and so on). It is checked last, when all the other conditions hold.

### About the city

`CityCondition`: the city of the event, or the capital when the event has no city, must meet every condition that is set. The conditions are those of [CityEffects](trait-cities.md#traitinfocityeffects) (`bCapital`, `bCoastal`, `bConquered`, `iMinPopulation` and so on).

### About the units

`UnitCondition` is about your unit in the event, `OpponentCondition` about the unit of the other side. The unit must meet every tag that is written in it. A list is met by one of its types.

| Tag | Meaning |
|---|---|
| `UnitClasses` | One of these classes (a list of `UnitClassType`). |
| `UnitCombats` | One of these combat types (`UnitCombatType`: `UNITCOMBAT_MELEE` and so on). |
| `Domains` | One of these domains (`DomainType`: `DOMAIN_LAND`, `DOMAIN_SEA`, `DOMAIN_AIR`). |
| `Promotions` | The unit has one of these promotions (`PromotionType`). |
| `iMinLevel` | Its level is at least this. |
| `bWounded` | `1` = wounded, `0` = unhurt. |

| Condition | Events of traits | Events of units and promotions |
|---|---|---|
| `UnitCondition` | `OnUnitBuilt`, `OnUnitPromoted`, `OnGreatPersonBorn`, `OnUnitLost`, `OnCombatWon`, `OnCombatLost`, `OnPillage` | All |
| `OpponentCondition` | `OnCombatWon`, `OnCombatLost`, `OnUnitKilled` | `OnCombatWin`, `OnCombatLoss`, `OnWithdraw` |

`Promotions` directly in `If` is the promotion that is gained; in `UnitCondition` it is a promotion that the unit has. `Improvements` is the same: directly in `If` it is the improvement that is built or pillaged, in `PlotCondition` the one on the tile.

### About the tile

`PlotCondition` is about the tile of the event. It can be used with the events that have a unit (the table above) and with `OnImprovementChanged`, `OnPillaged` and `OnGoodyReceived`. For `OnMove` it is the tile that the unit moves to.

| Tag | Meaning |
|---|---|
| `Terrains` | The terrain (`TerrainType`: `TERRAIN_DESERT` and so on). For hills use `bHills`. |
| `Features` | The feature (`FeatureType`: `FEATURE_FOREST` and so on). |
| `Improvements` | The improvement that is there (`ImprovementType`). |
| `Routes` | The route that is there (`RouteType`). |
| `Bonuses` (v4) | The resource (`BonusType`). A resource that you cannot see yet does not count. |
| `iMinPlots` (v4) | At least N tiles in your territory meet the condition, the tile of the event among them. Unlike with `iEveryTimes`, building again on the same tile does not count twice. |
| `bHills` | Hills. |
| `bRiver` | Next to a river. |
| `bCoastal` | Land on the coast. |
| `bInCity` | In a city. |
| `bOwnTerritory` | Your territory (also that of your team). |
| `bRivalTerritory` | The territory of another civilization (not a tile without an owner). |

The six yes or no tags have the three states above (`1`, `0`, no tag).

### How often

| Tag | Meaning |
|---|---|
| `iChance` | It happens with this percentage. |
| `iEveryTurns` | Only on turns whose number can be divided by N (mostly for `OnBeginTurn` and `OnEndTurn`). |
| `iEveryTimes` | One time in N: only the Nth, 2Nth, 3Nth... time that the other conditions hold. |
| `iMaxTimes` | At most N times in a game. |
| `bOncePerTurn` | At most once per turn. Without it, an Action of `OnMove` happens at every step. |

The counts are saved. An Action of a trait counts for each player, and the count stays when the player loses the trait and gets it again. An Action of a unit or a promotion counts for **each single unit**, and the count stays when the unit is upgraded. For buildings, techs and civics see [that section](#the-events-of-buildings-techs-and-civics).

## Do: the effects

### Who gets them

| `Target` | Who |
|---|---|
| (no tag) | The player, in the city of the event. In the capital when the event has no city, or its city belongs to someone else. |
| `CAPITAL` | The player, in the capital. |
| `ALL_CITIES` | The player, in every city. With `<CityCondition>` in `Do`, only in the cities that meet it. |
| `OPPONENT` | The other player of the event (the one who lost the city, the enemy of the war and so on), in the city of the event if it is theirs, else in their capital. For a team it is the leader of the team. The effects on a unit are for the unit of the other side. Barbarians and an eliminated player get only the effects on the unit and the tile. |

### Effects on the player

| Tag | Effect |
|---|---|
| `iGold` | Gold. |
| `iResearch` | Research for the current technology. |
| `iGoldenAgePercent` | A golden age of this percentage of the normal length (100 = a normal one). It adds to a golden age that is going on. |
| `iGreatGeneralPoints` | Points for a great general. |
| `iCombatLevel` (v4) | Combat levels of the civilization. They change the combat strength of all its units while it has a trait with [CombatLevel](trait-military.md). A negative number lowers the level, not below 0 in all. |
| `FreeTraits` | The player gains these traits (a list of `TraitType`): for good, or for some turns with `iTraitTurns`. |
| `iTraitTurns` | The number of turns of `FreeTraits`. For a trait that already has turns left, the longer of the two. |
| `LeaderType` (v3) | This leader (`LEADER_...`) takes over. See below. |

About `LeaderType`:

- The traits that only the old leader has go, and those that only the new one has come. The traits of both leaders, those of the civilization and those gained during the game stay.
- The name, the face, the AI personality and the favorite civic become those of the new leader. A name that the player typed in stays, and so do the colors of the civilization and the names of its cities.
- Everyone who knows the civilization gets a message. Write `<Message>NONE</Message>` if you do not want the standard message of the Action as well.
- The new leader does not need to be in the `Leaders` of the civilization. Without that, nobody can choose it at the start of the game. Give it a [StartLeader](building-civ.md#leaderheadinfostartleader-v3) too.

Example: a project that brings a new leader (inside `ProjectInfo`).

```xml
<Actions>
	<Action>
		<When>OnBuilt</When>
		<Do>
			<LeaderType>LEADER_MY_SECOND_KING</LeaderType>
			<Message>NONE</Message>
		</Do>
	</Action>
</Actions>
```

### Effects on the city

| Tag | Effect |
|---|---|
| `iPopulation` | Population. At least 1 stays. |
| `iProduction` | Production for the item that is being built. |
| `iFood` | Stored food. |
| `iCulture` | Culture. |
| `iGreatPeoplePoints` | Great people points. With `GreatPersonClassType` (`UNITCLASS_PROPHET` and so on) they raise the chance of that great person. |
| `iHappyTurns` | Extra happiness for this many turns (the amount is `TEMP_HAPPY` of `GlobalDefines.xml`, as for the events of the base game). |
| `iAngerTurns` | Unhappiness as after a hurry, for this many turns. |
| `BuildingClasses` | These buildings, free. The unique building of the civilization is used. A building that cannot stand there (a lighthouse in a city without a coast) is left out. |

### New units

| Tag | Effect |
|---|---|
| `UnitClasses` | One unit of each of these classes. The unique unit of the civilization is used. A ship appears only in a coastal city or on water. |
| `iNumUnits` | The number of each unit of `UnitClasses`. |
| `iMissionaries` | Missionaries of the religion of the event, or else of the state religion. |
| `iExecutives` | Executives of the corporation of the event (only for `OnCorporationFounded` and `OnCorporationSpread`). |

Where they appear (with a `Target` it is the city of the `Target`):

1. In the city of the event, if it has one (`OnUnitBuilt`, `OnCityCaptured` and so on).
2. Without a city, where your unit of the event is (`OnCombatWin`, `OnDeath`, `OnCombatWon` of a trait and so on).
3. Without both, in the capital. A player without a city gets them on the starting plot.

### Effects on the unit of the event

Only for the events with a unit, and not for a unit that dies (`OnDeath`, `OnUnitLost`, your unit that lost, the enemy that you killed). `Target` `OPPONENT` gives the effects to the unit of the other side: in `OnWithdraw`, `OnCombatLoss` and `OnCombatLost` of a trait.

| Tag | Effect |
|---|---|
| `iExperience` | Experience, exactly this number. It gives no great general points. |
| `iHeal` | Heals this percentage of the full health. A negative number is damage, which leaves at least 1. |
| `iMoves` | Movement points for this turn, at most the normal ones. A negative number takes them away. |
| `GainPromotions` | The unit gains these promotions (a list of `PromotionType`). The combat type and the required promotions are not checked. |
| `LosePromotions` | The unit loses these promotions. This comes before `GainPromotions`. |
| `bFinishMoves` | The unit can do nothing more this turn. In `OnMove` it is also used for the path that is shown for a move (see "The path of a move" below). |
| `bKillUnit` | The unit is used up. It disappears after the event is finished. |

### The path of a move

The `bFinishMoves` of `OnMove` is also used for the path that appears when you right-click to move. With an Action "end the moves when the unit enters hills", the path stops on the hills and shows the tiles beyond them as the next turn. It works the same for the Actions of the unit type and of the promotions.

- Only an Action that is known beforehand is used. An Action with `iChance`, `iEveryTimes`, `iMaxTimes`, `bOncePerTurn`, `iEveryTurns` or `PyCondition` is not in the path (in the game it stops the unit sometimes and sometimes not).
- The conditions are checked for the unit as it is when the path is made (wounds, promotions, the state of the owner).
- An Action with `iMoves` (more or fewer movement points, for example +1 in a forest) is not in the path. The unit may get farther than the path says, or stop earlier.
- It does not apply to air units: `OnMove` does not happen for them.

### Effects on the tile

Only for the events with a tile (the same as for `PlotCondition`). First things are removed, then placed. Nothing happens to the tile of a city.

| Tag | Effect |
|---|---|
| `bRemoveImprovement`, `bRemoveRoute`, `bRemoveFeature` | Removes the improvement, the route or the feature (a forest and so on). |
| `FeatureType` | Places the feature, where the terrain allows it and there is no improvement. |
| `RouteType` | Builds the route. A route that is as good or better stays. Not on water and impassable tiles. |
| `ImprovementType` | Places the improvement, where it could be built. It replaces another improvement. |

### The rest

| Tag | Effect |
|---|---|
| `SpeedScale` | The numbers change with the game speed. The value is the name of a percentage of `CIV4GameSpeedInfo.xml` without `i` and `Percent`: `Train`, `Construct`, `Create`, `Research`, `Growth`, `Build`, `Improvement`, `GreatPeople`, `Anarchy`, `GoldenAge`, `Hurry`, `UnitTrade`, `UnitGreatWork`. It does not change `iPopulation`, the numbers of units, `iExperience`, `iHeal`, `iMoves` and `iGoldenAgePercent` (the length of a golden age already depends on the speed). Without it the numbers are used as they are. |
| `Python` | A Python expression, with the same names as the hook of the event. Use it when only the effect needs Python: the conditions stay in `If`. |
| `PythonText` | The text key of what `Python` does, for the help and the message. |
| `Message` | The text key of the message. `%s1` is the name of the trait (or of the unit, or of the promotion), `%s2` the effects and `%s3` the city. `NONE` = no message. Without the tag there is a standard message. It is left out for an Action of `OnTurnStart`, `OnBeginTurn`, `OnEndTurn` or `OnMove` that runs every time (no chance and no count in `If`). |

- Every number can be negative (the units and `iGoldenAgePercent` only positive). A loss takes at most what is there.
- `<Description>` (a text key, v4) as the first element of `<Action>`, before `When`: the name of the Action. It is at the start of its line in the help, and in the message in place of the name of the trait.
- The help of a trait shows a player who has it how far the Actions with `iEveryTimes`, `iMinPlots` or `PrereqAndTraits` are ("now 1 of 3"), and "done" for an Action that has reached its `iMaxTimes` (v4).
- `bActionProgressScreen` 1 in the `TraitInfo` (before `Actions`, v4): the holder has a button "short name of the trait 4/12" at the top right of the main screen, which opens a screen with the goals. The goals are the Actions with a name (`Description`); Actions with the same name are one goal, done by any of them. A goal with `PrereqAndTraits` is the final one and is not counted. An Action without `iMaxTimes` is never done.
- `<bHidden>1</bHidden>` in `<Action>` (next to `Do`): no line in the help.
- The `Actions` of a unit and of the promotions it has are also in the text that appears when you point at the unit in the game. `OnCreated` and the `OnPromoted` of a promotion are left out there, because they are already over (the Civilopedia shows them).

## The value for the AI (iAIValue)

The AI chooses buildings, promotions and so on without counting the effects of `Actions`. `iAIValue` (int), the last element of `<Action>` (after `Do` and `bHidden`), is added to the value of the Info when the AI chooses. A negative number makes it smaller.

```xml
<Action>
	<When>OnBeginTurn</When>
	<If>
		<StateReligion>RELIGION_BUDDHISM</StateReligion>
	</If>
	<Do>
		<iCulture>5</iCulture>
	</Do>
	<iAIValue>40</iAIValue>
</Action>
```

In a building, this makes the building worth 40 more, only for an AI player whose state religion is Buddhism.

- The size of the number is the same as that of `iAIWeight` of the Info (for a civic it is multiplied by the number of cities). [misc.md](misc.md) has the usual sizes ("The weights for the AI"). Without a condition, `iAIWeight` does the same.
- Only the conditions of `If` that are known before the event are checked, at the time when the AI chooses. The value of an Action that does not meet them is not added.
  - The conditions of the player (at war, the state religion, the era, the civics, the technologies, the number of cities and so on).
  - `CityCondition`: the city, for a building, a project or a corporation. The capital, for an event without a city.
  - `UnitCondition`: the unit that gets the promotion. `iMinLevel` and `bWounded` are not checked.
  - `PlotCondition`: the tile of the improvement, or the tile of the city for a building. `Improvements` is not checked.
  - `iMaxTimes`: an Action that is used up has no value any more.
- `iChance`, `PyCondition`, `OpponentCondition`, `bConquest` and the like are not checked. For an effect with a chance of 20%, write a number that is smaller in the same way.
- An effect that happens once, such as `OnAdopt` of a civic, is also counted while the civic is adopted (otherwise the AI would change its civics again and again). When the effect happens only once in a game, add `iMaxTimes`.
- It does nothing in the `Actions` of a trait, because the AI does not choose traits.
- It is not shown in the help text.

## Examples

Two free Scouts when you found your capital:

```xml
<Action>
	<When>OnCityFounded</When>
	<If>
		<CityCondition>
			<bCapital>1</bCapital>
		</CityCondition>
	</If>
	<Do>
		<UnitClasses>
			<UnitClassType>UNITCLASS_SCOUT</UnitClassType>
		</UnitClasses>
		<iNumUnits>2</iNumUnits>
	</Do>
</Action>
```

Half a golden age when you conquer a city of another civilization, at most three times in a game:

```xml
<Action>
	<When>OnCityAcquired</When>
	<If>
		<bConquest>1</bConquest>
		<bBarbarian>0</bBarbarian>
		<iMaxTimes>3</iMaxTimes>
	</If>
	<Do>
		<iGoldenAgePercent>50</iGoldenAgePercent>
	</Do>
</Action>
```

Another trait for 5 turns (at the normal speed) when someone declares war on you:

```xml
<Action>
	<When>OnWarDeclared</When>
	<If>
		<bAggressor>0</bAggressor>
	</If>
	<Do>
		<SpeedScale>GoldenAge</SpeedScale>
		<FreeTraits>
			<TraitType>TRAIT_PROTECTIVE</TraitType>
		</FreeTraits>
		<iTraitTurns>5</iTraitTurns>
	</Do>
</Action>
```

`UnitInfo`: after a won attack the unit heals 30% and can move one more tile:

```xml
<Action>
	<When>OnCombatWin</When>
	<If>
		<bAttacker>1</bAttacker>
	</If>
	<Do>
		<iHeal>30</iHeal>
		<iMoves>1</iMoves>
	</Do>
</Action>
```

`PromotionInfo`: once per turn, the unit gets 1 movement point back when it enters a forest or a jungle:

```xml
<Action>
	<When>OnMove</When>
	<If>
		<PlotCondition>
			<Features>
				<FeatureType>FEATURE_FOREST</FeatureType>
				<FeatureType>FEATURE_JUNGLE</FeatureType>
			</Features>
		</PlotCondition>
		<bOncePerTurn>1</bOncePerTurn>
	</If>
	<Do>
		<iMoves>1</iMoves>
	</Do>
</Action>
```

`UnitInfo`: a worker that is used up when it builds a cottage:

```xml
<Action>
	<When>OnImprovementBuilt</When>
	<If>
		<Improvements>
			<ImprovementType>IMPROVEMENT_COTTAGE</ImprovementType>
		</Improvements>
	</If>
	<Do>
		<bKillUnit>1</bKillUnit>
	</Do>
</Action>
```

The conditions in XML, the effect in Python:

```xml
<Action>
	<When>OnCityAcquired</When>
	<If>
		<bConquest>1</bConquest>
	</If>
	<Do>
		<Python>createConscripts(pPlayer, pCity, 1 + countCityReligions(pCity))</Python>
		<PythonText>TXT_KEY_MY_CONSCRIPTS</PythonText>
	</Do>
</Action>
```

## When an Action has a mistake

- When the game loads the XML, a message box and `xml.log` say what is wrong, for example `Actions of TRAIT_X, OnCityFounded: If/UnitClasses does not fit this event`. That Action does not run. The others do.
- `tools\check_hooks.py` of the source repository finds the same mistakes without starting the game, and suggests the nearest name for a `When` that does not exist.
- A mistake in `Python` or `PyCondition` is shown like a mistake in a hook: see [When an expression has a mistake](trait-hooks.md#when-an-expression-has-a-mistake). The place is written as `TRAIT_X, Actions/OnCityFounded`.

## From Python

`getNumActions()`, `getActionWhen(i)` (empty for an Action with a mistake), `getActionPython(i)` and `getActionPyCondition(i)` of the ten Infos (`CvTraitInfo`, `CvUnitInfo`, `CvPromotionInfo`, `CvBuildingInfo`, `CvTechInfo`, `CvCivicInfo`, `CvReligionInfo`, `CvCorporationInfo`, `CvProjectInfo` and `CvImprovementInfo`). `getPythonHookByTag('PyOnMove')` of the same Infos reads the expression of a hook (the old `getPyOnBuilt()` etc. are gone: this replaces them).

## Adding to the DLL

All of it is in `CvActions.cpp`; the comment at its top says what to add. A condition about the event is a line in `g_aActionLists` or `g_aActionFlags`. An effect with a number is a line in `ACTION_EFFECT_LIST` and its `case` in `doPlayerEffects`, `doCityEffects` or `doUnitEffects`; a yes or no effect is a line in `ACTION_SWITCH_LIST`. An event of units and promotions is a line in `UNIT_EVENT_LIST` (`CvUnitEvents.h`), in `g_aUnitActionEvents` and in `UNIT_HOOK_ARGUMENTS` (`CvHookInterface.py`), and a call of `doUnitEvent` at that place of the game. An event of buildings, techs and civics is a line in `g_asz...EventTags` of `CvInfoEvents.cpp`, in a table of `CvActions.cpp` (`g_aBuildingActionEvents` etc.) and in `INFO_HOOK_ARGUMENTS` (`CvHookInterface.py`), and a call of `CvInfoEvents::doEvent` at that place of the game. Then add the element to the schemas (units and promotions: `CIV4UnitSchema.xml`; traits: `CIV4CivilizationsSchema.xml`; the other infos: the declaration and the element of `PyOn...` in their schema) and the text to `CIV4GameText_TraitWorkshop_Actions.xml`. The elements of `If`, `Do` and so on are in one place, `tools\actions_schema.xml`, and `python -I tools\make_actions_schema.py` writes them into each schema (only the schema of the traits has its own copy: `check_hooks.py` checks that it is the same). Keep one entry on each line, because `check_hooks.py` reads the tables.
