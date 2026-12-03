# cSSXAudio's virtual-base layout (groundwork for its constructor, SSXAUDIO_Init/DeInit and ~87 open tasks)

Read from the constructor __9cSSXAudioii14eSOUNDDEF_MODE (0x284BB0's callee; sound/ssxAudio). The first int
argument is GCC 2.95's in-charge flag: when nonzero, the constructor builds the virtual bases and sets the
virtual-base pointers; then it always builds the first direct base and the rest.

When in-charge (this = s1, mode = t0):

| Store | Meaning |
|---|---|
| this+0x0    = this+0x6C98 | the first direct base's pointer to virtual base cBankManager (at +0x6C98) |
| this+0x7768 = this+0x6C98 | cStreamSys's pointer to its virtual base cBankManager (cStreamSys is at +0x7768) |
| this+0x6E70 = this+0x6C90 | cBankManager's pointer to its virtual base cSoundSys (0x6C98 + 0x1D8; cSoundSys at +0x6C90) |
| this+0x118  = this+0x7768 | cSSXAudio's pointer to virtual base cStreamSys (it was Unknown118 in ssxaudio.h) |
| this+0x5560 = this+0x7768 | a second subobject's pointer to cStreamSys (a direct base or member at about +0x5560) |

Then: cSoundSys(this+0x6C90, mode); cBankManager([this+0x7768] = this+0x6C98, 0, a2, mode);
cStreamSys([this+0x5560] = this+0x7768, 0, a2, a3, mode); and always func_002AB200(this, 0, a2, a3, mode), the
constructor of the first direct base (at +0, not in charge of the virtual bases). After that the constructor
patches vtable entries through [this+0x118] (cStreamSys's vptr: offsets 0x4 of entry 0x1D8, 0xAB0 and 0x1D4).

So the hierarchy is: cSoundSys <- virtual cBankManager <- virtual cStreamSys, and cSSXAudio derives (through
the base at +0 and the subobject near +0x5560) virtually from cStreamSys. The PSP build only shows "base
cController at 0x0", so the PS2 classes differ; the PS2 cRiderHandler groundwork (Opus 2, #3225) is the model to
follow. Next steps: identify func_002AB200's class (its own constructor body and vtable), the subobject at
~0x5560, then declare the classes with `virtual public` bases so GCC 2.95 emits the same pointer slots, and
check with the constructor plus SSXAUDIO_Init/DeInit.

**Mangling (bulletin 136):** our EE GCC 2.95.3 puts the in-charge int into a constructor's mangled name when the
class has virtual bases (`cVirt(int, int)` with a virtual base gives `__5cVirtiii` and passes 1 in a1). So retail's
constructor is `__9cSSXAudioiii14eSOUNDDEF_MODE`: in-charge, then (int, int, eSOUNDDEF_MODE). The PSP name has one
`i` fewer. SSXAUDIO_Init passes a1 = 1; until the bases are declared, the in-charge int is written out as an
explicit parameter. The older `ii14e` name in the text above is the same function.

## Modelled (2026-12-03, opus-2)

Every constructor follows the same pattern, so the whole hierarchy is now declared:

| Class | Constructor | Direct bases | Non-virtual size |
|---|---|---|---|
| cSoundSys | `__9cSoundSys14eSOUNDDEF_MODE` | - | 0x8 |
| cBankManager | `__12cBankManagerii14eSOUNDDEF_MODE` | cAsyncSys, cBankMonitor, virtual cSoundSys (pointer at +0x1D8) | 0xAD0 |
| cStreamSys | `__10cStreamSysiii14eSOUNDDEF_MODE` | virtual cBankManager (pointer at +0x0) | 0xC |
| cBankSys | `__8cBankSysii14eSOUNDDEF_MODE` | virtual cBankManager (pointer at +0x0) | 0xC |
| cController | `__11cControllerii14eSOUNDDEF_MODE` | cBankSys (vtable pointer 0xC, execFlag 0x10, as on the PSP) | 0x14 |
| cCrowdSys | `func_002A69A0` | cController | 0x118 |
| cMusicSys | `func_002B28C0` | virtual cStreamSys (pointer at +0x0) | 0x5448 (vtable pointer 0x5440) |
| tUnknownSpeechSys (July 17: cSpeechSys) | `func_002B07F8` | virtual cStreamSys (pointer at +0x0) | 0x1C0 (vtable pointer 0x1BC) |
| tUnknownSSXAudioBase | `func_002AB200` | cCrowdSys 0x0, cMusicSys 0x118, tUnknownSpeechSys 0x5560 | 0x5728 |
| cSSXAudio | `__9cSSXAudioiii14eSOUNDDEF_MODE` | tUnknownSSXAudioBase | 0x6C90 |

So the "first direct base" above is tUnknownSSXAudioBase, the "subobject at about +0x5560" is the speech system, and
the pointer at 0x118 is cMusicSys's. The July 17 vtable sections (`_vt$9cSSXAudio`, `$9cMusicSys`, `$10cSpeechSys`,
`$12cBankManager`, `$12cBankMonitor`, `$9cSoundSys`) agree; cStreamSys and cBankSys add no vtables of their own.
GCC 2.95 reaches cBankManager from cSSXAudio as `lw v,0x118(this); lw p,0(v)` (through cMusicSys's cStreamSys), the
access retail uses everywhere, and the speech system's two pure slots are cSSXAudio overrides (its constructor
stores the speech vtable at 0x571C).

cSSXAudio is 16-byte aligned (the t4Vector array at 0x6000, PSP mAvalancheHitPositions), so its size is 0x7780,
the allocation SSXAUDIO_Init makes (0x7774 rounded up).
