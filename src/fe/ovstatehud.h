#ifndef FE_OVSTATEHUD_H
#define FE_OVSTATEHUD_H

#include "common.h"
#include "fe/ovstates.h"

// The single player heads-up display (PSP and July 17 name). Only what decompiled code uses is declared.
class cOVStateHUD1P : public cOVState {
public:
    // The left edge of an element of the given width (July 17 name; retail takes int where July 17 has char,
    // as no sign extension is made). align is 0 for centred and positive
    // for right aligned; flags bit 0 mirrors the position, and bit 1 then keeps the alignment.
    float calcElemPosX(float x, float width, float scale, int align, int flags, bool unused);
    float calcElemPosY(float y, float height, float scale, int align);
};

// The standings after a heat and after the final (PSP names; they show the screens 42freestyle_standings and
// 43final_standings).
class cOVState_HEAT_STANDINGS : public cOVState {
public:
    cOVState_HEAT_STANDINGS(cUIEngine* engine, tOVStateEnum id);
};

class cOVState_FINAL_STANDINGS : public cOVState {
public:
    cOVState_FINAL_STANDINGS(cUIEngine* engine, tOVStateEnum id);
};

// Overlay states with no confirmed class name (neither the PSP build nor the July 17 prototype ties one to these
// vtables), named by retail vtable. 0x473ED8 shows 70peakchal_results and 0x473C50 shows 109MultiplayerStandings.
class cUnknownOVState473ED8 : public cOVState {
public:
    cUnknownOVState473ED8(cUIEngine* engine, tOVStateEnum id);
};

class cUnknownOVState473C50 : public cOVState {
public:
    cUnknownOVState473C50(cUIEngine* engine, tOVStateEnum id);
};

// Two states that show the finishov screen.
class cUnknownOVState473E00 : public cOVState {
public:
    cUnknownOVState473E00(cUIEngine* engine, tOVStateEnum id);

    /* 0x9C */ char Unknown9C[0x4];
    /* 0xA0 */ int Unknown0A0;
};

class cUnknownOVState473D28 : public cOVState {
public:
    cUnknownOVState473D28(cUIEngine* engine, tOVStateEnum id);

    /* 0x9C */ char Unknown9C[0x4];
    /* 0xA0 */ int Unknown0A0;
};

#endif /* FE_OVSTATEHUD_H */
