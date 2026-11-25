#ifndef AI_RIDERANIM_H
#define AI_RIDERANIM_H

#include "common.h"

class cAnimModel;
class cAnimSequence;
class cAnimSequencer;
class cFERider;
class cRider;

// From the PSP debug build.
enum tAIAnimSequencerID {
    kSEQR_GraftCycle = 0,
    kSEQR_Graft = 1,
    kSEQR_Body = 2,
    kSEQR_HeadRel2nd = 3,
    kSEQR_TorsoRel2nd = 4,
    kSEQR_LegsRel2nd = 5,
    kSEQR_Num = 6,
};

// Names from the SSX On Tour (PSP) debug info. The PS2 members sit 0x10 lower than the PSP build's.
// Only the members decompiled so far are declared.
class cRiderAnimBase {
public:
    cAnimSequence* getCurrentAnimSequence(tAIAnimSequencerID sequencer);

    /* 0x00 */ char Unknown00[0x50];
    /* 0x50 */ cAnimSequencer* Sequencer;
    /* 0x54 */ cAnimModel* AnimModel;
    /* 0x58 */ char Unknown58[0x8];
};

// Drives a rider's animations, linked either to an in-game cRider or to a front-end cFERider.
class cRiderAnim : public cRiderAnimBase {
public:
    void linkToRider(cRider* rider);

    /* 0x60 */ cRider* Rider;
    /* 0x64 */ cFERider* FERider;
};

#endif /* AI_RIDERANIM_H */
