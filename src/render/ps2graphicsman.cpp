#include "common.h"
#include "render/ps2graphicsman.h"
#include "render/ps2gridmesh.h"
#include "render/irradiance.h"
#include "world/chunkresolve.h"
#include "eamath.h"
#include "realmem.h"
#include "bx/memman.h"
#include "eekernel.h"
#include "render/bxps2tex.h"
#include "visualfx/transitionman.h"

#ifdef SKIP_ASM
void func_00369FF0();
#endif

INCLUDE_ASM("render/ps2graphicsman", SetDisplayMode__15cPS2GraphicsManiiiiii);
#ifdef SKIP_ASM
// Switches to the mode with these properties, if there is one.
bool cPS2GraphicsMan::SetDisplayMode(int unknown1, int unknown2, int unknown3, int unknown4, int unknown5,
                                     int unknown6)
{
    int mode = GetDisplayMode(unknown1, unknown2, unknown3, unknown4, unknown5, unknown6);
    if (mode >= 0) {
        return SetDisplayMode(mode);
    }
    return false;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetDisplayMode__15cPS2GraphicsMani);
#ifdef SKIP_ASM
// 79%: the two 0x9C flags compile to compares, not conditional moves (see docs/problematic_functions.md).
bool cPS2GraphicsMan::SetDisplayMode(int mode)
{
    if (CurrentDisplayMode != mode) {
        tDisplayMode& m = DisplayModes[mode];
        func_0037BD98(m.Unknown80, m.Unknown84, m.Unknown88, m.Unknown8C, m.Unknown90, m.Unknown94, m.Unknown98, 0,
                      m.Unknown9C ? true : false, m.Unknown9C ? false : true, m.UnknownA0);
        CurrentDisplayMode = mode;
    }
    return true;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetDisplayModeName__15cPS2GraphicsMani);
#ifdef SKIP_ASM
const char* cPS2GraphicsMan::GetDisplayModeName(int mode)
{
    return DisplayModes[mode].Name;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetDTV__15cPS2GraphicsManb);
#ifdef SKIP_ASM
// 512x448 with 24-bit colour, a 32-bit z buffer and the given TV mode.
void cPS2GraphicsMan::SetDTV(bool dtv)
{
    SetDisplayMode(512, 448, 24, 32, 24, dtv);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_003765B8);

INCLUDE_ASM("render/ps2graphicsman", func_00376768);

INCLUDE_ASM("render/ps2graphicsman", func_00376938);

INCLUDE_ASM("render/ps2graphicsman", func_00376A70);

INCLUDE_ASM("render/ps2graphicsman", GetViewportWindow__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// The current viewport's window, in whole pixels.
tRect cPS2GraphicsMan::GetViewportWindow()
{
    tRect& window = Viewports[CurrentViewport].Window;
    return tRect((int)window.X, (int)window.Y, (int)window.W, (int)window.H);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetViewportFOV__15cPS2GraphicsMan);
#ifdef SKIP_ASM
float cPS2GraphicsMan::GetViewportFOV()
{
    return Viewports[CurrentViewport].FOV;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetViewportPerspective__15cPS2GraphicsManRfN21);
#ifdef SKIP_ASM
void cPS2GraphicsMan::GetViewportPerspective(float& fov, float& nearZ, float& farZ)
{
    tUnknownPS2Viewport* viewport = &Viewports[CurrentViewport];
    fov = viewport->FOV;
    nearZ = viewport->NearZ;
    farZ = viewport->FarZ;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_00376C58);

INCLUDE_ASM("render/ps2graphicsman", func_00377278);

INCLUDE_ASM("render/ps2graphicsman", func_00377458);

INCLUDE_ASM("render/ps2graphicsman", SetTVDisplayFormat__15cPS2GraphicsMan15GMDisplayFormat);
#ifdef SKIP_ASM
// 88.8%: the float stores come out in another order (see docs/problematic_functions.md).
void cPS2GraphicsMan::SetTVDisplayFormat(GMDisplayFormat format)
{
    mTVDisplayFormat.mDisplayFormat = format;
    switch (format) {
    case GM_FULLSCREEN:
        mTVDisplayFormat.mfTVYOffset = 0.0f;
        mTVDisplayFormat.mfYAspectAdjust = 1.0f;
        mTVDisplayFormat.mfTVYScale = 1.0f;
        mTVDisplayFormat.mfXAspectAdjust = 1.0f;
        break;
    case GM_WIDESCREEN:
        mTVDisplayFormat.mfYAspectAdjust = 0.75f;
        mTVDisplayFormat.mfTVYOffset = 0.125f;
        mTVDisplayFormat.mfTVYScale = 0.75f;
        mTVDisplayFormat.mfXAspectAdjust = 0.75f;
        break;
    case GM_ANIMORPHIC:
        mTVDisplayFormat.mfYAspectAdjust = 1.0f;
        mTVDisplayFormat.mfXAspectAdjust = 0.75f;
        mTVDisplayFormat.mfTVYOffset = 0.0f;
        mTVDisplayFormat.mfTVYScale = 1.0f;
        break;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetTVDisplayFormat__15cPS2GraphicsManRC16tTVDisplayFormat);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetTVDisplayFormat(const tTVDisplayFormat& format)
{
    mTVDisplayFormat = format;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_00377A10);

INCLUDE_ASM("render/ps2graphicsman", func_00377CF0);

INCLUDE_ASM("render/ps2graphicsman", func_003781A0);

INCLUDE_ASM("render/ps2graphicsman", func_00378808);

INCLUDE_ASM("render/ps2graphicsman", func_00379028);

INCLUDE_ASM("render/ps2graphicsman", func_00379860);

INCLUDE_ASM("render/ps2graphicsman", func_00379BD0);

INCLUDE_ASM("render/ps2graphicsman", func_0037A260);

INCLUDE_ASM("render/ps2graphicsman", func_0037A430);

INCLUDE_ASM("render/ps2graphicsman", CreateGridMesh__15cPS2GraphicsManiii);
#ifdef SKIP_ASM
// With flag 0x40000000 a mesh that didn't set itself up is deleted and none is returned.
cGridMesh* cPS2GraphicsMan::CreateGridMesh(int width, int height, int flags)
{
    cPS2GridMesh* mesh = new ("cPS2GridMesh", flags, 0) cPS2GridMesh(width, height, this, flags);
    if (flags & 0x40000000) {
        if (!mesh) {
            return 0;
        }
        if (!mesh->IsOk()) {
            delete mesh;
            return 0;
        }
    }
    return mesh;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_0037A610);

INCLUDE_ASM("render/ps2graphicsman", func_0037B548);

INCLUDE_ASM("render/ps2graphicsman", func_0037BA50);

INCLUDE_ASM("render/ps2graphicsman", func_0037BB10);

INCLUDE_ASM("render/ps2graphicsman", func_0037BC40);

INCLUDE_ASM("render/ps2graphicsman", func_0037BD38__15cPS2GraphicsManii);
#ifdef SKIP_ASM
// GS formats: 32-, 24-bit and 16S colour go with a 32-, 24-bit or 16S z buffer, 16-bit colour with a 16-bit one.
bool cPS2GraphicsMan::func_0037BD38(int frameFormat, int zFormat)
{
    switch (frameFormat) {
    case 0x00:
    case 0x01:
    case 0x0A:
    case 0x30:
    case 0x31:
    case 0x3A:
        if (zFormat == 0x30 || zFormat == 0x31 || zFormat == 0x3A) {
            return true;
        }
        break;
    case 0x02:
    case 0x32:
        if (zFormat == 0x32) {
            return true;
        }
        break;
    }
    return false;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_0037BD98__15cPS2GraphicsManiiiiiiiibT9i);

INCLUDE_ASM("render/ps2graphicsman", func_0037C198);

INCLUDE_ASM("render/ps2graphicsman", func_0037C570__15cPS2GraphicsManRC4tRGB);
#ifdef SKIP_ASM
// Each channel clamped to 0..1, 128 being 1.0.
void cPS2GraphicsMan::func_0037C570(const tRGB& colour)
{
    Unknown59EC[0] = (unsigned int)(bracket(0.0f, colour.R, 1.0f) * 128.0f);
    Unknown59EC[1] = (unsigned int)(bracket(0.0f, colour.G, 1.0f) * 128.0f);
    Unknown59EC[2] = (unsigned int)(bracket(0.0f, colour.B, 1.0f) * 128.0f);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_0037C638__15cPS2GraphicsMan);
#ifdef SKIP_ASM
tRGB cPS2GraphicsMan::func_0037C638()
{
    float colour[3];
    colour[0] = Unknown59EC[0] * (1.0f / 128.0f);
    colour[1] = Unknown59EC[1] * (1.0f / 128.0f);
    colour[2] = Unknown59EC[2] * (1.0f / 128.0f);
    return tRGB(colour[0], colour[1], colour[2]);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetScreenBrightness__15cPS2GraphicsManf);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetScreenBrightness(float brightness)
{
    float level = 0.0f;
    float full = 1.0f;
    if (brightness >= 0.0f) {
        level = EA::Math::fMin(brightness, full);
    }
    ScreenFade = static_cast<unsigned int>((full - level) * 128.0f);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetScreenBrightness__15cPS2GraphicsMan);
#ifdef SKIP_ASM
float cPS2GraphicsMan::GetScreenBrightness()
{
    return 1.0f - static_cast<float>(ScreenFade) * (1.0f / 128.0f);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", InitTextures__15cPS2GraphicsMani);
#ifdef SKIP_ASM
// Clears the saved texture-use table and sets the texture memory type.
void cPS2GraphicsMan::InitTextures(int memType)
{
    MEM_fill(TextureUsedSaved, 0, sizeof(TextureUsedSaved));
    mpTexMan->func_00366FE0(memType);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_0037C808__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::func_0037C808()
{
    MEM_copy(TextureUsed, TextureUsedSaved, sizeof(TextureUsed));
}
#endif

INCLUDE_ASM("render/ps2graphicsman", PlatformPurgeTextures__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// Removes every texture in use.
void cPS2GraphicsMan::PlatformPurgeTextures()
{
    for (int i = 0; i < 2000; i++) {
        if (TextureUsed[i]) {
            RemoveTexture(i);
        }
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetTextureMemType__15cPS2GraphicsMani);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetTextureMemType(int memType)
{
    mpTexMan->func_00366FE0(memType);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_0037C8C0);

INCLUDE_ASM("render/ps2graphicsman", AddTexture__15cPS2GraphicsManPCcT1UiUiUiiiT114eGMTexLockTypebi);
#ifdef SKIP_ASM
int cPS2GraphicsMan::AddTexture(const char* data, const char* name, unsigned int width, unsigned int height,
                                unsigned int unknown, int texelFormat, int clutFormat, const char* clut,
                                eGMTexLockType lockType, bool flag, int index)
{
    int id = mpTexMan->AddTexture(data, name, width, height, unknown, static_cast<eGMTexelFormat>(texelFormat),
                                  static_cast<eGMClutFormat>(clutFormat), clut, lockType, flag, index);
    TextureUsedSaved[id] = 1;
    return id;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", RemoveTexture__15cPS2GraphicsMani);
#ifdef SKIP_ASM
void cPS2GraphicsMan::RemoveTexture(int textureId)
{
    mpTexMan->func_00367BC0(textureId);
    TextureUsed[textureId] = 0;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", IsValidTexture__15cPS2GraphicsMani);
#ifdef SKIP_ASM
bool cPS2GraphicsMan::IsValidTexture(int textureId)
{
    return mpTexMan->IsValidTexture(textureId);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_0037CBC8);

INCLUDE_ASM("render/ps2graphicsman", CreateScreenGrabTexture__15cPS2GraphicsManR17tScreenGrabHandleUiUi);
#ifdef SKIP_ASM
void cPS2GraphicsMan::CreateScreenGrabTexture(tScreenGrabHandle& handle, unsigned int width, unsigned int height)
{
    handle.mTextureId = AddLockedFrameTexture(width, height, 0);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", RemoveScreenGrabTexture__15cPS2GraphicsManR17tScreenGrabHandle);
#ifdef SKIP_ASM
void cPS2GraphicsMan::RemoveScreenGrabTexture(tScreenGrabHandle& handle)
{
    if (handle.mTextureId != -1) {
        mpTexMan->func_00367B60(handle.mTextureId);
        RemoveTexture(handle.mTextureId);
        handle.mTextureId = -1;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_0037CC98);

INCLUDE_ASM("render/ps2graphicsman", func_0037D090__15cPS2GraphicsManiiiii);
#ifdef SKIP_ASM
void cPS2GraphicsMan::func_0037D090(int textureId, int mmin, int mmag, int l, int k)
{
    mpTexMan->func_00369130(textureId, mmin, mmag, l, k);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_0037D0B0);

INCLUDE_ASM("render/ps2graphicsman", SetNewTextureData__15cPS2GraphicsManiPCcUiUiUiiiT2b);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetNewTextureData(int textureId, const char* data, unsigned int width, unsigned int height,
                                        unsigned int depth, int texelFormat, int clutFormat, const char* clut,
                                        bool copy)
{
    mpTexMan->SetNewTextureData(textureId, data, width, height, depth, static_cast<eGMTexelFormat>(texelFormat),
                                static_cast<eGMClutFormat>(clutFormat), clut, copy);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_0037D348);

INCLUDE_ASM("render/ps2graphicsman", func_0037D450);

INCLUDE_ASM("render/ps2graphicsman", func_0037D668);

INCLUDE_ASM("render/ps2graphicsman", AddLockedFrameTexture__15cPS2GraphicsManiii);
#ifdef SKIP_ASM
int cPS2GraphicsMan::AddLockedFrameTexture(int width, int height, int texelFormat)
{
    return mpTexMan->AddLockedFrameTexture(width, height, static_cast<eGMTexelFormat>(texelFormat));
}
#endif

INCLUDE_ASM("render/ps2graphicsman", AddProjectiveTexture__15cPS2GraphicsManRC8t4VectorRC8t4MatrixT2fi);
#ifdef SKIP_ASM
void cPS2GraphicsMan::AddProjectiveTexture(const t4Vector& position, const t4Matrix& matrix1,
                                           const t4Matrix& matrix2, float value, int textureId)
{
    ProjTextures[NumProjTextures].Position = position;
    ProjTextures[NumProjTextures].Matrix1 = matrix1;
    ProjTextures[NumProjTextures].Matrix2 = matrix2;
    ProjTextures[NumProjTextures].Value = value;
    ProjTextures[NumProjTextures].TextureId = textureId;
    NumProjTextures++;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_0037D800);

INCLUDE_ASM("render/ps2graphicsman", GetTextureWidth__15cPS2GraphicsMani);
#ifdef SKIP_ASM
unsigned int cPS2GraphicsMan::GetTextureWidth(int textureId)
{
    return 1 << mpTexMan->TexSlots[textureId].Info->mTex0.TW;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetTextureHeight__15cPS2GraphicsMani);
#ifdef SKIP_ASM
unsigned int cPS2GraphicsMan::GetTextureHeight(int textureId)
{
    return 1 << mpTexMan->TexSlots[textureId].Info->mTex0.TH;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_0037D968);

INCLUDE_ASM("render/ps2graphicsman", func_0037DBE8);

INCLUDE_ASM("render/ps2graphicsman", func_0037DD20);

INCLUDE_ASM("render/ps2graphicsman", func_0037DE88);

INCLUDE_ASM("render/ps2graphicsman", func_0037DEE0__15cPS2GraphicsManRC8t4Vector);
#ifdef SKIP_ASM
// Projects v by Unknown58A0, divides by w, then scales and offsets it to the screen.
t4Vector cPS2GraphicsMan::func_0037DEE0(const t4Vector& v)
{
    t4Vector result;
    asm volatile("lqc2 $vf10, %1\n"
        "lqc2 $vf1, 0x0(%2)\n"
        "lqc2 $vf2, 0x10(%2)\n"
        "lqc2 $vf3, 0x20(%2)\n"
        "lqc2 $vf4, 0x30(%2)\n"
        "lqc2 $vf5, %3\n"
        "lqc2 $vf6, %4\n"
        "vmulax.xyzw ACC, $vf1, $vf10x\n"
        "vmadday.xyzw ACC, $vf2, $vf10y\n"
        "vmaddaz.xyzw ACC, $vf3, $vf10z\n"
        "vmaddw.xyzw $vf11, $vf4, $vf10w\n"
        "vdiv Q, $vf0w, $vf11w\n"
        "vwaitq\n"
        "vmulq.xyzw $vf12, $vf11, Q\n"
        "vmula.xyzw ACC, $vf5, $vf12\n"
        "vmaddw.xyzw $vf13, $vf6, $vf0w\n"
        "sqc2 $vf13, %0"
        : "=m"(result)
        : "m"(v), "r"(&Unknown58A0), "m"(Unknown58E0), "m"(Unknown58F0));
    return result;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_0037DF40__15cPS2GraphicsManRC8t4Vector);
#ifdef SKIP_ASM
// v transformed by Unknown58A0, before the divide.
t4Vector cPS2GraphicsMan::func_0037DF40(const t4Vector& v)
{
    t4Vector result;
    asm volatile("lqc2 $vf10, %1\n"
        "lqc2 $vf1, 0x0(%2)\n"
        "lqc2 $vf2, 0x10(%2)\n"
        "lqc2 $vf3, 0x20(%2)\n"
        "lqc2 $vf4, 0x30(%2)\n"
        "vmulax.xyzw ACC, $vf1, $vf10x\n"
        "vmadday.xyzw ACC, $vf2, $vf10y\n"
        "vmaddaz.xyzw ACC, $vf3, $vf10z\n"
        "vmaddw.xyzw $vf11, $vf4, $vf10w\n"
        "sqc2 $vf11, %0"
        : "=m"(result)
        : "m"(v), "r"(&Unknown58A0));
    return result;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_0037DF88__15cPS2GraphicsManRC8t4VectorT1);
#ifdef SKIP_ASM
// Bit i is set when the box isn't clipped away by projected texture i's matrix.
unsigned int cPS2GraphicsMan::func_0037DF88(const t4Vector& min, const t4Vector& max)
{
    unsigned int mask = 0;
    for (unsigned int i = 0; i < NumProjTextures; i++) {
        if (ClipBoundBox(min, max, ProjTextures[i].Matrix1) != 1) {
            mask |= 1 << i;
        }
    }
    return mask;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_0037E040);

INCLUDE_ASM("render/ps2graphicsman", func_0037E098);

INCLUDE_ASM("render/ps2graphicsman", func_0037E120);

INCLUDE_ASM("render/ps2graphicsman", func_0037E238);

INCLUDE_ASM("render/ps2graphicsman", func_00380380);

INCLUDE_ASM("render/ps2graphicsman", func_00380518);

INCLUDE_ASM("render/ps2graphicsman", func_003807A0);

INCLUDE_ASM("render/ps2graphicsman", func_00380CE0);

INCLUDE_ASM("render/ps2graphicsman", func_00381310);

INCLUDE_ASM("render/ps2graphicsman", func_003816F0);

INCLUDE_ASM("render/ps2graphicsman", func_00381AD0);

INCLUDE_ASM("render/ps2graphicsman", func_00381F10);

INCLUDE_ASM("render/ps2graphicsman", func_00382170);

INCLUDE_ASM("render/ps2graphicsman", func_003825C0__FiPvT1);
#ifdef SKIP_ASM
int func_003825C0(int cause, void* arg, void* addr)
{
    if (cause != 2) {
        asm volatile("break 0");
    }
    static_cast<cPS2GraphicsMan*>(arg)->func_003825F8();
    asm volatile("sync\n"
                 "ei");
    return 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_003825F8__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// Counts GS interrupts; in state 4, once Unknown5AB8 have passed, moves to state 5 and signals the semaphore.
void cPS2GraphicsMan::func_003825F8()
{
    Unknown5ABC++;
    if (Unknown5A8C == 4 && Unknown5ABC >= Unknown5AB8) {
        Unknown5A8C = 5;
        Unknown5ABC = 0;
        iSignalSema(SemaId);
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_00382650__FiPvT1);
#ifdef SKIP_ASM
int func_00382650(int channel, void* arg, void* addr)
{
    if (channel != 1) {
        asm volatile("break 0");
    }
    static_cast<cPS2GraphicsMan*>(arg)->func_00382688();
    asm volatile("sync\n"
                 "ei");
    return 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_00382688__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// State 1 moves to 2 and signals the semaphore; state 3 moves to 4.
void cPS2GraphicsMan::func_00382688()
{
    if (Unknown5A8C == 1) {
        Unknown5A8C = 2;
        iSignalSema(SemaId);
    } else if (Unknown5A8C == 3) {
        Unknown5A8C = 4;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_003826E0__15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::func_003826E0()
{
    // volatile is a matching device (retail reads the entry again for each test); interrupt handlers change it.
    volatile int* state = Unknown5A90;
    state += Unknown5A10;
    if (*state == 0 || *state == 1) {
        if (*state == 0) {
            *state = 1;
        }
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_00382730__15cPS2GraphicsMan);
#ifdef SKIP_ASM
bool cPS2GraphicsMan::func_00382730()
{
    return Unknown5A8C == 0;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_00382740__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::func_00382740()
{
    func_00382760();
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_00382760__15cPS2GraphicsMan);

INCLUDE_ASM("render/ps2graphicsman", func_00382AF0__15cPS2GraphicsManbT1);

INCLUDE_ASM("render/ps2graphicsman", func_00383770__15cPS2GraphicsManiiiii);
#ifdef SKIP_ASM
bool cPS2GraphicsMan::func_00383770(int unknown1, int unknown2, int unknown3, int unknown4, int unknown5)
{
    FlushCache(0);
    func_00383808(unknown5, Unknown5A84 << 5, unknown3, unknown4, Unknown5A30, Unknown5A3C, unknown1, unknown2);
    return true;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_00383808__15cPS2GraphicsManiiiiiiii);

INCLUDE_ASM("render/ps2graphicsman", func_00383A10);

INCLUDE_ASM("render/ps2graphicsman", __12cLineBuilderRPUl);
#ifdef SKIP_ASM
cLineBuilder::cLineBuilder(unsigned long*& packet)
{
    mppPacket = &packet;
    mpUncached = (unsigned long*)((unsigned int)packet | 0x30000000);
    Unknown08 = 0;
    Unknown0C = 0;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_00384DC0__12cLineBuilder);
#ifdef SKIP_ASM
// Pads the packet to a quadword and writes the open strip's tags (its vertex count in the GIF tag).
void cLineBuilder::func_00384DC0()
{
    if (Unknown10 & 1) {
        *mpUncached++ = 0;
    }
    Unknown0C[0] = (unsigned long)0x14000000 << 32 | 1;
    Unknown0C[1] = 0;
    Unknown0C[2] = 0x4A;
    Unknown0C[3] = 0;
    Unknown0C[4] = Unknown10 | 0x8000 | (unsigned long)0xD000 << 46;
    Unknown0C[5] = 0x521;
    Unknown0C += 6;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_00384E50);

INCLUDE_ASM("render/ps2graphicsman", func_00384FD0__12cLineBuilderRC18tUnknownLineVertexRC8t4Vector);
#ifdef SKIP_ASM
// RGBAQ, ST and XYZ for one vertex (pos.w is Q).
// 81.6%: S reaches the packet through mfc1, not the stack (see docs/problematic_functions.md).
void cLineBuilder::func_00384FD0(const tUnknownLineVertex& vertex, const t4Vector& pos)
{
    mpUncached[0] = vertex.R | (unsigned long)vertex.G << 8 | (unsigned long)vertex.B << 16 |
                    (unsigned long)vertex.A << 24 | (unsigned long)*(const int*)&pos.w << 32;
    union {
        float f;
        unsigned int i;
    } t;
    float s = vertex.U * pos.w;
    t.f = vertex.V * pos.w;
    mpUncached[1] = *(unsigned int*)&s | (unsigned long)t.i << 32;
    mpUncached[2] = (int)pos.x | (unsigned long)(int)pos.y << 16 | (unsigned long)(int)(pos.z * pos.w) << 32;
    mpUncached += 3;
    Unknown10++;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_003850A8__12cLineBuilderRC18tUnknownLineVertexRC8t4Vector);
#ifdef SKIP_ASM
void cLineBuilder::func_003850A8(const tUnknownLineVertex& vertex, const t4Vector& pos)
{
    if (Unknown08 == 0) {
        Unknown08 = mpUncached;
        mpUncached += 4;
    } else if (Unknown0C != 0) {
        func_00384DC0();
    }
    Unknown0C = mpUncached;
    mpUncached += 6;
    Unknown10 = 0;
    func_00384FD0(vertex, pos);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", __12cPS2GridMeshiiP15cPS2GraphicsMani);

INCLUDE_ASM("render/ps2graphicsman", _$_9cGridMesh);
#ifdef SKIP_ASM
cGridMesh::~cGridMesh()
{
}
#endif

INCLUDE_ASM("render/ps2graphicsman", _$_12cPS2GridMesh);
#ifdef SKIP_ASM
cPS2GridMesh::~cPS2GridMesh()
{
    delete[] Unknown19C;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_003852E8);

INCLUDE_ASM("render/ps2graphicsman", func_00385410);

INCLUDE_ASM("render/ps2graphicsman", func_00385530);

INCLUDE_ASM("render/ps2graphicsman", func_003856B8);

INCLUDE_ASM("render/ps2graphicsman", func_00385A38__12cPS2GridMeshPsiRC8t3Vector);
#ifdef SKIP_ASM
// 97.7%: register choice only (see docs/problematic_functions.md).
void cPS2GridMesh::func_00385A38(short* verts, int index, const t3Vector& pos)
{
    t3Vector p(pos.x * PackScale, pos.y * PackScale, pos.z * PackScale);
    short* v = &verts[index + index * 2];
    v[2] = (int)p.z;
    v[0] = (int)p.x;
    v[1] = (int)p.y;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_00385AA0);

INCLUDE_ASM("render/ps2graphicsman", func_00385BA0__12cPS2GridMeshPsiRC8t2Vector);
#ifdef SKIP_ASM
void cPS2GridMesh::func_00385BA0(short* uvs, int index, const t2Vector& uv)
{
    uvs[index * 2 + 0] = (int)(uv.x * 4096.0f);
    uvs[index * 2 + 1] = (int)(uv.y * 4096.0f);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_00385BE0);

INCLUDE_ASM("render/ps2graphicsman", func_00385C10);

INCLUDE_ASM("render/ps2graphicsman", func_00385EB0);

INCLUDE_ASM("render/ps2graphicsman", func_00386128);

INCLUDE_ASM("render/ps2graphicsman", func_003865D8);

INCLUDE_ASM("render/ps2graphicsman", func_003865E8);

INCLUDE_ASM("render/ps2graphicsman", func_00386640);

INCLUDE_ASM("render/ps2graphicsman", func_00386688);

INCLUDE_ASM("render/ps2graphicsman", func_003866E0__15cPS2GraphicsManii);
#ifdef SKIP_ASM
void cPS2GraphicsMan::func_003866E0(int arg0, int arg1)
{
    Unknown6D0C = arg0;
    Unknown6D10 = arg1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_003866F0);

INCLUDE_ASM("render/ps2graphicsman", func_00386BD0);

INCLUDE_ASM("render/ps2graphicsman", func_00386CF0__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::func_00386CF0()
{
    func_00369FF0();
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_00386D10__15cPS2GraphicsManPC13tUnknownStripiiibff);
#ifdef SKIP_ASM
// Draws each strip of 2 or more vertices with the same two values.
void cPS2GraphicsMan::func_00386D10(const tUnknownStrip* strips, int numStrips, int unknown1, int unknown2,
                                    bool unknown3, float unknown4, float unknown5)
{
    for (; numStrips > 0; numStrips--, strips++) {
        if (strips->NumVerts >= 2) {
            func_00387EC0(strips->Unknown00, strips->Unknown04, strips->NumVerts, unknown1, unknown2, unknown3, unknown4,
                          unknown5);
        }
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_00386DD0__15cPS2GraphicsManPC13tUnknownStripiiib);
#ifdef SKIP_ASM
// Draws each strip of 2 or more vertices with its own two values.
void cPS2GraphicsMan::func_00386DD0(const tUnknownStrip* strips, int numStrips, int unknown1, int unknown2,
                                    bool unknown3)
{
    for (; numStrips > 0; numStrips--, strips++) {
        if (strips->NumVerts >= 2) {
            func_00387EC0(strips->Unknown00, strips->Unknown04, strips->NumVerts, unknown1, unknown2, unknown3,
                          strips->Unknown0C, strips->Unknown10);
        }
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_00386E78);

INCLUDE_ASM("render/ps2graphicsman", func_00387EC0__15cPS2GraphicsManPCvT1iiibff);

INCLUDE_ASM("render/ps2graphicsman", func_003883B8);

INCLUDE_ASM("render/ps2graphicsman", func_003885E0);

INCLUDE_ASM("render/ps2graphicsman", func_003889F0);

INCLUDE_ASM("render/ps2graphicsman", SetScreenClearColour__15cPS2GraphicsManRC4tRGB);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetScreenClearColour(const tRGB& colour)
{
    ScreenClearColour = (unsigned int)(colour.R * 255.0f) | (unsigned int)(colour.G * 255.0f) << 8 |
                        (unsigned int)(colour.B * 255.0f) << 16;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_00389118__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// Takes the GS interrupt and DMA channel 0 handlers out again.
void cPS2GraphicsMan::func_00389118()
{
    DisableIntc(2);
    RemoveIntcHandler(2, IntcHandlerId);
    DisableDmac(1);
    RemoveDmacHandler(0, DmacHandlerId);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_00389160);

INCLUDE_ASM("render/ps2graphicsman", Clear__11cIrradiance);
#ifdef SKIP_ASM
void cIrradiance::Clear()
{
    for (int i = 0; i < 10; i++) {
        Row(i).x = Row(i).y = Row(i).z = Row(i).w = 0.0f;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_00389290__11cIrradiancePCf);
#ifdef SKIP_ASM
// Component c of row k comes from values[3k + c]; row 2 is row 1 negated.
void cIrradiance::func_00389290(const float* values)
{
    for (int i = 0; i < 4; i++) {
        Data[0][i] = values[0];
        Data[1][i] = values[3];
        Data[2][i] = -values[3];
        Data[3][i] = values[6];
        Data[4][i] = values[9];
        Data[5][i] = values[12];
        Data[6][i] = values[15];
        Data[7][i] = values[18];
        Data[8][i] = values[21];
        Data[9][i] = values[24];
        values++;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_00389308__11cIrradianceffffRC8t3Vector);

INCLUDE_ASM("render/ps2graphicsman", func_00389520__11cIrradianceRC8t4VectorRC8t3Vector);
#ifdef SKIP_ASM
// Adds a full-strength light of colour from dir (cRider::SetRiderLights calls it once per light).
void cIrradiance::func_00389520(const t4Vector& dir, const t3Vector& colour)
{
    func_00389308(1.0f, dir.x, dir.y, dir.z, colour);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_00389558__11cIrradianceRC8t3Vector);
#ifdef SKIP_ASM
void cIrradiance::func_00389558(const t3Vector& colour)
{
    Row(0).x += colour.x;
    Row(0).y += colour.y;
    Row(0).z += colour.z;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_00389590__11cIrradianceRC11cIrradianceRC8t4Vectorf);
#ifdef SKIP_ASM
// Adds other, each row scaled by scale times the colour (its y, z, w and x scaling the rows' x, y, z and w).
void cIrradiance::func_00389590(const cIrradiance& other, const t4Vector& colour, float scale)
{
    float w = scale * colour.x;
    float x = scale * colour.y;
    float y = scale * colour.z;
    float z = scale * colour.w;
    for (int i = 0; i < 10; i++) {
        Row(i).x += other.Row(i).x * x;
        Row(i).y += other.Row(i).y * y;
        Row(i).z += other.Row(i).z * z;
        Row(i).w += other.Row(i).w * w;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_00389620__11cIrradianceRC11cIrradiancef);
#ifdef SKIP_ASM
void cIrradiance::func_00389620(const cIrradiance& other, float scale)
{
    const float* src = &other.Row(0).w;
    float* dst = &Row(0).w;
    for (int i = 0; i < 10; i++) {
        *dst += *src * scale;
        src += 4;
        dst += 4;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_00389660__11cIrradianceRC8t4Vector);
#ifdef SKIP_ASM
void cIrradiance::func_00389660(const t4Vector& colour)
{
    for (int i = 0; i < 10; i++) {
        Row(i).x *= colour.y;
        Row(i).y *= colour.z;
        Row(i).z *= colour.w;
        Row(i).w *= colour.x;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_003896C0__11cIrradianceRC8t4Vectorf);
#ifdef SKIP_ASM
void cIrradiance::func_003896C0(const t4Vector& colour, float scale)
{
    for (int i = 0; i < 10; i++) {
        Row(i).x = Row(i).x * scale * colour.y;
        Row(i).y = Row(i).y * scale * colour.z;
        Row(i).z = Row(i).z * scale * colour.w;
        Row(i).w = Row(i).w * scale * colour.x;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", __pl__FRC11cIrradianceT0);
#ifdef SKIP_ASM
cIrradiance operator+(const cIrradiance& a, const cIrradiance& b)
{
    cIrradiance result;
    for (int i = 0; i < 10; i++) {
        result.Row(i) = a.Row(i) + b.Row(i);
    }
    return result;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", __ml__FRC11cIrradiancef);
#ifdef SKIP_ASM
cIrradiance operator*(const cIrradiance& irradiance, float scale)
{
    cIrradiance result;
    for (int i = 0; i < 10; i++) {
        result.Row(i) = irradiance.Row(i) * scale;
    }
    return result;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", __ml__11cIrradiancef);
#ifdef SKIP_ASM
cIrradiance& cIrradiance::operator*(float scale)
{
    for (int i = 0; i < 10; i++) {
        Row(i) *= scale;
    }
    return *this;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_00389840);

INCLUDE_ASM("render/ps2graphicsman", func_00389C38__11cIrradiancePC8t4Vector);
#ifdef SKIP_ASM
// The default lighting set, plus the light at pos if there is one.
void cIrradiance::func_00389C38(const t4Vector* pos)
{
    Clear();
    if (cIrradianceDataBase::TheDataBase.mNumItem > 0) {
        func_00389590(cIrradianceDataBase::TheDataBase.Get(cIrradianceDataBase::mDefaultId), kv4White, 1.0f);
    }
    if (pos) {
        func_00389CB8(pos, 1.0f);
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_00389CB8__11cIrradiancePC8t4Vectorf);

INCLUDE_ASM("render/ps2graphicsman", func_0038A530__FRC8t3VectorR8t4VectorPC12tLightRecordPfN23);
#ifdef SKIP_ASM
// Also gives how much the light faces pos (minus the cosine with its direction).
bool func_0038A530(const t3Vector& pos, t4Vector& dir, const tLightRecord* light, float* dist, float* invDist,
                   float* facing)
{
    float len, inv;
    float dx = light->m_fvWorldPos.x - pos.x;
    float dy = light->m_fvWorldPos.y - pos.y;
    float dz = light->m_fvWorldPos.z - pos.z;
    float distSq = dx * dx + dy * dy + dz * dz;
    if (light->m_fMaxDistance * light->m_fMaxDistance < distSq) {
        return false;
    }
    if (distSq != 0.0f) {
        len = EA::Math::fSqrt(distSq);
        inv = 1.0f / len;
    } else {
        inv = 1.0f;
        len = inv;
    }
    dx *= inv;
    dy *= inv;
    dz *= inv;
    *facing = -(dx * light->m_fvDirection.x + dy * light->m_fvDirection.y + dz * light->m_fvDirection.z);
    *dist = len;
    *invDist = inv;
    dir.x = dx;
    dir.y = dy;
    dir.z = dz;
    dir.w = 1.0f;
    return true;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_0038A618__FRC8t3VectorR8t4VectorPC12tLightRecordPfT3);
#ifdef SKIP_ASM
// 99.4%: two loads come in the other order (see docs/problematic_functions.md).
bool func_0038A618(const t3Vector& pos, t4Vector& dir, const tLightRecord* light, float* dist, float* invDist)
{
    float dx = light->m_fvWorldPos.x - pos.x;
    float dy = light->m_fvWorldPos.y - pos.y;
    float dz = light->m_fvWorldPos.z - pos.z;
    float distSq = dx * dx + dy * dy + dz * dz;
    if (light->m_fMaxDistance * light->m_fMaxDistance < distSq) {
        return false;
    }
    float len = EA::Math::fSqrt(distSq);
    *dist = len;
    float inv = 1.0f / len;
    dx *= inv;
    dy *= inv;
    dz *= inv;
    *invDist = inv;
    dir.w = 1.0f;
    dir.x = dx;
    dir.y = dy;
    dir.z = dz;
    return true;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_0038A6A8);

