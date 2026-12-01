#ifndef FE_OVSTATEHUD_H
#define FE_OVSTATEHUD_H

#include "common.h"
#include "fe/ovstates.h"
#include "fe/ovstateeventresults.h"

struct tRect;

// A member of the HUD's per-rider data that has a constructor and destructor (retail 0x20EAA0 and 0x20EB08).
// Size 0x3C, vtable pointer at 0x38. The constructor lays it out for the 640x480 screen; the instance count
// and the shared "loaded" flag are file statics.
struct tUnknownHUDRiderPart {
    tUnknownHUDRiderPart();
    virtual ~tUnknownHUDRiderPart();
    // Unnamed (see docs/unnamed_symbols.md): sets the positions at 0x00-0x1C and the rect at 0x20 from the
    // two rects.
    void func_0020EC18(const tRect& rect, const tRect& area);

    /* 0x00 */ char Unknown00[0x38];
    // 0x38: vtable pointer
};
extern int D_004A2768; // set while the parts' icons and font are loaded; cleared with the last instance
extern int D_004A276C; // number of live tUnknownHUDRiderPart instances

// The single player heads-up display (PSP and July 17 name). Only what decompiled code uses is declared.
class cOVStateHUD1P : public cUIState {
public:
    // One rider on the HUD (PSP name; the PS2 layout differs from the PSP one). Size 0x8C.
    struct tHUDRiderInfo {
        /* 0x00 */ char Unknown00[0x8];
        /* 0x08 */ tUnknownHUDRiderPart Unknown08;
        /* 0x44 */ char Unknown44[0x48];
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

#endif /* FE_OVSTATEHUD_H */
