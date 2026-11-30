#ifndef VISUALFX_CHEATFX_H
#define VISUALFX_CHEATFX_H

#include "common.h"
#include "ai/rider.h"

class cReplayFramePtr;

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
    // PSP names. m_resetStates counts down the frames that reset the cheat states after a cheat input.
    static char m_cheatStateEnterCounts[9];
    static int m_resetStates;
    cCheatFX();
    ~cCheatFX();
    void reset();
    void update();
    void render();
    void updateState();
    void writeToReplayFrame(cReplayFramePtr* frame);
    void readFromReplayFrame(cReplayFramePtr* frame);
    void setCheatInput(int input);
    void clearInput();
    int getInput();
    void resetStates();
    /* 0x4 */ tCheatState m_cheatState;
};

#endif /* VISUALFX_CHEATFX_H */
