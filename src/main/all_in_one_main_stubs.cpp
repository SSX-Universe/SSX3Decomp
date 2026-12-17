#include "common.h"

INCLUDE_ASM("main/all_in_one_main_stubs", func_00247E20);

INCLUDE_ASM("main/all_in_one_main_stubs", func_00247E40);
#ifdef SKIP_ASM
// GCC's _GLOBAL_$I$ and $D$ stubs for the static initialiser of main/all_in_one_main. It is the same translation
// unit: GCC emits the initialiser, then the unit's deferred inline copies (the inline/ units from 0x243838), then the
// stubs. Until that unit and its inline copies are one file, this unit compiles the initialiser's source so the stubs
// can be compared (config/static_inits.txt names the symbols).
#include "main/all_in_one_main.cpp"
#endif

INCLUDE_RODATA("main/all_in_one_main_stubs", _vt$16cPreFELoadScreen);

INCLUDE_RODATA("main/all_in_one_main_stubs", _vt$18cPreGameLoadScreen);

INCLUDE_RODATA("main/all_in_one_main_stubs", D_0047D8F0);

INCLUDE_RODATA("main/all_in_one_main_stubs", D_0047D938);

INCLUDE_RODATA("main/all_in_one_main_stubs", _vt$11cFadeScreen);

INCLUDE_RODATA("main/all_in_one_main_stubs", _vt$7cSSXApp);

INCLUDE_RODATA("main/all_in_one_main_stubs", _vt$28cFEStateProgressiveVerifyPS2);

#ifdef VERSION_US // not in PAL v1.00
INCLUDE_RODATA("main/all_in_one_main_stubs", D_0047DB28);
#endif

INCLUDE_RODATA("main/all_in_one_main_stubs", jtbl_0047DB50);

INCLUDE_RODATA("main/all_in_one_main_stubs", jtbl_0047DB70);

INCLUDE_RODATA("main/all_in_one_main_stubs", jtbl_0047DB90);

INCLUDE_RODATA("main/all_in_one_main_stubs", D_0047DBB0);

