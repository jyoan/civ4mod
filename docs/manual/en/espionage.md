# Espionage mission tags

Tags this mod adds to `EspionageMissionInfo` in `CIV4EspionageMissionInfo.xml` (the schema is `GameInfo\CIV4GameInfoSchema.xml`). All of them are optional and go at the end of the `<EspionageMissionInfo>` element, in the order below. A tag you leave out is 0, false, or an empty list.

## EspionageMissionInfo/PrereqOrTraits

- File: `CIV4EspionageMissionInfo.xml`
- Value: a list of `<TraitType>` elements. Optional (the default is an empty list = no restriction).
- Only a player who has **at least one** of the listed traits can use the mission. The trait may come from the leader or from the civilization.
- It works on the list of missions of the spy, on the cost shown by the espionage advisor, and on the AI.
- The text of a trait shows a line "Espionage missions: ..." with the names of the missions that list the trait.
- The line also shows on the civilization selection screen and in the Civilopedia of the main menu (since v2).

```xml
<EspionageMissionInfo>
	...
	<PrereqOrTraits>
		<TraitType>TRAIT_SECRET_POLICE</TraitType>
	</PrereqOrTraits>
</EspionageMissionInfo>
```

## EspionageMissionInfo/DisableTraits

- Value: a list of `<TraitType>` elements. Optional.
- A player who has **at least one** of the listed traits cannot use the mission, even if it is allowed by `PrereqOrTraits`.
- The text of a trait shows a line "Cannot do the espionage missions: ...".
- Use it to remove a mission from a civilization, for example a mission of a peaceful civilization that does not use spies for sabotage.

```xml
<DisableTraits>
	<TraitType>TRAIT_PEACEFUL</TraitType>
</DisableTraits>
```

### Python

- `CyPlayer.isEspionageMissionAllowed(eMission)`: true if the player may use the mission, by `PrereqOrTraits` and `DisableTraits`.

## EspionageMissionInfo/bKillGreatPerson

- Value: boolean. Default false.
- The mission kills a great person that is settled in the target city. What is removed is one free specialist that does not come from a building, that is, a settled great person (specialists that come from events count too).
- The mission must have `bIsTwoPhases` 1. In the first phase the spy chooses the kind of specialist (the kinds that the city has).
- The cost is `iCost`, changed by the game speed in the same way as the other missions that are paid with research (a slower game costs more).
- The target is told that a great person was killed.

## EspionageMissionInfo/bKidnapGreatPerson

- Value: boolean. Default false.
- The mission removes a settled great person in the target city, like `bKillGreatPerson`, and the great person unit is created for the player who did the mission, in the capital of that player.
- A player who has no capital cannot kidnap.
- The mission must have `bIsTwoPhases` 1, to choose the kind of specialist.
- Both sides are told by messages.

```xml
<EspionageMissionInfo>
	<Type>ESPIONAGEMISSION_KIDNAP_GREAT_PERSON</Type>
	...
	<iCost>800</iCost>
	<bIsTwoPhases>1</bIsTwoPhases>
	<bTargetsCity>1</bTargetsCity>
	<iDifficultyMod>50</iDifficultyMod>
	...
	<bKidnapGreatPerson>1</bKidnapGreatPerson>
</EspionageMissionInfo>
```

### Python

- `CyPlayer.getGreatPersonUnit(eSpecialist)`: the unit that a great person of this specialist type becomes.

### Missions that the mod adds

| Mission | iCost | iDifficultyMod |
|---|---|---|
| `ESPIONAGEMISSION_KILL_GREAT_PERSON` | 500 | 25 |
| `ESPIONAGEMISSION_KIDNAP_GREAT_PERSON` | 800 | 50 |

Anyone can use them, as nothing is written in `PrereqOrTraits`. Give them a `PrereqOrTraits` to make them a special ability.

## EspionageMissionInfo/bSwitchAnyCivic, iSwitchCivicCostFactor

- Value: `bSwitchAnyCivic` is a boolean (default false), `iSwitchCivicCostFactor` is an int (default 0).
- The mission forces the target player to change to a civic that the player can adopt and does not have now. The base game mission can only force a civic that the spy's civilization has; this tag allows **any** civic that the target can adopt.
- The mission must have `bIsTwoPhases` 1. In the first phase the spy chooses the civic.
- If the civic option has several slots (see `CivicOptionExtraSlots`), the civic in the first slot is replaced.
- `iSwitchCivicCostFactor` is the factor of the cost, in the same way as in the base game missions that change a civic (the base game uses 60000). The cost is also changed by `iDifficultyMod`.

```xml
<iSwitchCivicCostFactor>90000</iSwitchCivicCostFactor>
...
<bSwitchAnyCivic>1</bSwitchAnyCivic>
```

### Mission that the mod adds

`ESPIONAGEMISSION_SUBVERT_CIVIC`: factor 90000 (60000 in the base game mission), `iDifficultyMod` 50.

## EspionageMissionInfo/bSwitchAnyReligion, bSwitchNoReligion, iSwitchReligionCostFactor

- Value: `bSwitchAnyReligion` and `bSwitchNoReligion` are booleans (default false), `iSwitchReligionCostFactor` is an int (default 0).
- `bSwitchAnyReligion`: the mission forces the target player to change the state religion to any religion that exists in a city of the target, and that is not the state religion now.
- `bSwitchNoReligion`: "no state religion" is also in the list of choices.
- The mission must have `bIsTwoPhases` 1, to choose the religion.
- `iSwitchReligionCostFactor` is the factor of the cost (the base game uses 60000), like `iSwitchCivicCostFactor`.
- If the state religion is abolished, the target is told that "enemy spies took over the clergy and abolished our state religion".

```xml
<iSwitchReligionCostFactor>90000</iSwitchReligionCostFactor>
...
<bSwitchAnyReligion>1</bSwitchAnyReligion>
<bSwitchNoReligion>1</bSwitchNoReligion>
```

### Mission that the mod adds

`ESPIONAGEMISSION_SUBVERT_RELIGION`: factor 90000 (60000 in the base game mission), `iDifficultyMod` 50.

## EspionageMissionInfo/bSeeWonderProduction, bSeeWarPlans, bSeeHiddenAttitude

- Value: boolean, default false.
- For a passive mission (`bIsPassive` 1). While the player has at least as many espionage points against a civilization as the mission costs, the player sees the information about that civilization. It needs no spy and uses up no points. It works like `bSeeDemographics` and `bSeeResearch` of the base game.

| Tag | What the player sees |
|---|---|
| `bSeeWonderProduction` | The world wonders that the cities of the other civilization are building. |
| `bSeeWarPlans` | The war plans of the other civilization (AI only). |
| `bSeeHiddenAttitude` | The parts of the attitude of that civilization that the base game hides (also its attitude toward other AIs). |

- What is shown, and where, is the same as with `Reveal` of the traits (`trait-diplomacy.md`). `Reveal` always shows it for every civilization, a mission only for those the player has enough points against. One of the two is enough.
- The messages about a new world wonder and a new war plan also come only from civilizations the player has enough points against at that moment.
- The cost is `iCost`. As with the other passive missions, it rises with the espionage points that the other civilization has against the player.
- One mission can have several of these tags.
- Without `PrereqOrTraits`, every civilization can use the mission.
- The tags only show information, so the AI gains nothing from them.
- No mission of this mod uses these tags.

```xml
<EspionageMissionInfo>
	<Type>ESPIONAGEMISSION_SEE_WAR_PLANS</Type>
	...
	<iCost>150</iCost>
	<bIsPassive>1</bIsPassive>
	<bIsTwoPhases>0</bIsTwoPhases>
	<bTargetsCity>0</bTargetsCity>
	<bSelectPlot>0</bSelectPlot>
	<TechPrereq>NONE</TechPrereq>
	...
	<PrereqOrTraits>
		<TraitType>TRAIT_SPY_NETWORK</TraitType>
	</PrereqOrTraits>
	<bSeeWarPlans>1</bSeeWarPlans>
</EspionageMissionInfo>
```

### Python

- `CyPlayer.canSeeWonderProduction(ePlayer)`, `canSeeWarPlans(ePlayer)`, `canSeeHiddenAttitude(ePlayer)`: true if the player sees this information about that player, by `Reveal` of the traits or by a mission.

## EspionageMissionInfo/SmuggleBonuses

- Value: a list of `<BonusType>` elements (v3). Optional (the default is an empty list = the mission does not smuggle).
- A spy does the mission on a plot in the territory of the target that has a resource of the list. If it succeeds, one of that resource is added to the **capital** of the player who did the mission.
- The plot, the improvement and the resource of the target do not change. The plot needs no improvement, and it can be the plot of a city.
- A player who has the resource of their own cannot do the mission. What counts: a resource in the territory of the player (also without an improvement), a resource that a building, a corporation or a trait gives, and a resource smuggled before. A resource that the player gets in a trade does not count.
- A player who has no capital cannot smuggle.
- If the player moves the capital or loses it, the smuggled resource moves to the new capital. The player can also trade it to other civilizations.
- The `TechCityTrade` of the resource is not checked. To ask for a technology, write it in the `TechPrereq` of the mission.
- The cost is `iCost`, changed by the game speed in the same way as the other missions that are paid with research.
- Write `bSelectPlot` 1, `bTargetsCity` 0 and `bIsTwoPhases` 0 in the mission, as in the base game mission that destroys an improvement.
- In the line "Espionage missions: ..." of the text of a trait, the names of the resources follow the name of the mission.
- The target is told that the resource was smuggled.

```xml
<EspionageMissionInfo>
	<Type>ESPIONAGEMISSION_SMUGGLE_SILK</Type>
	...
	<iCost>75</iCost>
	<bIsTwoPhases>0</bIsTwoPhases>
	<bTargetsCity>0</bTargetsCity>
	<bSelectPlot>1</bSelectPlot>
	<TechPrereq>TECH_CALENDAR</TechPrereq>
	...
	<iDifficultyMod>-50</iDifficultyMod>
	...
	<PrereqOrTraits>
		<TraitType>TRAIT_SILK_MONKS</TraitType>
	</PrereqOrTraits>
	<SmuggleBonuses>
		<BonusType>BONUS_SILK</BonusType>
		<BonusType>BONUS_DYE</BonusType>
	</SmuggleBonuses>
</EspionageMissionInfo>
```

### Python

- `CyPlayer.getSmuggledBonus(eBonus)`: how many of the resource the player has smuggled.

## EspionageMissionInfo/BuyCity

The conditions and the price of a mission that buys a city (v3). A mission buys a city when `iBuyCityCostFactor` of the base game is more than 0 (no mission of the base game uses it). `BuyCity` adds conditions to it.

| Tag | Value | Meaning |
|---|---|---|
| `bArmy` | boolean | Only for a city of an enemy at war, with a land unit of the player next to it. |
| `bNoCapital` | boolean | Not for a capital. |
| `iCostPerPopulation` | int | Percent added to the cost for each population of the city after the first. |
| `iCostPerDefender` | int | Percent added to the cost for each unit that defends the city. |

- The cost starts from `iBuyCityCostFactor` / 100 (at normal speed, changed by the game speed). The two tags above and the modifiers of the base game (distance, culture, a spy that waited in the city and so on) multiply it.
- If the mission succeeds, the city belongs to the player. It keeps its population and its buildings and has no period of revolt.
- With `bArmy`, the strongest unit next to the city marches in (it has no movement points left), and the enemies in the city are moved to a plot nearby. Without it, the cities of civilizations at peace can be bought too.
- For `bArmy`, a land unit counts if it can fight and capture cities. Units in a transport and units that hide their nationality do not count.
- In peace talks the city counts as much as a captured one.
- A player in the One City Challenge cannot use the mission.
- Write `PrereqOrTraits`, or every civilization can use the mission.
- The text of a trait shows the conditions and the cost of each such mission.

```xml
<EspionageMissionInfo>
	<Type>ESPIONAGEMISSION_EXAMPLE_BUY_CITY</Type>
	...
	<iCost>0</iCost>
	<bIsTwoPhases>0</bIsTwoPhases>
	<bTargetsCity>1</bTargetsCity>
	<bSelectPlot>0</bSelectPlot>
	...
	<iBuyCityCostFactor>30000</iBuyCityCostFactor>
	...
	<PrereqOrTraits>
		<TraitType>TRAIT_EXAMPLE_BRIBERY</TraitType>
	</PrereqOrTraits>
	<BuyCity>
		<bNoCapital>1</bNoCapital>
		<bArmy>1</bArmy>
		<iCostPerPopulation>10</iCostPerPopulation>
		<iCostPerDefender>25</iCostPerDefender>
	</BuyCity>
</EspionageMissionInfo>
```

## The AI

The AI uses the missions of this mod when it evaluates the targets of its spies:

- A mission that makes the target unhappy is valued only if the mission has `PrereqOrTraits`, that is, if it is a special ability. The value is 16 for each turn of each angry citizen that the mission causes beyond the happiness that the target has to spare.
- Killing a great person and kidnapping a great person are valued by 250 for each great person point. Kidnapping adds the same value again, and the value of the great people threshold. The AI may stay in the city and save espionage points until it can pay for the mission.
- Changing a civic is done only to a civic that is worse for the target. The value is 2 for each citizen of the target plus 2 times the loss.
- Changing the religion is valued by the loss of the religion values, plus 3 for each citizen and the loss. The AI never removes its own state religion.
- Smuggling is valued by 2 times what one more of the resource is worth to the AI. A spy of the AI goes to a plot it can pay the mission for if it gets there within 10 turns, and does the mission in the turn after it arrived. The AI does not smuggle from a civilization that it is friendly to.
- An AI that can buy cities saves espionage points before and during a war, sends its spies to the enemy cities that its army is close to, and buys them as soon as it can pay. During the war it does no other mission against that enemy until it has the points for two cities.
- The anarchy counter of a mission is not used by the AI.
