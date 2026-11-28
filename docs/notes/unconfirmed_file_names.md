# Unconfirmed file names and placements

Files the game probably had, where the name or the placement in `config/ssx3_us.yaml` is not settled yet. Each
entry says what supports it and what is missing. When an entry is settled (an assert path, a PSP map object,
or clear class evidence for the split), make the split and remove the entry.

- `camera/trigger/cameratriggeractions` (0x176600): cameratriggervolumes' global constructor stubs
  (0x176A28/0x176A48, which call its static initialiser at 0x175A20) come after this unit. So either
  cameratriggervolumes runs on past it, and this unit is functions emitted into volumes (inlines), or the
  stubs' file starts later. Check before extending cameratriggervolumes.
- `camera/script/scriptcontroller`: racealgorithms' stub at 0x168298 (calling its initialiser at 0x1673F8)
  lies inside this unit, so scriptcontroller probably starts later than its yaml line.

File ends from global constructors: GCC emits a file's `_GLOBAL_$I`/`$D` stubs (a call to the file's static
initialiser with 1 or 0 and 0xFFFF) as its last functions. If the initialiser is in unit X, X runs through the
stubs. `scripts/merge_unknown.py --append` extends a unit that way.

Settled:
- `visualfx/cheatfx` (2026-11-28): the name is in the prototype file list (`src/readme.md`). It was split as
  0x002F6238-0x002F6B88, the 13 functions from the cCheatFX constructor (it constructs the virtual cRider base)
  to resetStates, matching the PSP's eleven cCheatFX methods plus two empty ones.
