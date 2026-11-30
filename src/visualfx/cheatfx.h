#ifndef VISUALFX_CHEATFX_H
#define VISUALFX_CHEATFX_H

#include "common.h"
#include "ai/rider.h"

// The cheat input state (PSP names).
struct tCheatState {
    /* 0x0 */ char m_state;
    /* 0x1 */ char m_index;
    /* 0x2 */ char m_count;
    /* 0x3 */ char m_misc; // bits 4-6: the cheat inputs seen
};

// The cheat effects (PSP name). One of cRiderHandler's bases: it derives from cRider virtually and its pointer to
// the shared cRider is at 0x0 (its in-charge ctor __8cCheatFXi builds the cRider at 0x10). Only the members
// used by decompiled code are declared.
class cCheatFX : virtual public cRider {
public:
    void setCheatInput(int input);
    /* 0x4 */ tCheatState m_cheatState;
};

#endif /* VISUALFX_CHEATFX_H */
