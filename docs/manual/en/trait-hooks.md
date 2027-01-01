# Trait tags: Python hooks and conditions

A trait can run a Python expression when something happens in the game (a hook, `PyOn...`), and it can be given to a player when a condition holds (`ConditionalFreeTraits`). This chapter explains the hooks, the common functions you can call in them (`CvHookUtils.py`), the counters and temporary traits, and the conditions. Every tag is optional. The schema is `CIV4CivilizationsSchema.xml` and the traits are in `CIV4TraitInfos.xml`.

Many effects need no Python: see [actions.md](actions.md) first. `Actions` use the same events as the hooks, and their help text is automatic.

Which to use, a tag or a hook: an effect that one civilization uses and that happens once for an event (founding or getting a city, a technology, a declaration of war, the start of the game and so on) is easy to write as a hook. A number that works all through the game (a yield, a combat strength, an upkeep, a movement), anything that is called for every tile, every combat or every calculation of a yield (Python is slow for these), a permission, or something that must be saved, is better as a tag of the other chapters.

## How hooks work

- A hook is a Python expression written in the XML. `EntryPoints\CvTraitInterface.py` evaluates it (the same way as the `PyResult` of a spell). Python 2.4 has no `if ... else` expression, so write `condition and action(...)`.
- It is called for each player who has the trait, in the order of the trait numbers. A trait that a civic, a building or a technology gives with `FreeTraits` counts too.
- The names you can use: `pPlayer` (a `CyPlayer`), `eTrait` (the number of the trait) and the arguments of the hook (the tables below). Everything in `CvHookUtils.py` can be called without a prefix. An argument of a `Cy` type (`pCity`, `pUnit`, `pPlot`) is released by the game when the expression ends, so do not keep it.
- To do two things in one hook, write a tuple: `(addBuilding(pCity, 'BUILDINGCLASS_WALLS'), gainTraitForTurns(pPlayer, 'TRAIT_EXAMPLE', 3))`.
- Hooks are called on every computer of a multiplayer game in the same order, like the events of `CvEventManager`. Use `CyGame().getSorenRandNum(iNum, "reason")` for random numbers.
- **The text of a hook is not shown automatically.** Write what it does in the `Help` of the trait (in the base game the text of a trait starts with `[NEWLINE][SPACE][SPACE][ICON_BULLET]`).
- A hook is not called before the game is initialized or in the World Builder (except where it says otherwise).
- To read an expression in Python: `CvTraitInfo.getPythonHookByTag('PyOnBeginTurn')`.

```xml
<PyOnBuildingBuilt>isBuildingClassIn(eBuilding, ['BUILDINGCLASS_GRANARY']) and pCity.changePopulation(1)</PyOnBuildingBuilt>
```

## The hooks

The tables give the names that an expression can use after `pPlayer` and `eTrait`.

### Time and the player

| Hook | Called | Names |
|---|---|---|
| `PyOnGameStart` | Once at the start of the game, after the starting gold and units. Not in a scenario (a scenario gives no starting items). Only for the traits the player has at the start (including `FreeTraits` of the starting civics and technologies, and traits given by `ConditionalFreeTraits`). Not for an AI that joined by `FoundingVassal`. | none |
| `PyOnTurnStart` (v3) | At the start of the turn of the player, when the units can move again and have not moved yet (the AI too). `PyOnBeginTurn` is called with the turn of the cities: in a single player game, after a human player ends the turn. | none |
| `PyOnBeginTurn` | At the start of the turn of the player. | none |
| `PyOnEndTurn` | At the end of the turn of the player (the AI too). | none |
| `PyOnGained` | The player gets the trait during the game (a condition of `ConditionalFreeTraits`, `FreeTraits`, a temporary trait, Python). | none |
| `PyOnLost` | The player loses the trait. | none |

`PyOnGained` and `PyOnLost` are called only when the player starts or stops having the trait. They are not called for a trait the player has at the start of the game, nor when the player gets a trait that the leader or the civilization already gives.

### Cities and buildings

| Hook | Called | Names |
|---|---|---|
| `PyOnCityFounded` | After the player founds a city. | `pCity` |
| `PyOnCityAcquired` | After the player gets a city by conquest, trade or culture. A conquered city may be razed afterwards. | `pCity`, `iOldOwner`, `bConquest`, `bTrade` (1 or 0) |
| `PyOnCityLost` | After the player loses a city (conquest, trade, culture), only if the old owner is alive. It is called also for a city that is razed afterwards. | `pCity` (now the new owner's), `iNewOwner`, `bConquest`, `bTrade`, `iPopulation`, `iCultureLevel` (the population before conquest takes 1, and the culture level for the old owner) |
| `PyOnCityRazed` | The conqueror razes a city; called just before it disappears. | `pCity`, `iPreviousOwner` (may be -1) |
| `PyOnCityLiberated` | The player gives a city back; called after the city has changed hands. | `pCity` (now the other player's), `iNewOwner`, `bConquest` (1 for a conquered city) |
| `PyOnOtherCityFounded` | After **another** player founds a city, for every other living player (barbarians included). | `pCity` (the owner of the city is `pCity.getOwner()`) |
| `PyOnCityGrowth` | The population grows by food (not by migration or emergency production). | `pCity` |
| `PyOnCultureExpansion` | The culture level rises and the borders grow. | `pCity`, `iCultureLevel` |
| `PyOnCityHurry` | A city hurries production (population or gold). | `pCity`, `eHurry` |
| `PyOnBuildingBuilt` | A city of the player completes a building by production (not a free building, an event or a building that Python placed; the same buildings as `PyOnBuilt` of a building). | `pCity`, `eBuilding` |
| `PyOnProjectBuilt` | A city completes a project. | `pCity`, `eProject` |
| `PyOnOtherWonderBuilt` | Another player completes a world, team or national wonder (not called for the builder). | `pCity`, `eBuilding`, `iBuilder` |
| `PyOnImprovementChanged` | The improvement of a tile of the player changes (workers, a cottage growing, pillaging, an event). Not for a tile without an owner. The owner is the one before the borders change. | `pPlot` (`CyPlot`), `eOld`, `eNew` (-1 for none) |

### Units and combat

These are called where the Python events of the base game are called.

| Hook | Called | Names |
|---|---|---|
| `PyOnUnitBuilt` | A unit trained in a city is completed (not great people, events, huts or other ways). | `pCity`, `pUnit` |
| `PyOnUnitKilled` | The killer's hook. `pUnit` is the enemy unit that was killed (it disappears when the expression ends). Not for your own unit killed by you, the second call of a delayed death, or a replacement by an upgrade. | `pUnit`, `iVictimOwner` |
| `PyOnUnitLost` | A unit of the player disappears: killed, disbanded, used up (a settler founding a city, a great person joining), or captured. `iKiller` is the player who killed it (-1 if none). Not for a replacement by an upgrade, the second call of a delayed death, after the player has died, or in the World Builder. It is called at the same time as `PyOnDeath` of a unit, so the unit is still on the map (`pUnit.plot()` works). | `pUnit`, `iKiller` |
| `PyOnUnitPromoted` | The player chooses a promotion. Not for the free promotions that traits or civics give. | `pUnit`, `ePromotion` |
| `PyOnPillage` | The pillager's hook, only when an improvement or a route was destroyed. | `pUnit`, `eImprovement`, `eRoute`, `iPlotOwner` |
| `PyOnPillaged` | The hook of the owner of the tile that was pillaged (not when the owner pillaged it). | `pPlot`, `eImprovement`, `eRoute`, `iPillager` |
| `PyOnCombatWon`, `PyOnCombatLost` | The winner and the loser of a normal combat. Both are still alive when it is called. Not for bombardment, air strikes or nukes. A withdrawal (both survive) calls neither. | `pUnit` (the player's unit), `pEnemy`, `bAttacker` (1 if `pUnit` attacked) |
| `PyOnGreatPersonBorn` | After a great person is born (also a great general born in combat, which has no city). | `pUnit`, `pCity` (`pCity.isNone()` is true if there is none) |
| `PyOnGoodyReceived` | The player gets the reward of a tribal village. | `pPlot`, `eGoody` |

**Caution:** in `PyOnCombatWon`, `PyOnCombatLost` and `PyOnUnitBuilt`, do not move, delete or upgrade `pUnit` or `pEnemy` (the game goes on using those units). Reading values and acting on other things (gold, experience, creating another unit) are fine.

### Religion and corporations

| Hook | Called | Names |
|---|---|---|
| `PyOnReligionFounded` | After the player founds a religion: after the holy city is decided and the free missionary (in the base game, one) is given. Also when a religion is founded by a technology, chosen with the option "Pick Religion", or given in a game that starts in a later era (a religion without a holy city; there is no free unit then). | `pCity` (the holy city), `eReligion` |
| `PyOnReligionSpread` | After a religion spreads to a city of the player (natural spread, missionaries, a holy city, events; only when it is announced; not when a city changes hands with its religions). | `pCity`, `eReligion` |
| `PyOnLastReligionClaimed` | See `bClaimLastReligion` in `trait-rules.md`. | `pCity`, `eReligion` |
| `PyOnOtherReligionFounded` | See `trait-religion.md`. | `pCity`, `eReligion`, `iFounder` |
| `PyOnStateReligionChanged` | The state religion changes. | `eReligion`, `iOldReligion` (-1 for none) |
| `PyOnCorporationFounded` | After the player founds a corporation (the headquarters city has the corporation for the first time). | `pCity` (the headquarters), `eCorporation` |
| `PyOnCorporationSpread` | A corporation spreads to a city (the founding of the headquarters is `PyOnCorporationFounded`). | `pCity`, `eCorporation` |

### Technology, era and civics

| Hook | Called | Names |
|---|---|---|
| `PyOnTechAcquired` | After the team gets a technology, however it got it (research, trade, huts, espionage, Python); at the same place as `PyOnDiscovered` of a technology. Not for the starting technologies. | `eTech`, `bFirst` (1 if the team has it first) |
| `PyOnEraChanged` | After the player enters a new era (a technology of a later era may skip eras). Not for the starting era. | `eEra`, `iOldEra` |
| `PyOnCivicChanged` | After the player changes a civic (after `PyOnAdopt` of the civic; once for each slot that changed). | `eCivic`, `iOldCivic` (-1 for an empty slot of `CivicOptionExtraSlots`) |
| `PyOnAnarchyStart`, `PyOnAnarchyEnd` | Anarchy starts or ends (by a change of civic or religion, or by espionage too). The end is called after the golden age that follows anarchy is handled. | none |
| `PyOnGoldenAgeStart`, `PyOnGoldenAgeEnd` | A golden age starts or ends (an extension does not call them). | none |
| `PyOnCircumnavigated` | After the player's team circumnavigates the world (see the notes). | `iOrder` |
| `PyOnFarthestVoyage` (v3) | After a ship of the player gets farther from the capital than any ship before (see the notes). | `pUnit`, `pPlot`, `iPercent`, `iOldPercent` (the record before) |
| `PyOnTimeZones` (v3) | When the player has cities in more time zones than ever before (see the notes). | `iZones`, `iOldZones` (the record before) |

### Diplomacy and war

| Hook | Called | Names |
|---|---|---|
| `PyOnWarDeclared` | After a war begins, for the players of both teams. | `iOtherTeam`, `bAggressor` (1 for the side that declared; a team drawn in by a defensive pact or by a vassal counts as having declared), `bDefensivePact` (1 for both sides of a war that comes from a defensive pact) |
| `PyOnPeaceMade` | After peace is made, for the players of both teams. | `iOtherTeam` |
| `PyOnFirstContact` | After the player's team meets another team for the first time (by a unit or by trading contact; barbarians excluded). | `iOtherTeam` |
| `PyOnVassalGained` | After another team becomes a vassal of the player's team. | `iVassalTeam`, `bCapitulated` (1 for surrender) |
| `PyOnVassalLost` | The master's side: the relation with a vassal ends (independence, liberation, the vassal disappears). | `iVassalTeam` |
| `PyOnBecameVassal` | The vassal's side: the player's team follows a master. | `iMasterTeam`, `bCapitulated` |
| `PyOnFreedFromMaster` | The vassal's side: the player's team leaves its master. | `iMasterTeam` |
| `PyOnPlayerEliminated` | After a civilization whose last city the player captured is eliminated (see the notes). | `iEliminatedPlayer` |

### Notes on some hooks

- **`PyOnCircumnavigated`:** the check of the circumnavigation is done for each team, but the rules of the game are the same as before: the extra movement (`CIRCUMNAVIGATE_FREE_MOVES`) and the announcement are for the first team only. The second and later teams get only the effect of the hook (and no announcement). `iOrder` is 1 for the first, 2 for the second and so on. The hook is called for each player, so a team of two players with the trait gets the effect twice. It is not called for a circumnavigation that was achieved when the game started. In a saved game where it was achieved before this was added, nobody knows who was first, so nothing happens for the second and later.
- **`PyOnFarthestVoyage`:** the distance is a percentage of the largest distance on the map (half of the way around, if the map wraps). On a map of the standard size one tile is about 1.4%. The record grows only while the player has a trait with this hook or with an Action of `OnFarthestVoyage`, and it stays when the capital moves. For something that happens once at a certain distance write `iOldPercent &lt; 25 &lt;= iPercent and startGoldenAge(pPlayer)`, or use `iVoyagePercent` of the [Actions](actions.md). `CyPlayer.getFarthestVoyage()` is the record now.
- **`PyOnTimeZones`:** the tag [TimeZones](trait-cities.md#traitinfotimezones-v3) sets the time zones. A founded city counts at once, a city from a conquest or a trade when the player still has it at the end of the turn. The zones without land for a city count once the player has a city in all the others. The record stays when a city is lost.
- **`PyOnPlayerEliminated`:** called after the civilization whose last city the player captured is eliminated, after the other processing of the trait (`TraitGain/bOnElimination`). If the last city of the enemy was lost in another way (culture, trade), it is called for the player who captured a city last. With the game option "Complete Kills" it is called when all the units are lost too. When the last city is captured, `PyOnCityAcquired` is called first (if you write both, both effects happen).

## When an expression has a mistake

When a Python expression of the XML (a hook of a trait, building, promotion, technology, civic or unit, a `PyCondition`, or a spell) has a mistake, the game tells you where it is and what is wrong.

- **On the screen and in the event log:** a red line such as "XML error in TRAIT_EXAMPLE, PyOnCityFounded: NameError: name 'gainGolds' is not defined": the `Type` of the item, the tag, and the mistake. The same mistake is shown once in a game.
- **In `PythonErr.log`:** the whole expression too. The file is in `My Games\Beyond the Sword\Logs` (`LoggingEnabled = 1` in `CivilizationIV.ini`).

All the expressions are checked when a game starts or is loaded. A mistake in the syntax and a name that does not exist show before the hook is called. Other mistakes (a method that `pPlayer` does not have, for example) show when the expression runs for the first time.

| Text | Usual cause |
|---|---|
| `SyntaxError: invalid syntax (character 19)` | A missing comma or bracket. The number is the position in the expression. `a if condition else b` does not work (write `condition and a`). |
| `NameError: name 'gainGolds' is not defined` | The name of a function is wrong. |
| `NameError: name 'pCity' is not defined` | A name that this hook does not have (see the tables above). |
| `AttributeError: ... has no attribute 'changGold'` | The name after `pPlayer.`, `pCity.` and so on is wrong. |
| `TypeError: gainGold() takes exactly 2 arguments (1 given)` | The number of arguments is wrong. |

For `PyCondition` the item is the trait that is **given** when the condition holds.

If you have the sources, `tools\check_hooks.py` finds the same mistakes, wrong numbers of arguments and wrong names of methods without starting the game (it needs Python 3: `python -I tools\check_hooks.py`).

## Temporary traits and counters

- **Temporary trait:** `CyPlayer.setTraitTurns(eTrait, iTurns)` gives the trait for `iTurns` turns (0 ends it). While the turns left are 1 or more, it counts as one source of the trait, so a trait that something else also gives stays after the turns end. The turns go down by 1 at the start of the player's turn (before `PyOnBeginTurn`). The player gets a message when it is gained and when it ends. The description of the leader in the game shows "(N turns left)" after the name. It is saved. Python: `getTraitTurns(eTrait)`, `setTraitTurns(eTrait, iTurns)`, and the common function `gainTraitForTurns(pPlayer, 'TRAIT_X', iTurns)` (if the trait is already temporary, the longer one is kept: they do not add up; to change the turns by game speed use `scaleBySpeed(iTurns, 'GoldenAge')`).
- **A permanent trait:** `gainTrait(pPlayer, 'TRAIT_X')` (does nothing if the player already has the trait; returns `True` when it gave it).
- **Counter:** an integer for each player and trait (saved; old saved games start at 0). The game does not use it; it is for the expressions of hooks to count things. It stays if the player loses the trait, and the hooks of one trait share one counter. Python: `CyPlayer.getTraitCounter(eTrait)`, `setTraitCounter(eTrait, iValue)`, `changeTraitCounter(eTrait, iChange)`, and the common functions `addTraitCounter(pPlayer, eTrait, iChange)` (adds and returns the new value; `eTrait` may be the name of a trait as a string) and `countEvery(pPlayer, eTrait, iEvery)` (adds 1, returns true every `iEvery`-th time and goes back to 0).

## Common functions

All are in `CvHookUtils.py` (and the files it imports at its end). You can call them in the expression of a hook, in a `PyCondition`, and in the Python hooks of buildings, promotions, technologies, civics and units. Names are written as strings (`'UNITCLASS_WARRIOR'`); `tools\check_refs.ps1` checks them. Functions that change the game are called on every computer in multiplayer.

### Values and tests

| Function | Meaning |
|---|---|
| `scaleBySpeed(iValue, szPercent)` | `iValue` times a percent of the game speed (`'Train'`, `'Construct'`, `'Research'`, `'Growth'`, `'GreatPeople'`, `'GoldenAge'`, ...: the tag of `CIV4GameSpeedInfo.xml` without `i` and `Percent`). |
| `startEra()` | The era the game started in (0 for ancient). |
| `isEveryTurns(iTurns)` | True on every `iTurns`-th turn of the game. |
| `capitalPlot(pPlayer)` | The plot of the capital (`None` without a capital). |
| `isCoastalCity(pCity)` | The city touches an ocean (not a lake). |
| `isOverseasCity(pCity)`, `isNewWorldCity(pCity)` | The city is in another region than the capital of its owner; the city is in a region where no player started (the regions are described in `trait-territory.md`). |
| `isBuildingClassIn(eBuilding, [...])`, `isSpecialBuildingIn(eBuilding, [...])` | The building is in the list of building classes (a unique building too) or of special buildings (for example all the monasteries). |
| `isUnitClassIn(pUnit, [...])`, `isTechIn(eTech, [...])`, `isCivicIn(eCivic, [...])` | The same for a unit class, a technology and a civic. |
| `isOnFeature(pUnit, 'FEATURE_FOREST')` | The unit is on a tile with the feature. |
| `countGreatPeopleBorn()` (v4) | The great people born so far in the cities of all civilizations of the world, those that are gone too; without great generals and the free ones of technologies. |
| `countCityReligions(pCity, eExceptReligion)` | The number of religions in the city, not counting `eExceptReligion` (omitted or -1 counts all; `pPlayer.getStateReligion()` counts all if there is no state religion). |
| `infoDescription('Tech', eTech)`, `cityName(pCity)` | The name of an info (`'-'` for -1) and of a city (`'-'` for none). |
| `showMessage(pPlayer, 'TXT_KEY_X', (arg, ...))` | Shows the text in the player's event log. The arguments are `%s1`, `%s2` and so on. |

### Effects

| Function | Meaning |
|---|---|
| `gainGold(pPlayer, iGold)` | Gold (negative loses gold). |
| `gainEspionagePoints(pPlayer, iPoints)` (v3) | Espionage points against each civilization that the player has met (negative loses points). |
| `gainProduction(pCity, iProduction)` | Adds production to what the city is building now (unit, building or project). Nothing if there is nothing, for a process like wealth, or if `pCity.isNone()`. |
| `gainImprovementProduction(pCity, iProduction)` | Stores production in the city like the production from chopping a forest; it is added to the next production with the production modifiers, and kept while the city runs a process. The production help of the city shows a line "from replacing improvements". |
| `createUnits(pPlayer, 'UNITCLASS_X', iNum, pPlot)` | Creates units of the civilization's unit of that class. |
| `createExecutives(pPlayer, eCorporation, iNum, pCity)`, `createMissionaries(pPlayer, eReligion, iNum, pCity)` | Creates the units that spread the corporation or the religion. |
| `createBarbarianUnits(pCity, 'UNITCLASS_WARRIOR', iNum, iRange)` | Places barbarian units one by one on random land tiles within `iRange` of the city (not city tiles, impassable tiles or tiles with units). Nothing with No Barbarians or without a free tile. Returns the number placed. |
| `foundReligionInFirstCity(pPlayer, 'RELIGION_CHRISTIANITY')` | For `PyOnCityFounded`. Founds the religion when the first city is founded (with the slot of that religion, so its technology founds nothing afterwards). Nothing if it is already founded. |
| `addColonyBuildings(pCity, lszOverseas, lszNewWorld, bCoastalOnly)` | For `PyOnCityFounded`. A city overseas or in the New World gets the buildings of the first list, and one in the New World also those of the second list (lists of building classes). With `bCoastalOnly` `True`, only a coastal city. |
| `barbarianTribute(pPlayer, iGoldPerCity)` | For `PyOnBeginTurn`. While at peace with the barbarians, gains `iGoldPerCity` gold for each barbarian city (discovered or not) with a message. Returns the number of those cities. |
| `rewardImprovementReplaced(pPlayer, pPlot, eOld, eNew, szNewImprovement, dGoldPercents, dProductions, szGoldMessage, szProductionMessage)` | For `PyOnImprovementChanged`. When an improvement is replaced by `szNewImprovement`, gives gold (`dGoldPercents`: percent of a quarter of the gold of a great merchant's trade mission) and the improvement production of the city that works the tile (`dProductions`, scaled by game speed), by the old improvement. With text keys, messages are shown. Returns (gold, production). |
| `raiseLabyrinth(pPlayer, bAggressor, iOpenPercent, iGateEdges)` | For `PyOnWarDeclared`. When war is declared on you, turns your land into a labyrinth (next section). Returns `True` if walls were built. |
| `startCrusade(pTarget, 'VOTE_X', pLeader, szVoteSource, szReligion, bAtWar, bDeclareWar, iTurns, bCheckCooldown, szMessageKey)` | A crusade against `pTarget` without a vote, with the effects of `Crusade` of the resolution (`CyPlayer.startCrusade`, [python-api.md](python-api.md)). Only the first two are needed: `pLeader` (a player) `None`, `szVoteSource` (`'DIPLOVOTE_POPE'`) `None`, `szReligion` (`'RELIGION_ISLAM'`) `None`, `bAtWar` `False`, `bDeclareWar` `True`, `iTurns` -1 (those of the resolution), `bCheckCooldown` `False`, `szMessageKey` `''`. Example: `startCrusade(gc.getPlayer(iVictim), 'VOTE_HOLY_WAR', pPlayer, szReligion = 'RELIGION_ISLAM')`. Returns `True` if it began. |
| `excommunicate(pTarget, 'VOTE_EXCOMMUNICATE', 'DIPLOVOTE_POPE')` | Excommunicates `pTarget` without a vote, with the values of `Excommunication` of the resolution (`CyPlayer.excommunicate`). |
| `setMapWrap(bWrapX, bWrapY, bMeltIce)` | Connects the edges of the map and melts the ice, on top of the map and the traits (`CyMap.setExtraWrap`). |
| `setIndependenceMaster(pPlayer, iPeacePercent, iCityPercent, iEliminatePercent)` | The current master of `pPlayer` becomes its master of the war of independence (`CyPlayer.setIndependenceMaster`; the percents may be left out: -1, the values of the trait). Returns `False` if `pPlayer` is not a vassal. `pPlayer.declareIndependence()` then starts the war. |
| `createConscripts(pPlayer, pCity, iNum)` | Creates `iNum` of the unit that the city can draft now; returns the number (0 if none). |
| `createCityConscripts(pPlayer, iMinPopulation)` | One drafted unit in the capital and in every city of population `iMinPopulation` or more; shows the number to the player. |
| `createPartisans(pPlayer, pCity, iNum, iCultureLevel)` | Places `iNum` of the unit that the capital can draft now on plots next to the city (land, passable, not a city, with no unit of a civilization at war with the player; if there is none next to it, 2 tiles away). The units get combat promotions up to the culture level (poor: Combat I ... legendary: I to VI). Shows a message. Nothing if there is no capital, no unit or no plot. |
| `addBuilding(pCity, 'BUILDINGCLASS_X')` | Gives the building of the owner's civilization. |
| `addCulture(pCity, iCulture)` | Culture of the owner (and of the tiles in the culture range). |
| `addCultureForGreatPeople(pCity, iCulturePerPerson)` (v4) | Culture in the city for each of `countGreatPeopleBorn()`, scaled by the game speed like the great work of an artist, with a message for the owner. |
| `addPromotion(pUnit, 'PROMOTION_X')` | Gives a promotion. |
| `addRandomPromotion(pUnit, ['PROMOTION_X', 'PROMOTION_Y'])` (v3) | Gives one random promotion of the list that the unit does not have yet, and tells the owner. |
| `stopTheWorld(pPlayer, iTurns)` (v3) | Stops all the other civilizations and the barbarians for `iTurns` turns, 1 by default (see below). |
| `offerReligionErasure(pPlayer, pCity, iGoldPerBuilding, iAnarchyTurns, iAttitude)` (v3) | For `PyOnCityAcquired`. If the city is the holy city of a religion, the player can erase the religion from the world (see below). |
| `eraseHolyCityReligions(pPlayer, pCity, iGoldPerBuilding, iAnarchyTurns, iAttitude)` (v3) | Erases the religions whose holy city is the city, without asking (see below). |
| `grantNextBonus(pPlayer, eTrait, pCity, ['BONUS_X', 'BONUS_Y'], iNum, iMinCoastalDistance)` (v3) | For `PyOnCityFounded`. A city on another landmass than the capital, or a coastal city at least `iMinCoastalDistance` tiles from the capital (0: only another landmass), produces `iNum` of the next resource of the list. It needs no technology and no improvement. Each resource is given once in a game, counted with the counter of the trait. |
| `healUnit(pUnit, iPercent)` | Heals the percent of the maximum hit points. |
| `gainExperience(pUnit, iExperience)` | Experience +N for the unit. It is not from combat, so no experience modifiers, no great general points and no limit. |
| `keepExperienceOnUpgrade(pUnit)` | Treats the unit as one joined by a great general of its own kind. In the base game an upgrade cuts the experience of a unit without a great general to `MAX_EXPERIENCE_AFTER_UPGRADE` (10); this unit is not cut (nor after it upgrades). Like a unit with a great general, its death shows the message "a general is killed", and the combat display and the choice of the defender change (a joined unit defends later at the same strength). It does not give `PROMOTION_LEADER` (give it with `FreePromotions` of the unit if you want it; in the base game that promotion has `iUpgradeDiscount` 100, so upgrades are free). Use it from the `PyOnCreated` of a unit. |
| `makeCityPlotHills(pCity, 'TERRAIN_PLAINS')` | Makes the tile of the city a hill of that terrain (call it from `PyOnCityFounded`; features that cannot stay are removed). |
| `addCityBonuses(pCity, ['BONUS_FISH', 'BONUS_CRAB'], iNum, 'IMPROVEMENT_X', iNumImproved)` (v3) | `iNum` resources of the list appear on free tiles around the city, and the first `iNumImproved` of them get the improvement (call it from `PyOnCityFounded`; the improvement and its number are optional). The tiles beside the city come first, then the others in its radius: only terrain where the resource can be, no lakes, no tiles of other nations or with an improvement. No resource comes twice before each has come once. Shows a message to the owner and returns the number of resources. |
| `summonAtEnemyFleet(pPlayer, eTrait, 'UNITCLASS_X', iTurns, iMaxPerWar, iMinUnits)` (v3) | From `PyOnTurnStart`. In a war that others declared on the player, one such unit appears beside an enemy ship in the waters of the player. It disappears after `iTurns` turns (0: it stays), comes at most `iMaxPerWar` times in a war, and only one at a time. It does not come if there are fewer than `iMinUnits` enemy units around it, the cargo of the ships included (1 if left out). The player and the enemies beside it get a message (two more arguments change the text keys; `''` for no message). It uses the counter of the trait. For an example see the storms of [`bAIControl`](promotion.md). |
| `buildRouteToCapital(pCity, 'ROUTE_ROAD', iMaxDistance)` | If the city is connected to the capital by land within `iMaxDistance` tiles, builds that route up to the capital (call it from `PyOnCityFounded`; no technology is needed). The path stays on the same landmass and goes through passable tiles that have no owner or belong to your team; of the paths within `iMaxDistance` tiles it takes the cheapest, by a cost like a worker's path. A tile that already has an equal or better route costs 1; a tile without one costs the movement cost of its terrain (or feature, plus hills) times 10; crossing a river costs +30, and crossing diagonally at a corner of the river +30 more. Tiles that already have a route as good (a railroad is not replaced by a road) and city tiles stay. Returns the number of tiles that got the route (-1 if there is no path). |
| `startGoldenAge(pPlayer, iPercent = 100)` | Starts a golden age of that percent of the normal length (with game speed and so on; at least 1 turn). It is extended if one is going on (`PyOnGoldenAgeStart` is not called). It does not count as using great people, so the number of great people needed next does not go up. |
| `extendGoldenAge(pPlayer, eTrait, iTurns)` | Extends the golden age that is going on by `iTurns` (nothing outside a golden age). The total extension in one golden age is at most the normal length of a golden age. The total is stored in the counter of the trait, so reset it with `<PyOnGoldenAgeStart>pPlayer.setTraitCounter(eTrait, 0)</PyOnGoldenAgeStart>`. Shows a message and returns the number of turns it extended. (A city's great person is born at the end of the player's turn before the turns left go down by 1, so the turns left on the screen seem to stay the same.) |
| `gainCircumnavigationMoves(pPlayer)` | The player's team gets the same movement bonus and announcement as the first team that circumnavigated. |
| `attractImmigrants(pPlayer, pPlot, iPopulation, iUnhappyPopulation, lszBonuses, iMinPopulation, bOncePerBonus, szTextKey, szLeftTextKey)` | For `OnImprovementChanged`. People come for the bonus on `pPlot`: `iPopulation` from the largest city of each civilization met, `iUnhappyPopulation` from each of their cities with unhappy citizens (`iMinPopulation` stays, default 1). They go one each to the cities of the player, nearest to the tile first. `lszBonuses` (omitted or `[]`: any) limits the bonuses; `bOncePerBonus` (default True) lets a kind of bonus attract people only once. `szTextKey` and `szLeftTextKey` change the message to the player and to those who lost people. Returns the number of people. |
| `playerData(pPlayer)`, `savePlayerData(pPlayer, dData)` | A dictionary the hooks keep for each player (saved with the game). |
| `playerCities(pPlayer)` | The cities of the player as a list. |
| `forceGameOption(pPlayer, eTrait, 'GAMEOPTION_X')` | Turns on a game option (see below). |
| `improvementReplacedValue(eOld, eNew, szNew, dValues)` | For `PyOnImprovementChanged`: if the new improvement is `szNew`, the number for the old improvement from the dictionary `dValues` (improvement type to number); 0 otherwise. |
| `greatMerchantTradeGold(iTradeProfit)` | The gold of a trade mission of a great merchant: `(iBaseTrade + iTradeMultiplier x iTradeProfit)` times the unit trade percent of the game speed, like the game. `iTradeProfit` stands for the profit of the destination's trade route (5 is about a foreign city of population 12). |

Examples:

```xml
<PyOnCityLost>bConquest and createPartisans(pPlayer, pCity, 2 + iPopulation, iCultureLevel)</PyOnCityLost>
<PyOnCityAcquired>bConquest and createConscripts(pPlayer, pCity, 1 + countCityReligions(pCity, pPlayer.getStateReligion()))</PyOnCityAcquired>
<PyOnReligionFounded>createMissionaries(pPlayer, eReligion, 2, pCity)</PyOnReligionFounded>
<PyOnCircumnavigated>iOrder &gt; 1 and gainCircumnavigationMoves(pPlayer)</PyOnCircumnavigated>
<PyOnImprovementChanged>gainImprovementProduction(pPlot.getWorkingCity(), improvementReplacedValue(eOld, eNew, 'IMPROVEMENT_WORKSHOP', {'IMPROVEMENT_FARM': scaleBySpeed(30, 'Train')}))</PyOnImprovementChanged>
```

### forceGameOption

- Turns on a game option for the whole game. An option belongs to the game, so it works for all the players (also when the trait of an AI turns it on). It is saved with the game and is not turned off when the trait is lost. Call it from `PyOnGameStart`.
- Only the options in `FORCEABLE_GAME_OPTIONS` of `CvHookGameOptions.py` can be turned on: `NO_CITY_RAZING`, `NO_CITY_FLIPPING`, `FLIPPING_AFTER_CONQUEST`, `NO_BARBARIANS`, `RAGING_BARBARIANS`, `AGGRESSIVE_AI`, `PICK_RELIGION`, `NO_TECH_TRADING`, `NO_TECH_BROKERING`, `PERMANENT_ALLIANCES`, `ALWAYS_WAR`, `ALWAYS_WAR_AI`, `ALWAYS_PEACE`, `ONE_CITY_CHALLENGE`, `NO_CHANGING_WAR_PEACE`, `COMPLETE_KILLS`, `NO_VASSAL_STATES`, `NO_EVENTS`, `NO_ESPIONAGE` and `MULTIPLE_PRODUCTION` (all with the prefix `GAMEOPTION_`). These are the options that the game checks each time they matter. The One-City Challenge still works only for human players. Permanent war declares war when teams meet (the diplomacy of the start of the game is already over).
- The options used only before `PyOnGameStart` (advanced start, lead any civ, random personalities, a new random seed, mod locking, no tribal villages, and the options for no civilization or no leader traits) are in `UNFORCEABLE_GAME_OPTIONS` and are refused. An option in neither list is refused too.
- Options that contradict each other are written by hand in `CONFLICTING_GAME_OPTIONS`: no barbarians and raging barbarians, permanent war and permanent peace (both kinds of permanent war), permanent war and permanent alliances, no city flipping and flipping after conquest, one-city challenge and no city razing (the One-City Challenge always razes captured cities). If one is on, the other is not turned on (the settings of the game win; between traits the hook called first wins).
- **If you add a game option,** read where the DLL and Python check it, put it in one of the two lists, and add the pairs that contradict. This is not checked automatically.
- Every human player gets a message in the event log and an "OK" popup (because a message from `PyOnGameStart` comes before the screen is shown): turned on (green), already on, contradiction, no effect after the start, or not checked (red). The function returns `True` if the option is on afterwards.

```xml
<PyOnGameStart>forceGameOption(pPlayer, eTrait, 'GAMEOPTION_RAGING_BARBARIANS')</PyOnGameStart>
```

### raiseLabyrinth (labyrinth)

On the side that war is declared on (`bAggressor` false), if the land has no walls yet, walls are raised on the edges of the tiles of the land.

```xml
<PyOnWarDeclared>raiseLabyrinth(pPlayer, bAggressor, 25, 6)</PyOnWarDeclared>
```

- **How it is built:** your land tiles that units can enter are taken as groups connected by edges (mountains and water split them), and each group gets a way between any two of its tiles. Walls are placed on the other inner edges, except that `iOpenPercent`% of them stay open (100: no inner walls, 0: only one way). No city is ever shut in.
- **The outer edge:** walls also go on the outer edges (with other or unowned land and with water; not with peaks), with one in `iGateEdges` left open as a gate. 0: no walls on the outer edge.
- **What walls do:** units of a team at war with the owner cannot cross an edge with a wall, neither to move nor to attack. Air units fly over. A diagonal move cannot slip past a corner of walls.
- **How long they last:** while the war goes on. When the team is at war with no civilization (barbarians and minor civs not counted), all walls go away. Walls on a tile that changes owner go away too. They are saved.
- Walls of visible tiles are drawn as the Great Wall or as lines on the edges ([labyrinth-walls.md](labyrinth-walls.md)). The civilizations at war with the owner get a message (`szMessageKey` replaces it).
- The random numbers use `getSorenRandNum`, so multiplayer stays in step.
- The help is not written automatically; write it in the trait's `Help`.

### stopTheWorld (stop the world)

Added in v3. All the other civilizations are in anarchy for `iTurns` turns (1 by default), and their units can neither move nor attack. The units still defend and heal.

- **What stops:** every other civilization, Spiritual ones too, and the units of the barbarians.
- **What does not stop:** your team and your vassals.
- It works like an extra turn for you, so limit how often it happens, for example with an [`iStockPerEra`](improvement-civic.md) project.
- The turns add up. If it happens twice in one turn, the others stop for two turns.
- With `TXT_KEY_ACTION_STOP_THE_WORLD` in `PythonText`, the text shows the effect.
- To change the messages, give text keys as the third and the fourth argument: one for you, your team and your vassals, and one for the civilizations that stop. `%d1` is the number of turns; in the first one, `%d2` is the number of turns of those at war with you.
- The fifth argument (1 by default) multiplies the turns of the **civilizations at war with you**: with `2` they stop twice as long as `iTurns`. The barbarians stop for `iTurns`.
- The turns do not change with the game speed. For that, write `iTurns` as, for example, `scaleBySpeed(2, 'Anarchy')`: 1 turn at Quick, 2 at Normal, 3 at Epic, 4 at Marathon.

The second `Action` in this example is for the AI. It has the condition `bAtWar` and an `iAIValue`, so the project has a value for the AI only during a war, and the AI builds it only then.

```xml
<ProjectInfo>
	<Type>PROJECT_EXAMPLE_STOP</Type>
	<PrereqOrTraits>
		<TraitType>TRAIT_EXAMPLE</TraitType>
	</PrereqOrTraits>
	<iMaxGlobalInstances>-1</iMaxGlobalInstances>
	<iMaxTeamInstances>-1</iMaxTeamInstances>
	<iStockPerEra>1</iStockPerEra>
	<iCostGrowthPercent>50</iCostGrowthPercent>
	<Actions>
		<Action>
			<When>OnBuilt</When>
			<Do>
				<Python>stopTheWorld(pPlayer)</Python>
				<PythonText>TXT_KEY_ACTION_STOP_THE_WORLD</PythonText>
				<Message>NONE</Message>
			</Do>
		</Action>
		<Action>
			<When>OnBuilt</When>
			<If>
				<bAtWar>1</bAtWar>
			</If>
			<Do>
				<Message>TXT_KEY_MISC_WORLD_STOPPED_AT_WAR</Message>
			</Do>
			<bHidden>1</bHidden>
			<iAIValue>100</iAIValue>
		</Action>
	</Actions>
</ProjectInfo>
```

### offerReligionErasure (erase a religion from the world)

Added in v3 (`CvHookReligion.py`). A player who captures a holy city can erase its religion from the world. A human player chooses in a popup, and the AI always does it.

```xml
<PyOnCityAcquired>bConquest and offerReligionErasure(pPlayer, pCity, 10, 1, -3)</PyOnCityAcquired>
```

- **What is lost:** the religion in every city and its holy city, its temples, monasteries, cathedrals and shrine (the `ReligionType` of the buildings), and its missionaries. An Apostolic Palace of the religion is lost too. The other world wonders stay. The religion can never be founded again.
- **What the player gets:** `iGoldPerBuilding` gold for each building destroyed (it depends on the game speed).
- **Civilizations with this state religion:** they lose it and have `iAnarchyTurns` turns of anarchy. Their attitude to the player changes by `iAttitude` for good.
- `eraseHolyCityReligions` erases the religions of a holy city at any time. In `PyOnBuilt` of a project with [`bPrereqHolyCity`](improvement-civic.md) it makes a project that erases the religion of a holy city you already own.
- To erase one religion, use `eraseReligion(pPlayer, eReligion, iGoldPerBuilding, iAnarchyTurns, iAttitude)`.
- The text of the trait does not show this, so write it in the `Help` of the trait.

## Great people by the calendar

### chooseGreatPeopleByCalendar(pPlayer, eTrait, szTech, iCycleYears, iCycleEndYear, szTechTrait)

- A function for `PyOnBeginTurn` (in `CvHookCalendar.py`). If the team has `szTech` (`None` for always), each time a cycle of the calendar ends one great person is chosen and appears in the capital. `szTechTrait` is optional.
- A cycle is `iCycleYears` years; one ends in the year `iCycleEndYear`, and others end every `iCycleYears` years before and after it. (The hook is called before the turn advances, so it counts the boundaries between the year of the next turn and the year of this turn. The calendar differs for each game speed, so no speed adjustment is needed.) It returns the number of cycles that ended in the turn (0 otherwise), so you can join it with `and`.
- The candidates are the unit classes whose default unit can settle in a city as a great person (it has `GreatPeoples`: in the base game the prophet, artist, scientist, merchant, engineer, great general and great spy) and for which the civilization has a unit (a unique unit is used). A person that was chosen is not offered again until all have been chosen, and then all are available again.
- A human player chooses in a popup (it cannot be closed with Esc; the buttons show the name and icon of the unit). The choice is sent to all computers as a mod net message and the unit appears on every computer, so multiplayer stays in step. An AI chooses at random.
- If there is no capital, or the game is loaded before the choice is made (the popup is not saved), the choice stays pending and the popup is shown again at the start of the next turn. If two or more are pending, the next popup comes after each choice. When a choice is offered the player gets a message with the location of the capital and the sound of a great person.
- `szTechTrait` (optional): if the team has `szTech`, this trait is given for good (`gainTrait`), at the start of the turn after the technology was gained. If you give it a trait that has `bLongCountCalendar`, the calendar changes with the same technology that unlocks the great people (the name of the technology is written in one place).
- The text of the hook is not shown automatically; write it in the `Help`.

```xml
<PyOnBeginTurn>chooseGreatPeopleByCalendar(pPlayer, eTrait, 'TECH_WRITING', 394, 2012, 'TRAIT_EXAMPLE_LONG_COUNT')</PyOnBeginTurn>
```

### TraitInfo/bLongCountCalendar

- Value: boolean.
- Shows the date at the top right of the screen, for this player, as the Maya Long Count (for example `Long Count 13.0.0.0.0`: baktun.katun.tun.winal.kin) instead of the year.
- The date 21 December 2012 is 13.0.0.0.0 (the GMT correlation). The days are counted from the month of the turn (one month is 365.2425 / 12 days). Before the base date of 11 August 3114 BC the previous cycle (which also ends at 13.0.0.0.0) is used. The calendar of the game goes down to months only, so the last two digits are approximate. If the calendar is in turns (`CALENDAR_TURNS`), it does not change.
- If you put the cursor on the date, the date of the game's calendar ("3760 BC") is shown. Dates in the event log, the replay, the names of saves and the victory screen stay as calendar years.
- It is a separate tag from `chooseGreatPeopleByCalendar`; you can use either alone.
- Python: `CyPlayer.isLongCountCalendar()`, `CvTraitInfo.isLongCountCalendar()`.

## Treaty zones

Functions in `CvHookTreaty.py` for a treaty that divides the world into two halves (like the Treaty of Tordesillas). The game does not show the effect of these in the text of the trait.

| Function | Where | Meaning |
|---|---|---|
| `chooseTreatyZone(pPlayer, eTrait)` | Once, for example in `PyOnProjectBuilt` | Fixes the x of the present capital as a line, and chooses the west half or the east half of the map as the zone of the player. A human chooses in a popup, an AI takes the side with more land tiles (the west if equal). All players get a message. The line does not move if the capital moves. On a map that wraps east-west, the column of the line and the opposite column of the globe are in both halves, and the rest is divided in half. On a map that does not wrap, the line divides the map (not evenly). The state is kept in the counter of the trait. If the game is loaded while the choice is pending, `treatyZoneTurn` asks again in the next turn. |
| `treatyZoneTurn(pPlayer, eTrait, iGoldPerCity, szSource)` | `PyOnBeginTurn` | Gold `iGoldPerCity` for each city of another player (barbarians excluded) in the zone. In a turn when gold comes, a message "Got [gold]N from (name of `szSource`)" is shown (`szSource` is a type name such as `'PROJECT_TORDESILLAS'`, and its prefix tells a project, building, trait, civic or technology; the trait itself if omitted). Cities count by their state now, whoever founded them, even if they changed hands by conquest or gift. Returns the number of cities. |
| `offerTreatyTerms(pPlayer, eTrait, pCity, iGold, 'BUILDINGCLASS_X')` | `PyOnOtherCityFounded` | When another player (not barbarians or the same team) founds a city in the zone, the founder chooses one: pay `iGold` gold (only if it has that much), give one technology at random that the founder's team has and the trait owner's team does not (from those that can be researched now, if any), or the city gets a building of that class (the default building). A human chooses in a popup, an AI at random. Both get a message. If the game is loaded before the popup is answered, the terms are lost (it is not shown again). |

- **Colors:** while you have a unit that can found a city selected, such as a settler, the visible land tiles of the zone are painted with the main color of the owner of the zone. It is drawn on a layer that the game erases, so it disappears when you deselect the unit. It works for the traits that have `treatyZoneTurn` in `PyOnBeginTurn`.

```xml
<PyOnProjectBuilt>chooseTreatyZone(pPlayer, eTrait)</PyOnProjectBuilt>
<PyOnBeginTurn>treatyZoneTurn(pPlayer, eTrait, 2, 'PROJECT_TORDESILLAS')</PyOnBeginTurn>
<PyOnOtherCityFounded>offerTreatyTerms(pPlayer, eTrait, pCity, 100, 'BUILDINGCLASS_WALLS')</PyOnOtherCityFounded>
```

## TraitInfo/ConditionalFreeTraits

- Value: a list of `<ConditionalFreeTrait>`, as many as you like.
- While the player has the trait, each item gives its trait when the conditions are met. Each item has `TraitType` (the trait that is given) and conditions, all optional; the trait is given when **all the conditions written** are met.
- A given trait may have `ConditionalFreeTraits` too (it is repeated until nothing changes). But a loop (A gives B and B gives A; through other traits; or a trait giving itself) makes the traits keep each other once gained, even when the condition stops (`tools\check_refs.ps1` warns about it).
- For an existing saved game, the trait is given at the start of the next turn.

**Conditions**

| Tag | Meaning |
|---|---|
| `bAtWar` | At war with anyone except barbarians and minor civilizations (for the team). |
| `bAtPeace` | Not at war. |
| `bDefensiveWar` | At war with a team (not barbarians or minor civilizations) that declared war on the player's team. |
| `bOutmatched` (v3) | The military power of all the civilizations at war with the player's team, taken together, is above the power of the team with its vassals (the power of the game information screen; barbarians and minor civilizations are not counted). It can take effect up to one turn late. |
| `bInvaded` (v3) | A land unit that can fight, of a civilization at war with the player's team, stands on a land tile of the team's territory (units on ships, barbarians and minor civilizations are not counted). It can take effect up to one turn late. |
| `StateReligion` | That religion is the state religion. |
| `bNoStateReligion` | No state religion. |
| `EraMin`, `EraMax` | The player's present era is in the range. |
| `PrereqCivic` | The civic is adopted. |
| `bFavoriteCivic` | The civic that `FavoriteCivic` of the leader names is adopted (a civic that replaces it by `ReplacedCivic` counts too). It is decided by the leader of the player, not by the AI personality, so it does not change with the option of random personalities. It goes when the civic is dropped. The text also shows the name of the leader's civic if the reader has the trait. The civics screen makes the name of that civic yellow and shows a line in the help. It does not look at the other conditions of the same item. |
| `iMinUnitsKilled` | The total of enemy units the player has killed in the whole game is at least N (barbarians and animals count; the unit counts for the player who killed it; each unit on a transport counts; captures do not count). |
| `iMinCitiesConquered` | The total of cities taken is at least N (counted by conquest: recaptures and razed cities count; cultural flips and trades do not; if a liberation returns a city to its first owner it counts for the receiver). |
| `PrereqTech` | The team has the technology (for a trait that wakes with a technology). |
| `bGoldenAge`, `bNoGoldenAge` | In a golden age / not in one. |
| `bAnarchy`, `bNoAnarchy` | In anarchy / not in anarchy. |
| `iMinCities`, `iMaxCities` | The number of cities is at least / at most N (0 is no limit). |
| `PrereqBonus` | The player can use that resource (in the capital's trade network; the same count as the trade screen). It is updated only at the start of a turn, so it can be 1 turn late. |
| `PrereqBuildingClass` | The player has a building of that class in any city (obsolete ones count). Updated when it is completed by production and when a city is gained or destroyed; free buildings, events and buildings that Python placed are seen at the start of the turn. |
| `bVassal`, `bHasVassal` | The team is a vassal / has a vassal. A human player becomes a vassal only with `bHumanCanBeVassal` (see `trait-diplomacy.md`). |
| `iMinScoreRank` | The rank of the score is N or lower (1 is the top). Updated only at the start of the turn. |
| `PrereqAndTraits` (v4) | The player has all of these traits (`TraitType`). |
| `PyCondition` | A Python expression (names `pPlayer` and `eTrait`, the trait that is given), evaluated last, when all the other conditions hold; if it is true the item is met. It must not change the game. It is evaluated again at the times listed below, so a condition on gold or population shows in the next turn. |
| `PyConditionText` | The text key of the condition in the help (omitted: "special condition"). |

- **Records:** the two totals never go down, so a trait that has only these two conditions is never lost once gained (a trait that grows). The trait is given the moment the condition is met, and only the player gets a message.
- **When the conditions are checked again:** when a war starts or ends, when the records go up, when the state religion changes, when the era changes, when a civic changes, when a golden age or anarchy starts or ends, when cities are founded, gained or destroyed, when a technology is gained, when a vassal changes, when a trait with `ConditionalFreeTraits` is gained or lost, at the start of the game (before `PyOnGameStart`) and at the start of each turn (before `PyOnBeginTurn`; changes through other routes show here). If a trait changes its own condition (for example a trait given by the number of cities that changes the number of cities), it can switch on and off, but it is checked only at those times, so it does not go on forever.
- **Text:** the trait shows a line like "Gains the Aggressive trait (at war)" with the traits, religions and civics as links. The conditions of the records, the number of cities and the score rank also show the present value if the reader has the trait. A building is shown by the name of the default building of the class. An item with `PrereqCivic` is also shown in the text of that civic ("If you have X you get Y (at peace)"; also in the text of the civic that replaces it; in the game only for the traits of the player, in the Civilopedia all of them).
- Python: `CyPlayer.getConditionalTraitCount(eTrait)`, `updateConditionalTraits()`, `getNumUnitsKilled()`, `getNumCitiesConquered()`, `CvTraitInfo.getNumConditionalFreeTraits()`, `getConditionalFreeTraitType(i)`.

```xml
<ConditionalFreeTraits>
	<ConditionalFreeTrait>
		<TraitType>TRAIT_AGGRESSIVE</TraitType>
		<bAtWar>1</bAtWar>
	</ConditionalFreeTrait>
	<ConditionalFreeTrait>
		<TraitType>TRAIT_EXAMPLE_VETERAN</TraitType>
		<iMinUnitsKilled>50</iMinUnitsKilled>
	</ConditionalFreeTrait>
	<ConditionalFreeTrait>
		<TraitType>TRAIT_EXAMPLE_RICH</TraitType>
		<bNoAnarchy>1</bNoAnarchy>
		<PyCondition>pPlayer.getGold() &gt;= 200</PyCondition>
	</ConditionalFreeTrait>
</ConditionalFreeTraits>
```

## Adding a hook to the DLL

If you change the DLL and want a new hook: add one line at the end of `TRAIT_PYHOOK_LIST` in `CvEnums.h`; add one line to `HOOK_ARGUMENTS` in `CvTraitInterface.py` (the names of the arguments after `pPlayer` and `eTrait`); add the `ElementType` and the `element` of `TraitInfo` in `CIV4CivilizationsSchema.xml`; and call `CvPlayer::doTraitPythonHook(eHook)` (or `doTraitPythonHook(eHook, CvTraitHookArgs().addCity(pCity).addInt(eX))`, with the arguments in order: a city, a unit, a position on the map or an integer) where the event happens. The loading and the table of names grow by themselves. Add also one line to `g_aActionEvents` in `CvActions.cpp` (and its text), so that `Actions` can use the event.

For a hook of units and promotions, add it to `UNIT_EVENT_LIST` in `CvUnitEvents.h`; for buildings, techs, civics, religions, corporations, projects and improvements, to `g_asz...EventTags` in `CvInfoEvents.cpp` (see [actions.md](actions.md#adding-to-the-dll)). For a hook of another info, add one line to `INFO_HOOKS` in `CvHookErrors.py` (the module, the info, the tag and the names) and evaluate the expression with `evalHook`.
