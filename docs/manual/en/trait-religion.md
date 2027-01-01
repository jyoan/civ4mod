# Trait tags: religion

Tags this mod adds to `TraitInfo` in `CIV4TraitInfos.xml` (the schema is `CIV4CivilizationsSchema.xml`). They deal with the religions of a city, missionaries, the spread of religions and the unhappiness from foreign culture. Every tag is optional. Write the tags in the order of the schema; the `Religion` node goes under the heading "Religions and corporations".

A trait may come from a leader or from a civilization, and the values of all the traits a player has are added up.

## TraitInfo/Religion

A node that gives a bonus **for each religion in a city**. A religion counts if it is present in the city, whichever religion it is. The values are counted at every moment, so they change as soon as a religion spreads to the city or disappears from it.

| Tag | Value | Meaning |
|---|---|---|
| `iHappiness` | int | Happiness of the city for each religion (a negative value is unhappiness). |
| `iHealth` | int | Health of the city for each religion. |
| `Commerces` | list of `<iCommerce>` | Commerce of the city for each religion: gold, research, culture, espionage, in this order. |
| `CommercePercents` | list of `<iCommerce>` | Commerce modifier (%) of the city for each religion, in the same order. |
| `Yields` | list of `<iYield>` | Yield of the city for each religion: food, production, commerce, in this order. |
| `YieldPercents` | list of `<iYield>` (v3) | Yield modifier (%) of the city for each religion, in the same order. |
| `iExperience` | int | Experience points of the units trained in the city, for each religion (a drafted unit gets half, as in the base game). |
| `iGreatPeopleRate` | int (%) | Great person rate modifier of the city for each religion. |
| `bNoStateReligion` | boolean (v3) | The player cannot have a state religion. This does not depend on the number of religions. |
| `NaturalSpread` | node (v4) | Religions also spread by themselves into cities that already have a religion. See [NaturalSpread](#traitinforeligionnaturalspread-v4) below. |

- A list can be shorter than the number of entries; the rest is 0.
- `Commerces` and `Yields` are added to the commerce that religions give in the base game (the holy city shrine and so on), so on the city screen they are shown in the part of religions.
- The happiness, the health and the modifiers appear in the breakdown of the city, in a line "by the number of religions in the city".
- The icon of each religion in the city screen shows the value of that religion in its help text (for example "+5% research").
- The text of the trait shows each line, for example "+1 culture for each religion in the city".
- With `bNoStateReligion` the player has no state religion under any civic. The player cannot convert, and neither diplomacy nor spies can convert the player. When the trait is lost, the earlier state religion comes back. The AI ignores what a civic does for a state religion when it chooses civics.

```xml
<Religion>
	<iHappiness>1</iHappiness>
	<iHealth>1</iHealth>
	<Commerces>
		<iCommerce>0</iCommerce>
		<iCommerce>0</iCommerce>
		<iCommerce>1</iCommerce>
	</Commerces>
	<CommercePercents>
		<iCommerce>0</iCommerce>
		<iCommerce>5</iCommerce>
	</CommercePercents>
	<iExperience>1</iExperience>
	<iGreatPeopleRate>5</iGreatPeopleRate>
</Religion>
```

### Python

- `CvTraitInfo`: `getHappinessPerReligion()`, `getHealthPerReligion()`, `getCommercePerReligion(eCommerce)`, `getCommercePercentPerReligion(eCommerce)`, `getYieldPerReligion(eYield)`, `getExperiencePerReligion()`, `getGreatPeopleRatePerReligion()`, `isNoStateReligion()`.
- `CyPlayer`: `getHappinessPerReligion()`, `getHealthPerReligion()`, `getCommercePerReligion(eCommerce)`, `getYieldPerReligion(eYield)` give the sum of the traits of the player. `isNoStateReligion()`; `getLastStateReligion()` is the state religion, also while the civics or a trait keep it from having an effect (-1 if none).

### TraitInfo/Religion/NaturalSpread (v4)

In the base game a religion spreads by itself (without a missionary) only into a city that has no religion. With this node it also spreads into cities that already have one.

| Tag | Value | Meaning |
|---|---|---|
| `bIntoOwnCities` | boolean | Every religion spreads into the player's cities. |
| `bStateReligion` | boolean | The player's state religion spreads into the cities of all civilizations. |
| `iMaxReligions` | int | A city with this many religions gets no more. No limit when left out or -1. |
| `iChancePercent` | int (%) | Added to the chance of the base game: -50 is half, 100 is double. |

- `bIntoOwnCities` or `bStateReligion` is needed; you can write both.
- The other conditions are those of the base game: the city must be connected by the trade network to a city with influence of the religion, such as its holy city, and a shorter distance gives a better chance. A civic that stops the spread of non-state religions (Theocracy) still does. The spread stops when a war cuts the trade network. A city gets at most one religion a turn.

```xml
<Religion>
	<NaturalSpread>
		<bStateReligion>1</bStateReligion>
		<iMaxReligions>3</iMaxReligions>
		<iChancePercent>-50</iChancePercent>
	</NaturalSpread>
</Religion>
```

Python: `CvTraitInfo.isNaturalSpreadIntoOwnCities()`, `isNaturalSpreadStateReligion()`, `getNaturalSpreadMaxReligions()`, `getNaturalSpreadChancePercent()`.

## TraitInfo/SpecialBuildingNotRequireds

- Value: a list of `<SpecialBuildingNotRequired>`, each with `<SpecialBuildingType>` and `<bNotRequired>`. Optional.
- The same tag and the same format exist in `CivicInfo` (for example the Organized Religion civic).
- A unit that needs the special building (for example the missionary needs a monastery) can be trained without that building. The condition that the city has the religion is not changed.
- The text of the trait shows "Missionaries can be trained without a monastery".
- Python: `CvTraitInfo.isSpecialBuildingNotRequired(eSpecialBuilding)`.

```xml
<SpecialBuildingNotRequireds>
	<SpecialBuildingNotRequired>
		<SpecialBuildingType>SPECIALBUILDING_MONASTERY</SpecialBuildingType>
		<bNotRequired>1</bNotRequired>
	</SpecialBuildingNotRequired>
</SpecialBuildingNotRequireds>
```

## TraitInfo/bOtherReligionsToCapital

- Value: boolean. Default false.
- When another civilization founds a religion, that religion spreads to your capital.
- It does not go back to religions that were founded before the player got the trait. It does nothing before the game starts and in the World Builder, and nothing if the player has no capital.
- The text of the trait shows a line about it.
- Python: `CvTraitInfo.isOtherReligionsToCapital()`.

## TraitInfo/PyOnOtherReligionFounded

- Value: a Python expression (a string). Optional.
- A hook that is called after another civilization (a living player) has founded a religion, and after `bOtherReligionsToCapital` has spread it to the capital. It is called for the players who have the trait.
- Names that the expression can use: `pPlayer` (the player who has the trait), `eTrait`, `pCity` (the holy city of the new religion), `eReligion`, `iFounder` (the player number of the founder).
- As with the other hooks, it is not called before the game starts and in the World Builder.
- The text of a hook is not shown automatically; write it in the `Help` of the trait.
- Example, a missionary appears in the capital:

```xml
<PyOnOtherReligionFounded>createMissionaries(pPlayer, eReligion, 1, pPlayer.getCapitalCity())</PyOnOtherReligionFounded>
```

## TraitInfo/bNoForeignCultureAnger

- Value: boolean. Default false.
- The cities of the player have no unhappiness from the culture of other civilizations. In the base game, the culture of the other living teams is counted, and the culture of a team at war with you counts more.
- The text of the trait shows a line about it.
- Python: `CvTraitInfo.isNoForeignCultureAnger()`.
