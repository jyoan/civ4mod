# Python functions that set the mechanisms going

The tags of this mod set its mechanisms going by themselves. The functions in this chapter do the same from Python, so a hook can start a mechanism at a moment that no tag offers: the labyrinth on a tile, an excommunication or a crusade without a vote, a unit that changes sides, a trait taken from another leader, a war of independence, the edges of the map.

You call them from a Python hook of a trait ([trait-hooks.md](trait-hooks.md)), of a building, promotion, technology, civic or unit, from the `PyResult` of a spell ([spell.md](spell.md)), from the `PythonCallback` of a random event, or from `CvEventManager.py`. The functions that read the state of a mechanism (`get...`, `is...`, `can...`) are listed with the tags in the other chapters.

## Where to call them

- **They change the state of the game.** Call them only from code that runs on every computer in the same order: the hooks, the spells, the callbacks of the events, and the events of `CvEventManager.py` that every computer gets (`onBeginPlayerTurn`, `onCityBuilt` and the like).
- **Never from a screen.** The Python of a screen, a popup, a button of the interface or `onUpdate` runs only on the computer of one player. If it changes the game, the multiplayer game goes out of sync. For a choice of a human player, send the choice with `CyMessageControl().sendModNetMessage(iData1, iData2, iData3, iData4, iData5)` from the screen, and call the function in `CvEventManager.onModNetMessage`, which runs on every computer. The mod uses some negative numbers as `iData1` (they are listed at the top of `CvHookCalendar.py`); choose other numbers.
- **Random numbers** in your code must be `CyGame().getSorenRandNum(iNum, "reason")`. The functions below use it themselves.
- **Numbers, not names.** The arguments are the numbers of Infos and players: `gc.getInfoTypeForString('VOTE_EXCOMMUNICATE')`, `pPlayer.getID()`, `CardinalDirectionTypes.CARDINALDIRECTION_NORTH`. A number out of range does nothing; a function that returns something then returns `False`, 0 or a `None` object (`isNone()`).
- **The help is not written automatically.** Write what your hook does in the `Help` of the trait (or of the other Info).

The common functions of `CvHookUtils.py` (`createPartisans`, `raiseLabyrinth`, `gainTrait` and the others in [trait-hooks.md](trait-hooks.md)) are built on these functions and take the names of the types as text. Use one of them when it fits.

## Traits

| Function | What it does |
|---|---|
| `CyPlayer.changeFreeTraitCount(eTrait, iChange)` | Gives (+1) or takes (-1) a trait. See "Giving and taking traits during the game" in [misc.md](misc.md). |
| `CyPlayer.changeLeader(eLeader)` (v3) | A new leader, as with `LeaderType` in [actions.md](actions.md). |
| `CyPlayer.setTraitTurns(eTrait, iTurns)` | The player has the trait for `iTurns` turns; 0 ends it ([trait-hooks.md](trait-hooks.md)). |
| `CyPlayer.setTraitCounter(eTrait, iValue)`, `changeTraitCounter(eTrait, iChange)` | The counter of a trait ([trait-hooks.md](trait-hooks.md)). |
| `CyPlayer.updateConditionalTraits()` | Checks the conditions of `ConditionalFreeTraits` now, and not only at the start of the turn. |
| `CyPlayer.gainBasicTraitsOf(eFrom, bAll, szMessageKey)` | The player gains, for good, basic traits (`bBasicTrait`) of the leader and the civilization of `eFrom` that it does not have yet: one at random (`bAll` false) or all of them (`bAll` true). These are the traits that `eFrom` started with, not the ones it gained in the game. This is what the tags of `TraitGain` do. For each trait the player gets the message `szMessageKey` (`%s1` the leader of `eFrom`, `%s2` the trait); the keys of the mod are `TXT_KEY_MISC_TRAIT_GAINED_BY_CAPITAL`, `TXT_KEY_MISC_TRAIT_GAINED_BY_ELIMINATION` and `TXT_KEY_MISC_TRAIT_GAINED_BY_FRIENDLY`. Nothing happens if there is no such trait. |

## Walls of the labyrinth

A wall stands on an edge of a tile. It stops the units of the teams at war with the owner of the tile, as the walls of `raiseLabyrinth` ([trait-hooks.md](trait-hooks.md)) do. The walls are drawn as the Great Wall or as lines on the edges ([labyrinth-walls.md](labyrinth-walls.md)).

| Function | What it does |
|---|---|
| `CyPlayer.makeLabyrinth(iOpenPercent, iGateEdges)` | Builds a labyrinth on the land of the player now (what `raiseLabyrinth` does when war is declared). Returns `False` and does nothing if the land has walls already. |
| `CyPlayer.hasLabyrinth()` | True if a tile of the player has a wall. |
| `CyPlayer.clearLabyrinth()` | Removes the labyrinth walls of all the tiles of the player. The walls of `Borders/Wall` (a tag of the traits) stay. |
| `CyPlot.getOutpostPlayer()` | The civilization that claims the tile with an improvement with `bClaimsPlot`, -1 for none. |
| `CyPlot.getLabyrinthWalls()` | The walls of the tile as bits: north 1, east 2, south 4, west 8 (`1 << CardinalDirectionTypes`). |
| `CyPlot.isLabyrinthWall(eEdge)` | True if the tile has a wall on that edge. |
| `CyPlot.setLabyrinthWall(eEdge, bValue)` | Puts (`True`) or removes (`False`) the wall on that edge of the tile. |
| `CyPlot.clearLabyrinthWalls()` | Removes all the walls of the tile. |

- **An edge has two sides.** An edge is closed when either tile next to it has the wall (the tile on the other side has it on the opposite edge). To open an edge, remove the wall from both tiles.
- **A wall works only on a tile with an owner**, against the units of the teams at war with that owner. On a tile without an owner, or in peace, it stays but stops nothing.
- **The walls go away** when the tile changes owner, and all the walls of a player go when its team makes peace and is at war with no civilization (barbarians and minor civilizations not counted). This is also true for walls you put with these functions.

## Resolutions of the Apostolic Palace

| Function | What it does |
|---|---|
| `CyPlayer.excommunicate(eVote, eVoteSource)` | The player is excommunicated as if the resolution `eVote` of the vote source `eVoteSource` had passed: the values of `Excommunication` of the vote (anarchy, stopping the trade with the voting members, unhappiness, attitude and its decay, [trait-diplomacy.md](trait-diplomacy.md)). The religion is the religion of the vote source; when it has none (the Apostolic Palace is not built), it is the state religion of the player. With neither, only the anarchy and the stop of the trade happen. A vote without `Excommunication` does nothing. The player gets a message. |
| `CyPlayer.liftExcommunication()` | Ends the excommunication of the player at once: the unhappiness, the attitude, the ban on new deals and the lost votes go. An anarchy that has begun goes on, and the deals that were canceled do not come back. The player gets a message. Returns `False` if the player is not excommunicated. |
| `CyPlayer.startCrusade(eVote, eLeader, eVoteSource, eReligion, bAtWar, bDeclareWar, iTurns, bCheckCooldown, szMessageKey)` | Starts a crusade against the player without a vote. Its effects are those of `Crusade` of the resolution `eVote` (turns, no peace, promotion, `CrusaderTraits`, `TargetTraits`, attitude, cooldown, `bEndOnConversion`, [trait-diplomacy.md](trait-diplomacy.md)). The resolution does not have to be one that a vote source can choose: a resolution with empty `DiploVotes` is never proposed and can still be used here. See below. |
| `CyPlayer.endCrusade()` | Ends the crusade against the player now, as when its turns run out (the promotion and the traits of the crusade are taken away and the cooldown starts). Nothing if there is no crusade against it (`getCrusadeVote()` is -1). |

**`startCrusade`, the arguments:**

- **The candidates** are `eLeader` (a player), the voting members of `eVoteSource`, the civilizations whose state religion is `eReligion`, and, with `bAtWar` true, the civilizations at war with the player. Give -1 (or false) to leave one out. The team of the player never joins.
- With `bDeclareWar` true, each candidate declares war on the player if it can. With `bSecretaryGeneralNoWar` in the resolution, the team of the Secretary General of `eVoteSource` does not. The candidates at war with the player are the members of the crusade. The crusade begins even with no member (then only the player gets the traits of `TargetTraits`).
- **The religion of the crusade** (for `bEndOnConversion`) is `eReligion`, or the religion of `eVoteSource` when it is -1. `getCrusadeReligion()` reads it.
- `iTurns` -1 means `iTurns` of the resolution. Both are multiplied by the percent of the game speed. With 0 the candidates only declare war and the function returns `False`.
- With `bCheckCooldown` true, nothing happens while the cooldown of an earlier crusade against the player runs. A crusade already against the player ends first.
- The message `szMessageKey` (`%s1` the civilization of the player) goes to the player and the members; an empty text means `TXT_KEY_MISC_CRUSADE_BEGINS`.
- Returns `True` if the crusade began. The common function `startCrusade` of `CvHookUtils.py` takes names instead ([trait-hooks.md](trait-hooks.md)).

## Lending units

| Function | What it does |
|---|---|
| `CyPlayer.lendLease(eTarget, iUnitID)` | Sends the unit `iUnitID` and the units of its group to `eTarget`, as the action button "Lend-Lease" does after the choice in the popup: the same conditions, research, gold and attitude of `LendLease` ([trait-diplomacy.md](trait-diplomacy.md)). Nothing if the player has no `bLendLease`, if `canLendLeaseTo(eTarget)` is false, or if the unit cannot be sent (it must be in a city of the player). Check with `pPlayer.getUnit(iUnitID).isNone()` afterwards whether it was sent. |

## Attitude

| Function | What it does |
|---|---|
| `CyPlayer.changeLiberationAttitude(ePlayer, iChange)` | Changes the attitude of this player (an AI) toward `ePlayer` by `iChange`. It is the value that `Liberation/iAttitudeChange` adds, shown in the line "You liberated our cities" of the attitude help. It is saved and does not decay. `getLiberationAttitude(ePlayer)` reads it. |

## Units

| Function | What it does |
|---|---|
| `CyUnit.joinPlayer(ePlayer)` | The unit becomes a unit of `ePlayer` on the same tile, as the barbarians that join with `Barbarian/bUnitsJoin`. It keeps its experience, level, promotions, damage, moves used and name (as when a unit is upgraded), and gets the free promotions of its new owner. `PyOnCreated` and `PyOnDeath` of the unit are not called. Not for a unit that is being killed, is on a transport or carries units, nor to its own owner or a dead player. Returns the new unit, or a `None` object when nothing happened. The old unit is gone afterwards: use the returned one. |
| `CyUnit.turnTo(eDirection)` (v3) | The unit looks in the direction `eDirection` (`DirectionTypes`) and uses all its movement points. The direction matters in combat only for a unit with a `Facing` promotion ([promotion-combat.md](promotion-combat.md)). |

## Wars of independence

| Function | What it does |
|---|---|
| `CyPlayer.setIndependenceMaster(eMaster, iPeacePercent, iCityPercent, iEliminatePercent)` | `eMaster`, the master of this vassal (any vassal), becomes its master of the war of independence, as the master made by `FoundingOverlord` ([trait-diplomacy.md](trait-diplomacy.md)): any end of the vassal state starts the war of independence, and its end gives a golden age of `iPeacePercent` (peace with more war success), `iCityPercent` (peace while holding a city taken from the master) or `iEliminatePercent` (the master destroyed) percent of the normal length. -1 takes the value of the trait with `FoundingOverlord`. The values are saved. Returns `False` during a war of independence, or if `eMaster` is not the master of the player (the leader of a team that the team of the player is a vassal of). |
| `CyPlayer.declareIndependence()` | The vassal declares the war of independence now, after `setIndependenceMaster` or `FoundingOverlord` (`getIndependenceState()` 1). It does not wait for the turns that the game asks before a vassal can cancel the vassal deal. Returns `True` if the war began. |

## Edges of the map

| Function | What it does |
|---|---|
| `CyMap.setExtraWrap(bWrapX, bWrapY, bMeltIce)` | Connects the east and west edges of the map (`bWrapX`), the north and south edges (`bWrapY`), and melts all the ice of the map (`bMeltIce`), until it is called again (saved). This comes on top of the edges of the map script and of the traits: `False` does not disconnect an edge that they connect, nor bring back ice that a trait melts. The ice melts whether the edges are connected or not. When the edges change, the cities, their culture, the sight, the paths and the trade routes are brought up to date, and the human players get a message. `isExtraWrapX()`, `isExtraWrapY()` and `isExtraMeltIce()` read the values; `isWrapX()` and `isWrapY()` read the edges as they are. |

## Improvements

| Function | What it does |
|---|---|
| `CyPlot.transformImprovement()` | The improvement of the tile transforms now (`Transform` of the improvements, [improvement-civic.md](improvement-civic.md)), as when citizens have worked it for the turns needed: the new improvement, the changes of terrain, feature and shape, and the bonus absorbed by the city of the tile. The count of the turns starts again. Returns `False` and does nothing if the tile has no improvement with `Transform`. `getTransformTurnsLeft()` and `CyGame().getImprovementTransformTurns(eImprovement)` read the turns. |

## Help texts of the screen (v3)

| Function | What it does |
|---|---|
| `CyGameTextMgr().getWidgetHelp(iWidget, iData1, iData2, bOption)` | Returns the text that appears with the mouse on a part of the screen. `iWidget` is the kind of the part (such as `int(WidgetTypes.WIDGET_HELP_HEALTH)`); `iData1` and `iData2` are the values that the Python of the screens gives to the part. Some parts describe the open city or the selected unit: open the city or select the unit first. |
| `CyGameTextMgr().getPlotHelp(pPlot, pCity, bAlt)` | Returns the text that appears with the mouse on the tile `pPlot` of the map (`pCity` is `None`). With `pCity`, and `None` for `pPlot`, the text of the name bar of the city. With `bAlt` `True`, the text with the Alt key held down (the odds of the selected unit). |

These two only return a text and change nothing in the game, so a screen may call them as well. They help to check from Python whether a help text is right. Give `iData1` and `iData2` only numbers that fit the widget: the functions of the game are called as they are, and a number out of range can crash it.

## Deals (v4)

| Function | What it does |
|---|---|
| `CyGame.implementDeal(eWho, eOtherWho, aTrades, aOtherTrades)` (v4) | Makes a deal now, without asking anyone: `eWho` gives `aTrades` and `eOtherWho` gives `aOtherTrades`. Both are lists of `TradeData`, and may be empty. Do not put in what a player cannot give (`CyPlayer.canTradeItem`). |

## Other functions

These are described with their tags:

| Function | Chapter |
|---|---|
| `CyCity.relocate(eDirection)` (the city moves one tile) | [improvement-civic.md](improvement-civic.md) |
| `CyCity.unsettleGreatPerson(eSpecialist)`, `hurryGreatPeople()` | [trait-economy.md](trait-economy.md) |
| `CyGame.changeForceCivicCount(eCivic, iChange)` | [improvement-civic.md](improvement-civic.md) |
| `CyPlayer.ignoreEvent(iEventTriggeredId)` | [trait-rules.md](trait-rules.md) |
| `CyPlayer.provokeWar(eTarget)` (the AI `eTarget` declares war on this player) | [trait-diplomacy.md](trait-diplomacy.md) |
| `CyUnit.cast(iSpell)`, `setHasCasted(bValue)`, `setDuration(iValue)`, `changeDuration(iChange)` | [spell.md](spell.md) |
