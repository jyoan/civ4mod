# Modder manual: contents

This manual describes the XML tags, the Python hooks and the rules that this mod adds to Civilization IV: Beyond the Sword. The idea of the mod is to add things that you can set in XML. A new effect is a tag in an Info (mostly in a trait, `TraitInfo`) and not code in the DLL that is special for one civilization. You write the tags, and the DLL and Python do the work.

Each chapter is about one field. Open the chapter that fits what you want to make, and read the heading of the tag. Every tag has the same form: the value, what it does, an XML example, and the Python functions that read it.

## Chapters

### If this is your first time

You do not need to know XML yet. Start with these two.

| Chapter | Contents |
|---|---|
| [first-trait.md](first-trait.md) | Make your first trait, step by step: copy the mod, add a trait, give it to a leader and play. Also a table for when it does not work. |
| [samples.md](samples.md) | Ten samples to copy (traits, units, promotions, a building, a civic, a religion), and a table that tells you when to use a tag and when to use `Actions`. |

### Traits

A trait (`TraitInfo` in `CIV4TraitInfos.xml`) is the main place for new effects. The values of all the traits that a player has are added up.

| Chapter | Contents |
|---|---|
| [trait-economy.md](trait-economy.md) | Yields, commerce, happiness, health, specialists, great people, golden ages, trade routes, the treasury (interest and debt). Start here: it also has the common rules of the trait chapters. |
| [trait-military.md](trait-military.md) | Units, combat, conquest, promotions, experience, upkeep, and gaining the basic traits of others (`TraitGain`). |
| [trait-cities.md](trait-cities.md) | Founding cities (including One City Challenge), the area of a city, borders and culture, conquered cities, buildings in cities. |
| [trait-territory.md](trait-territory.md) | Regions (New World, overseas, distant), terrain and features, movement, barbarians, discovering resources, starting positions. |
| [trait-religion.md](trait-religion.md) | Religions of a city, missionaries, the spread of religions, unhappiness from foreign culture. |
| [trait-diplomacy.md](trait-diplomacy.md) | Information about other civilizations, espionage before the first contact, attitude of the AI, trade (including deals), vassals, lending units, just wars, resolutions of the Apostolic Palace and the United Nations (excommunication and crusades), the laws of an international congress. |
| [trait-rules.md](trait-rules.md) | Civics, technology, obsolescence, unique units, hurrying, production with surplus food, random events, other rules of the game. |
| [actions.md](actions.md) | `Actions`: effects of traits, units, promotions, buildings, technologies, civics, religions, corporations, projects and improvements at an event (a city is founded, war is declared, a combat is won, the unit moves...), written only in XML. Also the list of the Python hooks of units and promotions. Start here before you write Python. |
| [trait-hooks.md](trait-hooks.md) | Python hooks (`PyOn...`), the common functions of `CvHookUtils.py`, temporary traits and counters, great people by the calendar, treaty zones, `ConditionalFreeTraits`. |

### Other Infos

| Chapter | Contents |
|---|---|
| [promotion.md](promotion.md) | Promotion tags: experience and expiry, results of a combat, movement, pillage, other abilities, staying in a city, and Python hooks. |
| [promotion-combat.md](promotion-combat.md) | Promotion tags that change the combat strength by percent (`ConditionalCombat`). |
| [unit.md](unit.md) | Unit tags: traits that allow a unit, upgrade discounts, cost growth, what a city needs to build a unit (`CityPrereqs`), and more. |
| [building-civ.md](building-civ.md) | Building, civilization and leader tags: the city radius, wonders, conditions to build, unique builds, the start bias, the likes and dislikes of the AI leaders. |
| [improvement-civic.md](improvement-civic.md) | Improvements (including tunnels and transforming improvements), worker jobs, specialists, civics, resources, technologies, event triggers, processes, projects (including moving cities), `FreeTraits`, and hooks of technologies, civics and units. |
| [corporation.md](corporation.md) | Corporation tags. |
| [espionage.md](espionage.md) | Espionage mission tags. |
| [spell.md](spell.md) | Spells: unit actions with buttons (a system from FFH2). |

### Trait Workshop: Civilizations

| Chapter | Contents |
|---|---|
| [civilizations.md](civilizations.md) | The traits of the 50 civilizations and 94 leaders (16 new civilizations included) of Trait Workshop: Civilizations: the effect of each, and what makes it attractive and different. |

### The mod as a whole

| Chapter | Contents |
|---|---|
| [misc.md](misc.md) | Game options, the AI observe mode, giving and taking traits during the game, the values of `GlobalDefinesAlt.xml`, the weights for the AI (`iAIWeight`), fixes to the base game (including the Unofficial Patch), and additions to the screens. |
| [labyrinth-walls.md](labyrinth-walls.md) | Drawing the walls of the labyrinth and of the border as the Great Wall or as lines (the module `EdgeWalls`). |
| [python-api.md](python-api.md) | Python functions that set the mechanisms of the mod going from a hook: traits, the walls of the labyrinth, excommunication and crusades, lending units, attitude, units that change sides, transforming improvements. Two functions that read the help texts of the screen. Where they may be called in multiplayer. |
| [porting.md](porting.md) | Taking the C++ of the mod into another DLL mod: the files of the mod, the changes to the files of BtS, the city radius and the enums, the saves, the XML, the Python and the build. |

## Where to find a topic

| You want to... | Read |
|---|---|
| Make your first trait, or start from an example that works | `first-trait.md`, `samples.md`. |
| Give a civilization a new bonus or a new rule | The trait chapters. Look for the field in the table above. |
| Do something once when an event happens (a city is founded, a technology is learned, war is declared) | `actions.md` (for traits, units, promotions, buildings and more, without Python), `trait-hooks.md` (for traits, with Python), and the hooks at the end of `improvement-civic.md` (technologies, civics). |
| Make a unique building, unit, improvement, civic or resource | `building-civ.md`, `unit.md`, `improvement-civic.md` (the unique version of each is a `PrereqOrTraits` or a replacement tag). |
| Make the AI choose (or avoid) your Info | `misc.md` (`iAIWeight`), `actions.md` (`iAIValue`), `building-civ.md` (the likes and dislikes of a leader). |
| Make a promotion that changes combat | `promotion-combat.md` and `promotion.md`. |
| Add a spell or a unit action | `spell.md`. |
| Make an effect depend on the map (New World, overseas, distant) | `trait-territory.md`. |
| Change a rule for the whole game | `misc.md` (game options, `GlobalDefinesAlt.xml`). To change a constant for one civilization only, see `RuleChanges` in [trait-rules.md](trait-rules.md). |
| Start a mechanism of the mod from Python (walls, an excommunication, a unit that changes sides) | `python-api.md`. |

## Common rules

These rules are the same in all the chapters.

- **Every tag is optional.** A tag that you leave out is 0, false, or an empty list (some tags in nodes are not: see "Tags that are not 0 when left out" below). Write only the tags that are not at the default value. Write "none" as `NONE` (for example, there is no `UPKEEP_NONE`).
- **The order of the tags** is the order of the schema (`CIV4*Schema.xml`). The schemas of the mod are in `Assets\XML\`. A new tag is `minOccurs="0"` in the schema. The schemas have headings in comments (for example "Happiness and health") that show where a tag goes.
- **Lists.** In a list of `<iYield>`, the order is food, production, commerce. In a list of `<iCommerce>`, the order is gold, research, culture, espionage. A list can be shorter than the number of entries; the rest is 0.
- **A file of the mod replaces the file of the base game with the same name.** To change an XML or Python file of the base game, copy it first to the same relative path under `Assets\`, and then edit the copy. The XML files are ASCII with CRLF; keep that. The Python of the base game is Python 2.4, so there is no `with`, no `a if c else b`, no `except E as e` and no `str.format`.
- **A new Info goes at the end of its file.** The numbers of the Infos follow the order of the file, so a new trait, promotion, technology or unit is always added at the end. If the number of Infos changes, delete the cache of the game (the `*.dat` files in the `cache` folder under `My Games\Beyond the Sword` in the local application data) while the game is not running.
- **An Info that is read later.** A tag that refers to an Info that is read after it needs a special step in the DLL (`readPass3`); the tags of this manual already have it. This matters only when you add your own tag in C++.
- **Text.** The names and help texts are in `Assets\XML\Text\`. You can write your own in a new file there (step 3 of [first-trait.md](first-trait.md)). A trait's help (`Help`) is not made automatically for a Python hook, so write what a hook does there.
- **Multiplayer.** A random number that changes the state of the game must be `CyGame().getSorenRandNum(iNum, "reason")`. Do not use `random` or `rand()` for it. Hooks and spells run on every computer in the same order.
- **Existing saved games.** A value that is added to the player when the game starts (marked "start" in the tables of the trait chapters) is not given to a saved game that was started without it. Test such a tag in a new game. Everything else is computed each time and works in an old save.
- **(v2), (v3) and (v4).** With this mark, a tag or a rule came with version 2.0, 3.0 or 4.0 of the mod. An XML file with a tag of 3.0 does not load in an older version. Not everything that came with 2.0 has the mark.
- **Examples.** The XML examples use names such as `TRAIT_EXAMPLE`. Replace them with the names of your Infos. An example shows only the tags of the section; a real Info also needs the tags of the base game.

## Tags that are not 0 when left out

When you write the parent node and leave out only one of these tags, it has this value. Besides these, a tag for an upper limit (`iMaxLevel`, `iMaxColonies`, `iMaxPercent` and the like) always means "no limit" when it is left out or -1. For some tags of 3.0 and before (`iMaxCities`, `GoldInterest/iMax`, `TechShare/iMaxPerTurn` and others) 0 is "no limit" too. The chapters describe each tag.

| Tag of a trait | Value when left out |
|---|---|
| `iMaxAnarchy` | -1 |
| `CityFoundedTerrains/iRange` | 1 |
| `CityFoundedUnit/iNumUnits` | 1 |
| `SeaStart/iMinLandDistance`, `iMaxLandDistance` | 2, 5 |
| `StartBias/Latitudes/StartBiasLatitude/iMinLatitude`, `iMaxLatitude` | -90, 90 |
| `FoundingVassal/iRange` | 5 |
| `FoundingOverlord/iMinAreaPlots`, `iPeaceGoldenAgePercent`, `iCityGoldenAgePercent`, `iEliminateGoldenAgePercent` | 20, 100, 200, 300 |
| `PersonalUnion/iMinRange`, `iRange` | 3, 5 |
| `TechShare/iTeams` | 1 |
| `Conquest/Knowledge/bTech`, `iResearchPerPopulation`, `iResearchBuildingCostPercent`, `iResearchCulturePercent` | 1, 20, 20, 10 |
| `PeaceTribute/iPayments`, `iPopulation`, `iMinWarSuccess` | 1, 1, 1 |
| `TimeZones/iNumZones` | 12 |
| `Borders/Wall/iGateEdges` | 4 |
| `Borders/Occupation/iTurnsAfterPeace` | 10 (`PEACE_TREATY_LENGTH`) |
| `Borders/EnemyAttrition/iLimit` | 100 |
| `Siege/iMaxOpenPlots`, `iSurrenderTurns`, `iGarrisonDamage`, `iGarrisonDamageLimit` | 1, 5, 10, 90 |
| `ExtraTrainedUnits/ExtraTrainedUnit/iExtraUnits` (also in buildings) | 1 |

## Tags with a new name

After 3.0 these tags got names that say what they do. An XML file with the names of 3.0 still works (if both are there, the new one counts). Use the new names in what you write from now on.

| Name in 3.0 (traits) | New name |
|---|---|
| `MapWrap/bUnitsWrapX` | `bOwnerWrapX` |
| `MapWrap/bUnitsWrapY` | `bOwnerWrapY` |
| `Siege/iMaxGap` | `iMaxOpenPlots` |
| `FoodSharing/iCappedPercent` | `iFullCityPercent` |
| `TimeZones/iSeaZoneLand` | `iMinLandPlots` |
| `Borders/Occupation/iKeepTurns` | `iTurnsAfterPeace` |
| `Borders/Occupation/iUnheldTurns` | `iTurnsWithoutUnit` |
| `iGreatPeoplePoolPercent` | `iGreatPeopleToCapitalPercent` |
| `ProvokeWar/bProvokeWar` | Not needed any more: `ProvokeWar` by itself turns it on (0 still turns it off). |
