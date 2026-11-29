# resodoom

> **AI-assisted project.** This codebase was created with [Claude](https://claude.com/claude-code)
> (Anthropic), directed and reviewed by a human author. The macOS build is
> verified end to end **headlessly**: the engine against a real WAD with no
> graphics API, and the real plugin class through the real FFGL sequence in a
> headless GL context, at two aspect ratios. It's also been **run in
> Resolume Arena 7.27.1 on macOS**, where the inspector, the controls and
> Aspect behave as documented. v0.2.4 was checked in **Arena 7.29 on an Apple
> M4 Max**, through Arena's REST API on a local build: its presets list and
> recall exactly. A hardware controller mapped onto the controls
> is still untried. **Windows builds ship from v0.2.2.** The Windows build
> passes the same headless checks and the fleet's Arena check, but only in a
> Windows VM with software OpenGL (Mesa llvmpipe) and no GPU; nobody has run it
> on a Windows PC with a proper graphics card yet. In Resolume Arena 7.27.1 on software rendering, 0.2.4 passes the fleet's Arena gate: it loads with all 29 controls as they should be, draws the game from a Freedoom WAD loaded into it, stays up, and all 5 presets are listed and recall exactly. The gate's control sweep needs a mod in Mod WAD, so the controls weren't swept there. The Linux
> branch has never been built.

**Doom as a live Resolume source.**

Point it at a WAD and the game becomes a layer: composite it, key it, run it
through other effects, and MIDI-map the controls onto whatever's already on
the desk.

With nothing mapped it plays Doom's own attract demos forever, which is usually
what you want from a layer nobody is holding a controller for.

The [project page](https://stoatworks-labs.com/software/resodoom/) has the downloads, the [user guide](https://stoatworks-labs.com/software/resodoom/guide/) and the video.

> **No game data is shipped with this plugin, and none ever will be.** You
> supply your own WAD, just as you would with any other source port.
> [Freedoom](https://freedoom.github.io/) is free, complete, BSD-licensed and
> what I developed this against.

[![Resodoom — Doom as a live Resolume source, in true widescreen](docs/video-thumb.png)](https://www.youtube.com/watch?v=IJuWxED2su8)

*[Watch it](https://www.youtube.com/watch?v=IJuWxED2su8) (65 seconds):
the title page and an attract demo, a warp into the first level with the
controls keyframed, Aspect stepping through 4:3, 21:9 and 16:9, Scaling
Integer, Pixel Aspect off and Smoothing on, Speed and Run, two layers as two
games, and Doom's own menu and automap. It's all the plugin's own output. An
FFGL source doesn't have a window to film, so the footage comes from this
repo's own harness (`resogl --pipe`, driven by a cue sheet), and the game data
is Freedoom, so nothing of id Software's appears.*

---

<!-- downloads:start -->

## Download

**[v0.2.4](https://github.com/stoatworks-labs/resodoom/releases/tag/v0.2.4)** — prebuilt for macOS and Windows. Pick your platform:

<details>
<summary><b>macOS</b> — Universal (Apple Silicon + Intel)</summary>

| Build | Download | Size |
| --- | --- | --- |
| Universal (Apple Silicon + Intel) · .dmg disk image | [`resodoom-0.2.4-macos-universal.dmg`](https://github.com/stoatworks-labs/resodoom/releases/download/v0.2.4/resodoom-0.2.4-macos-universal.dmg) | 2.4 MB |
| Universal (Apple Silicon + Intel) · .zip archive | [`resodoom-macos-universal.zip`](https://github.com/stoatworks-labs/resodoom/releases/latest/download/resodoom-macos-universal.zip) | 2.2 MB |

</details>

<details>
<summary><b>Windows</b> — x64</summary>

| Build | Download | Size |
| --- | --- | --- |
| x64 · .exe installer | [`resodoom-0.2.4-windows-x86_64-setup.exe`](https://github.com/stoatworks-labs/resodoom/releases/download/v0.2.4/resodoom-0.2.4-windows-x86_64-setup.exe) | 543 KB |
| x64 · .zip archive | [`resodoom-windows-x86_64.zip`](https://github.com/stoatworks-labs/resodoom/releases/latest/download/resodoom-windows-x86_64.zip) | 964 KB |

</details>

All builds, checksums and release notes: [github.com/stoatworks-labs/resodoom/releases](https://github.com/stoatworks-labs/resodoom/releases).

macOS builds are signed and notarised and open normally. The Windows builds are unsigned, so SmartScreen warns once.

<!-- downloads:end -->

## Installing

```
macOS    ~/Documents/Resolume Arena/Extra Effects/Resodoom.bundle
Windows  %USERPROFILE%\Documents\Resolume Arena\Extra Effects\
```

Avenue uses the same layout under its own folder name. Restart Resolume
afterwards.

**On Windows, keep the five DLLs together.** `Resodoom.dll` is the plugin; the
four `resodoom_engine*.dll` files beside it are the engines, one per aspect,
and it loads them from its own folder. Resolume's scan skips them without
complaint. From the zip, copy all five. The installer puts all five in Arena's
Extra Effects folder, or Avenue's on a machine that only has Avenue; change it
on the folder page if you use the other one. Older installers defaulted to
`C:\Program Files\Resodoom`, which Resolume never reads: pick the Extra Effects
folder on their folder page, or add that folder to Resolume's plugin folders in
its preferences.

## Building

```bash
git clone --recursive https://github.com/stoatworks-labs/resodoom
cd resodoom
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
cmake --install build      # drops the bundle into Resolume's plugin folder
```

`--recursive` matters: the FFGL SDK, doomgeneric and stagehand are all
submodules, and the build stops with instructions if any of them is missing.

On Windows it builds with MSVC and takes GLEW from vcpkg (`vcpkg.json`):

```
cmake -B build -A x64 -DVCPKG_TARGET_TRIPLET=x64-windows-static-md ^
      -DCMAKE_TOOLCHAIN_FILE=%VCPKG_ROOT%/scripts/buildsystems/vcpkg.cmake
cmake --build build --config Release
```

`build\Release` then holds `Resodoom.dll` with its four engines beside it.

## Using it

Drop `SW Resodoom` on a layer and set **WAD** to a `.wad` file. That's the
whole setup.

| Parameter | What it does |
| --- | --- |
| **WAD** | The game data. Required. |
| **Mod WAD** | An optional PWAD loaded on top. |
| **Run** | Off parks the game exactly where it stands, at no CPU cost. |
| **Restart** | Reloads from scratch. |
| **Speed** | Exponential, centred: mid-travel is 1.0x, the bottom is a stop. |
| **Skill** | Doom's five difficulties, or leave its own default. It waits until a level is picked. |
| **Episode** / **Map** | Warp straight into a level. Both at *Title / Demos* boots to the title screen and its attract demos. |
| **Scaling** | Fit, Fill, Stretch, or Integer (whole-number pixel multiples). |
| **Pixel Aspect** | On by default. Doom's 320x200 was always shown at 4:3. |
| **Smoothing** | Off by default, and it should stay off. |
| **Aspect** | *Auto* matches the composition; or pick 4:3, 16:10, 16:9 or 21:9. |

The twelve **Controls** are plain boolean parameters, so Resolume MIDI-maps
them, keyboard-maps them and automates them off the timeline like anything
else. FFGL gives a plugin no keyboard access at all, so these parameters are
the only way in.

Changing Skill (once a level is picked), Episode or Map restarts the game,
because Doom takes them on its command line. Re-sending the value a layer
already runs doesn't, so loading a composition or an undo leaves the game
alone.

## Presets

Five presets in Resolume's own preset menu, the dropdown at the top of the
source's panel:

| Preset | What it does |
| --- | --- |
| **Chunky Pixels** | Whole-pixel scaling, unsmoothed, with Doom's tall pixels. |
| **Fill Frame** | Fills the layer, cropping rather than letterboxing, unsmoothed. |
| **Soft Background** | Fills the layer, smoothed, at half speed, for something that sits behind everything else. |
| **Classic 4-3** | The original 4:3 picture, letterboxed. Changing Aspect restarts the game. |
| **Attract Loop** | Back to the title screen and the demos at normal speed. If a level was playing, this restarts the game. |

The look presets leave the game alone: Speed, Skill, Episode, Map and Aspect
stay where they are unless a preset says otherwise. No preset touches the WAD,
the Mod WAD, Run or the twelve controls.

There's nothing to install. The first time Arena or Avenue loads Resodoom, it
writes them into `Documents/Resolume Arena/Presets/Sources/SW Resodoom/` (or
Avenue's) before Resolume reads that folder, so they're there on the first
launch. Resodoom only replaces a preset it wrote and you haven't changed: edit
one and yours stays, delete one and it stays gone. Delete the whole folder to
get them all back. Set `STOATWORKS_ARENA_PRESETS=off` to stop it writing
anything.

## True widescreen

On a 16:9 composition the game is properly widescreen: the view is the same height
and you see more to either side, rather than the 4:3 picture stretched or
pillarboxed. **Aspect** chooses how wide. *Auto* (the default) picks whichever
matches the composition, and 4:3 gives you the original back.

Doom's picture width is fixed when the engine is compiled, so the plugin
carries four engines, one per aspect, and changing Aspect restarts the game.
Only a change that needs a different engine does that; choosing the one already
running does nothing. The menus, title screens and intermissions are the
original 320-wide artwork, centred with black either side.

## Two layers, two games

Each instance loads its own private copy of the engine, so two layers are two
independent games rather than two views of one. `resogl` proves it by warping
two instances to different levels and comparing the pixels.

## Verifying

```bash
RESODOOM_TEST_IWAD=~/wads/freedoom1.wad RESODOOM_TEST_IWAD2=~/wads/freedoom2.wad tools/verify.sh
```

Three layers that fail for different reasons: the engine on the CPU
(`resotest`), the real plugin class in a headless GL context (`resogl`), and
the same again at a square aspect, because a sign error in the letterbox
branch is invisible whenever the picture happens to be the wider one. The
second WAD is optional and Doom II-format, which reads a level warp
differently. Without any WAD it still checks the frame handoff between the
game and the picture, which a running game almost never shows going wrong.

<!-- attributions:start -->
This project is built on other people's work — see [ATTRIBUTIONS.md](ATTRIBUTIONS.md).
<!-- attributions:end -->

## Licence

> ### This repo is GPL-2.0-only, not MIT.
>
> Every other Stoatworks plugin is MIT. This one isn't, and it can't be: it
> ships [doomgeneric](https://github.com/ozkl/doomgeneric), which descends from
> id Software's own release of the Doom source, and that's GPL. Anything
> linked into this binary inherits it.
>
> **If you're here to reuse code, you probably want
> [stagehand](https://github.com/stoatworks-labs/stagehand) instead**: it's the MIT
> half, split out for that reason.

See [LICENSE](LICENSE) for the full text. **Version 2 only:** nothing in this
repo grants "or any later version". Most of the doomgeneric engine code is itself
offered under GPL-2.0-or-later, and those files keep that grant. The code
written for resodoom, and the binaries it releases, are offered under version 2.

doomgeneric is a pristine submodule: everything this project changes about it
is done by force-including one header, so the submodule's `git diff` stays
empty and updating upstream is a version bump rather than a merge.

DOOM is a trademark of id Software LLC. This project is an unaffiliated FFGL
front end for a free source port, and ships no id Software content.

## The MIT half

The parts of this that aren't about Doom live in a separate repo,
[stagehand](https://github.com/stoatworks-labs/stagehand), under **MIT**:
loading a private copy of a source library, paying out its clock against
elapsed real time, and presenting its frames as a letterboxed quad. It depends
on OpenGL and `libdl` and nothing else (not even FFGL), and it's useful
without Doom anywhere near it.

The split is enforced by the build: this repo consumes stagehand as a
submodule and the engine here implements stagehand's generic source ABI, so
the boundary is compiled and tested rather than asserted. MIT code may be
linked into a GPL work, which is this direction; the combined binary released
here is GPL-2.0-only, and stagehand's files stay MIT and reusable anywhere.

What's **not** in stagehand, on purpose: `source/engine/EngineImpl.c`, the
platform layer that implements doomgeneric's callbacks. I wrote it, but it's
compiled into the GPL engine and is meaningless outside it, so calling it MIT
would be a technicality rather than an honest offer.
