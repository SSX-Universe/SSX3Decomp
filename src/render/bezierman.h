#ifndef RENDER_BEZIERMAN_H
#define RENDER_BEZIERMAN_H

#include "common.h"

// Draws the terrain patches. PSP names; only what decompiled code uses is declared, and the virtuals are
// unidentified (the slot numbers are PS2 vtable offsets / 8).
class cBezierMan {
public:
    static cBezierMan* getBezierMan() { return TheBezierMan; }
    // Creates the platform's patch manager.
    static cBezierMan* construct();

    /* 0x0 */ char Unknown0[0x4];
    // vtable pointer at 0x4
    virtual void unknownSlot1();
    virtual void unknownSlot2();
    virtual void unknownSlot3();
    virtual void unknownSlot4();
    virtual void unknownSlot5();
    virtual void unknownSlot6();
    virtual void unknownSlot7();
    virtual void unknownSlot8();
    virtual void unknownSlot9();
    virtual void unknownSlot10();
    virtual void unknownSlot11();
    virtual void unknownSlot12();
    virtual void unknownSlot13();
    virtual void unknownSlot14();
    virtual void unknownSlot15();
    virtual void unknownSlot16();
    virtual void unknownSlot17();

    static cBezierMan* TheBezierMan;
};


#endif /* RENDER_BEZIERMAN_H */
