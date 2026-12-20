# Make your first trait

This chapter takes you step by step from an empty idea to a game in which a leader has your own trait. There is no C++ and no Python. If you have never written XML, just do each step as it is written, and it will work.

## What you will make

**Pioneer**: when you found a city, a Worker appears in it. Tokugawa gets the trait.

You need only this mod and a text editor. Notepad is enough, but an editor that shows line numbers makes it easier to find mistakes.

## 1. Copy the mod

1. Quit the game.
2. Copy the folder `Trait_Workshop` to `Documents\My Games\Beyond the Sword\MODS`, and change its name to `MyMod`.
3. In the copy, change the name of `Trait_Workshop.ini` to `MyMod.ini`. **The folder and the `.ini` must have the same name.**

From now on you edit only the files in `MyMod`. If something goes wrong, copy `Trait_Workshop` again and start over.

- The game reads mods from `MODS` in `Documents` and from `Mods` in the folder of the game. The folder of the game is in `Program Files (x86)`, where Windows may not let you save files, so `Documents` is easier while you work.
- If you do not see `.ini` and `.xml`, turn on "File name extensions" in the View menu of the Explorer.

## 2. Add the trait

Open `MyMod\Assets\XML\Civilizations\CIV4TraitInfos.xml` in your editor and go to the end. There is a line `</TraitInfos>`. Paste this **right above** it:

```xml
<TraitInfo>
	<Type>TRAIT_PIONEER</Type>
	<Description>TXT_KEY_TRAIT_PIONEER</Description>
	<ShortDescription>TXT_KEY_TRAIT_PIONEER_SHORT</ShortDescription>
	<Actions>
		<Action>
			<When>OnCityFounded</When>
			<Do>
				<UnitClasses>
					<UnitClassType>UNITCLASS_WORKER</UnitClassType>
				</UnitClasses>
			</Do>
		</Action>
	</Actions>
</TraitInfo>
```

What the lines mean:

| Line | Meaning |
|---|---|
| `Type` | The name tag of the trait, in plain letters. No other trait may have the same one. |
| `Description`, `ShortDescription` | The "keys" of the name and the short name. You write the real names in the next step. |
| `When` | **When it happens.** `OnCityFounded` is "when you found a city". |
| `Do` | **What happens.** You get one Worker. |

In XML, what starts with `<When>` ends with `</When>`. Every start needs its end: this is the most important rule. The indents are only there to make it easy to read. It works without them.

## 3. Give it a name

Make a new file `CIV4GameText_MyMod.xml` in `MyMod\Assets\XML\Text\` and paste this. The game reads every XML file in that folder, so you do not have to touch another file.

```xml
<?xml version="1.0" encoding="ISO-8859-1"?>
<Civ4GameText xmlns="http://www.firaxis.com">
	<TEXT>
		<Tag>TXT_KEY_TRAIT_PIONEER</Tag>
		<English>Pioneer</English>
		<French>Pioneer</French>
		<German>Pioneer</German>
		<Italian>Pioneer</Italian>
		<Spanish>Pioneer</Spanish>
		<Japanese>Pioneer</Japanese>
	</TEXT>
	<TEXT>
		<Tag>TXT_KEY_TRAIT_PIONEER_SHORT</Tag>
		<English>Pio</English>
		<French>Pio</French>
		<German>Pio</German>
		<Italian>Pio</Italian>
		<Spanish>Pio</Spanish>
		<Japanese>Pio</Japanese>
	</TEXT>
</Civ4GameText>
```

- `<Tag>` is the key from step 2, spelled the same.
- Keep all six languages, in this order. The game counts them by their position, so if one is missing, players of another language see the wrong text. The last one is for the Japanese edition; the other editions ignore it.
- With plain English letters, just save the file. For letters such as é or ü, choose "ANSI" for "Encoding" when you save the file in Notepad, or write them as numbers (`&#233;` is é). **The game cannot read such letters in a file saved as UTF-8**, even if the first line says `UTF-8`.

You do not have to write a help text. The game makes the line "When you found a city: 1 Worker" from the `Actions`.

## 4. Give it to a leader

Open `MyMod\Assets\XML\Civilizations\CIV4LeaderHeadInfos.xml`. This is a big file of about 30,000 lines, so search for `LEADER_TOKUGAWA`. About 80 lines below it you find the `<Traits>` of Tokugawa. Paste this **right above** the `</Traits>` at their end:

```xml
<Trait>
	<TraitType>TRAIT_PIONEER</TraitType>
	<bTrait>1</bTrait>
</Trait>
```

Now Tokugawa has three traits. To replace one of the old traits instead, change `TRAIT_PROTECTIVE` (for example) to `TRAIT_PIONEER`. You can also give the trait to a civilization (the `<Traits>` in `CIV4CivilizationInfos.xml`, written in the same way).

## 5. Run it

1. Delete the cache of the game. Paste `%LOCALAPPDATA%\My Games\Beyond the Sword\cache` into the address bar of the Explorer, and delete all the `.dat` files there (keep the folder). **Do this every time the number of traits, units and so on has changed.** If you do not, the game may crash.
2. Start the game and choose Advanced > Load a Mod > MyMod.
3. Start a new game with Japan. If the traits of Tokugawa show "Pioneer" and its help text, the mod is loaded.
4. Begin the game and found a city. A Worker appears, and you see the message "Pioneer: 1 Worker" with the name of the city.

If you do not want to choose the mod every time, add a space and `"mod= mods\MyMod"` at the end of "Target" in the properties of the shortcut of the game. The shortcut then starts the game with `MyMod`.

## 6. Make it grow

When it works, change it little by little. After each change, start the game again and test it in a new game.

### Add a condition

We add: "when you found **your capital**, two Scouts". Conditions go into `If`.

### Add an effect that always works

`Actions` are effects that happen once, when something happens. An effect that works **all the time**, like "+1 health", is not an Action. It has its own tag. The traits that are already in `CIV4TraitInfos.xml` use such tags, and this mod adds several hundred more (the list of the chapters in [README.md](README.md) helps you find them).

This is the trait with both. Replace everything from `<TraitInfo>` to `</TraitInfo>` that you pasted in step 2 with it:

```xml
<TraitInfo>
	<Type>TRAIT_PIONEER</Type>
	<Description>TXT_KEY_TRAIT_PIONEER</Description>
	<ShortDescription>TXT_KEY_TRAIT_PIONEER_SHORT</ShortDescription>
	<iHealth>1</iHealth>
	<Actions>
		<Action>
			<When>OnCityFounded</When>
			<Do>
				<UnitClasses>
					<UnitClassType>UNITCLASS_WORKER</UnitClassType>
				</UnitClasses>
			</Do>
		</Action>
		<Action>
			<When>OnCityFounded</When>
			<If>
				<CityCondition>
					<bCapital>1</bCapital>
				</CityCondition>
			</If>
			<Do>
				<UnitClasses>
					<UnitClassType>UNITCLASS_SCOUT</UnitClassType>
				</UnitClasses>
				<iNumUnits>2</iNumUnits>
			</Do>
		</Action>
	</Actions>
</TraitInfo>
```

- You can write as many `<Action>` as you like. Both of them run for your first city: you get one Worker and two Scouts.
- The tags in a `TraitInfo` have an **order**. Tags of their own, such as `iHealth`, go above `Actions`. If the order is wrong, you see an error when the game starts. The order is the one in the schema (`TraitInfo` in `CIV4CivilizationsSchema.xml`). Only inside `If` and `Do` the order is free.

### Where to find the names

Names such as `UNITCLASS_WORKER` are in the XML files of the mod. A file that is not in `MyMod\Assets\XML\` is in the game: look in `Beyond the Sword\Assets\XML\`, then in `Warlords\Assets\XML\`, then in the outermost `Assets\XML\`.

| You need | File |
|---|---|
| A kind of unit (`UNITCLASS_...`) | `Units\CIV4UnitClassInfos.xml` |
| A kind of building (`BUILDINGCLASS_...`) | `Buildings\CIV4BuildingClassInfos.xml` |
| A technology (`TECH_...`) | `Technologies\CIV4TechInfos.xml` |
| A promotion (`PROMOTION_...`) | `Units\CIV4PromotionInfos.xml` |
| A religion (`RELIGION_...`) | `GameInfo\CIV4ReligionInfo.xml` |
| A civic (`CIVIC_...`) | `GameInfo\CIV4CivicInfos.xml` |
| A terrain (`TERRAIN_...`), forests and so on (`FEATURE_...`) | `Terrain\CIV4TerrainInfos.xml`, `Terrain\CIV4FeatureInfos.xml` |

## When it does not work

| What you see | Why, and what to do |
|---|---|
| While the game starts, a window says that an XML file could not be loaded | The window shows the name of the file and a line number. Look near that line for a missing end tag, a spelling mistake or a tag in the wrong place. The real mistake can be a little above that line. |
| A window says `Actions of TRAIT_PIONEER, ...` | The form of the XML is right, but something in the `Actions` is wrong: an unknown name (`UNITCLASS_WORKR`), or a condition that this event does not have. The window says which tag. Only that Action does not work; the others do. |
| The name stays `TXT_KEY_TRAIT_PIONEER` | The `<Tag>` in your text file and the `Description` of the trait are not spelled the same, or the file is not in `Assets\XML\Text\`. |
| `CIV4GameText_MyMod.xml` could not be loaded though its tags are right, or the names have strange letters | The file has letters such as é and was saved as UTF-8. Save it as ANSI (step 3). |
| You changed something, and nothing is different | You edited another folder, or you chose another mod in the game. Make sure that `MyMod` is not both in `MODS` in `Documents` and in `Mods` of the game. |
| The trait is there, but the effect does not happen | Are you playing an old save? Some effects of traits are set when a game starts, so test in a new game. A city that you place in the World Builder causes no event. |
| The game crashes while it loads or when a game starts | Delete the cache (step 5). |

If nothing helps, go back to the last version that worked and add one thing at a time. **Changing only one place at a time** is the fastest way.

## What to read next

1. [samples.md](samples.md): ten samples to copy. There are also units, promotions, buildings, civics and religions.
2. [actions.md](actions.md): everything you can write in `When`, `If` and `Do`.
3. "Where to find a topic" in [README.md](README.md): the tags for effects that work all the time, in combat, in cities, in diplomacy and so on.
4. [trait-hooks.md](trait-hooks.md): when XML is not enough, one line of Python.

To give your mod to others, zip the folder `MyMod`. The rules (credits and so on) are in the `README.txt` of this mod.
