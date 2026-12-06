# Split review, 2026-12-06

## Front-end state files

Ten runs of `_Unknown` functions between front-end files are each one class's own code (constructor first,
then its virtual functions), not inline copies: they sit among the fe/ files' real code, and each class's
inline copies are in the usual block near 0x1DE000. None of these classes is in the PSP build and no prototype
has an assert naming their files, so each file is named after its class, as every other fe/festate file is
(the headers already had these names).

| Unit | Range | Contents |
|---|---|---|
| fe/festatecredits | 0x185A18 (prepended), 0x185F40-0x186518 (appended) | cFEOptionsCredits' constructor and destructor before cFEStateCredits, its other functions after |
| fe/festateeventselect | 0x186610-0x186A08 | cFEStateEventSelect (11) |
| fe/festatememcard | 0x186A08-0x187C18 | cFEStateMemCard (21) and the two unnamed helpers among them |
| fe/festatelegal | 0x187C18-0x187D38 | cFEStateLegal: the constructor (was func_00187C18; it stores `_vt$13cFEStateLegal`), onCreateScreen, onUpdate |
| fe/festatemainmenu | 0x194A60-0x195498 | cFEStateMainMenu (8) |
| fe/festatebonusmaterial | 0x195498-0x1956F8 | cFEStateBonusMaterial (6) |
| fe/festateselectmultiplayermode | 0x1A3050-0x1A3218 | cFEStateSelectMultiplayerMode (4) |
| fe/festatempcircuit | 0x1A3218-0x1A3590 | cFEStateMPCircuit (6), the empty function among them and the two after them (the last checks whether a peak is locked) |
| fe/festaterelogin | 0x1D5038-0x1D5330 | cFEStateRelogin (5) and func_001D5280, which calls cFEStateNet::onPopupEvent |
| fe/festatenethelppopup | 0x1D9D48-0x1DA540 | cFEStateNetHelpPopup (13) |

## From propose_splits.py

Seven functions that lie directly against a unit and are called only from it (or carry its class):
main/gamerender (0x229F30, 0x229F80, 0x229F88), scripter/scriptobjevent (0x281000), intersect/aifwddiff
(0x327C68), object/keyframeanim (cAnimFrame's constructor, 0x351330) and ui/uiicon (0x398A60).

## Second pass

- world/ps2chunkresolve now starts at 0x3ABE40 with cPS2ChunkResolve::resolveModel: the PSP has
  cPspChunkResolve::resolveModel in world/pspchunkresolve.cpp, it is not linkonce in July 17, and it lies directly
  against the unit.
- cPS2MemCard::GetDir (both overloads, 0x2C4198 and 0x2C41D8) stay unplaced: they lie between util/bxmemcard and
  util/bxps2memcard, both of which hold cPS2MemCard code, and neither the PSP nor July 17 says which file has them.
- propose_splits.py finds nothing else.

## Left as they are

- The two functions before cFEStateNetHelpPopup (0x1D9CA8, 0x1D9D18; they redraw a cScreenPopup) and the three
  after it (0x1DA540-0x1DA5E8; a varargs helper and two string-range compares, probably template copies of the
  debug lobby menus that follow).
- cSSXAudio functions between sound/bankmanager and sound/ssxmusic (0x28BF78-0x28C8C8) and between sound/ssxSFX
  and sound/ssxSpeech (0x29ED18-0x29F088): both neighbours are cSSXAudio files, so the class doesn't say which.
- cRider (0x1408C0), cOVStateHUD1P (0x1E9A30), cBXLoadIndicator (0x1F30C0), cOVState_TOPTIMES (0x1F7958),
  cOVState_AUTOSAVE (0x212138), cPS2MemCard (0x2D37D8), cPS2BezierMan (0x394BC0), cPS2GraphicsMan (0x395288),
  cWScriptCacheEntry (0x3ADC50) and the library groups: see split_review_2026-12-05.md. The PSP evidence for
  them hasn't changed.

## 2026-12-07: render/bxps2intc and render/bxps2ds

The July 17 prototype's assert strings list the render files in the order bxps2intc.cpp, bxps2ds.cpp,
bxps2deferman.cpp, bxps2tex.cpp. Retail has render/bxps2deferman at 0x364360 and bxps2tex after it, and the run
before them was unplaced:

- render/bxps2intc, 0x361E30-0x3623D8 (14 functions): the functions that call AddIntcHandler, AddDmacHandler and
  their Remove/Enable/Disable calls on a table of 16 interrupt and 16 DMA ids (July 17 asserts
  "mIntCID[Interrupt] == -1" and "mDMACID[Channel] == -1" in bxps2intc.cpp), plus the two handlers and their
  FPU save/restore helpers. It starts after func_00361E10, the previous file's global constructor stub.
- render/bxps2ds, 0x3623D8-0x364360 (15 functions): what lies between bxps2intc and bxps2deferman; its first
  functions write GS draw-state registers into a packet.
