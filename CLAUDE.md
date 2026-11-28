# resodoom

**Doom as a live Resolume source.** Point it at a WAD and the game becomes an
FFGL layer: composite it, key it, run it through other effects, MIDI-map the
controls. With nothing mapped it plays Doom's attract demos forever.

C++17 + C11, CMake → universal `.bundle` (macOS), or `Resodoom.dll` with its
four engine DLLs beside it (Windows, MSVC + GLEW from vcpkg). **GPL-2.0-only — NOT the fleet's
usual MIT**, because doomgeneric descends from id's Doom source and anything
linked into this binary inherits it. Public.

The non-Doom half is a separate MIT repo, `stagehand`, consumed here as a
submodule: it owns the private-copy loading, the clock pacing, the letterbox
maths, the texture presentation and the diagnostics log. Before adding
anything to `source/`, ask whether it belongs there instead — and never move
GPL code in that direction.

Read `AGENTS.md` before changing the clock, the loading arrangement, or
anything about what may be shipped. **No WAD is ever committed here.**

## Commands (CMake)
- Configure: `cmake -B build -DCMAKE_BUILD_TYPE=Release`
- Fast dev build: add `-DCMAKE_OSX_ARCHITECTURES=arm64`
- Build: `cmake --build build`
- Install into Resolume: `cmake --install build`
- Submodules: `git submodule update --init --recursive` (ffgl, doomgeneric,
  stagehand — the build stops with instructions if any is missing)
- Skip pieces: `-DRESODOOM_BUILD_PLUGIN=OFF`, `-DRESODOOM_BUILD_TOOLS=OFF`
  (these are cached — re-running `cmake -B build` without them keeps the old
  value, so pass `=ON` explicitly to turn one back on)
- **Four engines are built, one per aspect**: `libresodoom_engine` (320,
  4:3) and `_384` (16:10), `_426` (16:9), `_568` (21:9). Doom's width is
  compile-time, so each is a separate library; all are staged into the bundle
  and the **Aspect** parameter picks one. The list is `RESODOOM_ENGINE_WIDTHS`
  in CMakeLists.txt and `kEngineAspects` in Controls.h — keep them the same.
  Wider engines are true Hor+ with the 2D screens centred. Height stays 200.

## Verify
- Everything: `RESODOOM_TEST_IWAD=/path/to/freedoom1.wad tools/verify.sh`
  (without the variable it builds, checks symbols, runs `--check-slots`, and
  **skips** the rest). Add `RESODOOM_TEST_IWAD2=/path/to/freedoom2.wad` for a
  Doom II-format WAD as well, which is the only kind that can show the
  `-warp E M` bug patch 0005 fixes; without it that step is skipped
- The engine, no GL: `./build/resotest --iwad W.wad --check` (the 320 one);
  another: `--engine build/libresodoom_engine_426.dylib --expect-width 426`
- The frame handoff alone, no WAD: `./build/resotest --check-slots`
- The real plugin in a real GL context: `./build/resogl --iwad W.wad --check`
- The other letterbox branch: `./build/resogl --iwad W.wad --check --size 720x720`
- Filming (the fleet's `--pipe` contract, raw RGBA on stdout from a cue sheet by
  parameter name, paced on the wall clock because the game is):
  `./build/resogl --iwad W.wad --pipe --size 1920x1080 --fps 30 --frames 900 --script cues.txt`
- A frame as a PPM: `./build/resotest --iwad W.wad --tics 500 --out /tmp/f.ppm`
- A PPM per frame: `./build/resotest --iwad W.wad --tics 400 --seq /tmp/f_`
- Straight into a level: `./build/resotest --iwad W.wad --warp 1 3 --skill 4`
- The menu, or anything reached through it: `--menu`, or `--keys 27,175,13`
  (doomkeys codes, pressed in order). Read This! over a level is
  `--warp 1 1 --keys 27,175,175,175,175,13`.

`sips -s format png /tmp/f.ppm --out /tmp/f.png` to look at one.

## Parameters
`WAD`, `Mod WAD`, `Run`, `Restart`, `Speed`, `Skill`, `Episode`, `Map`,
`Scaling` (Fit / Fill / Stretch / Integer), `Pixel Aspect`, `Smoothing`, then
twelve controls in a **Controls** group — plain booleans, so Resolume
MIDI-maps, keyboard-maps and automates them like anything else — then
`Aspect` (Auto / 4:3 / 16:10 / 16:9 / 21:9), which picks the engine.

**Resolume addresses parameters by NAME** — in saved compositions and in MIDI,
keyboard and OSC mappings (`…/video/source/swresodoom/<name>`, lower case, no
spaces). So **every name must be unique and must never change**: 0.2.0 called
the Sprint control "Run", like the pause switch, and Arena merged the two.
`resogl` checks the names. A new parameter still goes at the end (before the
About block), because FFGL's ABI is by index and not every host is Resolume.

**Skill, Episode and Map reload only on a change** (`mPendingLevelLoad`,
against `mLoadedLevel`), like Aspect: Resolume re-sends every value on
composition load and on undo. Skill is not part of the level until a Map is
picked, because the engine passes `-skill` only with a `-warp`: Doom reads
`-skill` alone as "start a game now".

## Presets
Five **Arena-native presets** (Chunky Pixels, Fill Frame, Soft Background,
Classic 4-3, Attract Loop) in Resolume's own preset menu, written on first load
into `Documents/Resolume <Edition>/Presets/Sources/SW Resodoom/`.
- Edit `presets/arena.json`, then build the XML with the kit in
  stoatworks-backend: `python3 <backend>/resolume-presets/arena_presets.py build .`
  from the worktree, and re-run the CMake configure (the XML is read at
  configure time). `presets/arena/**.xml` is generated and committed.
- `source/ArenaPresets.{h,cpp}` and `cmake/ArenaPresets.cmake` are **vendored**
  from `resolume-presets`: fix the master and re-run its `sync.sh`, never the
  copy here.
- `verify.sh`'s **Arena presets** step fails if the XML is stale. It looks for
  the kit at `~/Projects/infrastructure/stoatworks-backend/resolume-presets/`
  (or `ARENA_PRESETS_KIT`) and says the XML is UNCHECKED if it isn't there.
- `keep` lists WAD, Mod WAD, Run and the twelve controls: no preset may touch
  them. The look presets `leave` Speed, Skill, Episode, Map and Aspect unless
  they set one. Classic 4-3 (Aspect) and Attract Loop (Episode and Map) can
  restart the game.
- At runtime: it replaces only a preset it wrote and nobody edited, a deleted
  one stays deleted, deleting the folder brings them all back, and
  `STOATWORKS_ARENA_PRESETS=off` stops it writing anything. Ledger under
  `~/Library/Application Support/Stoatworks/arena-presets/` (`%APPDATA%` on
  Windows), keyed `RD01`.

## Notes
- **`doomgeneric_Create` does not loop.** It runs D_DoomMain plus one tick and
  returns; the host owns the loop.
- **The clock is virtual and is spent in `I_Sleep`.** Gating on the draw
  deadlocks; so does advancing on Grant. See AGENTS.md — both cost an hour.
- **A loaded engine copy runs Doom once.** A second `Start` is refused. Each
  plugin instance stages its own uniquely-named copy and dlopens that, which is
  also what makes two layers two games.
- **The engine thread needs an 8 MiB stack.** A pthread's 512 KiB default gives
  a SIGBUS in an innocent-looking leaf.
- Upstream is a **pristine submodule**. Changes are made by force-including
  `source/engine/ResodoomHooks.h`, which intercepts `exit`, the allocator and
  `SCREENWIDTH`. `EngineImpl.c` must `#undef` those macros — `-include` runs
  before line 1. An edit *inside* an upstream function cannot be intercepted;
  those live in `patches/`, applied to a copy in the build tree and never to
  the submodule. Five: 0001 to 0004 are the widescreen ones, and each must be
  an **identity at 320x200**; 0005 makes `-warp E M` pick the Map on a Doom
  II-format IWAD. See AGENTS.md.
- The engine implements **stagehand's generic source ABI**, not a bespoke one.
  Options arrive as a key/value list, so adding a setting needs no ABI change.
- **`pixelAspect` is pixel WIDTH over HEIGHT**, so Doom's is 5/6 and not 1.2.
  The reciprocal gives a 1.92 display aspect and stretches every face.
- **No FBO anywhere**, and no `ffglex::Scoped*` bindings — both are SDK traps.
- **`ScopedHostGLState` (`source/GLState.h`) wraps InitGL and ProcessOpenGL.**
  stagehand's Presenter does not restore the host's state, whatever its
  comments say: it leaves blending on, unit 0's texture and the program at 0,
  and the unpack alignment at 4. The guard puts them back; the real fix
  belongs upstream in stagehand. Don't edit `external/`.
- **The frame handoff is `source/engine/FrameSlots.h`**, three slots with one
  owner each. A running engine almost never shows a torn frame in a test; only
  `resotest --check-slots` drives the bad orders.
- **There is no audio.** FFGL has no audio path; Doom runs `-nosound -nomusic`.
- macOS build must be universal. Verify with `lipo`, never the build log.
- `flat`, `active`, `filter`, `input`, `output`, `sample`, `common`, `patch`
  are GLSL reserved words. Shader errors surface only at runtime.
- Public repo. "Commit" = commit **and** push.

## Diagnostics
stagehand's `Diag.{h,cpp}` (`stagehand::diag`) — log file only, no crash handler (this runs inside
Resolume). It also **redirects the process's stderr into the log**, because
Doom writes its failures there and then exits, and inside Resolume that output
otherwise goes nowhere — but only once an engine opens, never in the
constructor: Arena constructs every plugin at its startup scan, and taking
stderr there took the whole application's. **The constructor writes nothing
to the log either** (it used to log "plugin instantiated"): Arena 7.29 tears
one plugin down on another thread while it builds the next, so it must take
microseconds. `InitGL, GL …` marks a new instance. The one exception is the
preset installer, once per process inside Arena or Avenue, which logs at most
one `arena presets: …` line. It covers the failures that all
look identical from outside ("the layer is black"): a WAD that could not be
found, a WAD Doom rejected, a missing engine library, an ABI mismatch, a shader
that would not compile.

    ~/Library/Logs/Resodoom/resodoom.YYYY-MM-DD.log
