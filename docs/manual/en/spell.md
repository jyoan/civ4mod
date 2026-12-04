# Spell tags

Spells are actions of a unit that appear as buttons in the unit's action bar (a mage that casts a fireball, a missionary that summons help). The system comes from FFH2, and the names of the tags, files and functions are the same as in FFH2. Only units can cast spells.

- File: `Assets\XML\Units\CIV4SpellInfos.xml`, with its own schema `Assets\XML\Units\CIV4SpellSchema.xml`.
- Every tag below is optional. A tag you leave out is 0, false, or "none", except `iDamageLimit` (100) and `iCreateUnitNum` (1).
- Write the tags in the order of the schema.
- A spell appears in the Civilopedia in the category "Spells", and its button shows a hover text made from the tags (see "Text" below).

```xml
<SpellInfo>
	<Type>SPELL_BLESSING</Type>
	<Description>TXT_KEY_SPELL_BLESSING</Description>
	<Civilopedia>TXT_KEY_SPELL_BLESSING_PEDIA</Civilopedia>
	<PromotionPrereq1>PROMOTION_PRIEST</PromotionPrereq1>
	<bHasCasted>1</bHasCasted>
	<iRange>1</iRange>
	<bImmuneEnemy>1</bImmuneEnemy>
	<bAllowAI>1</bAllowAI>
	<AddPromotionType1>PROMOTION_BLESSED</AddPromotionType1>
	<bDisplayWhenDisabled>1</bDisplayWhenDisabled>
	<Effect>EFFECT_PROMOTION_UNIT</Effect>
	<Button>,Art/Interface/Buttons/Promotions/Medic1.dds,Art/Interface/Buttons/Promotions_Atlas.dds,3,4</Button>
</SpellInfo>
```

## Identity and button

| Tag | Value | Meaning |
|---|---|---|
| `Type` | text | The name of the spell, `SPELL_...`. Required. |
| `Description` | text key | The name shown on the button. Required. |
| `Civilopedia` | text key | The text of the Civilopedia page ("History"). |
| `Strategy` | text key | Strategy text. |
| `Help` | text key | An extra line in the hover text. Effects written in Python are not described automatically, so describe them here. |
| `Button` | text | The icon: a path to a `.dds` file, or `,<small icon>,<atlas>,<x>,<y>` to take a cell of an atlas. |
| `HotKey`, `bAltDown`, `bShiftDown`, `bCtrlDown`, `iHotKeyPriority` | | A hotkey, as for the other actions. |
| `iOrderPriority` | int | The order of the button among the actions. |
| `bDisplayWhenDisabled` | bool | Show the button (greyed out) while the spell cannot be cast. Without it the button appears only when the spell can be cast. |

## Who can cast it, and where

All the conditions that you write must hold.

**The unit**

| Tag | Meaning |
|---|---|
| `PromotionPrereq1`, `PromotionPrereq2` | The caster has the promotion (both, if both are written). |
| `UnitPrereq` | The caster is exactly this unit. |
| `UnitClassPrereq` | The caster is of this unit class. |
| `UnitCombatPrereq` | The caster is of this unit combat type. |
| `iCasterMinLevel` | The caster has at least this level. |
| `bCasterNoDuration` | The caster is not a summoned unit that will disappear. |
| `PromotionInStackPrereq` | Another unit of the same owner on the tile has this promotion. The caster itself must not have it. |
| `UnitInStackPrereq` | Another unit of the same owner of this type is on the tile. The caster itself must not be of the type. |

**The owner**

| Tag | Meaning |
|---|---|
| `CivilizationPrereq` | The caster's civilization. |
| `TechPrereq` | The team has the technology. |
| `StateReligionPrereq` | The owner's state religion. |
| `BuildingClassOwnedPrereq` | The owner has this building class in any city. |
| `iCost` | A positive value: the owner needs this much gold, which is spent (see "Effects"). |

**The place**

| Tag | Meaning |
|---|---|
| `BuildingPrereq` | The caster is in a city with this building. |
| `CorporationPrereq` | The caster is in a city with this corporation. |
| `ImprovementPrereq` | The tile has this improvement. |
| `FeatureOrPrereq1`, `FeatureOrPrereq2` | The tile has one of these features. |
| `bInBordersOnly` | The tile is in the owner's borders. |
| `bInCityOnly` | The tile is a city (any owner's). |
| `bAdjacentToWaterOnly` | One of the 8 surrounding tiles is water (sea or lake; rivers and oases do not count). |

**Timing**

| Tag | Meaning |
|---|---|
| `bHasCasted` | After casting, the unit cannot cast again this turn (except a spell with `bIgnoreHasCasted`). The mark is cleared at the start of the owner's turn and is kept when the unit upgrades. |
| `bIgnoreHasCasted` | The spell can be cast even if the unit has already cast this turn. |
| `bGlobal` | A world spell: each player can cast one world spell per game, all world spells together. The button asks for a confirmation, and all players get a message (an unmet leader is shown as unknown). |
| `PyRequirement` | A Python expression that must give true (see "Python"). |

A unit that cannot move because of the effect of a spell (`iImmobileTurns` or `iDelay`) cannot cast. An AI unit casts only spells with `bAllowAI`.

A spell that has no effect cannot be cast: at least one effect has to work at that moment (a summon, a promotion to give or remove, a conversion, a building, a feature, an improvement, a religion, population, gold, damage or immobility with a target, `bRemoveHasCasted`, or `PyResult`).

## Effects

Effects on the caster, on the tile it stands on, or on the city it is in:

| Tag | Value | Meaning |
|---|---|---|
| `AddPromotionType1` to `3` | promotion | Give promotions. See "Effects on units around" for who gets them. A unit that already has the promotion does not count. |
| `RemovePromotionType1` to `3` | promotion | Remove promotions. |
| `bBuffCasterOnly` | bool | `1`: the promotions go to the caster only. `0` (default): to the units in `iRange` (see below). |
| `ConvertUnitType` | unit | Change the caster into this unit. Experience, promotions, the "has cast" mark and the cargo are kept; the new unit cannot move this turn. A unit that already is of that type cannot cast. Other effects and `PyResult` act on the old unit. |
| `CreateBuildingType` | building | Build it in the city. Only in the owner's own city. A city that already has the building cannot cast the spell. The limits on wonders are not checked. |
| `CreateFeatureType` | feature | Create a feature on the tile. Not in a city, not in another team's borders, and only on a tile without a feature (a tile with an improvement only if its owner keeps that feature with the trait tag `MaintainFeatures`; a feature that forbids improvements is not allowed). The feature must be able to exist on that terrain. |
| `CreateImprovementType` | improvement | Build an improvement on the tile. Not in a city, not in another team's borders, and only on a tile without an improvement. |
| `SpreadReligion` | religion | Spread the religion to the city the caster is in (any owner's; a religion that is not founded yet spreads too). |
| `iChangePopulation` | int | Change the population of the city. In the owner's own city only, and the city keeps at least 1 population. |
| `iCost` | int | A positive value is gold spent, a negative value is gold gained. Gold is spent before the effects. |
| `bSacrificeCaster` | bool | The caster disappears after the spell. |
| `bRemoveHasCasted` | bool | Clear the "has cast" mark of the caster, so that it can cast again this turn. Usable only by a unit that has cast this turn, and not by a summoned unit that will disappear. |
| `Effect` | effect | A visual effect (`EFFECT_...` of `CIV4EffectInfos.xml`). |
| `Sound` | text | A sound script (`AS2D_...`). |
| `PyResult` | text | A Python expression run as the last effect (see "Python"). |

The effects happen in this order: summon, promotions, conversion, building, feature, improvement, religion, damage, immobility, clearing the "has cast" mark, gold gained, population, effect and sound with the message, `PyResult`, and last the disappearance of the caster.

## Effects on units around

| Tag | Value | Meaning |
|---|---|---|
| `iRange` | int | The area: a square, `iRange` tiles in each direction from the caster. 0 is the caster's tile only. |
| `iDamage` | int | Damage to each target: 50% to 149% of `iDamage` (`iDamage / 2` plus a random number below `iDamage`), not above `iDamageLimit`. At 100 the unit dies; the caster's owner gets the kill. Defence, level and city defence do not reduce it. |
| `iDamageLimit` | int | The damage cannot take a unit above this value (default 100). |
| `iImmobileTurns` | int | Targets that are not already immobile cannot move for this many turns, counted on their owner's turns. The timer goes down at the start of its owner's turn, so for a player whose turn has not come yet in the current round, use one more. Immobile units still defend. |
| `bImmuneTeam` | bool | Units of the caster's team are not targets. |
| `bImmuneEnemy` | bool | Units of a team at war with the caster are not targets. |
| `bImmuneFlying` | bool | Air units are not targets. |

- Promotions reach the units on the tile of the caster too (the caster included); damage and immobility do not.
- Units of another team that is not at war with the caster are never targets. A unit that hides its nationality (a privateer) counts as at war. Units of other teams are targets only when they are visible to the caster's team.
- Promotions are given only to units that have a unit combat type (not to settlers or workers). The `UnitCombats` of the promotion is not checked.
- The hover text of a unit shows "Immobile" for a unit that cannot move.

## Summon, miscast, delay

| Tag | Value | Meaning |
|---|---|---|
| `CreateUnitType` | unit | Summon this unit on the caster's tile. |
| `iCreateUnitNum` | int | How many (default 1). |
| `bPermanentUnitCreate` | bool | The summoned units stay. Otherwise they disappear after a time (below). |
| `bCopyCastersPromotions` | bool | The summoned unit gets all the promotions of the caster (not the promotion of a great general leader). |
| `CreateUnitPromotion` | promotion | The summoned unit gets this promotion. |
| `iMiscastChance` | int | The percent chance that the spell fails. A failed spell has no effect and costs no gold, but counts as cast (`bHasCasted`, `bGlobal`). |
| `PyMiscast` | text | A Python expression run when the spell fails. |
| `iDelay` | int | The caster cannot move for this many turns, and the effects happen at the start of its owner's turn that many turns later. Each effect is checked again then. The gold is paid at the start; if the caster dies meanwhile it is not returned. The failure check and the world spell message happen once. |

A unit cannot be summoned when:
- a disappearing unit would summon its own type;
- an enemy is visible on the caster's tile;
- the tile is not a place for the unit (a land unit on water, a sea unit on land; a city or a fort is fine);
- the unit class would exceed its limit (nation, team or world).

**Summoned units that disappear** (without `bPermanentUnitCreate`):
- They disappear after `1 + the sum of iSummonDuration of the owner's traits` turns. They can move on the turn they are summoned. The unit's hover text shows the turns left.
- They cost no upkeep, cannot be captured, and when killed they cause no war weariness or war success.
- A unit they capture with `iCombatCapturePercent` disappears after the same number of turns.
- Upgrading or converting keeps the turns left.
- They cannot cast spells with `bRemoveHasCasted` or `bCasterNoDuration`.

**Permanent summoned units** (`bPermanentUnitCreate`):
- They cannot move on the turn they are summoned.
- The number of them is limited: the number of the owner's units that meet the conditions of the spell (promotion, unit, unit class, unit combat) must be larger than the number of units of the summoned unit class. So each caster can have one permanent unit.

## Python

The Python file is `Assets\Python\EntryPoints\CvSpellInterface.py`.

`PyRequirement`, `PyResult` and `PyMiscast` are Python expressions. In them, `pCaster` is the casting unit (`CyUnit`) and `eSpell` is the spell. Common functions with arguments can be called from the XML:

```xml
<PyRequirement>reqNotHasPromotion(pCaster, 'PROMOTION_BLESSED')</PyRequirement>
<PyResult>spellGainGold(pCaster, 25)</PyResult>
```

- `PyRequirement` gives true when the spell can be cast. It is called every time the action buttons are drawn, separately on each computer, so it must not change the game.
- `PyResult` and `PyMiscast` run on every computer of a multiplayer game. Use `CyGame().getSorenRandNum(iNum, "reason")` for random numbers.
- To remove the caster in `PyResult`, use the delayed kill `pCaster.kill(True, -1)`.
- Python effects are not described in the hover text. Describe them with `Help`.

Common functions in `CvSpellInterface.py`:

| Function | Use in | Meaning |
|---|---|---|
| `reqNotHasPromotion(pCaster, szPromotion)` | `PyRequirement` | The caster does not have the promotion. |
| `reqInWarEnemyCity(pCaster)` | `PyRequirement` | The caster is in a city of a team at war with its team, and peace is possible (not a vassal, and no trait forbids peace). |
| `spellAddPromotion(pCaster, szPromotion)` | `PyResult` | Give the caster the promotion. |
| `spellGainGold(pCaster, iGold)` | `PyResult` | Give the owner gold. |
| `spellDamageCaster(pCaster, iDamage)` | `PyResult`, `PyMiscast` | Damage the caster. |
| `spellForcePeaceWithCityOwner(pCaster)` | `PyResult` | Make peace between the caster's team and the owner of the city it is in, and remove the caster. |

The common functions of `CvHookUtils.py` (`gainGold`, `createUnits`, `addPromotion`, ...) can be used too.

Python access to spells: `gc.getNumSpellInfos()`, `gc.getSpellInfo(i)`, `CyUnit.canCast`, `cast` (does not check `canCast`), `isHasCasted`, `setHasCasted`, `getDuration`, `setDuration`, `changeDuration`, `getDelayedSpell`, `CyPlayer.getSummonDuration`, `CyGameTextMgr.getSpellHelp(iSpell, bCivilopediaText)`.

## AI

| Tag | Value | Meaning |
|---|---|---|
| `bAllowAI` | bool | The AI (barbarians too) may cast this spell. Default 0. |
| `iAIWeight` | int | Added to the value of the spell for the AI. |

The AI casts at most one spell per unit, the one with the highest value above 0, at the start and at the end of its turn. It does not move in order to cast. It does not value a religion, clearing the "has cast" mark, a delay, a world spell or `PyResult`, so give those spells a value with `iAIWeight`. The values:
- A summon: unit strength x 100 x the number of units, only if an enemy is visible within the unit's movement range.
- A promotion: the AI's value of the promotion (a promotion that helps an enemy counts as a loss).
- Damage: damage x 10 for each enemy and x -20 for each unit of its own team.
- Immobility: turns x 20 for each enemy that can move (-20 for its own team).
- A conversion: the difference between the values of the new and the old unit.
- A building: the AI's value of the building.
- A feature or an improvement: 10. Population: 50 for each. Gold: -4 for each spent, +4 for each gained.
- A disappearing caster: level x the value of the unit is subtracted.
- The value is lowered by the miscast chance.

## Text

The hover text of the button and the Civilopedia text are made from the tags: first "world spell", then the conditions, the effects, `Help`, the place conditions, and the cost, delay, miscast chance and loss of the caster. The text keys that FFH2 has use the same names (`TXT_KEY_SPELL_...`).

The Civilopedia page of a spell shows the button, the requirements (with links to units, buildings and so on), the effects, the special abilities (the same text as the hover text), and the history (`Civilopedia`).

## Differences from FFH2

- The AI does not move in order to cast, and the automation tags of FFH2 do not exist.
- `iCreateUnitNum` is 1 when left out.
- A spell never affects a unit of another team that is not at war with the caster (`bImmuneNeutral` and `bCausesWar` do not exist).
- Damage is not reduced by defence, level, city defence or damage type.
- `iImmobileTurns` counts on the target's own turns.
- `CreateBuildingType` and `iChangePopulation` work in the owner's own city only. `CreateImprovementType` does not work in the borders of another team.
- A permanent summon is limited by the number of possible casters, not by promotions and religions.
- A delayed spell is checked for failure once.
- There is no game option "no world spells".
