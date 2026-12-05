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
| cMusicSys | `__9cMusicSysiii14eSOUNDDEF_MODE` (0x002B28C0) | virtual cStreamSys (pointer at +0x0) | 0x5448 (vtable pointer 0x5440) |
| cSpeechSys (July 17 name) | `func_002B07F8` | virtual cStreamSys (pointer at +0x0) | 0x1C0 (vtable pointer 0x1BC) |
| tUnknownSSXAudioBase | `__20tUnknownSSXAudioBaseiii14eSOUNDDEF_MODE` | cCrowdSys 0x0, cMusicSys 0x118, cSpeechSys 0x5560 | 0x5728 |
| cSSXAudio | `__9cSSXAudioiii14eSOUNDDEF_MODE` | tUnknownSSXAudioBase | 0x6C90 |

So the "first direct base" above is tUnknownSSXAudioBase, the "subobject at about +0x5560" is the speech system, and
the pointer at 0x118 is cMusicSys's. The July 17 vtable sections (`_vt$9cSSXAudio`, `$9cMusicSys`, `$10cSpeechSys`,
`$12cBankManager`, `$12cBankMonitor`, `$9cSoundSys`) agree; cStreamSys and cBankSys add no vtables of their own.
GCC 2.95 reaches cBankManager from cSSXAudio as `lw v,0x118(this); lw p,0(v)` (through cMusicSys's cStreamSys), the
access retail uses everywhere, and the speech system's two pure slots are cSSXAudio overrides (its constructor
stores the speech vtable at 0x571C).

cSSXAudio is 16-byte aligned (the t4Vector array at 0x6000, PSP mAvalancheHitPositions), so its size is 0x7780,
the allocation SSXAUDIO_Init makes (0x7774 rounded up).

## The constructor (2026-12-05, opus-2, task 1937)

cSSXAudio's constructor matches with the hierarchy above and a plain member initializer list. GCC writes the
not-in-charge vtable copies by itself; how many delta fixups it emits depends on which vtable slots the most derived
class's non-virtual part overrides, so the cBankMonitor slots had to be real virtuals:

- cBankMonitor's vtable (0x483B48): slot 1 cMonitor::MONITOR_Update, then BANKMONITOR_DestroyAll(),
  BANKMONITOR_DestroyAll(callback), BANKMONITOR_DestroyAllWithPtr(void*), and the pure BANKMONITOR_Update(float) and
  Calc3DPos (they were UnknownSlot2-5).
- cSSXAudio's copy (0x483648) overrides slot 1 with `MONITOR_Update__11cController` (0x2AB8E8) and slot 5 with
  `BANKMONITOR_Update__11cControllerf` (0x2AB7A0), and the DestroyAll pair and Calc3DPos with cSSXAudio's own. Both
  cController methods read the music system's pointer at 0x118, and declaring them in sound/controller.h's cController
  changes its and cCrowdSys's constructors, so the overrides are declared in tUnknownSSXAudioBase. The PSP's
  cController(int, int, eSOUNDDEF_MODE) has tUnknownSSXAudioBase's constructor signature, and July 17 has
  `_vt$11cController$12cBankMonitor` but no cBankMonitor vtable for cCrowdSys or cBankSys: tUnknownSSXAudioBase is
  the real cController (the manager is fixing the class names).
- The six vtables are named in symbol_addrs.txt (`_vt$9cSSXAudio`, `$9cMusicSys`, `$10cSpeechSys`, `$9cSoundSys`,
  `$12cBankManager`, `$12cBankMonitor`), as in July 17.

Members (PSP offset + 0x5820 around 0x5FC0): mLastPatchRID is a tResourceID (PSP 0x7A0; the constructor stores
0xFFFFFFFF, InGameInit sets its section byte), mPlayHistory runs cCircBuffer(200) (the PSP constructor; asyncsys.h now
has it), tAttachSoundStruct::pos is a t4Vector (its empty constructor gives the 30-entry loop), and the PSP calls
InitAttachedSounds (0x297F70) and SNDSYS_adduserdataclient (0x3B5A28) are renamed.

## Class names fixed (2026-12-05, manager)

The vtable stores, read against the July 17 `.gnu.linkonce.d._vt$...` section order (retail memory holds the
tables in the reverse of the string order), name two classes differently from the table above:

| Old name | Real name | Evidence |
|---|---|---|
| cController (0x14, `0x2A8140`) | **cMidiSys** (`__8cMidiSysii14eSOUNDDEF_MODE`, unit sound/midisys) | stores 0x4839F0/0x483A10 = `_vt$8cMidiSys$9cSoundSys`/`$12cBankManager`; reuses `_vt$8cBankSys` (0x483A48) at 0xC; allocates "MIDIBANKS"; July 17 has `d:/ssx/code/source/sound/midisys.cpp` |
| tUnknownSSXAudioBase (`0x2AB200`) | **cController** (`__11cControlleriii14eSOUNDDEF_MODE`, sound/controller.h) | stores 0x483760/0x4837A0/0x4837D8 = `_vt$11cController$12cBankMonitor`/`$12cBankManager`/`$9cSoundSys`, then its bases' own tables (`_vt$9cCrowdSys` 0x4837F8 at 0xC, speech 0x483870 at 0x571C, music 0x4838F8 at 0x5558); PSP cController(int, int, eSOUNDDEF_MODE) and cSSXAudio sits on cController at 0x0 |

So cCrowdSys derives from cMidiSys, and cController from cCrowdSys, cMusicSys and cSpeechSys. Further vtables by the
same reading: 0x483818/0x483838 = `_vt$9cCrowdSys$9cSoundSys`/`$12cBankManager`; 0x483A48/0x483A60/0x483A80 =
`_vt$8cBankSys`/`$9cSoundSys`/`$12cBankManager`. 0x483A48 stays unnamed in symbol_addrs: cMidiSys (sound/midisys)
emits its own primary vtable where retail reuses `_vt$8cBankSys`, so naming it turns cMidiSys's ctor and dtor Partial.
