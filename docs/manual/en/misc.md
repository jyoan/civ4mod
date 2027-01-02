# Game options, features without tags, game rules and fixes

This chapter is about the parts of the mod that do not fit in the other chapters: the game options, the AI observe mode, giving and taking traits during the game, the rules in `GlobalDefinesAlt.xml`, the weights for the AI (`iAIWeight`), the fixes to the base game, and the additions to the screens. The regions are described in `trait-territory.md`, and the tags that give or exchange basic traits (`TraitGain`) are in `trait-military.md`.

## Game options

The options are in `CIV4GameOptionInfos.xml` (`Assets\XML\GameInfo\`). They are shown on the screen where you set up the game. All four are off by default.

### GAMEOPTION_MULTIPLE_PRODUCTION (Multiple Production)

- The rules are taken from the Multiple Production Mod of denev.
- When a city completes an item, the surplus is used for the next item of the queue in the same turn, and so on.
- World wonders, team wonders, national wonders and projects are not included (otherwise you could save up production in advance). A unit that uses food is included only when the first item that was completed is not that unit.
- A surplus that stops there is carried over to the next turn. AI cities and cities with automatic production choose the next item when the queue is empty and go on.
- The limit of the carry-over is the same as in BtS (the larger of the cost of the item and the production of the turn). What is over the limit is changed into gold by `MAXED_*_GOLD_PERCENT` (the calculation of the Unofficial Patch; it works also when this option is off). Production modifiers that work for the item only are not changed into gold. When the option is on, a message shows how much production was changed into gold.
- Old saves are read with the option off.

### GAMEOPTION_ALWAYS_WAR_AI (AI War)

- The option "War" of the base game makes the teams of the humans and the AI always at war. This option makes the **teams of the AI** always at war with **each other**. Teams with a human player, the barbarians, the minor civilizations and vassals (they follow the master) are not included.
- The AI declare war when they meet. Each turn, a pair that has met and is not at war (for example, a vassal that became independent) also declares war.
- Teams that have not met are not at war (the same as the option "War").
- They cannot make peace. They cannot negotiate with an enemy they cannot make peace with, and the peace of a United Nations resolution does not work either.
- The war weariness of the AI is the same as in the option "War".
- If you choose it together with "Always Peace", "Always Peace" wins. If you choose it together with "War", everybody is always at war.
- Together with the AI observe mode (below), you can watch the wars of the AI.
- Old saves are read with the option off.

### GAMEOPTION_NO_CIV_TRAITS (No Civilization Traits), GAMEOPTION_NO_LEADER_TRAITS (No Leader Traits)

- No Civilization Traits: the civilizations do not have their traits (`Traits` of `CIV4CivilizationInfos.xml`).
- No Leader Traits: the leaders do not have the traits that are not basic traits (`bBasicTrait`). The basic traits (Aggressive, Creative and so on) stay.
- They remove the traits that a player has at the start. The traits that are gained during the game (`FreeTraits`, hooks, `TraitGain`) are not affected. A resource that only a trait can use (`BonusInfo/PrereqOrTraits`) is placed according to the same rule.
- On the screen where you choose the civilization and the leader, the list of traits (the short names and the description) is always the one of the XML and does not follow the option, because the DLL still reads the options of the previous game while this screen is open.
- A trait cannot turn them on with `forceGameOption` (the effects of the starting traits would remain).
- Old saves are read with the options off.

To add a game option of your own, add a `GameOptionInfo` to the end of the file, write the texts, and check the option in the DLL or in Python with `isOption`. If a trait should be able to turn it on with `forceGameOption`, read `trait-hooks.md`.

## AI observe mode

A mode in which you only watch the AI play. It has no tag.

- Press **Ctrl+Shift+O** during the game. A popup asks for confirmation ("Start watching the AI players? Your civilization will lose all its cities and units, and you cannot go back."), and "Yes" starts it. It is for single player only and cannot be undone.
- Your civilization loses all its cities and units, and its wars, vassal relations and deals disappear, but it **stays alive**. (If it is eliminated, as in the automatic play of BtS, the game stops accepting clicks and the mouse wheel on the map.)
- Your turn has no unit, so it waits for **Enter** (the usual end of turn). **Space** switches between continuous play and stop. The text below the end-of-turn button explains the keys.
- The observer is not a target of diplomacy or of a declaration of war. Events, the Python hooks and the `Actions` (of traits, units, promotions and so on) and the periodic ranking of the civilizations do not run for it. It is not eliminated.
- The whole map is shown, as in the debug mode, without cheats.
- When a winner is decided, the continuous play stops and the usual end screen appears.
- It is saved with the game.
- Python: `CyGame.isObserveMode()`, `startObserveMode()`, `isObserveContinuous()`, `setObserveContinuous(bool)`.

## Moving the camera with W, A, S and D

Tick **"Move the camera with W, A, S, D"** on the options screen, and the camera moves while you hold W, A, S or D. There is no tag for this.

- It is off at first. The value is stored in your profile, so you do not have to set it in every game.
- While it is on, the commands on the plain W, A, S and D keys cannot be given with those keys. Use **Enter** for the next unit, **X** for sentry, air strike, sabotage and scrubbing fallout, **V** to automate a worker, and **J** to destroy production. X, V and J also work while the option is off.
- Combinations with Ctrl, Shift or Alt (Ctrl+S to save and so on) do what they did before. The camera does not move while the city screen, another screen, a popup or a text box is open.
- The checkbox uses the slot that BtS leaves free for mods (`PLAYEROPTION_MODDER_1`). Other mods that use the same slot share its value.
- If you build on this mod and do not want the feature, set `USE_MODDERS_PLAYEROPTION_1` to 0 in `GlobalDefinesAlt.xml`.

## Turning the camera

Each press of **Ctrl+Left** or **Ctrl+Right** turns the camera by 45 degrees. Eight presses bring it back to where it was. There is no tag for this.

- In BtS, the same keys stop at 45 degrees to either side.
- The yield icons keep their place in the tile on a turned map.
- The turn is not saved. After a load, the north is at the top again.

## Giving and taking traits during the game

This is how the traits of a player change while the game is running. It is a mechanism and not a tag.

- Python: `CyPlayer.changeFreeTraitCount(eTrait, iChange)` gives (+1) or takes (-1) a trait, `getFreeTraitCount(eTrait)` returns the number of times it is given, and `hasBaseTrait(eTrait)` asks only for the trait of the leader and the civilization. `hasTrait(eTrait)` is true when the player has the trait from the leader or the civilization, or when it is given one time or more.
- It is a count. If a trait is given from two places and one of them takes it away, the trait stays. If you give a trait that the player already has from the leader or the civilization, it does not work twice.
- When a trait is gained or lost, the effects that are added once at the start of the game are added or removed (the same as for the starting traits), and the values that are saved because of the traits are calculated again: the maximum of the anarchy turns, the thresholds of the financial trait and similar, the effect of the buildings that ignore obsolescence, the radius of the cities, the yield of the tiles in the territory, and the trade network when `FeatureEffects/Routes` is used. The other effects of traits are added up each time they are used, so they change at once.
- The promotions of a trait (`FreePromotions`, `FreePromotionSets`) are given only to units that are produced afterwards. The units that already exist do not get them and do not lose them.
- Because it changes the state of the game, call it in the same way on all computers (for example from the `PyResult` of a spell or from a hook of a trait). Do not call it from the Python of a screen.
- The traits that are given by a civic, a building or a technology (`FreeTraits`) and by conditions (`ConditionalFreeTraits`) also use this mechanism. See `improvement-civic.md` and `trait-hooks.md`.

The tags that give the basic traits of other leaders are in `trait-military.md`:

| Tag | When | How many | Lost again? |
|---|---|---|---|
| `TraitGain/bOnCapitalCapture` | The player captures the capital of an enemy in a war. | One (random). | No. |
| `TraitGain/bOnElimination` | The player eliminates a civilization (captures its last city). | All. | No. |
| `TraitGain/OnFriendly` (`bAll`) | The leader of an AI becomes friendly (once for each player). | One (random), or all with `bAll` 1. | No. |
| `TraitGain/RandomBasic` (`iTurns`, `iCount`) | Every `iTurns` turns (it changes with the game speed). | `iCount` (random). | Yes, at the next change. |

## Rules of the game (GlobalDefinesAlt.xml)

The mod puts the following values in `Assets\XML\GlobalDefinesAlt.xml`. Write a value of the same name there to change it.

| Define | Default | Meaning |
|---|---|---|
| `RIVER_CROSSING_MOVE_COST` | 0 | Extra moves that a land unit pays to cross a river (0 is the same as BtS). It is added to the cost of the terrain, and a unit never pays more than all its moves, so a large value ends the move when the unit crosses a river (a unit with 1 move stops after one tile anyway, so nothing changes for it). The pathfinding uses the same function, so the AI avoids rivers too. Not paid by: units that ignore the combat penalty of rivers (amphibious units), units that ignore the cost of terrain, and a move on a road with Bridge Building (the cost of the road comes first). |
| `REGION_MIN_LAND_PLOTS` | 10 | A region with fewer land tiles than this joins the nearest large region (`trait-territory.md`). The regions are computed when the game starts, so changing it in the middle of a game changes nothing. |
| `REGION_DISTANT_PERCENT` | 30 | A tile whose distance from the capital is at least this % of the largest distance of the map is "distant from the capital". It is also used for the "distant cities" of `Regions/iDistantTradeRouteModifier` (the distance between the two cities of the trade route). |
| `NUM_CORPORATION_PREREQ_BONUSES` | 6 | The number of resources a corporation can need (BtS: 5). See `corporation.md`. |

## The weights for the AI (iAIWeight)

`iAIWeight` (int) is added to the value of the Info when the AI chooses (a negative number makes it smaller). In BtS only the technologies, units, civics and buildings have it. In this mod the following Infos have it too (v3). It is always the last element of the Info.

| Tag | Where it is used | The usual size of the values |
|---|---|---|
| `PromotionInfo/iAIWeight` | When a promotion is chosen. | 10 to 50 |
| `ImprovementInfo/iAIWeight` | When a worker chooses the improvement of a tile of a city. It also works for the automated workers of a human player. | 100 to 300, and 1,000 or more for an improvement that connects a resource |
| `ProjectInfo/iAIWeight` | When a project is chosen. | 10 to 100 |
| `ReligionInfo/iAIWeight` | When the state religion is chosen, only while the religion is in a city of the player. | The number of cities of the world with the religion plus the population of your cities with it, and 1.5 times that or more with the holy city |
| `CorporationInfo/iAIWeight` | When the AI compares the corporations for a city, and where it sends the executives. | 30,000 for each food or production per turn, 18,000 for each gold or research |

- The AI does not count the effects that are written with `Actions` or with Python hooks. Make up for them with this number. To add a value only under a condition, use `iAIValue` of the `Actions` (see "The value for the AI" in [actions.md](actions.md)).
- For an improvement that grows (from a cottage to a town), only the value of the last stage (the town) is used, the same as in `ImprovementWeightModifiers` of the leaders.
- It is not shown in the help text.
- Python: `getAIWeight()` of each Info.

## Fixes to the base game

### The Unofficial Patch

The mod includes the **Unofficial 3.19 Patch 1.6** by jdog5000 (<https://forums.civfanatics.com/resources/unofficial-3-19-patch-sources.12820/>). The list of the changes is in `unofficial patch list.txt` of the files of the patch. What is not included:

- The parts for the Japanese edition (`CYBERFRONT`: the form of the date and the table of characters of the font), because the patch is based on the English edition.
- The automatic play of jdog5000 (`AI_AUTO_PLAY_MOD`), and the switch of the profiling (`PROFILE_FUNC`).
- The new override of `TXT_KEY_BUILDING_REQUIRES_NUM_SPECIAL_BUILDINGS`: the Japanese text is kept.

The fixes of the XML (the sounds of the buildings, the events, the missile cruiser and the stealth destroyer, the name of the ship of the line, the sound of the units) and of Python (`CvAdvisorUtils.py`, `Screens\CvDomesticAdvisor.py`, `EntryPoints\CvRandomEventInterface.py`, `CvMapGeneratorUtil.py`, `pyHelper\Popup.py`) are also included. Each of them is the difference of the patch applied to the files of the Japanese edition. The texts that the patch adds have a Japanese translation. The text of the flag shows "Unofficial 3.19 Patch v1.60".

Where the patch and the changes of this mod meet:

- The gold from the surplus of production: the calculation of the patch is used whether the option Multiple Production is on or not, and the message is shown only when it is on.
- `TerrainImpassables` of a unit: BtS did not check them on a tile with a feature, and the patch always checks them. `Movement/ImpassablePlotPassages` of promotions follows the patch.

### Shorter turns of the AI (FastBtS)

The turns of the AI take less time. The mod includes the improvements of **FastBtS(Mikado_ex)**, with the permission of Mikado_ex and changed for the rules of this mod. Many thanks! What happens in the game does not change (the same save gives the same result).

- Included: the AI goes on without waiting for the next update of the screen; less work to find a path, to judge the danger of a tile, to find the upgrades of a unit and to read the values of `GlobalDefines`; a wrong name in a list of the XML no longer overwrites memory (it is skipped, with a line in `xml.log`); only one random number in each statement. Mikado_ex wrote the repeated update, the upgrades and the index of the enemy units after the description of the Sloptimized SDK (<https://github.com/cmdupuis3/beyond-the-sword-sdk>).
- Not included: counting units of the same kind together in the path finder, because the tags of this mod change the rules of movement for single units.
- From this mod: the effects of traits are looked up in the traits of the player only, not in all traits.
- The source is `CvSpeed.cpp`. If you move it to your own mod, please name FastBtS(Mikado_ex) too.

### Other fixes of this mod

- **The second pass of modular loading (`ModularLoading`).** For the Infos that are read in two passes (technologies, promotions, improvements, projects, civilizations, events), the second pass gave the entries of a module file to the Infos from the start of the main file. For example, adding improvements in a module took away the upgrades and the pillage results of the first improvements. Now an entry is matched by its `Type`.
- **Upgrade price.** If the discounts add up to more than 100%, the price of an upgrade became negative and the upgrade gave gold. The price is never below 0.
- **Promotions and the withdrawal limit.** A promotion cannot be chosen when the withdrawal chance of the unit plus that of the promotion is over `MAX_WITHDRAWAL_PROBABILITY` (90). The same is true for the interception and the evasion. When a unit was already over the limit, **all** the promotions could not be chosen, even those that do not raise the chance and the great general. BtS never goes over the limit, but this mod can, with promotions that are gained without a choice (the promotion sets of traits, `CombatPromotions/Victory` and `Apply`); the withdrawal chance is cut at the limit. Now the limit stops a promotion only when the promotion raises that value (more than 0).
- **Revolution to a civic that cannot be adopted.** The popup "Adopt X?" that appears when a technology is learned did not check whether the civic can be adopted. A civic that `DisableTraits` or `PrereqOrTraits` forbids started an anarchy and was then changed back. Now a revolution to a civic that cannot be adopted is not possible, and the popup is not shown.
- **Tribute of resources from a human vassal.** The AI master asked for a resource that has no trade network between the two players, or that is obsolete. For an AI vassal this did no harm, but for a human vassal (`bHumanCanBeVassal`) the demand could not be fulfilled, and refusing it meant war with the master. Now the AI asks only for a resource that can be given.
- **Partisans** (`EVENTTRIGGER_PARTISANS`). In BtS the conditions of the population and of the culture were always true, so partisans came from a city with population 1, and from a tile without culture. Choice 1 (around the city) could be chosen when no unit could be placed, and it could place units next to a city (this mod allows `iMinCityRangeChange`). Now only a city of population 2 or more starts it, choice 2 (in the capital) also needs culture, and the check and the placement of choice 1 use the same tiles (the tiles around the city that have a visible enemy unit, are not water, are passable and have no city). If the capital cannot draft any unit, neither choice can be chosen. The Python error in the text when there is no capital is also fixed.
- **The civic of an event trigger.** `EventTriggerInfo/Civic` counts a civic that was replaced by `ReplacedCivic` as adopted. Before, only the expiry of a quest counted it and the start of the event did not (a civilization that replaced Emancipation never got partisans).
- **Techs that nobody can research (`bDisable`).** When a game started in a later era, BtS gave everyone the techs of the earlier eras, even those with `bDisable`. The barbarians also got such a tech when other civilizations had it. Now neither happens (giving all the techs of an era in the WorldBuilder leaves them out too). A tech named in `FreeTechs` of the difficulty, the civilization or a trait is given even with `bDisable`.
- **The commerce of a lost city.** When a player lost a city (by conquest, a trade, razing or a culture flip), the fixed commerce that the civilization gives each city (for example `CommerceChanges` of a trait) stayed in the income of the old owner. In BtS this is only the culture of Creative, so gold, research and espionage were not affected. Now all the commerce of a lost city leaves the income. What is already left over in a saved game of v1.0 is not repaired.
- **Unhealthiness added to buildings.** The unhealthiness that civics, traits, events, techs and the population add to a building (negative values of `BuildingHealthChanges`, `iHealthPercentPerPopulation` and the like) was counted twice in the total of the city, while the breakdown on the city screen showed it once. An effect that removes the unhealthiness of buildings (`bBuildingOnlyHealthy`, for example the Recycling Center) still left it once. Now it is counted once, and `bBuildingOnlyHealthy` removes all of it. BtS has no such negative values in its data, so the numbers of the original game do not change.
- **The name of the executive of Sid's Sushi.** In the Japanese edition the key of the unit class was `CHANGED_TXT_KEY_UNIT_EXECUTIVE_2`, which has no text, so places that show the name of the class (for example the description of `FreePromotionSets`) showed "CHANGED TXT KEY UNIT EXECUTIVE 2". The copy in this mod uses `TXT_KEY_UNIT_EXECUTIVE_2`.
- **A turn of the AI that never ends.** A unit of the AI that joins friends nearby did not check whether a visible enemy stood on the same tile as the friend (`CvUnitAI::AI_groupMergeRange`). It cannot go there without an attack, so it tried the move again and again, and the turn of the AI did not end. Such friends are no longer chosen, as in the other functions of BtS for joining. A friend and a visible enemy are normally never on one tile, so this is very rare. Mikado_ex told us about it.
- **The event of the immigrants** (`EVENTTRIGGER_IMMIGRANTS`). The Python function for its condition returned no value when the condition was met, so it was undefined whether the event could come. Now it can come when the condition is met.

## Additions to the screens

- **Yield breakdown of the city screen.** The text of production, the commerce breakdown and the text of the population bar (food) show, under the "base" value, a subtotal for each source: tiles (the tiles that work, including the city center), specialists (the yield of specialists and free specialists, and what civics and traits add), buildings (the yield of buildings, increases and decreases by events, and the part that depends on the number of world wonders), trade routes and corporations. A subtotal of 0 is not shown (tiles are always shown). They add up to the base value. A line "other" is shown only when something does not match (for example, a value that Python changed directly). For food, the text also shows the food after the modifiers, the food eaten by the population (population x 2), the food eaten because of unhealthiness, and the surplus (0 during disorder, and 0 or less while food is turned into production). This only shows information and does not change the state of the game.
- **The "Region" layer of the globe view.** It is the sixth button in the row of the globe view (it uses the style of the strategy layer, which BtS does not use). The switches: a color for each region, New World (green) and Old World (orange), home (blue) and overseas (red), and places distant from the capital (yellow). Only the tiles that the player has seen are colored, so the shape of an unexplored continent is not shown. The help text of a tile shows "New World", "Overseas" and "Distant" (only after the game has started; the debug mode also shows the number of the region). See `trait-territory.md` for the regions.

## Basic traits that this mod adds: Maritime, Agricultural, Equestrian

`TRAIT_MARITIME` ("Maritime", short name "Mar") comes right after the traits of the base game in `CIV4TraitInfos.xml`. Since v2 it is a basic trait (`bBasicTrait`), like the leader traits of the base game.

- +1 trade route in all coastal cities (`iCoastalTradeRoutes`).
- Naval units get Navigation I, and melee units get Amphibious (`FreePromotionSets`).
- Double production speed of the Customs House. This is written in `ProductionTraits` of the building (the Feitoria of Portugal too).

Version 4 adds two more basic traits of the same strength:

- `TRAIT_AGRICULTURAL` ("Agricultural", short name "Agr"): cities keep 25% of the food when they grow (`iFoodKept`; 75% with a Granary). Double production speed of the Aqueduct and the Grocer.
- `TRAIT_EQUESTRIAN` ("Equestrian", short name "Equ"): mounted units get Flanking I. Double production speed of the Stable.

No leader of the base game has these traits. Use them for a new leader, together with another basic trait. A new trait is always added at the **end** of the file, so that the numbers of the existing traits do not change.
