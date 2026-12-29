# Drawing the walls of the labyrinth and of the border as the Great Wall

The walls of the labyrinth ([`raiseLabyrinth`](trait-hooks.md)) and those on the border ([`Borders/Wall`](trait-territory.md)) are shown with **the art of the Great Wall** or as **orange lines** on the edges of the tiles. The module `Assets\Modules\EdgeWalls` draws the art. The walls work the same either way (units at war with the owner cannot cross them).

`ModularLoading` in the `.ini` of the mod (`<mod name>.ini` in the folder of the mod) decides which one you see.

| Mod | Comes with | The walls are |
|---|---|---|
| Trait Workshop: Civilizations | `1` | the Great Wall (the labyrinth of Minos and the wall of Hadrian) |
| Trait Workshop | `0` | orange lines (no trait of this mod builds walls) |

## Switching

1. Close the game.
2. Open the `.ini` of the mod and set `ModularLoading` to `1` for the Great Wall, or to `0` for the lines.
3. Delete the cache of the game (the `*.dat` files in the `cache` folder of Beyond the Sword under `My Games`, as the README describes).
4. Start the game and load the mod.

Note:

- **Do not switch during a game.** The pictures add 63 resources, so a game saved before the switch cannot be loaded.
- In multiplayer, all players need the same setting.
- With `ModularLoading = 1`, all the other modules in `Assets\Modules` are read too.
- With the Great Wall, the list of the resources in the WorldBuilder ends with the 63 resources of the art (the icon of a fort). On a map they are only a picture and stop nobody.

## Adding it to your own mod

If you copy the folder of this mod, the steps above are all you need. To add the walls to a mod of your own, do these three things. You do not have to edit the XML files of the game (`CIV4BonusInfos.xml` and the others).

1. Copy the whole folder `Assets\Modules\EdgeWalls\` (it has its own copies of the schemas).
2. Copy `Assets\Art\Structures\Buildings\Great_Wall\EdgeWall_*.nif` to the same folders. The models use the texture of the Great Wall of the game, so they show nothing from another folder.
3. Set `ModularLoading` to `1` in the `.ini`.

You need the `CvGameCoreDLL.dll` of this mod (the walls and their display are in the DLL).

## How they look

- The game draws one improvement and one resource on a tile. The walls are drawn in the place of the resource, so the farm, the mine or another improvement still shows.
- A tile with a resource draws no walls itself. The tile on the other side of the edge draws the wall (also for a resource that is not visible yet). The towers on its corners are drawn by tiles without a resource too.
- The labyrinth builds no wall between two tiles with resources, nor at a corner whose diagonal tiles to the north east and south west both have resources (with the lines too).
- This is only the picture. The improvement, the resource and the yields do not change. The resources of the walls are not in the Civilopedia and are never placed on a map.

## Other pictures

For a hedge, a fence or another picture, change the `NIF` entries of `EdgeWalls_CIV4ArtDefines_Bonus.xml` of the module to your own models. Keep the names (`Type`), because the DLL looks them up by name.

- The names are `BONUS_EDGE_WALL_<parts>`.
- `<parts>` lists the edges the model draws in the order north `N`, east `E`, south `S`, west `W`, followed by `T` when it has the tower of the south west corner and `U` when it has the tower of the north east corner (63 names, such as `N`, `NS`, `NESWT`, `T`, `SU` and `TU`).
- A model is one picture of a whole tile. The middle of the tile is the origin, a side is 180 long, x points east and y north.
- So that no edge or tower is drawn twice, each is drawn by one tile only. A corner tower is normally drawn by the tile to its north east as its south west corner (`T`), and by the tile to its south west as its north east corner (`U`) when the tile to the north east has a resource or the tile to the south west is lower (flat land, hills, peaks). An edge is also drawn by the tile on the other side when that tile is lower. A model stands at the height of the middle of the tile that draws it, so walls and towers drawn by a higher tile would float. There are also models of towers alone (`T`, `U` and `TU`).
- A tile whose model is not defined shows its edges as orange lines. So does a wall between two tiles with resources (one put there with the WorldBuilder, for example).
