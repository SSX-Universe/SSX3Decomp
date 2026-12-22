#ifndef VISUALFX_ANGERFX_H
#define VISUALFX_ANGERFX_H

#pragma interface

#include "common.h"
#include "ai/rider.h"
#include "argb.h"
class cReplayFramePtr;

// One of the two 0x2C-byte records the anger effect allocates, one per viewing player: how angry the rider
// that player follows is with this rider. No source name; the member names describe what update does with them.
struct tAngerRecord {
    tAngerRecord() {}
    /* 0x00 */ float Level; // 0 to 1, how visible the indicator is
    /* 0x04 */ tARGB Colour; // by aggression; update sets the alpha to Level * 0.8
    /* 0x14 */ float GlowA;
    /* 0x18 */ float GlowB;
    /* 0x1C */ int Aggression;
    /* 0x20 */ int PulseA; // counts up to 40 once started
    /* 0x24 */ int PulseB; // counts up to 30
    /* 0x28 */ int PulseC; // counts up to 23
};

// Colours by aggression level (4 or more, 3, 2, below) and the pulse tables of cAngerFX::update, which are
// indexed by its three counters (41, 31 and 24 entries each, one table per glow). Unnamed data.
extern tARGB gAngerColour1;
extern tARGB gAngerColour2;
extern tARGB gAngerColour3;
extern tARGB gAngerColour4;
extern const float gAngerGlowAPulseA[41]; // descriptive name
extern const float gAngerGlowBPulseA[41]; // descriptive name
extern const float gAngerGlowAPulseB[31]; // descriptive name
extern const float gAngerGlowBPulseB[31]; // descriptive name
extern const float gAngerGlowAPulseC[24]; // descriptive name
extern const float gAngerGlowBPulseC[24]; // descriptive name

// The anger effect (July 17 name, from angerfx.cpp and _vt$8cAngerFX$6cRider; not in the PSP build).
// One of cRiderHandler's bases on the PS2. It derives from cRider virtually; its pointer to the shared cRider is
// at 0x0 (its in-charge ctor __8cAngerFXi builds the cRider at 0x10). 0x10 bytes without cRider.
class cAngerFX : virtual public cRider {
public:
    cAngerFX();
    ~cAngerFX();
    // Named like the other rider FX bases' reset, update and render (no PSP or July 17 name): what
    // cRiderHandler::resetRiderFX, updateRiderFX and renderRiderFX call, in that order.
    void reset();
    // July 17 names (.gnu.linkonce.t); nothing calls them in retail.
    void writeToReplayFrame(cReplayFramePtr* frame) {}
    void readFromReplayFrame(cReplayFramePtr* frame) { reset(); }
    void update();
    void render();
    /* 0x04 */ tAngerRecord* Unknown04;
    /* 0x08 */ char Unknown08[0x8];
};

#endif /* VISUALFX_ANGERFX_H */
