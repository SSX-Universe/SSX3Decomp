# Unconfirmed file names and placements

Files the game probably had, where the name or the placement in `config/ssx3_us.yaml` is not settled yet. Each
entry says what supports it and what is missing. When an entry is settled (an assert path, a PSP map object,
or clear class evidence for the split), make the split and remove the entry.

## visualfx/cheatfx

- **Name:** `visualfx/cheatfx.cpp` is in the list of file names from the prototype builds (`src/readme.md`). No
  assert in the July 17 or September 11 builds carries the path, so the retail file isn't confirmed by an
  assert, and its functions could have moved into another file.
- **Class:** `cCheatFX`, one of the rider's effect objects (`docs/notes/riderhandler_layout.md`, next to
  cPunchFX and cPlayerLights; `visualfx/punchfx.cpp` is also in the prototype list).
- **Functions:** `setCheatInput__8cCheatFXi` (0x002F6AC8; named from the PSP call in
  cRider::checkForPrewind). It sits in the unsplit gap between `visualfx/worldlightman` (0x002F6180) and
  `visualfx/transitions` (0x002F9060).
- **Proposed placement:** scripts/propose_splits.py wants a new `visualfx/cheatfx` segment around 0x002F6AC8
  (class evidence only). Not applied on 2026-11-28: the segment bounds still need checking against the
  neighbouring cCheatFX functions, such as a constructor, update and render, which are not named yet.
