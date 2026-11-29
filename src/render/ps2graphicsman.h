//Known file in project
#ifndef RENDER_PS2GRAPHICSMAN_H
#define RENDER_PS2GRAPHICSMAN_H

#include "common.h"
#include "render/graphicsman.h"

class cPS2TexMan;

// One display mode: the name comes first. Size 0xA4 (PSP type name; the PS2 layout isn't known).
struct tDisplayMode {
    /* 0x00 */ char Name[0x88];
    /* 0x88 */ char Unknown88[0x1C];
};

// One entry of the viewport stack. Size 0x230; only the perspective values are known.
struct tUnknownPS2Viewport {
    /* 0x000 */ char Unknown000[0x10];
    /* 0x010 */ float NearZ;
    /* 0x014 */ float FarZ;
    /* 0x018 */ float FOV;
    /* 0x01C */ char Unknown01C[0x214];
};

// The PS2 graphics manager. Only what decompiled code uses is declared.
class cPS2GraphicsMan {
public:
    cPS2GraphicsMan(); // cGraphicsMan::construct allocates it (0x75E0 bytes, tag "PS2GraphicsMan")
    void PageFlip(bool flag);
    int GS_ID();
    int GS_Revision();
    int WaitVSync();
    // Unnamed: does the actual page flip; PageFlip passes true as the second argument.
    void func_00382AF0(bool flag, bool unknownFlag);
    int GetCurrentField(); // the field being displayed (the GS status register's FIELD bit)
    // Names from the PSP build, placed by the retail vtable (0x00493260); see the .cpp.
    const char* GetDisplayModeName(int mode);
    void SetTVDisplayFormat(const tTVDisplayFormat& format);
    float GetViewportFOV();
    void GetViewportPerspective(float& fov, float& nearZ, float& farZ);
    // Inline names from the July 17 prototype.
    void SetScreenBrightness(float brightness);
    float GetScreenBrightness();
    // Unnamed; see docs/unnamed_symbols.md.
    void func_0037C808();
    int func_003826E0();
    bool func_00382730();
    void func_00382740();
    void func_00382760();
    void func_003866E0(int arg0, int arg1);
    void func_00386CF0();

    // The object is 0x75E0 bytes.
    /* 0x0000 */ char Unknown0000[0x10DC];
    /* 0x10DC */ int CurrentViewport;
    /* 0x10E0 */ char Unknown10E0[0x814];
    /* 0x18F4 */ cPS2TexMan* mpTexMan; // inferred from the bxps2tex calls on it
    /* 0x18F8 */ int TextureUsed[2000];
    /* 0x3838 */ int TextureUsedSaved[2000];
    /* 0x5778 */ char Unknown5778[0x254];
    /* 0x59CC */ tDisplayMode* DisplayModes;
    /* 0x59D0 */ char Unknown59D0[0x28];
    /* 0x59F8 */ unsigned int ScreenFade; // 128 is black, 0 full brightness
    /* 0x59FC */ char Unknown59FC[0x14];
    /* 0x5A10 */ int Unknown5A10;
    /* 0x5A14 */ char Unknown5A14[0x78];
    /* 0x5A8C */ int Unknown5A8C;
    /* 0x5A90 */ int Unknown5A90[2];
    /* 0x5A98 */ char Unknown5A98[0x10FC];
    /* 0x6B94 */ tTVDisplayFormat mTVDisplayFormat;
    /* 0x6BA8 */ char Unknown6BA8[0x164];
    /* 0x6D0C */ int Unknown6D0C;
    /* 0x6D10 */ int Unknown6D10;
    /* 0x6D14 */ char Unknown6D14[0xC];
    /* 0x6D20 */ tUnknownPS2Viewport Viewports[4];
    /* 0x75E0 */ char Unknown75E0[0x0];
};

// Writes GS line primitives into a packet. Only what decompiled code uses is declared.
class cLineBuilder {
public:
    cLineBuilder(unsigned long*& packet);

    /* 0x00 */ unsigned long** mppPacket;
    /* 0x04 */ unsigned long* mpUncached; // the packet pointer in the uncached-accelerated segment
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Unknown0C;
};

#endif /* RENDER_PS2GRAPHICSMAN_H */
