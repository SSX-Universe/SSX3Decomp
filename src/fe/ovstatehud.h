#ifndef FE_OVSTATEHUD_H
#define FE_OVSTATEHUD_H

#include "common.h"
#include "fe/ovstates.h"

// A member of the HUD's per-rider data that has a constructor and destructor (retail 0x20EAA0 and 0x20EB08).
// Size 0x84.
struct tUnknownHUDRiderPart {
    tUnknownHUDRiderPart();
    ~tUnknownHUDRiderPart();

    /* 0x00 */ char Unknown00[0x84];
};

// The single player heads-up display (PSP and July 17 name). Only what decompiled code uses is declared.
class cOVStateHUD1P : public cUIState {
public:
    // One rider on the HUD (PSP name; the PS2 layout differs from the PSP one). Size 0x8C.
    struct tHUDRiderInfo {
        /* 0x00 */ char Unknown00[0x8];
        /* 0x08 */ tUnknownHUDRiderPart Unknown08;
    };

    cOVStateHUD1P();
    cOVStateHUD1P(cUIEngine* engine, int unknown);
    virtual ~cOVStateHUD1P();
    // The left edge of an element of the given width (July 17 name; retail takes int where July 17 has char,
    // as no sign extension is made). align is 0 for centred and positive
    // for right aligned; flags bit 0 mirrors the position, and bit 1 then keeps the alignment.
    float calcElemPosX(float x, float width, float scale, int align, int flags, bool unused);
    float calcElemPosY(float y, float height, float scale, int align);

    /* 0x048 */ tHUDRiderInfo mRiderInfo[2]; // PSP name (0x50 on the PSP)
    /* 0x160 */ char Unknown160[0x314];
    /* 0x474 */ int mRenderFlags; // PSP name (PSP offset 0x374)
    /* 0x478 */ float Unknown478;
    /* 0x47C */ float Unknown47C;
    /* 0x480 */ float Unknown480;
    /* 0x484 */ float Unknown484;
    /* 0x488 */ float Unknown488;
    /* 0x48C */ float Unknown48C;
    /* 0x490 */ char Unknown490[0x808]; // size 0xC98 (cGame::load allocates it)
};

// The standings after a heat and after the final (PSP names; they show the screens 42freestyle_standings and
// 43final_standings).
class cOVState_HEAT_STANDINGS : public cOVState {
public:
    cOVState_HEAT_STANDINGS(cUIEngine* engine, tOVStateEnum id);
    virtual ~cOVState_HEAT_STANDINGS();
};

class cOVState_FINAL_STANDINGS : public cOVState {
public:
    cOVState_FINAL_STANDINGS(cUIEngine* engine, tOVStateEnum id);
    virtual ~cOVState_FINAL_STANDINGS();
};

// Overlay states with no confirmed class name (neither the PSP build nor the July 17 prototype ties one to these
// vtables), named by retail vtable. 0x473ED8 shows 70peakchal_results and 0x473C50 shows 109MultiplayerStandings.
class cUnknownOVState473ED8 : public cOVState {
public:
    cUnknownOVState473ED8(cUIEngine* engine, tOVStateEnum id);
    virtual ~cUnknownOVState473ED8();
};

class cUnknownOVState473C50 : public cOVState {
public:
    cUnknownOVState473C50(cUIEngine* engine, tOVStateEnum id);
    virtual ~cUnknownOVState473C50();
};

// Two states that show the finishov screen.
class cUnknownOVState473E00 : public cOVState {
public:
    cUnknownOVState473E00(cUIEngine* engine, tOVStateEnum id);
    virtual ~cUnknownOVState473E00();

    /* 0x9C */ char Unknown9C[0x4];
    /* 0xA0 */ int Unknown0A0;
};

class cUnknownOVState473D28 : public cOVState {
public:
    cUnknownOVState473D28(cUIEngine* engine, tOVStateEnum id);
    virtual ~cUnknownOVState473D28();

    /* 0x9C */ char Unknown9C[0x4];
    /* 0xA0 */ int Unknown0A0;
};

#endif /* FE_OVSTATEHUD_H */
