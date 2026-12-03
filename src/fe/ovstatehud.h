#ifndef FE_OVSTATEHUD_H
#define FE_OVSTATEHUD_H

#include "common.h"
#include "fe/ovstates.h"
#include "fe/ovstateeventresults.h"

#include "vector.h"
#include "argb.h"
#include "fe/textpictline.h"

struct tRect;
class cTextureElement;
class cFont;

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
        /* 0x00 */ int Unknown00; // the rider's index in cAI::Riders
        /* 0x04 */ char Unknown04[0x4];
        /* 0x08 */ tUnknownHUDRiderPart Unknown08;
        /* 0x44 */ char Unknown44[0x4];
        /* 0x48 */ float rankAnimFrame; // PSP name: renderRank animates the place while it is >= 0
        /* 0x4C */ float rankGlowFrame; // PSP name: renderRank draws the glow while it is >= 0
        /* 0x50 */ char Unknown50[0x4];
        /* 0x54 */ tARGB uberGlowColour; // PSP name
        /* 0x64 */ float uberGlowFrame;  // PSP name: renderUberChar draws the glow while it is >= 0
        /* 0x68 */ char Unknown68[0x14];
        /* 0x7C */ int Unknown7C; // added to the final score in renderFinishMessage
        /* 0x80 */ char Unknown80[0xC];
    };

    // One element's placement on the HUD (PSP name and layout, size 0x24).
    struct tHUDDef {
        void getColour(tARGB& colour) const;
        void getColour(t4Vector& colour) const;
        void getPos(t2Vector& pos) const;
        void getSize(t2Vector& size, cTextureElement* texture) const;
        void getScale(t2Vector& scale) const;

        /* 0x00 */ short px;
        /* 0x02 */ short py;
        /* 0x04 */ short sx;
        /* 0x06 */ short sy;
        /* 0x08 */ float xx;
        /* 0x0C */ float xy;
        /* 0x10 */ float a;
        /* 0x14 */ float r;
        /* 0x18 */ float g;
        /* 0x1C */ float b;
        /* 0x20 */ char pivotX;
        /* 0x21 */ char pivotY;
        /* 0x22 */ char layer;
        /* 0x23 */ char Unknown23;
    };

    // A vertical gauge's piece sizes (PSP name and layout).
    struct tBarConfig {
        /* 0x0 */ float partScale;
        /* 0x4 */ int numMidSegments;
    };

    cOVStateHUD1P();
    cOVStateHUD1P(cUIEngine* engine, int unknown);
    virtual ~cOVStateHUD1P();
    // The left edge of an element of the given width (July 17 name; retail takes int where July 17 has char,
    // as no sign extension is made). align is 0 for centred and positive
    // for right aligned; flags bit 0 mirrors the position, and bit 1 then keeps the alignment.
    float calcElemPosX(float x, float width, float scale, int align, int flags, bool unused);
    float calcElemPosY(float y, float height, float scale, int align);
    // Unnamed (see docs/unnamed_symbols.md): draws the glow texture as a pulsing nine-slice halo around a box.
    void func_0021E7E0(const tARGB& colour, t2Vector& pos, t2Vector& size, float phase, float sx, float sy,
                       float alphaMin, float alphaMax);
    // Unnamed: draws one column of the glow (rows of 36 and a stretched middle) at pos.
    void func_0021EA00(const tARGB& colour, t2Vector& pos, float width, float height, float u0, float v0, float u1,
                       float v1);
    // Both have PSP names (calcElemPos calls calcElemPosX and calcElemPosY; renderBitmap has the PSP signature).
    void calcElemPos(t2Vector& out, const t2Vector& pos, const t2Vector& size, const t2Vector& scale, int alignX,
                     int alignY, int flags);
    void renderBitmap(cTextureElement* texture, const t2Vector& pos, const t2Vector& size, const t2Vector& scale,
                      const tARGB& colour);
    // Unnamed: draws boost gauge set `set` as a bottom piece, numMidSegments middle pieces and a top piece, filled
    // from the bottom by fill (1.0 draws it all); rect, if given, receives the drawn area.
    void func_0021D1A0(float fill, float sx, float sy, const tHUDDef* defs, char element, int set,
                       const tBarConfig* bar, const tARGB& colour, int flags, tRect* rect);
    void renderFinishMessage(const tHUDDef* defs, tHUDRiderInfo* info, int flags, bool timeUp);
    // One letter of "UBERSUPER" (PSP name): letter idx in the HUD font, with kind 1 or 2 also its background, and
    // with kind 2 the element colours and the glow. scale is the letter's scale (overwritten with the font scale).
    void renderUberChar(const tHUDDef* defs, tHUDRiderInfo* info, int mode, int idx, t2Vector& scale,
                        const t2Vector& bkgdScale, int kind, int layer);
    // The rider's place (PSP name): the digit and its ordinal suffix, with "/ <number of riders>" under the suffix.
    void renderRank(const tHUDDef* defs, tHUDRiderInfo* info, int flags);
    // The wipeout recovery meter (PSP name): the square button icon, the capped bar and its fill, and with help the
    // RECOVER line. idx is the panel (its rider's controller mapping picks the icon) and the reflect flags.
    void renderWipeoutMeter(const tHUDDef* defs, const tBarConfig* bar, float fill, int idx, bool help, t2Vector& scale,
                            float alpha);
    // Draws an untextured quad of size times scale at pos in colour (PSP name and signature).
    void renderQuad(const t2Vector& pos, const t2Vector& size, const t2Vector& scale, const tARGB& colour);
    // Unnamed: draws count copies of the icon at defs[16] side by side, centred on pos or at the element place.
    void func_0021F338(const tHUDDef* defs, int count, int flags, const t2Vector* pos, const t2Vector* scaleMul,
                       float alpha);

    /* 0x048 */ tHUDRiderInfo mRiderInfo[2]; // PSP name (0x50 on the PSP)
    /* 0x160 */ char Unknown160[0x274];
    /* 0x3D4 */ int Unknown3D4; // cleared by the constructor
    /* 0x3D8 */ int Unknown3D8;
    /* 0x3DC */ char Unknown3DC[0x50];
    /* 0x42C */ cFont* mpHUDFont; // PSP name (PSP offset 0x3DC)
    /* 0x430 */ char Unknown430[0x14];
    /* 0x444 */ cTextureElement* mpNumWhite[6];   // PSP name: the place digits "nm1w".."nm6w"
    /* 0x45C */ cTextureElement* mpNumOrdinal[4]; // PSP name: "st", "nd", "rd", "th"
    /* 0x46C */ cTextureElement* mpNumSlash;      // PSP name
    /* 0x470 */ char Unknown470[0x4];
    /* 0x474 */ int Unknown474; // set to -1 by the ctor; the glow code stores it as the draw state texture id (the PSP has mRenderFlags at 0x374, a different member)
    /* 0x478 */ float Unknown478;
    /* 0x47C */ float Unknown47C;
    /* 0x480 */ float Unknown480; // glow texture UVs: 0x480 top, 0x484 left, 0x488 right, 0x48C bottom
    /* 0x484 */ float Unknown484;
    /* 0x488 */ float Unknown488;
    /* 0x48C */ float Unknown48C;
    /* 0x490 */ char Unknown490[0x4];
    // PSP name (PSP 0x444, 13 entries there; the PS2 has 26). Used so far: [0] the "ubercharbkgd" letter background,
    // [2] the "timeup" banner, [3], [8] the "fini" banner, [16] the wipeout bar cap, [17] the wipeout bar middle and
    // [18] / [19] the square button icon for controller mapping 0 / otherwise.
    /* 0x494 */ cTextureElement* mpGenTexElem[26];
    // The boost gauge textures: five sets (onCreateScreen looks them up as "<set> Top", "<set> Mid Stacker" and
    // "<set> Bottom"), each top, middle and bottom.
    /* 0x4FC */ cTextureElement* Unknown4FC[5][3];
    /* 0x538 */ char Unknown538[0x174];
    /* 0x6AC */ tTextPictLine mTextRecoverHelp;    // PSP name: "RECOVER = @square" (controller mapping 0)
    /* 0x7F8 */ tTextPictLine mTextRecoverHelpAlt; // PSP name: the same line for the other mapping
    /* 0x944 */ char Unknown944[0x354]; // size 0xC98 (cGame::load allocates it)
};

#endif /* FE_OVSTATEHUD_H */
