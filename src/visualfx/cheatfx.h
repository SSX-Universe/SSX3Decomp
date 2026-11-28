#ifndef VISUALFX_CHEATFX_H
#define VISUALFX_CHEATFX_H

#include "common.h"

// The cheat input state (PSP names).
struct tCheatState {
    /* 0x0 */ char m_state;
    /* 0x1 */ char m_index;
    /* 0x2 */ char m_count;
    /* 0x3 */ char m_misc; // bits 4-6: the cheat inputs seen
};

// The cheat effects. Only the members used by decompiled code are declared.
class cCheatFX {
public:
    void setCheatInput(int input);

    /* 0x0 */ char Unknown0[0x4];
    /* 0x4 */ tCheatState m_cheatState;
};

#endif /* VISUALFX_CHEATFX_H */
