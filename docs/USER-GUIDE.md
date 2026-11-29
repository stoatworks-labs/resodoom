# resodoom user guide

resodoom is **Doom as a live Resolume source**. It runs inside Arena or Avenue as an FFGL
generator: point it at a WAD and the game becomes a layer you can composite, key, run through
other effects, and drive by MIDI-mapping the controls onto whatever's already on the desk.

With nothing mapped it plays Doom's own attract demos for ever, which is usually what you want
from a layer nobody is holding a controller for.

> **No game data is included, and none ever will be.** You supply your own WAD, just as you
> would with any other source port. [Freedoom](https://freedoom.github.io/) is free, complete and
> what I developed this against.

> **This plugin is GPL-2.0-only, not MIT like the rest of the Stoatworks plugins.** It ships an engine
> descended from id Software's own release of the Doom source, and anything linked into that
> binary inherits its licence. If you're here to reuse code rather than to use the plugin, the
> parts that aren't about Doom live in [stagehand](https://github.com/stoatworks-labs/stagehand),
> which is MIT.

> **Before you rely on this:** the macOS build is verified end to end **headlessly** (the engine
> against a real WAD with no graphics API, and the real plugin through the real FFGL sequence in a
> headless GL context, at two aspect ratios), and it's been **run in Resolume Arena 7.27.1 on
> macOS**, where the inspector, the controls, Aspect and Auto all behave as this guide describes.
> v0.2.4 was checked in **Arena 7.29 on an Apple M4 Max**, through Arena's REST API on a local
> build, where its presets list and recall exactly.
> What nobody has tried yet is a hardware controller mapped onto the controls. **Windows builds
> ship from v0.2.2.** They pass the same checks and run in Arena, but so far only in a Windows
> virtual machine with software OpenGL and no graphics card; nobody has run one on a Windows PC
> with a proper GPU yet. In Resolume Arena 7.27.1 on software rendering, 0.2.4 passes the fleet's Arena gate: it loads with all 29 controls as they should be, draws the game from a Freedoom WAD loaded into it, stays up, and all 5 presets are listed and recall exactly. The gate's control sweep needs a mod in Mod WAD, so the controls weren't swept there. The **Linux branch has never been built**.
>
> This codebase was created with AI assistance, directed and reviewed by a human author.

---

## Installing

```
macOS    ~/Documents/Resolume Arena/Extra Effects/Resodoom.bundle
Windows  %USERPROFILE%\Documents\Resolume Arena\Extra Effects\
```

Avenue uses the same layout under its own folder name. Restart Resolume afterwards. The macOS
downloads are signed and notarised. The Windows ones are unsigned, so SmartScreen warns once.

**On Windows, keep the five DLLs together.** `Resodoom.dll` is the plugin, and the four
`resodoom_engine*.dll` files are its engines, one per aspect. It loads them from its own folder,
and Resolume's scan skips them without complaint. From the zip, copy all five. The installer puts
all five in Arena's Extra Effects folder, or Avenue's on a machine that only has Avenue; change it
on the folder page if you use the other one. Older installers defaulted to
`C:\Program Files\Resodoom`, which Resolume never reads: choose the Extra Effects folder on their
folder page, or add that folder to Resolume's plugin folders in its preferences.

## Getting a WAD

A WAD is Doom's data file: the levels, the sprites, the sounds, the lot. The plugin has none and
loads whatever you point it at.

- **[Freedoom](https://freedoom.github.io/)** is a complete free replacement, BSD-licensed, and
  the two phases are two full games. Download it, unzip it, and you have `freedoom1.wad` and
  `freedoom2.wad`.
- **The shareware `doom1.wad`** is the original first episode and may be redistributed intact.
- **A commercial IWAD** you own (`doom.wad`, `doom2.wad`, `tnt.wad`, `plutonia.wad`) works, and
  stays yours.

Put it anywhere you like. The plugin gives you a proper file picker.

## Running it

1. Drop **SW Resodoom** on a layer.
2. Set **WAD** to your `.wad` file.

That's the whole setup. The game starts, and with nothing mapped it runs its attract demos.

**Mod WAD** loads a PWAD on top, which is how community levels and total conversions work. Some
need a specific IWAD; the plugin passes it straight through to the engine, so the rules are the
engine's rules.

## Picking a level

**Episode** and **Map** both default to *Title / Demos*, which boots to the title screen and its
attract demos. Set both and the game warps straight into that level instead, which is what you
want when you've found a map that looks good under a key.

That works the same on a Doom II-format WAD (`doom2.wad`, `tnt.wad`, `plutonia.wad`,
`freedoom2.wad`), which has no episodes: Map picks the level whatever Episode says. On a
Doom-format WAD, setting Map on its own starts the first map of the episode named by Map's first
digit (Map 3 gives E3M1, Map 12 gives E1M1), so set both.

**Skill** sets the difficulty of the level Episode and Map pick, so it only matters once something
is actually playing the game: on the title screen and its demos it waits for a level, and changing
it there reloads nothing. On Nightmare the monsters respawn, which on a layer left running is
either a problem or the point. Starting a game from Doom's own menu uses the skill you choose in
that menu instead.

Changing Episode or Map reloads the game from scratch, and so does changing Skill once a level is
picked, because Doom takes them on its command line and there's no way to warp a running engine
without going through its menus. Setting the value a layer already has doesn't, so loading a
composition or an undo leaves a running game alone. **Restart** reloads on purpose.

## Making it look right

**Aspect** decides the shape of the game itself, and on a widescreen composition it's the setting
that matters most.

| | |
| --- | --- |
| **Auto** | Matches the composition. The default. |
| **4:3** | The original 320x200 picture. |
| **16:10** | Wider. |
| **16:9** | Widescreen, for the usual HD and 4K outputs. |
| **21:9** | Ultrawide, for LED strips and wide screens. |

Anything wider than 4:3 is true widescreen: the view keeps its height and shows more of the level to
either side, rather than stretching the 4:3 picture or cropping it. Menus, the title screen and the
intermissions are the original artwork, centred with black either side.

Doom's picture width is fixed when the engine is built, so the plugin carries one engine per aspect,
and **changing Aspect restarts the game**, but only when it needs a different engine. Choosing
the one already running does nothing, and nor does Resolume re-sending the value when a
composition loads.

**Auto matches the composition as it was when you added the clip.** Resolume keeps every clip at
the size it was made at, so changing the composition's size later doesn't reach a clip that's
already there: Resolume fits the old picture into the new frame itself, cropping it by default.
To have Auto choose again, add the clip afresh. A copy of the old one keeps the old size.

**Scaling** decides how the picture then meets your composition.

| | |
| --- | --- |
| **Fit** | The whole picture, letterboxed or pillarboxed if its shape differs. The default. With Aspect on Auto there is usually nothing to box. |
| **Fill** | Covers the frame, cropping the overhang. |
| **Stretch** | Ignores the aspect entirely. |
| **Integer** | Whole-number pixel multiples, so one Doom pixel is an exact square block. Falls back to Fit if the frame is too small. |

**Pixel Aspect** is on by default and should usually stay on. Doom's 320x200 was always displayed
at 4:3, so its pixels are 1.2 times taller than they are wide. Turn it off and you get the raw
buffer, with every face in the game noticeably squashed.

**Smoothing** is off by default and should usually stay off. Linear filtering on a 320-pixel-wide
picture blown up to a 4K output is a blurred mess, and big hard-edged pixels are the whole reason
this looks like Doom.

## Speed, pause and the clock

**Speed** is exponential and centred: mid-travel is exactly 1.0x, and the bottom of the fader is a
hard stop rather than a very slow game.

**Run** off parks the game exactly where it stands, and costs nothing while it's off, because the
engine blocks rather than spinning.

Both work because the plugin hands Doom its clock rather than letting it read a real one. A
practical consequence: if the composition stalls or the layer isn't drawn for a while, the game
doesn't bank that time and then fast-forward through it. It just missed it, which is what you
want in a show.

## Presets

Resodoom puts five presets in Resolume's own preset menu, the dropdown at the top of the source's
panel:

| Preset | What it does |
| --- | --- |
| **Chunky Pixels** | Whole-pixel scaling, unsmoothed, with Doom's tall pixels. |
| **Fill Frame** | Fills the layer, cropping rather than letterboxing, unsmoothed. |
| **Soft Background** | Fills the layer, smoothed, at half speed, for something that sits behind everything else. |
| **Classic 4-3** | The original 4:3 picture, letterboxed. Changing Aspect restarts the game. |
| **Attract Loop** | Back to the title screen and the demos at normal speed. If a level was playing, this restarts the game. |

The look presets leave the game alone: **Speed**, **Skill**, **Episode**, **Map** and **Aspect**
stay where they are unless a preset says otherwise. No preset touches the **WAD**, the **Mod WAD**,
**Run** or the twelve controls.

There's nothing to install. The first time Arena or Avenue loads Resodoom, it writes them into
`Documents/Resolume Arena/Presets/Sources/SW Resodoom/` (Avenue's has its own folder name) before
Resolume reads that folder, so they're there on the first launch. Resodoom only replaces a preset
it wrote and you haven't changed: edit one and yours stays, delete one and it stays gone. Delete
the whole `SW Resodoom` folder to get them all back. Set the environment variable
`STOATWORKS_ARENA_PRESETS=off` to stop it writing anything. What it did is in the log, on a line
starting `arena presets:`.

## The controls

FFGL gives a plugin **no keyboard access at all**. There's no key path in the API, so the twelve
controls are plain boolean parameters, which turns out to be the more useful shape anyway:
Resolume MIDI-maps them, keyboard-maps them and automates them off the timeline like any
other parameter.

So a controller becomes a Doom pad with no special support, and a playthrough can be keyframed as
a visual.

| Control | What it does |
| --- | --- |
| **Forward**, **Back** | Walk |
| **Turn Left**, **Turn Right** | Turn |
| **Strafe Left**, **Strafe Right** | Sidestep |
| **Fire** | Fire |
| **Use** | Open doors, press switches |
| **Sprint** | Hold to move faster |
| **Menu** | Escape — opens Doom's own menu |
| **Confirm** | Enter — chooses in that menu |
| **Automap** | Tab |

**Sprint** was called **Run** in 0.2.0, the same as the switch at the top that pauses the game.
Resolume tells parameters apart by name, so to Resolume the two were one: a mapping couldn't reach
Sprint on its own, and a reopened composition put both saved values on the pause switch. A 0.2.0
mapping or composition that meant Sprint needs setting again.

**Menu** and **Confirm** are how you reach everything this plugin doesn't expose: saving,
loading, changing a weapon binding, and so on. Doom's own menus are still in there.

## Two layers, two games

Each instance loads its own private copy of the engine, so two layers are two independent games
rather than two views of one. Different WADs, different levels, different players.

## What it deliberately does not do

- **No sound.** FFGL has no audio path: a Resolume plugin returns a texture and nothing else. The
  game is launched with sound and music off rather than rendering samples nobody can hear.
- **No mouse look**, and no save-state buttons. Doom's own menus handle saving.
- **No bundled WAD**, including Freedoom, which legally could be bundled. A link to the project
  beats a stale copy of it, and 27 MB per IWAD inside a plugin bundle isn't doing anyone a favour.

## If the layer stays black

Every interesting failure here looks the same from outside, so there's a log:

    macOS    ~/Library/Logs/Resodoom/resodoom.YYYY-MM-DD.log
    Windows  %LOCALAPPDATA%\Resodoom\Logs\resodoom.YYYY-MM-DD.log

It carries the plugin's own account **and the engine's**, which is usually the one that names the
actual problem: a line like `IWAD file '...' not found!` comes straight from Doom.

The common causes, in order:

1. **No WAD selected**, or the file has moved since the composition was saved.
2. **The WAD isn't one Doom accepts.** A PWAD selected as the main **WAD** won't work; it goes
   in **Mod WAD** with a real IWAD above it.
3. **A Mod WAD that needs a different IWAD.** The log carries the engine's complaint.
4. **The game is paused.** Check **Run**, and check **Speed** isn't at the bottom of its travel.

## Licensing

This plugin is **GPL-2.0-only**: version 2 of the GPL, without the "or any later version"
option. The source is at
[github.com/stoatworks-labs/resodoom](https://github.com/stoatworks-labs/resodoom), and the
licence obliges me to keep it that way.

DOOM is a trademark of id Software LLC. This is an unaffiliated front end for a free source port
and ships no id Software content. What you play, you supply.
