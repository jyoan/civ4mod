Trait Workshop
A mod for Civilization IV: Beyond the Sword 3.19

Version: 3.0
Author: jyoan
Contact: https://forums.civfanatics.com/members/jyoan.292259/ (account on civfanatics)


1. What it is
-------------

Trait Workshop is a framework for modders. It adds a large number of XML tags,
Python hooks and rules, mostly to traits (TraitInfo), so that you can make new
civilizations, leaders, units, buildings and promotions with new effects by
writing XML, without writing C++.

- More than 900 new XML elements (tags and their nodes) for traits,
  promotions, units, buildings, improvements, civics, resources, religions,
  corporations, espionage missions, leaders and more.
- Actions: effects when something happens (a city is founded, a unit wins a
  combat, a technology is learned...), with conditions, written only in XML.
  For traits, units, promotions, buildings, technologies, civics, religions,
  corporations, projects and improvements.
- Python hooks: when that is not enough, the same ten kinds of Infos can run a
  Python expression. Common functions for these hooks are in CvHookUtils.py.
  A mistake in an expression is shown on the screen, with the name of the tag.
- Spells (unit actions with buttons, a system from Fall from Heaven 2).
- Unique buildings, units, improvements, civics, resources, processes and
  projects for traits, and traits given by civics, buildings and technologies.
- The Unofficial 3.19 Patch 1.6 is included.

This package is the framework itself. It does not add new civilizations.
"Trait Workshop: Civilizations" is a separate mod built on this framework:
it gives the civilizations and leaders of the game new traits, and it is a
large example of how the tags are used.

The manual for modders is in the folder Manual. Start with Manual\README.md.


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


4. What you see in the game
---------------------------

Without new civilizations, the game plays like Beyond the Sword with the
Unofficial Patch, plus:

- New game options:
    Multiple Production    The surplus of production finishes the next items
                           of the queue in the same turn.
    AI War                 The AI civilizations are always at war with each
                           other.
    No Civilization Traits / No Leader Traits
                           Turn off the traits of the civilizations, or the
                           unique traits of the leaders.
- New espionage missions: kill a great person, kidnap a great person, and
  force any civic or any religion (or no state religion) on a city.
- AI observe mode: press Ctrl+Shift+O during a single player game to give up
  your civilization and watch the AI. Enter plays one turn, Space plays
  continuously. This cannot be undone.
- The breakdowns of production, commerce and food on the city screen show where
  the yield comes from.
- The globe view has a "Region" layer (New World, overseas, distant from the
  capital).
- Some bugs of the game are fixed (see Manual\misc.md).


5. Notes
--------

- Saved games of other mods, of the game without mods, and of version 2.0 or
  older of this mod cannot be used. Start a new game.
- In a multiplayer game, every player must have the same version of the mod.
- The AI does not use every new tag well. A mod made with the framework has to
  check this for its own traits.


6. Making your own mod
----------------------

Copy the folder of the mod under a new name (also rename <MODNAME>.ini to the
new name), and add your XML and Python there. A file of the mod replaces the
file of the same name of the game, so copy a file of the game to the same
relative path under Assets before you change it.

If this is your first time, start with Manual\first-trait.md (make your first
trait). You only have to follow the steps to play with a leader who has your own
trait. Manual\samples.md has samples to copy.

Read Manual\README.md for the common rules and the list of the chapters. To put
the C++ of the mod into another DLL mod, see Manual\porting.md.

You may use Trait Workshop in your own mods (see 7).


7. License
----------

You are free to use, change and redistribute the work of this mod (the changes
to the DLL source, the XML, the Python and the manual), also as a part of your
own mods. Please give credit to Trait Workshop.

This does not apply to the parts made by others:

- The source of CvGameCoreDLL is based on the SDK of Civilization IV: Beyond
  the Sword by Firaxis Games, and is subject to the terms of that SDK.
- The Unofficial 3.19 Patch belongs to its authors (jdog5000, denev and the
  other contributors).
- The files of the game that are copied into the mod belong to Firaxis Games
  and 2K Games.


8. Credits
----------

- Firaxis Games: Civilization IV: Beyond the Sword and its SDK.
- jdog5000, denev and the contributors: the Unofficial 3.19 Patch.
- denev: the rules of Multiple Production come from the Multiple Production
  Mod.
- Kael and the team of Fall from Heaven 2: the spell system, and the names of
  several tags (the effects of resources, improvements and promotions).
- The team of Caveman2Cosmos: the names of several tags.
- FastBtS(Mikado_ex): the improvements that make the turns of the AI shorter.
  Many thanks to Mikado_ex for the permission. Some of them were written after
  the description of the Sloptimized SDK.
