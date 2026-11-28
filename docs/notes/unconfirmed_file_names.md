# Unconfirmed file names and placements

Files the game probably had, where the name or the placement in `config/ssx3_us.yaml` is not settled yet. Each
entry says what supports it and what is missing. When an entry is settled (an assert path, a PSP map object,
or clear class evidence for the split), make the split and remove the entry.

No open entries.

Settled:
- `visualfx/cheatfx` (2026-11-28): the name is in the prototype file list (`src/readme.md`). It was split as
  0x002F6238-0x002F6B88, the 13 functions from the cCheatFX constructor (it constructs the virtual cRider base)
  to resetStates, matching the PSP's eleven cCheatFX methods plus two empty ones.
