# Promotion tags

Tags this mod adds to `PromotionInfo` in `Assets\XML\Units\CIV4PromotionInfos.xml`. The schema `CIV4UnitSchema.xml` is added to the mod for them, so write the tags in the order of the schema. Every tag is optional, and a tag you leave out is 0, false, or "none". Tags about the combat strength are in `promotion-combat.md`, and the spells are in `spell.md`.

How promotions are given:

- A unit gets promotions as in the base game (level up), from `UnitInfo/FreePromotions`, from the promotion sets of a trait (`FreePromotionSets`), from spells and from Python.
- A promotion for a state of a unit (for example "poisoned" or "blessed") should have an empty `UnitCombats`, so that the player cannot pick it when the unit levels up.

## Experience and expiry

### PromotionInfo/Expire

| Tag | Value | Meaning |
|---|---|---|
| `iChance` | int (%) | At the start of the turn of the owner, the promotion is removed with this chance. |
| `bByCombat` | boolean | The promotion is removed when the unit survives a combat. |
| `bWhenHealed` | boolean | The promotion is removed at the start of the turn when the unit has no damage. |

### PromotionInfo/FreeXP

| Tag | Value | Meaning |
|---|---|---|
| `iPerTurn` | int | Experience points that the unit gets at the start of each turn, after healing. |
| `iCap` | int | The experience does not grow above this value by `iPerTurn`. Default 100. |
| `iTurns` (v4) | int | The unit gets `iPerTurn` once in this many turns instead of each turn, counted from the turn in which it was made. These are turns of the normal speed; other speeds stretch them. Default 1. |

The experience is not from a combat, so it is not changed by modifiers and does not give great general points.

```xml
<Expire>
	<iChance>20</iChance>
	<bByCombat>1</bByCombat>
</Expire>
<FreeXP>
	<iPerTurn>1</iPerTurn>
	<iCap>50</iCap>
</FreeXP>
```

### PromotionInfo/BarbarianExperience

Experience from the fights with barbarians and animals. It depends on the promotions of the unit that gets the experience.

| Tag | Value | Meaning |
|---|---|---|
| `bNoCap` (v3) | bool | The experience from fights with barbarians and animals has no limit. In the base game it stops growing when the unit has 10 experience points against barbarians, or 5 against animals. |
| `bGreatGeneral` (v3) | bool | The experience from fights with barbarians and animals also counts for great general points. In the base game it does not. It works without `bNoCap` too. |

```xml
<BarbarianExperience>
	<bNoCap>1</bNoCap>
	<bGreatGeneral>1</bGreatGeneral>
</BarbarianExperience>
```

## Results of a combat

A combat here is a normal attack or defense. Air combat, interception, bombardment, collateral damage and nuclear weapons are not included. A **victory** is when the opponent is killed and the unit survives (a unit that destroys itself is not a winner; a withdrawal has no winner). The tags are checked with the promotions that the unit had **during** the combat.

The results happen in this order: promotions of victory, gold, treasury, healing, capture, enslavement, stealing a promotion.

### PromotionInfo/CombatPromotions

| Tag | Value | Meaning |
|---|---|---|
| `Victory` | `<PromotionType>` | When the unit wins, it gets this promotion. |
| `iVictoryChance` | int (%) | The chance of `Victory`. Default 100. |
| `Apply` | `<PromotionType>` | After a combat, the opponent that survived gets this promotion (even if the unit with this promotion was killed). |
| `iApplyChance` | int (%) | The chance of `Apply`. Default 100. |
| `iStealChance` | int (%) | When the unit wins, with this chance (summed over promotions) it gets one promotion that the opponent had in the combat and the unit does not have, chosen at random. |
| `iStealCount` | int | When the unit wins, it takes up to this many promotions that the opponent had in the combat and the unit does not have (summed over promotions; -1 in any of them takes all). Promotions that its unit combat type cannot choose are given too. Each line is taken in its order (Combat I before Combat II). Not the promotions of great generals or status promotions, and nothing from animals. |

- Promotions that are removed by combat (`Expire/bByCombat`) are removed before the effects of victory are given, and a promotion that is given by a victory does not disappear in the same combat.
- It is not checked whether the unit can have the promotion.
- A promotion of a great general (`bLeader`) and a promotion for a state (empty `UnitCombats`) cannot be stolen.
- The player of both units gets a message when a promotion is stolen.

```xml
<CombatPromotions>
	<Victory>PROMOTION_BLOODLUST</Victory>
	<iVictoryChance>50</iVictoryChance>
	<Apply>PROMOTION_POISONED</Apply>
</CombatPromotions>
```

### PromotionInfo/CombatSpoils

All the values are summed over the promotions of the winner, and they work for both the attacker and the defender.

| Tag | Value | Meaning |
|---|---|---|
| `iGold` | int | Gold that the player gets for a victory, if the sum is positive. |
| `iGoldPerStrength` | int (%) | Gold for a victory: this percent of the base combat strength (`iCombat`) of the unit that was killed. It is multiplied by the `iTrainPercent` of the game speed (100 on normal, 300 on marathon). It works against barbarians and animals too. It is shown in one message together with `iGold`. |
| `iGoldStealPercent` | int (%) | The winner takes this percent of the treasury of the owner of the unit that was killed. |
| `iGoldStealMax` | int | The most gold that `iGoldStealPercent` takes. No limit when left out, -1 or 0. |
| `iHealPercent` | int (%) | The damage that the winner heals after a victory. |
| `iCapturePercent` | int (%) | The chance that a new unit of the same kind as the killed unit appears on the tile of the winner. |
| `iBarbarianCapturePercent` (v3) | int (%) | Added to `iCapturePercent` when the killed unit is a barbarian. Animals are not captured. |
| `CapturePrereqTech` (v3) | technology | The `iCapturePercent` of this promotion only works once the owner's team has this technology. `iBarbarianCapturePercent` does not depend on it. |
| `CostCommercePercents` | `<iCommerce>` for gold, research, culture and espionage, in this order | The winner gets this percent of the production cost of the killed unit's type (multiplied by the `iTrainPercent` of the game speed) as that commerce. Gold goes to the treasury, research to the current research, culture to the capital, and espionage to the points against the killed unit's civilization (lost against barbarians). Units that cannot be built (animals) give nothing. |
| `iExperiencePercent` | int (%) | The winner gets this percent of the experience of the killed unit. |
| `bUpgradeToLoser` | 0/1 | If the unit class of the killed unit is anywhere further along the upgrade line of the winner, the winner becomes the unit of its own civilization for that class. No gold, techs or resources are needed, and the turn does not end. Promotions, experience, damage and moves are kept. |

- A captured unit does not take the promotions or the experience of the killed unit, but gets the promotions that any new unit gets. It cannot move in that turn.
- Nothing is captured when the killed unit is an animal, when the domains are different (land and sea), when a land unit won from the water (an attack from a ship), or when the winner is a barbarian.

```xml
<CombatSpoils>
	<iGold>10</iGold>
	<iGoldStealPercent>10</iGoldStealPercent>
	<iGoldStealMax>100</iGoldStealMax>
	<iCapturePercent>25</iCapturePercent>
</CombatSpoils>
```

### PromotionInfo/Enslavement

When the unit wins, each promotion with this node is tried in turn, and the killed unit becomes a unit of the winner's civilization, which appears on the tile of the winner and cannot move in that turn.

| Tag | Value | Meaning |
|---|---|---|
| `iChance` | int (%) | The chance. |
| `EnslavedUnitClass` | `<UnitClassType>` | The unit class of the new unit. |
| `UnitClasses` | list of `<EnslavementUnitClass>` | A table that decides the new unit class by the unit class of the killed unit. Each item has `<UnitClassType>` (the killed unit) and `<EnslavedUnitClass>` (the new unit). If the killed unit is not in the table, `EnslavedUnitClass` is used. Writing `NONE` as the new unit class makes that unit class not captured. |

- Nothing happens when the unit was captured by `iCapturePercent` in the same combat, when the killed unit is an animal, when the winner is a barbarian, and when the killed unit is a summoned unit that disappears.
- It also does not happen when the new unit cannot stand on the tile (a land unit on the sea; a city or a fort of the winner is fine) or when the limit on the number of the unit class has been reached.
- Both sides get a message.

```xml
<Enslavement>
	<iChance>50</iChance>
	<EnslavedUnitClass>UNITCLASS_WORKER</EnslavedUnitClass>
	<UnitClasses>
		<EnslavementUnitClass>
			<UnitClassType>UNITCLASS_SETTLER</UnitClassType>
			<EnslavedUnitClass>UNITCLASS_SETTLER</EnslavedUnitClass>
		</EnslavementUnitClass>
		<EnslavementUnitClass>
			<UnitClassType>UNITCLASS_SCOUT</UnitClassType>
			<EnslavedUnitClass>NONE</EnslavedUnitClass>
		</EnslavementUnitClass>
	</UnitClasses>
</Enslavement>
```

## Movement

### PromotionInfo/bRivalTerritory

- Value: boolean. Default false.
- The unit can enter the territory of a civilization even if the borders are not open. It is the same as the tag of the same name in `UnitInfo`.

### PromotionInfo/Movement/bRiverNavigation

- Value: boolean. Default false.
- A ship can sail on rivers.
- The ship can enter a land tile that has a river (not a city). From water it can enter any river tile (a river mouth). Between land tiles it can move along a river, or across a river to the tile on the other side.
- A city is as in the base game: only a city of its own side (a canal).
- A river tile costs 1 move, whatever the terrain and the feature are, and a road is not used.
- A river tile is a place where a ship can act, so a ship on it defends itself (and gets the defense of the terrain).
- A ship cannot attack a land unit from a river and cannot pillage a land improvement, as in the base game. With `Movement/bRiverAttack` it can attack.
- A land unit that a ship carries can get off by a normal move, as the tile is land, and attacks from there without the penalty of a landing attack.
- When a group that is all able to sail on rivers moves to a river tile, the ship goes with the units it carries, and the units do not land.
- The conditions for entering the territory of another civilization do not change.
- The AI's ships also use rivers and also take river tiles as targets, but the AI does not make plans that are based on rivers.
- Python: `CvPromotionInfo.isRiverNavigation()`, `CyUnit.isRiverNavigation()`.

### PromotionInfo/Movement/bRiverAttack

- Value: boolean. Default false.
- A ship that can enter a river tile (`bRiverNavigation`) can attack, and capture, land units on that tile. The winning ship moves onto the tile.
- If the ship attacks from the sea, the penalty of the landing attack of the base game applies.
- Python: `CvPromotionInfo.isRiverAttack()`, `CyUnit.isRiverAttack()`.

### PromotionInfo/Movement/bFreeEmbark

- Value: boolean. Default false.
- A land unit that boards a ship on the sea does not use movement points (the least, 1/60 of a move), and does not lose the rest of its movement points when it is loaded. When it gets off the ship at sea to land, it pays the cost of the terrain like a normal move.
- In the base game, boarding costs 1 move, a loaded unit loses all its remaining moves, and getting off uses all the remaining moves.
- The penalty of the landing attack does not change.
- Boarding a ship that is in a city or on a river tile (a land tile) was already a normal move.
- Python: `CvPromotionInfo.isFreeEmbark()`, `CyUnit.isFreeEmbark()`.

### PromotionInfo/Movement/ImpassablePlotPassages

- Value: a list of `<ImpassablePlotPassage>`. Optional.
- Each item has a `<TerrainType>` **or** a `<FeatureType>`, and these tags:

| Tag | Value | Meaning |
|---|---|---|
| `iDamagePercent` | int (%) | A unit that ends there at the start of its own turn takes this percent of its maximum HP as damage (0 is no damage; the unit **can die**; a unit in a transport takes none). |
| `iExtraMoveCost` | int | The additional movement cost of entering that tile. Optional. |
| `bRemoveFeature` | boolean | The feature on the tile disappears when the unit enters. Optional. |

- The unit can enter the impassable tiles that are written. `TERRAIN_PEAK` means a peak tile.
- If a tile matches several promotions of the unit, the least damage and the least extra cost are used.
- **A land unit can walk on ice** (`FEATURE_ICE`). In the base game, ice exists only on water and a land unit cannot enter water; if it is written, this rule is removed for that unit. A land unit on ice is not treated as attacked from the sea (no landing penalty, artillery can attack, it can withdraw).
- The rule that a ship cannot enter land is not changed, so `TERRAIN_PEAK` does not let a ship enter a peak (ice is fine). `TerrainImpassables` of the unit is not changed either: a ship that cannot enter the deep ocean, like a galley, cannot enter ice on the deep ocean (inside the culture borders of the player it can, as for the ocean in the base game).
- `bRemoveFeature` removes a feature on water only for a ship. A land unit that walks on ice does not remove it. If a land unit is on ice that was removed, it moves to the nearest valid tile.
- An attack is as in the base game: a unit without the promotion cannot attack a unit on an impassable tile by melee (bombardment and air strikes can).
- When the promotion is lost, the unit stays on the tile; it can leave (it uses all its movement points, as in the base game for an invalid place) and takes no more damage.
- The text shows, for example, "Can pass: Ice" and "Can pass: Peak (at the start of the turn there: 34% of the maximum HP as damage)".
- Python: `CvPromotionInfo.getNumImpassablePlotPassages()`, `getImpassablePlotPassageTerrain(i)`, `getImpassablePlotPassageFeature(i)`, `getImpassablePlotPassageDamage(i)`.

```xml
<Movement>
	<bRiverNavigation>1</bRiverNavigation>
	<ImpassablePlotPassages>
		<ImpassablePlotPassage>
			<FeatureType>FEATURE_ICE</FeatureType>
			<iDamagePercent>0</iDamagePercent>
			<iExtraMoveCost>1</iExtraMoveCost>
			<bRemoveFeature>1</bRemoveFeature>
		</ImpassablePlotPassage>
		<ImpassablePlotPassage>
			<TerrainType>TERRAIN_PEAK</TerrainType>
			<iDamagePercent>34</iDamagePercent>
		</ImpassablePlotPassage>
	</ImpassablePlotPassages>
	<iRiverCrossingDamagePercent>10</iRiverCrossingDamagePercent>
</Movement>
```

### PromotionInfo/Movement/iRiverCrossingDamagePercent

- Value: int (%). Default 0.
- Each time the unit crosses a river, it takes this percent of its maximum HP as damage (summed over promotions).
- It happens during the movement of a group, so it does not kill the unit; the unit stops with 1 HP.
- A unit with the amphibious ability or a bridge-building technology takes it too. The AI does not avoid it.

## Pillage

### PromotionInfo/Pillage

| Tag | Value | Meaning |
|---|---|---|
| `bNoMoveCost` | boolean | Pillaging does not use movement points (the base game uses 1). The unit still needs movement points left to start pillaging. The unit can pillage the improvement and the road of the same tile one after another and move on. |
| `iHealPercent` | int (%) | Each time the unit pillages, it heals this percent of its maximum HP (summed). |
| `iExperience` | int | Each time the unit pillages an improvement, it gets this much experience (summed). It does not apply to roads or to pillaging in territory of your own team. It is not from combat, so it does not give great general points and Leadership does not change it. |

```xml
<Pillage>
	<bNoMoveCost>1</bNoMoveCost>
	<iHealPercent>25</iHealPercent>
	<iExperience>1</iExperience>
</Pillage>
```

## Cargo of lost ships

### PromotionInfo/Shipwreck

When a ship with this promotion is lost, the units aboard do not die: they wash ashore on land or go to a city nearby.

| Tag | Value | Meaning |
|---|---|---|
| `iRange` | int | How many tiles from the tile of the ship (steps across, along or diagonal) the units can go. 1 or more turns it on. |
| `iHealthPercent` | int (%) | The units keep this percent of their current hit points (at least 1). Left out, 0 or 100: they keep all of them. |
| `DeadlyTerrains` | a list of `<TerrainType>` | When the ship is lost on a tile of one of these terrains, everyone dies as in the base game. On other terrains (also the land tiles of rivers and cities) they survive. |

- It works however the ship is lost (combat, air strikes, nukes, disbanding, disbanding for lack of gold, events). Not when its owner is destroyed, and not when it is deleted in the world builder.
- Land units (non-combat units too) go to a land tile they could move into. They go into the territory of a civilization at war with them, but not into the territory of one at peace without open borders.
- Aircraft and missiles go to a city of the owner or an ally where they can be based (with room left).
- They never go to an enemy city, or to a tile with a visible enemy unit. A unit that has no tile to go to dies.
- The nearest tile wins. Between tiles at the same distance, a tile outside the territory of a civilization at war with them wins. A ship on the land tile of a river or a city just lets them off there.
- The units cannot move in that turn. The owner gets a message.
- The promotion of the ship decides. To give it to every ship, use `FreePromotionSets` of a trait with `bFreePromotionAllUnitCombats`, `bFreePromotionNoUnitCombat` and `DOMAIN_SEA` in `FreePromotionDomains`.
- Python: `CvPromotionInfo.getShipwreckRange()`, `getShipwreckHealthPercent()`, `getNumShipwreckDeadlyTerrains()`, `getShipwreckDeadlyTerrain(i)`.

```xml
<Shipwreck>
	<iRange>3</iRange>
	<iHealthPercent>50</iHealthPercent>
	<DeadlyTerrains>
		<TerrainType>TERRAIN_OCEAN</TerrainType>
	</DeadlyTerrains>
</Shipwreck>
```

## Other abilities

### PromotionInfo/bNoDamagePenalty

- Value: boolean. Default false.
- A damaged unit does not lose combat strength. Its win chance and its damage are as if it had no damage.
- The HP is not changed, so the unit can take fewer hits and it dies at 0.
- It does not work for air units.
- The displays of the unit (hover text, the list of a stack, the selected unit panel) show the full strength.
- The total strength shown to the military advisor still subtracts the HP.

### PromotionInfo/bChooseGoody

- Value: boolean. Default false.
- When a unit with this promotion enters a tribal village, a human player chooses the reward from a window.
- The choices are the rewards of the difficulty level (`HandicapInfo/Goodies`) that can be received there, except bad ones (`bBad`, like hostile barbarians). A button shows what the reward is; the amounts of gold are the range of the game speed.
- If there is one choice the reward is given at once. If there is none, the reward is chosen at random as in the base game.
- The village disappears when the unit enters.
- The choice is sent to all the computers, so it is synchronized in multiplayer.
- The AI chooses at random as in the base game. If the Python function `doGoody` handles the village, the base game rule applies.
- If the game is saved with the window open and loaded again, the reward is lost.

### PromotionInfo/bAIControl (v3)

- Value: boolean. Default false.
- The AI moves a unit with this promotion, also for a human player. You can select it and look at it, but not give it orders or group it with other units. The end of the turn does not wait for it.
- It attacks enemies near it (with a chance of 20% or more), or patrols when there are none.
- **Storms**: give a `bOnlyDefensive` unit a [spell](spell.md) that damages the units around it (`iDamage`, `iRange`, `bAllowAI`; the prerequisite is the unit, its unit class or its promotion). It then follows the enemies instead of attacking them, and casts the spell at the end of each turn. Ships with a cargo come first. With a high strength it cannot be beaten and blocks its tile.
- Your own units on the tile of the storm are defended by the storm.
- Give the promotion with `FreePromotions` of the unit. To make the storm appear beside an enemy fleet, use [`summonAtEnemyFleet`](trait-hooks.md) in `PyOnTurnStart` of a trait.
- Python: `CvPromotionInfo.isAIControl()`, `CyUnit.isAIControl()`

```xml
<PromotionInfo>
	<Type>PROMOTION_STORM</Type>
	<Description>TXT_KEY_PROMOTION_STORM</Description>
	<bAIControl>1</bAIControl>
	<Button>...</Button>
</PromotionInfo>
```

### PromotionInfo/bForcedLabor

- Value: boolean. Default false.
- A unit with this promotion finishes any worker job (an improvement, a road, cutting a forest, and so on) at once.
- The turns T that the job would have taken are computed from the total work of the units with the promotion (of the same owner, on the same tile, doing the same job, and not unable to move).
- The unit uses up its moves for this turn and cannot move for T turns (the timer that cannot move; it goes down by 1 at the end of the turn of the owner). The job is finished early, but the unit can move again in the same turn as without forced labor (it borrows the time). For example, a 2-turn job is finished in turn 1, the unit cannot move in turn 2, and it moves again from turn 3.
- For a stack, all the units get the same number of turns. The hover text of the unit shows the turns left.
- The cost of the job (gold) is as in the base game.
- A unit without a unit combat type, like a worker, cannot take it on level up. Give it by `UnitInfo/FreePromotions`, or by `FreePromotionSets` (with `FreePromotionUnitClasses`) of a trait.

### PromotionInfo/bHiddenNationality

- Value: boolean. Default false.
- A unit hides its nationality (as in FFH2). The base game has the same ability for a privateer in `UnitInfo`; the mod makes it work for each unit, by the unit type or by a promotion.
- Other teams see the unit as a barbarian (inside your own city it is seen as yours), and the tooltip does not show the owner.
- The unit is always hostile: it can attack without a declaration of war and can be attacked (this is not so inside your own city). It can enter the territory of any civilization. It is not counted for war weariness and war success.
- A unit that hides its nationality by a promotion is not captured (a unit or a city). A privateer is as in the base game.
- A land unit on a transport is hidden only if the transport hides its nationality.
- A unit that hides its nationality and a unit that does not cannot be in the same stack.
- If the state changes when a promotion is given or lost, the unit stops its blockade and leaves the stack.

### PromotionInfo/FeatureSpreads

- Value: a list of `<FeatureSpread>`. Optional.
- At the end of the turn the unit places features on the map.

| Tag | Value | Meaning |
|---|---|---|
| `FeatureType` | `<FeatureType>` | The feature to place. |
| `iSpreadChance` | int (%) | The chance for each tile. |
| `iSpreadRange` | int | 0 (default) is only the tile of the unit. N is the square of N tiles around the unit. |
| `bNotOwnPlot` | boolean | Does not place on the tile of the unit. |
| `bForce` | boolean | Replaces an existing feature and removes the improvement. |

- Without `bForce`, a feature is placed on a tile only where it could grow naturally, the same as forests that spread (the tile has no feature and no improvement, and if there is a resource, the resource allows the feature on that terrain).
- `bForce` is the same as fallout from nuclear weapons: only on land, passable, not a city, and a feature that resists nuclear weapons is not replaced. A permanent improvement (`bPermanent`) and a tile with a natural wonder (`iUniqueChance`) are skipped. Fallout (`FEATURE_FALLOUT`) has no terrain it can grow on, so it needs `bForce`.
- It places features in the territory of any owner.
- The random number is drawn only for tiles where the feature can be placed.

```xml
<FeatureSpreads>
	<FeatureSpread>
		<FeatureType>FEATURE_FOREST</FeatureType>
		<iSpreadChance>25</iSpreadChance>
		<iSpreadRange>1</iSpreadRange>
		<bNotOwnPlot>1</bNotOwnPlot>
	</FeatureSpread>
</FeatureSpreads>
```

### PromotionInfo/BonusAffinities

The same node and the same tags exist in `UnitInfo` (`CIV4UnitInfos.xml`). The names are the same as in FFH2.

- Value: a list of `<BonusAffinity>`, each with `<BonusType>` and `<iAffinity>`. Optional.
- For each unit of the resource that the owner has, the combat strength (the base strength) of the unit is changed by `iAffinity` (a negative value is fine).
- The number is the number in the trade network of the capital (including imports); with no capital it is 0. The values of the unit and of all its promotions are summed.
- It is computed each time, so it changes at once when the number of the resource changes.
- It does not work on units with a base combat strength of 0 (a worker), and the strength of a unit never goes below 1.
- The text of the unit and the promotion shows "Combat strength +1 for each Silver you have", and the hover text of the unit shows "(now +3)".
- Python: `getBonusAffinity(eBonus)` of `CvUnitInfo` and `CvPromotionInfo`.

```xml
<BonusAffinities>
	<BonusAffinity>
		<BonusType>BONUS_SILVER</BonusType>
		<iAffinity>1</iAffinity>
	</BonusAffinity>
</BonusAffinities>
```

### PromotionInfo/Construction

- Value: a node with `<BuildTypes>` (a list of `<BuildType>`) and `<iWorkRate>`.
- A unit with this promotion can do the jobs of `BuildTypes` as well as the `Builds` of its unit type (used to let units with a combat class build roads and forts).
- `iWorkRate` is added to the work rate of the unit (a worker has 100; a unit with a combat class has 0, so without it the work never progresses). Technology prerequisites, territory and worker speed modifiers work as for workers.
- The unique jobs that replace the listed jobs (`ReplacedBuild`, `UnitsFromBuild`) can be done too.
- The AI does not give such a unit the role of a worker: in peacetime it builds roads in its land, and in a war it builds a `bEnemyTerritory` improvement when it cannot take an enemy city.
- There is no button to automate it.
- Python: `CvPromotionInfo.isConstruction()`, `getConstructionWorkRate()`, `getNumConstructionBuilds()`, `getConstructionBuild(i)`, `isConstructionBuild(iBuild)`.

```xml
<Construction>
	<BuildTypes>
		<BuildType>BUILD_ROAD</BuildType>
	</BuildTypes>
	<iWorkRate>100</iWorkRate>
</Construction>
```

## Staying in a city (v4)

### PromotionInfo/Presences

What a unit with this promotion does while it is on the tile of a city. It is a list of `<Presence>`, so the effects can differ with the kind of city. Use it for governors, envoys, or agents among the enemy.

| Tag | Value | Meaning |
|---|---|---|
| `CityOwner` | one of three | The cities in which it works: `OWN` (yours and those of your team), `FOREIGN` (another civilization, not at war with you) or `ENEMY` (at war with you). Always needed. |
| `CityCondition` | conditions of a city | Only cities that meet them (`bCapital` for the capital and so on, the same as in [actions.md](actions.md)). Optional. |
| `iMilitaryProductionModifier` | int (%) | Production of military units in the city. |
| `iCombatPercent` | int (%) | Strength of your units up to `iRange` tiles from the city. |
| `iRange` | int | The range of `iCombatPercent`. Only the tile of the city when left out. |
| `iCityAttackPercent` | int (%) | Strength of your units that attack the city. |
| `iAttitudeTurns` | int (turns) | Once in this many turns the attitude of the owner of the city toward you goes up by 1. |
| `iMaxAttitude` | int | The most of this attitude. No limit when left out or -1. |
| `iAttitudeDecayTurns` | int (turns) | After the unit has left, the attitude goes down by 1 once in this many turns. It stays when left out. |
| `bRevealWarPlans` | boolean | You see the war plans of the owner of the city. |
| `bRevealHiddenAttitude` | boolean | You see the hidden parts of the attitude of the owner of the city. |
| `bAlwaysTalks` | boolean | The AI that owns the city never refuses to talk, not even in a war. It still decides as always what it accepts. |

- The turns are those of the normal speed; other speeds stretch them.
- The values of several units and promotions are added. For the attitude the largest limit counts.
- The unit must be able to enter the city of another civilization (open borders, `bRivalTerritory` and so on). A unit that the enemy cannot see (`Invisible`), such as a great spy, can enter the city of an enemy and stay.
- The AI sends a unit that cannot fight to the city where its presences are worth most, and keeps it there.
- Python: `CyUnit.getPresenceCombatPercent()`, `getPresenceCityAttackPercent(pCity)`, `CyCity.getPresenceMilitaryProductionModifier()`, `CyPlayer.getPresenceAttitude(ePlayer)` (of this player toward `ePlayer`), `AI_isWillingToTalk(ePlayer)`, `CvPromotionInfo.getNumPresences()`, `getFreeXPTurns()`.

```xml
<FreeXP>
	<iPerTurn>1</iPerTurn>
	<iTurns>3</iTurns>
</FreeXP>
<Presences>
	<Presence>
		<CityOwner>OWN</CityOwner>
		<iMilitaryProductionModifier>20</iMilitaryProductionModifier>
	</Presence>
	<Presence>
		<CityOwner>FOREIGN</CityOwner>
		<CityCondition>
			<bCapital>1</bCapital>
		</CityCondition>
		<iAttitudeTurns>10</iAttitudeTurns>
		<iMaxAttitude>3</iMaxAttitude>
		<iAttitudeDecayTurns>10</iAttitudeDecayTurns>
	</Presence>
</Presences>
```

## Actions and Python hooks (v3)

A promotion can do something when an event happens to its unit (a combat is won, the unit moves one tile, finishes an improvement, pillages, gains a promotion and so on: 11 events). Most effects need no Python: write them as `PromotionInfo/Actions` in the XML. The tables of the events, the conditions and the effects, and examples, are in [actions.md](actions.md).

When an Action is not enough, use the Python hook of the same event. The expression is evaluated by `EntryPoints\CvHookInterface.py`; the top of that file lists, for each hook, when it is called, the names that can be used, samples and rules. The common functions are in `CvHookUtils.py` (`gainGold`, `createUnits`, `addPromotion`, `healUnit`, `addCulture`, `isOnFeature` and others; the trait and spell hooks use them too).

The tags are `PyOnCreated`, `PyOnDeath`, `PyOnCombatWin`, `PyOnCombatLoss`, `PyOnWithdraw`, `PyOnBeginTurn`, `PyOnMove`, `PyOnImprovementBuilt`, `PyOnPillage`, `PyOnCityCaptured`, `PyOnPromoted`, `PyOnSpreadReligion` and `PyOnSpreadCorporation`. When each one is called and the names it can use are in [the table of actions.md](actions.md#the-events-of-units-and-promotions).

- A withdrawal is neither a win nor a loss (`PyOnWithdraw`).
- `PyOnMove` is called at every step, so keep it light.
- The promotions that the unit had **during** the combat are used, so a promotion that is removed by the combat is called too.
- Names in every hook: `pUnit`, `pPlayer` (the owner), `ePromotion`.
- In a combat hook, do not remove or heal `pUnit` or `pOpponent`. To remove a unit, use the delayed `pUnit.kill(True, -1)`.
- The hooks are not called in the World Builder.
- The text of a hook is not shown automatically; write it in the `Help` of the promotion (the text of `Actions` is automatic).

```xml
<PyOnCombatWin>gainGold(pPlayer, 5)</PyOnCombatWin>
<PyOnBeginTurn>healUnit(pUnit, 10)</PyOnBeginTurn>
```
