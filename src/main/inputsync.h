#ifndef MAIN_INPUTSYNC_H
#define MAIN_INPUTSYNC_H

#include "common.h"

class cInput;
class cInputMap;
class cInputPad;

// Keeps the pads of the machines in a game in step. Members from the PSP debug info; the PS2 build has no
// mDisabled in front and no sendpos in SyncedPad. Only what decompiled code uses is declared.
class cInputSync {
public:
    // PSP names.
    void preupdate(); // PSP name (cGame::update call order)
    bool aiinputready() const;
    void postupdate(); // PSP name (cGame::update call order); empty on the PS2
    bool aiupdate();
    // One tick of a pad's button values. Size 0x64.
    struct PadSample {
        /* 0x00 */ int NumButtons;
        /* 0x04 */ float Buttons[24];
    };

    // A PadSample as it is sent to the other machine. Size 0x1C.
    struct CompressedSample {
        /* 0x00 */ unsigned char NumButtons;
        /* 0x01 */ unsigned char Mask[3]; // a bit for each button that isn't zero
        /* 0x04 */ unsigned char Values[24]; // those buttons' values, 0 to 255
    };

    // Packs a sample and returns the number of bytes to send (PSP names).
    int compressinput(const PadSample& sample, CompressedSample& compressed) const;
    void decompressinput(PadSample& sample, const CompressedSample& compressed) const;
    void sendClientInput(PadSample& sample); // PSP name

    // A pad whose input goes through the sample queue. Size 0x18.
    struct SyncedPad {
        /* 0x00 */ PadSample* samples;
        /* 0x04 */ int readpos;
        /* 0x08 */ int writepos;
        /* 0x0C */ cInputPad* sourcepad;
        /* 0x10 */ cInputPad* destinationpad;
        /* 0x14 */ cInput* input;
    };

    // Queues a local pad and returns the input the game should read in its place.
    cInputSync(int bufferTicks, int numSamples); // PSP signature (cInputSync(int, int))
    ~cInputSync();
    cInput* createlocalinput(cInput* input);
    // The input for a pad on another machine, fed from the sample queue.
    cInput* createremoteinput(cInputMap* map);

    /* 0x00 */ int sendlimit;
    /* 0x04 */ int latency;
    /* 0x08 */ int numsamples;
    /* 0x0C */ int tick;
    /* 0x10 */ int numsyncedpads;
    /* 0x14 */ SyncedPad syncedpads[2]; // four in the PSP build; the PS2 object is 0x44 bytes (cGame::load)
};

#endif /* MAIN_INPUTSYNC_H */
