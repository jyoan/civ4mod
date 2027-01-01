# Taking the C++ of the mod into another mod

This chapter is for the authors of other DLL mods who want to put Trait Workshop into their own CvGameCoreDLL. The other chapters describe the XML tags and the Python hooks. This one describes the source code: what the mod adds, what it changes in the files of BtS, and what you have to merge by hand.

You need the source of the mod (the folder `CvGameCoreDLL` of the repository of the mod on GitHub, jyoan/Trait_Workshop), the source of your own mod, and the same compiler as the BtS SDK (Visual C++ Toolkit 2003, MSVC 7.1). The code is C++03 for that compiler.

## The base of the source

The source is the SDK of BtS 3.19 with the **Unofficial 3.19 Patch 1.6** (jdog5000) and the changes of Trait Workshop on top.

- The changes of the Unofficial Patch are in comment blocks that start with `UNOFFICIAL_PATCH` and end with `UNOFFICIAL_PATCH ... END`.
- The changes of Trait Workshop have a comment with the words "Trait Workshop" (for example `// added by Trait Workshop` or `(changed by Trait Workshop)`).
- If your mod already has the Unofficial Patch, skip the `UNOFFICIAL_PATCH` blocks when you merge. If it does not, keep them: some code of Trait Workshop was written on top of them.
- Not every changed line has its own comment. To see all the changes in a file, compare it with the same file of the BtS SDK and of the Unofficial Patch.

## The files of the mod

The code of the mod is mostly in its own files. Copy them into your source folder and add every `.cpp` to your build (the mod uses a nmake `Makefile` with a list of objects, `OBJS`). Each `.cpp` includes `CvGameCoreDLL.h` first, as the files of BtS do.

| Files | Contents |
|---|---|
| `CvTraitInfo.cpp`, `CvPlayerTraits.cpp`, `CvGameTextMgrTrait.cpp` | The traits: the info class of the traits (the tags of `CIV4TraitInfos.xml`), the functions of the player for the traits (the traits gained and lost, the sums and flags of the trait tags, the hooks), and the help text of the traits. |
| `CvActions.h`, `CvActions.cpp` | `Actions`: the events, conditions and effects that are written in XML, their checks and their help text. |
| `CvInfoEvents.h`, `CvInfoEvents.cpp` | The events of buildings, techs, civics, religions, corporations, projects and improvements (a building is built, a city is got, a tech is discovered, a civic is adopted, a religion is founded or spread, an improvement is built or pillaged and so on): the `Actions` and the Python hooks. The functions of BtS call `CvCity::doBuildingEvent`, `CvPlayer::doTechEvent` and the others in one line. |
| `CvUnitEvents.h`, `CvUnitEvents.cpp` | The events of a unit (it is born, moves, wins a combat and so on): the `Actions` and the Python hooks of the unit types and the promotions. The functions of BtS call `CvUnit::doUnitEvent` and the others in one line. |
| `CvSpellInfo.cpp`, `CvSpells.cpp` | The spells (the system of FFH2): the info class and what the spells do. See `spell.md`. |
| `CvAIControl.cpp`, `CvAqueduct.cpp`, `CvBarbarianAllies.cpp`, `CvBorderFollow.cpp`, `CvBuyCity.cpp`, `CvCityRelocate.cpp`, `CvCivicSlots.cpp`, `CvCommander.cpp`, `CvConquestKnowledge.cpp`, `CvCultureVictory.cpp`, `CvExcommunication.cpp`, `CvFacing.cpp`, `CvFoodSharing.cpp`, `CvFoundingVassal.cpp`, `CvGreatPeople.cpp`, `CvJustWar.cpp`, `CvLabyrinth.cpp`, `CvLaws.cpp`, `CvLeaderChange.cpp`, `CvLendLease.cpp`, `CvLiberation.cpp`, `CvMapWrap.cpp`, `CvMarriage.cpp`, `CvMultipleMasters.cpp`, `CvOccupation.cpp`, `CvOutposts.cpp`, `CvPersonalUnion.cpp`, `CvPresences.cpp`, `CvProductionTransfer.cpp`, `CvRegions.cpp`, `CvReligionSpread.cpp`, `CvRevealedPlans.cpp`, `CvRivers.cpp`, `CvRuleChanges.cpp`, `CvSeaCities.cpp`, `CvSeaStart.cpp`, `CvSiege.cpp`, `CvSmuggling.cpp`, `CvSplitEmpire.cpp`, `CvTimeZones.cpp`, `CvTradeRoutes.cpp`, `CvTraitBonuses.cpp`, `CvTribute.cpp`, `CvTunnels.cpp`, `CvWarDiplomacy.cpp`, `CvWonderReplica.cpp` | One mechanism each (units that the AI moves and storms, long aqueducts, the allies of the barbarians, cities that move, several civics in one civic option, excommunication and crusades, vassals and masters made at the first city, great people, the labyrinth and the walls on borders, new leaders during the game, lending units, the connected edges of the map, regions, revealed plans, digging rivers, cities in the ocean, the start at sea, the espionage mission that smuggles resources, dividing the empire and loyal vassals, the resources of the traits, tunnels, non-aggression pacts, provoked wars, hired wars, capitulation before a war, copies of world wonders, occupied land, besieged cities, technologies and research from conquered cities, constants that change for one civilization (`RuleChanges`), marriages, personal unions, the time zones with a city, shared food, tributes, bought cities, the front and the rear of a unit, just wars, laws, borders that extend along features and routes, commanders, the conditions of the cultural victory, liberated cities, several masters of one vassal, outposts outside of the cities, the spread of religions by itself, trade routes and the trade between others, and what units do while they stay in a city). The comment at the top of each file says what is in it and which functions start it. |
| `CvCityTags.cpp`, `CvCityAITags.cpp`, `CvGameTags.cpp`, `CvGameTextMgrTags.cpp`, `CvInfoTags.cpp`, `CvPlayerTags.cpp`, `CvPlayerAITags.cpp`, `CvPlotTags.cpp`, `CvTeamTags.cpp`, `CvUnitTags.cpp`, `CvUnitAITags.cpp` | The other functions that the mod added to a class of BtS, one file for each class (the getters of the tags, the effects, the help texts, the AI values). |
| `CvStartBias.h`, `CvStartBias.cpp` | The start bias of the civilizations and the traits, for `CvPlayer::findStartingPlot`. |
| `CvInterfaceTags.cpp` | The interface: the clicks and the help of the widgets (`CvDLLWidgetData`), the popups (`CvDLLButtonPopup`), the messages between the computers (`CvNetModNetMessage`) and the plots picked for a build (`CvGame`). |
| `CvInfosReadUtils.h`, `CvGameTextMgrUtils.h` | Helpers shared by several files: reading lists of tags from the XML and the cache, and parts of the help texts. |
| `CvSpeed.cpp` | The shorter turns of the AI, from FastBtS(Mikado_ex) (see "Shorter turns of the AI" in [misc.md](misc.md)). `pathValidFrom` (`CvGameCoreUtils.cpp`) is the part of `pathValid` that depends only on the plot the group leaves: put a condition about the next plot into `pathValid`. |
| `CvInfoBlocks.cpp` | The tags of the mod in the info classes: their default values, the arrays that the destructors free, the reading from the XML and the cache (see "Infos" below). |
| `CvSaveBlocks.cpp` | The data of the mod in the classes of the game: its initialization and its block in the saves (see "The members of the classes of the game" and "Saves" below). |
| `CvSaveLegacy.cpp` | Loading the saves of Trait Workshop before 3.0. **Leave it out** (see "Saves"). |
| `CyTraitWorkshop.cpp` | The functions that the mod added to `CyPlayer`, `CyCity`, `CyUnit`, `CyPlot`, `CyMap`, `CyTeam`, `CyGame` and `CyGameTextMgr`. |
| `CyCityInterface2.cpp`, `CyPlayerInterface3.cpp`, `CyInfoInterface4.cpp` | More Python functions for `CyCity`, `CyPlayer` and the info classes (see "Python" below). |

The functions in these files are members of the classes of BtS (`CvPlayer`, `CvCity`, `CvUnit` and the others). Their declarations and the new members of the classes are in the headers of BtS, so the files work only together with the changes to the headers.

Taking the whole mod is the way that has been tested. To leave out one mechanism, remove its file, its calls in the files of BtS and its tags. The compiler and the linker show what is still missing.

## The changes to the files of BtS

The mod changes 75 files of BtS. Since version 3.0 the files of BtS hold only what cannot be somewhere else:

- **Headers:** the new members and the declarations of the new functions, mostly in blocks at the end of a class or next to the members that they belong to.
- **Constructors, `reset()` and destructors:** the initialization of the new members and of their arrays. In most classes it is one call (see "The members of the classes of the game" and "Infos").
- **Calls:** the places where the code of BtS calls the code of the mod (for example, when a city is founded, at the start of a turn, in a combat, in the yield of a plot).
- **Lines inside the functions of BtS:** a new condition or a new term in a function of BtS. Most of them are in the AI (`CvPlayerAI.cpp`, `CvCityAI.cpp`, `CvUnitAI.cpp`) and the help texts (`CvGameTextMgr.cpp`). Merge these by hand.
- **Saves:** one call at the end of `read` and `write` (see "Saves").
- **Functions of BtS with new parameters.** All the new parameters have default values, so the calls of your mod still compile: `CvCity::hurryCost`, `getHurryCost`, `getHurryCostModifier` (`eHurry`), `CvCity::getRevoltTestProbability` (`eCulturalOwner`), `CvPlayer::getEspionageSpending` (`iTotalPoints`), `CvPlayer::canForceCivics`, `canForceReligion` (`bAnyCivic`, `bAnyReligion`), `CvPlayerAI::AI_goldPerTurnTradeVal`, `AI_goldTradeValuePercent` (`eGiver`), `CvPlayerAI::AI_espionageVal` (`bIgnoreCost`), `CvPlot::canHaveFeature` (`bAsRiver`), `CvSelectionGroup::groupBuild` (`iPlotIndex`), `CvTeamAI::AI_startWarVal` (`bIgnoreCloseness`), `CvUnit::build` (`pPlot`).

Most code of more than three lines is a function in a file of the mod, and the function of BtS calls it in one line. Every call has a comment with "Trait Workshop". These calls do the most:

| Function of BtS | Functions of the mod that it calls |
|---|---|
| `CvPlayer::acquireCity` | `getPassedOnCityValues`, `setPassedOnCityValues`, `takeConquestCulture`, `doCityAcquiredTraits` |
| `CvPlayer::doTurn` | `doTurnTraitWorkshop` |
| `CvPlayer::doTurnUnits` | `doDelayedSpells` |
| `CvPlayer::found` | `doCityFoundedTraits` |
| `CvPlayer::foundReligion` | `doReligionFoundedTraits` |
| `CvPlayer::setAlive` | `doEliminationTraits` |
| `CvPlayer::setCurrentEra` | `doEraChangedTraits` |
| `CvPlayer::changeAnarchyTurns` | `doAnarchyGoldenAge` |
| `CvPlayer::verifyCivics` | `adoptReplacingCivic`, `moveCivicToFirstSlot`, `verifyOtherCivicSlots` |
| `CvPlayer::canRevolution` | `canAdoptCivicEntries`, `hasNoForcedCivics` |
| `CvPlayer::canCreate` | `hasProjectPrereqs` |
| `CvPlayer::getProductionNeeded` | `getGrownUnitCost` |
| `CvPlayer::calculateUnitCost` | `addFreeSummonedUnits` |
| `CvPlayer::handleDiploEvent` | `rememberDemand` |
| `CvTeam::declareWar` | `startWarTraits` |
| `CvTeam::makePeace` | `endWarTraits` |
| `CvTeam::setAtWar` | `updateWarTraits` |
| `CvTeam::setVassal` | `updateVassalTraits`, `doVassalHooks` |
| `CvTeam::makeHasMet` | `doFirstContactHooks` |
| `CvTeam::setHasTech` | `doTechAcquiredEvents` |
| `CvTeam::getResearchCost` | `getTechCostMembers`, `getTraitTechCost` |
| `CvGame::setInitialItems` | `startTraits` |
| `CvGame::isValidVoteSelection` | `isValidReligiousVote` |
| `CvGame::addVoteSelection` | `addReligiousVoteOptions` |
| `CvGame::doVoteSelection` | `applyVoteIntervalPercent` |
| `CvCity::doTurn` | `doTurnTraitWorkshop` |
| `CvCity::processBonus` | `processBonusTraitWorkshop` |
| `CvCity::processBuilding` | `updateBuildingEffects` |
| `CvCity::goodHealth` | `getTraitWorkshopGoodHealth` |
| `CvCity::badHealth` | `getTraitBadHealth` |
| `CvCity::popOrder` | `applyHurryExperience`, `doBuildingBuiltTraits` |
| `CvPlot::movementCost` | `getExtraMoveCost` |
| `CvPlot::setImprovementType` | `doImprovementChanged` |
| `CvPlot::setRevealed` | `doExplored` |
| `CvPlot::doFeature` | `doFeatureConversion` |
| `CvUnit::move` | `doMoveEffects` |
| `CvUnit::pillage` | `doPillagePromotions`, `doPillageEvents` |
| `CvUnit::baseMoves` | `getTraitMoves` |
| `CvUnit::maxCombatStr` | `getAttackedCombatModifier` |
| `CvUnit::getExtraCombatPercent` | `getConditionalCombatPercent` |
| `CvUnit::setHasPromotion` | `processPromotionTraitWorkshop` |

The largest changes are in `CvInfos.h` (the members and the getters of the tags of the infos), `CvGameTextMgr.cpp`, `CvPlayer.cpp`, `CvCity.cpp`, `CvPlayerAI.cpp` and `CvUnit.cpp`.

The mod adds no virtual function to the classes that the exe uses, and it does not change the order of their virtual functions. It adds only members and non-virtual functions, so the DLL keeps working with the exe of BtS.

## Changes that affect your own code

### The city radius

Each city has its own radius (`CvCity::getPlotRadius`), from the default 2 up to `CITY_PLOTS_MAX_RADIUS` (4). The constants `NUM_CITY_PLOTS`, `CITY_PLOTS_RADIUS` and `CITY_PLOTS_DIAMETER` were **removed**, so that every use had to be revised. Code of your mod that uses them does not compile until you change it:

- A loop over the plots of a city goes up to `pCity->getNumCityPlots()` (or `calculateNumCityPlots(iRadius)` of `CvGameCoreUtils.h`).
- An array of the plots of a city has `NUM_MAX_CITY_PLOTS` entries (57).
- The city plot indexes go ring by ring (0, 1-8, 9-20, 21-36, 37-56). The first 21 (`NUM_DEFAULT_CITY_PLOTS`) are the same as in BtS.
- The largest radius that the XML of a game allows is `GC.getMaxCityPlotRadius()`.

### Enums

The mod adds values at the end of some enums of `CvEnums.h`, and exposes them to Python in `CyEnumsInterface.cpp`. Some of them must match an XML file or a Python list:

| Enum | New values | Must match |
|---|---|---|
| `GameOptionTypes` | `GAMEOPTION_MULTIPLE_PRODUCTION`, `GAMEOPTION_ALWAYS_WAR_AI`, `GAMEOPTION_NO_CIV_TRAITS`, `GAMEOPTION_NO_LEADER_TRAITS` | The order of `CIV4GameOptionInfos.xml` |
| `CommandTypes` | `COMMAND_CAST`, `COMMAND_LEND_LEASE`, `COMMAND_TURN` | The order of `CIV4CommandInfos.xml` |
| `TradeableItems` | `TRADE_NON_AGGRESSION`, `TRADE_MARRIAGE` | |
| `DiploEventTypes` | `DIPLOEVENT_PROVOKE_WAR` | |
| `CivilopediaPageTypes` | `CIVILOPEDIA_PAGE_TRAIT`, `CIVILOPEDIA_PAGE_SPELL` | The list of pages in `CvPediaMain.py` |
| `WidgetTypes` | `WIDGET_PEDIA_JUMP_TO_TRAIT`, `WIDGET_PEDIA_JUMP_TO_SPELL` | |
| `FeatTypes` | `FEAT_GLOBAL_SPELL` | |
| `ActionSubTypes` | `ACTIONSUBTYPE_SPELL` | |
| `GlobeLayerTypes` | `GLOBE_LAYER_REGION` | |

New enums: `SpellTypes`, `JustWarTypes`, `FacingSideTypes`, `ExplorePlotTypes`, `ImprovementLimitTypes`, `GlobeLayerRegionOptionTypes`, and the lists of the trait hooks, abilities and civic rules (`TRAIT_PYHOOK_LIST`, `TRAIT_ABILITY_LIST`, `TRAIT_CIVIC_RULE_LIST`).

If your mod also added values to the same enums, put both in one order, and make the XML and the Python follow it. The number of game options is saved by `CvInitCore`, and the number of feats by `CvPlayer`. When that number changes, the saves made before the change can no longer be read, unless the `read` function handles the old number, as `CvInitCore::read` of the mod does.

## The members of the classes of the game

The classes of the game with members of the mod keep the text of BtS in their constructors, destructors, `reset()` and `uninit()`. Each of these functions calls one function of `CvSaveBlocks.cpp`, which gives the members of the mod their values, and makes and frees their arrays:

| Class | Constructor | Destructor | `reset()` | `uninit()` |
|---|---|---|---|---|
| `CvPlayer`, `CvCity` | `constructTraitWorkshop();` before the call of `reset` | `destructTraitWorkshop();` at the end | `resetTraitWorkshop(bConstructorCall);` after the arrays of BtS (the block `if (!bConstructorCall)`) | `uninitTraitWorkshop();` at the start |
| `CvUnit` | | | `resetTraitWorkshop();` after `m_pUnitInfo` and `m_iBaseCombat` (it needs the unit type) | |
| `CvPlot` | | | `resetTraitWorkshop();` | |
| `CvMap` | | | `resetTraitWorkshop();` after the wrapping (`m_bWrapX`, `m_bWrapY`) is set | |

Add the same calls to the functions of your mod. `CvMap::reset` also calls `applyTraitMapWrap();` (`CvMapWrap.cpp`) at the end of the `else` branch of the wrapping, after the map script: for a new map, it connects or cuts the edges of the map for the traits that the players start with. `CvGame::update` calls `addNoWrapMessages` when `getTurnSlice() == 0`, and `CvCity::calculateDistanceMaintenanceTimes100` uses `CvMap::getUnitsPlotDistance` in place of `plotDistance`.

`isWrapX`, `isWrapY`, `isWrap`, `plot` and `pointToPlot` of `CvMap` are now for the screen of the game itself (the exe). With `MapWrap/bOwnerWrapX` or `bOwnerWrapY` of the traits, their answer depends on the player who is looking. In the code of the DLL use `isWrapXINLINE`, `isWrapYINLINE` and `plotINLINE`, or a multiplayer game goes out of sync.

A few lines are still in the functions of BtS: in `CvTeam` (`m_abWarDeclaredOn`, `m_abFormerMaster`, `m_iCircumnavigatedOrder`), in `CvGame::reset` (`m_bObserveMode`, `m_bObserveContinuous`), the length of `m_paeCivics` in `CvPlayer::reset` (`getNumCivicEntries()`, several civics in one civic option), and the length of the arrays of the city plots in `CvCity::reset` and `CvCityAI::AI_reset` (`NUM_MAX_CITY_PLOTS`, see "The city radius").

## Saves

Each class that is saved (`CvPlayer`, `CvCity`, `CvCityAI`, `CvUnit`, `CvPlot`, `CvTeam`, `CvGame`, `CvMap`) writes the data of BtS exactly as BtS does. Then it writes the data of the mod as one block, with its own version number (`CvSaveBlocks.cpp`). Each block starts with its version number. A later version of the mod adds its data at the end of a block and raises the number of that block, so the number of the class does not change.

In your mod:

1. At the end of `write`, after the data of your own mod, call `writeTraitWorkshop(pStream)` (in `CvCityAI`: `AI_writeTraitWorkshop`). At the end of `read`, in the same order, call `readTraitWorkshop(pStream)` (`AI_readTraitWorkshop`). In `CvMap::read` the call comes before `setup()`.
2. Leave out `CvSaveLegacy.cpp`, the functions `readLegacy` and `AI_readLegacy`, and the branch `if (uiFlag < SAVE_FLAG_TRAIT_WORKSHOP_BLOCK)` at the start of each `read`. They read the saves of Trait Workshop before 3.0, and your saves never had that format. Keep your own version numbers (`uiFlag`) of the classes. Keep the constant `SAVE_FLAG_TRAIT_WORKSHOP_BLOCK` (`CvDefines.h`): the infos use it (see "Infos").
3. To keep loading the saves that your mod made before you took in Trait Workshop, raise your own `uiFlag` of each class and call `readTraitWorkshop` only when the number is higher (`if (uiFlag > N)`). The older saves have no block, so the data of the mod keeps the values of `reset()`.
4. The arrays of the city plots (`m_pabWorkingPlot` of `CvCity`, `m_aiBestBuildValue` and `m_aeBestBuild` of `CvCityAI`) have `NUM_MAX_CITY_PLOTS` entries. The save of BtS keeps its 21 entries (`NUM_DEFAULT_CITY_PLOTS`) at the place of BtS. The other entries and the radius of the city are in the block.

## Infos

The info classes with tags of the mod (17 classes of `CvInfos.h`: techs, specialists, promotions, units, civics, buildings, civilizations, leaders, builds, improvements, bonuses, religions, corporations, votes, projects, event triggers and espionage missions) keep the text of BtS in `CvInfos.cpp`. Each of their functions calls one function of `CvInfoBlocks.cpp`:

| Function of BtS | Call |
|---|---|
| Constructor | `initTraitWorkshop();` at the end |
| Destructor | `uninitTraitWorkshop();` at the end |
| `read(CvXMLLoadUtility*)` | `readTraitWorkshop(pXML);` before `return true;` |
| `readPass2` (promotions, improvements) | `readPass2TraitWorkshop(pXML);` before `return true;` |
| `read(FDataStreamBase*)` | `readTraitWorkshop(stream);` at the end |
| `write(FDataStreamBase*)` | `writeTraitWorkshop(stream);` at the end |

Add the same calls to the functions of your mod. In the cache functions (`read` and `write` with `FDataStreamBase*`, for the `*.dat` files of the `cache` folder) they come after the data of your own mod, in the same order. Call `readTraitWorkshop(stream)` without a second value. The mod passes the version number of the class there only to read the caches of BtS and of Trait Workshop before 3.0. Civ4 does not seem to use the cache of the infos for mods (the `cache` folder holds only the lists of the files), and it makes the cache again when the files change, so old caches do not need to be read.

A few lines of the mod are still inside other functions of `CvInfos.cpp`: the spells in the functions of `CvActionInfo`, and `PrereqOrTraits` in the `read` of `CvProcessInfo` and `CvCorporationInfo`.

## XML

- **Schemas.** The DLL reads new tags, so the schemas must have them. The schemas of the mod are in `Assets\XML\` (`Buildings`, `Civilizations`, `Events`, `GameInfo`, `Technologies`, `Terrain` and `Units`, and the new `Units\CIV4SpellSchema.xml`). The new elements are not marked. To find them, compare each schema with the schema of BtS with the same name. Every new tag is `minOccurs="0"`, so your XML files stay valid without them.
- **New files.** `Units\CIV4SpellInfos.xml` (the spells). The loading order changes a little (`CvXMLLoadUtilitySet.cpp`): the spells are loaded after the promotions, units, technologies and civilizations; the processes and the espionage missions are loaded earlier than in BtS, because the help of the traits lists them; and several infos have a `readPass3` for the tags that refer to infos loaded after them.
- **Entries that must exist.** The new game options in `CIV4GameOptionInfos.xml` and the new commands in `CIV4CommandInfos.xml` (see "Enums").
- **Defines.** The DLL reads these defines of `GlobalDefinesAlt.xml`: `CAMERA_CITY_ZOOM_IN_DISTANCE_RADIUS_3`, `CAMERA_CITY_ZOOM_IN_DISTANCE_RADIUS_4`, `RIVER_CROSSING_MOVE_COST`, `REGION_MIN_LAND_PLOTS`, `REGION_DISTANT_PERCENT`, `NUM_CORPORATION_PREREQ_BONUSES`. See `misc.md`.
- **Texts.** The help texts of the DLL use the keys of `Text\CIV4GameText_TraitWorkshop.xml`, `CIV4GameText_TraitWorkshop_Traits.xml`, `CIV4GameText_TraitWorkshop_Promotions.xml`, `CIV4GameText_TraitWorkshop_Spells.xml` and `CIV4GameText_TraitWorkshop_Actions.xml`. Copy these files.
- **The long aqueducts.** `AQUEDUCT_PLOT_SEARCH_DIST` of `Misc\CIV4DetailManager.xml` must be the same number as `MAX_LONG_AQUEDUCT_RANGE` of `CvDefines.h`.
- **The rest** of the XML of the mod (traits, civilizations, leaders, units, buildings and so on) is content. Take only what you want to use. The source repository also has entries for testing the tags; they are not part of the release and you do not need them.

## Python

- **Modules that the DLL calls.** Copy them: `EntryPoints\CvTraitInterface.py` (the hooks of the traits), `EntryPoints\CvHookInterface.py` (the hooks and conditions of the other infos), `EntryPoints\CvSpellInterface.py` (the spells), and `CvHookUtils.py` with `CvHookErrors.py` (it evaluates the expressions and reports their mistakes), `CvHookGameOptions.py`, `CvHookCalendar.py`, `CvHookTreaty.py` and `CvHookReligion.py` (the common functions that the expressions in the XML use). The DLL also calls `pediaJumpToTrait` and `pediaJumpToSpell` of `EntryPoints\CvScreensInterface.py`.
- **New screens.** `Screens\CvPediaTrait.py`, `Screens\CvPediaSpell.py` and `Screens\CvPediaTextWrap.py`, with the changes to `Screens\CvPediaMain.py` and `Screens\CvScreenEnums.py` that add their pages.
- **Files of BtS that the mod changed.** Merge them with your versions by hand. Most changes have comments with "Trait Workshop"; compare each file with the file of BtS to see all of them: `CvEventManager.py` (the AI observe mode, the check of the expressions), `CvGameUtils.py` (the colors of the treaty zones), `CvDiplomacy.py` (the options of the talk with a leader, the display of just wars), `Screens\CvMainInterface.py`, `Screens\CvCivicsScreen.py` (the civic slots), `Screens\CvTechChooser.py`, `Screens\CvCorporationScreen.py`, `Screens\CvFinanceAdvisor.py`, `Screens\CvVictoryScreen.py` (the traits that the players have in the game), `Screens\CvWorldBuilderScreen.py`, `Screens\CvPediaCivilization.py`, `Screens\CvPediaLeader.py`, `Screens\CvDomesticAdvisor.py` (the turns to the next great person), `CvAdvisorUtils.py` (the advice to liberate a city). The files `EntryPoints\CvRandomEventInterface.py`, `CvMapGeneratorUtil.py` and `pyHelper\Popup.py` have only the fixes of the Unofficial Patch.
- **The Python interface of the DLL** (`Cy*.cpp`). Three files of BtS are at a limit of MSVC 7.1, so the mod puts its new functions somewhere else: `CyPlayerInterface1.cpp` and `CyCityInterface1.cpp` (error C1067) go to `CyPlayerInterface2.cpp` and `CyCityInterface2.cpp`, those of `CyPlayerInterface2.cpp` (at the same limit now) to `CyPlayerInterface3.cpp`, and `CyInfoInterface3.cpp` (error C1204, also when the functions are split) goes to `CyInfoInterface4.cpp`. If your mod also adds functions there, you may reach the same limits.
- `ct.py` is a helper for the Python console during development. Leave it out.

## Art

- `Assets\Modules\EdgeWalls` is optional: it draws the walls of the labyrinth and of the border as the Great Wall. See `labyrinth-walls.md`.
- `Buildings\CIV4PlotLSystem.xml` and `Art\CIV4ArtDefines_Unit.xml` hold the art of the improvements and units of the mod. Take them only for the content that you take.

## Building

- The source compiles with MSVC 7.1 at warning level `/W3` without warnings.
- The mod is made for the Japanese edition of CyberFront, so its default build defines `CYBERFRONT`, as the SDK of that edition does. For the English exe (and the Steam version), build **without** `CYBERFRONT` (in the source of the mod: `build.bat en`). `FINAL_RELEASE` is defined as in the SDK.

## Testing

1. Delete the cache of the game (the `*.dat` files in the `cache` folder under `My Games\Beyond the Sword` in the local application data) while the game is not running.
2. Start a new game, play some turns, save, load the save, and play some more turns.
3. Look at the logs (`My Games\Beyond the Sword\Logs`, with logging on in `CivilizationIV.ini`): `xml.log` for the loading of the XML, and `PythonErr.log` for Python errors.
