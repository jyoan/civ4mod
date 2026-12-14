Trait Workshop: Civilizations
A mod for Civilization IV: Beyond the Sword 3.19

Version: 2.0
Author: jyoan
Contact: https://forums.civfanatics.com/members/jyoan.292259/ (account on civfanatics)


1. What it is
-------------

Trait Workshop: Civilizations gives every civilization and every leader of
Beyond the Sword a trait of its own:

- Each of the 38 civilizations gets a civilization trait (Bushido for Japan,
  Gift of the Nile for Egypt, Hundred Schools for China...). Four of them are
  new civilizations of this mod: the Vatican, the Huns, Hawaii and the Vandals.
- Each of the 61 leaders has two basic traits of the game and gets a third,
  unique trait (Crossing the Alps for Hannibal, Grande Armee for Napoleon,
  Sakoku for Tokugawa...). Nine of them are new leaders.

The aim is that every civilization plays differently: the effects do not repeat,
and many of them are rules that the game did not have before (Egypt digs rivers,
America starts as a colony of a Mother Country, Holy Rome starts with allied
princes, the Maya get great people from their calendar...).

The mod is built on Trait Workshop, a framework of XML tags and Python hooks for
traits. Everything in it is written in XML and Python, so it is also a large
example for modders. The framework is included: you do not need to install it
separately.

Manual\civilizations.md describes every trait, with what makes it attractive and
different. The other chapters of the folder Manual are the manual of the
framework for modders (start with Manual\README.md).


2. Requirements
---------------

- Civilization IV: Beyond the Sword, version 3.19 (English).
- Nothing else. The mod has its own CvGameCoreDLL.dll and does not change any
  file of the game.


3. Installation
---------------

1. Extract the zip file into the folder Mods of Beyond the Sword, for example:
     Steam:
     C:\Program Files (x86)\Steam\steamapps\common\Sid Meier's Civilization IV Beyond the Sword\Beyond the Sword\Mods\
     Disc:
     C:\Program Files (x86)\2K Games\Firaxis Games\Sid Meier's Civilization 4\Beyond the Sword\Mods\
   You get the folder Mods\<MODNAME>\ with Assets, Manual and <MODNAME>.ini.
2. Start Beyond the Sword and choose Advanced > Load a Mod > <MODNAME>.

To remove the mod, delete its folder.

When you install a new version, delete the old folder first. If the game
behaves strangely after an update, delete the cache of the game: the *.dat
files in "My Games\Beyond the Sword\cache" in your local application data
folder (%LOCALAPPDATA%), while the game is not running.


4. Playing
----------

- Choose a civilization and a leader as usual. The screen shows their traits,
  and the Civilopedia and the text of the flag show the details.
- The basic traits of the game (Aggressive, Creative and so on) keep the effects
  of Beyond the Sword.
- The game options No Civilization Traits and No Leader Traits turn off the new
  civilization traits or the unique traits of the leaders.
- The AI uses the new traits too.
- Everything of the framework is also in the game: the game options Multiple
  Production and AI War, the AI observe mode (Ctrl+Shift+O), the yield
  breakdowns of the city screen, the "Region" layer of the globe view, and the
  Unofficial 3.19 Patch. See Manual\misc.md.


5. Notes
--------

- Saved games of other mods, and of the game without mods, cannot be loaded.
  A new version of this mod may not load saved games of an older version.
- In a multiplayer game, every player must have the same version of the mod.
- The numbers of the traits may change with balance updates.


6. License
----------

You are free to use, change and redistribute the work of this mod (the changes
to the DLL source, the XML, the Python and the manual), also as a part of your
own mods. Please give credit to Trait Workshop: Civilizations.

This does not apply to the parts made by others:

- The source of CvGameCoreDLL is based on the SDK of Civilization IV: Beyond
  the Sword by Firaxis Games, and is subject to the terms of that SDK.
- The Unofficial 3.19 Patch belongs to its authors (jdog5000, denev and the
  other contributors).
- The files of the game that are copied into the mod belong to Firaxis Games
  and 2K Games.
- The 3D models from other mods (the genie from Fall from Heaven 2, and the
  models of CivGoldEmpires that the double canoe and the Vandal fleet are made
  from) belong to their authors.


7. Credits
----------

- Firaxis Games: Civilization IV: Beyond the Sword and its SDK.
- jdog5000, denev and the contributors: the Unofficial 3.19 Patch.
- denev: the rules of Multiple Production come from the Multiple Production
  Mod.
- Kael and the team of Fall from Heaven 2: the spell system, the names of
  several tags (the effects of resources, improvements and promotions), and the
  3D model of the genie (their Djinn).
- ex, the author of CivGoldEmpires, and the authors of the models that mod
  collects: the models that the 3D of the double canoe and of the Vandal fleet
  are made from.
- The team of Caveman2Cosmos: the names of several tags.
- Most of the new buttons and other images were made with OpenAI Codex.
