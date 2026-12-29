# Corporation tags

Tags this mod adds to `CIV4CorporationInfo.xml` (the file of the base game, with its schema `GameInfo\CIV4GameInfoSchema.xml`).

## CorporationInfo/PrereqOrTraits

- File: `CIV4CorporationInfo.xml`
- Value: a list of `<TraitType>` elements. Optional; the default is an empty list (no restriction).
- Only a player who has at least one of the listed traits can found the corporation. This is checked when a headquarters building is built, including the Great Merchant action "Build Corporation Headquarters".
- It does not stop a player from capturing a headquarters or from spreading the corporation with executives.
- The description of the corporation (Civilopedia and hover text) shows "Requires: <trait>".
- Traits are loaded before corporations, so any trait can be named.
- Place the element at the end of `<CorporationInfo>`, as in the schema.

```xml
<CorporationInfo>
	...
	<PrereqOrTraits>
		<TraitType>TRAIT_FINANCIAL</TraitType>
	</PrereqOrTraits>
</CorporationInfo>
```

### Python

- `CyPlayer.isCorporationTraitAllowed(eCorporation)`: true if the player meets the trait condition of the corporation. A player slot without a leader gets true only for corporations that list no traits.
- `CyGame.isCorporationInGame(eCorporation)`: true if the corporation has been founded, or if any living player meets its trait condition.

### Interface

- On the city screen, the corporation icons in the upper right show only the corporations that are in the city or for which `isCorporationInGame` is true, packed from the left. With more than seven icons the spacing is narrowed from 34 to `204 / (number - 1)` pixels.
- The tech tree does not show the headquarters of a corporation that the player cannot found.

## NUM_CORPORATION_PREREQ_BONUSES

- File: `GlobalDefinesAlt.xml`
- Value: integer. The base game uses 5; this mod uses 6.
- The number of bonuses a corporation can list as prerequisites. Raise it when a corporation needs more bonuses. It only sets the size of the list, so other corporations are not affected.

## Adding an eighth corporation

The symbols of the corporation and of its headquarters are the 28th and 29th cells of the row of religions and corporations in the font sheets. Draw them in these cells and save both sheets in `Assets\res\Fonts\`:

| File | Cell size | Top of the row |
|---|---|---|
| `GameFont.tga` | 22 x 21 pixels | 134 |
| `GameFont_75.tga` | 17 x 17 pixels | 106 |

## Borrowing the symbols of another religion or corporation (`FontSymbolOf`) (v3)

The font is one sheet, and the symbols of the religions and the corporations are in a fixed order. One religion more moves the symbols of all the corporations after it by two cells, and they show the pictures of the wrong corporations. For a religion or a corporation that has no picture yet, and for the ones for testing, `FontSymbolOf` takes the symbols of another religion or corporation:

```xml
<FontSymbolOf>RELIGION_JUDAISM</FontSymbolOf>
```

- The value is the type of the religion (corporation) to borrow from. It works in `ReligionInfo` and in `CorporationInfo`.
- The religion (corporation) with the tag takes no cell of the sheet, so no other symbol moves.
- Borrow from another religion (corporation) that has no `FontSymbolOf` itself. If it cannot be found, the item keeps its own cell.
