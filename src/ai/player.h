#ifndef AI_PLAYER_H
#define AI_PLAYER_H

// cMissionRider's implicit destructor has its out-of-line copy in inline/player_1446D0 (#pragma implementation).
#pragma interface

#include "common.h"
#include "ai/riderhandler.h"

class cInput;
class cPadDevice;
class cReplayCache;

// Updates a player's pad rumble from its two levels (cPlayer 0xDFC); off clears them and stops the pad.
void updateRumble(float* rumble, cPadDevice* pad, bool on);

// A human-controlled rider. Only what decompiled code uses is declared.
class cPlayer : public cRiderHandler {
public:
    cPlayer();
    ~cPlayer();
    virtual void getControlCmd(tControlCmd& _cmd);
    // cRider slots 16 to 19 (PS2 only; empty on cRider): the pad rumble.
    virtual void vibrationReset(); // stops the rumble
    virtual void vibrationBump(float speed); // a wipeout hit the ground at this speed
    virtual void vibrationRumble(float amount); // called while getting up, from 2 down to 0
    virtual void vibrationUpdate(); // passes the rumble to the pad
    virtual float scorePath(cAIPath* CurrentPath); // cRider slot 20 (PSP name)
    virtual void writeToReplayFrame(cReplayFramePtr* data);
    virtual void readFromReplayFrame(cReplayFramePtr* data);
    // Unnamed (see docs/unnamed_symbols.md): which Trick1-15 or UberGrind1-4 input is on, counted from 0, or -1.
    int getGrabHeld();
    int getUberGrindHeld();
    void setInput(cInput* input, cPadDevice* pad) // PSP name
    {
        Input = input;
        Pad = pad;
    }
    cInput* getInput() { return Input; } // PSP name

    /* 0xDF0 */ cInput* Input; // PSP 0x1870
    /* 0xDF4 */ cPadDevice* Pad; // PSP 0x1874
    /* 0xDF8 */ cReplayCache* ReplayCache; // PSP 0x1878
    /* 0xDFC */ float VibrationBump; // descriptive name (after vibrationBump): rumble from a wipeout impact (slot 17 keeps the largest speed)
    /* 0xE00 */ float VibrationRumble; // descriptive name (after vibrationRumble): rumble while getting up (slot 18)
    // 0xE10: the shared cRider
};

// A rider run by a mission (PSP name); no members of its own are declared.
class cMissionRider : public cPlayer {
public:
    cMissionRider() {}
};


// Out-of-line copies in inline/player_1446D0 (#pragma implementation).

// Slot 20 of cPlayer's cRider vtable (0x4583A8): a human rider doesn't score AI paths.
inline float cPlayer::scorePath(cAIPath* CurrentPath)
{
    return 0.0f;
}

#endif /* AI_PLAYER_H */
