#include "common.h"
#include "visualfx/cheatfx.h"

// File name from the prototype builds' file list (src/readme.md); the range is cCheatFX's methods
// (the PSP has eleven, from the constructor to resetStates). See docs/notes/unconfirmed_file_names.md.

INCLUDE_ASM("visualfx/cheatfx", func_002F6238);

INCLUDE_ASM("visualfx/cheatfx", func_002F6388);

INCLUDE_ASM("visualfx/cheatfx", func_002F64E8__Fv);
#ifdef SKIP_ASM
void func_002F64E8() {}
#endif

INCLUDE_ASM("visualfx/cheatfx", func_002F64F0);

INCLUDE_ASM("visualfx/cheatfx", func_002F6518);

INCLUDE_ASM("visualfx/cheatfx", func_002F6908__Fv);
#ifdef SKIP_ASM
void func_002F6908() {}
#endif

INCLUDE_ASM("visualfx/cheatfx", func_002F6910);

INCLUDE_ASM("visualfx/cheatfx", func_002F6A58);

INCLUDE_ASM("visualfx/cheatfx", func_002F6A90);

INCLUDE_ASM("visualfx/cheatfx", setCheatInput__8cCheatFXi);
#ifdef SKIP_ASM
void cCheatFX::setCheatInput(int input)
{
    switch (input) {
    case 0:
        m_cheatState.m_misc |= 0x10;
        break;
    case 1:
        m_cheatState.m_misc |= 0x20;
        break;
    case 2:
        m_cheatState.m_misc |= 0x40;
        break;
    }
}
#endif

INCLUDE_ASM("visualfx/cheatfx", func_002F6B28);

INCLUDE_ASM("visualfx/cheatfx", func_002F6B38);

INCLUDE_ASM("visualfx/cheatfx", func_002F6B48);
