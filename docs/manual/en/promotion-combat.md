# Promotion tags: combat strength

Tags this mod adds to the node `ConditionalCombat` of `PromotionInfo` in `Assets\XML\Units\CIV4PromotionInfos.xml`. They change the combat strength by percent, depending on the opponent, the place or the state of the player. The results of a combat (gold, capture, experience and so on) and the other promotion tags are in `promotion.md`.

- Every tag is optional and goes inside `<ConditionalCombat>`, in the order of the schema. A tag you leave out is 0 (or "no limit" where it is written).
- Unless it is written otherwise, a modifier works for both the attacker and the defender, it is added to the other combat modifiers of the unit, and it is summed over all the promotions of the unit.
- The values are checked at each combat (or each time the strength is shown), so they change at once. They are included in the win odds that the AI calculates, but the AI's valuation of a promotion is not changed.
- The text of the promotion describes the effect, and the breakdown of the odds of a combat shows a line for each modifier. A modifier that does not depend on the opponent is also included in "Combat strength +X%" in the text of the unit.
- To give a promotion to units, use `UnitInfo/FreePromotions` or the promotion sets of a trait (`FreePromotionSets`, which can give a promotion to all the combat units with `bFreePromotionAllUnitCombats`).

```xml
<ConditionalCombat>
	<iInBorders>15</iInBorders>
	<iOtherReligion>10</iOtherReligion>
	<iGoldenAge>10</iGoldenAge>
</ConditionalCombat>
```

## Where and when

All of these values are in percent (int).

| Tag | Meaning |
|---|---|
| `iInBorders` | The unit stands on a tile of its own territory (the owner of the tile is the owner of the unit). The tile of the unit itself is used, for an attack too. |
| `iOverseas` | The unit stands on a tile in a region (area) that is different from that of the capital of its owner. Open ocean belongs to no region, so it is not overseas. The tile of the unit itself is used, for an attack too. |
| `iForeignTerritory` | The unit stands on a tile of another team's territory. Tiles with no owner do not count. The tile of the unit itself is used, for an attack too. |
| `iFlatland` | The battle is on open flat land: a tile that is no hill, mountain or water and has no forest or jungle (no feature with a defense bonus). A city on flat land counts. The tile that is attacked (the one of the defender) is used, for both sides, as for `iHillsAttack` and `iHillsDefense` of the base game. Negative values of those two make a unit weak on hills. |
| `iCoastal` (v3) | A land unit on land beside the sea (a port too), or a ship in coastal waters. Not in lakes or in the ocean. On any coast, whoever owns it. The tile of the unit itself is used, for an attack too. Not for air units. |
| `iFlatlandWithdrawal` (v3) | Not strength: it is added to the withdrawal chance, only when the unit **attacks** an enemy on open flat land (as for `iFlatland`). The total goes up to 90%. To give experience or something else on a withdrawal, use `OnWithdraw` of the [Actions](actions.md) of the promotion. |
| `iAnarchy` | While the owner is in anarchy. |
| `iGoldenAge` | While the owner is in a golden age. |
| `iGoldenAgeAdvantage` | The owner is in a golden age and the player of the opponent is not (a barbarian never has a golden age, so it is always so). It is a different tag from `iGoldenAge`. |
| `iDefense` | The unit defends. |

- `iAnarchy` and `iGoldenAge` take the place of adding and removing a trait with a modifier by `ConditionalFreeTraits`: the promotion stays on the unit, and only its effect appears in that time, so it also works for existing units at once.

## Opponents

| Tag | Meaning |
|---|---|
| `iOtherReligion` | The owner has a state religion and the civilization of the opponent has a different one. No state religion also counts as different, so it works against barbarians. |
| `iBarbarian` (v3) | The opponent is a barbarian (animals too). It is added to the bonus against barbarians of the difficulty level. |
| `iStateReligionCityAttack` | Attacking a city where the owner's state religion has spread. It is a city attack modifier (the same place as `iCityAttack`). Nothing happens if the owner has no state religion. |
| `iConqueredCityAttack` | Attacking a city whose original owner (the civilization that founded it) is not its present owner. It is a city attack modifier. It works for a city that was founded by you and taken from you, and also for a city taken by other civilizations in their war. |
| `iStrongerEnemy` | The opponent is a civilization with greater military power than the owner (the power shown in the game information screen). A team of barbarians does not count. |
| `iFormerMaster` | The opponent is a present or former master (suzerain) of the owner's team. A vassal cannot be at war with its master, so in practice it is a former master. The master is remembered when the state of vassal ends (independence, the end of surrender, liberation) and is kept for the rest of the game. Older saved games have no record. |
| `iRevenge` | The opponent is a player who has at some time conquered a city of the owner (by conquest; taking the city back does not remove the record). |
| `iJustWar` (v3) | Added for each cause in a just war against the enemy. The trait node `JustWar` ([trait-diplomacy.md](trait-diplomacy.md)) says what a cause is, so it does nothing if the owner has no such trait. It does not work against units that hide their nationality (they count as barbarians). |

All of these are percent (int). The war weariness against the opponent is in the next section.

### ConditionalCombat/iWarWeariness, iWarWearinessMax

- Value: ints. `iWarWeariness` is a percent factor, `iWarWearinessMax` is the upper limit of the result in percent (no limit when left out, -1 or 0).
- The war weariness against the opponent's team is turned into the percent of the unhappiness that it would cause. This is the same calculation as for the unhappiness from war weariness, but only for the opponent's team; the opponent's `iEnemyWarWearinessModifier` is not used; and your own `iWarWearinessModifier` of traits, civics and buildings is not applied (even at -100% it is counted). War weariness is counted even if it causes no unhappiness; it goes down slowly during the war and by 99% at peace.
- The combat strength is that percent times `iWarWeariness` / 100, limited by `iWarWearinessMax`.
- With several promotions, both values are summed.

```xml
<iWarWeariness>50</iWarWeariness>
<iWarWearinessMax>100</iWarWearinessMax>
```

### ConditionalCombat/TechGap

- Value: ints `iPerTech`, `iPerTechCost` and `iMax` inside a `<TechGap>` node (each can be left out).
- When the opponent's team knows more technologies than the owner's team, the combat strength grows with the difference. It is 0 when the owner is ahead. A team of barbarians counts as an opponent (animals belong to it).
- `iPerTech`: percent for each technology of the difference of the numbers of known technologies.
- `iPerTechCost`: percent for each average technology of the difference of the total research cost (the base `iCost` of the XML) of the known technologies. The cost of an average technology is the total cost of all technologies / their number. It does not change with the game speed, the handicap or the number of cities, and a gap in the technologies of later eras counts more.
- `iMax`: the upper limit of the result in percent (no limit when left out, -1 or 0).
- With several promotions, all three values are summed. When both `iPerTech` and `iPerTechCost` are given, the limit is applied to their sum.

```xml
<TechGap>
	<iPerTech>3</iPerTech>
	<iMax>60</iMax>
</TechGap>
```

## ConditionalCombat/AttitudeCombatPercents

- Value: a list of `<AttitudeCombatPercent>`, each with `<AttitudeType>` and `<iCombatPercent>`, and at the end an optional `<iMaxPercent>` (default -1 = no limit).
- The combat strength changes by `iCombatPercent` percent for each AI civilization that has that attitude toward the owner (a negative value is fine). It works for attack and defense.
- What counts is a living AI civilization that you have met. Human players, barbarians and members of your own team do not count. The attitude is the one shown in the diplomacy screen (a vassal is friendly).
- For each promotion the values are summed and limited by `iMaxPercent`, and then the promotions are added.
- The number of civilizations of each attitude is kept and is recalculated at the start of the turn of that player, and after any declaration of war and any peace (so an attack right after a declaration of war already uses the new values). Other changes of attitude (a refused demand, a change of religion or civic, meeting a new civilization) wait until the start of the next turn. The numbers are saved in the saved game.
- The text of the unit shows "(of which X% from the attitude of the AI)". The breakdown of the odds has a line for each attitude, for example "from civilizations that are 'Annoyed': +10%", and "over the limit: -X%" for the part cut by the limit.
- Python: `CvPromotionInfo.getAttitudeCombatPercent(eAttitude)`, `getAttitudeCombatMaxPercent()`, `CyUnit.getAttitudeCombatPercent()`, `CyPlayer.getAttitudeCombatCount(eAttitude)`.

```xml
<AttitudeCombatPercents>
	<AttitudeCombatPercent>
		<AttitudeType>ATTITUDE_FURIOUS</AttitudeType>
		<iCombatPercent>20</iCombatPercent>
	</AttitudeCombatPercent>
	<AttitudeCombatPercent>
		<AttitudeType>ATTITUDE_ANNOYED</AttitudeType>
		<iCombatPercent>10</iCombatPercent>
	</AttitudeCombatPercent>
	<iMaxPercent>60</iMaxPercent>
</AttitudeCombatPercents>
```

## ConditionalCombat/AttackFromTerrains, AttackFromFeatures

- Value: lists of `<AttackFromTerrain>` (`<TerrainType>` and `<iAttackFromTerrain>`) and of `<AttackFromFeature>` (`<FeatureType>` and `<iAttackFromFeature>`).
- The attack strength (percent) changes by the terrain and the feature of the tile where the **attacker** stands. It does not work for defense.
- A peak is written as `TERRAIN_PEAK` (the terrain under it is not counted). A hill counts both the terrain under it and `TERRAIN_HILL`. The feature is added too.
- Python: `CvPromotionInfo.getAttackFromTerrainPercent(i)`, `getAttackFromFeaturePercent(i)`, `CyUnit.getAttackFromPlotPercent(pPlot)`.

```xml
<AttackFromTerrains>
	<AttackFromTerrain>
		<TerrainType>TERRAIN_HILL</TerrainType>
		<iAttackFromTerrain>25</iAttackFromTerrain>
	</AttackFromTerrain>
</AttackFromTerrains>
<AttackFromFeatures>
	<AttackFromFeature>
		<FeatureType>FEATURE_FOREST</FeatureType>
		<iAttackFromFeature>25</iAttackFromFeature>
	</AttackFromFeature>
</AttackFromFeatures>
```

## Things the owner has

### ConditionalCombat/BuildingCombatPercents, iBuildingCombatMaxPercent

- Value: a list of `<BuildingCombatPercent>`, and an int `iBuildingCombatMaxPercent` (default -1 = no limit).
- Each item has a `<BuildingClassType>` **or** a `<SpecialBuildingType>` (if both are written, the building class is used), `<iCombatPercent>` (for each building) and `<bStateReligion>` (optional, default 0).
- The combat strength changes by `iCombatPercent` percent for each such building in all the cities of the owner. It works everywhere, for attack and defense.
- A special building counts all the building classes whose default building belongs to it (`SPECIALBUILDING_TEMPLE` counts the temples of all the religions).
- **An obsolete building is not counted.** A building that is kept by a trait that stops obsolescence (`bIgnoreBuildingObsolescence`, `NoObsoleteBuildingClasses`, `NoObsoleteSpecialBuildings`) is counted.
- `bStateReligion` counts only the building classes whose religion is the owner's state religion. It is 0 if there is no state religion, and always 0 for a building class that has no religion.
- `iBuildingCombatMaxPercent` is the upper limit of the sum of the items of that promotion. With several promotions, each is limited first and then they are added.
- The text shows "Combat strength +5% for each Barracks you have", "(of the state religion)" and "The combat strength from your buildings is at most +20%"; the hover text of the unit shows "(of which +8% from buildings)".
- Python: `CvPromotionInfo.getNumBuildingCombatPercents()`, `getBuildingCombatBuildingClass(i)`, `getBuildingCombatSpecialBuilding(i)`, `getBuildingCombatPercent(i)`, `isBuildingCombatStateReligion(i)`, `getBuildingCombatMaxPercent()`, `CyUnit.getBuildingCombatPercent()`.

```xml
<BuildingCombatPercents>
	<BuildingCombatPercent>
		<BuildingClassType>BUILDINGCLASS_BARRACKS</BuildingClassType>
		<iCombatPercent>5</iCombatPercent>
	</BuildingCombatPercent>
	<BuildingCombatPercent>
		<SpecialBuildingType>SPECIALBUILDING_TEMPLE</SpecialBuildingType>
		<iCombatPercent>3</iCombatPercent>
		<bStateReligion>1</bStateReligion>
	</BuildingCombatPercent>
</BuildingCombatPercents>
<iBuildingCombatMaxPercent>20</iBuildingCombatMaxPercent>
```

### ConditionalCombat/BonusCombatPercents, iBonusCombatMaxPercent

- Value: a list of `<BonusCombatPercent>`, each with `<BonusType>` and `<iCombatPercent>`; and an int `iBonusCombatMaxPercent` (the upper limit of each promotion; no limit when left out, -1 or 0).
- The combat strength changes by `iCombatPercent` percent for each unit of the resource the owner has. The number is the one in the trade network of the capital (imports included), as for `BonusAffinities`.
- With several promotions, the values of each are limited and then added.
- The hover text of the unit shows "(of which +N% from resources)".
- Python: `CvPromotionInfo.getBonusCombatPercent(i)`, `getBonusCombatMaxPercent()`, `CyUnit.getBonusCombatPercent()`.

```xml
<BonusCombatPercents>
	<BonusCombatPercent>
		<BonusType>BONUS_HORSE</BonusType>
		<iCombatPercent>5</iCombatPercent>
	</BonusCombatPercent>
</BonusCombatPercents>
<iBonusCombatMaxPercent>25</iBonusCombatMaxPercent>
```

For a flat change of the base strength by a resource, see `BonusAffinities` in `promotion.md`.

### ConditionalCombat/CivicCombatPercents (v4)

- Value: a list of `<CivicCombatPercent>`, each with `<CivicType>`, `<iCombatPercent>` and an optional `<bNotOwnCivic>`.
- The combat strength changes by `iCombatPercent` percent in a fight with a unit of a civilization that has adopted the civic, both in attack and in defense.
- With `bNotOwnCivic` 1, it does not work while you have adopted the same civic too (0 when left out).
- All the entries that fit the opponent are added, and so are several promotions.
- A civic that replaces another one (`ReplacedCivic`) counts as the civic it replaces.
- It does not work against barbarians and units that hide their nationality.
- To make an AI leader dislike the civic, write `DislikedCivics` of the leader as well.
- Python: `CvPromotionInfo.getNumCivicCombats()`, `getCivicCombatCivic(i)`, `getCivicCombatPercent(i)`, `isCivicCombatNotOwnCivic(i)`, `CyUnit.getCivicCombatModifier(ePlayer)`.

```xml
<CivicCombatPercents>
	<CivicCombatPercent>
		<CivicType>CIVIC_HEREDITARY_RULE</CivicType>
		<iCombatPercent>25</iCombatPercent>
		<bNotOwnCivic>1</bNotOwnCivic>
	</CivicCombatPercent>
</CivicCombatPercents>
```

## ConditionalCombat/Encirclement

- Value: a node with `iSidePercent`, `iRearPercent` and `iMaxUnitsPerPlot` (all ints, optional).
- Encirclement and support. Friendly units around the fight add strength: a flank attack for the attacker and support for the defender.
- A **center** tile is the tile of the defender when the unit attacks, and the tile of the unit itself when it defends. Of the 8 tiles around the center, the tile where the attacker stands is excluded, and units of your own team on the other 7 tiles are counted.
- Seen from the attacker's tile, the 3 tiles on the far side of the center (135 and 180 degrees) are the **rear**, and each unit there gives `iRearPercent`. The other 4 tiles are the **sides**, and each unit there gives `iSidePercent`.
- At most `iMaxUnitsPerPlot` units are counted on each tile (default -1 = no limit). There is no limit on the total. With 10 (side), 20 (rear) and 1 per tile, the most is 4 x 10% + 3 x 20% = +100%.
- A unit that is counted: can fight (strength 1 or more), is of the same domain (a land unit counts land units, a sea unit counts sea units; air units are not counted), and is not in a transport. Units that have finished moving, are fortified or are damaged are counted too. Units of allies and vassals are not counted.
- It works for an attack and for a defense, also against a city and in a city.
- With several promotions, the percent values are summed and the limit of units per tile is the largest one (no limit if any is -1).
- The breakdown of the odds shows "Encirclement +30% (side 10%, rear 20%)" for the attacker and "Support ..." for the defender.
- It is not the same as the flanking strikes of mounted units in the base game, and that is why the name is `Encirclement`.
- Python: `CvPromotionInfo.getEncirclementSidePercent()`, `getEncirclementRearPercent()`, `getEncirclementMaxUnitsPerPlot()`, `CyUnit.getEncirclementPercent(pCenter, pFront)` (the center tile and the tile of the attacker).

```xml
<Encirclement>
	<iSidePercent>10</iSidePercent>
	<iRearPercent>20</iRearPercent>
	<iMaxUnitsPerPlot>1</iMaxUnitsPerPlot>
</Encirclement>
```

## ConditionalCombat/Facing

- Value: a node with `iFrontPercent`, `iSidePercent` and `iRearPercent` (all ints in percent, may be negative, default 0) (v3).
- When the unit defends, its strength depends on the direction the attacker comes from.
  - The **front** (the tile the unit looks at and the two beside it): `iFrontPercent`
  - The **sides** (2 tiles): `iSidePercent`
  - The **rear** (3 tiles): `iRearPercent`
- It does not work when the unit attacks, and not in a city. It works in a fort. An attack from a tile that is not adjacent does not count.
- A unit looks in the direction of its last move. A unit that attacked looks at its enemy. A new unit looks south.
- A unit with this tag that is attacked turns to its attacker **after the combat**. So one unit can attack to make it turn, and another one can strike it from behind.
- In a stack, the strongest unit with this modifier included defends. Units that look in different directions protect each other from an encirclement.
- A unit with this tag has the button "Turn". Press it and pick a tile: the selected units look in that direction. It takes all their movement points, so they do not heal or fortify in that turn.
- For a selected unit, the front tiles are green and the rear tiles are red. The text of a unit shows its front, such as "front: Northeast" (also for the enemy units that you can see).
- **AI:** at the end of its turn it turns its units to the enemies near them, and the units of a stack look at different sides. Its attacks use the rear through the combat odds. The tag gives a promotion no value for the AI: write `iAIWeight` if you want the AI to choose it.
- With several promotions, the values are summed.
- Python: `CvPromotionInfo.getFacingFrontPercent()`, `getFacingSidePercent()`, `getFacingRearPercent()`, `CyUnit.isFacingCombat()`, `getFacingCombatPercent(pFrom)` (the tile of the attacker), `turnTo(eDirection)`.

```xml
<Facing>
	<iFrontPercent>50</iFrontPercent>
	<iRearPercent>-50</iRearPercent>
</Facing>
```
