# Samples to copy

Here are ten samples made only with `Actions`. There is no Python and no C++. They work as soon as you paste them, so try them first, and then change the numbers and the names.

If this is your first time, make one trait with [first-trait.md](first-trait.md) first. It explains how to copy the mod, how to give a name, and how to delete the cache. Everything that you can write in `When`, `If` and `Do` is in [actions.md](actions.md).

## Choose by what you want to do

| You want... | Start from |
|---|---|
| A building that does something good for the whole country when it is built | [1. Festive](#1-festive) |
| To become stronger for a while when you are attacked; a trait for a few turns | [2. Avenger](#2-avenger) |
| A reward for each conquest, but only a limited number of times | [3. Conqueror](#3-conqueror) |
| A unit that heals and moves on when it wins | [4. Unstoppable Berserkers](#4-unstoppable-berserkers) |
| A unit that sometimes comes back after it was killed; something that happens by chance | [5. Returning Immortals](#5-returning-immortals) |
| Gold and prisoners from pillaging and winning | [6. Plunderer](#6-plunderer) |
| Something that depends on the terrain (forests, deserts) | [7. Forest Folk](#7-forest-folk) |
| A building that gives a unit every few turns, and other units in later eras | [8. A city of heroes](#8-a-city-of-heroes) |
| Something that happens when a civic is adopted or dropped | [9. Joy and reaction](#9-joy-and-reaction) |
| Something good in a city where a religion spreads | [10. The spread of a faith](#10-the-spread-of-a-faith) |

## How to paste

There are two kinds of samples. "Where" tells you which one it is.

- **Something new** (samples 1 to 3, 6 and 7): a whole new trait or promotion. Paste it **right above** the last line `</TraitInfos>` or `</PromotionInfos>` of the file. It needs a name too, so add its entry from [The names of the samples](#the-names-of-the-samples) to your text file. Delete the cache, because the number of traits or promotions changes.
- **Something for what is already there** (samples 4, 5 and 8 to 10): an `<Actions>` for a unit and so on that the game has. Search the file for its name (`UNIT_VIKING_BESERKER` etc.), go down from there, and paste the block **right above** the first end tag you meet (`</UnitInfo>` etc.). The name stays as it is.

After you paste a trait (samples 1 to 3), give it to a leader (step 4 of [first-trait.md](first-trait.md)).

"Help in the game" is the text that the game makes from the `Actions`. You do not write it. Words such as (gold) and (happiness) are icons in the game.

## 1. Festive

Each time you build a Theatre or a Colosseum, **all your cities** are happier for 10 turns. When a golden age starts, all your cities get food.

Where: in `Civilizations\CIV4TraitInfos.xml`, right above `</TraitInfos>`

```xml
<TraitInfo>
	<Type>TRAIT_FESTIVAL</Type>
	<Description>TXT_KEY_TRAIT_FESTIVAL</Description>
	<ShortDescription>TXT_KEY_TRAIT_FESTIVAL_SHORT</ShortDescription>
	<Actions>
		<Action>
			<When>OnBuildingBuilt</When>
			<If>
				<BuildingClasses>
					<BuildingClassType>BUILDINGCLASS_THEATRE</BuildingClassType>
					<BuildingClassType>BUILDINGCLASS_COLOSSEUM</BuildingClassType>
				</BuildingClasses>
			</If>
			<Do>
				<Target>ALL_CITIES</Target>
				<iHappyTurns>10</iHappyTurns>
			</Do>
		</Action>
		<Action>
			<When>OnGoldenAgeStart</When>
			<Do>
				<Target>ALL_CITIES</Target>
				<SpeedScale>Growth</SpeedScale>
				<iFood>15</iFood>
			</Do>
		</Action>
	</Actions>
</TraitInfo>
```

Help in the game:

- When you build Theatre or Colosseum: +1 (happiness) for 10 turns in All Cities
- When a golden age starts: +15 (food) in All Cities

What to learn:

- A list such as `BuildingClasses` is true when **any one** of its entries fits.
- Without `Target`, the effect is only for the city of the event. `ALL_CITIES` is every city, `CAPITAL` is the capital.
- `SpeedScale` makes the number follow the game speed. `Growth` follows the growth of the cities, so the food is worth about the same at Marathon and at Quick.

Try this:

- Culture instead of happiness: change `iHappyTurns` to `<iCulture>50</iCulture>`.
- Only the capital: change `ALL_CITIES` to `CAPITAL`.
- A festival for a wonder: change `BUILDINGCLASS_THEATRE` to `BUILDINGCLASS_GREAT_WALL` or another one.

## 2. Avenger

When another civilization declares war on you, you have the Aggressive trait for 10 turns. When a city is taken from you, two Spearmen appear in your capital.

Where: in `Civilizations\CIV4TraitInfos.xml`, right above `</TraitInfos>`

```xml
<TraitInfo>
	<Type>TRAIT_AVENGER</Type>
	<Description>TXT_KEY_TRAIT_AVENGER</Description>
	<ShortDescription>TXT_KEY_TRAIT_AVENGER_SHORT</ShortDescription>
	<Actions>
		<Action>
			<When>OnWarDeclared</When>
			<If>
				<bAggressor>0</bAggressor>
			</If>
			<Do>
				<SpeedScale>GoldenAge</SpeedScale>
				<FreeTraits>
					<TraitType>TRAIT_AGGRESSIVE</TraitType>
				</FreeTraits>
				<iTraitTurns>10</iTraitTurns>
			</Do>
		</Action>
		<Action>
			<When>OnCityLost</When>
			<If>
				<bConquest>1</bConquest>
			</If>
			<Do>
				<Target>CAPITAL</Target>
				<UnitClasses>
					<UnitClassType>UNITCLASS_SPEARMAN</UnitClassType>
				</UnitClasses>
				<iNumUnits>2</iNumUnits>
			</Do>
		</Action>
	</Actions>
</TraitInfo>
```

Help in the game:

- When a war starts (declared on you): gain Aggressive for 10 turns
- When you lose a city (by conquest): 2 Spearman in Capital

What to learn:

- In a yes or no condition, `1` means "if it is so" and `0` means "if it is **not** so". `<bAggressor>0</bAggressor>` is "not a war that you declared". If you leave it out, both are fine.
- `FreeTraits` with `iTraitTurns` gives a trait for a time. Without `iTraitTurns` you keep it.
- The promotions of a trait (Combat I of Aggressive) go to the units that you **make** during that time. The units that you already have do not get them.

Try this:

- When you declare the war yourself: `<bAggressor>1</bAggressor>`.
- Give your own trait for a time: write its name instead of `TRAIT_AGGRESSIVE`. Make a trait such as "Fury" that nobody has at the start, and you can give any group of effects for a few turns.

## 3. Conqueror

Each time you conquer a city that is not barbarian, you get points for a Great General, and the city gets culture. The first three times, a golden age of half the length starts too.

Where: in `Civilizations\CIV4TraitInfos.xml`, right above `</TraitInfos>`

```xml
<TraitInfo>
	<Type>TRAIT_CONQUEROR</Type>
	<Description>TXT_KEY_TRAIT_CONQUEROR</Description>
	<ShortDescription>TXT_KEY_TRAIT_CONQUEROR_SHORT</ShortDescription>
	<Actions>
		<Action>
			<When>OnCityAcquired</When>
			<If>
				<bConquest>1</bConquest>
				<bBarbarian>0</bBarbarian>
			</If>
			<Do>
				<iGreatGeneralPoints>5</iGreatGeneralPoints>
				<iCulture>20</iCulture>
			</Do>
		</Action>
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
	</Actions>
</TraitInfo>
```

Help in the game:

- When you acquire a city (by conquest, not barbarians): +5 great general points, +20 (culture)
- When you acquire a city (by conquest, not barbarians, up to 3 times in a game): a golden age of 50% length

What to learn:

- **All** the conditions in `If` must be true. For "A or B", write two `Action`.
- You can write any number of `Action` for the same event. Here one is the reward for every city and the other is the reward for the first three.

Try this:

- Every second time: change `iMaxTimes` to `<iEveryTimes>2</iEveryTimes>`.
- Only cities overseas: add `<CityCondition><bOverseas>1</bOverseas></CityCondition>` to `If`.

## 4. Unstoppable Berserkers

When a Berserker, the unique unit of the Vikings, attacks and wins, it heals 30% and can move one more tile. This works once per turn.

Where: in `Units\CIV4UnitInfos.xml`, right above the `</UnitInfo>` of `UNIT_VIKING_BESERKER`

```xml
<Actions>
	<Action>
		<When>OnCombatWin</When>
		<If>
			<bAttacker>1</bAttacker>
			<bOncePerTurn>1</bOncePerTurn>
		</If>
		<Do>
			<iHeal>30</iHeal>
			<iMoves>1</iMoves>
		</Do>
	</Action>
</Actions>
```

Help in the game:

- When the unit wins a battle (attacking, once per turn): heals 30% of the hit points, +1 (movement) this turn

What to learn:

- The `Actions` of a unit work for every unit of that type.
- `iMoves` never gives more movement than the unit has at the start of a turn. Think of it as getting back what was used.
- A unit that has attacked usually cannot attack again in that turn. To let it attack again, give it the Blitz promotion (`PROMOTION_BLITZ`) in the `FreePromotions` of the unit.

Try this:

- Also when it defends: delete the line `bAttacker`.
- Experience for each victory: add `<iExperience>2</iExperience>` to `Do`.
- Only against some enemies (for example wounded ones): write an `<OpponentCondition>` in `If` (sample 6).

## 5. Returning Immortals

When an Immortal, the unique unit of Persia, is killed in a battle, there is a 30% chance that one appears in the capital.

Where: in `Units\CIV4UnitInfos.xml`, right above the `</UnitInfo>` of `UNIT_PERSIA_IMMORTAL`

```xml
<Actions>
	<Action>
		<When>OnCombatLoss</When>
		<If>
			<iChance>30</iChance>
		</If>
		<Do>
			<Target>CAPITAL</Target>
			<UnitClasses>
				<UnitClassType>UNITCLASS_CHARIOT</UnitClassType>
			</UnitClasses>
		</Do>
	</Action>
</Actions>
```

Help in the game:

- When the unit loses a battle (30% chance): 1 Chariot in Capital

What to learn:

- You write the **kind** of unit (`UNITCLASS_...`). The Immortal replaces the Chariot, so when Persia gets a Chariot, it is an Immortal.
- It is a new unit. It does not have the experience and the promotions of the one that was killed.
- You cannot heal or promote the unit that was killed, because it is gone. New units, gold and effects on cities work.
- `OnDeath` also happens when you delete a unit. This sample uses `OnCombatLoss`, so you cannot get anything by deleting your units.

Try this:

- Glory for the fallen: change `Do` to `<iGreatGeneralPoints>2</iGreatGeneralPoints>`.
- The new unit appears where the old one was killed: delete the line `Target`.

## 6. Plunderer

A new promotion. A unit with it gets gold and heals when it pillages an improvement or a route, and gets gold when it captures a city. When it wins a battle, there is a 25% chance of a captured Worker. Melee and Mounted Units can choose it after Combat I.

Where: in `Units\CIV4PromotionInfos.xml`, right above `</PromotionInfos>`

```xml
<PromotionInfo>
	<Type>PROMOTION_PLUNDERER</Type>
	<Description>TXT_KEY_PROMOTION_PLUNDERER</Description>
	<PromotionPrereq>PROMOTION_COMBAT1</PromotionPrereq>
	<UnitCombats>
		<UnitCombat>
			<UnitCombatType>UNITCOMBAT_MELEE</UnitCombatType>
			<bUnitCombat>1</bUnitCombat>
		</UnitCombat>
		<UnitCombat>
			<UnitCombatType>UNITCOMBAT_MOUNTED</UnitCombatType>
			<bUnitCombat>1</bUnitCombat>
		</UnitCombat>
	</UnitCombats>
	<Button>,Art/Interface/Buttons/Promotions/Combat4.dds,Art/Interface/Buttons/Promotions_Atlas.dds,3,6</Button>
	<Actions>
		<Action>
			<When>OnPillage</When>
			<Do>
				<iGold>15</iGold>
				<iHeal>20</iHeal>
			</Do>
		</Action>
		<Action>
			<When>OnCityCaptured</When>
			<Do>
				<iGold>50</iGold>
			</Do>
		</Action>
		<Action>
			<When>OnCombatWin</When>
			<If>
				<OpponentCondition>
					<UnitCombats>
						<UnitCombatType>UNITCOMBAT_MELEE</UnitCombatType>
						<UnitCombatType>UNITCOMBAT_ARCHER</UnitCombatType>
						<UnitCombatType>UNITCOMBAT_MOUNTED</UnitCombatType>
						<UnitCombatType>UNITCOMBAT_GUN</UnitCombatType>
					</UnitCombats>
				</OpponentCondition>
				<iChance>25</iChance>
			</If>
			<Do>
				<UnitClasses>
					<UnitClassType>UNITCLASS_WORKER</UnitClassType>
				</UnitClasses>
			</Do>
		</Action>
	</Actions>
</PromotionInfo>
```

Help in the game:

- When the unit pillages: +15 (gold), heals 20% of the hit points
- When the unit captures a city: +50 (gold)
- When the unit wins a battle (against Melee Units or Archery Units or Mounted Units or Gunpowder Units, 25% chance): 1 Worker

What to learn:

- Only the kinds of units in `UnitCombats` can choose the promotion. `PromotionPrereq` is the promotion that they need first.
- `OpponentCondition` is about **the other unit**. Animals belong to no kind of unit combat, so with this list you get no prisoners from animals.
- The `UnitCombats` of the promotion and the `UnitCombats` in `OpponentCondition` are not written in the same way. Keep the form of the sample and change only the names.
- `Button` is the icon. This sample borrows the one of Combat IV.

Try this:

- No prisoners from barbarians: add `<bBarbarian>0</bBarbarian>` to the `If` of the third Action.
- Units that have it from the start: write the promotion in the `FreePromotions` of a trait (see Aggressive).

## 7. Forest Folk

A new promotion. A unit with it gets 1 movement back when it enters a forest or a jungle (once per turn). When it is wounded and starts a turn in a forest or a jungle, it heals 10% more. Recon and Melee Units can choose it after Woodsman I.

Where: in `Units\CIV4PromotionInfos.xml`, right above `</PromotionInfos>`

```xml
<PromotionInfo>
	<Type>PROMOTION_FOREST_FOLK</Type>
	<Description>TXT_KEY_PROMOTION_FOREST_FOLK</Description>
	<PromotionPrereq>PROMOTION_WOODSMAN1</PromotionPrereq>
	<UnitCombats>
		<UnitCombat>
			<UnitCombatType>UNITCOMBAT_RECON</UnitCombatType>
			<bUnitCombat>1</bUnitCombat>
		</UnitCombat>
		<UnitCombat>
			<UnitCombatType>UNITCOMBAT_MELEE</UnitCombatType>
			<bUnitCombat>1</bUnitCombat>
		</UnitCombat>
	</UnitCombats>
	<Button>,Art/Interface/Buttons/Promotions/Combat4.dds,Art/Interface/Buttons/Promotions_Atlas.dds,3,6</Button>
	<Actions>
		<Action>
			<When>OnMove</When>
			<If>
				<PlotCondition>
					<Features>
						<FeatureType>FEATURE_FOREST</FeatureType>
						<FeatureType>FEATURE_JUNGLE</FeatureType>
					</Features>
				</PlotCondition>
				<bOncePerTurn>1</bOncePerTurn>
			</If>
			<Do>
				<iMoves>1</iMoves>
			</Do>
		</Action>
		<Action>
			<When>OnBeginTurn</When>
			<If>
				<UnitCondition>
					<bWounded>1</bWounded>
				</UnitCondition>
				<PlotCondition>
					<Features>
						<FeatureType>FEATURE_FOREST</FeatureType>
						<FeatureType>FEATURE_JUNGLE</FeatureType>
					</Features>
				</PlotCondition>
			</If>
			<Do>
				<iHeal>10</iHeal>
			</Do>
		</Action>
	</Actions>
</PromotionInfo>
```

Help in the game:

- When the unit moves (Forest or Jungle, once per turn): +1 (movement) this turn
- At the start of a turn (wounded, Forest or Jungle): heals 10% of the hit points

What to learn:

- `PlotCondition` is about the tile, `UnitCondition` about your own unit.
- `OnMove` happens at **every step**. Without `bOncePerTurn`, the unit could go on as long as the forest does.

Try this:

- Desert Folk: change `<Features>...</Features>` to `<Terrains><TerrainType>TERRAIN_DESERT</TerrainType></Terrains>`.
- Only in your own territory: add `<bOwnTerritory>1</bOwnTerritory>` to `PlotCondition`.

## 8. A city of heroes

Every 10 turns a Swordsman appears in the city with the Heroic Epic. From the Renaissance on, it is a Musketman.

Where: in `Buildings\CIV4BuildingInfos.xml`, right above the `</BuildingInfo>` of `BUILDING_HEROIC_EPIC`

```xml
<Actions>
	<Action>
		<When>OnBeginTurn</When>
		<If>
			<EraMax>ERA_MEDIEVAL</EraMax>
			<iEveryTimes>10</iEveryTimes>
		</If>
		<Do>
			<UnitClasses>
				<UnitClassType>UNITCLASS_SWORDSMAN</UnitClassType>
			</UnitClasses>
		</Do>
	</Action>
	<Action>
		<When>OnBeginTurn</When>
		<If>
			<EraMin>ERA_RENAISSANCE</EraMin>
			<iEveryTimes>10</iEveryTimes>
		</If>
		<Do>
			<UnitClasses>
				<UnitClassType>UNITCLASS_MUSKETMAN</UnitClassType>
			</UnitClasses>
		</Do>
	</Action>
</Actions>
```

Help in the game:

- Each turn, in a city with the building (until Medieval, one time in 10): 1 Swordsman
- Each turn, in a city with the building (Renaissance or later, one time in 10): 1 Musketman

What to learn:

- The `OnBeginTurn` of a building happens every turn in each city that has the building. The times are counted for each city too.
- There are two ways to write "every 10 turns". `iEveryTimes` counts **from the turn the building is built**, and runs at every tenth time. `iEveryTurns` runs when **the number of the game turn** can be divided by 10.
- For "if ... then A, else B", write two `Action` with conditions that are never true together.
- The unit appears even without its technology and its resource. If you do not want that, add `<PrereqTech>TECH_IRON_WORKING</PrereqTech>` or another condition to `If`.

Try this:

- Only big cities: add `<CityCondition><iMinPopulation>8</iMinPopulation></CityCondition>` to `If`.
- Great people points instead of a unit: change `Do` to `<iGreatPeoplePoints>20</iGreatPeoplePoints>`.

## 9. Joy and reaction

When you adopt Emancipation **for the first time**, all your cities are happier for 10 turns. When you drop it, all your cities are unhappy for 10 turns.

Where: in `GameInfo\CIV4CivicInfos.xml`, right above the `</CivicInfo>` of `CIVIC_EMANCIPATION`

```xml
<Actions>
	<Action>
		<When>OnAdopt</When>
		<If>
			<iMaxTimes>1</iMaxTimes>
		</If>
		<Do>
			<Target>ALL_CITIES</Target>
			<iHappyTurns>10</iHappyTurns>
		</Do>
	</Action>
	<Action>
		<When>OnRevoke</When>
		<Do>
			<Target>ALL_CITIES</Target>
			<iAngerTurns>10</iAngerTurns>
		</Do>
	</Action>
</Actions>
```

Help in the game:

- When the civic is adopted (up to 1 time in a game): +1 (happiness) for 10 turns in All Cities
- When the civic is dropped: (unhappiness) for 10 turns in All Cities

What to learn:

- The `Actions` of a civic, a technology, a religion or a building work for **every civilization**. The AI gets the same effects.
- A player can adopt and drop a civic again and again. Give a reward an `iMaxTimes`, so nobody gains by doing that.

Try this:

- Every turn with the civic: use `OnBeginTurn`. But an effect that works all the time, like "+1 happiness in the cities", is not an Action. Use the tags that civics already have.
- Only for one civilization: write the `Actions` in a trait, not in the civic. `When` is `OnCivicChanged`, and `If` is `<Civics><CivicType>CIVIC_EMANCIPATION</CivicType></Civics>`.

## 10. The spread of a faith

When Buddhism spreads to a city, the city gets 20 culture. If Buddhism is the state religion, the city is also happier for 10 turns.

Where: in `GameInfo\CIV4ReligionInfo.xml`, right above the `</ReligionInfo>` of `RELIGION_BUDDHISM`

```xml
<Actions>
	<Action>
		<When>OnSpread</When>
		<Do>
			<iCulture>20</iCulture>
		</Do>
	</Action>
	<Action>
		<When>OnSpread</When>
		<If>
			<StateReligion>RELIGION_BUDDHISM</StateReligion>
		</If>
		<Do>
			<iHappyTurns>10</iHappyTurns>
		</Do>
	</Action>
</Actions>
```

Help in the game:

- When the religion spreads to a city: +20 (culture)
- When the religion spreads to a city (Buddhism is the state religion): +1 (happiness) for 10 turns

What to learn:

- The `OnSpread` of a religion is for **the owner of the city** it spreads to. To reward the side that spreads it (the owner of the missionary), write `OnSpreadReligion` in the missionary unit.
- `StateReligion` is a condition about the player. You can also write war (`bAtWar`), a technology (`PrereqTech`), an era (`EraMin`) and so on in `If`. The list is in [actions.md](actions.md#about-the-player).

Try this:

- For the civilization that founds it: change `OnSpread` to `OnFounded`. The city is then the holy city.

## Other things with Actions

Technologies, corporations, projects and improvements have `Actions` too, in the same form as samples 4 and 8. Put the `<Actions>` right above their end tag.

| Where | Example |
|---|---|
| Technology | `OnDiscovered` with `<bFirst>1</bFirst>`: a Great Scientist for the first civilization in the world that discovers it |
| Corporation | `OnFounded`: 200 gold for the civilization that founds it |
| Project | `OnBuilt` with `ALL_CITIES`: every city celebrates when the Apollo Program is finished |
| Improvement | `OnBuilt`: 20 gold when you build a Fort |

## The names of the samples

These are the names for samples 1 to 3, 6 and 7. Paste the ones you use **right above** the `</Civ4GameText>` of your text file (the `CIV4GameText_MyMod.xml` from step 3 of [first-trait.md](first-trait.md)).

```xml
<TEXT>
	<Tag>TXT_KEY_TRAIT_FESTIVAL</Tag>
	<English>Festive</English>
	<French>Festive</French>
	<German>Festive</German>
	<Italian>Festive</Italian>
	<Spanish>Festive</Spanish>
	<Japanese>Festive</Japanese>
</TEXT>
<TEXT>
	<Tag>TXT_KEY_TRAIT_FESTIVAL_SHORT</Tag>
	<English>Fes</English>
	<French>Fes</French>
	<German>Fes</German>
	<Italian>Fes</Italian>
	<Spanish>Fes</Spanish>
	<Japanese>Fes</Japanese>
</TEXT>
<TEXT>
	<Tag>TXT_KEY_TRAIT_AVENGER</Tag>
	<English>Avenger</English>
	<French>Avenger</French>
	<German>Avenger</German>
	<Italian>Avenger</Italian>
	<Spanish>Avenger</Spanish>
	<Japanese>Avenger</Japanese>
</TEXT>
<TEXT>
	<Tag>TXT_KEY_TRAIT_AVENGER_SHORT</Tag>
	<English>Ave</English>
	<French>Ave</French>
	<German>Ave</German>
	<Italian>Ave</Italian>
	<Spanish>Ave</Spanish>
	<Japanese>Ave</Japanese>
</TEXT>
<TEXT>
	<Tag>TXT_KEY_TRAIT_CONQUEROR</Tag>
	<English>Conqueror</English>
	<French>Conqueror</French>
	<German>Conqueror</German>
	<Italian>Conqueror</Italian>
	<Spanish>Conqueror</Spanish>
	<Japanese>Conqueror</Japanese>
</TEXT>
<TEXT>
	<Tag>TXT_KEY_TRAIT_CONQUEROR_SHORT</Tag>
	<English>Con</English>
	<French>Con</French>
	<German>Con</German>
	<Italian>Con</Italian>
	<Spanish>Con</Spanish>
	<Japanese>Con</Japanese>
</TEXT>
<TEXT>
	<Tag>TXT_KEY_PROMOTION_PLUNDERER</Tag>
	<English>Plunderer</English>
	<French>Plunderer</French>
	<German>Plunderer</German>
	<Italian>Plunderer</Italian>
	<Spanish>Plunderer</Spanish>
	<Japanese>Plunderer</Japanese>
</TEXT>
<TEXT>
	<Tag>TXT_KEY_PROMOTION_FOREST_FOLK</Tag>
	<English>Forest Folk</English>
	<French>Forest Folk</French>
	<German>Forest Folk</German>
	<Italian>Forest Folk</Italian>
	<Spanish>Forest Folk</Spanish>
	<Japanese>Forest Folk</Japanese>
</TEXT>
```

## A tag of its own or Actions?

**If something happens once, when something else happens, use `Actions`. If it works all the time, use a tag of its own.** If you are not sure, say it in a sentence. "When ..., you get ..." is an Action. "... is +10%" is a tag.

| You want | How | Chapter |
|---|---|---|
| +10% strength, +20% city attack | A tag. `Actions` cannot do it | [promotion-combat.md](promotion-combat.md) |
| More yields, commerce, happiness, health or less upkeep | A tag. `Actions` cannot do it | [trait-economy.md](trait-economy.md) |
| Other borders, other movement, entering other terrain | A tag. `Actions` cannot do it | [trait-territory.md](trait-territory.md), [promotion.md](promotion.md) |
| A trait only during a war or a golden age | The tag `ConditionalFreeTraits`: you have the trait as long as the condition is true | [trait-hooks.md](trait-hooks.md) |
| A trait for N turns after something happens | `Actions` (sample 2) | [actions.md](actions.md) |
| A part of the gold of the enemy, or a unit like the one you killed | The tag `CombatSpoils`. `Actions` can only give a fixed number and a fixed unit | [promotion.md](promotion.md) |
| All units heal when you conquer a city | The tag `Conquest/bHeal`. `Actions` heal only the unit of the event | [trait-military.md](trait-military.md) |
| Something that has to be calculated, or anything else | `Python` in `Actions`, or a Python hook | [trait-hooks.md](trait-hooks.md) |

Some things can be done in both ways. **Take the tag when you need its finer rules, and `Actions` when you want to combine conditions freely.**

| You want | The tag | With `Actions` |
|---|---|---|
| Units when you found a city | `CityFoundedUnits` ([trait-cities.md](trait-cities.md)) | The same ([first-trait.md](first-trait.md)) |
| A prisoner when you win | `Enslavement` ([promotion.md](promotion.md)). The unit can depend on the enemy. It cannot move in that turn. The other side gets a message too | Sample 6. The unit can move at once |
| Healing and experience for pillaging | `Pillage` ([promotion.md](promotion.md)). Experience only for improvements | Sample 6. Also for routes |
| Experience every turn | `FreeXP` ([promotion.md](promotion.md)). You can set a limit | `OnBeginTurn` and `iExperience`. There is no limit |
| A promotion that goes away with time or when the unit heals | `Expire` ([promotion.md](promotion.md)) | `OnBeginTurn` and `LosePromotions` |
| A promotion for winning | `CombatPromotions` ([promotion.md](promotion.md)) | `OnCombatWin` and `GainPromotions`. You can add conditions about the enemy and the place |
