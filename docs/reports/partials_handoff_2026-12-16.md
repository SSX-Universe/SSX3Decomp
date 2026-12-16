# SSX 3 decomp: partial functions for an outside helper (2026-12-16)

These 15 functions have C++ in the repo that doesn't yet compile to retail's exact instructions ("partials").
They are reserved for you on the task server (agent name `external`), so the manager's own helpers will skip them.
Work on any of them in any order; the list is sorted by current score.

| # | Unit (`src/<unit>.cpp`) | Mangled symbol | Score | Bytes | Function |
|---|---|---|---|---|---|
| 1 | `realcore/file/ps2/cdvd` | `CDVD_findfile` | 99.75% | 320 | CDVD_findfile |
| 2 | `fe/ovstatehud` | `onUpdate__13cOVStateHUD1P` | 99.70% | 6336 | cOVStateHUD1P::onUpdate |
| 3 | `camera/trigger/cameratriggerman` | `checkCollisions__17cCameraTriggerManR6cRider` | 99.49% | 3768 | cCameraTriggerMan::checkCollisions(cRider &) |
| 4 | `util/huffread` | `HUFF_decompress__FPUcT0` | 99.49% | 3208 | HUFF_decompress(unsigned char *, unsigned char *) |
| 5 | `visualfx/dynamicsprayfx` | `updateRockSpray__15cDynamicSprayFX` | 99.49% | 1072 | cDynamicSprayFX::updateRockSpray |
| 6 | `main/gamestate` | `preloadUpdate__18cGFTrackStartState` | 98.96% | 1264 | cGFTrackStartState::preloadUpdate |
| 7 | `fe/festatenetchallenge` | `onWidgetCreate__22cFEStateChallengePopupP8cUIThing` | 97.83% | 1368 | cFEStateChallengePopup::onWidgetCreate(cUIThing *) |
| 8 | `render/ps2glow` | `BuildDepthFogTable__15cPS2GraphicsManPci` | 97.23% | 1592 | cPS2GraphicsMan::BuildDepthFogTable(char *, int) |
| 9 | `fe/festatenetaccount` | `challengePlayer__11cFEStateNetPCcP8cUIStateUii` | 95.61% | 392 | cFEStateNet::challengePlayer(char const *, cUIState *, unsigned int, int) |
| 10 | `camera/camera` | `avoidGround__7cCamera` | 95.58% | 1896 | cCamera::avoidGround |
| 11 | `snd/ps2/snddrv` | `SNDPLATFORM_memalloc` | 93.88% | 520 | SNDPLATFORM_memalloc |
| 12 | `fe/festaterewards` | `updateMarkers__20cFEStateMountainRoom` | 91.34% | 1088 | cFEStateMountainRoom::updateMarkers |
| 13 | `shape/cmn/shpgetoffset` | `SHAPEI_pixeloffset16` | 87.35% | 136 | SHAPEI_pixeloffset16 |
| 14 | `sound/ssxMusic` | `ResetMusicLevel__9cSSXAudioP6cRider` | 84.29% | 56 | cSSXAudio::ResetMusicLevel(cRider *) |
| 15 | `fe/festatenetcreate` | `onWidgetPair__17cFEStateLobbyMenuP7cUIPairUi` | 22.68% | 88 | cFEStateLobbyMenu::onWidgetPair(cUIPair *, unsigned int) |

Every one already has an entry in `docs/problematic_functions.md` (search for the function name). Read it first:
it says what still differs and what was already tried. Don't repeat those attempts.

## Project in one paragraph

A matching decompilation of SSX 3 (PS2, NTSC-U `SLUS_207.72`). The C++ must compile with the original compiler,
EE GCC 2.95.3, into byte-identical code. Each function in `src/` is an `INCLUDE_ASM(...)` stub (the linked build
uses retail asm) with its C++ under `#ifdef SKIP_ASM` right below it (objdiff compares that). Read `AGENTS.md`,
`docs/decomp_workflow.md`, `docs/style_guide.md` and `docs/gcc_internals.md` (how this GCC schedules, allocates
registers and hoists loop invariants; it explains most of what keeps these functions from matching).

## Setup

On Linux or WSL, from the repo root (full steps in `README.md`):

```sh
. venv/bin/activate                     # always: puts binutils 2.42 on PATH; without it the build mis-assembles
python3 configure.py -a && ninja -j4    # builds obj/target (retail) and obj/current (your C++)
python3 scripts/check_func.py <unit> <mangled symbol>   # MATCH, or a score and a row diff: retail left, ours right
python3 scripts/check_func.py --unit <unit>             # every function in the unit
```

If you work in a separate checkout on the same machine as the manager: symlink `venv`, the `disc*` folders, each
entry of `tools/cc/` and `tools/objdiff` from `/home/glitcher/ssx3`, and give it its own Wine prefix
(`cp -a ~/.wine32 ~/.wine-pool/$(basename $PWD)`). Never build two checkouts' builds in the same folder at once.

## Tools that find the cause, not just guesses

- **RTL dumps:** `scripts/rtl_dump.sh src/<unit>.cpp "-dL -dl -dg" ""` writes the loop (`.loop`), local-alloc
  (`.lreg`) and global-alloc (`.greg`) dumps to `rtl_dumps/`. Find the function by its `;; Function` header.
  `-fsched-verbose-3` (as the third argument) prints the scheduler's regions. Delete stray `*.cc.*` files in the
  repo root afterwards.
- **July 17 prototype** (near-identical source, asserts left in):
  `python3 ~/ssx3-manager-tools/j17/j17map.py find <mangled symbol> show` prints its copy of the function.
- **PSP SSX On Tour debug build:** symbol map `disc_psp/USRDIR/old/ssxd_dvd.map`, DWARF function info in
  `dwarf/psp_dwarf_funcs.jsonl`; `scripts/psp_class.py` and `scripts/psp_disasm.py`. When they disagree with the
  PS2 asm, the PS2 asm wins.

Patterns found today (details in `docs/gcc_internals.md`):
- GCC 2.95's loop pass won't hoist the set of a **named local** unless the set always runs once the loop starts (or
  the register is used only in its own block). Where retail keeps an address in a saved register across a loop and
  ours doesn't, look at where the local is declared; a temporary instead of a named local also changes it.
- A **const global defined after its uses** is read as unchanging, so its load can be scheduled above stores; a byte
  store otherwise blocks every later load (this matched `cFEStateCharEquip`'s constructor).
- **Spill slots** are handed out in reload in pseudo-register order; an ignored by-value return temporary still
  reserves stack space. A frame size that differs from retail's means a missing or extra local, temporary or spill.

## Rules

- Keep each `INCLUDE_ASM` line. C++ only under `#ifdef SKIP_ASM`. Write it the way EA plausibly wrote it.
- Not allowed: `goto`, an empty `do {} while (0)`, FAKEMATCH, unused padding locals, register pins (`register ...
  asm`), `volatile` used only to make it match, `extern "C"` in a `.cpp`.
- A shared header change must not lose matches elsewhere: check every unit that includes it with `--unit`.
- Done means `check_func.py` reports `MATCH`, and the unit's match count is no lower than when you started.
- About 10 attempts without progress on a function: stop, record what you tried, move on.
- Don't touch `config/eu100`, `config/eu200` or the `VERSION_*` guards. Never use or look at the
  andersfischernielsen/ssx3-decomp repository (bad names and code).
- `camera/camera` and `visualfx/dynamicsprayfx` hold other functions the manager's helpers are working on; change
  only your function there.

## What to send back

One commit per function (or one patch file per function) on a branch, never pushed to `main`. Each commit:
- the C++ change and, if it isn't a `MATCH`, an updated comment above the function (score, what still differs);
- its `docs/problematic_functions.md` entry updated with a dated (2026-12-16 or later) note: what worked, what
  didn't, and the cause if you found it (a matched function's row is removed);
- author `GlitcherOG <54088472+GlitcherOG@users.noreply.github.com>`.

Then a short summary: per function the start and end score (or MATCH), the unit match count before and after, and
anything you learned about the compiler that belongs in `docs/gcc_internals.md`. The manager merges the commits,
runs the full byte-identical verify and pushes.
