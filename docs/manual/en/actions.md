# Trait tags: Actions (effects at an event, without Python)

With `Actions` a trait does something when an event happens in the game: units when you found a city, gold when a wonder is completed, a trait for a few turns when war is declared. You write only XML. The help text of the trait is made automatically. The schema is `CIV4CivilizationsSchema.xml` and the traits are in `CIV4TraitInfos.xml`. Actions are new in v3 and for now only traits have them.

When an Action is not enough, use a Python hook ([trait-hooks.md](trait-hooks.md)), or write only the effect in Python (`Python` below). A number that works all through the game (a yield, a combat strength, an upkeep) is a tag of the other trait chapters, not an Action.

## TraitInfo/Actions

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
- The AI gets the same effects. It does not plan for them.
- An Action does not start again while it is running. For example, an Action of `OnCultureExpansion` that gives culture does not go on forever.

## When: the events

`When` is the name of a Python hook of the traits without `Py`: `OnCityFounded` is the event of `PyOnCityFounded`. When each one is called is written in [The hooks](trait-hooks.md#the-hooks). All 50 can be used:

| Field | Events |
|---|---|
| Time and the player | `OnGameStart`, `OnBeginTurn`, `OnEndTurn`, `OnGained`, `OnLost` |
| Cities and buildings | `OnCityFounded`, `OnCityAcquired`, `OnCityLost`, `OnCityRazed`, `OnOtherCityFounded`, `OnCityGrowth`, `OnCultureExpansion`, `OnCityHurry`, `OnBuildingBuilt`, `OnProjectBuilt`, `OnOtherWonderBuilt`, `OnImprovementChanged` |
| Units and combat | `OnUnitBuilt`, `OnUnitPromoted`, `OnGreatPersonBorn`, `OnCombatWon`, `OnCombatLost`, `OnUnitKilled`, `OnUnitLost`, `OnPillage`, `OnPillaged`, `OnGoodyReceived`, `OnCircumnavigated` |
| Religion and corporations | `OnReligionFounded`, `OnLastReligionClaimed`, `OnOtherReligionFounded`, `OnReligionSpread`, `OnStateReligionChanged`, `OnCorporationFounded`, `OnCorporationSpread` |
| Technology, era and civics | `OnTechAcquired`, `OnEraChanged`, `OnCivicChanged`, `OnAnarchyStart`, `OnAnarchyEnd`, `OnGoldenAgeStart`, `OnGoldenAgeEnd` |
| Diplomacy and war | `OnFirstContact`, `OnWarDeclared`, `OnPeaceMade`, `OnVassalGained`, `OnVassalLost`, `OnBecameVassal`, `OnFreedFromMaster`, `OnPlayerEliminated` |

`OnCombatWin` and `OnCombatLoss` (the names of the hooks of the promotions) mean `OnCombatWon` and `OnCombatLost`.

## If: the conditions

### About the event

These can be used only with an event that has the thing. With another event you get an error message, and the Action does not run.

| Tag | Meaning | Events |
|---|---|---|
| `BuildingClasses` | The building is one of these classes (a unique building counts as its class). | `OnBuildingBuilt`, `OnOtherWonderBuilt` |
| `UnitClasses` | The unit is one of these classes. For the events of a combat it is the unit of the player; for `OnUnitKilled` the killed unit. | `OnUnitBuilt`, `OnUnitPromoted`, `OnUnitKilled`, `OnUnitLost`, `OnCombatWon`, `OnCombatLost`, `OnPillage`, `OnGreatPersonBorn` |
| `Techs` | The technology. | `OnTechAcquired` |
| `Religions` | The religion. | `OnReligionFounded`, `OnLastReligionClaimed`, `OnOtherReligionFounded`, `OnReligionSpread`, `OnStateReligionChanged` (the new one) |
| `Corporations` | The corporation. | `OnCorporationFounded`, `OnCorporationSpread` |
| `Projects` | The project. | `OnProjectBuilt` |
| `Civics` | The civic that is adopted. | `OnCivicChanged` |
| `Improvements` | The improvement. | `OnImprovementChanged` (the new one), `OnPillage`, `OnPillaged` |
| `Promotions` | The promotion. | `OnUnitPromoted` |
| `bConquest` | By conquest. | `OnCityAcquired`, `OnCityLost` |
| `bTrade` | By trade. | `OnCityAcquired`, `OnCityLost` |
| `bFirst` | First in the world. | `OnTechAcquired`, `OnCircumnavigated` |
| `bAggressor` | Your side declared the war. | `OnWarDeclared` |
| `bAttacker` | Your unit attacked. | `OnCombatWon`, `OnCombatLost` |
| `bCapitulated` | By capitulation (not a peaceful agreement). | `OnVassalGained`, `OnBecameVassal` |
| `bBarbarian` | The other side is the barbarians. | Every event with another player |

The seven yes or no tags have three states: `1` = it must be so, `0` = it must **not** be so, no tag = it does not matter. So `<bBarbarian>0</bBarbarian>` means "not against barbarians".

### About the player

All the conditions of [ConditionalFreeTraits](trait-hooks.md#traitinfoconditionalfreetraits) can be written directly in `If`: `bAtWar`, `bAtPeace`, `bDefensiveWar`, `StateReligion`, `bNoStateReligion`, `EraMin`, `EraMax`, `PrereqCivic`, `bFavoriteCivic`, `iMinUnitsKilled`, `iMinCitiesConquered`, `PrereqTech`, `bGoldenAge`, `bNoGoldenAge`, `bAnarchy`, `bNoAnarchy`, `iMinCities`, `iMaxCities`, `PrereqBonus`, `PrereqBuildingClass`, `bVassal`, `bHasVassal`, `iMinScoreRank`, `PyCondition` and `PyConditionText`. `PyCondition` has the names `pPlayer` and `eTrait` (the trait of the Action).

### About the city

`CityCondition`: the city of the event, or the capital when the event has no city, must meet every condition that is set. The conditions are those of [CityEffects](trait-cities.md#traitinfocityeffects) (`bCapital`, `bCoastal`, `bConquered`, `iMinPopulation` and so on).

### How often

| Tag | Meaning |
|---|---|
| `iChance` | It happens with this percentage. |
| `iEveryTurns` | Only on turns whose number can be divided by N (for `OnBeginTurn` and `OnEndTurn`). |
| `iEveryTimes` | One time in N: only the Nth, 2Nth, 3Nth... time that the other conditions hold. |
| `iMaxTimes` | At most N times in a game. |
| `bOncePerTurn` | At most once per turn. |

The counts are saved for each player. They stay when the player loses the trait and gets it again.

## Do: the effects

### Who gets them

| `Target` | Who |
|---|---|
| (no tag) | The player, in the city of the event. In the capital when the event has no city, or its city belongs to someone else. |
| `CAPITAL` | The player, in the capital. |
| `ALL_CITIES` | The player, in every city. With `<CityCondition>` in `Do`, only in the cities that meet it. |
| `OPPONENT` | The other player of the event (the one who lost the city, the enemy of the war and so on), in the city of the event if it is theirs, else in their capital. For a team it is the leader of the team. Nothing happens for barbarians and for an eliminated player. |

### Effects on the player

| Tag | Effect |
|---|---|
| `iGold` | Gold. |
| `iResearch` | Research for the current technology. |
| `iGoldenAgePercent` | A golden age of this percentage of the normal length (100 = a normal one). It adds to a golden age that is going on. |
| `iGreatGeneralPoints` | Points for a great general. |
| `FreeTraits` | The player gains these traits (a list of `TraitType`): for good, or for some turns with `iTraitTurns`. |
| `iTraitTurns` | The number of turns of `FreeTraits`. For a trait that already has turns left, the longer of the two. |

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

### Units

| Tag | Effect |
|---|---|
| `UnitClasses` | One unit of each of these classes. The unique unit of the civilization is used. A ship appears only in a coastal city. |
| `iNumUnits` | The number of each unit of `UnitClasses`. |
| `iMissionaries` | Missionaries of the religion of the event, or else of the state religion. |
| `iExecutives` | Executives of the corporation of the event (only for `OnCorporationFounded` and `OnCorporationSpread`). |

A player without a city gets the units on the starting plot.

### The rest

| Tag | Effect |
|---|---|
| `SpeedScale` | The numbers change with the game speed. The value is the name of a percentage of `CIV4GameSpeedInfo.xml` without `i` and `Percent`: `Train`, `Construct`, `Create`, `Research`, `Growth`, `Build`, `Improvement`, `GreatPeople`, `Anarchy`, `GoldenAge`, `Hurry`, `UnitTrade`, `UnitGreatWork`. It does not change `iPopulation`, the numbers of units and `iGoldenAgePercent` (the length of a golden age already depends on the speed). Without it the numbers are used as they are. |
| `Python` | A Python expression, with the same names as the hook of the event. Use it when only the effect needs Python: the conditions stay in `If`. |
| `PythonText` | The text key of what `Python` does, for the help and the message. |
| `Message` | The text key of the message. `%s1` is the trait, `%s2` the effects and `%s3` the city. `NONE` = no message. Without the tag there is a standard message. It is left out for an Action of `OnBeginTurn` or `OnEndTurn` that runs every turn. |

- Every number can be negative (the units and `iGoldenAgePercent` only positive). A loss takes at most what is there.
- `<bHidden>1</bHidden>` in `<Action>` (next to `Do`): no line in the help of the trait.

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

`CvTraitInfo.getNumActions()`, `getActionWhen(i)` (empty for an Action with a mistake), `getActionPython(i)`, `getActionPyCondition(i)`.

## Adding to the DLL

All of it is in `CvActions.cpp`; the comment at its top says what to add. A condition about the event is a line in `g_aActionLists` or `g_aActionFlags`. An effect with a number is a line in `ACTION_EFFECT_LIST` and its `case` in `doPlayerEffects` or `doCityEffects`. Then add the element to the schema and the text to `CIV4GameText_TraitWorkshop_Actions.xml`. Keep one entry on each line, because `check_hooks.py` reads the tables.
