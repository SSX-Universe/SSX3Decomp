//Known file in project
#ifndef RENDER_PS2GRAPHICSMAN_H
#define RENDER_PS2GRAPHICSMAN_H

#include "common.h"
#include "render/graphicsman.h"
#include "util/menu.h"

class cPS2TexMan;
struct tLightRecord;

// One strip for func_00386D10/func_00386DD0 (no source name). Size 0x14.
struct tUnknownStrip {
    /* 0x00 */ const void* Unknown00;
    /* 0x04 */ const void* Unknown04;
    /* 0x08 */ int NumVerts; // strips with fewer than 2 are skipped
    /* 0x0C */ float Unknown0C;
    /* 0x10 */ float Unknown10;
};

// One display mode: the name comes first. Size 0xA4 (PSP type name; the PS2 layout isn't known).
struct tDisplayMode {
    /* 0x00 */ char Name[0x80];
    /* 0x80 */ int Unknown80;
    /* 0x84 */ int Unknown84;
    /* 0x88 */ int Unknown88; // width?
    /* 0x8C */ int Unknown8C; // height?
    /* 0x90 */ int Unknown90; // a colour depth code (24, 16 or 32 is asked for)
    /* 0x94 */ int Unknown94; // a z depth code, likewise
    /* 0x98 */ int Unknown98;
    /* 0x9C */ int Unknown9C;
    /* 0xA0 */ int UnknownA0;
};

// One entry of the viewport stack. Size 0x230; only the perspective values are known.
struct tUnknownPS2Viewport {
    /* 0x000 */ tRect Window;
    /* 0x010 */ float NearZ;
    /* 0x014 */ float FarZ;
    /* 0x018 */ float FOV;
    /* 0x01C */ char Unknown01C[0x214];
};

// One projected texture (cPS2GraphicsMan::GetProjTexInfo in the July 17 prototype returns these). Size 0xA0.
struct tUnknownProjTexInfo {
    /* 0x00 */ t4Vector Position;
    /* 0x10 */ t4Matrix Matrix1;
    /* 0x50 */ t4Matrix Matrix2;
    /* 0x90 */ float Value;
    /* 0x94 */ int TextureId;
    /* 0x98 */ char Unknown98[0x8];
};

// The PS2 graphics manager. Only what decompiled code uses is declared.
class cPS2GraphicsMan : public cGraphicsMan {
public:
    // Unnamed (see docs/unnamed_symbols.md): sets two texture settings and empties the extra texture list.
    void func_00369890(int unknown1, int unknown2);
    // Unnamed: copies count texture references into that list.
    void func_00369690(int count, const struct tTextureRef* refs);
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
    virtual bool SetDisplayMode(int mode); // slot 4
    virtual cGridMesh* CreateGridMesh(int width, int height, int flags);
    virtual void SetDTV(bool dtv);
    virtual void SetScreenClearColour(const tRGB& colour);
    virtual tRect GetViewportWindow();
    virtual void SetTVDisplayFormat(GMDisplayFormat format);
    virtual void AddProjectiveTexture(const t4Vector& position, const t4Matrix& matrix1, const t4Matrix& matrix2,
                                      float value, int textureId);
    // Texture slots (PSP names, placed by the vtable).
    virtual void InitTextures(int memType);
    virtual void SetTextureMemType(int memType);
    virtual int AddTexture(const char* data, const char* name, unsigned int width, unsigned int height,
                           unsigned int unknown, int texelFormat, int clutFormat, const char* clut,
                           eGMTexLockType lockType, bool flag, int index);
    virtual void SetNewTextureData(int textureId, const char* data, unsigned int width, unsigned int height,
                                   unsigned int depth, int texelFormat, int clutFormat, const char* clut, bool copy);
    virtual void RemoveTexture(int textureId);
    virtual bool IsValidTexture(int textureId);
    virtual int AddLockedFrameTexture(int width, int height, int texelFormat);
    virtual unsigned int GetTextureWidth(int textureId);
    virtual unsigned int GetTextureHeight(int textureId);
    virtual void CreateScreenGrabTexture(tScreenGrabHandle& handle, unsigned int width, unsigned int height);
    virtual void RemoveScreenGrabTexture(tScreenGrabHandle& handle);
    virtual void PlatformPurgeTextures();
    // cPS2GraphicsMan's own virtuals, slots 122 and 123: the PSP cPSPGraphicsMan also has a second
    // SetDisplayMode and GetDisplayMode. 123 finds the mode that has these properties (-1 if none).
    virtual bool SetDisplayMode(int unknown1, int unknown2, int unknown3, int unknown4, int unknown5, int unknown6);
    virtual int GetDisplayMode(int unknown1, int unknown2, int unknown3, int unknown4, int unknown5, int unknown6);
    // Unnamed; see docs/unnamed_symbols.md.
    void func_003825F8(); // the GS interrupt's work
    void func_00382688(); // the DMA channel 0 interrupt's work
    bool func_00383770(int unknown1, int unknown2, int unknown3, int unknown4, int unknown5); // flushes, then func_00383808
    void func_00383808(int unknown5, int unknown6, int unknown3, int unknown4, int unknown7, int unknown8, int unknown1,
                       int unknown2);
    void func_00386D10(const tUnknownStrip* strips, int numStrips, int unknown1, int unknown2, bool unknown3,
                       float unknown4, float unknown5);
    void func_00386DD0(const tUnknownStrip* strips, int numStrips, int unknown1, int unknown2, bool unknown3);
    void func_00387EC0(const void* unknown00, const void* unknown04, int numVerts, int unknown1, int unknown2,
                       bool unknown3, float unknown4, float unknown5); // draws one strip
    // Sets the display up from one mode's values.
    void func_0037BD98(int unknown80, int unknown84, int unknown88, int unknown8C, int unknown90, int unknown94,
                       int unknown98, int unknown1, bool unknown2, bool unknown3, int unknownA0);
    void func_00389118(); // removes the GS and DMA interrupt handlers (slot 119)
    bool func_0037BD38(int frameFormat, int zFormat); // whether a z buffer format suits a frame buffer format
    void func_0037C570(const tRGB& colour);
    tRGB func_0037C638();
    t4Vector func_0037DEE0(const t4Vector& v); // to screen coordinates
    t4Vector func_0037DF40(const t4Vector& v);
    unsigned int func_0037DF88(const t4Vector& min, const t4Vector& max); // the projected textures the box is in
    void func_0037D090(int textureId, int mmin, int mmag, int l, int k); // sets a texture's TEX1 filtering
    void func_0037C808();
    int func_003826E0();
    bool func_00382730();
    void func_00382740();
    void func_00382760();
    void func_003866E0(int arg0, int arg1);
    void func_00386CF0();

    // The object is 0x75E0 bytes.
    // cGraphicsMan is 0x10DC bytes, its vtable pointer at 0x10D8.
    /* 0x10DC */ int CurrentViewport;
    /* 0x10E0 */ char Unknown10E0[0x30C];
    /* 0x13EC */ int NumProjTextures; // GetNumProjTextures in the July 17 prototype
    /* 0x13F0 */ tUnknownProjTexInfo ProjTextures[8];
    /* 0x18F0 */ char Unknown18F0[0x4];
    /* 0x18F4 */ cPS2TexMan* mpTexMan; // inferred from the bxps2tex calls on it
    /* 0x18F8 */ int TextureUsed[2000];
    /* 0x3838 */ int TextureUsedSaved[2000];
    /* 0x5778 */ char Unknown5778[0x128];
    /* 0x58A0 */ t4Matrix Unknown58A0; // projects to the screen (func_0037DEE0, func_0037DF40)
    /* 0x58E0 */ t4Vector Unknown58E0; // screen scale
    /* 0x58F0 */ t4Vector Unknown58F0; // screen offset
    /* 0x5900 */ char Unknown5900[0xC4];
    /* 0x59C4 */ int NumDisplayModes;
    /* 0x59C8 */ int CurrentDisplayMode;
    /* 0x59CC */ tDisplayMode* DisplayModes;
    /* 0x59D0 */ char Unknown59D0[0x1C];
    /* 0x59EC */ unsigned int Unknown59EC[3]; // an RGB scale, 128 is 1.0 (func_0037C570/func_0037C638)
    /* 0x59F8 */ unsigned int ScreenFade; // 128 is black, 0 full brightness
    /* 0x59FC */ char Unknown59FC[0x14];
    /* 0x5A10 */ int Unknown5A10;
    /* 0x5A14 */ char Unknown5A14[0x1C];
    /* 0x5A30 */ int Unknown5A30;
    /* 0x5A34 */ char Unknown5A34[0x8];
    /* 0x5A3C */ int Unknown5A3C;
    /* 0x5A40 */ char Unknown5A40[0x44];
    /* 0x5A84 */ int Unknown5A84;
    /* 0x5A88 */ char Unknown5A88[0x4];
    /* 0x5A8C */ volatile int Unknown5A8C; // a state the interrupt handlers move on
    /* 0x5A90 */ int Unknown5A90[2];
    /* 0x5A98 */ char Unknown5A98[0x20];
    /* 0x5AB8 */ int Unknown5AB8; // GS interrupts to wait for while Unknown5A8C is 4
    /* 0x5ABC */ int Unknown5ABC; // GS interrupts counted so far
    /* 0x5AC0 */ int IntcHandlerId; // the GS interrupt handler
    /* 0x5AC4 */ int DmacHandlerId; // the DMA channel 0 handler
    /* 0x5AC8 */ int SemaId; // signalled from the interrupt handlers
    /* 0x5ACC */ char Unknown5ACC[0x1014];
    /* 0x6AE0 */ unsigned int ScreenClearColour; // 0xBBGGRR
    /* 0x6AE4 */ char Unknown6AE4[0xB0];
    /* 0x6B94 */ tTVDisplayFormat mTVDisplayFormat;
    /* 0x6BA8 */ char Unknown6BA8[0x164];
    /* 0x6D0C */ int Unknown6D0C;
    /* 0x6D10 */ int Unknown6D10;
    /* 0x6D14 */ char Unknown6D14[0xC];
    /* 0x6D20 */ tUnknownPS2Viewport Viewports[4];
    /* 0x75E0 */ char Unknown75E0[0x0];
};

// Writes GS line primitives into a packet. Only what decompiled code uses is declared.
// One line vertex as cLineBuilder reads it (no source name): texture coordinates and the colour bytes.
struct tUnknownLineVertex {
    /* 0x00 */ float U;
    /* 0x04 */ float V;
    /* 0x08 */ char Unknown08[0x8];
    /* 0x10 */ unsigned int R;
    /* 0x14 */ unsigned int G;
    /* 0x18 */ unsigned int B;
    /* 0x1C */ unsigned int A;
};

class cLineBuilder {
public:
    cLineBuilder(unsigned long*& packet);
    // Unnamed; see docs/unnamed_symbols.md.
    void func_00384DC0();                                                     // closes the open strip
    void func_00384FD0(const tUnknownLineVertex& vertex, const t4Vector& pos); // adds a vertex
    void func_003850A8(const tUnknownLineVertex& vertex, const t4Vector& pos); // starts a strip

    /* 0x00 */ unsigned long** mppPacket;
    /* 0x04 */ unsigned long* mpUncached; // the packet pointer in the uncached-accelerated segment
    /* 0x08 */ unsigned long* Unknown08;  // the packet's header, reserved by the first strip
    /* 0x0C */ unsigned long* Unknown0C;  // the open strip's tag
    /* 0x10 */ int Unknown10;             // the open strip's vertex count
};

// The GS (cause 2) and DMA channel 0 interrupt handlers; arg is the graphics manager (no source names).
int func_003825C0(int cause, void* arg, void* addr);
int func_00382650(int channel, void* arg, void* addr);
// The direction and distance from pos to a light, if pos is within the light's range (no source names).
bool func_0038A530(const t3Vector& pos, t4Vector& dir, const tLightRecord* light, float* dist, float* invDist,
                   float* facing);
bool func_0038A618(const t3Vector& pos, t4Vector& dir, const tLightRecord* light, float* dist, float* invDist);

#endif /* RENDER_PS2GRAPHICSMAN_H */
