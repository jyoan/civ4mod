# Trait tags: diplomacy

Tags this mod adds to `TraitInfo` in `CIV4TraitInfos.xml` (the schema is `CIV4CivilizationsSchema.xml`) about the attitude of the AI, information about other civilizations, espionage before the first contact, vassals, trade, lending units, non-aggression pacts, the start of wars and the resolutions of the Apostolic Palace and the United Nations. Every tag is optional and a tag you leave out is 0, false, or an empty list. Write the tags in the order of the schema. The common rules of the trait chapters (the values of all the traits are added up) are the same as in `trait-economy.md`.

Other diplomacy tags are in other chapters: `iAttitudeChange` and `PeaceAnger` in `trait-rules.md`, `Reveal/Bonuses` in `trait-territory.md`, the trade abilities (`bTechTrading` and so on) in the node `Abilities` of `trait-rules.md`, and espionage in `espionage.md`.

## Information about other civilizations

### TraitInfo/Reveal

A node with three tags that show the inside of other civilizations in the tooltip of the leader name (the bottom right of the main screen) and of the leader face (the diplomacy screen and the foreign advisor). A tag is on if any of the traits of the player has it. (The tag `Bonuses` of this node is in `trait-territory.md`.)

| Tag | Meaning |
|---|---|
| `bWonderProduction` | Shows the world wonders that the cities of the other civilization are building. |
| `bWarPlans` | Shows the war plans of the other civilization (AI only). |
| `bHiddenAttitude` | Shows the parts of the attitude of the AI that the base game hides. |

**`bWonderProduction`**

- For each city of the other civilization that has a world wonder at the head of its production, the tooltip shows "Building 'Pyramids': 'City name'". If you have not seen the city on your map, the city name is "???".
- It shows also for a human player.
- **Announcement:** a human player who has the trait (and has met the other team) gets a message with the name of the civilization, for example "Mongols: building 'Pyramids': '???'". If the city is visible, an arrow points to it. It is shown at the end of the city's turn when the world wonder at the head of the production is different from the one at the last check. It is shown again when the city switches to another wonder, and when it switches back. It is not shown just after loading a saved game.

**`bWarPlans`**

- If the team of the other civilization has a war plan (preparing, a war it started, or a war it was drawn into), the tooltip shows "War plan 'Civilization name': 'City name'". If there are several plans, the one the AI wants most is shown.
- The city is the one of the target team that is the most valuable to the AI as a target. The civilization name is the owner of that city (the leader of the team if there is no city). A civilization you have not met and a city you have not seen are "???".
- It is shown in the line of an AI civilization only when the viewer is the player you are playing (not in the relations between the AIs in the foreign advisor). A human civilization shows it in the same tooltip.
- **Announcement:** a human player who has the trait gets a message when the team of an AI civilization that had no plan gets a new plan (preparing, war or a response; a change from preparing to total war is not announced). The city is chosen as seen from the leader of the team.

**`bHiddenAttitude`**

- Shows the parts of the AI's attitude that the base game's tooltip does not show, in green (plus) and red (minus) lines like the other parts. It is decided by the traits of the player you are playing, so it also shows for the relations between the AIs in the foreign advisor.
- The parts: the character of the leader (`iBaseAttitude`), the difficulty (`iAttitudeChange` of the difficulty of the other), nearness in the attitude toward peace (between AIs only), respect for warmongering (between AIs only), the difference in the number of team members, the difference in rank (`iWorseRankDifferenceAttitudeChange`, `iBetterRankDifferenceAttitudeChange`), both being at the bottom (+1), and being on the losing side of a war (`iLostWarAttitudeChange`).
- The sum of the lines shown is the value of the attitude (before it is limited to -100 to 100).

- To show the same information only for the civilizations the player has enough espionage points against, use a passive espionage mission (`bSeeWonderProduction` and the others in `espionage.md`).
- The texts show one line for each tag.
- Python: `CyPlayer.isRevealWonderProduction()`, `isRevealWarPlans()`, `isRevealHiddenAttitude()`, and the same names in `CvTraitInfo`.

```xml
<Reveal>
	<bWonderProduction>1</bWonderProduction>
	<bWarPlans>1</bWarPlans>
	<bHiddenAttitude>1</bHiddenAttitude>
</Reveal>
```

## Espionage

### TraitInfo/bStockEspionageBeforeContact

- Value: boolean. New in v2.
- The espionage points that the player makes before it has met another civilization (the palace, buildings, `ExplorationRewards` of the traits) are kept. On the turn after the first contact they are divided among the civilizations it has met, by the usual weights. In the original game the points from before the contact are lost.
- If all the civilizations it has met are destroyed, the points are kept again until the next contact.
- The espionage slider cannot be moved before the first contact, as in the original game.
- Gold and research are not lost before the first contact or the first city, also in the original game.
- A human player gets a message when the points can be used. The text of the trait shows a line.
- Python: `CvTraitInfo.isStockEspionageBeforeContact()`, and `CyPlayer.getStockedEspionage()` for the points that are kept.

## Attitude of the AI

### TraitInfo/iDenounceAttitudeChange

- Value: int.
- The attitude of the other players (the AI) toward a player whose team declared war on a player with this trait changes by this value (a negative value lowers it). It lasts only while that war goes on (it ends with peace; it is not a memory).
- Not counted: the team of the player with the trait (the base game already has a memory of "declared war on us"), the team that declared war, and the teams that have not met the team with the trait.
- If a team declared war on several teams, the values are added.
- The breakdown of the attitude shows "-2: war declared against ... (denounced)".
- Python: `CvTraitInfo.getDenounceAttitudeChange()`, `CyPlayer.getDenounceAttitudeChange()`.
- **Who declared war:** the game now records, for each team, whether it declared the current war. A defensive pact that brings a team into a war does not make it the one that declared it (nor the wars that follow from that). If a vassal of the declaring team joins in, the vassal counts as the one that declared it. A war declared on a vassal or a master of the other side also counts as declared. A team that joins a war (a permanent alliance, becoming or getting a vassal) copies the record of the team it joins. Wars from the start of the game (barbarians, scenarios) count as declared by neither. Python: `CyTeam.isWarDeclaredOn(eTeam)`, `isAtDefensiveWar()` (at war with a team that declared war on your team, other than barbarians and minor civilizations; the same as `bDefensiveWar` of `ConditionalFreeTraits`).

### TraitInfo/Liberation

- Value: a node with `iGreatGenerals` and `iAttitudeChange` (both optional).
- A reward when you liberate a city that you conquered. Liberation is the base game's: give the city to the civilization it is liberated for in the diplomacy screen (the trade item "liberate"), or choose liberation in the popup when you capture a city.
- It covers only the cities that the present owner got by conquest. A city that came by trade, gift or cultural revolt does not count. A liberated city is passed on by a trade, so taking it back and liberating it again gives nothing (the same city cannot give the reward twice). A city in a saved game from before the tag was added does not count, even if it was conquered.
- `iGreatGenerals`: that many great generals appear in the capital of the liberator. The unit is that civilization's unit of the first unit that has a leader promotion (a unique great general replaces it). It is free: the threshold for the next great general does not go up. If there is no capital, none appears.
- `iAttitudeChange`: the attitude of the civilization that got the city toward the liberator goes up by this value for each city, permanently (it does not decay). The breakdown of the attitude shows "liberated our city". The base game's memory of liberated cities (which fades) is added separately.
- The values of several traits are added. The AI seldom liberates, so this is mainly for human players.
- The text shows a line for each.
- Python: `CyPlayer.getLiberationAttitude(ePlayer)`, `CyCity.isAcquiredByConquest()`, `CvTraitInfo.getLiberationGreatGenerals()`, `getLiberationAttitudeChange()`.

```xml
<Liberation>
	<iGreatGenerals>1</iGreatGenerals>
	<iAttitudeChange>2</iAttitudeChange>
</Liberation>
```

## Trade

### TraitInfo/Deals

- Value: a node with five optional tags. Conditions of trading with the AI. The values of several traits are added (`bBuyCities` and `bReexport` are on if any trait has them). They do not work in trades between two AIs (if the player with the trait is an AI, they work when another AI trades with that player).

| Tag | Value | Meaning |
|---|---|---|
| `bBuyCities` | boolean | The AI sells cities to this player even in peacetime. (The base AI gives up a city only in a trade that ends a war.) |
| `iCityValueModifier` | int (%) | The price of a city that this player receives in a trade (-50 is half price). It works also when you ask for a city in a trade that ends a war. It does not change what this player gets for a city that it gives to the AI. |
| `iGoldLimitModifier` | int (%) | The most gold that the AI gives this player in one trade (both a lump sum and per turn). It is multiplied after the limit of the leader (`iMaxGoldTradePercent` and so on). The limits by the gold, the stored research and the income of the AI stay. |
| `iGoldValueModifier` | int (%) | The value that the AI puts on the gold this player gives (a lump sum and per turn). In the base game 1 gold is worth 2, and 3 when the AI is in financial trouble. With 50, the AI asks for 2/3 of the gold. It is used for evaluating a deal, for the AI's counter proposal and for the AI's offer of a technology trade. |
| `bReexport` (v3) | boolean | The player can trade imported resources on to other civilizations. (In the base game, only its own resources.) |

- **`bBuyCities`:** the limits of the base game stay: no capitals, no vassals, and the game option that forbids removing cities. The AI sells when the price (see below) is matched. The base diplomacy screen cannot combine a city with other items in a trade between a human and the AI in peacetime. If either player has `bBuyCities`, a city can be in the same trade with items that are not per turn (gold, technologies and so on; not with per-turn items, as in the base game). The importance of the city (a holy city, wonders) is not in the price (the base formula stays).
- **`bReexport`:** one import can be used only once: a resource that is exported is not at home any more. When the deal of the import ends and the resource is missing, the deal of the export ends too.
- **The price on the screen:** when you put the cursor on a city of the AI in the diplomacy screen, it shows "Price: [gold]N (value V)" (for every city of an AI, whatever the traits). V is the value for the receiver, and N is V divided by the worth the AI gives to your gold, rounded up. In peacetime a trade with only N gold is accepted. During a war the value of ending the war is added, so it is not a guide.
- Python: `CyPlayer.isBuyCities()`, `getDealCityValueModifier()`, `getDealGoldLimitModifier()`, `getDealGoldValueModifier()`, `isReexport()`.

```xml
<Deals>
	<bBuyCities>1</bBuyCities>
	<iCityValueModifier>-50</iCityValueModifier>
	<iGoldValueModifier>50</iGoldValueModifier>
</Deals>
```

### TraitInfo/LendLease

- Value: a node with seven optional tags. Lend-lease: send a unit in your city to the capital of a civilization that is at peace, and the unit becomes theirs. The values of several traits are added (`bLendLease`, `bOpenBordersOnly` and `bMilitaryOnly` are on if any trait has them). While it has no war and no war plan, the AI sends the military land units its cities can spare, one a turn, to a friendly civilization with Open Borders that is at war. It does not stop a player from sending so much that the other falls into financial trouble.

| Tag | Value | Meaning |
|---|---|---|
| `bLendLease` | boolean | Units in your cities get an action button "Lend-lease" (the picture is the same as "gift"). It is not shown outside a city. |
| `iResearchPercent` | int (%) | You get this percent of the total production cost of the units sent (with cargo) as research. |
| `iGoldPercent` | int (%) | The same, as gold. |
| `iAttitudeChange` | int | Each time you send (any number of units counts once), the "trade" part of the other's attitude toward you goes up by exactly this value. |
| `iAttitudeLimit` | int | The upper limit of what `iAttitudeChange` raises. Omitted (0) or 5 or more means 4 (the limit of the base game). |
| `bOpenBordersOnly` | boolean | Units can be sent only to civilizations with Open Borders. Teammates and your vassals need none (your master does). Omitted: no Open Borders needed. |
| `bMilitaryOnly` | boolean | Only military units can be sent. A unit is military if its `bMilitaryProduction` is set (the same test as the military production modifiers): settlers, workers, spies, executives, missionaries and great people are not, work boats are. Omitted: non-military units can be sent too. |

- **The button:** it is disabled if there is no civilization that you can send to. Pressing it opens a popup to choose the destination. The list has the civilizations that are alive, that you have met, that you are not at war with, and that have a capital (teammates and vassals included; not barbarians). Each button shows the name of the leader (and the civilization), the civilizations that it is at war with (those that you have met), its attitude (AI only) and the expected research and gold. If only some of the units can be sent, the button shows "M of N units". A civilization that cannot get any unit is listed in gray text with the reason (the reason of the first unit that could not be sent).
- **Conditions for each unit:** it is in your city; it is not a corporate executive; a ship needs the capital of the other to be on the coast (next to water of `MIN_WATER_SIZE_FOR_OCEAN` tiles or more); the other has not reached the limit of the unit class (team and player); the other AI accepts it (an AI in financial trouble accepts only the workers, work boats and missionaries it needs); with `bOpenBordersOnly`, Open Borders with the other; with `bMilitaryOnly`, a military unit. A civilization without Open Borders is still listed, in gray text with the reason.
- **What happens:** the selected units are made into one group (as for a move order) and sent. The units that meet the conditions, and their cargo, are sent. The units appear in the capital of the other. The cargo appears unloaded; cargo that cannot be sent is unloaded in the city it was in. Experience, promotions, damage and the movement left are kept. The UnitAI becomes the default UnitAI of the unit (in the base game a gift keeps the UnitAI of the giver). The Python event `unitGifted` is called for each unit. `PyOnCreated` and `PyOnDeath` of the unit are not called. The "helped us" value that a base gift adds (1/5 of the production cost) is not added (use `iAttitudeChange`).
- **`iResearchPercent`, `iGoldPercent`:** the production cost is the giver's cost (with the modifiers of game speed, era and so on), summed before sending, and the percent is applied once to the sum. Research goes to the technology being researched, or to the overflow if there is none.
- **`iAttitudeChange`:** the "trade" attitude of the base game is (aid value + difference of trade value) / ((turns since meeting + 1) x 5), from 0 to 4, and normal trades share the same limit. The value does not decrease, but the divisor grows each turn, so the effect fades with time (as in the base game). As in the base game, the attitude of civilizations at war with the receiver may go down.
- Python: `CyPlayer.isLendLease()`, `getLendLeaseResearchPercent()`, `getLendLeaseGoldPercent()`, `getLendLeaseAttitudeChange()`, `getLendLeaseAttitudeLimit()`, `isLendLeaseOpenBordersOnly()`, `isLendLeaseMilitaryOnly()`, `canLendLeaseTo(ePlayer)`, `CommandTypes.COMMAND_LEND_LEASE`.

```xml
<LendLease>
	<bLendLease>1</bLendLease>
	<iResearchPercent>25</iResearchPercent>
	<iGoldPercent>25</iGoldPercent>
	<iAttitudeChange>1</iAttitudeChange>
</LendLease>
```

## Vassals

### TraitInfo/bHumanCanBeVassal

- Value: boolean.
- A human player can become the vassal of an AI player (a peaceful vassal or surrender). The base game makes only a human a vassal of a human (it looks at the trait of the player that would become the vassal).
- An AI master accepts as it does between AIs: only if it is able to take over the war and peace of the vassal. Otherwise it accepts as it accepts a gift. The side of the vassal is a human, so that decision passes.
- After that it is the same as a vassal between humans in the base game: the vassal joins the wars of the master, cannot declare war or make peace alone, a peaceful vassal can end it after `PEACE_TREATY_LENGTH` turns, a surrendered vassal can end it when it meets the conditions for a vassal revolt, and the master cannot end it.
- The AI never asks a human to become a vassal or to surrender.
- Combine it with `bVassal` of `ConditionalFreeTraits`.
- Python: `CyPlayer.isHumanCanBeVassal()`, `CvTraitInfo.isHumanCanBeVassal()`.

### TraitInfo/FoundingVassal

- Value: a node (all tags optional; if you write the node the effect is on).
- When the player founds the first city, an AI civilization joins the game near it and joins the team as a permanent ally. With `bVassalState` 1 it becomes a vassal instead.

| Tag | Meaning |
|---|---|
| `CivilizationType` | The civilization that joins. |
| `LeaderType` | Its leader. |
| `HandicapType` | The difficulty of this AI (see below). |
| `iRange` | The distance from the first city (default 5, at least 1). |
| `CivilizationTypes` | A list of candidate civilizations. |
| `bTechCostMember` | 1 counts the joined AI in the research cost by the number of team members. |
| `bVassalState` (v3) | 1 makes the joined AI a vassal by agreement and not a member of the team (see below). |

- **When:** at the end of founding the city (after `PyOnCityFounded` and `CityFoundedUnits`). Only once for each player (even if the player loses all cities and founds again, and even if nothing happened). If several traits have it, the one with the smallest number is used. Barbarians and minor civilizations are excluded. In an advanced start it happens when the first city is placed (the AI stays even if the city is sold back).
- **Slot of the player:** a slot that has never joined, then the slot of a dead player (when its team is dead too), the same as the split of a colony. If there is no free slot nothing happens.
- **Civilization and leader:** the civilization and the leader may be combined freely. The value is not used if it is used by a player that has already joined, if it is barbarian, `NONE` or not written; then it is chosen automatically. With `CivilizationTypes`, if `CivilizationType` cannot be used or is not written, one is chosen at random from the unused civilizations in the list (`bAIPlayable` is not checked, so a civilization that you cannot choose can be a candidate). If all candidates are used, it is automatic. The text shows "one of A, B (random)". The automatic civilization is chosen as for the split of a colony: a civilization other than yourself that is unused and playable by the AI, preferring those with `DerivativeCiv`, then at random. The automatic leader is chosen at random from unused leaders: the leaders of that civilization first, then all leaders except the reserved ones (the leader of the civilization is chosen first even with the game option "Lead Any Civ" turned on, so that a joined civilization gets its own leader).
- **Reserved leaders:** the leaders that exist only in civilizations that have both `bPlayable` and `bAIPlayable` at 0 (the leaders of the civilizations that join, and barbarian leaders). Even with the game option "Lead Any Civ", they are not given to other civilizations. If the game gave one to an AI at the start, it is replaced by an unused leader (the leader of that civilization first); a leader chosen by a human stays.
- **Place:** land of the same continent within `iRange` tiles of the first city and at least 3 tiles away (at least `iRange` if that is less than 3), passable, with no owner, no unit and no tribal village. Of those, the tile with the highest value as a start position for the new AI (the value is 0 everywhere: the nearest tile). If there is no candidate nothing happens (it is checked before the player is added).
- **How it joins:** the player is added (as in the split of a colony), gets the starting gold, the start position, joins the team (like a permanent alliance: technologies, maps, contact and wars are shared), and gets units.
- **Units:** all the starting units that an AI of that difficulty has at the start of a game: the starting units of the civilization times (the era's `iStartingUnitMultiplier` + the `iAIStartingUnitMultiplier` of `HandicapType`), and defenders, workers and explorers, each the era's value + the value of the difficulty + the `iAI...` value of `HandicapType`. The kinds are decided by the technologies of the team. At Noble in the Ancient era: 1 settler and 1 explorer (a warrior or a scout). A game with an advanced start gives units, not points.
- **The difficulty of the AI:** it is the standard difficulty (Noble). If you write `HandicapType`, the AI bonuses of this AI (`iAITrainPercent`, `iAIGrowthPercent`, `iAIUnitCostPercent` and so on) are those of that difficulty instead of the game's. `NONE` or not written uses the game's difficulty, like the other AIs. (`iAIDeclareWarProb`, which works for the team, stays with the game's difficulty.) The research is shared by the team, so it does not change the research cost.
- **Effect on the team:** the joined AI is not counted in the research cost by the number of team members (`TECH_COST_EXTRA_TEAM_MEMBER_MODIFIER`) and not in the average difficulty of the team (used for the research cost), unless only the joined AIs are alive. With `bTechCostMember` 1 the joined AI is counted in the number of team members (as for a normal permanent alliance), and still not in the average difficulty. If one of the members of the team that did not join has a trait whose `FoundingVassal` has `bTechCostMember` 1, all the joined AIs of the team are counted. The text shows a line for it. Everything else follows the rules of team games (the traits of the AI leader that work for the team, the espionage cost that is multiplied by the number of members, and so on).
- **A vassal instead of an ally (`bVassalState`):** the joined AI keeps its own team and becomes a vassal with the rules of a colony that was set free. Technologies, maps and research are not shared, and the AI starts with the starting technologies of its civilization. It does not leave because of the balance of power. With an AI master, after 20 turns (twice `PEACE_TREATY_LENGTH`) it leaves when its attitude is at or below the `VassalRefuseAttitudeThreshold` of its leader (`CIV4LeaderHeadInfos.xml`). With a human master it never leaves by itself, whatever its attitude, but it may refuse a demand for a resource, which means war. Write `ATTITUDE_FURIOUS` there to make both less likely. `bTechCostMember` has no meaning. Nothing happens when the game option for no vassals is on or when the player is a vassal itself.
- The joined AI does not start `FoundingVassal` even if its traits have it. The hook for the start of the game (`PyOnGameStart`) is not called for the joined AI. If the leader of the joined AI has a trait with `TraitGain/RandomBasic`, it gets a basic trait at once when it joins (`iTurns` 0 gives one at random without replacing; used for the princes of the Holy Roman Empire).
- **Message:** "(Leader) of (Civilization) made a permanent alliance with (you) and joined the game" is shown to the players who know the team, and kept in the replay.
- Python: `CvTraitInfo.isFoundingVassal()`, `getFoundingVassalCivilization()`, `getFoundingVassalLeader()`, `getFoundingVassalHandicap()`, `getFoundingVassalRange()`, `getNumFoundingVassalCivilizations()`, `getFoundingVassalCivilizations(i)`, `isFoundingVassalTechCostMember()`, `isFoundingVassalState()`, `CyPlayer.getAIHandicapType()`, `isFoundingVassal()`.

```xml
<FoundingVassal>
	<CivilizationTypes>
		<CivilizationType>CIVILIZATION_EXAMPLE_A</CivilizationType>
		<CivilizationType>CIVILIZATION_EXAMPLE_B</CivilizationType>
	</CivilizationTypes>
	<HandicapType>HANDICAP_NOBLE</HandicapType>
	<iRange>6</iRange>
</FoundingVassal>
```

### TraitInfo/FoundingOverlord

- Value: a node (all tags optional; if you write the node the effect is on).
- When the player founds the first city, an AI civilization joins the game far away, and this player becomes its vassal (a vassal by trade). It is for a colony that later becomes independent.

| Tag | Meaning |
|---|---|
| `CivilizationType`, `LeaderType`, `HandicapType`, `CivilizationTypes` | The same as `FoundingVassal`. |
| `iMinAreaPlots` | How many land tiles another continent needs to be a place for the other civilization (v3). Default 20. |
| `iPeaceGoldenAgePercent` | Golden age (%) when the war of independence ends with a peace in which you did better than the master. Default 100. |
| `iCityGoldenAgePercent` | Golden age (%) when peace is made while you hold a city that you took from the master in this war. Default 200. |
| `iEliminateGoldenAgePercent` | Golden age (%) when you destroy the master without making peace. Default 300. |

- **When:** right after `FoundingVassal`, at the end of founding the first city. Once for each player. If several traits have it, the smallest number is used. Nothing happens when: the game option for no vassals is on, the player is already a vassal, there is no free slot, no civilization or leader is left, or there is no place.
- **Slot, civilization, leader, AI bonuses:** the same as `FoundingVassal`.
- **Technologies:** the same free technologies as at the start of a game (the `FreeTechs` and `AIFreeTechs` of the difficulty, the technologies of the eras before the start era, and the `FreeTechs` of the civilization). The technologies of the player are not inherited.
- **Place:** land, passable, with no owner, no unit and no tribal village. If a continent other than the one of the first city has `iMinAreaPlots` land tiles or more and has a candidate, only those are used (small islands are dropped). Of those, the tiles at least half as far as the farthest candidate are chosen, and from them the tile with the highest value as a start position. (The first idea, the farthest tile among those with at least half the best value, chose a small island at the north pole, so good land now comes before distance.)
- **Units:** the same as `FoundingVassal` (all the starting units of the AI). The `TraitGain/RandomBasic` of the leader is gained at once too.
- **Vassal:** the two meet, and then the player becomes a vassal in the same way as a colony (the state of a vassal and a saved trade). It appears in the trade list even for a human, and can be ended after `PEACE_TREATY_LENGTH` turns (the master cannot end it). `bHumanCanBeVassal` is not needed.
- **War of independence begins:** however the player leaves the vassalage, it is at war with the master. If the player cancels the trade, the master declares war after the trade is gone. If the player refuses a demand, the master declares war as in the base game. The player can also declare war on the master while still a vassal (from the time the vassal trade can be canceled, after `PEACE_TREATY_LENGTH` turns): the declaration in diplomacy, the confirmation when entering territory, and a request from another civilization to declare war all work. Other ways of leaving (the master becomes the vassal of another civilization, for example) make the master declare war at the start of the turn. A war with the master becomes a war of independence, and the turn it began is recorded. A message tells that it has begun.
- **War of independence ends** (only once):
  - You destroyed the master without making peace (the master died during the war): `iEliminateGoldenAgePercent`.
  - At peace, you hold a city that you took from the master in this war (a city founded by your own team does not count): `iCityGoldenAgePercent`.
  - At peace, your war success (units killed and cities captured raise it; a declaration of war resets it to 0) is greater than the master's: `iPeaceGoldenAgePercent`.
  - Any other peace: no golden age.
  - The golden age is a percent of the normal length. A message tells the result. If the master dies before the war of independence, it ends there (no golden age).
- The text shows a line for the civilization, the difficulty, the war of independence and the three results.
- Python: `CvTraitInfo.isFoundingOverlord()`, `getFoundingOverlordCivilization()`, `getFoundingOverlordLeader()`, `getFoundingOverlordHandicap()`, `getNumFoundingOverlordCivilizations()`, `getFoundingOverlordCivilizations(i)`, `getIndependencePeaceGoldenAgePercent()`, `getIndependenceCityGoldenAgePercent()`, `getIndependenceEliminateGoldenAgePercent()`, `CyPlayer.getFoundingOverlord()`, `getIndependenceState()` (0 none, 1 vassal, 2 war of independence, 3 ended). Any vassal can get the same war of independence from Python: `setIndependenceMaster` and `declareIndependence` ([python-api.md](python-api.md)).
- The AI does not make use of it: a colony that is an AI always accepts demands and never leaves by itself (that would need decision code in the AI).

```xml
<FoundingOverlord>
	<CivilizationType>CIVILIZATION_EXAMPLE_MOTHER_COUNTRY</CivilizationType>
	<iPeaceGoldenAgePercent>100</iPeaceGoldenAgePercent>
	<iCityGoldenAgePercent>200</iCityGoldenAgePercent>
	<iEliminateGoldenAgePercent>300</iEliminateGoldenAgePercent>
</FoundingOverlord>
```

### TraitInfo/PersonalUnion (v3)

- Value: a node (all tags optional; if you write the node the effect is on).
- When the player founds the first city, another civilization joins the game near it, in the same team. With `bPlayBoth` 1, a human in a single player game plays both civilizations. It is for a personal union: one ruler of two countries.

| Tag | Meaning |
|---|---|
| `CivilizationType` | The civilization that joins, even if it is already in the game. If you leave it out, a civilization that is not in the game is chosen. |
| `LeaderType` | Its leader. If you leave it out, or if the leader is already in the game, another leader is chosen. |
| `iRange` | The largest distance from the first city, in tiles. Default 5. |
| `iMinRange` | The smallest distance from the first city, in tiles. Default 3. If there is no place, it goes down to 3. |
| `bPlayBoth` | 1 lets a human also play the turns of the civilization that joined. Only in single player games. |
| `bShareGold` | 1 lets each of the two use the gold of the other while a trade network connects the two capitals. |
| `bShareBonuses` | 1 lets each of the two use the resources of the other while a trade network connects the two capitals. |

- **When:** right after `FoundingOverlord`, at the end of founding the first city. Once for each player. Nothing happens when there is no free slot, no leader is left, or there is no place.
- **Turns (`bPlayBoth`):** the turn of the civilization that joined comes right after the turn of the civilization with the trait. Then the others move. The screen changes to the civilization whose turn it is. The talks that the AIs begin come to the civilization with the trait. In hot seat and network games, and when an AI has the trait, an AI plays the civilization that joined.
- **Research:** shared, as in every team, and the cost of the technologies grows with the number of members (`TECH_COST_EXTRA_TEAM_MEMBER_MODIFIER`, +50% in the base game). It is shared even when the capitals are not connected.
- **Gold (`bShareGold`):** there are still two treasuries, and while the capitals are connected each player can use the sum. A payment takes the own gold first and what is missing from the other treasury.
- **Resources (`bShareBonuses`):** while the capitals are connected, the trade networks of both capitals count the resources of both civilizations. They are counted again at the start of each of the two turns.
- **Abilities of the civilization that joined:** all its traits work, `FoundingVassal` too (only `PersonalUnion` does not).
- **Destruction:** if one of the two is destroyed, the game goes on with the other one.
- The text shows lines for the civilization, the turns, the gold, the resources and the research.
- Python: `CvTraitInfo.isPersonalUnion()`, `getPersonalUnionCivilization()`, `getPersonalUnionLeader()`, `getPersonalUnionRange()`, `getPersonalUnionMinRange()`, `isPersonalUnionPlayBoth()`, `isPersonalUnionShareGold()`, `isPersonalUnionShareBonuses()`, `CyPlayer.getUnionPlayer()` (the number of the other one, -1 if there is none), `isUnionHead()` (the one with the trait), `isUnionHuman()` (a human plays both), `isUnionLinked()` (the capitals are connected), `getUnionBonus(eBonus)` (how many of the resource come from the other one)
- AI: two AIs play the two civilizations, as in a permanent alliance.

```xml
<PersonalUnion>
	<CivilizationType>CIVILIZATION_HOLY_ROMAN</CivilizationType>
	<LeaderType>LEADER_CHARLEMAGNE</LeaderType>
	<iRange>10</iRange>
	<iMinRange>6</iMinRange>
	<bPlayBoth>1</bPlayBoth>
	<bShareGold>1</bShareGold>
	<bShareBonuses>1</bShareBonuses>
</PersonalUnion>
```

### TraitInfo/SplitEmpire (v3)

This node changes when the player can grant independence to a colony. In the base game a whole landmass becomes independent, only one without the capital, with two or more cities and without the capital of another colony of the player.

| Tag | Meaning |
|---|---|
| `bSameArea` | The player can choose any city except the capital, also on the landmass of the capital. The chosen city becomes the capital of the new civilization. |
| `bColonyArea` | A landmass with the capital of a colony of the player can have more colonies. |
| `iRange` | With `bSameArea`, the cities of the player within this many tiles of the chosen city go with it. The default is 0, only the chosen city. |
| `iMinCities` | How many cities are needed. The default is 2 for a landmass and 1 for a chosen city. |
| `iMaxColonies` | How many colonies the player can have at the same time. The default and -1 mean no limit. |
| `CivilizationTypes` | What the new countries become: one of these civilizations, at random, while it is not in the game yet. When all of them have been used, and without this tag, the base game chooses. |

- The capital stays, and so does every city that is closer to the capital than to the chosen city. The distance also counts over water, so it works on islands.
- The new civilization is the same as a colony of the base game: an AI with all your technologies that is a voluntary vassal, with 2 defenders in each city. It uses one of the 18 player slots.
- `CivilizationTypes` can also hold civilizations that are not in the selection screen (`bPlayable` and `bAIPlayable` 0), so a trait can have countries of its own.
- Each vassal gives +1 happiness in every city of its master. Use `iMaxColonies` if that is too strong.
- A player who is a vassal cannot grant independence, and nobody can with the game option for no vassals.
- **How to use it:** press the button at the lower right of the domestic advisor. It shows a button for each group of cities that can become independent, with the names of the cities. When several cities lead to the same group, there is one button, and the city with the most people (the first name) becomes the capital. A group that the button for a whole landmass already offers has no button of its own.
- **Liberation:** with several colonies on one landmass, a city is liberated to the colony with the nearest capital.
- **AI:** in peace it gives away a group of cities whose maintenance is high for what they bring in, if 4 or more cities stay and the group is at most a third of its cities. It keeps holy cities, cities with a world wonder and cities it has not had for long. It stops doing this when it has 3 colonies.
- The text shows a line for each tag.
- Python: `CvTraitInfo.isSplitEmpire()`, `isSplitSameArea()`, `isSplitColonyArea()`, `getSplitRange()`, `getSplitMinCities()`, `getSplitMaxColonies()`, `getNumSplitCivilizations()`, `getSplitCivilization(i)`, `CyPlayer.isSplitSameArea()`, `isSplitColonyArea()`, `getSplitMaxColonies()`, `getNumColonies()`, `canSplitCity(pCity)`, `splitEmpireCity(pCity)`.

```xml
<SplitEmpire>
	<bSameArea>1</bSameArea>
	<bColonyArea>1</bColonyArea>
	<iRange>4</iRange>
	<iMaxColonies>3</iMaxColonies>
	<CivilizationTypes>
		<CivilizationType>CIVILIZATION_CELT</CivilizationType>
		<CivilizationType>CIVILIZATION_VIKING</CivilizationType>
	</CivilizationTypes>
</SplitEmpire>
```

### TraitInfo/VassalLoyalty (v3)

This node keeps the vassals of the player from leaving by themselves. Write it in a trait of the master.

| Tag | Meaning |
|---|---|
| `bAllVassals` | 1 for all vassals. 0 (the default) for the vassals that came out of the player only: its colonies, and the civilizations of `bVassalState` in `FoundingVassal`. |
| `bNoIndependence` | A vassal cannot end the vassal state itself. An AI vassal also never refuses a demand for a resource. |
| `iAttitude` | Added to the attitude of the AI vassals towards the player. |

- Write `bNoIndependence` to stop it completely, or `iAttitude` to make it less likely. Both together work too.
- In the base game an AI vassal of a human never leaves by itself, whatever its attitude. For a human the main gain is that no demand is refused. With an AI master the node decides whether the vassal leaves.
- Even with `bNoIndependence` a vassal becomes free when its master becomes a vassal of another civilization. The war of independence of `FoundingOverlord` also stays possible.
- The tooltip of the leader name of the vassal shows that it cannot leave, and the line of the attitude.
- Python: `CvTraitInfo.isVassalLoyaltyAll()`, `isVassalNoIndependence()`, `getVassalLoyaltyAttitude()`, `CyTeam.isVassalNoIndependence(eMaster)`.

```xml
<VassalLoyalty>
	<bAllVassals>1</bAllVassals>
	<bNoIndependence>1</bNoIndependence>
</VassalLoyalty>
```

### TraitInfo/MultipleMasters (v3)

With this node the player can be the vassal of several civilizations at the same time. Write it in a trait of the vassal. The node itself turns the effect on, and every tag in it is optional. A human player also needs `bHumanCanBeVassal` to become the vassal of an AI.

| Tag | Meaning |
|---|---|
| `iMaxMasters` | The most masters at the same time. The default is -1, no limit. |
| `TechType` | With this technology the player can become a vassal even if the master does not know Feudalism. Without the tag it is as in the base game. |
| `iTradeCommercePercent` | The capital gets this percent of the commerce that each master has from its foreign trade routes. The master loses nothing. |
| `bNoUnhappiness` | No unhappiness from being a vassal. |
| `iHappiness`, `iHealth` | Happiness and health in every city for each master (0 or more). |
| `iMaxBonusMasters` | The most masters that count for the commerce, happiness and health. The default is -1, no limit. For the commerce the masters with the most trade count first. |

- The vassal stays out of a war between its masters and remains the vassal of both. It also stays out of wars with the other vassals of its masters.
- It joins every other war of a master, as in the base game. The other masters are not drawn into that war.
- When someone declares war on the vassal, all masters join. When it refuses a tribute and is at war with one master, the other masters join on its side.
- When one master makes peace, the war goes on while another master still fights. A war that no master fights any more ends.
- The player cannot become the vassal of a civilization that is at war with one of its masters until that war is over.
- The node does not cover capitulation. A civilization that has capitulated cannot take a second master.
- A master cannot declare war on its own vassal, so more masters also mean fewer possible attackers. If that is too strong, write `iMaxMasters` or `iMaxBonusMasters`.
- More masters also demand more tributes. `iTributeDemandTurns` makes them rarer (the interval is shared by all masters).
- **AI:** an AI with this trait offers to become a vassal to every civilization that is at least as strong as itself and that it does not dislike, however far away. `VassalRefuseAttitudeThreshold` of the leader sets the attitude.
- The text shows a line for each tag.
- Python: `CvTraitInfo.isMultipleMasters()`, `getMaxMasters()`, `getMastersTech()`, `getMasterTradePercent()`, `isNoMasterUnhappiness()`, `getMasterHappiness()`, `getMasterHealth()`, `getMaxBonusMasters()`, `CyTeam.isMultipleMasters()`, `getNumMasters()`, `getMaxMasters()`, `canTakeMaster(eMaster)`, `isVassalNeutral(eTeam)`, `CyPlayer.getMasterHappiness()`, `getMasterHealth()`, `getMasterTradeCommerce()`.

```xml
<bHumanCanBeVassal>1</bHumanCanBeVassal>
<MultipleMasters>
	<TechType>TECH_WRITING</TechType>
	<iTradeCommercePercent>25</iTradeCommercePercent>
	<bNoUnhappiness>1</bNoUnhappiness>
	<iHappiness>1</iHappiness>
	<iHealth>1</iHealth>
	<iMaxBonusMasters>3</iMaxBonusMasters>
</MultipleMasters>
```

### TraitInfo/Submission (v3)

This node changes when an AI capitulates. In the base game an AI capitulates only during a war. In peace its attitude decides whether it becomes a vassal.

| Tag | Meaning |
|---|---|
| `bBeforeWar` | The player can demand "Capitulation" from an AI in a trade in peace too. The attitude of the AI does not matter, only the difference in power. |
| `iPowerModifier` | When an AI decides whether to capitulate or to become a vassal, the power of the player counts this many percent higher. It also works for a capitulation during a war and for the voluntary vassals of peace. |

- In peace an AI capitulates if 1.4 times its power is at most the average of all civilizations, and at most two thirds of the power of the player. The power of the player counts half if it cannot attack the AI by land.
- An AI that is too far away refuses, and so does one whose wars or peace treaties do not fit. This is the same as for the vassals of the base game.
- An AI that capitulates is the same as a vassal that capitulated in a war.
- As in the base game, vassals need Feudalism. To use the node from the start, write `bVassalStateTrading` of `Abilities` too.
- **AI:** an AI that plans a war against another AI demands its capitulation before it declares war, and drops the war if the other accepts. It does not ask a human.
- The text shows a line for each tag.
- Python: `CvTraitInfo.isSubmissionBeforeWar()`, `getSubmissionPowerModifier()`, `CyTeam.isSubmissionBeforeWar()`.

```xml
<Submission>
	<bBeforeWar>1</bBeforeWar>
	<iPowerModifier>50</iPowerModifier>
</Submission>
```

### TraitInfo/iTributeDemandTurns

- Value: int (turns).
- An AI master demands a resource from this player at most once in N turns (adjusted by `iGrowthPercent` of the game speed). The base AI master demands a resource every turn if the vassal can trade one that the master does not have. This works for any master of the player.
- The last turn of a demand is saved. The contents of the demand, and the declaration of war when it is refused, are as in the base game.
- The text shows a line for it.
- Python: `CvTraitInfo.getTributeDemandTurns()`, `CyPlayer.getTributeDemandTurns()` (after the adjustment), `isTributeDemandWaiting()`.

## War and peace

### TraitInfo/iNonAggressionTurns (v3)

- Value: int (turns), at normal speed. It is adjusted by `iGrowthPercent` of the game speed. Without it 0, and the player cannot make the pact.
- The player can sign a "Non-Aggression Pact" with another civilization in a trade. For that number of turns neither side can declare war on the other. The trade screen shows "Non-Aggression Pact (20 Turns)" under the heading "Treaties". As with Open Borders, it is put on both sides at once.
- One side with the trait is enough. If both have it, the longer pact counts.
- It needs no technology and is possible from the first contact. It is not possible during a war, while there is a pact already, if one of the two is a vassal, within a team, or with a game option that forbids changing war and peace.
- It works as the peace treaty of the base game, so everything that asks whether war can be declared keeps to it (the AI, a request to join a war, events, crusades, `ProvokeWar` and so on). When a civilization with a defensive pact is attacked, its partner does not join the war if it has a non-aggression pact with the attacker.
- The pact ends by itself when its turns are over, and can then be signed again. Until then neither side can cancel it. Traded together with other items, the pact becomes a deal of its own, so the other items stay when it ends.
- The pact ends when one side becomes the vassal of another civilization. The wars that the base game starts without asking whether war can be declared (for example a vassal that joins the war of its master) are not stopped, and end the pact too.
- **AI:** attitude and military power decide whether the AI accepts. Pleased or better: it accepts. Cautious: it refuses only if its power is more than 1.5 times the power of the other side. Annoyed: it accepts only if the power of the other side is at least 1.1 times its own. Furious: it refuses. It also refuses its worst enemy and anyone it plans a war against. The AI may offer the pact itself (chance of 1/20 per turn) if it is at war or plans a war somewhere, if it is Pleased or better, or if the power of the other side is at least 1.1 times its own.
- The tooltip of the leader name shows "Non-Aggression Pact: 12 turns left". The players who know both civilizations get a message when a pact is signed.
- The text shows a line for it.
- Python: `CvTraitInfo.getNonAggressionTurns()`, `CyPlayer.getNonAggressionTurns(ePlayer)` (the turns of a pact signed now), `CyTeam.getNonAggressionTurnsLeft(eTeam)`, `isNonAggressionPact(eTeam)`. The item of a trade is `TradeableItems.TRADE_NON_AGGRESSION`.

```xml
<iNonAggressionTurns>20</iNonAggressionTurns>
```

### TraitInfo/ProvokeWar (v3)

The player can provoke an AI civilization into declaring war. A node with three tags:

| Tag | Meaning |
|---|---|
| `OptionText` | The text key of the option in the talk. Without it "Provoke them into war. (THEY DECLARE WAR)". |
| `MessageText` | The text key of the message shown when war is declared. `%s1` is the name of the player and `%s2` the name of the other side. Without it "... has provoked ... into a declaration of war!". |

- The option appears in the talk with an AI leader, after "Let's discuss something else...". When it is chosen, that civilization declares war on the player at once. It costs nothing and can be used as often as it appears.
- The other side declared the war, so the rules of the base game apply to it: the partners of the player with a defensive pact join the war, the defensive pacts of the other side are canceled, and the loss of attitude for declaring a war falls on the other side. The vassals of the other side join it.
- The option does not appear while the other side cannot declare war (during a peace treaty or a non-aggression pact, when already at war, and so on). It cannot be used on human players, vassals or barbarians, nor while the player is a vassal.
- **AI:** an AI with the trait uses it when it starts a war, instead of declaring war itself. On those it cannot provoke (humans, for example) it declares war as usual.
- The text shows a line that begins with `OptionText`.
- Python: `CvTraitInfo.isProvokeWar()`, `getProvokeWarOptionText()`, `getProvokeWarMessageText()`, `CyPlayer.canProvokeWar(eTarget)`, `provokeWar(eTarget)`, `getProvokeWarOptionKey()`.

```xml
<ProvokeWar>
	<OptionText>TXT_KEY_TRAIT_EXAMPLE_INSULT</OptionText>
	<MessageText>TXT_KEY_TRAIT_EXAMPLE_INSULT_MESSAGE</MessageText>
</ProvokeWar>
```

### TraitInfo/HireWar (v3)

A node that makes the deals in which an AI declares war for you (a deal of the base game) stronger. It can also turn them into a contract: the AI fights, and you get the cities that it takes. Every tag is optional.

| Tag | Value | Meaning |
|---|---|---|
| `bIgnoreAttitude` | boolean | The AI does not refuse because of its attitude toward you or toward the target. It still refuses as in the base game when it is too weak or has another war (or plans one). |
| `iPriceModifier` | int (%) | The price of the declaration of war. -50 is half price. |
| `iMaxCities` | int | How many of the cities that the hired AI takes from the target in that war go to this player, the first ones first. 0: none, -1: all. |
| `CityCondition` | node | Which cities go to this player: the same node as in [CityEffects](trait-cities.md). It is checked while the hired AI holds the city, so use the conditions of the place (such as `bCoastal`), of the population, or `bFormerCapital`. Without it: every city. |
| `iGarrison` | int | The number of defenders that come with each of these cities. |
| `iTurns` | int | The length of the contract (turns at normal speed, scaled by the game speed). 0: until that war ends. |
| `bTotalWar` | boolean | The hired AI wages a total war. With 0, the limited war of the base game. |

- A city changes hands at the start of your turn. It keeps its buildings and has no period of revolt. A city that the target takes back before that, and the last city of the hired civilization, do not change hands. The hired AI does not raze a city that goes to you.
- The contract ends when you have got the number of cities, when the two civilizations make peace, when one of them is destroyed, when `iTurns` are over, or when you and the hired civilization are at war.
- As in the base game, the target remembers who brought the war on it. You are not at war with the target.
- There is no contract about cities when you hire a human in a multiplayer game.
- **AI:** an AI with a trait with `iMaxCities` pays other AIs with gold (and a technology if the gold is not enough) to attack the cities of a civilization it does not like.
- In the diplomacy screen, the item for the declaration of war shows a guide price and the cities you get. The name of the hired leader shows the contract.
- Python: `CvTraitInfo.isHireWarIgnoreAttitude()`, `getHireWarPriceModifier()`, `getHireWarMaxCities()`, `getHireWarGarrison()`, `getHireWarTurns()`, `isHireWarTotal()`, `CyPlayer.getHireWarPriceModifier()`, `getHireWarCitiesLeft(eHiredTeam, eTargetTeam)`.

```xml
<HireWar>
	<bIgnoreAttitude>1</bIgnoreAttitude>
	<iMaxCities>1</iMaxCities>
	<CityCondition>
		<bCoastal>1</bCoastal>
	</CityCondition>
	<iGarrison>2</iGarrison>
</HireWar>
```

### TraitInfo/Marriage (v3)

The player can make a royal marriage in a deal and inherits cities of the other side when it ends. The diplomacy screen shows "Royal Marriage (N Turns)" under "Treaties". The side with the trait inherits (both sides, if both have it).

| Tag | Value | Meaning |
|---|---|---|
| `iTurns` | int | How long the marriage lasts (turns at normal speed, scaled by the game speed). Required, 1 or more. |
| `AttitudeThreshold` | `ATTITUDE_*` | An AI agrees with this attitude or a better one. Without the tag it agrees unless it is furious. |
| `iAttitudeChange` | int | Added to the attitude of both sides during the marriage. |
| `iMinCities` | int | The other side must have at least this number of cities to marry and to be inherited from (2 at least). |
| `iMaxCities` | int | How many cities the player inherits at the end, the ones closest to its own capital first. Never the capital of the other side. 0: none, -1: all but the capital. |
| `bExtinction` | boolean | If someone else conquers the capital of the other side (an AI) during the marriage, the player inherits all the cities it has left. |
| `iGarrison` | int | The number of defenders that come with each inherited city. |

- There is only one marriage with each civilization in a game. Marriages with several civilizations at the same time are possible. No technology is needed (use `PrereqTech` of the trait if you want one).
- A war between the two ends the marriage, and nothing is inherited. The marriage itself does not forbid a declaration of war.
- The cities change hands at the start of the turn of the side that inherits. They keep their buildings and have no period of revolt.
- A player in the One City Challenge cannot inherit.
- **AI:** it does not marry a civilization that it plans to attack, or its worst enemy. It asks for nothing in return when it agrees. An AI with the trait proposes marriages itself, to a human with some gold on top, and starts no war with the other side during the marriage.
- The item in the diplomacy screen shows the city that would be inherited as things stand. The name of the leader shows the turns left.
- Python: `CvTraitInfo.getMarriageTurns()`, `getMarriageAttitudeThreshold()`, `getMarriageAttitudeChange()`, `getMarriageMinCities()`, `getMarriageMaxCities()`, `isMarriageExtinction()`, `getMarriageGarrison()`, `CyPlayer.canMarry(ePlayer)`, `isMarried(ePlayer)`, `getMarriageTurns(ePlayer)`.

```xml
<Marriage>
	<iTurns>30</iTurns>
	<AttitudeThreshold>ATTITUDE_PLEASED</AttitudeThreshold>
	<iAttitudeChange>2</iAttitudeChange>
	<iMinCities>3</iMinCities>
	<iMaxCities>1</iMaxCities>
	<bExtinction>1</bExtinction>
	<iGarrison>1</iGarrison>
</Marriage>
```

### TraitInfo/PeaceTribute (v3)

When a war that went in the player's favor ends with peace, the enemy pays a tribute in citizens: the population of its biggest city goes down, and that of the player's capital goes up.

| Tag | Value | Meaning |
|---|---|---|
| `iTurns` | int | The turns between two payments (turns at normal speed, scaled by the game speed). Required. |
| `iPayments` | int | How often the enemy pays. 1 when left out. |
| `iPopulation` | int | The population of each payment. 1 when left out. |
| `iMinWarSuccess` | int | How much more war success than the enemy the player needs. 1 when left out. |

- The base game counts the war success for each war: 4 for a won attack, 3 for a won defense, 1 for a captured unit, 10 for a conquered city.
- The first payment comes on the turn after the peace. It does not matter who declared the war.
- A city keeps at least 1 population. If all cities of the enemy have only 1, nothing comes this time.
- Another war between the two ends the tribute.
- The help of the leader's name shows the payments left and the turns until the next one. For an enemy, a player with the trait also sees how much war success is still missing.
- **AI:** an AI with the trait gets its tributes by itself. It decides about peace as in the base game.
- Python: `CvTraitInfo.getPeaceTributeTurns()`, `getPeaceTributePayments()`, `getPeaceTributePopulation()`, `getPeaceTributeMinWarSuccess()`, `CyPlayer.getTributePaymentsLeft(ePayer)`, `getTributeTurnsLeft(ePayer)`, `getTributeWarSuccessLeft(eTeam)`.

Example: 1 population three times, 9 turns apart.

```xml
<PeaceTribute>
	<iTurns>9</iTurns>
	<iPayments>3</iPayments>
	<iPopulation>1</iPopulation>
	<iMinWarSuccess>10</iMinWarSuccess>
</PeaceTribute>
```

### TraitInfo/JustWar (v3)

The game checks whether the player has a cause against an enemy, and gives advantages in a war with a cause (a just war). The screen shows whether a war would be just before the player declares it.

| Tag | Value | Meaning |
|---|---|---|
| `bDefense` | boolean | Cause of defense: the enemy declared war on the player. |
| `bRecovery` | boolean | Cause of recovery: the enemy holds a city that was the player's. |
| `bPunishment` | boolean | Cause of punishment: the enemy declared war on another civilization, and that war goes on. |
| `bNoWarWeariness` | boolean | The war weariness from a just war makes nobody unhappy. |
| `bNoAttitudePenalty` | boolean | The friends of an enemy do not mind that the player declares war on it with a cause. |

- Only the causes that you write count. Without any of them no war is just.
- The combat strength comes from `ConditionalCombat/iJustWar` of a promotion (percent for each cause, [promotion-combat.md](promotion-combat.md)). Give the promotion to the units with the free promotions of the trait.
- **Recovery:** a city that the player gave away in a deal, as a gift or by a marriage, and the cities of a colony that the player freed, do not count. A city that was bought by spies or assigned by a resolution does.
- **Punishment:** the civilization that was attacked must be one that the player has met and is not at war with. It does not count if it is also fighting a war that it began itself.
- A master and its vassals are one side. A cause against one of them works against all of them. There is no cause against the barbarians.
- War weariness itself still adds up, and makes people unhappy as soon as the war is no longer just.
- The enemy itself resents the declaration of war as in the base game.
- The player with the trait sees "Just war (+20% strength): defense (they declared war on us), recovery (they hold The Hague)" or "Not a just war": in the popup that confirms a declaration of war, over the name of a civilization in the scoreboard, in the diplomacy screen (the options to declare war and to agree to join a war), and in the popup of a resolution that asks for a war.
- **AI:** it is less likely to declare a war without a cause, and more likely to declare one with a cause. The price for which an AI joins a war is lower with a cause and higher without one.
- Python: `CvTraitInfo.isJustWar()`, `isJustWarDefense()`, `isJustWarRecovery()`, `isJustWarPunishment()`, `isJustWarNoWarWeariness()`, `isJustWarNoAttitudePenalty()`, `CyPlayer.hasJustWarTrait()`, `getJustWarCauses(eTeam)` (the causes of now, added up: defense 1, recovery 2, punishment 4), `isJustWar(eTeam)`, `getJustWarCombatPercent(eTeam)`, `getJustWarCausesText(eTeam)`, `CyCity.isCededBy(ePlayer)` (whether the player gave the city away).

```xml
<JustWar>
	<bDefense>1</bDefense>
	<bRecovery>1</bRecovery>
	<bPunishment>1</bPunishment>
	<bNoWarWeariness>1</bNoWarWeariness>
	<bNoAttitudePenalty>1</bNoAttitudePenalty>
</JustWar>
```

## Resolutions (Apostolic Palace, United Nations and International Congress)

Tags for the vote sources (the Apostolic Palace `DIPLOVOTE_POPE`, the United Nations `DIPLOVOTE_UN` and the International Congress of this mod, `DIPLOVOTE_CONGRESS`): two trait tags, and four tags of the resolutions in `CIV4VoteInfo.xml` (a copy of the base game file; its schema is `CIV4GameInfoSchema.xml`). You add a resolution as in the base game, by appending a `VoteInfo` to the end.

### TraitInfo/Excommunication

- Value: a node with `AttitudeThreshold` (`ATTITUDE_FURIOUS` to `ATTITUDE_FRIENDLY`). Without it the player cannot excommunicate. With several traits the most lenient value counts.
- In the excommunication resolution (`VoteInfo/Excommunication` below), a player can be chosen as the target if the attitude of the player with the trait toward them is at or below this value. Other conditions: a living civilization of another team (not barbarians or minor civs), met, with the same state religion as yours.
- **How the attitude is counted:** for an AI it is its normal attitude. For a human it is the memory part only, so it starts at Cautious toward everyone and moves only by what the others have done.
- When the AI makes a demand of a human player with this trait (tribute, help, conversion, civic, joining a war, stopping trade), the human gets one "you made an arrogant demand" memory of that AI, whether they accept or refuse (the base game records it only on the AI side).
- The attitude text of diplomacy shows your attitude toward the other and whether they can be excommunicated.
- Python: `CyPlayer.getExcommunicationAttitude()`, `canExcommunicate(eTarget)`, `getExcommunicationJudgeAttitude(eTarget)`, `CvTraitInfo.getExcommunicationAttitude()`.

```xml
<Excommunication>
	<AttitudeThreshold>ATTITUDE_ANNOYED</AttitudeThreshold>
</Excommunication>
```

### TraitInfo/VoteSources

- Value: a node with effects per vote source. All three children can be left out.

| Tag | Value | Meaning |
|---|---|---|
| `AlwaysSecretaryGeneral` | list of `<DiploVoteType>` | While that body is active and the player with the trait is a full member, their team is always the Secretary General (the Pope for the Apostolic Palace), and no election is held. If they are no longer a full member, the base game rules apply again. |
| `ExtraVotes` | list of `<ExtraVote>` (`<DiploVoteType>`, `<iPercent>`) | While they have votes in that body, they also have this percent of the total base votes of all players. It does not apply to victory resolutions. |
| `IntervalPercents` | list of `<IntervalPercent>` (`<DiploVoteType>`, `<iPercent>`) | While the team of the player with the trait is the Secretary General, the interval between resolutions of that body changes by this percent (-50 halves it). |

- The values of several traits are added (`AlwaysSecretaryGeneral` is on if any trait has it).
- Python: `CyPlayer.isAlwaysSecretaryGeneral(eVoteSource)`, `getVoteSourceExtraVotesPercent(eVoteSource)`, `getVoteSourceIntervalPercent(eVoteSource)`, and the functions of the same names of `CvTraitInfo`.

```xml
<VoteSources>
	<AlwaysSecretaryGeneral>
		<DiploVoteType>DIPLOVOTE_POPE</DiploVoteType>
	</AlwaysSecretaryGeneral>
	<ExtraVotes>
		<ExtraVote>
			<DiploVoteType>DIPLOVOTE_POPE</DiploVoteType>
			<iPercent>20</iPercent>
		</ExtraVote>
	</ExtraVotes>
	<IntervalPercents>
		<IntervalPercent>
			<DiploVoteType>DIPLOVOTE_POPE</DiploVoteType>
			<iPercent>-50</iPercent>
		</IntervalPercent>
	</IntervalPercents>
</VoteSources>
```

### VoteInfo/PrereqOrTraits

- Value: list of `<TraitType>`. Can be left out.
- The resolution is offered only while a player of the Secretary General's team has one of the traits.

### VoteInfo/Excommunication

- Value: a node. A resolution with it is an excommunication resolution.

| Tag | Value | Meaning |
|---|---|---|
| `iAnarchyTurns` | int | Turns of anarchy of the excommunicated civilization when it passes (multiplied by the percent of the game speed, rounded up). |
| `iUnhappiness` | int | Unhappiness in cities with the religion of the resolution. |
| `iAttitudeChange` | int (negative) | Attitude of the players of other teams whose state religion is that religion. |
| `iDecayTurns` | int | Every this many turns (multiplied by the percent of the game speed) the unhappiness and the attitude go 1 step back to 0. 0 means they never go back. When both are 0 the excommunication ends. |
| `bStopTrading` | boolean | All deals with the voting members are canceled, and no new ones can be made during the excommunication. Peace can still be made. Peace deals and vassal deals stay. |

- **Choices:** one for each full member that the Secretary General's team can excommunicate by `TraitInfo/Excommunication`.
- **When it passes:** during the excommunication the civilization has 0 votes in resolutions of that body (it stays a member) and cannot be excommunicated again. The Secretary General forgets the "arrogant demand" memory of them. If it fails, nothing happens. It cannot be defied.
- **The AI vote:** the target votes no. Others vote yes if they can excommunicate the target themselves, or if their attitude toward the target is Cautious or worse. An AI Secretary General prefers an excommunication choice that it votes for.
- The unhappiness text of cities and the attitude text show a line for the excommunication and the turns left.
- Python: `CyPlayer.getExcommunicationReligion()`, `getExcommunicationUnhappiness()`, `getExcommunicatedAttitude(eFromPlayer)`, `isExcommunicated(eVoteSource)`, `isExcommunicationTradeBanned(ePlayer)`, `getExcommunicationTurnsLeft()`. To excommunicate without a vote and to lift it: `excommunicate(eVote, eVoteSource)` and `liftExcommunication()` ([python-api.md](python-api.md)).

```xml
<Excommunication>
	<iAnarchyTurns>2</iAnarchyTurns>
	<iUnhappiness>3</iUnhappiness>
	<iAttitudeChange>-4</iAttitudeChange>
	<iDecayTurns>10</iDecayTurns>
	<bStopTrading>1</bStopTrading>
</Excommunication>
```

### VoteInfo/Crusade

- Value: a node. A resolution with it is a crusade resolution. Unlike the war resolution of the base game (`bForceWar`), it can be used against a heathen you are not at war with.

| Tag | Value | Meaning |
|---|---|---|
| `bNoStateReligion` | boolean | A civilization without a state religion counts as a heathen. |
| `iTurns` | int | Turns of the crusade (multiplied by the percent of the game speed). 0 means only the declaration of war, without the effects below. |
| `bNoPeace` | boolean | During the crusade, its members and the heathen cannot make peace. |
| `PromotionType` | promotion | During the crusade the units of its members (those with a combat class) have it, also units made meanwhile. |
| `iAttitudeChange` | int | Attitude of the members toward the heathen during the crusade. |
| `AttitudeThreshold` | attitude | The AI votes yes if its attitude toward the heathen is at or below this (omitted: Cautious). |
| `iDefyMemoryCount` | int | The other voting members remember a civilization that defied it as "refused to help in a war" this many times. |
| `bSecretaryGeneralNoWar` | boolean | The Secretary General's team does not declare war. |
| `iCooldownTurns` | int | Turns after the crusade ends during which no crusade against the same civilization is offered (multiplied by the percent of the game speed). |
| `CrusaderTraits` | list of `TraitType` | Traits that each member has during the crusade. A member that is no longer at war with the heathen loses them. Their `PyOnGained` and `PyOnLost` work as hooks for joining and leaving. |
| `TargetTraits` | list of `TraitType` | Traits that the heathen has during the crusade. |
| `bEndOnConversion` | boolean | The crusade ends early when the heathen makes the religion of the crusade its state religion. |

- **Choices:** one for each heathen, a civilization that is all of: not a full member, not a vassal, with a state religion other than that of the resolution, without a crusade against it, and met by a full member of another team that is at war with it or can declare war on it. A body without a religion (the United Nations) offers none.
- **When it passes:** the voting members that did not defy it declare war (those that cannot do so stay out). They and the civilizations already at war with the heathen are its members. When the time runs out or the heathen is destroyed, a message appears (the war goes on).
- **Defying:** a member not at war with the heathen can defy it (the Secretary General and the heathen cannot). The civilization that defies does not join, gets unhappiness in its cities, but stays a member.
- **The AI vote:** the heathen votes no. A member that has not met the heathen abstains. One at war with it votes yes. One whose state religion is that of the resolution votes yes if its attitude toward the heathen is at or below `AttitudeThreshold`. An AI that is Pleased or better with the heathen, not at war with it, and not Friendly with the Secretary General defies.
- **Without a vote:** a hook can start a crusade with the effects of a resolution, and choose who joins: `CyPlayer.startCrusade` and the common function `startCrusade` ([python-api.md](python-api.md)). A resolution with empty `DiploVotes` is never proposed, so it can hold the effects of a crusade that only Python starts.
- Python: `CyPlayer.getCrusadeVote()`, `getCrusadeTurns()`, `getCrusadeCooldown()`, `getCrusadeReligion()`, `isCrusader(ePlayer)`, `getCrusadeAttitude(eFromPlayer)` (called on the heathen).

```xml
<Crusade>
	<bNoStateReligion>1</bNoStateReligion>
	<iTurns>10</iTurns>
	<bNoPeace>1</bNoPeace>
	<PromotionType>PROMOTION_EXAMPLE_CRUSADER</PromotionType>
	<iAttitudeChange>-2</iAttitudeChange>
	<AttitudeThreshold>ATTITUDE_CAUTIOUS</AttitudeThreshold>
	<iDefyMemoryCount>2</iDefyMemoryCount>
	<bSecretaryGeneralNoWar>1</bSecretaryGeneralNoWar>
	<iCooldownTurns>20</iCooldownTurns>
	<CrusaderTraits>
		<TraitType>TRAIT_EXAMPLE_CRUSADER</TraitType>
	</CrusaderTraits>
	<TargetTraits>
		<TraitType>TRAIT_EXAMPLE_HEATHEN</TraitType>
	</TargetTraits>
	<bEndOnConversion>1</bEndOnConversion>
</Crusade>
```

### VoteInfo/Law (v3)

- Value: a node. With it, the resolution is a law. Once it passes, it stays in force for every civilization until it is repealed.

| Tag | Value | Meaning |
|---|---|---|
| `iRepealThreshold` | int | The percent of the votes that repeals the law. Default 51. The percent that makes the law is `iPopulationThreshold`. |
| `GameOptions` | list of `GameOptionType` | These game options are on while the law is in force. |
| `bFreeSeas` | boolean | The ships of every civilization can enter the waters of the others without open borders. Not their ports. |
| `bNoNewWars` | boolean | No civilization can declare war on another (only on the barbarians). The wars of today go on. |
| `bNoNewVassals` | boolean | No civilization can become a vassal, and no colonies can be freed. The vassals of today stay vassals. |
| `bNoSpyMissions` | boolean | Spies cannot carry out missions. What espionage points show does not change. |
| `bNoHiddenNationality` | boolean | No unit hides its nationality (privateers, and the promotion tag `bHiddenNationality`). Such units can attack only enemies at war. |

- The base game tags `bFreeTrade`, `iTradeRoutes`, `bNoNukes` and `ForceCivics` also work as effects of a law. They end with the law.
- **The proposal:** the Secretary General of the vote source (the chair) chooses one thing: to make a law, or to repeal one that is in force. A law that would change nothing in this game is not offered (for example when its game option was on from the start).
- **The vote:** nobody can defy a law that passed. It binds the civilization of the chair too.
- **Settings that do not fit:** a law does not turn on a game option that contradicts the settings of the game (such as permanent alliances in an Always War game).
- **The end:** when no building of the vote source is left in the world, all its laws end.
- `Help` (after `Description` of the `VoteInfo`, optional): the text key of an extra line. It is shown after the automatic lines.
- **AI:** it votes yes if it is Friendly with the chair. Otherwise it decides by its own interest: its rank in power, technologies, culture and espionage, its coastal cities, its war plans and its leader. It abstains when it does not care. An AI chair proposes a law that is good for itself and is likely to pass.
- Python: `CyGame.isVotePassed(eVote)` (for a law: whether it is in force), `isLaw(eVote)`, `getLawHelp(eVote)`, `isFreeSeas()`, `isNoNewWars()`, `isNoNewVassals()`, `isNoSpyMissions()`, `isNoHiddenNationality()`.

```xml
<iPopulationThreshold>75</iPopulationThreshold>
...
<Law>
	<iRepealThreshold>51</iRepealThreshold>
	<GameOptions>
		<GameOptionType>GAMEOPTION_NO_CITY_RAZING</GameOptionType>
	</GameOptions>
	<bNoNewWars>1</bNoNewWars>
</Law>
```

#### The International Congress (DIPLOVOTE_CONGRESS) (v3)

`CIV4VoteSourceInfos.xml` has a third vote source, the International Congress (a session every 10 turns). To use it, write `DIPLOVOTE_CONGRESS` in the `DiploVoteType` of a building. No resolution of this vote source elects a Secretary General, so there is no election: the owner of the building is the chair. When the city of the building is captured, its new owner is the chair.

`CIV4VoteInfo.xml` has nine laws for the congress. All of them need 51% of the votes by population (the Renunciation of War 75%), and 51% to be repealed. Without a building of the congress in the game, they do nothing.

| Law | Effect |
|---|---|
| `VOTE_LAW_FREE_SEAS` (Freedom of the Seas) | `bFreeSeas` and `bFreeTrade` |
| `VOTE_LAW_NO_RAZING` (Protection of Cities) | `GAMEOPTION_NO_CITY_RAZING` |
| `VOTE_LAW_NO_TECH_BROKERING` (Protection of Inventions) | `GAMEOPTION_NO_TECH_BROKERING`. Technologies acquired before the law can still be traded. |
| `VOTE_LAW_NO_CITY_FLIPPING` (Territorial Integrity) | `GAMEOPTION_NO_CITY_FLIPPING` |
| `VOTE_LAW_NO_NEW_WARS` (Renunciation of War) | `bNoNewWars` |
| `VOTE_LAW_PERMANENT_ALLIANCES` (Collective Security) | `GAMEOPTION_PERMANENT_ALLIANCES` |
| `VOTE_LAW_NO_NEW_VASSALS` (Ban on Vassalage) | `bNoNewVassals` |
| `VOTE_LAW_NO_SPY_MISSIONS` (Ban on Espionage) | `bNoSpyMissions` |
| `VOTE_LAW_NO_HIDDEN_NATIONALITY` (Ban on False Flags) | `bNoHiddenNationality` |

A building for the congress. For `bPrereqMetAllCivs`, see [building-civ.md](building-civ.md).

```xml
<BuildingInfo>
	<BuildingClass>BUILDINGCLASS_EXAMPLE_CONGRESS</BuildingClass>
	<Type>BUILDING_EXAMPLE_CONGRESS</Type>
	...
	<PrereqOrTraits>
		<TraitType>TRAIT_EXAMPLE_JURIST</TraitType>
	</PrereqOrTraits>
	<bPrereqMetAllCivs>1</bPrereqMetAllCivs>
	...
	<DiploVoteType>DIPLOVOTE_CONGRESS</DiploVoteType>
	...
</BuildingInfo>
```
