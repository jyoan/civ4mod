# Python functions that set the mechanisms going

The tags of this mod set its mechanisms going by themselves. The functions in this chapter do the same from Python, so a hook can start a mechanism at a moment that no tag offers: the labyrinth on a tile, an excommunication without a vote, a unit that changes sides, a trait taken from another leader.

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
| `CyPlayer.setTraitTurns(eTrait, iTurns)` | The player has the trait for `iTurns` turns; 0 ends it ([trait-hooks.md](trait-hooks.md)). |
| `CyPlayer.setTraitCounter(eTrait, iValue)`, `changeTraitCounter(eTrait, iChange)` | The counter of a trait ([trait-hooks.md](trait-hooks.md)). |
| `CyPlayer.updateConditionalTraits()` | Checks the conditions of `ConditionalFreeTraits` now, and not only at the start of the turn. |
| `CyPlayer.gainBasicTraitsOf(eFrom, bAll, szMessageKey)` | The player gains, for good, basic traits (`bBasicTrait`) of the leader and the civilization of `eFrom` that it does not have yet: one at random (`bAll` false) or all of them (`bAll` true). These are the traits that `eFrom` started with, not the ones it gained in the game. This is what the tags of `TraitGain` do. For each trait the player gets the message `szMessageKey` (`%s1` the leader of `eFrom`, `%s2` the trait); the keys of the mod are `TXT_KEY_MISC_TRAIT_GAINED_BY_CAPITAL`, `TXT_KEY_MISC_TRAIT_GAINED_BY_ELIMINATION` and `TXT_KEY_MISC_TRAIT_GAINED_BY_FRIENDLY`. Nothing happens if there is no such trait. |

## Walls of the labyrinth

A wall stands on an edge of a tile. It stops the units of the teams at war with the owner of the tile, as the walls of `raiseLabyrinth` ([trait-hooks.md](trait-hooks.md)) do. The walls are drawn as lines on the edges, or as the Great Wall ([labyrinth-walls.md](labyrinth-walls.md)).

| Function | What it does |
|---|---|
| `CyPlayer.makeLabyrinth(iOpenPercent, iGateEdges)` | Builds a labyrinth on the land of the player now (what `raiseLabyrinth` does when war is declared). Returns `False` and does nothing if the land has walls already. |
| `CyPlayer.hasLabyrinth()` | True if a tile of the player has a wall. |
| `CyPlayer.clearLabyrinth()` | Removes the walls of all the tiles of the player. |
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
| `CyPlayer.excommunicate(eVote, eVoteSource)` | The player is excommunicated as if the resolution `eVote` of the vote source `eVoteSource` had passed: the values of `Excommunication` of the vote (anarchy, stopping the trade with the voting members, unhappiness, attitude and its decay, [trait-diplomacy.md](trait-diplomacy.md)). The religion is the religion of the vote source; when it has none (the Apostolic Palace is not built), it is the state religion of the player. With neither, only the anarchy and the stop of the trade happen. A vote without `Excommunication` does nothing. |
| `CyPlayer.endCrusade()` | Ends the crusade against the player now, as when its turns run out (the promotion is taken away and the cooldown starts). Nothing if there is no crusade against it (`getCrusadeVote()` is -1). |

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

## Improvements

| Function | What it does |
|---|---|
| `CyPlot.transformImprovement()` | The improvement of the tile transforms now (`Transform` of the improvements, [improvement-civic.md](improvement-civic.md)), as when citizens have worked it for the turns needed: the new improvement, the changes of terrain, feature and shape, and the bonus absorbed by the city of the tile. The count of the turns starts again. Returns `False` and does nothing if the tile has no improvement with `Transform`. `getTransformTurnsLeft()` and `CyGame().getImprovementTransformTurns(eImprovement)` read the turns. |

## Other functions

These are described with their tags:

| Function | Chapter |
|---|---|
| `CyCity.relocate(eDirection)` (the city moves one tile) | [improvement-civic.md](improvement-civic.md) |
| `CyCity.unsettleGreatPerson(eSpecialist)`, `hurryGreatPeople()` | [trait-economy.md](trait-economy.md) |
| `CyGame.changeForceCivicCount(eCivic, iChange)` | [improvement-civic.md](improvement-civic.md) |
| `CyPlayer.ignoreEvent(iEventTriggeredId)` | [trait-rules.md](trait-rules.md) |
| `CyUnit.cast(iSpell)`, `setHasCasted(bValue)`, `setDuration(iValue)`, `changeDuration(iChange)` | [spell.md](spell.md) |
