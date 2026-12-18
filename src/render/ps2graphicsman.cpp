#include "common.h"
#include "render/dmautil.h"
#include "render/ps2graphicsman.h"
#include <stdio.h>
#include "render/ps2gridmesh.h"
#include "render/irradiance.h"
#include "render/mdfblendedmatrix.h"
#include "animation/mdfarchive.h"
#include "animation/animmodel.h"
#include <string.h>
#include "world/chunkresolve.h"
#include "eamath.h"
#include "render/vu0patch.h"
#include "render/font.h"
#include "ui/uivector.h"
#include "visualfx/boardwakefx.h"
#include "visualfx/boardtrailfx.h"
#include "math.h"
#include "shape.h"
#include "refpack.h"
#include "vu0micro.h"
#include "realmem.h"
#include "bx/memman.h"
#include "eekernel.h"
#include "libgraph.h"
#include "libdev.h"
#include "libdma.h"
#include "realtimer.h"
#include "render/bxps2tex.h"
#include "render/bxps2intc.h"
#include "render/ps2defermanager.h"
#include "render/bxps2ds.h"
#include "visualfx/transitionman.h"
#include "render/rendertoggles.h"
#include "render/ps2scratchpad.h"
#include "render/particle.h"
#include "visualfx/snowfall.h"
#include "render/heightfog.h"

#ifdef SKIP_ASM
#endif

// The PS2 display modes (EnumerateDisplayModes names them at startup). PSP name: the PSP's EnumerateDisplayModes
// keeps its own table as the function-local static "modes".
#ifdef VERSION_US
tDisplayMode modes[8] = {
    { {0}, 0x200, 0x1C0, 0x200, 0x1C0, SCE_GS_PSMCT24, SCE_GS_PSMCT32, SCE_GS_PSMZ24, 1, 0 },
    { {0}, 0x200, 0x1C0, 0x200, 0x1C0, SCE_GS_PSMCT24, SCE_GS_PSMCT24, SCE_GS_PSMZ24, 1, 0 },
    { {0}, 0x200, 0x1C0, 0x200, 0x1C0, SCE_GS_PSMCT16, SCE_GS_PSMCT32, SCE_GS_PSMZ24, 1, 0 },
    { {0}, 0x200, 0x1C0, 0x200, 0x1C0, SCE_GS_PSMCT16, SCE_GS_PSMCT24, SCE_GS_PSMZ24, 1, 0 },
    { {0}, 0x280, 0x1C0, 0x200, 0x1C0, SCE_GS_PSMCT24, SCE_GS_PSMCT32, SCE_GS_PSMZ24, 0, 1 },
    { {0}, 0x280, 0x1C0, 0x200, 0x1C0, SCE_GS_PSMCT24, SCE_GS_PSMCT24, SCE_GS_PSMZ24, 0, 1 },
    { {0}, 0x280, 0x1C0, 0x200, 0x1C0, SCE_GS_PSMCT16, SCE_GS_PSMCT32, SCE_GS_PSMZ24, 0, 1 },
    { {0}, 0x280, 0x1C0, 0x200, 0x1C0, SCE_GS_PSMCT16, SCE_GS_PSMCT24, SCE_GS_PSMZ24, 0, 1 },
};
#else
// PAL: 512 lines instead of 448, and the 640-wide modes are interlaced too.
tDisplayMode modes[8] = {
    { {0}, 0x200, 0x200, 0x200, 0x200, SCE_GS_PSMCT24, SCE_GS_PSMCT32, SCE_GS_PSMZ24, 1, 0 },
    { {0}, 0x200, 0x200, 0x200, 0x200, SCE_GS_PSMCT24, SCE_GS_PSMCT24, SCE_GS_PSMZ24, 1, 0 },
    { {0}, 0x200, 0x200, 0x200, 0x200, SCE_GS_PSMCT16, SCE_GS_PSMCT32, SCE_GS_PSMZ24, 1, 0 },
    { {0}, 0x200, 0x200, 0x200, 0x200, SCE_GS_PSMCT16, SCE_GS_PSMCT24, SCE_GS_PSMZ24, 1, 0 },
    { {0}, 0x280, 0x200, 0x200, 0x200, SCE_GS_PSMCT24, SCE_GS_PSMCT32, SCE_GS_PSMZ24, 1, 1 },
    { {0}, 0x280, 0x200, 0x200, 0x200, SCE_GS_PSMCT24, SCE_GS_PSMCT24, SCE_GS_PSMZ24, 1, 1 },
    { {0}, 0x280, 0x200, 0x200, 0x200, SCE_GS_PSMCT16, SCE_GS_PSMCT32, SCE_GS_PSMZ24, 1, 1 },
    { {0}, 0x280, 0x200, 0x200, 0x200, SCE_GS_PSMCT16, SCE_GS_PSMCT24, SCE_GS_PSMZ24, 1, 1 },
};
#endif
int D_0044B960[24] = {0}; // unreferenced zeros after the modes
unsigned int kVif1ResetQword[4] = {0x6008000, 0, 0, 0};

INCLUDE_ASM("render/ps2graphicsman", construct__12cGraphicsMan);
#ifdef SKIP_ASM
// The PS2 build always makes the PS2 graphics manager.
cGraphicsMan* cGraphicsMan::construct()
{
    return new ("PS2GraphicsMan", 0, 0) cPS2GraphicsMan;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", Init__15cPS2GraphicsMan);
#ifdef SKIP_ASM
extern t4Vector gLightSetup[3]; // light set-up values Init fills (no source name; render/vifpacket)
extern t4Vector gLightDirs[4];
extern t4Vector gLightAmbient;

// Sets the renderer up: the VU0 programs, the DMA/VIF/GIF/GS reset, the packet and upload buffers, the render
// thread with its semaphores and the GS and DMA channel 0 interrupt handlers, the display modes, the defer and
// texture managers, then the default draw state, dither, clear colour, brightness, display format and viewport.
// 98.85% (same behaviour): only the low half of the scratchpad clear differs. See docs/problematic_functions.md.
void cPS2GraphicsMan::Init()
{
    gVu0Patch.Unknown0 = sceDmaGetChan(0);
    gVu0Patch.UploadProgramChainA();
    gVu0Patch.UploadProgramChainB();
    mViewStackIdx = 0;
    mViewportStackIdx = 0;
    ViewportStack[0].ZBias = 0.0f;
    CurrentView = ViewStack;
    BlendedMatrixBuffer = reinterpret_cast<t4Matrix*>(0x70000000);
    CurrentDisplayMode = -1;
    sceDevVif0Reset();
    sceDevVu0Reset();
    sceDevVu1Reset();
    sceGsResetPath();
    sceDmaReset(1);
    NetMatrixValid = 0;

    char* vif = new ("VifBuff", 0, 0) char[0x199940];
    CurrentVifBuf = 0;
    char* vifAligned = reinterpret_cast<char*>((reinterpret_cast<unsigned int>(vif) + 0x7F) & ~0x7F);
    // sched1 issues the store holding the last use of vifAligned first, so VifPtr comes last here.
    VifBuffBase = vifAligned;
    VifBuff = reinterpret_cast<unsigned long*>(vifAligned);
    VifPtr = reinterpret_cast<unsigned long*>(vifAligned);
    VifBuffMem = vif;
    char* gif = new ("GifBuff", 0, 0) char[0x4CC40];
    CurrentGifBuf = 0;
    GifBuffMem = gif;
    char* gifAligned = reinterpret_cast<char*>((reinterpret_cast<unsigned int>(gif) + 0x7F) & ~0x7F);
    GifBuffBase = gifAligned;
    GifBuff = gifAligned;
    GifPtr = gifAligned;
    SetLensFXCallBack(0, 0);

    *reinterpret_cast<volatile int*>(0x1000E010) = 0xA006;
    *reinterpret_cast<volatile int*>(0x10009000) = 0x81;
    *reinterpret_cast<volatile int*>(0x1000A000) = 0x81;
    *reinterpret_cast<volatile int*>(0x10003000) = 1;
    *reinterpret_cast<volatile int*>(0x10003C10) = 9;
    *reinterpret_cast<volatile int*>(0x10003C20) = 0;
    for (int i = 0; i < 10000; i++) {
    }
    reinterpret_cast<unsigned long*>(0x70000000)[1] = 0;
    reinterpret_cast<unsigned long*>(0x70000000)[0] = 0;
    while (*reinterpret_cast<volatile int*>(0x10009000) & 0x100) {
    }
    *reinterpret_cast<volatile int*>(0x10009010) = 0x80000000;
    *reinterpret_cast<volatile int*>(0x10009020) = 1;
    *reinterpret_cast<volatile int*>(0x10009000) = 0x101;
    while (*reinterpret_cast<volatile int*>(0x10009000) & 0x100) {
    }
    while (*reinterpret_cast<volatile int*>(0x1000A000) & 0x100) {
    }
    while (*reinterpret_cast<volatile int*>(0x10003C00) & 0x1F000003) {
    }
    while ((*reinterpret_cast<volatile unsigned long*>(0x12001000) & 0xC000) != 0x4000) {
    }

    KickState = 0;
    VifBufState[0] = 0;
    VifBufState[1] = 0;
    ActiveVifBuf = -1;
    ReadyVifBuf = 1;
    MinFlipWait = 1;
    FlipWaitCount = 0;
    struct SemaParam sema;
    memset(&sema, 0, sizeof(sema));
    sema.maxCount = 0x10;
    sema.initCount = 0;
    SemaId = CreateSema(&sema);
    sema.maxCount = 1;
    sema.initCount = 1;
    FrameSemaId = CreateSema(&sema);
    struct ThreadParam thread;
    memset(&thread, 0, sizeof(thread));
    thread.stackSize = 0x1000;
    thread.status = 0x10;
    thread.entry = RenderThreadEntry;
    thread.stack = ThreadStack;
    thread.gpReg = &_gp;
    thread.initPriority = 5;
    thread.currentPriority = 5;
    thread.attr = 0;
    thread.option = 0;
    ThreadId = CreateThread(&thread);
    DisableIntc(2);
    IntcHandlerId = AddIntcHandler2(2, GSInterruptHandler, 0, this);
    EnableIntc(2);
    DisableDmac(1);
    DmacHandlerId = AddDmacHandler2(1, DMAInterruptHandler, 0, this);
    EnableDmac(1);
    StartThread(ThreadId, this);

    EnumerateDisplayModes();
    mpDeferMan = new ("DEFER MAN", 0, 0) cPS2DeferManager;
    mpDeferMan->Init();
    mTexMan = new ("TEX MAN", 0, 0) cPS2TexMan;
    mTexMan->Init();
    gPS2IntC.init();
    SetDefaultDrawState();
    DitherEnable = 1;
    int dither[16] = {0, 4, 1, 5, 6, 2, 7, 3, 1, 5, 0, 4, 7, 3, 6, 2};
    SetDitherMatrix(dither);
    SetScreenClearColour(tRGB(0.0f, 0.0f, 0.0f));
    FilterEnabled = 1;
    FilterBrightness = 1.0f;
    SetRGBScale(tRGB(1.0f, 1.0f, 1.0f));
    SetScreenBrightness(0.0f);
    SetTVDisplayFormat(static_cast<GMDisplayFormat>(0));
    SetDTV(false);
    SetViewportWindow(tRect(0.0f, 0.0f, static_cast<float>(GetScreenWidth()), static_cast<float>(GetScreenHeight())),
                      true);
    IdentityView();
    mShinyBoarder = 0;

    gLightSetup[0].Vector.X = 1.73f;
    gLightSetup[0].Vector.Y = 0.5f;
    gLightSetup[0].Vector.Z = 6.0f;
    gLightSetup[0].Vector.W = 0.0f;
    gLightSetup[1].Vector.X = -0.948683f;
    gLightSetup[1].Vector.Y = 0.316228f;
    gLightSetup[1].Vector.Z = -1.73f;
    gLightSetup[1].Vector.W = 0.5f;
    gLightSetup[2].Vector.X = -6.0f;
    gLightDirs[0].Vector.X = 1.0f;
    gLightDirs[0].Vector.Y = 1.0f;
    gLightDirs[0].Vector.Z = 0.85f;
    gLightDirs[0].Vector.W = 1.0f;
    gLightDirs[1].Vector.X = 0.6f;
    gLightDirs[1].Vector.Y = 0.6f;
    gLightDirs[1].Vector.Z = 0.7f;
    gLightDirs[1].Vector.W = 1.0f;
    gLightDirs[2].Vector.X = 0.3f;
    gLightDirs[2].Vector.Y = 0.5f;
    gLightDirs[2].Vector.Z = 0.3f;
    gLightDirs[2].Vector.W = 1.0f;
    gLightDirs[3].Vector.X = 0.15f;
    gLightDirs[3].Vector.Y = 0.15f;
    gLightDirs[3].Vector.Z = 0.15f;
    gLightDirs[3].Vector.W = 128.0f;
    gLightAmbient.Vector.X = 1.0f;
    gLightAmbient.Vector.Y = 1.0f;
    gLightAmbient.Vector.Z = 1.0f;
    gLightAmbient.Vector.W = 1.0f;

    Unknown6C50 = 0;
    for (int i = 0; i < 4; i++) {
        Unknown6C54[i] = 0;
    }
    mInPlaceTriListVifStart = 0;
    mInPlaceTriListVifSPR = 0;
    for (int i = 0; i < 2; i++) {
        RenderFullScreenEffects(i);
    }
    RenderFullScreenEffects(-1);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", Purge__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::Purge()
{
    DisableIntc(2); // the GS interrupt
    RemoveIntcHandler(2, IntcHandlerId);
    DisableDmac(1); // DMA channel 1 (VIF1)
    RemoveDmacHandler(0, DmacHandlerId);
    TerminateThread(ThreadId);
    DeleteThread(ThreadId);
    DeleteSema(SemaId);
    DeleteSema(FrameSemaId);
    delete mpDeferMan;
    mTexMan->Purge();
    delete mTexMan;
    gPS2IntC.purge();
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetDisplayMode__15cPS2GraphicsManiiiiii);
#ifdef SKIP_ASM
// The mode with this width, height, frame buffer depths (in bits), z depth and DTV flag, or -1.
int cPS2GraphicsMan::GetDisplayMode(int width, int height, int depth1, int depth2, int zDepth, int unknown6)
{
    tDisplayMode* m = DisplayModes;
    for (int i = 0; i < NumDisplayModes; i++, m++) {
        if (m->FrameWidth != width || m->FrameHeight != height || m->DTV != unknown6) {
            continue;
        }
        bool match1 = false;
        bool match2 = false;
        bool match3 = false;
        switch (static_cast<unsigned int>(depth1)) {
        case 16:
            if (m->DisplayPSM == SCE_GS_PSMCT16) {
                match1 = true;
            } else {
                match1 = false;
            }
        case 24:
            if (m->DisplayPSM == SCE_GS_PSMCT24) {
                match1 = true;
            }
            break;
        case 32:
            if (m->DisplayPSM == SCE_GS_PSMCT32) {
                match1 = true;
            } else {
                match1 = false;
            }
            break;
        }
        switch (static_cast<unsigned int>(depth2)) {
        case 16:
            if (m->FramePSM == SCE_GS_PSMCT16) {
                match2 = true;
            } else {
                match2 = false;
            }
            break;
        case 24:
            if (m->FramePSM == SCE_GS_PSMCT24) {
                match2 = true;
            } else {
                match2 = false;
            }
            break;
        case 32:
            if (m->FramePSM == SCE_GS_PSMCT32) {
                match2 = true;
            } else {
                match2 = false;
            }
            break;
        }
        if (zDepth == 24) {
            if (m->ZPSM == SCE_GS_PSMZ24) {
                match3 = true;
            } else {
                match3 = false;
            }
        }
        if (match1 && match2 && match3) {
            return i;
        }
    }
    return -1;
}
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
bool cPS2GraphicsMan::SetDisplayMode(int mode)
{
    if (CurrentDisplayMode == mode) {
        return true;
    }
    ApplyDisplayMode(DisplayModes[mode].DisplayWidth, DisplayModes[mode].DisplayHeight, DisplayModes[mode].FrameWidth,
                  DisplayModes[mode].FrameHeight, DisplayModes[mode].DisplayPSM, DisplayModes[mode].FramePSM,
                  DisplayModes[mode].ZPSM, 0, DisplayModes[mode].Interlaced ? SCE_GS_INTERLACE : SCE_GS_NOINTERLACE,
                  DisplayModes[mode].Interlaced ? SCE_GS_FIELD : SCE_GS_FRAME, DisplayModes[mode].DTV);
    CurrentDisplayMode = mode;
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

INCLUDE_ASM("render/ps2graphicsman", PushViewport__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// Saves the view state into the top of the viewport stack, then pushes a copy of it.
void cPS2GraphicsMan::PushViewport()
{
    sViewportStack& top = ViewportStack[mViewportStackIdx];
    top.Scissor = Scissor;
    top.ScissorIndex = mpDeferMan->mActivePortIndex;
    top.CurrentFarZ = CurrentFarZ;
    top.CurrentFOV = CurrentFOV;
    top.ScreenMatrix = ScreenMatrix;
    top.ScreenMin = ScreenMin;
    top.ScreenMax = ScreenMax;
    top.ViewMatrix = ViewMatrix;
    top.GuardBandProjMatrix = GuardBandProjMatrix;
    top.GuardBandMatrix = GuardBandMatrix;
    top.GuardBandScale = GuardBandScale;
    top.GuardBandOffset = GuardBandOffset;
    top.ProjMatrix = ProjMatrix;
    top.CurrentNetMatrix = CurrentNetMatrix;
    top.ScreenScale = ScreenScale;
    top.ScreenOffset = ScreenOffset;
    top.SortZRange = SortZRange;
    top.SortZScale = SortZScale;
    mViewportStackIdx++;
    ViewportStack[mViewportStackIdx] = top;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", PopViewport__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// Pops the viewport stack and restores the view state saved in the new top.
void cPS2GraphicsMan::PopViewport()
{
    mViewportStackIdx--;
    sViewportStack& top = ViewportStack[mViewportStackIdx];
    Scissor = top.Scissor;
    if (top.ScissorIndex == -1) {
        mpDeferMan->SetScissor(Scissor);
    } else {
        mpDeferMan->mActivePortIndex = top.ScissorIndex;
    }
    CurrentFarZ = top.CurrentFarZ;
    CurrentFOV = top.CurrentFOV;
    ScreenMatrix = top.ScreenMatrix;
    ScreenMin = top.ScreenMin;
    ScreenMax = top.ScreenMax;
    ViewMatrix = top.ViewMatrix;
    GuardBandProjMatrix = top.GuardBandProjMatrix;
    GuardBandMatrix = top.GuardBandMatrix;
    GuardBandScale = top.GuardBandScale;
    GuardBandOffset = top.GuardBandOffset;
    ProjMatrix = top.ProjMatrix;
    CurrentNetMatrix = top.CurrentNetMatrix;
    ScreenScale = top.ScreenScale;
    ScreenOffset = top.ScreenOffset;
    SortZRange = top.SortZRange;
    SortZScale = top.SortZScale;
    NetMatrixValid = 0;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetScissorFromWindow__15cPS2GraphicsManffff);
#ifdef SKIP_ASM
// Clips the window to the screen and keeps it, in whole pixels, as the scissor.
void cPS2GraphicsMan::SetScissorFromWindow(float x, float y, float w, float h)
{
    int width = GetScreenWidth();
    int height = GetScreenHeight();
    if (x < 0.0f) {
        w += x;
        x = 0.0f;
    }
    if (y < 0.0f) {
        h += y;
        y = 0.0f;
    }
    int ix = static_cast<int>(x);
    int iy = static_cast<int>(y);
    int iw = static_cast<int>(w);
    Scissor.X = ix < width - 1 ? ix : width - 1;
    Scissor.Y = iy < height - 1 ? iy : height - 1;
    int maxW = width - Scissor.X;
    int sw;
    if (iw >= 0) {
        sw = maxW < iw ? maxW : iw;
    } else {
        sw = 0;
    }
    Scissor.W = sw;
    int maxH = height - Scissor.Y;
    int ih = static_cast<int>(h);
    int sh;
    if (ih >= 0) {
        sh = maxH < ih ? maxH : ih;
    } else {
        sh = 0;
    }
    Scissor.H = sh;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetViewportWindow__15cPS2GraphicsManffffb);
#ifdef SKIP_ASM
// Sets the top viewport's window, kept inside the TV's safe area, and its scissor. flag is unused on the PS2.
void cPS2GraphicsMan::SetViewportWindow(float x, float y, float w, float h, bool flag)
{
    int height = GetScreenHeight();
    switch (mTVDisplayFormat.mDisplayFormat) {
    case GM_FULLSCREEN:
    case GM_WIDESCREEN:
    case GM_ANIMORPHIC: {
        float screenHeight = height;
        float top = mTVDisplayFormat.mfTVYOffset * screenHeight;
        if (y < top) {
            y = top;
        }
        float bottom = mTVDisplayFormat.mfTVYScale * screenHeight;
        if (bottom < h) {
            h = bottom;
        }
    }
    }
    ViewportStack[mViewportStackIdx].Window.X = x;
    ViewportStack[mViewportStackIdx].Window.Y = y;
    ViewportStack[mViewportStackIdx].Window.W = w;
    ViewportStack[mViewportStackIdx].Window.H = h;
    SetScissorFromWindow(x, y, w, h);
    mpDeferMan->SetScissor(Scissor);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetViewportWindow__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// The current viewport's window, in whole pixels.
tRect cPS2GraphicsMan::GetViewportWindow()
{
    tRect& window = ViewportStack[mViewportStackIdx].Window;
    return tRect((int)window.X, (int)window.Y, (int)window.W, (int)window.H);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetViewportFOV__15cPS2GraphicsMan);
#ifdef SKIP_ASM
float cPS2GraphicsMan::GetViewportFOV()
{
    return ViewportStack[mViewportStackIdx].FOV;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetViewportPerspective__15cPS2GraphicsManRfN21);
#ifdef SKIP_ASM
void cPS2GraphicsMan::GetViewportPerspective(float& fov, float& nearZ, float& farZ)
{
    sViewportStack* viewport = &ViewportStack[mViewportStackIdx];
    fov = viewport->FOV;
    nearZ = viewport->NearZ;
    farZ = viewport->FarZ;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetViewportPerspective__15cPS2GraphicsManfff);
#ifdef SKIP_ASM
// Sets the top viewport's perspective and rebuilds the projections from it and the window: ScreenMatrix to GS
// coordinates (16ths of a pixel around 2048, z over the z buffer's range), with the window's near and far corners in
// ScreenMin/ScreenMax; ProjMatrix to clip space; and GuardBandProjMatrix to clip space scaled to the guard band.
// Ported from DevvyDont's matching body (statement order kept).
void cPS2GraphicsMan::SetViewportPerspective(float fov, float nearZ, float farZ)
{
    sViewportStack* viewport = &ViewportStack[mViewportStackIdx];
    viewport->Orthographic = 0;
    viewport->NearZ = nearZ;
    viewport->FarZ = farZ;
    viewport->FOV = fov;
    float x = ViewportStack[mViewportStackIdx].Window.X;
    float y = ViewportStack[mViewportStackIdx].Window.Y;
    float w = ViewportStack[mViewportStackIdx].Window.W;
    float h = ViewportStack[mViewportStackIdx].Window.H;
    float zScale;
    float zCentre;
    float zMax;
    if (mZPSM == SCE_GS_PSMZ24) {
        zMax = 16777215.0f;
        zScale = -8388467.5f;
        zCentre = 8388467.5f;
    } else {
        zMax = 65535.0f;
        zScale = -32767.5f;
        zCentre = 32767.5f;
    }
    CurrentFarZ = farZ;
    CurrentFOV = fov;
    unsigned int screenHeight = GetScreenHeight();
    unsigned int screenWidth = GetScreenWidth();
    float aspect = (float)screenHeight * 1.3333334f / (float)screenWidth;
    float s;
    float c;
    EA::Math::fSinCos(fov, s, c);
    float sx = w * 0.5f / (s / c);
    float sy = sx * aspect;
    int format = mTVDisplayFormat.mDisplayFormat;
    if (format < 3) {
        if (format >= 0) {
            sx *= mTVDisplayFormat.mfXAspectAdjust;
            sy *= mTVDisplayFormat.mfYAspectAdjust;
        }
    }
    float offX = 32768.0f - (float)(GetScreenWidth() * 8);
    float offY = 32768.0f - (float)(GetScreenHeight() * 8);
    float zz = -zMax * nearZ / (farZ - nearZ);
    ScreenMatrix.Matrix.M[0][0] = sx * 16.0f;
    ScreenMatrix.Matrix.M[1][0] = 0.0f;
    ScreenMatrix.Matrix.M[2][0] = (w * 0.5f + x) * 16.0f + offX;
    ScreenMatrix.Matrix.M[3][0] = 0.0f;
    ScreenMatrix.Matrix.M[0][1] = 0.0f;
    ScreenMatrix.Matrix.M[1][1] = -sy * 16.0f;
    ScreenMatrix.Matrix.M[2][1] = (h * 0.5f + y) * 16.0f + offY;
    ScreenMatrix.Matrix.M[3][1] = 0.0f;
    ScreenMatrix.Matrix.M[0][2] = 0.0f;
    ScreenMatrix.Matrix.M[1][2] = 0.0f;
    ScreenMatrix.Matrix.M[2][2] = zz;
    float zOffset = -farZ * zz + viewport->ZBias;
    ScreenMatrix.Matrix.M[3][2] = zOffset;
    ScreenMatrix.Matrix.M[0][3] = 0.0f;
    ScreenMatrix.Matrix.M[1][3] = 0.0f;
    ScreenMatrix.Matrix.M[2][3] = 1.0f;
    ScreenMatrix.Matrix.M[3][3] = 0.0f;
    ScreenMin.Vector.X = x * 16.0f + offX;
    ScreenMin.Vector.Y = y * 16.0f + offY;
    ScreenMin.Vector.Z = zz * nearZ + zOffset;
    ScreenMax.Vector.X = (x + w) * 16.0f + offX;
    ScreenMax.Vector.Y = (y + h) * 16.0f + offY;
    ScreenMax.Vector.Z = zz * farZ + zOffset;
    ScreenMin.Vector.W = 1.0f / nearZ;
    ScreenMax.Vector.W = 1.0f / farZ;
    NetMatrixValid = 0;
    float aspect2 = aspect * (w / h);
    float px = 1.0f / tanf(fov);
    float py = 1.0f / tanf(fov) * aspect2;
    format = mTVDisplayFormat.mDisplayFormat;
    if (format < 3) {
        if (format >= 0) {
            px *= mTVDisplayFormat.mfXAspectAdjust;
            py *= mTVDisplayFormat.mfYAspectAdjust;
        }
    }
    float width = (float)GetScreenWidth();
    float cx = (w * 0.5f - width * 0.5f) + x;
    float height = (float)GetScreenHeight();
    float cy = (h * 0.5f - height * 0.5f) + y;
    float zA = (farZ + nearZ) / (farZ - nearZ);
    float zB = -(2.0f * farZ * nearZ) / (farZ - nearZ);
    ProjMatrix.Matrix.M[0][0] = px;
    ProjMatrix.Matrix.M[0][1] = 0.0f;
    ProjMatrix.Matrix.M[0][2] = 0.0f;
    ProjMatrix.Matrix.M[0][3] = 0.0f;
    ProjMatrix.Matrix.M[1][0] = 0.0f;
    ProjMatrix.Matrix.M[1][1] = py;
    ProjMatrix.Matrix.M[1][2] = 0.0f;
    ProjMatrix.Matrix.M[1][3] = 0.0f;
    ProjMatrix.Matrix.M[2][0] = 0.0f;
    ProjMatrix.Matrix.M[2][1] = 0.0f;
    ProjMatrix.Matrix.M[2][2] = zA;
    ProjMatrix.Matrix.M[2][3] = 1.0f;
    ProjMatrix.Matrix.M[3][0] = 0.0f;
    ProjMatrix.Matrix.M[3][1] = 0.0f;
    ProjMatrix.Matrix.M[3][2] = zB;
    ProjMatrix.Matrix.M[3][3] = 0.0f;
    ScreenScale.Vector.X = w * 0.5f;
    ScreenScale.Vector.Y = -(h * 0.5f);
    ScreenScale.Vector.Z = zScale;
    ScreenScale.Vector.W = 0.0f;
    ScreenOffset.Vector.X = cx + 2047.5f;
    ScreenOffset.Vector.Y = cy + 2047.5f;
    ScreenOffset.Vector.Z = zCentre + viewport->ZBias;
    ScreenOffset.Vector.W = 0.0f;
    float gw = 2048.0f - 2.0f * EA::Math::fAbs(cx);
    float gh = 2048.0f - 2.0f * EA::Math::fAbs(cy);
    GuardBandProjMatrix.Matrix.M[0][0] = w / gw * px;
    GuardBandProjMatrix.Matrix.M[0][1] = 0.0f;
    GuardBandProjMatrix.Matrix.M[0][2] = 0.0f;
    GuardBandProjMatrix.Matrix.M[0][3] = 0.0f;
    GuardBandProjMatrix.Matrix.M[1][0] = 0.0f;
    GuardBandProjMatrix.Matrix.M[1][1] = h / gh * py;
    GuardBandProjMatrix.Matrix.M[1][2] = 0.0f;
    GuardBandProjMatrix.Matrix.M[1][3] = 0.0f;
    GuardBandProjMatrix.Matrix.M[2][0] = 0.0f;
    GuardBandProjMatrix.Matrix.M[2][1] = 0.0f;
    GuardBandProjMatrix.Matrix.M[2][2] = zA;
    GuardBandProjMatrix.Matrix.M[2][3] = 1.0f;
    GuardBandProjMatrix.Matrix.M[3][0] = 0.0f;
    GuardBandProjMatrix.Matrix.M[3][1] = 0.0f;
    GuardBandProjMatrix.Matrix.M[3][2] = zB;
    GuardBandProjMatrix.Matrix.M[3][3] = 0.0f;
    GuardBandScale.Vector.X = gw * 0.5f;
    GuardBandScale.Vector.Y = -(gh * 0.5f);
    GuardBandScale.Vector.Z = zScale;
    GuardBandScale.Vector.W = 0.0f;
    GuardBandOffset.Vector.X = cx + 2047.5f;
    GuardBandOffset.Vector.Y = cy + 2047.5f;
    GuardBandOffset.Vector.Z = zCentre + viewport->ZBias;
    GuardBandOffset.Vector.W = 0.0f;
    SetScissorFromWindow(x, y, w, h);
    SortZRange = 40000.0f;
    SortZScale.Vector.X = 1023.0f;
    SortZScale.Vector.Y = 0.0f;
    SortZScale.Vector.Z = 0.0f;
    SortZScale.Vector.W = 1023.0f / 40000.0f;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetViewportZBias__15cPS2GraphicsManfRC8t4Vector);
#ifdef SKIP_ASM
// Offsets the top viewport's depth by how far bias moves pos along the view's z axis, in z buffer units.
void cPS2GraphicsMan::SetViewportZBias(float bias, const t4Vector& pos)
{
    sViewportStack* viewport = &ViewportStack[mViewportStackIdx];
    if (NetMatrixValid == 0) {
        ComputeNetMatrix();
    }
    float zBias;
    if (bias != 0.0f) {
        t4Vector axis(CurrentView->Matrix.M[0][2], CurrentView->Matrix.M[1][2], CurrentView->Matrix.M[2][2], 0.0f);
        t4Vector nearPos = CurrentNetMatrix * pos;
        t4Vector farPos = CurrentNetMatrix * (pos + axis * bias);
        float nearZ = nearPos.Vector.Z / nearPos.Vector.W;
        float farZ = farPos.Vector.Z / farPos.Vector.W;
        if (nearZ >= -1.0f && nearZ <= 1.0f && farZ >= -1.0f && farZ <= 1.0f) {
            zBias = ScreenScale.Vector.Z * (farZ - nearZ);
        } else {
            zBias = 0.0f;
        }
    } else {
        zBias = 0.0f;
    }
    if (zBias != viewport->ZBias) {
        viewport->ZBias = zBias;
        float zCentre = 32767.5f;
        if (mZPSM == SCE_GS_PSMZ24) {
            zCentre = 8388467.5f;
        }
        ScreenOffset.Vector.Z = zCentre + zBias;
        GuardBandOffset.Vector.Z = zCentre + viewport->ZBias;
        NetMatrixValid = 0;
    }
}
#endif

// The z buffer format's depth range. No PSP counterpart (the PSP has one depth format); a reference-taking inline
// (DevvyDont's ZScale) keeps retail's register allocation in SetViewportOrthographic.
static inline void ZBufferRange(int format, float& range)
{
    if (format == SCE_GS_PSMZ24) {
        range = 16777215.0f;
    } else {
        range = 65535.0f;
    }
}

INCLUDE_ASM("render/ps2graphicsman", SetViewportOrthographic__15cPS2GraphicsManffffffbT7);
#ifdef SKIP_ASM
// Sets an orthographic projection mapping the box at (left, top), right wide and bottom high, onto the top
// viewport, and rebuilds the same transforms as SetViewportPerspective. The two flags are unused on the PS2.
// Ported from DevvyDont's matching body (statement order kept).
void cPS2GraphicsMan::SetViewportOrthographic(float left, float top, float right, float bottom, float nearZ, float farZ,
                                              bool unknown1, bool unknown2)
{
    sViewportStack* viewport = &ViewportStack[mViewportStackIdx];
    viewport->Orthographic = 1;
    viewport->NearZ = nearZ;
    viewport->FarZ = farZ;
    float x = ViewportStack[mViewportStackIdx].Window.X;
    float y = ViewportStack[mViewportStackIdx].Window.Y;
    float w = ViewportStack[mViewportStackIdx].Window.W;
    float h = ViewportStack[mViewportStackIdx].Window.H;
    float zMax;
    ZBufferRange(mZPSM, zMax);
    float offX = 32768.0f - (float)(GetScreenWidth() * 8);
    float offY = 32768.0f - (float)(GetScreenHeight() * 8);
    float sx = w / right * 16.0f;
    float sy = h / bottom * 16.0f;
    float zz = -zMax / (farZ - nearZ);
    float zOffset = -farZ * zz;
    ScreenMatrix.Matrix.M[0][0] = sx;
    ScreenMatrix.Matrix.M[1][0] = 0.0f;
    ScreenMatrix.Matrix.M[2][0] = 0.0f;
    ScreenMatrix.Matrix.M[3][0] = x * 16.0f - sx * left + offX;
    ScreenMatrix.Matrix.M[0][1] = 0.0f;
    ScreenMatrix.Matrix.M[1][1] = sy;
    ScreenMatrix.Matrix.M[2][1] = 0.0f;
    ScreenMatrix.Matrix.M[3][1] = y * 16.0f - sy * top + offY;
    ScreenMatrix.Matrix.M[0][2] = 0.0f;
    ScreenMatrix.Matrix.M[1][2] = 0.0f;
    ScreenMatrix.Matrix.M[2][2] = zz;
    ScreenMatrix.Matrix.M[3][2] = zOffset;
    ScreenMatrix.Matrix.M[0][3] = 0.0f;
    ScreenMatrix.Matrix.M[1][3] = 0.0f;
    ScreenMatrix.Matrix.M[2][3] = 0.0f;
    ScreenMatrix.Matrix.M[3][3] = 1.0f;
    ScreenMin.Vector.X = x * 16.0f + offX;
    ScreenMin.Vector.Y = y * 16.0f + offY;
    ScreenMin.Vector.Z = zz * nearZ + zOffset;
    ScreenMin.Vector.W = 1.0f;
    ScreenMax.Vector.X = (x + w) * 16.0f + offX;
    ScreenMax.Vector.Y = (y + h) * 16.0f + offY;
    ScreenMax.Vector.Z = zz * farZ + zOffset;
    ScreenMax.Vector.W = 1.0f;
    NetMatrixValid = 0;
    float zScale;
    float zCentre;
    if (mZPSM == SCE_GS_PSMZ24) {
        zScale = -8388467.5f;
        zCentre = 8388467.5f;
    } else {
        zScale = -32767.5f;
        zCentre = 32767.5f;
    }
    float px = 2.0f / right;
    float py = 2.0f / bottom;
    float width = (float)GetScreenWidth();
    float cx = (w * 0.5f - width * 0.5f) + x;
    float height = (float)GetScreenHeight();
    float cy = (h * 0.5f - height * 0.5f) + y;
    float zA = 2.0f / (farZ - nearZ);
    float zB = -(farZ + nearZ) / (farZ - nearZ);
    ProjMatrix.Matrix.M[0][0] = px;
    ProjMatrix.Matrix.M[0][1] = 0.0f;
    ProjMatrix.Matrix.M[0][2] = 0.0f;
    ProjMatrix.Matrix.M[0][3] = 0.0f;
    ProjMatrix.Matrix.M[1][0] = 0.0f;
    ProjMatrix.Matrix.M[1][1] = py;
    ProjMatrix.Matrix.M[1][2] = 0.0f;
    ProjMatrix.Matrix.M[1][3] = 0.0f;
    ProjMatrix.Matrix.M[2][0] = 0.0f;
    ProjMatrix.Matrix.M[2][1] = 0.0f;
    ProjMatrix.Matrix.M[2][2] = zA;
    ProjMatrix.Matrix.M[2][3] = 0.0f;
    ProjMatrix.Matrix.M[3][0] = -1.0f;
    ProjMatrix.Matrix.M[3][1] = -1.0f;
    ProjMatrix.Matrix.M[3][2] = zB;
    ProjMatrix.Matrix.M[3][3] = 1.0f;
    ScreenScale.Vector.X = w * 0.5f;
    ScreenScale.Vector.Y = h * 0.5f;
    ScreenScale.Vector.Z = zScale;
    ScreenScale.Vector.W = 0.0f;
    float tx = (cx + 2047.5f) - left * w / right;
    float ty = (cy + 2047.5f) - top * h / bottom;
    ScreenOffset.Vector.X = tx;
    ScreenOffset.Vector.Y = ty;
    ScreenOffset.Vector.Z = zCentre;
    ScreenOffset.Vector.W = 0.0f;
    float gw = 2048.0f - 2.0f * EA::Math::fAbs(cx);
    float gh = 2048.0f - 2.0f * EA::Math::fAbs(cy);
    float gx = w / gw;
    float gy = h / gh;
    GuardBandProjMatrix.Matrix.M[0][0] = gx * px;
    GuardBandProjMatrix.Matrix.M[0][1] = 0.0f;
    GuardBandProjMatrix.Matrix.M[0][2] = 0.0f;
    GuardBandProjMatrix.Matrix.M[0][3] = 0.0f;
    GuardBandProjMatrix.Matrix.M[1][0] = 0.0f;
    GuardBandProjMatrix.Matrix.M[1][1] = gy * py;
    GuardBandProjMatrix.Matrix.M[1][2] = 0.0f;
    GuardBandProjMatrix.Matrix.M[1][3] = 0.0f;
    GuardBandProjMatrix.Matrix.M[2][0] = 0.0f;
    GuardBandProjMatrix.Matrix.M[2][1] = 0.0f;
    GuardBandProjMatrix.Matrix.M[2][2] = zA;
    GuardBandProjMatrix.Matrix.M[2][3] = 0.0f;
    GuardBandProjMatrix.Matrix.M[3][0] = -gx;
    GuardBandProjMatrix.Matrix.M[3][1] = -gy;
    GuardBandProjMatrix.Matrix.M[3][2] = zB;
    GuardBandProjMatrix.Matrix.M[3][3] = 1.0f;
    GuardBandScale.Vector.X = gw * 0.5f;
    GuardBandScale.Vector.Y = gh * 0.5f;
    GuardBandScale.Vector.Z = zScale;
    GuardBandScale.Vector.W = 0.0f;
    GuardBandOffset.Vector.X = tx;
    GuardBandOffset.Vector.Y = ty;
    GuardBandOffset.Vector.Z = zCentre;
    GuardBandOffset.Vector.W = 0.0f;
    SetScissorFromWindow(x, y, w, h);
    SortZRange = 40000.0f;
    SortZScale.Vector.X = 1023.0f;
    SortZScale.Vector.Y = 0.0f;
    SortZScale.Vector.Z = 0.0f;
    SortZScale.Vector.W = 1023.0f / 40000.0f;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetTVDisplayFormat__15cPS2GraphicsMan15GMDisplayFormat);
#ifdef SKIP_ASM
// Store order: the last source statement is hoisted to the front of each case, so the source order is rotated.
void cPS2GraphicsMan::SetTVDisplayFormat(GMDisplayFormat format)
{
    mTVDisplayFormat.mDisplayFormat = format;
    switch (format) {
    case GM_FULLSCREEN:
        mTVDisplayFormat.mfTVYOffset = 0.0f;
        mTVDisplayFormat.mfTVYScale = 1.0f;
        mTVDisplayFormat.mfXAspectAdjust = 1.0f;
        mTVDisplayFormat.mfYAspectAdjust = 1.0f;
        break;
    case GM_WIDESCREEN:
        mTVDisplayFormat.mfTVYOffset = 0.125f;
        mTVDisplayFormat.mfTVYScale = 0.75f;
        mTVDisplayFormat.mfXAspectAdjust = 0.75f;
        mTVDisplayFormat.mfYAspectAdjust = 0.75f;
        break;
    case GM_ANIMORPHIC:
        mTVDisplayFormat.mfXAspectAdjust = 0.75f;
        mTVDisplayFormat.mfTVYOffset = 0.0f;
        mTVDisplayFormat.mfTVYScale = 1.0f;
        mTVDisplayFormat.mfYAspectAdjust = 1.0f;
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

INCLUDE_ASM("render/ps2graphicsman", DrawFrame__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// Ends the frame: builds the DMA chain from the deferred packets, hands it to the interrupt handlers, then
// switches to the other packet and upload buffers and resets the draw state for the next frame.
void cPS2GraphicsMan::DrawFrame()
{
    static_cast<cGraphicsMan*>(this)->SetViewportWindow(tRect(0.0f, 0.0f, GetScreenWidth(), GetScreenHeight()), true);
    RestoreFrameLock();
    unsigned long* chain = VifPtr;
    char* upload = GifPtr;
    char* uploadHead;
    unsigned int head;
    mpDeferMan->BuildChain(&VifPtr, &head, &GifPtr, &uploadHead);
    WaitSema(FrameSemaId);
    ReadyVifBuf = CurrentVifBuf;
    ReadyVifChain = chain;
    ReadyVifHead = head;
    ReadyGifChain = upload;
    ReadyGifHead = uploadHead;
    VifBufState[ReadyVifBuf] = 2;
    SignalSema(FrameSemaId);
    SignalSema(SemaId);
    CurrentVifBuf = !CurrentVifBuf;
    CurrentGifBuf = !CurrentGifBuf;
    VifPtr = VifBuff = reinterpret_cast<unsigned long*>(VifBuffBase + CurrentVifBuf * 0xCCC80);
    GifPtr = GifBuff = GifBuffBase + CurrentGifBuf * 0x26600;
    InvalidDCache(VifPtr, reinterpret_cast<char*>(VifPtr) + 0xCCC80);
    InvalidDCache(GifPtr, GifPtr + 0x26600);
    SetDefaultDrawState();
    mpDeferMan->Clear();
    mTexMan->func_003673D0();
    static_cast<cGraphicsMan*>(this)->SetViewportWindow(tRect(0.0f, 0.0f, GetScreenWidth(), GetScreenHeight()), true);
    gPS2IntC.func_00361F90();
}
#endif

INCLUDE_ASM("render/ps2graphicsman", DrawSprite__15cPS2GraphicsManRC8t4VectorRC8t2VectorN22RC5tARGB);
#ifdef SKIP_ASM
// The clip code of v against the clip box (GetOutCode's test, minus the transform). No PSP counterpart as an inline;
// retail needs the two codes built in an inline to match (bulletin 388).
static inline int DrawSprite_outCode(const cPS2GraphicsMan& gm, const t4Vector& v)
{
    int code = 0;
    if (v.Vector.X < gm.ScreenMin.Vector.X) {
        code |= 2;
    }
    if (gm.ScreenMax.Vector.X < v.Vector.X) {
        code |= 1;
    }
    if (v.Vector.Y < gm.ScreenMin.Vector.Y) {
        code |= 8;
    }
    if (gm.ScreenMax.Vector.Y < v.Vector.Y) {
        code |= 4;
    }
    if (v.Vector.W < 0.0f) {
        code ^= 0x2F;
    } else {
        if (v.Vector.Z > gm.ScreenMin.Vector.Z) {
            code |= 0x20;
        }
        if (v.Vector.Z < gm.ScreenMax.Vector.Z) {
            code |= 0x10;
        }
    }
    return code;
}

// A screen-facing sprite of size around position: skipped when both corners are outside the same side of the
// clip bounds, otherwise a GS SPRITE packet (ST, RGBAQ and XYZ2 for each corner) queued with the draw state.
void cPS2GraphicsMan::DrawSprite(const t4Vector& position, const t2Vector& size, const t2Vector& uv0,
                                 const t2Vector& uv1, const tARGB& colour)
{
    if (NetMatrixValid == 0) {
        ComputeNetMatrix();
    }
    t4Vector centre = ScreenNetMatrix * position;
    float width = size.Vector.X;
    float height = size.Vector.Y;
    float invw = 1.0f / centre.Vector.W;
    float halfX = ScreenMatrix.Matrix.M[0][0] * width;
    float halfY = ScreenMatrix.Matrix.M[1][1] * height;
    centre.Vector.X *= invw;
    centre.Vector.Y *= invw;
    centre.Vector.W = invw;
    t4Vector half;
    half.Vector.X = halfX * invw;
    half.Vector.Y = halfY * invw;
    half.Vector.Z = 0.0f;
    half.Vector.W = 0.0f;
    t4Vector lo = centre - half;
    t4Vector hi = centre + half;
    if (DrawSprite_outCode(*this, lo) & DrawSprite_outCode(*this, hi)) {
        return;
    }
    unsigned long* start = VifPtr;
    unsigned long* p = UNCACHED_ACCEL(unsigned long*, start);
    *reinterpret_cast<unsigned long long*>(p) = DMA_TAG_CNT | 5;
    p[2] = 0;                                                 // VIF NOP
    p[3] = 0x5000000400000000;                                // VIF DIRECT, 4 quadwords
    p[4] = 0x6400000000008001;                                // GIF tag: 6 registers, end of packet
    p[5] = 0x525120;                                          // PRIM, ST, RGBAQ, XYZ2, ST, XYZ2
    p[6] = 0x5E;                                              // PRIM: textured sprite
    p[7] = *reinterpret_cast<const int*>(&uv0.Vector.X) |
           (static_cast<unsigned long>(*reinterpret_cast<const int*>(&uv0.Vector.Y)) << 32);
    {
        float q = 1.0f;
        p[8] = static_cast<unsigned long>((int)(colour.R * 128.0f)) |
               (static_cast<unsigned long>((int)(colour.G * 128.0f)) << 8) |
               (static_cast<unsigned long>((int)(colour.B * 128.0f)) << 16) |
               (static_cast<unsigned long>((int)(colour.A * 128.0f)) << 24) |
               (static_cast<unsigned long>(*reinterpret_cast<unsigned int*>(&q)) << 32);
    }
    p[9] = static_cast<unsigned long>((int)lo.Vector.X) | (static_cast<unsigned long>((int)lo.Vector.Y) << 16) |
           (static_cast<unsigned long>((int)(lo.Vector.Z * lo.Vector.W)) << 32);
    p[10] = *reinterpret_cast<const int*>(&uv1.Vector.X) |
            (static_cast<unsigned long>(*reinterpret_cast<const int*>(&uv1.Vector.Y)) << 32);
    p[11] = static_cast<unsigned long>((int)hi.Vector.X) | (static_cast<unsigned long>((int)hi.Vector.Y) << 16) |
            (static_cast<unsigned long>((int)(hi.Vector.Z * hi.Vector.W)) << 32);
    p += 12;
    VifPtr = reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(p) & 0x0FFFFFFF);
    AddDMAToWorld(start, VifPtr, false);
    VifPtr += 2;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", DrawRotatedSprite__15cPS2GraphicsManRC8t4VectorRC8t2VectorN22RC5tARGBfi);
#ifdef SKIP_ASM
// out's rows are v's x and y through the first two columns of m (v.Vector.X * m[i][0] + v.Vector.Y * m[i][1]). No PSP
// counterpart; retail builds the sprite's rotated axes this way (bulletin 388).
static inline void DrawRotatedSprite_rotate(t4Vector& out, const t4Matrix& m, const t4Vector& v)
{
    float x = v.Vector.X * m.Matrix.M[0][0] + v.Vector.Y * m.Matrix.M[0][1];
    float y = v.Vector.X * m.Matrix.M[1][0] + v.Vector.Y * m.Matrix.M[1][1];
    float z = v.Vector.X * m.Matrix.M[2][0] + v.Vector.Y * m.Matrix.M[2][1];
    float w = v.Vector.X * m.Matrix.M[3][0] + v.Vector.Y * m.Matrix.M[3][1];
    out.Vector.X = x;
    out.Vector.Y = y;
    out.Vector.Z = z;
    out.Vector.W = w;
}

// A textured quad of size around position, turned by rotation in the view plane, queued count times as GS
// triangle-strip packets. Ported from DevvyDont's DrawRotatedSprite.
void cPS2GraphicsMan::DrawRotatedSprite(const t4Vector& position, const t2Vector& size, const t2Vector& uv0,
                                        const t2Vector& uv1, const tARGB& colour, float rotation, int count)
{
    if (NetMatrixValid == 0) {
        ComputeNetMatrix();
    }
    float q = 1.0f;
    t4Vector centre = GetScreenCoord(position);
    float sine;
    float cosine;
    EA::Math::fSinCos(rotation, sine, cosine);
    t4Vector axisU;
    t4Vector axisV(cosine, sine, 0.0f, 0.0f);
    DrawRotatedSprite_rotate(axisU, *CurrentView, axisV);
    DrawRotatedSprite_rotate(axisV, *CurrentView, t4Vector(-axisV.Vector.Y, axisV.Vector.X, axisV.Vector.Z, axisV.Vector.W));
    t4Vector edgeU = position + axisU * size.Vector.X;
    t4Vector edgeV = position + axisV * size.Vector.Y;
    edgeU.Vector.W = q;
    edgeV.Vector.W = q;
    t4Vector halfU = GetScreenCoord(edgeU) - centre;
    t4Vector halfV = GetScreenCoord(edgeV) - centre;
    t4Vector corner0 = centre - halfU - halfV;
    t4Vector corner1 = centre + halfU - halfV;
    t4Vector corner2 = centre - halfU + halfV;
    t4Vector corner3 = centre + halfU + halfV;
    unsigned long* start = VifPtr;
    unsigned long* p = UNCACHED_ACCEL(unsigned long*, start);
    int offsetX = (0x800 - (FrameWidth >> 1)) << 4;
    int offsetY = (0x800 - (FrameHeight >> 1)) << 4;
    int x0 = offsetX + static_cast<int>(corner0.Vector.X * 16.0f);
    int y0 = offsetY + static_cast<int>(corner0.Vector.Y * 16.0f);
    int x1 = offsetX + static_cast<int>(corner1.Vector.X * 16.0f);
    int y1 = offsetY + static_cast<int>(corner1.Vector.Y * 16.0f);
    int x2 = offsetX + static_cast<int>(corner2.Vector.X * 16.0f);
    int y2 = offsetY + static_cast<int>(corner2.Vector.Y * 16.0f);
    int x3 = offsetX + static_cast<int>(corner3.Vector.X * 16.0f);
    int y3 = offsetY + static_cast<int>(corner3.Vector.Y * 16.0f);
    int z = static_cast<int>(centre.Vector.Z);
    int r = static_cast<int>(colour.R * 128.0f);
    int g = static_cast<int>(colour.G * 128.0f);
    int b = static_cast<int>(colour.B * 128.0f);
    int a = static_cast<int>(colour.A * 128.0f);
    for (int i = 0; i < count; i++) {
        p[0] = DMA_TAG_CNT | 7;
        p[1] = 0;                              // VIF NOP
        p[2] = 0;                              // VIF NOP
        p[3] = 0x50000006UL << 32;             // VIF DIRECT, 6 quadwords
        p[4] = (0xA4000000UL << 32) | 0x8001; // GIF tag: 10 registers, end of packet
        p[5] = 0x5252525210;                   // PRIM, RGBAQ, then ST and XYZ2 four times
        p[6] = 0x54;                           // PRIM: textured triangle strip
        p[7] = static_cast<unsigned long>(r) | (static_cast<unsigned long>(g) << 8) |
               (static_cast<unsigned long>(b) << 16) | (static_cast<unsigned long>(a) << 24) |
               (static_cast<unsigned long>(*reinterpret_cast<unsigned int*>(&q)) << 32);
        p[8] = *reinterpret_cast<const int*>(&uv0.Vector.X) |
               (static_cast<unsigned long>(*reinterpret_cast<const int*>(&uv0.Vector.Y)) << 32);
        p[9] = static_cast<unsigned long>(x0) | (static_cast<unsigned long>(y0) << 16) |
               (static_cast<unsigned long>(z) << 32);
        p[10] = *reinterpret_cast<const int*>(&uv1.Vector.X) |
                (static_cast<unsigned long>(*reinterpret_cast<const int*>(&uv0.Vector.Y)) << 32);
        p[11] = static_cast<unsigned long>(x1) | (static_cast<unsigned long>(y1) << 16) |
                (static_cast<unsigned long>(z) << 32);
        p[12] = *reinterpret_cast<const int*>(&uv0.Vector.X) |
                (static_cast<unsigned long>(*reinterpret_cast<const int*>(&uv1.Vector.Y)) << 32);
        p[13] = static_cast<unsigned long>(x2) | (static_cast<unsigned long>(y2) << 16) |
                (static_cast<unsigned long>(z) << 32);
        p[14] = *reinterpret_cast<const int*>(&uv1.Vector.X) |
                (static_cast<unsigned long>(*reinterpret_cast<const int*>(&uv1.Vector.Y)) << 32);
        p[15] = static_cast<unsigned long>(x3) | (static_cast<unsigned long>(y3) << 16) |
                (static_cast<unsigned long>(z) << 32);
        p += 16;
    }
    VifPtr = reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(p) & 0x0FFFFFFF);
    AddDMAToWorld(start, VifPtr, false);
    VifPtr += 2;
}
#endif

#ifdef SKIP_ASM
// f's bit pattern, from its register (no stack round trip). No PSP counterpart; retail packs the GS ST words this
// way (bulletin 388).
static inline int DrawString3D_bits(float f)
{
    union {
        float f;
        int i;
    } u;
    u.f = f;
    return u.i;
}

// Stores a pair with both values computed before either store. No PSP counterpart; retail's order (bulletin 388).
static inline void DrawString3D_setPair(float* pair, float a, float b)
{
    pair[0] = a;
    pair[1] = b;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", DrawString3D__15cPS2GraphicsManR5cFontffPCcffffRC5tARGBf);
#ifdef SKIP_ASM
// Draws text at (x, y) on the plane at depth z as one GS sprite per glyph, scaled by (scaleX, scaleY), with texture
// coordinates scaled by (scaleU, scaleV), and queues the packet. An orthographic view maps the corners through the
// screen matrix directly; a perspective one projects each glyph's centre and sizes it by 1/w (DevvyDont:
// DrawString3D).
void cPS2GraphicsMan::DrawString3D(cFont& font, float x, float y, const char* text, float scaleX, float scaleY,
                                   float scaleU, float scaleV, const tARGB& colour, float z)
{
    if (NetMatrixValid == 0) {
        ComputeNetMatrix();
    }
    unsigned long* start = VifPtr;
    unsigned long* packet = UNCACHED_ACCEL(unsigned long*, start);
    unsigned long* out = packet + 10;
    int count = 0;
    if (ViewportStack[mViewportStackIdx].Orthographic != 0) {
        float depth = ScreenMatrix.Matrix.M[2][2] * z + ScreenMatrix.Matrix.M[3][2];
        t4Vector topLeft;
        t4Vector bottomRight;
        topLeft.Vector.Z = depth;
        topLeft.Vector.W = 1.0f;
        bottomRight.Vector.Z = depth;
        bottomRight.Vector.W = 1.0f;
        for (; *text; text++) {
            const tGlyph* glyph = font.findChar(static_cast<unsigned char>(*text));
            if (glyph) {
                count++;
                float uv0[2];
                float uv1[2];
                DrawString3D_setPair(uv0, glyph->u * scaleU, glyph->v * scaleV);
                DrawString3D_setPair(uv1, (glyph->u + glyph->width) * scaleU, (glyph->v + glyph->height) * scaleV);
                topLeft.Vector.X = (x + glyph->xoffset * scaleX) * ScreenMatrix.Matrix.M[0][0] + ScreenMatrix.Matrix.M[3][0];
                topLeft.Vector.Y = (y + glyph->yoffset * scaleY) * ScreenMatrix.Matrix.M[1][1] + ScreenMatrix.Matrix.M[3][1];
                bottomRight.Vector.X = topLeft.Vector.X + glyph->width * scaleX * ScreenMatrix.Matrix.M[0][0];
                bottomRight.Vector.Y = topLeft.Vector.Y + glyph->height * scaleY * ScreenMatrix.Matrix.M[1][1];
                out[0] = DrawString3D_bits(uv0[0]) |
                         (static_cast<long>(DrawString3D_bits(uv0[1])) << 32);
                out[1] = static_cast<int>(topLeft.Vector.X) | (static_cast<long>(static_cast<int>(topLeft.Vector.Y)) << 16) |
                         (static_cast<long>(static_cast<int>(topLeft.Vector.Z)) << 32);
                out[2] = DrawString3D_bits(uv1[0]) |
                         (static_cast<long>(DrawString3D_bits(uv1[1])) << 32);
                out[3] = static_cast<int>(bottomRight.Vector.X) |
                         (static_cast<long>(static_cast<int>(bottomRight.Vector.Y)) << 16) |
                         (static_cast<long>(static_cast<int>(bottomRight.Vector.Z)) << 32);
                out += 4;
                x += glyph->advance * scaleX;
            }
        }
    } else {
        for (; *text; text++) {
            const tGlyph* glyph = font.findChar(static_cast<unsigned char>(*text));
            if (glyph) {
                count++;
                float uv0[2];
                float uv1[2];
                float half[2];
                DrawString3D_setPair(uv0, glyph->u * scaleU, glyph->v * scaleV);
                DrawString3D_setPair(uv1, (glyph->u + glyph->width) * scaleU, (glyph->v + glyph->height) * scaleV);
                DrawString3D_setPair(half, glyph->width * scaleX * 0.5f, glyph->height * scaleY * 0.5f);
                t4Vector centre(x + glyph->xoffset * scaleX + half[0], y + glyph->yoffset * scaleY + half[1], z, 1.0f);
                t4Vector projected = ScreenNetMatrix * centre;
                float inverseW = 1.0f / projected.Vector.W;
                projected.Vector.X *= inverseW;
                projected.Vector.Y *= inverseW;
                float dx = ScreenMatrix.Matrix.M[0][0] * half[0] * inverseW;
                projected.Vector.W = inverseW;
                float dy = ScreenMatrix.Matrix.M[1][1] * half[1] * inverseW;
                t4Vector extent(dx, dy, 0.0f, 0.0f);
                t4Vector topLeft = projected - extent;
                t4Vector bottomRight = projected + extent;
                out[0] = DrawString3D_bits(uv0[0]) |
                         (static_cast<long>(DrawString3D_bits(uv0[1])) << 32);
                out[1] = static_cast<int>(topLeft.Vector.X) | (static_cast<long>(static_cast<int>(topLeft.Vector.Y)) << 16) |
                         (static_cast<long>(static_cast<int>(topLeft.Vector.Z * topLeft.Vector.W)) << 32);
                out[2] = DrawString3D_bits(uv1[0]) |
                         (static_cast<long>(DrawString3D_bits(uv1[1])) << 32);
                out[3] = static_cast<int>(bottomRight.Vector.X) |
                         (static_cast<long>(static_cast<int>(bottomRight.Vector.Y)) << 16) |
                         (static_cast<long>(static_cast<int>(bottomRight.Vector.Z * bottomRight.Vector.W)) << 32);
                out += 4;
                x += glyph->advance * scaleX;
            }
        }
    }
    packet[0] = (count * 2 + 4) | DMA_TAG_CNT;
    packet[1] = 0;
    packet[2] = 0;
    packet[3] = static_cast<unsigned long>((count * 2 + 3) | static_cast<unsigned int>(VIF_DIRECT)) << 32;
    packet[4] = SCE_GIF_SET_TAG(1, 0, 0, 0, SCE_GIF_REGLIST, 2);
    packet[5] = SCE_GS_PRIM | SCE_GS_RGBAQ << 4;
    packet[6] = 0x56; // PRIM: textured sprite
    packet[7] = static_cast<long>(static_cast<int>(colour.R * 204.0f)) |
                (static_cast<long>(static_cast<int>(colour.G * 204.0f)) << 8) |
                (static_cast<long>(static_cast<int>(colour.B * 204.0f)) << 16) |
                (static_cast<long>(static_cast<int>(colour.A * 128.0f)) << 24) |
                (static_cast<long>(DrawString3D_bits(1.0f)) << 32);
    packet[8] = SCE_GIF_SET_TAG(count, 1, 0, 0, SCE_GIF_REGLIST, 4); // UV, XYZ2, UV, XYZ2
    packet[9] = 0x5252;
    unsigned long* end = reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(out) & 0x0FFFFFFF);
    // AddDMAToWorld written out: VifPtr steps past the packet before the queue (the inline call changes registers).
    cPS2DeferManager* deferMan = mpDeferMan;
    sDrawState* drawState = m_pCurrentDrawState;
    VifPtr = end + 2;
    if (deferMan->mNumSubmitDMA < 0xA28) {
        drawState->m_bitGroups[2] =
            (drawState->m_bitGroups[2] & ~DS_VIEWPORT_BITS) | (deferMan->mActivePortIndex & DS_VIEWPORT_BITS);
        int unknown = deferMan->mCurViewState;
        tDeferPacket* entry = reinterpret_cast<tDeferPacket*>(
            (deferMan->mNumSubmitDMA++ << 7) + (reinterpret_cast<unsigned int>(deferMan->Packets) | 0x30000000));
        entry->DrawState = *drawState;
        entry->Start = start;
        entry->End = end;
        entry->ViewState = unknown;
        entry->Flag = false;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", DrawString3D__15cPS2GraphicsManR5cFontffPCUsffffRC5tARGBf);
#ifdef SKIP_ASM
// Draws text at (x, y) on the plane at depth z as one GS sprite per glyph, scaled by (scaleX, scaleY), with texture
// coordinates scaled by (scaleU, scaleV), and queues the packet. An orthographic view maps the corners through the
// screen matrix directly; a perspective one projects each glyph's centre and sizes it by 1/w (DevvyDont:
// DrawString3D). This UTF-16 overload builds the packet in a scratchpad ring buffer and flushes it back.
void cPS2GraphicsMan::DrawString3D(cFont& font, float x, float y, const unsigned short* text, float scaleX, float scaleY,
                                   float scaleU, float scaleV, const tARGB& colour, float z)
{
    if (NetMatrixValid == 0) {
        ComputeNetMatrix();
    }
    unsigned long* start = VifPtr;
    unsigned long* packet = reinterpret_cast<unsigned long*>(SPRMan->GetBuffer(reinterpret_cast<char*>(start), -1, 0));
    unsigned long* out = packet + 10;
    int count = 0;
    if (ViewportStack[mViewportStackIdx].Orthographic != 0) {
        float depth = ScreenMatrix.Matrix.M[2][2] * z + ScreenMatrix.Matrix.M[3][2];
        t4Vector topLeft;
        t4Vector bottomRight;
        topLeft.Vector.Z = depth;
        topLeft.Vector.W = 1.0f;
        bottomRight.Vector.Z = depth;
        bottomRight.Vector.W = 1.0f;
        for (; *text; text++) {
            const tGlyph* glyph = font.findChar(*text);
            if (glyph) {
                count++;
                float uv0[2];
                float uv1[2];
                DrawString3D_setPair(uv0, glyph->u * scaleU, glyph->v * scaleV);
                DrawString3D_setPair(uv1, (glyph->u + glyph->width) * scaleU, (glyph->v + glyph->height) * scaleV);
                topLeft.Vector.X = (x + glyph->xoffset * scaleX) * ScreenMatrix.Matrix.M[0][0] + ScreenMatrix.Matrix.M[3][0];
                topLeft.Vector.Y = (y + glyph->yoffset * scaleY) * ScreenMatrix.Matrix.M[1][1] + ScreenMatrix.Matrix.M[3][1];
                bottomRight.Vector.X = topLeft.Vector.X + glyph->width * scaleX * ScreenMatrix.Matrix.M[0][0];
                bottomRight.Vector.Y = topLeft.Vector.Y + glyph->height * scaleY * ScreenMatrix.Matrix.M[1][1];
                out[0] = DrawString3D_bits(uv0[0]) |
                         (static_cast<long>(DrawString3D_bits(uv0[1])) << 32);
                out[1] = static_cast<int>(topLeft.Vector.X) | (static_cast<long>(static_cast<int>(topLeft.Vector.Y)) << 16) |
                         (static_cast<long>(static_cast<int>(topLeft.Vector.Z)) << 32);
                out[2] = DrawString3D_bits(uv1[0]) |
                         (static_cast<long>(DrawString3D_bits(uv1[1])) << 32);
                out[3] = static_cast<int>(bottomRight.Vector.X) |
                         (static_cast<long>(static_cast<int>(bottomRight.Vector.Y)) << 16) |
                         (static_cast<long>(static_cast<int>(bottomRight.Vector.Z)) << 32);
                out += 4;
                x += glyph->advance * scaleX;
            }
        }
    } else {
        for (; *text; text++) {
            const tGlyph* glyph = font.findChar(*text);
            if (glyph) {
                count++;
                float uv0[2];
                float uv1[2];
                float half[2];
                DrawString3D_setPair(uv0, glyph->u * scaleU, glyph->v * scaleV);
                DrawString3D_setPair(uv1, (glyph->u + glyph->width) * scaleU, (glyph->v + glyph->height) * scaleV);
                DrawString3D_setPair(half, glyph->width * scaleX * 0.5f, glyph->height * scaleY * 0.5f);
                t4Vector centre(x + glyph->xoffset * scaleX + half[0], y + glyph->yoffset * scaleY + half[1], z, 1.0f);
                t4Vector projected = ScreenNetMatrix * centre;
                float inverseW = 1.0f / projected.Vector.W;
                projected.Vector.X *= inverseW;
                projected.Vector.Y *= inverseW;
                float dx = ScreenMatrix.Matrix.M[0][0] * half[0] * inverseW;
                projected.Vector.W = inverseW;
                float dy = ScreenMatrix.Matrix.M[1][1] * half[1] * inverseW;
                t4Vector extent(dx, dy, 0.0f, 0.0f);
                t4Vector topLeft = projected - extent;
                t4Vector bottomRight = projected + extent;
                out[0] = DrawString3D_bits(uv0[0]) |
                         (static_cast<long>(DrawString3D_bits(uv0[1])) << 32);
                out[1] = static_cast<int>(topLeft.Vector.X) | (static_cast<long>(static_cast<int>(topLeft.Vector.Y)) << 16) |
                         (static_cast<long>(static_cast<int>(topLeft.Vector.Z * topLeft.Vector.W)) << 32);
                out[2] = DrawString3D_bits(uv1[0]) |
                         (static_cast<long>(DrawString3D_bits(uv1[1])) << 32);
                out[3] = static_cast<int>(bottomRight.Vector.X) |
                         (static_cast<long>(static_cast<int>(bottomRight.Vector.Y)) << 16) |
                         (static_cast<long>(static_cast<int>(bottomRight.Vector.Z * bottomRight.Vector.W)) << 32);
                out += 4;
                x += glyph->advance * scaleX;
            }
        }
    }
    packet[0] = (count * 2 + 4) | DMA_TAG_CNT;
    packet[1] = 0;
    packet[2] = 0;
    packet[3] = static_cast<unsigned long>((count * 2 + 3) | static_cast<unsigned int>(VIF_DIRECT)) << 32;
    packet[4] = SCE_GIF_SET_TAG(1, 0, 0, 0, SCE_GIF_REGLIST, 2);
    packet[5] = SCE_GS_PRIM | SCE_GS_RGBAQ << 4;
    packet[6] = 0x56; // PRIM: textured sprite
    packet[7] = static_cast<long>(static_cast<int>(colour.R * 204.0f)) |
                (static_cast<long>(static_cast<int>(colour.G * 204.0f)) << 8) |
                (static_cast<long>(static_cast<int>(colour.B * 204.0f)) << 16) |
                (static_cast<long>(static_cast<int>(colour.A * 128.0f)) << 24) |
                (static_cast<long>(DrawString3D_bits(1.0f)) << 32);
    packet[8] = SCE_GIF_SET_TAG(count, 1, 0, 0, SCE_GIF_REGLIST, 4); // UV, XYZ2, UV, XYZ2
    packet[9] = 0x5252;
    unsigned long* end = reinterpret_cast<unsigned long*>(SPRMan->FlushTo(reinterpret_cast<char*>(out), 4));
    // AddDMAToWorld written out: VifPtr steps past the packet before the queue (the inline call changes registers).
    cPS2DeferManager* deferMan = mpDeferMan;
    sDrawState* drawState = m_pCurrentDrawState;
    VifPtr = end + 2;
    if (deferMan->mNumSubmitDMA < 0xA28) {
        drawState->m_bitGroups[2] =
            (drawState->m_bitGroups[2] & ~DS_VIEWPORT_BITS) | (deferMan->mActivePortIndex & DS_VIEWPORT_BITS);
        int unknown = deferMan->mCurViewState;
        tDeferPacket* entry = reinterpret_cast<tDeferPacket*>(
            (deferMan->mNumSubmitDMA++ << 7) + (reinterpret_cast<unsigned int>(deferMan->Packets) | 0x30000000));
        entry->DrawState = *drawState;
        entry->Start = start;
        entry->End = end;
        entry->ViewState = unknown;
        entry->Flag = false;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", DrawMenuStrip__15cPS2GraphicsManiPC9tBxVertexi);
#ifdef SKIP_ASM
// VU1 microprogram entry points: VU1 micro memory addresses (the MSCAL immediate is the address / 8) in the program
// image that cPS2DeferManager's draw type 3 uploads (D_00435BD0 in the .vutext chains). The microcode has no labels
// in any build, so all the Vu1...Entry names are descriptive.
extern char Vu1MenuStripAltEntry[]; // descriptive name: 0x12B0, used when gMenuMicroProgram is set
extern char Vu1MenuStripEntry[];    // descriptive name: 0x12B8
extern int gMenuMicroProgram;

// Draws a strip of menu vertices in packets of at most 0x48, each overlapping the last by two.
void cPS2GraphicsMan::DrawMenuStrip(int numVertices, const tBxVertex* vertices, int unknown)
{
    unsigned int microAddr;
    if (gMenuMicroProgram) {
        microAddr = reinterpret_cast<unsigned int>(Vu1MenuStripAltEntry) >> 3;
    } else {
        microAddr = reinterpret_cast<unsigned int>(Vu1MenuStripEntry) >> 3;
    }
    gMenuMicroProgram = 0;
    m_pCurrentDrawState->m_bitGroups[0] =
        (m_pCurrentDrawState->m_bitGroups[0] & ~DS_VIFCODESTATE_BITS) | (VIFCODE_OBJECT << DS_VIFCODESTATE_SHIFT);
    m_pCurrentDrawState->m_bitGroups[3] &= ~DS_DMADATAPTR_BITS;
    if (NetMatrixValid == 0) {
        ComputeNetMatrix();
    }
    int gsReg0;
    unsigned long tag;
    if (m_pCurrentDrawState->m_textureState.m_texid[0] >= 0) {
        gsReg0 = 0x5C;
        tag = 0x412;
    } else {
        gsReg0 = 0x4C;
        tag = 0x41F;
    }
    tScratchpadRing* ring = SPRMan;
    unsigned long* start = VifPtr;
    unsigned long* q = reinterpret_cast<unsigned long*>(ring->GetBuffer(reinterpret_cast<char*>(start), -1, 0));
    int blockSize = ring->mBlockSize;
    unsigned long* limit = reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(q) + blockSize * 16);
    while (numVertices >= 3) {
        int n = numVertices < 0x49 ? numVertices : 0x48;
        int quads = n * 3;
        numVertices -= n;
        if (q + (quads + 5) * 2 >= limit) {
            int size = blockSize * 16;
            VifPtr = reinterpret_cast<unsigned long*>(ring->FlushTo(reinterpret_cast<char*>(q), 4));
            q = reinterpret_cast<unsigned long*>(ring->GetBuffer(reinterpret_cast<char*>(VifPtr), -1, 0));
            limit = reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(q) + size);
        }
        q[0] = (quads + 4) | DMA_TAG_CNT;
        q[1] = 0;
        q[2] = 0;
        q[3] = static_cast<unsigned long>(static_cast<unsigned int>(((quads + 2) << 16) | 0x6C008000)) << 32;
        q[4] = SCE_GIF_SET_TAG(n, 1, 1, gsReg0, SCE_GIF_PACKED, 3);
        q[5] = tag;
        q[6] = static_cast<long>(n) * 3;
        q[7] = 0;
        q += 8;
        tBxVertex* dst = reinterpret_cast<tBxVertex*>(q);
        int count = n;
        while (count--) {
            *dst++ = *vertices++;
        }
        numVertices += 2;
        vertices -= 2;
        q = reinterpret_cast<unsigned long*>(reinterpret_cast<tBxVertex*>(q) + n);
        q[0] = 0;
        q[1] = static_cast<unsigned long>(microAddr | VIF_MSCAL) << 32;
        q += 2;
    }
    VifPtr = reinterpret_cast<unsigned long*>(ring->FlushTo(reinterpret_cast<char*>(q), 4));
    AddDMAToWorld(start, VifPtr, false);
    VifPtr += 2;
    m_pCurrentDrawState->m_bitGroups[0] &= ~DS_VIFCODESTATE_BITS;
    m_pCurrentDrawState->m_bitGroups[3] &= ~DS_DMADATAPTR_BITS;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", RenderIndexedTriList__15cPS2GraphicsManiiPCUcPC8t3VectorPC8t2VectorPC5tARGBRC8t3Vector);
#ifdef SKIP_ASM
// Draws an indexed triangle list (the PSP cUIVector::render2D's call) straight to the GS: the vertices are moved
// by offset and projected through the screen matrix (0x6B30) on VU0. Textured (a texture is set) they carry
// their uvs and half their colour; untextured, flat colour with half alpha.
// 98.78%: registers of the textured packet header differ (see docs/problematic_functions.md).
void cPS2GraphicsMan::RenderIndexedTriList(int numTriangles, int numVertices, const unsigned char* triangles,
                                           const t3Vector* positions, const t2Vector* uvs, const tARGB* colours,
                                           const t3Vector& offset)
{
    CurrentDrawState()->m_bitGroups[0] =
        (CurrentDrawState()->m_bitGroups[0] & ~DS_VIFCODESTATE_BITS) | (VIFCODE_OBJECT << DS_VIFCODESTATE_SHIFT);
    CurrentDrawState()->DMADataPtr(0);
    if (NetMatrixValid == 0) {
        ComputeNetMatrix();
    }
    t4Matrix* matrix = static_cast<t4Matrix*>(gpScratchpadWork);
    matrix->setIdentity();
    float one = 1.0f;
    matrix->translate(t4Vector(offset.Vector.X, offset.Vector.Y, offset.Vector.Z, one));
    *matrix = *matrix * ScreenNetMatrix;
    unsigned long* start = VifPtr;
    unsigned long* packet = UNCACHED_ACCEL(unsigned long*, start);
    if (CurrentDrawState()->m_textureState.m_texid[0] >= 0) {
        // 9 words a triangle, plus one to pad an odd count to a whole quadword. qwords holds the padding term
        // first, so the padding test after the loop computes it again, as retail does.
        int qwords = numTriangles & 1;
        qwords += numTriangles * 9 / 2;
        packet[0] = (qwords + 4) | DMA_TAG_CNT;
        packet[1] = 0;
        packet[2] = 0;
        packet[3] = static_cast<unsigned long>((qwords + 3) | static_cast<unsigned int>(VIF_DIRECT)) << 32;
        packet[4] = SCE_GIF_SET_TAG(1, 0, 0, 0, SCE_GIF_PACKED, 1);
        packet[5] = SCE_GIF_PACKED_AD;
        packet[6] = 0x5B;
        packet[7] = 0;
        packet[8] = SCE_GIF_SET_TAG(numTriangles, 1, 0, 0, SCE_GIF_REGLIST, 9);
        packet[9] = 0x512512512;
        packet += 10;
        for (int i = 0; i < numTriangles; i++) {
            int index = triangles[i];
            t4Vector screen = *matrix * t4Vector(positions[index], 1.0f);
            screen /= screen.Vector.W;
            const int* uv = reinterpret_cast<const int*>(&uvs[index]);
            packet[0] = static_cast<long>(uv[0]) | static_cast<long>(uv[1]) << 32;
            const tARGB& colour = colours[index];
            packet[1] = static_cast<long>(static_cast<int>(colour.R * 0.5f)) |
                        static_cast<long>(static_cast<int>(colour.G * 0.5f)) << 8 |
                        static_cast<long>(static_cast<int>(colour.B * 0.5f)) << 16 |
                        static_cast<long>(static_cast<int>(colour.A * 0.5f)) << 24 |
                        static_cast<unsigned long>(DrawString3D_bits(one)) << 32;
            packet[2] = static_cast<long>(static_cast<int>(screen.Vector.X)) |
                        static_cast<long>(static_cast<int>(screen.Vector.Y)) << 16 |
                        static_cast<unsigned long>(static_cast<int>(screen.Vector.Z)) << 32;
            packet += 3;
        }
        if (numTriangles & 1) {
            packet[0] = 0;
            packet += 1;
        }
    } else {
        int qwords = numTriangles * 3;
        packet[0] = (qwords + 4) | DMA_TAG_CNT;
        packet[1] = 0;
        packet[2] = 0;
        packet[3] = static_cast<unsigned long>((qwords + 3) | static_cast<unsigned int>(VIF_DIRECT)) << 32;
        packet[4] = SCE_GIF_SET_TAG(1, 0, 0, 0, SCE_GIF_PACKED, 1);
        packet[5] = SCE_GIF_PACKED_AD;
        packet[6] = 0x4B;
        packet[7] = 0;
        packet[8] = SCE_GIF_SET_TAG(numTriangles, 1, 0, 0, SCE_GIF_REGLIST, 6);
        packet[9] = 0x515151;
        packet += 10;
        for (int i = 0; i < numTriangles * 3; i++) {
            int index = triangles[i];
            t4Vector screen = *matrix * t4Vector(positions[index], 1.0f);
            screen /= screen.Vector.W;
            const tARGB& colour = colours[index];
            packet[0] = static_cast<long>(static_cast<int>(colour.R)) | static_cast<long>(static_cast<int>(colour.G)) << 8 |
                        static_cast<long>(static_cast<int>(colour.B)) << 16 |
                        static_cast<long>(static_cast<int>(colour.A * 0.5f)) << 24 |
                        static_cast<unsigned long>(DrawString3D_bits(one)) << 32;
            packet[1] = static_cast<long>(static_cast<int>(screen.Vector.X)) |
                        static_cast<long>(static_cast<int>(screen.Vector.Y)) << 16 |
                        static_cast<unsigned long>(static_cast<int>(screen.Vector.Z)) << 32;
            packet += 2;
        }
    }
    VifPtr = reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(packet) & 0x0FFFFFFF);
    AddDMAToWorld(start, VifPtr, false);
    VifPtr += 2;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", BeginMenuVertices__15cPS2GraphicsMani);
#ifdef SKIP_ASM
 // VU1 micro addresses (absolute, no relocation)

 // chooses between the two microprograms; cleared when a packet starts

// Starts a menu vertex packet of numVertices vertices (tBxVertex, 0x30 bytes each) and returns where
// the caller writes them; EndMenuVertices closes it.
tBxVertex* cPS2GraphicsMan::BeginMenuVertices(int numVertices)
{
    unsigned int microAddr = (gMenuMicroProgram != 0 ? reinterpret_cast<unsigned int>(Vu1MenuStripAltEntry) : reinterpret_cast<unsigned int>(Vu1MenuStripEntry)) >> 3;
    gMenuMicroProgram = 0;
    m_pCurrentDrawState->m_bitGroups[0] =
        (m_pCurrentDrawState->m_bitGroups[0] & ~DS_VIFCODESTATE_BITS) | (VIFCODE_OBJECT << DS_VIFCODESTATE_SHIFT);
    m_pCurrentDrawState->m_bitGroups[3] &= ~DS_DMADATAPTR_BITS;
    if (NetMatrixValid == 0) {
        ComputeNetMatrix();
    }
    int gsReg0;
    int tag;
    if (m_pCurrentDrawState->m_textureState.m_texid[0] >= 0) {
        gsReg0 = 0x5C;
        tag = 0x412;
    } else {
        gsReg0 = 0x4C;
        tag = 0x41F;
    }
    unsigned long* start = VifPtr;
    mInPlaceTriListVifStart = start;
    mInPlaceTriListVifSPR = SPRMan->GetBuffer(reinterpret_cast<char*>(start), -1, 0);
    reinterpret_cast<unsigned long*>(mInPlaceTriListVifSPR)[0] = (numVertices * 3 + 4) | DMA_TAG_CNT;
    reinterpret_cast<unsigned long*>(mInPlaceTriListVifSPR)[1] = 0;
    reinterpret_cast<unsigned long*>(mInPlaceTriListVifSPR)[2] = 0;
    reinterpret_cast<unsigned long*>(mInPlaceTriListVifSPR)[3] =
        static_cast<unsigned long>((numVertices * 3 + 2) << 16 | 0x6C008000U) << 32;
    unsigned long prim = SCE_GIF_SET_TAG(0, 0, 1, gsReg0, SCE_GIF_PACKED, 0);
    reinterpret_cast<unsigned long*>(mInPlaceTriListVifSPR)[4] =
        static_cast<unsigned long>(numVertices | 0x8000) | prim | SCE_GIF_SET_TAG(0, 0, 0, 0, SCE_GIF_PACKED, 3);
    reinterpret_cast<unsigned long*>(mInPlaceTriListVifSPR)[5] = tag;
    reinterpret_cast<unsigned long*>(mInPlaceTriListVifSPR)[6] = static_cast<long>(numVertices) * 3;
    reinterpret_cast<unsigned long*>(mInPlaceTriListVifSPR)[7] = 0;
    unsigned long* words = reinterpret_cast<unsigned long*>(mInPlaceTriListVifSPR) + 8;
    mInPlaceTriListVifSPR = reinterpret_cast<char*>(words + numVertices * 6);
    reinterpret_cast<unsigned long*>(mInPlaceTriListVifSPR)[0] = 0;
    reinterpret_cast<unsigned long*>(mInPlaceTriListVifSPR)[1] = static_cast<unsigned long>(microAddr | VIF_MSCAL) << 32;
    mInPlaceTriListVifSPR += 0x10;
    tBxVertex* vertices = reinterpret_cast<tBxVertex*>(words);
    return vertices;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", EndMenuVertices__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// Closes the packet BeginMenuVertices started: pads it to a quadword, queues it and clears the pending menu packet.
void cPS2GraphicsMan::EndMenuVertices()
{
    unsigned long* end = reinterpret_cast<unsigned long*>(SPRMan->FlushTo(mInPlaceTriListVifSPR, 4));
    VifPtr = end;
    unsigned long* start = mInPlaceTriListVifStart;
    AddDMAToWorld(start, end, false);
    VifPtr += 2;
    m_pCurrentDrawState->m_bitGroups[0] &= ~DS_VIFCODESTATE_BITS;
    m_pCurrentDrawState->m_bitGroups[3] &= ~DS_DMADATAPTR_BITS;
    mInPlaceTriListVifStart = 0;
    mInPlaceTriListVifSPR = 0;
}
#endif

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

#ifdef SKIP_ASM
extern char D_70[]; // VU1 micro addresses 0x70 and 0x80 (absolute in retail, no relocation)
extern char D_80[];
extern char Vu1CharMorphEntry[]; // VU1 micro address 0x398 in draw type 7's image: the morph program (descriptive name)

// The character models' matrix upload (DrawCharModel, DrawCharShadowModel): count matrices from matrices (by ids) unpacked to VU memory, then the
// microprogram calls. No PSP counterpart (DevvyDont's inline).
static inline void DrawCharShadowModel_matrices(unsigned long*& p, const t4Matrix* matrices, int count, const int* ids)
{
    unsigned long* q = p;
    q[0] = static_cast<long>(((count << 2) + 2) | 0x10000000);
    q[1] = 0;
    q[2] = static_cast<unsigned long>(VIF_FLUSHE) << 32;
    q[3] = static_cast<unsigned long>(static_cast<unsigned int>((count << 18) | 0x6C000011)) << 32 | (VIF_STCYCL | 0x101);
    q += 4;
    for (int k = 0; k < count; k++) {
        *reinterpret_cast<t4Matrix*>(q) = matrices[ids[k]];
        q += 8;
    }
    q[0] = static_cast<unsigned long>(count) << 32 | 0x600103FF;
    q[1] = static_cast<unsigned long>(VU_ADDR(D_80) | VIF_MSCAL) |
           static_cast<unsigned long>(VU_ADDR(D_70) | VIF_MSCAL) << 32;
    q += 2;
    p = q;
}

// The depth-sort key of v, inline: CalcSortZ's VU0 sequence on a copy. No PSP counterpart (DevvyDont's inline);
// retail inlines it in DrawCharModel.
static inline int DrawCharModel_sortKey(cPS2GraphicsMan* gm, t4Vector v)
{
    long sortZ;
    if (gm->NetMatrixValid == 0) {
        gm->ComputeNetMatrix();
    }
    __asm__ __volatile__("lqc2      $vf5, %1\n"
                         "lqc2      $vf10, %2\n"
                         "lqc2      $vf1, 0x0(%3)\n"
                         "lqc2      $vf2, 0x10(%3)\n"
                         "lqc2      $vf3, 0x20(%3)\n"
                         "lqc2      $vf4, 0x30(%3)\n"
                         "vmulax.xyzw ACC, $vf1, $vf10x\n"
                         "vmadday.xyzw ACC, $vf2, $vf10y\n"
                         "vmaddaz.xyzw ACC, $vf3, $vf10z\n"
                         "vmaddw.xyzw $vf11, $vf4, $vf10w\n"
                         "vmulw.w    $vf11, $vf11, $vf5w\n"
                         "vmaxx.w    $vf11, $vf11, $vf0x\n"
                         "vminix.w   $vf11, $vf11, $vf5x\n"
                         "vftoi0.xyzw $vf11, $vf11\n"
                         "vmtir      $vi1, $vf11w\n"
                         "cfc2.ni    %0, $vi1\n"
                         : "=&r"(sortZ)
                         : "m"(gm->SortZScale), "m"(v), "r"(&gm->CurrentNetMatrix)
                         : "memory");
    return (int)sortZ;
}

// The specular blend for context 1 unless cRenderToggles disables it. No PSP counterpart (DevvyDont's inline).
// Sets a width-bit field at shift in one draw-state word (DevvyDont's SetField form).
static inline void DrawCharModel_field(int& word, int shift, int width, int value)
{
    int mask = ((1 << width) - 1) << shift;
    word = (word & ~mask) | ((value << shift) & mask);
}

static inline void DrawCharModel_specular(cPS2GraphicsMan* gm)
{
    if (cRenderToggles::m_DisableCharacterSpecular == 0) {
        DrawCharModel_field(gm->m_pCurrentDrawState->m_bitGroups[1], DS_ABLEND_SHIFT + 5, 5, GM_SRCxDST_ALPHA__DSTxONE);
    } else {
        DrawCharModel_field(gm->m_pCurrentDrawState->m_bitGroups[1], DS_ABLEND_SHIFT + 5, 5, GM_SRCxZERO__DSTxONE);
    }
}

#endif

INCLUDE_ASM("render/ps2graphicsman", DrawCharModel__15cPS2GraphicsManPC15tMdfModelHeaderPCcfbi);
#ifdef SKIP_ASM
// Draws a character model (DevvyDont: DrawCharModel) unless player strips are off: pushes the draw state, starts
// the batch, sorts by the root bone's depth and, per material, sets the texture and blend (alpha materials blend
// with their fixed alpha and depth-sort; shadow passes are flat) and queues the material's tracks: plain ones as
// one packet each, morphed ones (0x100) with the weights of the morph targets above 0.01.
void cPS2GraphicsMan::DrawCharModel(const tMdfModelHeader* header, const char* data, float scale, bool flag,
                                    int unknown)
{
    // The function-scope declarations, their order and which loops share them were found by the random permuter
    // (2026-12-13); retail's spill-slot order depends on them. To be tidied in the cleanup pass.
    unsigned long* start;
    unsigned short* first;
    int k;
    int numWeights;
    tMdfKey* key;
    tMdfTrack* track;
    int even;
    unsigned long* end;
    unsigned int program;
    tMdfTrack* tracksEnd;
    float* weights;
    int weighted;
    int j;
    int refIndex;
    tMpfMatrixBlock* refs;
    unsigned long* packet;
    if (cRenderToggles::m_DisablePlayerStrips == 0) {
        PushDrawState();
        InitCharMatrices(1.0f);
        if (NetMatrixValid == 0) {
            ComputeNetMatrix();
        }
        const tMdfMaterial* material = reinterpret_cast<const tMdfMaterial*>(header->mOffsetMaterialGroups + data);
        refIndex = 0;
        t4Matrix* matrices = BlendedMatrixBuffer;
        SetTexture(GetCharSpecID(material->EnvMap), 1);
        m_pCurrentDrawState->clampMode(GM_CLAMP_CLAMPU_CLAMPV, DS_CONTEXT_1);
        int sortRef = 0x400 < DrawCharModel_sortKey(this, static_cast<t4Vector&>(matrices->Rows.Offset)) + 0x10
                          ? 0x400
                          : DrawCharModel_sortKey(this, static_cast<t4Vector&>(matrices->Rows.Offset)) + 0x10;
        if (flag) {
            DrawCharModel_field(m_pCurrentDrawState->m_bitGroups[0], DS_ALPHAFIX_SHIFT + 8, 8, 0);
            DrawCharModel_field(m_pCurrentDrawState->m_bitGroups[1], DS_ABLEND_SHIFT, 5, GM_SRCxSRC_ALPHA__DSTxONE);
            DrawCharModel_specular(this);
            DrawCharModel_field(m_pCurrentDrawState->m_bitGroups[1], DS_ASORT_SHIFT, 2, GM_SORT_TRANSLUCENT);
            DrawCharModel_field(m_pCurrentDrawState->m_bitGroups[2], DS_ALPHASORTKEY_SHIFT, 19, sortRef);
            DrawCharModel_field(m_pCurrentDrawState->m_bitGroups[1], DS_ZTEST_SHIFT, 2, GM_DEPTH_GREATER_EQUAL);
            DrawCharModel_field(m_pCurrentDrawState->m_bitGroups[1], DS_ATEST_SHIFT, 2, GM_ATEST_NONE);
            DrawCharModel_field(m_pCurrentDrawState->m_bitGroups[1], DS_ATESTREF_SHIFT, 8, 20);
        }
        for (int i = 0; i < header->mNumMaterialGroups; i++) {
            SetTextureFunction(material->TextureId, 3);
            SetTexture(material->TextureId, 0);
            if (!flag) {
                if (material->Flags & 0x8000) {
                    DrawCharModel_field(m_pCurrentDrawState->m_bitGroups[1], DS_ABLEND_SHIFT, 5, GM_SRCxSRC_ALPHA__DSTxONE_MINUS_SRC_ALPHA);
                    DrawCharModel_field(m_pCurrentDrawState->m_bitGroups[0], DS_ALPHAFIX_SHIFT + 8, 8, static_cast<unsigned char>(material->Alpha));
                    DrawCharModel_field(m_pCurrentDrawState->m_bitGroups[1], DS_ABLEND_SHIFT + 5, 5, GM_SRCxFIX__DSTxONE);
                    DrawCharModel_field(m_pCurrentDrawState->m_bitGroups[1], DS_ASORT_SHIFT, 2, GM_SORT_TRANSLUCENT);
                    DrawCharModel_field(m_pCurrentDrawState->m_bitGroups[2], DS_ALPHASORTKEY_SHIFT, 19, sortRef);
                    DrawCharModel_field(m_pCurrentDrawState->m_bitGroups[1], DS_ZTEST_SHIFT, 2, GM_DEPTH_GREATER_EQUAL);
                    DrawCharModel_field(m_pCurrentDrawState->m_bitGroups[1], DS_ATEST_SHIFT, 2, GM_ATEST_GREATER);
                    DrawCharModel_field(m_pCurrentDrawState->m_bitGroups[1], DS_ATESTREF_SHIFT, 8, 92);
                } else {
                    DrawCharModel_field(m_pCurrentDrawState->m_bitGroups[1], DS_ABLEND_SHIFT, 5, GM_SRCxONE__DSTxZERO);
                    DrawCharModel_field(m_pCurrentDrawState->m_bitGroups[0], DS_ALPHAFIX_SHIFT + 8, 8, 0);
                    DrawCharModel_specular(this);
                    DrawCharModel_field(m_pCurrentDrawState->m_bitGroups[1], DS_ASORT_SHIFT, 2, GM_SORT_OPAQUE);
                    DrawCharModel_field(m_pCurrentDrawState->m_bitGroups[2], DS_ALPHASORTKEY_SHIFT, 19, 0);
                    DrawCharModel_field(m_pCurrentDrawState->m_bitGroups[1], DS_ZTEST_SHIFT, 2, GM_DEPTH_GREATER_EQUAL);
                    DrawCharModel_field(m_pCurrentDrawState->m_bitGroups[1], DS_ATEST_SHIFT, 2, GM_ATEST_NONE);
                    DrawCharModel_field(m_pCurrentDrawState->m_bitGroups[1], DS_ATESTREF_SHIFT, 8, 20);
                }
            }
            if (material->Flags & 1) {
                start = VifPtr;
                packet = UNCACHED_ACCEL(unsigned long*, start);
                tMdfTrack* tracks = material->Tracks;
                tracksEnd = tracks + material->NumTracks;
                refs = &header->mpWeightRefs[refIndex];
                for (track = tracks; track != tracksEnd; refs++, ++track) {
                    DrawCharShadowModel_matrices(packet, matrices, refs->Count, refs->Ids);
                    packet[0] = static_cast<unsigned long>(static_cast<unsigned int>(track->Keys->Unknown0)) << 32 |
                                DMA_TAG_CALL;
                    packet[1] = 0;
                    packet += 2;
                }
                unsigned long* end = reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(packet) & 0x0FFFFFFF);
                VifPtr = end;
                // AddDMAToWorld written out: the inline call moves two stack slots in this function.
                cPS2DeferManager* deferMan = mpDeferMan;
                sDrawState* drawState = m_pCurrentDrawState;
                if (deferMan->mNumSubmitDMA < 0xA28) {
                    drawState->m_bitGroups[2] =
                        (drawState->m_bitGroups[2] & ~DS_VIEWPORT_BITS) | (deferMan->mActivePortIndex & DS_VIEWPORT_BITS);
                    int unknown1C = deferMan->mCurViewState;
                    tDeferPacket* entry = reinterpret_cast<tDeferPacket*>(
                        (deferMan->mNumSubmitDMA++ << 7) + (reinterpret_cast<unsigned int>(deferMan->Packets) | 0x30000000));
                    entry->DrawState = *drawState;
                    entry->Start = start;
                    entry->End = end;
                    entry->ViewState = unknown1C;
                    entry->Flag = false;
                }
                VifPtr += 2;
            } else if (material->Flags & 0x100) {
                unsigned long* start = VifPtr;
                unsigned long* packet = UNCACHED_ACCEL(unsigned long*, start);
                program = reinterpret_cast<unsigned int>(Vu1CharMorphEntry) >> 3;
                numWeights = header->mNumMorphTargs;
                weights = header->mpMorphWeights;
                weighted = 0;
                for (j = 0; j < numWeights; j++) {
                    if (weights[j] > 0.01f) {
                        weighted = 1;
                        break;
                    }
                }
                if (weighted) {
                    // A variable, not a literal: retail carries its bits in a register into each word.
                    float morphScale = 12800.0f;
                    tMpfMatrixBlock* refs = &header->mpWeightRefs[refIndex];
                    tMdfTrack* tracksEnd = material->Tracks + material->NumTracks;
                    for (tMdfTrack* track = material->Tracks; track != tracksEnd; refs++, track++) {
                        DrawCharShadowModel_matrices(packet, matrices, refs->Count, refs->Ids);
                        int numKeys = track->NumKeys;
                        tMdfKey* key = track->Keys;
                        even = (numKeys & 1) == 0;
                        for (k = 0; k < numKeys; k += 2, key++) {
                            first = reinterpret_cast<unsigned short*>(key->Unknown4);
                            packet[0] = static_cast<unsigned long>(static_cast<unsigned int>(key->Unknown0)) << 32 | DMA_TAG_CALL;
                            packet[1] = 0;
                            packet[2] = static_cast<unsigned long>(reinterpret_cast<unsigned int>(first)) << 32 | 0x50000001;
                            packet[3] = 0;
                            packet[4] = 0x640180B4UL << 32;
                            if (weights[0] < 0.0f) {
                                packet[5] = static_cast<unsigned long>(*reinterpret_cast<int*>(&morphScale)) << 32;
                            } else {
                                packet[5] = static_cast<long>(*reinterpret_cast<int*>(&weights[0])) |
                                            static_cast<unsigned long>(*reinterpret_cast<int*>(&morphScale)) << 32;
                            }
                            packet += 6;
                            if (even || k < numKeys - 1) {
                                key++;
                            }
                            unsigned short* second = reinterpret_cast<unsigned short*>(key->Unknown4);
                            packet[0] = static_cast<unsigned long>(static_cast<unsigned int>(key->Unknown0)) << 32 | DMA_TAG_CALL;
                            packet[1] = 0;
                            packet[2] = static_cast<unsigned long>(reinterpret_cast<unsigned int>(second)) << 32 | 0x50000001;
                            packet[3] = 0;
                            packet[4] = 0x640180B4UL << 32 | 0x11000000;
                            if (weights[0] < 0.0f) {
                                packet[5] = static_cast<unsigned long>(*reinterpret_cast<int*>(&morphScale)) << 32;
                            } else {
                                packet[5] = static_cast<long>(*reinterpret_cast<int*>(&weights[0])) |
                                            static_cast<unsigned long>(*reinterpret_cast<int*>(&morphScale)) << 32;
                            }
                            packet += 6;
                            for (int j = 1; j < numWeights; j++) {
                                first += (*first + 1) * 8;
                                second += (*second + 1) * 8;
                                if (weights[j] > 0.01f) {
                                    packet[0] = static_cast<unsigned long>(reinterpret_cast<unsigned int>(first)) << 32 | 0x50000001;
                                    packet[1] = 0;
                                    packet[2] = 0x640180B4UL << 32;
                                    packet[3] = static_cast<long>(*reinterpret_cast<int*>(&weights[j])) |
                                                static_cast<unsigned long>(*reinterpret_cast<int*>(&morphScale)) << 32;
                                    packet[4] = static_cast<unsigned long>(reinterpret_cast<unsigned int>(second)) << 32 | 0x50000001;
                                    packet[5] = 0;
                                    packet[6] = 0x640180B4UL << 32;
                                    packet[7] = static_cast<long>(*reinterpret_cast<int*>(&weights[j])) |
                                                static_cast<unsigned long>(*reinterpret_cast<int*>(&morphScale)) << 32;
                                    packet += 8;
                                }
                            }
                            packet[0] = DMA_TAG_CNT | 1;
                            packet[1] = 0;
                            packet[2] = static_cast<unsigned long>(program | VIF_MSCAL) << 32 | 0x11000000;
                            packet[3] = static_cast<unsigned long>(program | VIF_MSCAL) << 32 | 0x11000000;
                            packet += 4;
                        }
                    }
                } else {
                    tMpfMatrixBlock* refs = &header->mpWeightRefs[refIndex];
                    tMdfTrack* tracksEnd = material->Tracks + material->NumTracks;
                    for (tMdfTrack* track = material->Tracks; track != tracksEnd; refs++, track++) {
                        DrawCharShadowModel_matrices(packet, matrices, refs->Count, refs->Ids);
                        key = track->Keys;
                        tMdfKey* keysEnd = key + track->NumKeys;
                        packet[0] = static_cast<unsigned long>(static_cast<unsigned int>(key->Unknown0)) << 32 | DMA_TAG_CALL;
                        packet[1] = 0;
                        packet += 2;
                        for (key++; key != keysEnd; key++) {
                            packet[0] = static_cast<unsigned long>(static_cast<unsigned int>(key->Unknown0)) << 32 | 0x50000001;
                            packet[1] = 0;
                            packet[2] = 0x11000000UL << 32;
                            packet[3] = static_cast<unsigned long>(program | VIF_MSCAL) << 32;
                            packet += 4;
                        }
                        packet[0] = DMA_TAG_CNT | 1;
                        packet[1] = 0;
                        packet[2] = 0x11000000UL << 32;
                        packet[3] = static_cast<unsigned long>(program | VIF_MSCAL) << 32;
                        packet += 4;
                    }
                }
                end = reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(packet) & 0x0FFFFFFF);
                VifPtr = end;
                AddDMAToWorld(start, end, false);
                VifPtr += 2;
            }
            refIndex += material->NumTracks;
            material++;
        }
        PopDrawState();
        m_pCurrentDrawState->vifCodeState(VIFCODE_EMPTY);
        m_pCurrentDrawState->DMADataPtr(0);
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", DrawCharShadowModel__15cPS2GraphicsManPC15tMdfModelHeaderPCcRC5tARGB);
#ifdef SKIP_ASM
// DrawCharShadowModel's per-material GIF header: the shade as the vertex colour (scaled by 128, Q = 1). No PSP
// counterpart (DevvyDont's inline; retail needs it to keep the packet pointer in memory).
static inline void DrawCharShadowModel_colour(unsigned long*& p, const tARGB& shade)
{
    float one = 1.0f;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x5000000211000000;
    p[4] = SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1);
    p[5] = SCE_GIF_PACKED_AD;
    p[6] = static_cast<unsigned long>(static_cast<int>(shade.R * 128.0f)) |
           static_cast<unsigned long>(static_cast<int>(shade.G * 128.0f)) << 8 |
           static_cast<unsigned long>(static_cast<int>(shade.B * 128.0f)) << 16 |
           static_cast<unsigned long>(static_cast<int>(shade.A * 128.0f)) << 24 |
           static_cast<unsigned long>(reinterpret_cast<unsigned int&>(one)) << 32;
    p[7] = SCE_GS_RGBAQ;
    p += 8;
}

// Draws a character model flat in shade, as its shadow: an untextured, fixed-alpha draw state, then for each
// material flagged 1 a colour header and the blended matrices of each of its tracks. Ported from DevvyDont's
// matching body.
void cPS2GraphicsMan::DrawCharShadowModel(const tMdfModelHeader* header, const char* data, const tARGB& shade)
{
    unsigned long* start = VifPtr;
    unsigned long* packet = UNCACHED_ACCEL(unsigned long*, start);
    m_pCurrentDrawState->clampMode(GM_CLAMP_CLAMPU_CLAMPV, DS_CONTEXT_1);
    m_pCurrentDrawState->blendMode(GM_SRCxONE__DSTxZERO);
    int refIndex = 0;
    m_pCurrentDrawState->blendMode(GM_SRCxFIX__DSTxONE_MINUS_FIX, DS_CONTEXT_1);
    m_pCurrentDrawState->alphaFix(0x64, 1);
    m_pCurrentDrawState->depthTestMode(GM_DEPTH_ALWAYS);
    m_pCurrentDrawState->alphaTestMode(GM_ATEST_GREATER);
    m_pCurrentDrawState->alphaTestRef(0x14);
    m_pCurrentDrawState->m_textureState.m_texid[0] = -1;
    m_pCurrentDrawState->m_textureState.m_texid[1] = -1;
    const tMdfMaterial* material = reinterpret_cast<const tMdfMaterial*>(data + header->mOffsetMaterialGroups);
    for (int i = 0; i < header->mNumMaterialGroups; i++, material++) {
        if (material->Flags & 1) {
            packet[0] = DMA_TAG_CNT | 3;
            DrawCharShadowModel_colour(packet, shade);
            tMpfMatrixBlock* refs = &header->mpWeightRefs[refIndex];
            for (int j = 0; j < material->NumTracks; j++, refs++) {
                DrawCharShadowModel_matrices(packet, BlendedMatrixBuffer, refs->Count, refs->Ids);
                packet[0] = static_cast<unsigned long>(
                                static_cast<unsigned int>(material->Tracks[j].Keys->Unknown0)) << 32 |
                            DMA_TAG_CALL;
                packet[1] = 0;
                packet += 2;
            }
        }
        refIndex += material->NumTracks;
    }
    VifPtr = reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(packet) & 0x0FFFFFFF);
    AddDMAToWorld(start, VifPtr, true);
    VifPtr += 2;
    m_pCurrentDrawState->vifCodeState(VIFCODE_EMPTY);
    m_pCurrentDrawState->DMADataPtr(0);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetShadowCharMatrices__15cPS2GraphicsManRC8t4MatrixRC8t4VectorT2);
#ifdef SKIP_ASM
// Slot 101. Writes a DMA ret packet (seven quadwords: VIF codes, the matrix and the two vectors) through the
// uncached segment and points the current draw state at it.
void cPS2GraphicsMan::SetShadowCharMatrices(const t4Matrix& matrix, const t4Vector& v1, const t4Vector& v2)
{
    unsigned long* start = VifPtr;
    unsigned long* p = UNCACHED_ACCEL(unsigned long*, start);
    p[0] = DMA_TAG_RET | 7;
    p[1] = 0;
    p[2] = static_cast<unsigned long>(VIF_FLUSHE) << 32;
    p[3] = 0x6C06000000000000;
    *reinterpret_cast<t4Matrix*>(p + 4) = matrix;
    *reinterpret_cast<t4Vector*>(p + 12) = v1;
    *reinterpret_cast<t4Vector*>(p + 14) = v2;
    p += 16;
    VifPtr = reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(p) & 0x0FFFFFFF);
    m_pCurrentDrawState->m_bitGroups[0] =
        (m_pCurrentDrawState->m_bitGroups[0] & ~DS_VIFCODESTATE_BITS) | (VIFCODE_SHADOW << DS_VIFCODESTATE_SHIFT);
    m_pCurrentDrawState->m_bitGroups[3] =
        (m_pCurrentDrawState->m_bitGroups[3] & ~DS_DMADATAPTR_BITS) | (reinterpret_cast<unsigned int>(start) & DS_DMADATAPTR_BITS);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", EnumerateDisplayModes__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// 88.54% (same behaviour): the 0x90 and bpp 0x94 words are addressed differently (see
// docs/problematic_functions.md).
// PSP name: the PS2 build also calls it from Init (slot 2). Names each mode "WxHxBPP (size k)".
void cPS2GraphicsMan::EnumerateDisplayModes()
{
    NumDisplayModes = 8;
    DisplayModes = modes;
    for (int i = 0; i < NumDisplayModes; i++) {
        const tDisplayMode& mode = modes[i];
        int bpp = mode.FramePSM == SCE_GS_PSMCT16 ? 16 : (mode.FramePSM == SCE_GS_PSMCT24 ? 24 : 32);
        float size = (GetBufferBlocks(modes[i].FrameWidth, modes[i].FrameHeight, modes[i].DisplayPSM,
                                    modes[i].FramePSM, modes[i].ZPSM) << 8) / 1024.0f;
        sprintf(modes[i].Name, "%dx%dx%d (%.2fk)", modes[i].FrameWidth, modes[i].FrameHeight, bpp, size);
    }
}
#endif

INCLUDE_RODATA("render/ps2graphicsman", D_00492878);

INCLUDE_RODATA("render/ps2graphicsman", D_00492888);

INCLUDE_RODATA("render/ps2graphicsman", D_00492898);

INCLUDE_RODATA("render/ps2graphicsman", D_004928D8);

INCLUDE_RODATA("render/ps2graphicsman", D_004928E8);

INCLUDE_ASM("render/ps2graphicsman", GetBufferBlocks__15cPS2GraphicsManiiiii);
#ifdef SKIP_ASM
// The GS memory two frame buffers and a z buffer of this size take, in 256-byte blocks (2048-pixel pages
// times 32): 32- and 24-bit formats fit 64x32 pixels in a page, 16-bit ones 64x64.
int cPS2GraphicsMan::GetBufferBlocks(int width, int height, int psm1, int psm2, int zpsm)
{
    int pagesWide = (width + 63) >> 6;
    int pages1;
    switch (psm1) {
    case SCE_GS_PSMCT32:
    case SCE_GS_PSMCT24:
    case SCE_GS_PSMZ32:
    case SCE_GS_PSMZ24:
        pages1 = pagesWide * ((height + 31) >> 5);
        break;
    case SCE_GS_PSMCT16:
    case SCE_GS_PSMCT16S:
    case SCE_GS_PSMZ16:
    case SCE_GS_PSMZ16S:
        pages1 = pagesWide * ((height + 63) >> 6);
        break;
    default:
        pages1 = 0;
        break;
    }
    int pages2;
    switch (psm2) {
    case SCE_GS_PSMCT32:
    case SCE_GS_PSMCT24:
    case SCE_GS_PSMZ32:
    case SCE_GS_PSMZ24:
        pages2 = pagesWide * ((height + 31) >> 5);
        break;
    case SCE_GS_PSMCT16:
    case SCE_GS_PSMCT16S:
    case SCE_GS_PSMZ16:
    case SCE_GS_PSMZ16S:
        pages2 = pagesWide * ((height + 63) >> 6);
        break;
    default:
        pages2 = 0;
        break;
    }
    int pagesZ;
    switch (zpsm) {
    case SCE_GS_PSMZ32:
    case SCE_GS_PSMZ24:
        pagesZ = pagesWide * ((height + 31) >> 5);
        break;
    case SCE_GS_PSMZ16:
    case SCE_GS_PSMZ16S:
        pagesZ = pagesWide * ((height + 63) >> 6);
        break;
    default:
        pagesZ = 0;
        break;
    }
    return (pages1 + pages2 + pagesZ) * 32;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", IsZFormatCompatible__15cPS2GraphicsManii);
#ifdef SKIP_ASM
// GS formats: 32-, 24-bit and 16S colour go with a 32-, 24-bit or 16S z buffer, 16-bit colour with a 16-bit one.
bool cPS2GraphicsMan::IsZFormatCompatible(int frameFormat, int zFormat)
{
    switch (frameFormat) {
    case SCE_GS_PSMCT32:
    case SCE_GS_PSMCT24:
    case SCE_GS_PSMCT16S:
    case SCE_GS_PSMZ32:
    case SCE_GS_PSMZ24:
    case SCE_GS_PSMZ16S:
        if (zFormat == SCE_GS_PSMZ32 || zFormat == SCE_GS_PSMZ24 || zFormat == SCE_GS_PSMZ16S) {
            return true;
        }
        break;
    case SCE_GS_PSMCT16:
    case SCE_GS_PSMZ16:
        if (zFormat == SCE_GS_PSMZ16) {
            return true;
        }
        break;
    }
    return false;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", ApplyDisplayMode__15cPS2GraphicsManUiUiUiUiUiUiUisssb);
#ifdef SKIP_ASM
// Ported from DevvyDont's applyDisplayMode.
bool cPS2GraphicsMan::ApplyDisplayMode(unsigned int displayWidth, unsigned int displayHeight, unsigned int frameWidth,
                                    unsigned int frameHeight, unsigned int displayFormat, unsigned int frameFormat,
                                    unsigned int zFormat, short resetMode, short interlace, short fieldMode, bool dtv)
{
    if (!IsZFormatCompatible(frameFormat, zFormat)) {
        return false;
    }
    DisplayHeight = displayHeight;
    FrameWidth = frameWidth;
    FrameHeight = frameHeight;
    mFramePSM = frameFormat;
    mDisplayPSM = displayFormat;
    mZPSM = zFormat;
    Interlace = interlace;
    FieldMode = fieldMode;
    m_iRenderFrame = 0;
    DisplayWidth = displayWidth;
    OutputMode = SCE_GS_NTSC;
    mDTV = dtv;
    DisplayMagV = 0;
    switch (displayWidth) {
    case 256:
        DisplayMagH = 9;
        break;
    case 320:
        DisplayMagH = 7;
        break;
    case 384:
        DisplayMagH = 6;
        break;
    case 512:
        DisplayMagH = 4;
        break;
    case 640:
        DisplayMagH = 3;
        break;
    }
    FrameBufferWidth = (FrameWidth + 0x3F) >> 6;
    DisplayBufferWidth = (static_cast<unsigned int>(DisplayWidth) + 0x3F) >> 6;
    switch (mDisplayPSM) {
    case SCE_GS_PSMCT32:
    case SCE_GS_PSMCT24:
    case SCE_GS_PSMZ32:
    case SCE_GS_PSMZ24:
        DitherEnable = 0;
        DisplayBufferPages = static_cast<unsigned int>(DisplayBufferWidth) * ((static_cast<unsigned int>(DisplayHeight) + 0x1F) >> 5);
        break;
    case SCE_GS_PSMCT16:
    case SCE_GS_PSMCT16S:
    case SCE_GS_PSMZ16:
    case SCE_GS_PSMZ16S:
        DitherEnable = 1;
        DisplayBufferPages = static_cast<unsigned int>(DisplayBufferWidth) * ((static_cast<unsigned int>(DisplayHeight) + 0x3F) >> 6);
        break;
    }
    switch (mFramePSM) {
    case SCE_GS_PSMCT32:
    case SCE_GS_PSMCT24:
    case SCE_GS_PSMZ32:
    case SCE_GS_PSMZ24:
        FrameBufferPages = FrameBufferWidth * ((FrameHeight + 0x1F) >> 5);
        break;
    case SCE_GS_PSMCT16:
    case SCE_GS_PSMCT16S:
    case SCE_GS_PSMZ16:
    case SCE_GS_PSMZ16S:
        FrameBufferPages = FrameBufferWidth * ((FrameHeight + 0x3F) >> 6);
        break;
    }
    switch (static_cast<unsigned int>(mZPSM)) {
    case SCE_GS_PSMZ32:
    case SCE_GS_PSMZ24:
        ZBufferPages = FrameBufferWidth * ((FrameHeight + 0x1F) >> 5);
        break;
    case SCE_GS_PSMZ16:
    case SCE_GS_PSMZ16S:
        ZBufferPages = FrameBufferWidth * ((FrameHeight + 0x3F) >> 6);
        break;
    }
    cPS2TexMan* texMan = mTexMan;
    texMan->FlushTextureMemory();
    FrameBufferBase = texMan->AllocFrameBlock(FrameBufferPages << 13);
    DisplayBufferBase = texMan->AllocFrameBlock(DisplayBufferPages << 13);
    ZBufferPage = texMan->AllocFrameBlock(ZBufferPages << 13);
    // Both the display and frame formats PSMCT24, read as one doubleword.
    if (*reinterpret_cast<unsigned long*>(&mDisplayPSM) == ((1UL << 32) | 1)) {
        mTexMan->InitTextureMemory(FrameBufferBase << 11, static_cast<unsigned int>(DisplayWidth) * DisplayHeight +
                                                       FrameWidth * FrameHeight * 2);
    } else if (mDisplayPSM == SCE_GS_PSMCT24) {
        mTexMan->InitTextureMemory(DisplayBufferBase << 11, static_cast<unsigned int>(DisplayWidth) * DisplayHeight +
                                                       FrameWidth * FrameHeight);
    } else {
        mTexMan->InitTextureMemory(ZBufferPage << 11, FrameWidth * FrameHeight);
    }
    FlushCache(0);
    *reinterpret_cast<volatile unsigned long*>(0x12001000) = 8; // GS_CSR: clear the VSync interrupt flag
    while (!(*reinterpret_cast<volatile unsigned long*>(0x12001000) & 8)) {
    }
    *reinterpret_cast<volatile unsigned long*>(0x12001000);
    sceGsResetGraph(resetMode, Interlace, dtv ? SCE_GS_DTV480P : OutputMode, FieldMode);
    TIMER_setvideomode(dtv ? 3 : 1);
    FlipDisplayBuffers(false, true);
    return true;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetDitherMatrix__15cPS2GraphicsManPCi);
#ifdef SKIP_ASM
// Sets each dither matrix entry from fields, then clears each entry's reserved bit.
void cPS2GraphicsMan::SetDitherMatrix(const int* fields)
{
    DitherMatrix.DM00 = fields[0];
    DitherMatrix.DM01 = fields[1];
    DitherMatrix.DM02 = fields[2];
    DitherMatrix.DM03 = fields[3];
    DitherMatrix.DM10 = fields[4];
    DitherMatrix.DM11 = fields[5];
    DitherMatrix.DM12 = fields[6];
    DitherMatrix.DM13 = fields[7];
    DitherMatrix.DM20 = fields[8];
    DitherMatrix.DM21 = fields[9];
    DitherMatrix.DM22 = fields[10];
    DitherMatrix.DM23 = fields[11];
    DitherMatrix.DM30 = fields[12];
    DitherMatrix.DM31 = fields[13];
    DitherMatrix.DM32 = fields[14];
    DitherMatrix.DM33 = fields[15];
    DitherMatrix.DM00Reserved = 0;
    DitherMatrix.DM01Reserved = 0;
    DitherMatrix.DM02Reserved = 0;
    DitherMatrix.DM03Reserved = 0;
    DitherMatrix.DM10Reserved = 0;
    DitherMatrix.DM11Reserved = 0;
    DitherMatrix.DM12Reserved = 0;
    DitherMatrix.DM13Reserved = 0;
    DitherMatrix.DM20Reserved = 0;
    DitherMatrix.DM21Reserved = 0;
    DitherMatrix.DM22Reserved = 0;
    DitherMatrix.DM23Reserved = 0;
    DitherMatrix.DM30Reserved = 0;
    DitherMatrix.DM31Reserved = 0;
    DitherMatrix.DM32Reserved = 0;
    DitherMatrix.DM33Reserved = 0;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetRGBScale__15cPS2GraphicsManRC4tRGB);
#ifdef SKIP_ASM
// Each channel clamped to 0..1, 128 being 1.0.
void cPS2GraphicsMan::SetRGBScale(const tRGB& colour)
{
    RGBScale[0] = (unsigned int)(bracket(0.0f, colour.R, 1.0f) * 128.0f);
    RGBScale[1] = (unsigned int)(bracket(0.0f, colour.G, 1.0f) * 128.0f);
    RGBScale[2] = (unsigned int)(bracket(0.0f, colour.B, 1.0f) * 128.0f);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetRGBScale__15cPS2GraphicsMan);
#ifdef SKIP_ASM
tRGB cPS2GraphicsMan::GetRGBScale()
{
    float colour[3];
    colour[0] = RGBScale[0] * (1.0f / 128.0f);
    colour[1] = RGBScale[1] * (1.0f / 128.0f);
    colour[2] = RGBScale[2] * (1.0f / 128.0f);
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
    mTexMan->SetTextureMemType(memType);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", PlatformUploadTextures__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::PlatformUploadTextures()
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
    mTexMan->SetTextureMemType(memType);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", AddTexture__15cPS2GraphicsManPC5SHAPEPCc14eGMTexLockTypebi);
#ifdef SKIP_ASM
// 98.59%: the LOD clamp's minimum (registers only). See docs/problematic_functions.md.
// Makes a texture from a shape: 4 and 8 bit shapes take their palette from the attached palette shape. A shape
// with mipmaps and a mip distance set gets its LOD K from that distance.
int cPS2GraphicsMan::AddTexture(const SHAPE* shape, const char* name, eGMTexLockType lockType, bool flag, int index)
{
    int texelFormat = 0;
    int clutFormat = 0;
    const char* clut = 0;
    switch (static_cast<unsigned int>(*reinterpret_cast<const unsigned char*>(shape))) {
    case 1: {
        int next = shape->Unknown00 >> 8;
        const SHAPE* palette = next ? reinterpret_cast<const SHAPE*>(reinterpret_cast<const char*>(shape) + next) : 0;
        texelFormat = (shape->Unknown0C & 0x2000) ? 0xC : 0xB;
        clutFormat = 1;
        if (palette->Unknown0C & 0x1000) {
            clut = reinterpret_cast<const char*>(palette) + *reinterpret_cast<const int*>(palette + 1);
        } else {
            clut = reinterpret_cast<const char*>(palette + 1);
        }
        break;
    }
    case 2: {
        int next = shape->Unknown00 >> 8;
        const SHAPE* palette = next ? reinterpret_cast<const SHAPE*>(reinterpret_cast<const char*>(shape) + next) : 0;
        texelFormat = (shape->Unknown0C & 0x2000) ? 0xA : 0x9;
        clutFormat = 1;
        if (palette->Unknown0C & 0x1000) {
            clut = reinterpret_cast<const char*>(palette) + *reinterpret_cast<const int*>(palette + 1);
        } else {
            clut = reinterpret_cast<const char*>(palette + 1);
        }
        break;
    }
    case 3:
        texelFormat = 2;
        break;
    case 5:
        texelFormat = 0;
        break;
    }
    int id = AddTexture(static_cast<const char*>(INLINESHAPE_data(shape)), name, shape->width, shape->height,
                        shape->Unknown0C >> 28, texelFormat, clutFormat, clut, lockType, flag, index);
    if ((shape->Unknown0C & 0xF0000000) && *reinterpret_cast<const short*>(shape->Unknown08) != 0) {
        float distance = *reinterpret_cast<const short*>(shape->Unknown08) * (1.0f / 16384.0f);
        int k = static_cast<int>(-(log(240.0f / distance) * 1.4426950408889634) * 16.0);
        k = bracket(-0x7FF, k, -0x87);
        SetTextureFilter(id, 5, 1, 0, k);
    }
    return id;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", AddTexture__15cPS2GraphicsManPCcT1UiUiUiiiT114eGMTexLockTypebi);
#ifdef SKIP_ASM
int cPS2GraphicsMan::AddTexture(const char* data, const char* name, unsigned int width, unsigned int height,
                                unsigned int unknown, int texelFormat, int clutFormat, const char* clut,
                                eGMTexLockType lockType, bool flag, int index)
{
    int id = mTexMan->AddTexture(data, name, width, height, unknown, static_cast<eGMTexelFormat>(texelFormat),
                                  static_cast<eGMClutFormat>(clutFormat), clut, lockType, flag, index);
    TextureUsedSaved[id] = 1;
    return id;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", RemoveTexture__15cPS2GraphicsMani);
#ifdef SKIP_ASM
void cPS2GraphicsMan::RemoveTexture(int textureId)
{
    mTexMan->RemoveTexture(textureId);
    TextureUsed[textureId] = 0;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", IsValidTexture__15cPS2GraphicsMani);
#ifdef SKIP_ASM
bool cPS2GraphicsMan::IsValidTexture(int textureId)
{
    return mTexMan->IsValidTexture(textureId);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetTextureFunction__15cPS2GraphicsManii);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetTextureFunction(int textureId, int value)
{
    mTexMan->SetTextureFunction(textureId, value);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", CreateScreenGrabTexture__15cPS2GraphicsManR17tScreenGrabHandleUiUi);
#ifdef SKIP_ASM
void cPS2GraphicsMan::CreateScreenGrabTexture(tScreenGrabHandle& handle, unsigned int width, unsigned int height)
{
    handle.mTextureId = AddLockedFrameTexture(width, height, GM_TEXEL_ARGB8888);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", RemoveScreenGrabTexture__15cPS2GraphicsManR17tScreenGrabHandle);
#ifdef SKIP_ASM
void cPS2GraphicsMan::RemoveScreenGrabTexture(tScreenGrabHandle& handle)
{
    if (handle.mTextureId != -1) {
        mTexMan->UnlockTexture(handle.mTextureId);
        RemoveTexture(handle.mTextureId);
        handle.mTextureId = -1;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", TakeScreenGrab__15cPS2GraphicsManRC17tScreenGrabHandle);
#ifdef SKIP_ASM
// Copies the displayed picture into the screen grab texture (256x256 at the texture's GS address) with a
// textured sprite, then skips the next page flip.
void cPS2GraphicsMan::TakeScreenGrab(const tScreenGrabHandle& handle)
{
    PushDrawState();
    tPS2TexInfo* info = mTexMan->m_pTexInfo[handle.mTextureId].pTexInfo;
    m_pCurrentDrawState->m_bitGroups[0] &= ~DS_VIFCODESTATE_BITS;
    m_pCurrentDrawState->m_bitGroups[3] &= ~DS_DMADATAPTR_BITS;
    unsigned long* start = VifPtr;
    int page = info->mTexAddr / 32;
    int displayBase = DisplayBufferAddress << 5;
    int displayWidth = DisplayBufferWidth;
    unsigned int zBase = ZBufferPage;
    unsigned long* p = reinterpret_cast<unsigned long*>(SPRMan->GetBuffer(reinterpret_cast<char*>(VifPtr), -1, 0));
    *reinterpret_cast<u_long128*>(p) = DMA_TAG_CNT | 19;
    p[2] = 0;                                       // VIF NOP
    p[3] = 0x5000001200000000;                      // VIF DIRECT, 18 quadwords
    p += 4;
    p[0] = SCE_GIF_SET_TAG(17, 1, 0, 0, SCE_GIF_PACKED, 1);
    p[1] = SCE_GIF_PACKED_AD;
    p[2] = page | 0x40000; // FRAME_1: the texture, 256 pixels wide
    p[3] = SCE_GS_FRAME_1;
    p[4] = static_cast<unsigned long>(zBase | 0x1000000) | 0x100000000; // ZBUF_1: masked
    p[5] = SCE_GS_ZBUF_1;
    p[6] = 0x00FF000000FF0000; // SCISSOR_1: 256x256
    p[7] = SCE_GS_SCISSOR_1;
    p[8] = 0x30000; // TEST_1: depth test always
    p[9] = SCE_GS_TEST_1;
    p[10] = 0; // XYOFFSET_1
    p[11] = SCE_GS_XYOFFSET_1;
    p[12] = 0x2A; // ALPHA_1
    p[13] = SCE_GS_ALPHA_1;
    p[14] = 0x8000000080; // TEXA
    p[15] = SCE_GS_TEXA;
    p[16] = 0; // TEX1_1
    p[17] = SCE_GS_TEX1_1;
    // TEX0_1: the displayed buffer, 1024x1024
    p[18] = displayBase | (static_cast<unsigned long>(displayWidth) << 14) | 0x2A8000000;
    p[19] = SCE_GS_TEX0_1;
    p[20] = 0x116; // PRIM: textured sprite, UV coordinates
    p[21] = 0;
    {
        float q = 1.0f;
        p[22] = 0x80808080 | (static_cast<unsigned long>(*reinterpret_cast<unsigned int*>(&q)) << 32); // RGBAQ
    }
    p[23] = SCE_GS_RGBAQ;
    p += 24;
    int height = DisplayHeight;
    int width = DisplayWidth;
    p[0] = 0x80008; // UV: the first texel's centre
    p[1] = SCE_GS_UV;
    p[2] = 0xFFFF00000000; // XYZ2
    p[3] = SCE_GS_XYZ2;
    p[4] = (width * 16 - 8) | (static_cast<unsigned long>(height * 16 - 8) << 16); // UV
    p[5] = SCE_GS_UV;
    p[6] = 0xFFFF10001000; // XYZ2
    p[7] = SCE_GS_XYZ2;
    p += 8;
    p[0] = 0; // TEXFLUSH
    p[1] = SCE_GS_TEXFLUSH;
    p[2] = static_cast<unsigned long>(Scissor.X) | (static_cast<unsigned long>(Scissor.X + (Scissor.W - 1)) << 16) |
           (static_cast<unsigned long>(Scissor.Y) << 32) | (static_cast<unsigned long>(Scissor.Y + (Scissor.H - 1)) << 48);
    p[3] = SCE_GS_SCISSOR_1; // back to the scissor
    unsigned long* end = reinterpret_cast<unsigned long*>(SPRMan->FlushTo(reinterpret_cast<char*>(p + 4), 4));
    VifPtr = end;
    // AddDMAToWorld written out: retail sets the skip-flip flag before VifPtr moves past the packet, and indexes the
    // uncached packet array by shifting (DevvyDont's form); the inline gives 99.30%.
    cPS2DeferManager* deferMan = mpDeferMan;
    sDrawState* drawState = m_pCurrentDrawState;
    if (deferMan->mNumSubmitDMA < 0xA28) {
        drawState->m_bitGroups[2] =
            (drawState->m_bitGroups[2] & ~DS_VIEWPORT_BITS) | (deferMan->mActivePortIndex & DS_VIEWPORT_BITS);
        int unknown = deferMan->mCurViewState;
        tDeferPacket* packet = reinterpret_cast<tDeferPacket*>(
            (deferMan->mNumSubmitDMA++ << 7) + (reinterpret_cast<unsigned int>(deferMan->Packets) | 0x30000000));
        packet->DrawState = *drawState;
        packet->Start = start;
        packet->End = end;
        packet->ViewState = unknown;
        packet->Flag = false;
    }
    SkipNextPageFlip();
    VifPtr += 2;
    PopDrawState();
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetTextureFilter__15cPS2GraphicsManiiiii);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetTextureFilter(int textureId, int mmin, int mmag, int l, int k)
{
    mTexMan->SetTextureFilter(textureId, mmin, mmag, l, k);
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
int gMenuMicroProgram = 0;
#endif

INCLUDE_ASM("render/ps2graphicsman", SetNewTextureData__15cPS2GraphicsManiPC5SHAPEb);
#ifdef SKIP_ASM
// Replaces a texture's pixels with a shape's, as AddTexture makes them. A refpacked shape is unpacked into a
// temporary copy first.
void cPS2GraphicsMan::SetNewTextureData(int textureId, const SHAPE* shape, bool copy)
{
    int texelFormat = 0;
    const char* clut = 0;
    int clutFormat = 0;
    switch (static_cast<unsigned int>(*reinterpret_cast<const unsigned char*>(shape))) {
    case 1: {
        int next = shape->Unknown00 >> 8;
        const SHAPE* palette = next ? reinterpret_cast<const SHAPE*>(reinterpret_cast<const char*>(shape) + next) : 0;
        texelFormat = (shape->Unknown0C & 0x2000) ? 0xC : 0xB;
        clutFormat = 1;
        if (palette->Unknown0C & 0x1000) {
            clut = reinterpret_cast<const char*>(palette) + *reinterpret_cast<const int*>(palette + 1);
        } else {
            clut = reinterpret_cast<const char*>(palette + 1);
        }
        break;
    }
    case 2: {
        int next = shape->Unknown00 >> 8;
        const SHAPE* palette = next ? reinterpret_cast<const SHAPE*>(reinterpret_cast<const char*>(shape) + next) : 0;
        texelFormat = (shape->Unknown0C & 0x2000) ? 0xA : 0x9;
        clutFormat = 1;
        if (palette->Unknown0C & 0x1000) {
            clut = reinterpret_cast<const char*>(palette) + *reinterpret_cast<const int*>(palette + 1);
        } else {
            clut = reinterpret_cast<const char*>(palette + 1);
        }
        break;
    }
    case 3:
        texelFormat = 2;
        break;
    case 5:
        texelFormat = 0;
        break;
    }
    bool unpacked = false;
    SHAPE* buffer = 0;
    const unsigned char* packed = reinterpret_cast<const unsigned char*>(shape + 1);
    const char* data;
    if (packed[0] == 0x10 && packed[1] == 0xFB) {
        int size = (packed[2] << 16) | (packed[3] << 8) | packed[4];
        unpacked = true;
        buffer = reinterpret_cast<SHAPE*>(new ("unpack", 0x80000100, 0) char[size + 0x10]);
        MEM_move(buffer, shape, 0x10);
        unpack(packed, buffer + 1);
        *reinterpret_cast<unsigned char*>(buffer) &= 0x7F;
        if (buffer->Unknown0C & 0x1000) {
            data = reinterpret_cast<const char*>(buffer) + *reinterpret_cast<const int*>(buffer + 1);
        } else {
            data = reinterpret_cast<const char*>(buffer + 1);
        }
    } else {
        data = static_cast<const char*>(INLINESHAPE_data(shape));
    }
    SetNewTextureData(textureId, data, shape->width, shape->height, shape->Unknown0C >> 28, texelFormat, clutFormat,
                      clut, copy);
    if (unpacked) {
        MEM_free(buffer);
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetNewTextureData__15cPS2GraphicsManiPCcUiUiUiiiT2b);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetNewTextureData(int textureId, const char* data, unsigned int width, unsigned int height,
                                        unsigned int depth, int texelFormat, int clutFormat, const char* clut,
                                        bool copy)
{
    mTexMan->SetNewTextureData(textureId, data, width, height, depth, static_cast<eGMTexelFormat>(texelFormat),
                                static_cast<eGMClutFormat>(clutFormat), clut, copy);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", LockFrameToTexture__15cPS2GraphicsManib);
#ifdef SKIP_ASM
// Points the GS at a texture so later drawing goes into it. flag is unused on the PS2.
bool cPS2GraphicsMan::LockFrameToTexture(int textureId, bool flag)
{
    unsigned long* start = VifPtr;
    unsigned long* packet = UNCACHED_ACCEL(unsigned long*, start);
    mTexMan->AddFrameTargetPacket(textureId, packet);
    unsigned long* end = reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(packet) & 0x0FFFFFFF);
    VifPtr = end;
    AddDMAToWorld(start, end, false);
    VifPtr += 2;
    return true;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", RestoreFrameLock__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// Points the GS back at the frame buffer.
bool cPS2GraphicsMan::RestoreFrameLock()
{
    unsigned long* start = VifPtr;
    unsigned long* p = UNCACHED_ACCEL(unsigned long*, start);
    p[0] = DMA_TAG_CNT | 6;
    p[1] = 0;                  // VIF NOP
    p[2] = 0x1100000000000000; // VIF FLUSH
    p[3] = 0x5000000500000000; // VIF DIRECT, 5 quadwords
    p[4] = SCE_GIF_SET_TAG(4, 1, 0, 0, SCE_GIF_PACKED, 1);
    p[5] = SCE_GIF_PACKED_AD;
    // FRAME_1: FBP, FBW, PSM
    p[6] = static_cast<unsigned long>(FrameBufferPage) | (static_cast<unsigned long>(FrameBufferWidth) << 16) |
           (static_cast<unsigned long>(mFramePSM) << 24);
    p[7] = SCE_GS_FRAME_1;
    // SCISSOR_1 and SCISSOR_2: the scissor
    p[8] = static_cast<unsigned long>(Scissor.X) | (static_cast<unsigned long>(Scissor.X + (Scissor.W - 1)) << 16) |
           (static_cast<unsigned long>(Scissor.Y) << 32) | (static_cast<unsigned long>(Scissor.Y + (Scissor.H - 1)) << 48);
    p[9] = SCE_GS_SCISSOR_1;
    p[10] = static_cast<unsigned long>(Scissor.X) | (static_cast<unsigned long>(Scissor.X + (Scissor.W - 1)) << 16) |
            (static_cast<unsigned long>(Scissor.Y) << 32) | (static_cast<unsigned long>(Scissor.Y + (Scissor.H - 1)) << 48);
    p[11] = SCE_GS_SCISSOR_2;
    // XYOFFSET_1: the frame centred on the GS's 2048 origin
    p[12] = static_cast<unsigned long>((0x800 - (FrameWidth >> 1)) << 4) |
            (static_cast<unsigned long>((0x800 - (FrameHeight >> 1)) << 4) << 32);
    p[13] = SCE_GS_XYOFFSET_1;
    p += 14;
    VifPtr = reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(p) & 0x0FFFFFFF);
    AddDMAToWorld(start, VifPtr, true);
    VifPtr += 2;
    return false;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", WriteFramePacket__15cPS2GraphicsManRPUlii);
#ifdef SKIP_ASM
// Nothing calls it. Writes a GIF A+D packet that sets FRAME_1 (which 0) or FRAME_2 (which 1) from the frame
// buffer's base, width and PSM, with fbMask as FBMSK.
void cPS2GraphicsMan::WriteFramePacket(unsigned long*& packet, int fbMask, int which)
{
    unsigned long* p = packet;
    switch (which) {
    case 0:
        p[1] = 0x5000000111000000;
        p[2] = SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1);
        p[3] = SCE_GIF_PACKED_AD;
        p[0] = 0;
        p[4] = FrameBufferPage | static_cast<unsigned long>(FrameBufferWidth) << 16 |
               static_cast<unsigned long>(mFramePSM) << 24 | static_cast<unsigned long>(fbMask) << 32;
        p[5] = SCE_GS_FRAME_1;
        p += 6;
        break;
    case 1:
        p[1] = 0x5000000211000000;
        p[2] = SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1);
        p[3] = SCE_GIF_PACKED_AD;
        p[0] = 0;
        p[4] = FrameBufferPage | static_cast<unsigned long>(FrameBufferWidth) << 16 |
               static_cast<unsigned long>(mFramePSM) << 24 | static_cast<unsigned long>(fbMask) << 32;
        p[5] = SCE_GS_FRAME_2;
        p += 6;
        break;
    }
    packet = p;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", AddLockedFrameTexture__15cPS2GraphicsManiii);
#ifdef SKIP_ASM
int cPS2GraphicsMan::AddLockedFrameTexture(int width, int height, int texelFormat)
{
    return mTexMan->AddLockedFrameTexture(width, height, static_cast<eGMTexelFormat>(texelFormat));
}
#endif

INCLUDE_ASM("render/ps2graphicsman", AddProjectiveTexture__15cPS2GraphicsManRC8t4VectorRC8t4MatrixT2fi);
#ifdef SKIP_ASM
void cPS2GraphicsMan::AddProjectiveTexture(const t4Vector& position, const t4Matrix& matrix1,
                                           const t4Matrix& matrix2, float value, int textureId)
{
    mShdwRend[mNumShdw].mShdwProjPos = position;
    mShdwRend[mNumShdw].mShdwClipMat = matrix1;
    mShdwRend[mNumShdw].mShdwProjMat = matrix2;
    mShdwRend[mNumShdw].Value = value;
    mShdwRend[mNumShdw].mShdwTexID = textureId;
    mNumShdw++;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", ShadowClearLockTexture__15cPS2GraphicsManiRC5tARGB);
#ifdef SKIP_ASM
// Fills a locked texture with a colour.
void cPS2GraphicsMan::ShadowClearLockTexture(int textureId, const tARGB& colour)
{
    unsigned long* start = VifPtr;
    unsigned long* packet = UNCACHED_ACCEL(unsigned long*, start);
    mTexMan->AddClearPacket(textureId, colour, packet);
    unsigned long* end = reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(packet) & 0x0FFFFFFF);
    VifPtr = end;
    AddDMAToWorld(start, end, true);
    VifPtr += 2;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetTextureWidth__15cPS2GraphicsMani);
#ifdef SKIP_ASM
unsigned int cPS2GraphicsMan::GetTextureWidth(int textureId)
{
    return 1 << mTexMan->m_pTexInfo[textureId].pTexInfo->mTex0.TW;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetTextureHeight__15cPS2GraphicsMani);
#ifdef SKIP_ASM
unsigned int cPS2GraphicsMan::GetTextureHeight(int textureId)
{
    return 1 << mTexMan->m_pTexInfo[textureId].pTexInfo->mTex0.TH;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", ComputeNetMatrix__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// t4Matrix's product (b * a, as t4Matrix::operator*) as a free function returning a local, the way DevvyDont's
// //100% bodies form it; the member operator* forms the addresses in another order. Also used by the snow boxes.
static inline t4Matrix t4MatrixProduct(const t4Matrix& a, const t4Matrix& b)
{
    t4Matrix d;
    asm volatile("lqc2 $vf4, 0x0(%1)\n"
                 "lqc2 $vf5, 0x10(%1)\n"
                 "lqc2 $vf6, 0x20(%1)\n"
                 "lqc2 $vf7, 0x30(%1)\n"
                 "lqc2 $vf8, 0x0(%2)\n"
                 "lqc2 $vf9, 0x10(%2)\n"
                 "lqc2 $vf10, 0x20(%2)\n"
                 "lqc2 $vf11, 0x30(%2)\n"
                 "vmulax.xyzw ACC, $vf4, $vf8x\n"
                 "vmadday.xyzw ACC, $vf5, $vf8y\n"
                 "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
                 "vmaddw.xyzw $vf12, $vf7, $vf8w\n"
                 "vmulax.xyzw ACC, $vf4, $vf9x\n"
                 "vmadday.xyzw ACC, $vf5, $vf9y\n"
                 "vmaddaz.xyzw ACC, $vf6, $vf9z\n"
                 "vmaddw.xyzw $vf13, $vf7, $vf9w\n"
                 "vmulax.xyzw ACC, $vf4, $vf10x\n"
                 "vmadday.xyzw ACC, $vf5, $vf10y\n"
                 "vmaddaz.xyzw ACC, $vf6, $vf10z\n"
                 "vmaddw.xyzw $vf14, $vf7, $vf10w\n"
                 "vmulax.xyzw ACC, $vf4, $vf11x\n"
                 "vmadday.xyzw ACC, $vf5, $vf11y\n"
                 "vmaddaz.xyzw ACC, $vf6, $vf11z\n"
                 "vmaddw.xyzw $vf15, $vf7, $vf11w\n"
                 "sqc2 $vf12, 0x0(%0)\n"
                 "sqc2 $vf13, 0x10(%0)\n"
                 "sqc2 $vf14, 0x20(%0)\n"
                 "sqc2 $vf15, 0x30(%0)"
                 :
                 : "r"(&d), "r"(&a), "r"(&b)
                 : "memory");
    return d;
}

// Rebuilds the clip transform (ScreenNetMatrix) and the view products GuardBandMatrix and CurrentNetMatrix from the current
// view, then hands the matrices to the defer manager.
void cPS2GraphicsMan::ComputeNetMatrix()
{
    NetMatrixValid = 1;
    ScreenNetMatrix = t4MatrixProduct(ScreenMatrix, *CurrentView);
    ViewMatrix = *CurrentView;
    GuardBandMatrix = ViewMatrix * GuardBandProjMatrix;
    CurrentNetMatrix = ViewMatrix * ProjMatrix;
    mpDeferMan->SelectViewState(&ViewMatrix);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetOutCode__15cPS2GraphicsManRC8t4Vector);
#ifdef SKIP_ASM
// The clip outcode of pos: bits for each side of the bounds ScreenMin to ScreenMax that pos falls outside
// after the clip transform (x: 2 and 1, y: 8 and 4, z: 0x20 and 0x10). A point behind the eye (w < 0) gets the
// x and y bits flipped, plus 0x20, and no z test.
int cPS2GraphicsMan::GetOutCode(const t4Vector& pos)
{
    if (NetMatrixValid == 0) {
        ComputeNetMatrix();
    }
    t4Vector p = ScreenNetMatrix * pos;
    int code = 0;
    p.Vector.W = 1.0f / p.Vector.W;
    p.Vector.X *= p.Vector.W;
    p.Vector.Y *= p.Vector.W;
    if (p.Vector.X < ScreenMin.Vector.X) {
        code |= 2;
    }
    if (ScreenMax.Vector.X < p.Vector.X) {
        code |= 1;
    }
    if (p.Vector.Y < ScreenMin.Vector.Y) {
        code |= 8;
    }
    if (ScreenMax.Vector.Y < p.Vector.Y) {
        code |= 4;
    }
    float z = p.Vector.Z;
    if (p.Vector.W < 0.0f) {
        code ^= 0x2F;
    } else {
        if (ScreenMin.Vector.Z < z) {
            code |= 0x20;
        }
        if (z < ScreenMax.Vector.Z) {
            code |= 0x10;
        }
    }
    return code;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetScreenCoord__15cPS2GraphicsManRC8t4Vector);
#ifdef SKIP_ASM
// pos in whole screen pixels from the frame buffer's top left (the GS window is centred on 2048, 2048), with the
// depth clamped to 24 bits.
t4Vector cPS2GraphicsMan::GetScreenCoord(const t4Vector& pos)
{
    if (NetMatrixValid == 0) {
        ComputeNetMatrix();
    }
    t4Vector p = ProjectToScreen(pos);
    // The references stand in for the PSP build's t4vect::x()/y()/z() accessors (float&), which retail
    // reads and writes through.
    float& rx = p.Vector.X;
    float& wx = p.Vector.X;
    wx = (float)(int)(rx - (2048.0f - (float)(FrameWidth >> 1)));
    float& y = p.Vector.Y;
    y = (float)(int)(y - (2048.0f - (float)(FrameHeight >> 1)));
    float& z = p.Vector.Z;
    int depth = (int)z;
    // A separate clamped value and the limit held in a variable keep retail's registers (the limit is loaded
    // before the sign test).
    int maxDepth = 0xFFFFFF;
    int clamped;
    if (depth >= 0) {
        clamped = depth;
        if (clamped > maxDepth) {
            clamped = maxDepth;
        }
    } else {
        clamped = 0;
    }
    z = (float)clamped;
    return p;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", ClipBoundBox__15cPS2GraphicsManRC8t4VectorT1RC8t4Matrix);
#ifdef SKIP_ASM
// Clips the box through transform on VU0 (micro subroutine 0x570): 1 when the micro code sets vi2, else 2
// when it sets vi1, else 0.
int cPS2GraphicsMan::ClipBoundBox(const t4Vector& min, const t4Vector& max, const t4Matrix& transform)
{
    int vi1;
    int vi2;
    vu0Micro570(min, max, transform, vi1, vi2);
    if (vi2 == 0) {
        return vi1 != 0 ? 2 : 0;
    }
    return 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", ProjectToScreen__15cPS2GraphicsManRC8t4Vector);
#ifdef SKIP_ASM
// Projects v by CurrentNetMatrix, divides by w, then scales and offsets it to the screen.
t4Vector cPS2GraphicsMan::ProjectToScreen(const t4Vector& v)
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
        : "m"(v), "r"(&CurrentNetMatrix), "m"(ScreenScale), "m"(ScreenOffset));
    return result;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", ProjectToClip__15cPS2GraphicsManRC8t4Vector);
#ifdef SKIP_ASM
// v transformed by CurrentNetMatrix, before the divide.
t4Vector cPS2GraphicsMan::ProjectToClip(const t4Vector& v)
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
        : "m"(v), "r"(&CurrentNetMatrix));
    return result;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", CheckProjectiveTexturesHits__15cPS2GraphicsManRC8t4VectorT1);
#ifdef SKIP_ASM
// Bit i is set when the box isn't clipped away by projected texture i's matrix.
unsigned int cPS2GraphicsMan::CheckProjectiveTexturesHits(const t4Vector& min, const t4Vector& max)
{
    unsigned int mask = 0;
    for (unsigned int i = 0; i < mNumShdw; i++) {
        if (ClipBoundBox(min, max, mShdwRend[i].mShdwClipMat) != 1) {
            mask |= 1 << i;
        }
    }
    return mask;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", WriteMatrixUnpack__FRC8t4MatrixRPUl);
#ifdef SKIP_ASM
// DMA cnt (5 quadwords), then a VIF unpack of the matrix to VU memory 5.
void WriteMatrixUnpack(const t4Matrix& matrix, unsigned long*& packet)
{
    unsigned long* p = packet;
    *reinterpret_cast<u_long128*>(p) = DMA_TAG_CNT | 5;
    p[3] = static_cast<unsigned long>(0x6C048005) << 32;
    p[2] = 0;
    *reinterpret_cast<t4Matrix*>(p + 4) = matrix;
    packet = p + 12;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", WriteLightUnpack__FPC8t4VectorRC8t4VectorT0RPUl);
#ifdef SKIP_ASM
// DMA cnt (15 quadwords): three rows unpacked to VU memory 9, then ten quadwords to 15. unused isn't read.
void WriteLightUnpack(const t4Vector* data, const t4Vector& unused, const t4Vector* rows, unsigned long*& packet)
{
    unsigned long* p = packet;
    p[0] = DMA_TAG_CNT | 15;
    p[3] = static_cast<unsigned long>(0x6C038009) << 32;
    p[1] = 0;
    p[2] = 0;
    t4Vector* q = reinterpret_cast<t4Vector*>(p + 4);
    q[0] = rows[0];
    q[1] = rows[1];
    q[2] = rows[2];
    p[11] = static_cast<unsigned long>(0x6C0A800F) << 32;
    p[10] = 0;
    p += 12;
    t4Vector* dst = reinterpret_cast<t4Vector*>(p);
    for (int i = 9; i >= 0; i--) {
        *dst++ = *data++;
    }
    p += 20;
    packet = p;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", WriteModelHeader__15cPS2GraphicsManRC8t4MatrixPC8t4VectoriPC8t4MatrixT2iRPUl);
#ifdef SKIP_ASM
// DMA cnt (6 quadwords): the matrix unpacked to VU memory 0, then flags in the next quadword; matrix2 and
// (when flags bit 0 is set) data follow. unknown isn't read.
void cPS2GraphicsMan::WriteModelHeader(const t4Matrix& matrix, const t4Vector* rows, int unknown,
                                    const t4Matrix* matrix2, const t4Vector* data, int flags, unsigned long*& packet)
{
    unsigned long* p = packet;
    *reinterpret_cast<u_long128*>(p) = DMA_TAG_CNT | 6;
    p[2] = 0x20000000;
    p[3] = static_cast<unsigned long>(0x6C058000) << 32 | (VIF_STCYCL | 0x101);
    *reinterpret_cast<t4Matrix*>(p + 4) = matrix;
    p[12] = 0;
    p[13] = static_cast<unsigned long>(flags) << 32;
    p += 14;
    if (matrix2 != 0) {
        WriteMatrixUnpack(*matrix2, p);
    }
    if (flags & 1) {
        WriteLightUnpack(data, t4Vector(static_cast<const t4Vector&>(matrix.Rows.Offset)), rows, p);
    }
    packet = p;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", RenderModel__15cPS2GraphicsManPC15tInstanceRecordPC20tMaterialBlockRecordRC8t4MatrixfPC8t4MatrixT5i);
#ifdef SKIP_ASM
// The work area RenderModel builds in the scratchpad at gpScratchpadWork (no source names).
struct tRenderModelScratch {
    /* 0x000 */ t4Matrix Matrix;     // the current mesh's matrix, scaled by Scale (the packet's first matrix)
    /* 0x040 */ t4Vector Scale;      // the model's vertex scale times the instance's scale, w 1
    /* 0x050 */ char Unknown050[0x30];
    /* 0x080 */ t4Matrix Bones[24];  // the mesh hierarchy's matrices when no animation matrices are given
    /* 0x680 */ t4Matrix Rows;       // the current mesh's world matrix again, for lit (flags bit 0) models
    /* 0x6C0 */ t4Matrix Transform;  // the instance's transform (deformed if the instance asks)
    /* 0x700 */ t4Matrix World;      // the current mesh's world matrix
    /* 0x740 */ t4Matrix View;       // the view matrix (turned towards the model for reflections)
    /* 0x780 */ t4Matrix Reflect;    // World * View with no offset
    /* 0x7C0 */ t4Matrix ReflectTex; // Reflect into texture space (the packet's second matrix)
};

// Irradiance of an instance (render/irradiance; no header declares it).
cIrradiance* getInstanceLights(tInstanceRecord* instance);
// The texture-space projection of reflections (defined in render/vifpacket).
extern t4Matrix gModelViewMatrix;

// The byte hash of the defer manager's tables, as bxps2ds.cpp's deferTexHash (its helpers are file-local there).
static inline int RenderModel_texHash(const cDrawStateList* list, cTexKey key)
{
    int texHash = static_cast<short>(key.Value) | (((static_cast<int>(key.Value) >> 16) + 2) << 16);
    int k = reinterpret_cast<int>(list) ^ texHash;
    return ((k << 5) + k) ^ ((((k >> 8) << 5) + k) >> 8) ^ ((((k >> 16) << 5) + k) >> 16) ^
           ((((k >> 24) << 5) + k) >> 24);
}

// 95.82%: written from the asm alone (no PSP or DevvyDont body); the calls and control flow follow retail. Same
// behaviour; register allocation and the stack frame differ (docs/problematic_functions.md).
// Clips the instance's box, builds the mesh matrices in the scratchpad, then per mesh and per mesh context sets
// the draw state from the material's flags and queues the context's packet (twice, blended, when alpha < 1).
void cPS2GraphicsMan::RenderModel(const tInstanceRecord* instance, const tMaterialBlockRecord* materials,
                                  const t4Matrix& transform, float alpha, const t4Matrix* animMats,
                                  const t4Matrix* animMats2, int flags)
{
    int j;
    if (cRenderToggles::m_DisableMeshes != 0 || alpha == 0.0f) {
        return;
    }
    if (NetMatrixValid == 0) {
        ComputeNetMatrix();
    }
    if (!(flags & 0x400)) {
        int clip = ClipBoundBox(t4Vector(instance->m_fvMin, 1.0f), t4Vector(instance->m_fvMax, 1.0f), CurrentNetMatrix);
        if (clip == 1) {
            return;
        }
        if (clip == 2) {
            clip = ClipBoundBox(t4Vector(instance->m_fvMin, 1.0f), t4Vector(instance->m_fvMax, 1.0f), GuardBandMatrix);
        }
        if (clip != 0) {
            flags |= 0x20;
        }
    }
    const t4Vector* irradiance = 0;
    if (instance->m_iFlags & 0x4000) {
        flags |= 1;
        irradiance = reinterpret_cast<const t4Vector*>(getInstanceLights(const_cast<tInstanceRecord*>(instance)));
    }
    tRenderModelScratch* scratch = static_cast<tRenderModelScratch*>(gpScratchpadWork);
    t4Vector* scaleV = &scratch->Scale;
    int lit = flags & 1;
    t4Matrix* boneMats = scratch->Bones;
    const tModelRecord* model = instance->m_Model.m_pModel;
    int packetData = lit ? model->m_iPacketData : instance->m_iPacketData;
    t4Matrix* rows = boneMats + 24;
    const tMaterialID* materialIds = materials->m_Materials;
    t4Matrix* xform = rows + 1;
    const t4Matrix* bones = animMats;
    t4Matrix* world = rows + 2;
    t4Matrix* view = rows + 3;
    t4Matrix* reflect = rows + 4;
    t4Matrix* reflectTex = rows + 5;
    m_pCurrentDrawState->m_bitGroups[0] =
        (m_pCurrentDrawState->m_bitGroups[0] & ~DS_VIFCODESTATE_BITS) | (VIFCODE_OBJECT << DS_VIFCODESTATE_SHIFT);
    m_pCurrentDrawState->DMADataPtr(0);
    (*scaleV) = t4Vector(model->m_fvVertexScale.Vector.X * instance->m_fScale, model->m_fvVertexScale.Vector.Y * instance->m_fScale,
                         model->m_fvVertexScale.Vector.Z * instance->m_fScale, 1.0f);
    (*xform) = transform;
    if (instance->m_sRenderFlags & 1) {
        DeformMeshMatrix((*xform));
    }
    (*world) = (*xform);
    if (animMats == 0) {
        const tMeshHeirarchyRecord* hier = reinterpret_cast<const tMeshHeirarchyRecord*>(model->m_MeshHeirarchy);
        scratch->Matrix = (*world).scale((*scaleV));
        if (model->m_iNumMeshes >= 2 || hier->m_MeshMatrix.m_pMatrix != &t4Matrix::Identity) {
            float s = instance->m_fScale;
            t4Vector scale(s, s, s, 1.0f);
            bones = boneMats;
            t4Matrix* bone = boneMats;
            for (int i = 0; i < model->m_iNumMeshes; i++, hier++, bone++) {
                if (hier->m_iParentID != -1) {
                    *bone = animscalemult(boneMats[hier->m_iParentID], *hier->m_MeshMatrix.m_pMatrix, scale);
                } else {
                    *bone = *hier->m_MeshMatrix.m_pMatrix;
                    t4Vector offset = bone->getOffset();
                    offset.Vector.X *= scale.Vector.X;
                    offset.Vector.Y *= scale.Vector.Y;
                    offset.Vector.Z *= scale.Vector.Z;
                    offset.Vector.W *= scale.Vector.W;
                    bone->setOffset(offset);
                }
            }
        } else if (lit) {
            (*rows) = (*xform);
        }
    }
    (*view) = GetView();
    int reflectFlags = 0;
    if (model->m_iFlags & 2) {
        t4Vector toModel =
            t4Vector(0.0f, 0.0f, 0.0f, 1.0f) -
            (*view) * ((t4Vector(instance->m_fvMin, 1.0f) + t4Vector(instance->m_fvMax, 1.0f)) * 0.5f);
        t4Vector a = !t4Vector(0.0f, toModel.Vector.Y, toModel.Vector.Z, 0.0f);
        t4Vector b = !t4Vector(toModel.Vector.X, 0.0f, toModel.Vector.Z, 0.0f);
        t4Matrix turn(b.Vector.Z, a.Vector.Y * b.Vector.X, a.Vector.Z * b.Vector.X, 0.0f, 0.0f, a.Vector.Z, -a.Vector.Y, 0.0f, -b.Vector.X, a.Vector.Y * b.Vector.Z, a.Vector.Z * b.Vector.Z, 0.0f,
                      0.0f, 0.0f, 0.0f, 1.0f);
        (*view) = (*view) * turn;
        (*reflect) = (*world) * (*view);
        (*reflect).setOffset(t4Vector(0.0f, 0.0f, 0.0f, 1.0f));
        (*reflectTex) = (*reflect) * gModelViewMatrix;
        reflectFlags = 0x100;
    }
    if (model->m_iFlags & 8) {
        PushDrawState();
        m_pCurrentDrawState->drawLayer(7);
        m_pCurrentDrawState->depthMaskMode(GM_ZMASK_ON);
    }
    const tMeshHeirarchyRecord* hier = reinterpret_cast<const tMeshHeirarchyRecord*>(model->m_MeshHeirarchy);
    for (int i = 0; i < model->m_iNumMeshes; i++, hier++) {
        const tMeshRecord* mesh = hier->m_Mesh.m_pMesh;
        if (mesh == 0 || mesh->m_iNumContexts == 0) {
            continue;
        }
        if (bones != 0) {
            (*world) = bones[i] * (*xform);
            if (model->m_iFlags & 2) {
                (*reflect) = (*world) * (*view);
                (*reflect).setOffset(t4Vector(0.0f, 0.0f, 0.0f, 1.0f));
                (*reflectTex) = (*reflect) * gModelViewMatrix;
            }
            if (lit) {
                (*rows) = (*world);
            }
            scratch->Matrix = (*world).scale((*scaleV));
        }
        if (model->m_iNumMeshes >= 2 && (flags & 0x1020) == 0x1020) {
            t4Matrix clip = (*world) * CurrentNetMatrix;
            t4Vector min(mesh->m_fvMin, 1.0f);
            t4Vector max(mesh->m_fvMax, 1.0f);
            if (ClipBoundBox(min, max, clip) == 1) {
                continue;
            }
        }
        for (j = 0; j < mesh->m_iNumContexts; j++) {
            const tMeshContextRecord* context = mesh->m_pContexts[j].m_pContext;
            const tMaterialRecord* material = materialIds[context->m_sMaterialIndex].m_pMaterial;
            int matFlags = material->Unknown0C;
            if (context->m_sFlags & 8) {
                matFlags |= 0x40000;
            }
            SetTexture(material->m_sTexture, 0);
            SetTexture(material->Unknown02[0], 1);
            const t4Matrix* matrix2 = animMats2;
            int packetFlags = flags;
            tDeferStateSlot* slot = 0;
            if (cRenderToggles::m_DisableMeshReflection != 0) {
                matFlags &= ~0x600000;
            }
            int deferred = (flags >> 11) & 1;
            switch (matFlags & 0x180000) {
            case 0x100000:
                m_pCurrentDrawState->clampMode(GM_CLAMP_WRAPU_CLAMPV);
                deferred = 0;
                break;
            case 0x80000:
                m_pCurrentDrawState->clampMode(GM_CLAMP_CLAMPU_WRAPV);
                deferred = 0;
                break;
            case 0x180000:
                m_pCurrentDrawState->clampMode(GM_CLAMP_CLAMPU_CLAMPV);
                deferred = 0;
                break;
            default:
                m_pCurrentDrawState->clampMode(GM_CLAMP_WRAPU_WRAPV);
                break;
            }
            if (model->m_iFlags & 8) {
                m_pCurrentDrawState->blendMode(GM_SRCxSRC_ALPHA__DSTxONE);
                m_pCurrentDrawState->blendMode(GM_SRCxZERO__DSTxONE, DS_CONTEXT_1);
                int key = DrawCharModel_sortKey(this, static_cast<t4Vector&>(scratch->Matrix.Rows.Offset));
                m_pCurrentDrawState->alphaSort(GM_SORT_TRANSLUCENT);
                m_pCurrentDrawState->alphaSortKey(key);
                m_pCurrentDrawState->depthTestMode(GM_DEPTH_GREATER_EQUAL);
                m_pCurrentDrawState->alphaTestMode(GM_ATEST_GREATER);
                m_pCurrentDrawState->alphaTestRef(0x14);
            } else {
                switch (matFlags & 0x660000) {
                case 0:
                    if (deferred) {
                        slot = mpDeferMan->Unknown57488;
                    } else {
                        m_pCurrentDrawState->blendMode(GM_SRCxONE__DSTxZERO);
                        m_pCurrentDrawState->blendMode(GM_SRCxZERO__DSTxONE, DS_CONTEXT_1);
                        m_pCurrentDrawState->alphaSort(GM_SORT_OPAQUE);
                        m_pCurrentDrawState->alphaSortKey(0);
                        m_pCurrentDrawState->depthTestMode(GM_DEPTH_GREATER_EQUAL);
                        m_pCurrentDrawState->alphaTestMode(GM_ATEST_NONE);
                        m_pCurrentDrawState->alphaTestRef(0x14);
                    }
                    break;
                case 0x20000:
                    if (deferred) {
                        slot = mpDeferMan->Unknown57490;
                    } else {
                        m_pCurrentDrawState->blendMode(GM_SRCxSRC_ALPHA__DSTxONE_MINUS_SRC_ALPHA);
                        m_pCurrentDrawState->blendMode(GM_SRCxZERO__DSTxONE, DS_CONTEXT_1);
                        m_pCurrentDrawState->alphaSort(GM_SORT_TRANSPARENT);
                        m_pCurrentDrawState->alphaSortKey(0);
                        m_pCurrentDrawState->depthTestMode(GM_DEPTH_GREATER_EQUAL);
                        m_pCurrentDrawState->alphaTestMode(GM_ATEST_GREATER);
                        m_pCurrentDrawState->alphaTestRef(0x5C);
                    }
                    break;
                case 0x40000:
                case 0x60000: {
                    m_pCurrentDrawState->blendMode(GM_SRCxSRC_ALPHA__DSTxONE_MINUS_SRC_ALPHA);
                    m_pCurrentDrawState->blendMode(GM_SRCxZERO__DSTxONE, DS_CONTEXT_1);
                    int key = DrawCharModel_sortKey(this, static_cast<t4Vector&>(scratch->Matrix.Rows.Offset));
                    m_pCurrentDrawState->alphaSort(GM_SORT_TRANSLUCENT);
                    m_pCurrentDrawState->alphaSortKey(key);
                    m_pCurrentDrawState->depthTestMode(GM_DEPTH_GREATER_EQUAL);
                    m_pCurrentDrawState->alphaTestMode(GM_ATEST_GREATER);
                    m_pCurrentDrawState->alphaTestRef(0x14);
                    break;
                }
                case 0x200000:
                    if (deferred) {
                        slot = mpDeferMan->Unknown5748C;
                    } else {
                        m_pCurrentDrawState->blendMode(GM_SRCxONE__DSTxZERO);
                        m_pCurrentDrawState->blendMode(GM_SRCxONE__DSTxONE, DS_CONTEXT_1);
                        m_pCurrentDrawState->alphaSort(GM_SORT_OPAQUE);
                        m_pCurrentDrawState->alphaSortKey(0);
                        m_pCurrentDrawState->depthTestMode(GM_DEPTH_GREATER_EQUAL);
                        m_pCurrentDrawState->alphaTestMode(GM_ATEST_GREATER);
                        m_pCurrentDrawState->alphaTestRef(0x14);
                    }
                    matrix2 = (reflectTex);
                    packetFlags = flags | reflectFlags;
                    break;
                case 0x600000:
                    if (deferred) {
                        slot = mpDeferMan->Unknown57488;
                    } else {
                        m_pCurrentDrawState->blendMode(GM_SRCxONE__DSTxZERO);
                        m_pCurrentDrawState->blendMode(GM_SRCxDST_ALPHA__DSTxONE, DS_CONTEXT_1);
                        m_pCurrentDrawState->alphaSort(GM_SORT_OPAQUE);
                        m_pCurrentDrawState->alphaSortKey(0);
                        m_pCurrentDrawState->depthTestMode(GM_DEPTH_GREATER_EQUAL);
                        m_pCurrentDrawState->alphaTestMode(GM_ATEST_NONE);
                        m_pCurrentDrawState->alphaTestRef(0x14);
                    }
                    matrix2 = (reflectTex);
                    packetFlags = flags | reflectFlags;
                    break;
                case 0x620000:
                case 0x660000: {
                    m_pCurrentDrawState->blendMode(GM_SRCxSRC_ALPHA__DSTxONE_MINUS_SRC_ALPHA);
                    m_pCurrentDrawState->blendMode(GM_SRCxDST_ALPHA__DSTxONE, DS_CONTEXT_1);
                    int key = DrawCharModel_sortKey(this, static_cast<t4Vector&>(scratch->Matrix.Rows.Offset));
                    m_pCurrentDrawState->alphaSort(GM_SORT_TRANSLUCENT);
                    m_pCurrentDrawState->alphaSortKey(key);
                    matrix2 = (reflectTex);
                    packetFlags = flags | reflectFlags;
                    m_pCurrentDrawState->depthTestMode(GM_DEPTH_GREATER_EQUAL);
                    m_pCurrentDrawState->alphaTestMode(GM_ATEST_GREATER);
                    m_pCurrentDrawState->alphaTestRef(0x14);
                    break;
                }
                case 0x220000:
                case 0x260000: {
                    m_pCurrentDrawState->blendMode(GM_SRCxSRC_ALPHA__DSTxONE_MINUS_SRC_ALPHA);
                    m_pCurrentDrawState->blendMode(GM_SRCxONE__DSTxONE, DS_CONTEXT_1);
                    int key = DrawCharModel_sortKey(this, static_cast<t4Vector&>(scratch->Matrix.Rows.Offset));
                    m_pCurrentDrawState->alphaSort(GM_SORT_TRANSLUCENT);
                    m_pCurrentDrawState->alphaSortKey(key);
                    matrix2 = (reflectTex);
                    packetFlags = flags | reflectFlags;
                    m_pCurrentDrawState->depthTestMode(GM_DEPTH_GREATER_EQUAL);
                    m_pCurrentDrawState->alphaTestMode(GM_ATEST_GREATER);
                    m_pCurrentDrawState->alphaTestRef(0x14);
                    break;
                }
                default: {
                    m_pCurrentDrawState->blendMode(GM_SRCxSRC_ALPHA__DSTxONE_MINUS_SRC_ALPHA);
                    m_pCurrentDrawState->blendMode(GM_SRCxZERO__DSTxONE, DS_CONTEXT_1);
                    int key = DrawCharModel_sortKey(this, static_cast<t4Vector&>(scratch->Matrix.Rows.Offset));
                    m_pCurrentDrawState->alphaSort(GM_SORT_TRANSLUCENT);
                    m_pCurrentDrawState->alphaSortKey(key);
                    matrix2 = (reflectTex);
                    packetFlags = flags | reflectFlags;
                    m_pCurrentDrawState->depthTestMode(GM_DEPTH_GREATER_EQUAL);
                    m_pCurrentDrawState->alphaTestMode(GM_ATEST_GREATER);
                    m_pCurrentDrawState->alphaTestRef(0x14);
                    break;
                }
                }
            }
            unsigned long* start = VifPtr;
            unsigned long* packet =
                UNCACHED_ACCEL(unsigned long*, start);
            WriteModelHeader(scratch->Matrix, reinterpret_cast<const t4Vector*>((rows)),
                          reinterpret_cast<int>((scaleV)), matrix2, irradiance, packetFlags, packet);
            packet[0] = static_cast<unsigned long>(context->m_iPacketData + packetData) << 32 | DMA_TAG_CALL;
            packet[1] = 0;
            packet += 2;
            unsigned long* end = reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(packet) & 0x0FFFFFFF);
            if (alpha == 1.0f) {
                tTexKeyPair pair;
                // Through a pointer and as unsigned halfwords: July 17 stores both ids through a hoisted &pair
                // and reads them with lhu.
                tTexKeyPair* keyPair = &pair;
                if (slot != 0) {
                    keyPair->Ids.U = static_cast<unsigned short>(m_pCurrentDrawState->m_textureState.m_texid[0]);
                    keyPair->Ids.V = static_cast<unsigned short>(m_pCurrentDrawState->m_textureState.m_texid[1]);
                    slot->State.m_bitGroups[2] =
                        (slot->State.m_bitGroups[2] & ~DS_VIEWPORT_BITS) | (mpDeferMan->mActivePortIndex & DS_VIEWPORT_BITS);
                    cTexKey key;
                    key.Value = pair.Value;
                    const cDrawStateList* list = reinterpret_cast<const cDrawStateList*>(slot);
                    cPS2DeferManager* deferMan = mpDeferMan;
                    int unknown = deferMan->mCurViewState;
                    unsigned char hash = RenderModel_texHash(list, key);
                    tDeferEntry* entry = deferMan->Find(list, key, hash, unknown);
                    if (entry == 0) {
                        entry = &deferMan->mStates[deferMan->mUsedStates++];
                        entry->DrawStateList = list;
                        entry->TexKey = key;
                        entry->ViewState = unknown;
                        entry->ChainHead = 0;
                        entry->Unknown14 = 0;
                        entry->mImmState = 0;
                        int sortKey = getSortKey(list, key);
                        entry->Next = deferMan->Buckets[hash];
                        deferMan->Buckets[hash] = entry;
                        deferMan->SortSlots[deferMan->NumSortSlots].Key = sortKey;
                        deferMan->SortSlots[deferMan->NumSortSlots++].Head = entry;
                    }
                    reinterpret_cast<tDMAChainer*>(entry)->append(reinterpret_cast<unsigned int>(start),
                                                                                reinterpret_cast<unsigned int>(end));
                    VifPtr = end + 2;
                } else {
                    AddDMAToWorld(start, end, false);
                    VifPtr = end + 2;
                }
            } else {
                PushDrawState();
                int key = DrawCharModel_sortKey(this, static_cast<t4Vector&>(scratch->Matrix.Rows.Offset));
                m_pCurrentDrawState->alphaSort(GM_SORT_TRANSLUCENT);
                m_pCurrentDrawState->alphaSortKey(key);
                m_pCurrentDrawState->blendMode(GM_SRCxZERO__DSTxONE);
                m_pCurrentDrawState->blendMode(GM_SRCxZERO__DSTxONE, DS_CONTEXT_1);
                AddDMAToWorld(start, end, false);
                VifPtr = end + 2;
                PopDrawState();
                PushDrawState();
                m_pCurrentDrawState->depthTestMode(GM_DEPTH_GREATER_EQUAL);
                m_pCurrentDrawState->alphaTestMode(GM_ATEST_NONE);
                m_pCurrentDrawState->alphaTestRef(0x14);
                m_pCurrentDrawState->alphaFix(static_cast<unsigned char>(static_cast<int>(alpha * 128.0f)), 0);
                m_pCurrentDrawState->blendMode(GM_SRCxFIX__DSTxONE_MINUS_FIX);
                AddDMAToWorld(start, end, true);
                VifPtr = end + 2;
                PopDrawState();
            }
        }
    }
    if (model->m_iFlags & 8) {
        PopDrawState();
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetMeshQuad__15cPS2GraphicsManPC15tInstanceRecordiP8t3VectorP8t2VectorP5tARGB);
#ifdef SKIP_ASM
// Unpacks the four corners of a mesh's first context: positions (shorts scaled by the model's vertex scale), UVs
// (4.12 fixed point) and the instance's 5-5-5-1 vertex colours.
void cPS2GraphicsMan::GetMeshQuad(const tInstanceRecord* instance, int mesh, t3Vector* pos, t2Vector* uv,
                                  tARGB* rgb)
{
    tModelRecord* model = instance->m_Model.m_pModel;
    tMeshHeirarchyRecord* heirarchy = reinterpret_cast<tMeshHeirarchyRecord*>(model->m_MeshHeirarchy);
    int packet = heirarchy[mesh].m_Mesh.m_pMesh->m_pContexts[0].m_pContext->m_iPacketData;
    char* data = *reinterpret_cast<char**>(packet + model->m_iPacketData + 4);
    unsigned short* colours =
        reinterpret_cast<unsigned short*>(*reinterpret_cast<char**>(packet + instance->m_iPacketData + 0x14) + 0x10);
    short* uvs = reinterpret_cast<short*>(data + 0x80);
    short* verts = reinterpret_cast<short*>(data + 0xA0);
    t3Vector scale = t3Vector(model->m_fvVertexScale) * (1.0f / 32767.0f);
    for (int i = 0; i < 4; i++) {
        pos[i].Vector.X = verts[0] * scale.Vector.X;
        pos[i].Vector.Y = verts[1] * scale.Vector.Y;
        pos[i].Vector.Z = verts[2] * scale.Vector.Z;
        verts += 3;
        uv[i].Vector.X = uvs[0] * (1.0f / 4096.0f);
        uv[i].Vector.Y = uvs[1] * (1.0f / 4096.0f);
        uvs += 2;
        rgb[i].R = (*colours & 0x1F) * (1.0f / 31.0f);
        rgb[i].G = ((*colours >> 5) & 0x1F) * (1.0f / 31.0f);
        rgb[i].B = ((*colours >> 10) & 0x1F) * (1.0f / 31.0f);
        rgb[i].A = *colours++ >> 15;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", RenderParticleEmitter__15cPS2GraphicsManRC16tParticleEmitter);
#ifdef SKIP_ASM
extern char D_0[]; // VU1 micro address 0: the particle microprogram (absolute in retail, no relocation)

// Copies n quadwords from source to p and moves p past them.
static inline void RenderParticleEmitter_copy(unsigned long*& p, const void* source, int n)
{
    tQuadWord* dest = reinterpret_cast<tQuadWord*>(p);
    tQuadWord* end = dest + n;
    const tQuadWord* src = static_cast<const tQuadWord*>(source);
    while (dest != end) {
        *dest++ = *src++;
    }
    p = reinterpret_cast<unsigned long*>(dest);
}

// 99.35%: registers. See docs/problematic_functions.md.
// Queues a packet that uploads the emitter to VU1 and runs the particle microprogram on it, drawn in layer 7
// with alpha sort mode 2.
void cPS2GraphicsMan::RenderParticleEmitter(const tParticleEmitter& emitter)
{
    if (cRenderToggles::m_DisableStaticEmitters) {
        return;
    }
    PushDrawState();
    CurrentDrawState()->m_bitGroups[0] =
        (CurrentDrawState()->m_bitGroups[0] & ~DS_VIFCODESTATE_BITS) | (VIFCODE_PARTICLE << DS_VIFCODESTATE_SHIFT);
    CurrentDrawState()->m_bitGroups[3] &= ~DS_DMADATAPTR_BITS;
    SetAlphaSort(GM_SORT_TRANSLUCENT, 0);
    SetDrawLayer(7);
    unsigned long* start = VifPtr;
    unsigned long* q = reinterpret_cast<unsigned long*>(SPRMan->GetBuffer(reinterpret_cast<char*>(start), -1, 0));
    q[0] = DMA_TAG_CNT | 23;
    q[1] = 0;
    q[2] = 0;
    q[3] = 0x6C15800000000000;
    q += 4;
    RenderParticleEmitter_copy(q, &emitter, 21);
    q[0] = (unsigned long)(VU_ADDR(D_0) | VIF_MSCAL) << 32;
    q[1] = 0x1100000000000000;
    q += 2;
    VifPtr = reinterpret_cast<unsigned long*>(SPRMan->FlushTo(reinterpret_cast<char*>(q), 4));
    if (NetMatrixValid == 0) {
        ComputeNetMatrix();
    }
    AddDMAToWorld(start, VifPtr, false);
    VifPtr += 2;
    PopDrawState();
}
#endif

INCLUDE_ASM("render/ps2graphicsman", RenderDynamicParticleEmitter__15cPS2GraphicsManPC15cDynamicEmitter);
#ifdef SKIP_ASM
extern char Vu1DynamicParticleEntry[]; // VU1 micro address 0x510 in draw type 4's image: the dynamic particle microprogram (descriptive name)

// The quadword after the emitter in each block RenderDynamicParticleEmitter sends: the block's sub-emitter count,
// the particles per sub-emitter (as int and float) and the block's starting time. No PSP counterpart.
struct tDynamicEmitterBlockHeader {
    int Count;
    int Step;
    float StepF;
    float Time;
} __attribute__((aligned(16)));

// Ring index i counted from start, wrapped to size. No PSP counterpart; retail needs it as a separate inline in
// RenderDynamicParticleEmitter (written in place the two modulos are shared).
static inline int RenderDynamicParticleEmitter_wrap(int i, int start, int size)
{
    return (i + start) % size;
}

// Sends a dynamic emitter's ring of sub-emitter positions and velocities to VU1 in blocks of 64 (oldest first,
// each block followed by the next entry and padded to 64), each with the emitter and a block header, and queues
// each block. Ported from DevvyDont's matching body.
void cPS2GraphicsMan::RenderDynamicParticleEmitter(const cDynamicEmitter* emitter)
{
    if (cRenderToggles::m_DisableDynamicEmitters) {
        return;
    }
    CurrentDrawState()->m_bitGroups[0] =
        (CurrentDrawState()->m_bitGroups[0] & ~DS_VIFCODESTATE_BITS) | (VIFCODE_PARTICLE << DS_VIFCODESTATE_SHIFT);
    CurrentDrawState()->m_bitGroups[3] &= ~DS_DMADATAPTR_BITS;
    if (NetMatrixValid == 0) {
        ComputeNetMatrix();
    }
    int numSubEmitters = emitter->m_numSubEmitters;
    tDynamicEmitterBlockHeader header;
    int done = 0;
    header.Step = emitter->m_emitter.NumParticles / numSubEmitters;
    header.StepF = (float)header.Step;
    int numBlocks = numSubEmitters / 64 + 1;
    for (int i = 0; i < numBlocks; i++) {
        unsigned long* start = VifPtr;
        unsigned long* q =
            reinterpret_cast<unsigned long*>(SPRMan->GetBuffer(reinterpret_cast<char*>(start), -1, 0));
        q[0] = DMA_TAG_CNT | 154;
        q[1] = 0;
        q[2] = 0;
        q[3] = 0x6C98800000000000;
        header.Time = header.StepF * (float)(i * 64) * emitter->m_emitter.TimeStep;
        int count = emitter->m_numSubEmitters - done;
        if (count >= 65) {
            count = 64;
        }
        header.Count = count;
        q += 4;
        RenderParticleEmitter_copy(q, &emitter->m_emitter, 21);
        RenderParticleEmitter_copy(q, &header, 1);
        int oldest = emitter->m_subEmitterId + 1;
        int ringSize = emitter->m_numSubEmitters;
        int firstIndex = (done + oldest) % ringSize;
        done += header.Count;
        int over = firstIndex + header.Count - ringSize;
        if (over < 0) {
            over = 0;
        }
        int first = firstIndex + header.Count - firstIndex;
        if (ringSize - firstIndex < first) {
            first = ringSize - firstIndex;
        }
        int padding = 64 - first - over;
        const t4Vector* lastPosition;
        const t4Vector* lastVelocity;
        if (done < ringSize) {
            int lastIndex = RenderDynamicParticleEmitter_wrap(done, oldest, ringSize);
            lastVelocity = &emitter->m_velocities[lastIndex];
            lastPosition = &emitter->m_positions[lastIndex];
        } else {
            int lastIndex = RenderDynamicParticleEmitter_wrap(done - 1, oldest, ringSize);
            lastVelocity = &emitter->m_velocities[lastIndex];
            lastPosition = &emitter->m_positions[lastIndex];
        }
        RenderParticleEmitter_copy(q, &emitter->m_positions[firstIndex], first);
        if (over > 0) {
            RenderParticleEmitter_copy(q, emitter->m_positions, over);
        }
        RenderParticleEmitter_copy(q, lastPosition, 1);
        q += padding * 2;
        RenderParticleEmitter_copy(q, &emitter->m_velocities[firstIndex], first);
        if (over > 0) {
            RenderParticleEmitter_copy(q, emitter->m_velocities, over);
        }
        RenderParticleEmitter_copy(q, lastVelocity, 1);
        q += padding * 2;
        q[0] = (unsigned long)(VU_ADDR(Vu1DynamicParticleEntry) | VIF_MSCAL) << 32;
        q[1] = 0x1100000000000000;
        q += 2;
        VifPtr = reinterpret_cast<unsigned long*>(SPRMan->FlushTo(reinterpret_cast<char*>(q), 4));
        AddDMAToWorld(start, VifPtr, false);
        VifPtr += 2;
    }
    CurrentDrawState()->vifCodeState(VIFCODE_EMPTY);
    CurrentDrawState()->DMADataPtr(0);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", RenderDynamicParticleEmitter__15cPS2GraphicsManPC21cDynamicColourEmitter);
#ifdef SKIP_ASM
extern char Vu1ColourParticleEntry[];    // VU1 micro addresses 0xA00 and 0xF10 in draw type 4's image: the coloured and avalanche
extern char Vu1AvalancheParticleEntry[]; // dynamic particle microprograms (descriptive names)

// The coloured RenderDynamicParticleEmitter: blocks of 43 sub-emitters, each with positions and velocities as in
// the plain one plus a GIF-unpacked block of their byte colours, run by the avalanche microprogram when
// m_IsAvalanche is set. Ported from DevvyDont's matching body.
void cPS2GraphicsMan::RenderDynamicParticleEmitter(const cDynamicColourEmitter* emitter)
{
    if (cRenderToggles::m_DisableDynamicEmitters) {
        return;
    }
    CurrentDrawState()->m_bitGroups[0] =
        (CurrentDrawState()->m_bitGroups[0] & ~DS_VIFCODESTATE_BITS) | (VIFCODE_PARTICLE << DS_VIFCODESTATE_SHIFT);
    CurrentDrawState()->m_bitGroups[3] &= ~DS_DMADATAPTR_BITS;
    if (NetMatrixValid == 0) {
        ComputeNetMatrix();
    }
    int numSubEmitters = emitter->m_numSubEmitters;
    tDynamicEmitterBlockHeader header;
    int done = 0;
    header.Step = emitter->m_emitter.NumParticles / numSubEmitters;
    header.StepF = (float)header.Step;
    int numBlocks = numSubEmitters / 43 + 1;
    unsigned int program = reinterpret_cast<unsigned int>(emitter->m_IsAvalanche ? Vu1AvalancheParticleEntry : Vu1ColourParticleEntry) >> 3;
    for (int i = 0; i < numBlocks; i++) {
        unsigned long* start = VifPtr;
        unsigned long* q =
            reinterpret_cast<unsigned long*>(SPRMan->GetBuffer(reinterpret_cast<char*>(start), -1, 0));
        q[0] = DMA_TAG_CNT | 124;
        q[1] = 0;
        q[2] = 0;
        q[3] = 0x6C6E800000000000;
        header.Time = header.StepF * (float)(i * 43) * emitter->m_emitter.TimeStep;
        int count = emitter->m_numSubEmitters - done;
        if (count >= 44) {
            count = 43;
        }
        header.Count = count;
        q += 4;
        RenderParticleEmitter_copy(q, &emitter->m_emitter, 21);
        RenderParticleEmitter_copy(q, &header, 1);
        int oldest = emitter->m_subEmitterId + 1;
        int ringSize = emitter->m_numSubEmitters;
        int firstIndex = (done + oldest) % ringSize;
        done += header.Count;
        int over = firstIndex + header.Count - ringSize;
        if (over < 0) {
            over = 0;
        }
        int first = firstIndex + header.Count - firstIndex;
        if (ringSize - firstIndex < first) {
            first = ringSize - firstIndex;
        }
        int padding = 43 - first - over;
        const t4Vector* lastPosition;
        const t4Vector* lastVelocity;
        const tByteColour* lastColour;
        if (done < ringSize) {
            int lastIndex = RenderDynamicParticleEmitter_wrap(done, oldest, ringSize);
            lastPosition = &emitter->m_positions[lastIndex];
            lastVelocity = &emitter->m_velocities[lastIndex];
            lastColour = &emitter->m_colours[lastIndex];
        } else {
            int lastIndex = RenderDynamicParticleEmitter_wrap(done - 1, oldest, ringSize);
            lastPosition = &emitter->m_positions[lastIndex];
            lastVelocity = &emitter->m_velocities[lastIndex];
            lastColour = &emitter->m_colours[lastIndex];
        }
        RenderParticleEmitter_copy(q, &emitter->m_positions[firstIndex], first);
        if (over > 0) {
            RenderParticleEmitter_copy(q, emitter->m_positions, over);
        }
        RenderParticleEmitter_copy(q, lastPosition, 1);
        q += padding * 2;
        RenderParticleEmitter_copy(q, &emitter->m_velocities[firstIndex], first);
        if (over > 0) {
            RenderParticleEmitter_copy(q, emitter->m_velocities, over);
        }
        RenderParticleEmitter_copy(q, lastVelocity, 1);
        q += padding * 2;
        q[0] = 0;
        q[1] = static_cast<unsigned long>(0x6E2CC06E) << 32;
        q += 2;
        tByteColour colours[44];
        MEM_copy(colours, &emitter->m_colours[firstIndex], first * 4);
        if (over > 0) {
            MEM_copy(&colours[first], emitter->m_colours, over * 4);
        }
        colours[first + over] = *lastColour;
        RenderParticleEmitter_copy(q, colours, 11);
        q[0] = (unsigned long)(program | VIF_MSCAL) << 32;
        q[1] = 0x1100000000000000;
        q += 2;
        VifPtr = reinterpret_cast<unsigned long*>(SPRMan->FlushTo(reinterpret_cast<char*>(q), 4));
        AddDMAToWorld(start, VifPtr, false);
        VifPtr += 2;
    }
    CurrentDrawState()->vifCodeState(VIFCODE_EMPTY);
    CurrentDrawState()->DMADataPtr(0);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", RenderSnowBoxFlakes__15cPS2GraphicsManRC12tSnowBoxData);
#ifdef SKIP_ASM

// Queues a VU1 job for one snow box's flakes: the box-to-screen matrix, two constant vectors and the box's first
// five quadwords, then the particle microprogram, drawn with alpha sort mode 2.
void cPS2GraphicsMan::RenderSnowBoxFlakes(const tSnowBoxData& data)
{
    CurrentDrawState()->m_bitGroups[0] =
        (CurrentDrawState()->m_bitGroups[0] & ~DS_VIFCODESTATE_BITS) | (VIFCODE_SNOWBOX << DS_VIFCODESTATE_SHIFT);
    CurrentDrawState()->m_bitGroups[3] &= ~DS_DMADATAPTR_BITS;
    SetAlphaSort(GM_SORT_TRANSLUCENT, 0);
    if (NetMatrixValid == 0) {
        ComputeNetMatrix();
    }
    t4Matrix matrix = t4MatrixProduct(ProjMatrix, data.mSnowBoxToWorldMatrix);
    unsigned long* start = VifPtr;
    unsigned long* q = reinterpret_cast<unsigned long*>(SPRMan->GetBuffer(reinterpret_cast<char*>(start), -1, 0));
    q[0] = DMA_TAG_CNT | 13;
    q[1] = 0;
    q[2] = 0;
    q[3] = 0xD817UL << 47;
    q += 4;
    t4Vector zero(0.0f, 0.0f, 0.0f, 0.0f);
    t4Vector scale(1.0f, 1.0f, 0.0f, 0.0f);
    RenderParticleEmitter_copy(q, &matrix, 4);
    RenderParticleEmitter_copy(q, &zero, 1);
    RenderParticleEmitter_copy(q, &scale, 1);
    RenderParticleEmitter_copy(q, &data, 5);
    q[0] = (unsigned long)(VU_ADDR(D_0) | VIF_MSCAL) << 32;
    q[1] = static_cast<unsigned long>(VIF_FLUSH) << 32;
    q += 2;
    VifPtr = reinterpret_cast<unsigned long*>(SPRMan->FlushTo(reinterpret_cast<char*>(q), 4));
    AddDMAToWorld(start, VifPtr, false);
    VifPtr += 2;
    SetAlphaSort(GM_SORT_OPAQUE, 0);
    CurrentDrawState()->m_bitGroups[0] &= ~DS_VIFCODESTATE_BITS;
    CurrentDrawState()->m_bitGroups[3] &= ~DS_DMADATAPTR_BITS;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", RenderSnowBoxFluffs__15cPS2GraphicsManRC12tSnowBoxData);
#ifdef SKIP_ASM
extern char D_408[]; // VU1 micro address 0x81: the snow fluff microprogram (relocated in retail)

// The same code as RenderSnowBoxFlakes with the fluff microprogram.
// Queues a VU1 job for one snow box's fluffs: the box-to-screen matrix, two constant vectors and the box's first
// five quadwords, then the fluff microprogram, drawn with alpha sort mode 2.
void cPS2GraphicsMan::RenderSnowBoxFluffs(const tSnowBoxData& data)
{
    CurrentDrawState()->m_bitGroups[0] =
        (CurrentDrawState()->m_bitGroups[0] & ~DS_VIFCODESTATE_BITS) | (VIFCODE_SNOWBOX << DS_VIFCODESTATE_SHIFT);
    CurrentDrawState()->m_bitGroups[3] &= ~DS_DMADATAPTR_BITS;
    SetAlphaSort(GM_SORT_TRANSLUCENT, 0);
    if (NetMatrixValid == 0) {
        ComputeNetMatrix();
    }
    t4Matrix matrix = t4MatrixProduct(ProjMatrix, data.mSnowBoxToWorldMatrix);
    unsigned long* start = VifPtr;
    unsigned long* q = reinterpret_cast<unsigned long*>(SPRMan->GetBuffer(reinterpret_cast<char*>(start), -1, 0));
    q[0] = DMA_TAG_CNT | 13;
    q[1] = 0;
    q[2] = 0;
    q[3] = 0xD817UL << 47;
    q += 4;
    t4Vector zero(0.0f, 0.0f, 0.0f, 0.0f);
    t4Vector scale(1.0f, 1.0f, 0.0f, 0.0f);
    RenderParticleEmitter_copy(q, &matrix, 4);
    RenderParticleEmitter_copy(q, &zero, 1);
    RenderParticleEmitter_copy(q, &scale, 1);
    RenderParticleEmitter_copy(q, &data, 5);
    q[0] = (unsigned long)(VU_ADDR(D_408) | VIF_MSCAL) << 32;
    q[1] = static_cast<unsigned long>(VIF_FLUSH) << 32;
    q += 2;
    VifPtr = reinterpret_cast<unsigned long*>(SPRMan->FlushTo(reinterpret_cast<char*>(q), 4));
    AddDMAToWorld(start, VifPtr, false);
    VifPtr += 2;
    SetAlphaSort(GM_SORT_OPAQUE, 0);
    CurrentDrawState()->m_bitGroups[0] &= ~DS_VIFCODESTATE_BITS;
    CurrentDrawState()->m_bitGroups[3] &= ~DS_DMADATAPTR_BITS;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", RenderLineStrip__15cPS2GraphicsManiPC9tBxVertexi);
#ifdef SKIP_ASM
// Draws a line strip through the vertices' positions, clipped to the bounds ScreenMin/ScreenMax after the clip
// transform: a segment inside continues the open strip, one entering or leaving is clipped and the inside part
// drawn, and one crossing the bounds with both ends outside is drawn as a strip of its own. The last argument is
// unused on the PS2. Ported from DevvyDont's matching body (statement order kept).
void cPS2GraphicsMan::RenderLineStrip(int numVertices, const tBxVertex* vertex, int unknown)
{
    t4Vector prev;
    int i;
    int prevCode;

    if (NetMatrixValid == 0) {
        ComputeNetMatrix();
    }
    prevCode = -1;
    cLineBuilder builder(VifPtr);
    for (i = 0; i < numVertices; i++, vertex++) {
        t4Vector cur = ScreenNetMatrix * vertex->p;
        int code = 0;
        cur.Vector.W = 1.0f / cur.Vector.W;
        cur.Vector.X *= cur.Vector.W;
        cur.Vector.Y *= cur.Vector.W;
        if (cur.Vector.X < ScreenMin.Vector.X) {
            code |= 2;
        }
        if (ScreenMax.Vector.X < cur.Vector.X) {
            code |= 1;
        }
        if (cur.Vector.Y < ScreenMin.Vector.Y) {
            code |= 8;
        }
        if (ScreenMax.Vector.Y < cur.Vector.Y) {
            code |= 4;
        }
        if (cur.Vector.W < 0.0f) {
            code ^= 0x2F;
        } else {
            if (cur.Vector.Z > ScreenMin.Vector.Z) {
                code |= 0x20;
            }
            if (cur.Vector.Z < ScreenMax.Vector.Z) {
                code |= 0x10;
            }
        }
        if (code == 0) {
            if (prevCode == 0) {
                builder.AddVertex(*vertex, cur);
            } else if (i != 0) {
                int codes[2];
                tBxVertex vertices[2];
                t4Vector points[2];
                points[0] = prev;
                vertices[0] = vertex[-1];
                codes[0] = prevCode;
                points[1] = cur;
                vertices[1] = *vertex;
                codes[1] = code;
                ClipLineSegment(vertices, points, codes);
                builder.BeginStrip(vertices[0], points[0]);
                builder.AddVertex(*vertex, cur);
            } else {
                builder.BeginStrip(*vertex, cur);
            }
        } else if (prevCode == 0) {
            tBxVertex vertices[2];
            t4Vector points[2];
            int codes[2];
            points[0] = prev;
            vertices[0] = vertex[-1];
            codes[0] = prevCode;
            points[1] = cur;
            vertices[1] = *vertex;
            codes[1] = code;
            ClipLineSegment(vertices, points, codes);
            builder.AddVertex(vertices[1], points[1]);
        } else if ((prevCode & code) == 0) {
            tBxVertex vertices[2];
            t4Vector points[2];
            int codes[2];
            points[0] = prev;
            vertices[0] = vertex[-1];
            codes[0] = prevCode;
            points[1] = cur;
            vertices[1] = *vertex;
            codes[1] = code;
            if (ClipLineSegment(vertices, points, codes)) {
                builder.BeginStrip(vertices[0], points[0]);
                builder.AddVertex(vertices[1], points[1]);
            }
        }
        prev = cur;
        prevCode = code;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", RenderSpline__15cPS2GraphicsManRC8t4MatrixRC5tARGBi);
#ifdef SKIP_ASM
extern char Vu1SplineEntry[]; // VU1 micro address 0x3BF0 (MSCAL 0x7DE) in draw type 3's image: the spline microprogram (descriptive name)

// Sends one VU1 spline job: a 0xB0 byte packet (GIF tag with the colour, the matrix, the count) and an MSCAL.
void cPS2GraphicsMan::RenderSpline(const t4Matrix& matrix, const tARGB& colour, int count)
{
    m_pCurrentDrawState->m_bitGroups[0] =
        (m_pCurrentDrawState->m_bitGroups[0] & ~DS_VIFCODESTATE_BITS) | (VIFCODE_OBJECT << DS_VIFCODESTATE_SHIFT);
    m_pCurrentDrawState->m_bitGroups[3] &= ~DS_DMADATAPTR_BITS;
    if (NetMatrixValid == 0) {
        ComputeNetMatrix();
    }
    unsigned long* start = VifPtr;
    unsigned long* p = UNCACHED_ACCEL(unsigned long*, start);
    p[0] = DMA_TAG_CNT | 10;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0xD811UL << 47;
    p[4] = SCE_GIF_SET_TAG(1, 0, 1, SCE_GS_PRIM_LINESTRIP, SCE_GIF_PACKED, 1);
    p[5] = SCE_GIF_PACKED_AD;
    p[6] = static_cast<unsigned long>((int)(colour.R * 128.0f)) | (static_cast<unsigned long>((int)(colour.G * 128.0f)) << 8) |
           (static_cast<unsigned long>((int)(colour.B * 128.0f)) << 16) |
           (static_cast<unsigned long>((int)(colour.A * 128.0f)) << 24) | (0xFE00UL << 46);
    p[7] = SCE_GS_RGBAQ;
    p[8] = SCE_GIF_SET_TAG(count, 1, 1, SCE_GS_PRIM_LINESTRIP, SCE_GIF_PACKED, 1);
    p[9] = SCE_GS_XYZF2;
    *reinterpret_cast<t4Matrix*>(p + 10) = matrix;
    p[18] = count;
    p[19] = 0;
    p[20] = 0;
    p[21] = static_cast<unsigned long>(VU_ADDR(Vu1SplineEntry) | VIF_MSCAL) << 32;
    p += 22;
    VifPtr = reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(p) & 0x0FFFFFFF);
    AddDMAToWorld(start, VifPtr, false);
    VifPtr += 2;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", DrawSphere__15cPS2GraphicsManRC8t4VectorfRC5tARGBi);
#ifdef SKIP_ASM
// Draws a debug sphere as a circle facing the camera, 16 points round (fewer with distance, or every detail-th),
// as an untextured line strip in view space. Nothing beyond 3000 units. Ported from DevvyDont's matching body.
void cPS2GraphicsMan::DrawSphere(const t4Vector& center, float radius, const tARGB& colour, int detail)
{
    t4Matrix view = GetView();
    t4Vector viewCentre = view * center;
    if (3000.0f < viewCentre.Vector.Z) {
        return;
    }
    int step;
    if (detail > 0) {
        step = detail;
    } else if (2000.0f < viewCentre.Vector.Z) {
        step = 4;
    } else if (750.0f < viewCentre.Vector.Z) {
        step = 2;
    } else {
        step = 1;
    }
    static t4Vector circle[16] = {
        t4Vector(0.0f, 1.0f, 0.0f, 0.0f),     t4Vector(0.38f, 0.92f, 0.0f, 0.0f),
        t4Vector(0.71f, 0.71f, 0.0f, 0.0f),   t4Vector(0.92f, 0.38f, 0.0f, 0.0f),
        t4Vector(1.0f, 0.0f, 0.0f, 0.0f),     t4Vector(0.92f, -0.38f, 0.0f, 0.0f),
        t4Vector(0.71f, -0.71f, 0.0f, 0.0f),  t4Vector(0.38f, -0.92f, 0.0f, 0.0f),
        t4Vector(0.0f, -1.0f, 0.0f, 0.0f),    t4Vector(-0.38f, -0.92f, 0.0f, 0.0f),
        t4Vector(-0.71f, -0.71f, 0.0f, 0.0f), t4Vector(-0.92f, -0.38f, 0.0f, 0.0f),
        t4Vector(-1.0f, 0.0f, 0.0f, 0.0f),    t4Vector(-0.92f, 0.38f, 0.0f, 0.0f),
        t4Vector(-0.71f, 0.71f, 0.0f, 0.0f),  t4Vector(-0.38f, 0.92f, 0.0f, 0.0f),
    };
    m_pCurrentDrawState->m_textureState.m_texid[0] = -1;
    m_pCurrentDrawState->blendMode(GM_SRCxONE__DSTxZERO);
    PushView();
    IdentityView();
    tBxVertex vertices[17];
    int i = 0;
    for (int k = 0; k < 16; k += step) {
        vertices[i].r = (int)(colour.R * 128.0f);
        vertices[i].g = (int)(colour.G * 128.0f);
        vertices[i].b = (int)(colour.B * 128.0f);
        vertices[i].a = (int)(colour.A * 128.0f);
        t4Vector point = viewCentre + circle[k] * radius;
        vertices[i].p = point;
        i++;
    }
    vertices[i].r = (int)(colour.R * 128.0f);
    vertices[i].g = (int)(colour.G * 128.0f);
    vertices[i].b = (int)(colour.B * 128.0f);
    vertices[i].a = (int)(colour.A * 128.0f);
    t4Vector point = viewCentre + circle[0] * radius;
    vertices[i].p = point;
    i++;
    RenderLineStrip(i, vertices, 0);
    m_pCurrentDrawState->blendMode(GM_SRCxONE__DSTxZERO);
    PopView();
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GSInterruptHandler__FiPvT1);
#ifdef SKIP_ASM
int GSInterruptHandler(int cause, void* arg, void* addr)
{
    if (cause != 2) {
        asm volatile("break 0");
    }
    static_cast<cPS2GraphicsMan*>(arg)->OnGSInterrupt();
    asm volatile("sync\n"
                 "ei");
    return 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", OnGSInterrupt__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// Counts GS interrupts; in state 4, once MinFlipWait have passed, moves to state 5 and signals the semaphore.
void cPS2GraphicsMan::OnGSInterrupt()
{
    FlipWaitCount++;
    if (KickState == 4 && FlipWaitCount >= MinFlipWait) {
        KickState = 5;
        FlipWaitCount = 0;
        iSignalSema(SemaId);
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", DMAInterruptHandler__FiPvT1);
#ifdef SKIP_ASM
int DMAInterruptHandler(int channel, void* arg, void* addr)
{
    if (channel != 1) {
        asm volatile("break 0");
    }
    static_cast<cPS2GraphicsMan*>(arg)->OnDMAInterrupt();
    asm volatile("sync\n"
                 "ei");
    return 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", OnDMAInterrupt__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// State 1 moves to 2 and signals the semaphore; state 3 moves to 4.
void cPS2GraphicsMan::OnDMAInterrupt()
{
    if (KickState == 1) {
        KickState = 2;
        iSignalSema(SemaId);
    } else if (KickState == 3) {
        KickState = 4;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", IsFrameReady__15cPS2GraphicsMan);
#ifdef SKIP_ASM
bool cPS2GraphicsMan::IsFrameReady()
{
    // volatile is a matching device (retail reads the entry again for each test); interrupt handlers change it.
    volatile int* state = VifBufState;
    state += CurrentVifBuf;
    if (*state == 0 || *state == 1) {
        if (*state == 0) {
            *state = 1;
        }
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", IsFlipIdle__15cPS2GraphicsMan);
#ifdef SKIP_ASM
bool cPS2GraphicsMan::IsFlipIdle()
{
    return KickState == 0;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", RenderThreadEntry__15cPS2GraphicsManPv);
#ifdef SKIP_ASM
void cPS2GraphicsMan::RenderThreadEntry(void* arg)
{
    static_cast<cPS2GraphicsMan*>(arg)->RunDmaKickThread();
}
#endif

INCLUDE_ASM("render/ps2graphicsman", RunDmaKickThread__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// The DMA kick thread (DevvyDont: runDmaKickThread). Forever: waits on SemaId, takes FrameSemaId, and when the flip is
// due frees the sent buffer and flips. When idle with a queued buffer (state 2) it waits for VIF1, GIF and the GS FIFO
// to drain, makes that buffer the one being sent, masks PATH3 through the VIF1 FIFO and starts the first GIF and VIF1
// chains. After the first phase (state 2) it calls the lens FX callback and starts the second chains. The interrupt
// handlers move the state on and signal SemaId.
void cPS2GraphicsMan::RunDmaKickThread()
{
    for (;;) {
        WaitSema(SemaId);
        WaitSema(FrameSemaId);
        if (KickState == 5) {
            VifBufState[ActiveVifBuf] = 0;
            KickState = 0;
            FlipDisplayBuffers(true, false);
        }
        if (KickState == 0 && VifBufState[ReadyVifBuf] == 2) {
            while (*reinterpret_cast<volatile int*>(0x10009000) & 0x100) { // D1_CHCR busy
            }
            while (*reinterpret_cast<volatile int*>(0x1000A000) & 0x100) { // D2_CHCR busy
            }
            while (*reinterpret_cast<volatile int*>(0x10003C00) & 0x1F000003) { // VIF1_STAT
            }
            while ((*reinterpret_cast<volatile long*>(0x12001000) & 0xC000) != 0x4000) { // GS_CSR FIFO not empty
            }
            ActiveVifBuf = ReadyVifBuf;
            VifBufState[ActiveVifBuf] = 3;
            KickState = 1;
            ActiveVifHead = ReadyVifHead;
            ActiveGifHead = ReadyGifHead;
            FlushCache(0);
            while (*reinterpret_cast<volatile int*>(0x1000D000) & 0x100) { // D8_CHCR busy
            }
            *reinterpret_cast<volatile u_long128*>(0x10005000) = *reinterpret_cast<u_long128*>(kVif1ResetQword); // VIF1_FIFO
            *reinterpret_cast<volatile int*>(0x10003010) = 4; // GIF_MODE: PATH3 intermittent
            while (*reinterpret_cast<volatile int*>(0x10003C00) & 0x1F000003) {
            }
            while ((*reinterpret_cast<volatile long*>(0x12001000) & 0xC000) != 0x4000) {
            }
            *reinterpret_cast<volatile int*>(0x1000A030) = reinterpret_cast<int>(ReadyGifChain); // D2_TADR
            *reinterpret_cast<volatile int*>(0x1000A000) = 0x105;
            *reinterpret_cast<volatile int*>(0x10009030) = reinterpret_cast<int>(ReadyVifChain); // D1_TADR
            *reinterpret_cast<volatile int*>(0x10009000) = 0x185;
        } else if (KickState == 2) {
            if (m_lensFxCallback) {
                m_lensFxCallback(m_lensFxCallbackArg);
            }
            *reinterpret_cast<volatile u_long128*>(0x10005000) = *reinterpret_cast<u_long128*>(kVif1ResetQword);
            *reinterpret_cast<volatile int*>(0x10003010) = 4;
            while (*reinterpret_cast<volatile int*>(0x10003C00) & 0x1F000003) {
            }
            while ((*reinterpret_cast<volatile long*>(0x12001000) & 0xC000) != 0x4000) {
            }
            *reinterpret_cast<volatile int*>(0x1000A030) = reinterpret_cast<int>(ActiveGifHead);
            *reinterpret_cast<volatile int*>(0x1000A000) = 0x105;
            KickState = 3;
            *reinterpret_cast<volatile int*>(0x10009030) = ActiveVifHead;
            *reinterpret_cast<volatile int*>(0x10009000) = 0x185;
        }
        SignalSema(FrameSemaId);
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", FlipDisplayBuffers__15cPS2GraphicsManbT1);
#ifdef SKIP_ASM
extern unsigned long gFlipPacket[]; // the flip's GS packet buffer

// Flips the display and frame buffers (DevvyDont: flipDisplayBuffers) unless a flip is to be skipped, waits for the
// DMA channels, VIF1 and the GS FIFO to drain (and for a vsync if waitVsync), writes the display registers (PMODE with
// enable1, SMODE2, DISPFB1, DISPLAY1, BGCOLOR), then sends the GS the frame's set-up: with the filter on, a copy of
// the drawn frame into the display buffer through the brightness colour; then the draw context, a clear of the frame
// buffer in 32-pixel strips, and the scissor.
void cPS2GraphicsMan::FlipDisplayBuffers(bool enable1, bool waitVsync)
{
    unsigned long* p;
    int count = ++m_iRenderFrame;
    if (mSkipNextPageFlip) {
        mSkipNextPageFlip = false;
    } else if (FilterEnabled == 0 && (count & 1) == 0) {
        FrameBufferPage = DisplayBufferBase;
        DisplayBufferAddress = FrameBufferBase;
    } else {
        FrameBufferPage = FrameBufferBase;
        DisplayBufferAddress = DisplayBufferBase;
    }

    while (*reinterpret_cast<volatile int*>(0x10009000) & 0x100) { // D1_CHCR busy
    }
    while (*reinterpret_cast<volatile int*>(0x1000A000) & 0x100) { // D2_CHCR busy
    }
    while (*reinterpret_cast<volatile int*>(0x1000D000) & 0x100) { // D8_CHCR busy
    }
    while (*reinterpret_cast<volatile int*>(0x10003C00) & 0x1F000003) { // VIF1_STAT
    }
    while ((*reinterpret_cast<volatile unsigned long*>(0x12001000) & 0xC000) != 0x4000) { // GS_CSR FIFO not empty
    }
    if (waitVsync) {
        *reinterpret_cast<volatile unsigned long*>(0x12001000) = 8; // GS_CSR: clear VSINT
        while (!(*reinterpret_cast<volatile unsigned long*>(0x12001000) & 8)) {
        }
        *reinterpret_cast<volatile unsigned long*>(0x12001000);
    }

    // PMODE: EN1, MMOD, ALP 0xFF
    *reinterpret_cast<volatile unsigned long*>(0x12000000) =
        static_cast<unsigned long>(enable1) | (1UL << 5) | (0xFFUL << 8);
    // SMODE2: INT, FFMD
    *reinterpret_cast<volatile unsigned long*>(0x12000020) =
        static_cast<unsigned long>(Interlace) | (static_cast<unsigned long>(FieldMode) << 1);
    // DISPFB1: FBP, FBW, PSM
    *reinterpret_cast<volatile unsigned long*>(0x12000070) =
        static_cast<unsigned long>(DisplayBufferAddress) |
        (static_cast<unsigned long>(static_cast<unsigned int>(DisplayBufferWidth)) << 9) |
        (static_cast<unsigned long>(mDisplayPSM) << 15);
    // DISPLAY1: DX, DY, MAGH, MAGV, DW, DH
    if (mDTV) {
        int width = DisplayWidth;
        int height = DisplayHeight;
        *reinterpret_cast<volatile unsigned long*>(0x12000080) =
            static_cast<unsigned long>(static_cast<int>(m_screenOffset.Vector.X * 4.0f + -43.0f) + 344) |
            (static_cast<unsigned long>(static_cast<int>(12.0f - m_screenOffset.Vector.Y * 2.0f) + 35) << 12) |
            (static_cast<unsigned long>(1550 / width - 1) << 23) |
            (static_cast<unsigned long>(width * (1550 / width) - 1) << 32) |
            (static_cast<unsigned long>(height - 1) << 44);
    } else {
        int fieldScale = 1;
        if (Interlace != 0) {
            fieldScale = FieldMode == SCE_GS_FRAME ? 2 : 1;
        }
        *reinterpret_cast<volatile unsigned long*>(0x12000080) =
            static_cast<unsigned long>(m_screenOffset.Vector.X * 8.0f + 5.0f + 636.0f) |
            (static_cast<unsigned long>(50.0f - m_screenOffset.Vector.Y * 2.0f) << 12) |
            (static_cast<unsigned long>(static_cast<unsigned int>(DisplayMagH)) << 23) |
            (static_cast<unsigned long>(static_cast<unsigned int>(DisplayMagV)) << 27) | (2560UL << 32) |
            (static_cast<unsigned long>((FrameHeight - 1) * fieldScale) << 44);
    }
    *reinterpret_cast<volatile unsigned long*>(0x120000E0) = 0; // BGCOLOR

    p = UNCACHED_ACCEL(unsigned long*, gFlipPacket);

    if (FilterEnabled != 0) {
        // Copy the drawn frame into the display buffer: GIF tag, 11 A+D
        p[0] = SCE_GIF_SET_TAG(11, 0, 0, 0, SCE_GIF_PACKED, 1);
        p[1] = SCE_GIF_PACKED_AD;
        p[2] = static_cast<unsigned long>(DisplayBufferAddress) |
               (static_cast<unsigned long>(static_cast<unsigned int>(DisplayBufferWidth)) << 16) |
               (static_cast<unsigned long>(mDisplayPSM) << 24) | (0xFF000000UL << 32);
        p[3] = SCE_GS_FRAME_1;
        p[4] = 0x61;
        p[5] = SCE_GS_TEX1_1;
        p[6] = static_cast<unsigned long>(FrameBufferPage << 5) | (static_cast<unsigned long>(FrameBufferWidth) << 14) |
               (static_cast<unsigned long>(mFramePSM) << 20) | (10UL << 26) | (9UL << 30);
        p[7] = SCE_GS_TEX0_1;
        p[8] = (0x80UL << 32) | 0x64;
        p[9] = SCE_GS_ALPHA_1;
        p[10] = 5;
        p[11] = SCE_GS_CLAMP_1;
        p[12] = (static_cast<unsigned long>(static_cast<unsigned int>(DisplayWidth) - 1) << 16) |
                (static_cast<unsigned long>(static_cast<unsigned int>(DisplayHeight) - 1) << 48);
        p[13] = SCE_GS_SCISSOR_1;
        p[14] = (static_cast<unsigned long>(static_cast<unsigned int>(DisplayWidth) - 1) << 16) |
                (static_cast<unsigned long>(static_cast<unsigned int>(DisplayHeight) - 1) << 48);
        p[15] = SCE_GS_SCISSOR_2;
        p[16] = static_cast<unsigned long>((0x800 - (static_cast<unsigned int>(DisplayWidth) >> 1)) << 4) |
                (static_cast<unsigned long>((0x800 - (static_cast<unsigned int>(DisplayHeight) >> 1)) << 4) << 32);
        p[17] = SCE_GS_XYOFFSET_1;
        p[18] = static_cast<unsigned long>(ZBufferPage) |
                (static_cast<unsigned long>(static_cast<unsigned int>(mZPSM) - 0x30) << 24) | (1UL << 32);
        p[19] = SCE_GS_ZBUF_1;
        p[20] = 0x30000;
        p[21] = SCE_GS_TEST_1;
        p[22] = 0;
        p[23] = SCE_GS_TEXFLUSH;
        int blend = ScreenFade != 0x80;
        p[24] = SCE_GIF_SET_TAG(1, 0, 0, 0, SCE_GIF_REGLIST, 2);
        p[25] = SCE_GS_PRIM | SCE_GS_RGBAQ << 4;
        p[26] = (static_cast<unsigned long>(blend) << 6) | 0x11E; // sprite, IIP, TME, FST
        int red = bracket(0, static_cast<int>(static_cast<float>(RGBScale[0]) * FilterBrightness), 0xFF);
        int green = bracket(0, static_cast<int>(static_cast<float>(RGBScale[1]) * FilterBrightness), 0xFF);
        int blue = bracket(0, static_cast<int>(static_cast<float>(RGBScale[2]) * FilterBrightness), 0xFF);
        union {
            float f;
            int i;
        } q;
        q.f = 1.0f;
        p[27] = static_cast<unsigned long>(red) | (static_cast<unsigned long>(green) << 8) |
                (static_cast<unsigned long>(blue) << 16) | (static_cast<unsigned long>(ScreenFade) << 24) |
                (static_cast<unsigned long>(q.i) << 32);
        // 32-pixel vertical sprite strips
        unsigned int width = DisplayWidth;
        int stripWidth = 32;
        int strips = width / stripWidth;
        int du = (FrameWidth / strips) << 4;
        int x0 = (-(width >> 1) << 4) + 0x8000;
        int yBase = 0x8000 - ((static_cast<unsigned int>(DisplayHeight) >> 1) << 4);
        int uOffset;
        int xOffset;
        int yOffset;
        if (mDTV) {
            uOffset = 8;
            xOffset = 0;
            yOffset = 0;
        } else {
            uOffset = 0;
            xOffset = -8;
            yOffset = -8;
        }
        int y0 = yOffset + yBase;
        int x = xOffset + x0;
        int v1 = ((FrameHeight - 1) << 4) + 8;
        int y1 = y0 + ((static_cast<unsigned int>(DisplayHeight) - 1) << 4);
        int u0 = uOffset;
        int u1 = u0 + du;
        // GIF tag: strips + 1 loops, UV, XYZ2, UV, XYZ2
        p[28] = SCE_GIF_SET_TAG(strips + 1, 0, 0, 0, SCE_GIF_REGLIST, 4);
        p[29] = 0x5353;
        p += 30;
        for (int i = 0; i < strips; i++) {
            p[0] = static_cast<unsigned long>(u0) | (8UL << 16);
            p[1] = static_cast<unsigned long>(x) | (static_cast<unsigned long>(y0) << 16);
            p[2] = static_cast<unsigned long>(u1) | (static_cast<unsigned long>(v1) << 16);
            p[3] = static_cast<unsigned long>(x + 0x200) | (static_cast<unsigned long>(y1) << 16);
            x += 0x200;
            u0 += du;
            u1 += du;
            p += 4;
        }
        p[0] = static_cast<unsigned long>(uOffset) | (static_cast<unsigned long>((FrameHeight << 4) - 8) << 16);
        p[1] = static_cast<unsigned long>(static_cast<unsigned int>((-(static_cast<unsigned int>(DisplayWidth) >> 1) << 4) + 0x8000)) |
               (static_cast<unsigned long>(((static_cast<unsigned int>(DisplayHeight) >> 1) << 4) + 0x7FE8) << 16) |
               (0x8000UL << 32);
        p[2] = static_cast<unsigned long>(FrameWidth << 4) | (static_cast<unsigned long>((FrameHeight << 4) - 8) << 16);
        p[3] = static_cast<unsigned long>(((static_cast<unsigned int>(DisplayWidth) >> 1) << 4) + 0x8000) |
               (static_cast<unsigned long>(((static_cast<unsigned int>(DisplayHeight) >> 1) << 4) + 0x7FF8) << 16) |
               (0x8000UL << 32);
        p += 4;
    }

    // The draw context: GIF tag, 16 A+D, end of packet
    p[0] = SCE_GIF_SET_TAG(16, 1, 0, 0, SCE_GIF_PACKED, 1);
    p[1] = SCE_GIF_PACKED_AD;
    p[2] = static_cast<unsigned long>(FrameBufferPage) | (static_cast<unsigned long>(FrameBufferWidth) << 16) |
           (static_cast<unsigned long>(mFramePSM) << 24);
    p[3] = SCE_GS_FRAME_1;
    p[4] = static_cast<unsigned long>(FrameBufferPage) | (static_cast<unsigned long>(FrameBufferWidth) << 16) |
           (static_cast<unsigned long>(mFramePSM) << 24) | (0xFF000000UL << 32);
    p[5] = SCE_GS_FRAME_2;
    p[6] = static_cast<unsigned long>(ZBufferPage) |
           (static_cast<unsigned long>(static_cast<unsigned int>(mZPSM) - 0x30) << 24);
    p[7] = SCE_GS_ZBUF_1;
    p[8] = static_cast<unsigned long>(ZBufferPage) |
           (static_cast<unsigned long>(static_cast<unsigned int>(mZPSM) - 0x30) << 24);
    p[9] = SCE_GS_ZBUF_2;
    p[10] = static_cast<unsigned long>((0x800 - (FrameWidth >> 1)) << 4) |
            (static_cast<unsigned long>((0x800 - (FrameHeight >> 1)) << 4) << 32);
    p[11] = SCE_GS_XYOFFSET_1;
    p[12] = static_cast<unsigned long>((0x800 - (FrameWidth >> 1)) << 4) |
            (static_cast<unsigned long>((0x800 - (FrameHeight >> 1)) << 4) << 32);
    p[13] = SCE_GS_XYOFFSET_2;
    p[14] = 0;
    p[15] = SCE_GS_FBA_1;
    p[16] = 0;
    p[17] = SCE_GS_FBA_2;
    p[18] = (0x80UL << 32) | 0x80;
    p[19] = SCE_GS_TEXA;
    p[20] = 1;
    p[21] = SCE_GS_PRMODECONT;
    p[22] = 1;
    p[23] = SCE_GS_COLCLAMP;
    p[24] = static_cast<unsigned int>(DitherEnable);
    p[25] = SCE_GS_DTHE;
    p[26] = *reinterpret_cast<unsigned long*>(&DitherMatrix);
    p[27] = SCE_GS_DIMX;
    p[28] = 0;
    p[29] = SCE_GS_PABE;
    p[30] = 0;
    p[31] = SCE_GS_SCANMSK;
    p[32] = 0;
    p[33] = SCE_GS_TEXFLUSH;
    p += 34;
    // Clear the frame buffer in 32-pixel sprite strips
    unsigned int frameWidth = FrameWidth;
    unsigned int frameHeight = FrameHeight;
    int strips = frameWidth >> 5;
    int top = 0x800 - (frameHeight >> 1);
    int x = (0x800 - (frameWidth >> 1)) << 4;
    int y0 = top << 4;
    int y1 = (frameHeight + top) << 4;
    // GIF tag: 2 * strips + 4 A+D, end of packet
    p[0] = SCE_GIF_SET_TAG(strips * 2 + 4, 1, 0, 0, SCE_GIF_PACKED, 1);
    p[1] = SCE_GIF_PACKED_AD;
    p[2] = 0x30000;
    p[3] = SCE_GS_TEST_1;
    p[4] = 6;
    p[5] = SCE_GS_PRIM; // sprite
    p[6] = static_cast<unsigned long>(ScreenClearColour | 0x80000000) | (0x3F800000UL << 32);
    p[7] = SCE_GS_RGBAQ;
    p += 8;
    for (; strips != 0; strips--) {
        p[0] = static_cast<unsigned long>(x) | (static_cast<unsigned long>(y0) << 16);
        p[1] = SCE_GS_XYZ2;
        p[2] = static_cast<unsigned long>(x + 0x200) | (static_cast<unsigned long>(y1) << 16);
        p[3] = SCE_GS_XYZ2;
        x += 0x200;
        p += 4;
    }
    p[0] = 0x500AD;
    p[1] = SCE_GS_TEST_1;
    p += 2;
    // GIF tag: 2 A+D, end of packet: SCISSOR_1 and SCISSOR_2
    p[0] = SCE_GIF_SET_TAG(2, 1, 0, 0, SCE_GIF_PACKED, 1);
    p[1] = SCE_GIF_PACKED_AD;
    p[2] = static_cast<unsigned long>(Scissor.X) | (static_cast<unsigned long>(Scissor.X + (Scissor.W - 1)) << 16) |
           (static_cast<unsigned long>(Scissor.Y) << 32) |
           (static_cast<unsigned long>(Scissor.Y + (Scissor.H - 1)) << 48);
    p[3] = SCE_GS_SCISSOR_1;
    p[4] = static_cast<unsigned long>(Scissor.X) | (static_cast<unsigned long>(Scissor.X + (Scissor.W - 1)) << 16) |
           (static_cast<unsigned long>(Scissor.Y) << 32) |
           (static_cast<unsigned long>(Scissor.Y + (Scissor.H - 1)) << 48);
    p[5] = SCE_GS_SCISSOR_2;
    p += 6;
    unsigned int size = (reinterpret_cast<unsigned int>(p) & 0x0FFFFFFF) - reinterpret_cast<unsigned int>(gFlipPacket);
    asm volatile("sync.l");
    sendGifDma(gFlipPacket, size >> 4, 6);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", UploadImage__15cPS2GraphicsManiiiii);
#ifdef SKIP_ASM
bool cPS2GraphicsMan::UploadImage(int unknown1, int unknown2, int unknown3, int unknown4, int unknown5)
{
    FlushCache(0);
    UploadImageRows(unknown5, FrameBufferPage << 5, unknown3, unknown4, FrameWidth, mFramePSM, unknown1, unknown2);
    return true;
}
#endif

INCLUDE_RODATA("render/ps2graphicsman", D_00492DB0);

INCLUDE_ASM("render/ps2graphicsman", UploadImageRows__15cPS2GraphicsManiiiiiiii);
#ifdef SKIP_ASM
// Uploads rows of an image from main memory to the GS through the scratchpad (gs_uploadImage in the DevvyDont
// decomp): the bytes per row come from the pixel format, then each chunk of at most 0x7FFF0 bytes gets a 0x90-byte
// packet (DMA cnt tag, an A+D GIF tag with BITBLTBUF, TRXPOS, TRXREG, TEXFLUSH and TRXDIR, an IMAGE GIF tag and a DMA ref,
// refe on the last chunk) and the chain is kicked with sendGifChain. dbp is FrameBufferPage << 5 from UploadImage.
void cPS2GraphicsMan::UploadImageRows(int src, int dbp, int w, int height, int dbw, int psm, int dsax, int dsay)
{
    int bpr = 0;
    unsigned long* packet = reinterpret_cast<unsigned long*>(0x70000000);
    unsigned long bitbltbuf;
    int id = 3;

    switch (psm) {
    case 0:
        bpr = w << 2;
        break;
    case 1:
        bpr = w * 3;
        break;
    case 2:
    case 10:
        bpr = w << 1;
        break;
    case 0x13:
        bpr = w;
        break;
    case 0x14:
        bpr = w >> 1;
        break;
    }

    while (*reinterpret_cast<volatile int*>(0x1000A000) & 0x100) {
    }
    bitbltbuf = (static_cast<unsigned long>(dbp) << 32) | (static_cast<unsigned long>(dbw >> 6) << 48) |
                (static_cast<unsigned long>(psm) << 56);

    do {
        int rows;
        int qwc;
        unsigned long* dmaTag = packet + 16;
        rows = 0x7FFF0 / bpr;
        if (height < rows) {
            rows = height;
        }
        packet[0] = DMA_TAG_CNT | 7;
        packet[1] = 0;
        packet[2] = SCE_GIF_SET_TAG(5, 0, 0, 0, SCE_GIF_PACKED, 1);
        packet[3] = SCE_GIF_PACKED_AD;
        packet[4] = bitbltbuf;
        packet[5] = SCE_GS_BITBLTBUF;
        packet[6] = (static_cast<unsigned long>(dsax) << 32) | (static_cast<unsigned long>(dsay) << 48);
        packet[7] = SCE_GS_TRXPOS;
        packet[9] = SCE_GS_TRXREG;
        packet[10] = 0;
        packet[11] = SCE_GS_TEXFLUSH;
        packet[12] = 0;
        packet[13] = SCE_GS_TRXDIR;
        packet[8] = w | (static_cast<unsigned long>(rows) << 32);
        height -= rows;
        qwc = (bpr * rows) >> 4;
        packet[14] = SCE_GIF_SET_TAG(qwc, 1, 0, 0, SCE_GIF_IMAGE, 0);
        packet[15] = 0;
        unsigned long srcHi = static_cast<unsigned long>(src) << 32;
        *dmaTag = qwc | (height != 0 ? srcHi | (static_cast<unsigned long>(id) << 28) : srcHi);
        dsay += rows;
        packet[17] = 0;
        packet += 18;
        src += bpr * rows;
    } while (height != 0);

    sendGifChain(reinterpret_cast<void*>(0x70000000), 6);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", ClipLineSegment__15cPS2GraphicsManP9tBxVertexP8t4VectorPi);
#ifdef SKIP_ASM
// Clips the segment from vertices[0] to vertices[1] against the near and far planes (w), then y and x, moving each
// outside end onto the plane and interpolating its texture coordinates and colour; codes are the two ends'
// outcodes. False when both ends end up outside the same plane (DevvyDont: clipLineSegment).
bool cPS2GraphicsMan::ClipLineSegment(struct tBxVertex* vertices, t4Vector* points, int* codes)
{
    int outside = codes[0] | codes[1];
    if (outside & 0x20) {
        float w0 = points[0].Vector.W;
        float plane = ScreenMin.Vector.W;
        float t = (w0 - plane) / (w0 - points[1].Vector.W);
        int k = (codes[0] & 0x20) == 0;
        float dx = t * (points[0].Vector.X - points[1].Vector.X);
        float dy = t * (points[0].Vector.Y - points[1].Vector.Y);
        float tv = t * points[1].Vector.W / plane;
        points[k].Vector.X = points[0].Vector.X - dx;
        points[k].Vector.Y = points[0].Vector.Y - dy;
        points[k].Vector.Z = ScreenMin.Vector.Z;
        points[k].Vector.W = ScreenMin.Vector.W;
        vertices[k].u = vertices[0].u + tv * (vertices[1].u - vertices[0].u);
        vertices[k].v = vertices[0].v + tv * (vertices[1].v - vertices[0].v);
        vertices[k].r = static_cast<int>(static_cast<float>(static_cast<unsigned int>(vertices[0].r)) +
                                         tv * static_cast<float>(static_cast<unsigned int>(vertices[1].r) -
                                                                   static_cast<unsigned int>(vertices[0].r)));
        vertices[k].g = static_cast<int>(static_cast<float>(static_cast<unsigned int>(vertices[0].g)) +
                                         tv * static_cast<float>(static_cast<unsigned int>(vertices[1].g) -
                                                                   static_cast<unsigned int>(vertices[0].g)));
        vertices[k].b = static_cast<int>(static_cast<float>(static_cast<unsigned int>(vertices[0].b)) +
                                         tv * static_cast<float>(static_cast<unsigned int>(vertices[1].b) -
                                                                   static_cast<unsigned int>(vertices[0].b)));
        vertices[k].a = static_cast<int>(static_cast<float>(static_cast<unsigned int>(vertices[0].a)) +
                                         tv * static_cast<float>(static_cast<unsigned int>(vertices[1].a) -
                                                                   static_cast<unsigned int>(vertices[0].a)));
        codes[k] = 0;
        if (points[k].Vector.X < ScreenMin.Vector.X) {
            codes[k] |= 2;
        }
        if (points[k].Vector.X > ScreenMax.Vector.X) {
            codes[k] |= 1;
        }
        if (points[k].Vector.Y < ScreenMin.Vector.Y) {
            codes[k] |= 8;
        }
        if (points[k].Vector.Y > ScreenMax.Vector.Y) {
            codes[k] |= 4;
        }
        if (codes[0] & codes[1]) {
            return false;
        }
        outside = codes[0] | codes[1];
    }
    if (outside & 0x10) {
        float w0 = points[0].Vector.W;
        float plane = ScreenMax.Vector.W;
        float t = (w0 - plane) / (w0 - points[1].Vector.W);
        int k = (codes[0] & 0x10) == 0;
        float dx = t * (points[0].Vector.X - points[1].Vector.X);
        float dy = t * (points[0].Vector.Y - points[1].Vector.Y);
        float tv = t * points[1].Vector.W / plane;
        points[k].Vector.X = points[0].Vector.X - dx;
        points[k].Vector.Y = points[0].Vector.Y - dy;
        points[k].Vector.Z = ScreenMax.Vector.Z;
        points[k].Vector.W = ScreenMax.Vector.W;
        vertices[k].u = vertices[0].u + tv * (vertices[1].u - vertices[0].u);
        vertices[k].v = vertices[0].v + tv * (vertices[1].v - vertices[0].v);
        vertices[k].r = static_cast<int>(static_cast<float>(static_cast<unsigned int>(vertices[0].r)) +
                                         tv * static_cast<float>(static_cast<unsigned int>(vertices[1].r) -
                                                                   static_cast<unsigned int>(vertices[0].r)));
        vertices[k].g = static_cast<int>(static_cast<float>(static_cast<unsigned int>(vertices[0].g)) +
                                         tv * static_cast<float>(static_cast<unsigned int>(vertices[1].g) -
                                                                   static_cast<unsigned int>(vertices[0].g)));
        vertices[k].b = static_cast<int>(static_cast<float>(static_cast<unsigned int>(vertices[0].b)) +
                                         tv * static_cast<float>(static_cast<unsigned int>(vertices[1].b) -
                                                                   static_cast<unsigned int>(vertices[0].b)));
        vertices[k].a = static_cast<int>(static_cast<float>(static_cast<unsigned int>(vertices[0].a)) +
                                         tv * static_cast<float>(static_cast<unsigned int>(vertices[1].a) -
                                                                   static_cast<unsigned int>(vertices[0].a)));
        codes[k] = 0;
        if (points[k].Vector.X < ScreenMin.Vector.X) {
            codes[k] |= 2;
        }
        if (points[k].Vector.X > ScreenMax.Vector.X) {
            codes[k] |= 1;
        }
        if (points[k].Vector.Y < ScreenMin.Vector.Y) {
            codes[k] |= 8;
        }
        if (points[k].Vector.Y > ScreenMax.Vector.Y) {
            codes[k] |= 4;
        }
        if (codes[0] & codes[1]) {
            return false;
        }
        outside = codes[0] | codes[1];
    }
    if (outside & 8) {
        float t = (points[0].Vector.Y - ScreenMin.Vector.Y) / (points[0].Vector.Y - points[1].Vector.Y);
        int k = (codes[0] & 8) == 0;
        float dx = t * (points[0].Vector.X - points[1].Vector.X);
        float dz = t * (points[0].Vector.Z - points[1].Vector.Z);
        float dw = t * (points[0].Vector.W - points[1].Vector.W);
        points[k].Vector.X = points[0].Vector.X - dx;
        points[k].Vector.Y = ScreenMin.Vector.Y;
        points[k].Vector.Z = points[0].Vector.Z - dz;
        points[k].Vector.W = points[0].Vector.W - dw;
        vertices[k].u = vertices[0].u + t * (vertices[1].u - vertices[0].u);
        vertices[k].v = vertices[0].v + t * (vertices[1].v - vertices[0].v);
        vertices[k].r = static_cast<int>(static_cast<float>(static_cast<unsigned int>(vertices[0].r)) +
                                         t * static_cast<float>(static_cast<unsigned int>(vertices[1].r) -
                                                                   static_cast<unsigned int>(vertices[0].r)));
        vertices[k].g = static_cast<int>(static_cast<float>(static_cast<unsigned int>(vertices[0].g)) +
                                         t * static_cast<float>(static_cast<unsigned int>(vertices[1].g) -
                                                                   static_cast<unsigned int>(vertices[0].g)));
        vertices[k].b = static_cast<int>(static_cast<float>(static_cast<unsigned int>(vertices[0].b)) +
                                         t * static_cast<float>(static_cast<unsigned int>(vertices[1].b) -
                                                                   static_cast<unsigned int>(vertices[0].b)));
        vertices[k].a = static_cast<int>(static_cast<float>(static_cast<unsigned int>(vertices[0].a)) +
                                         t * static_cast<float>(static_cast<unsigned int>(vertices[1].a) -
                                                                   static_cast<unsigned int>(vertices[0].a)));
        codes[k] = 0;
        if (points[k].Vector.X < ScreenMin.Vector.X) {
            codes[k] |= 2;
        }
        if (points[k].Vector.X > ScreenMax.Vector.X) {
            codes[k] |= 1;
        }
        if (codes[0] & codes[1]) {
            return false;
        }
        outside = codes[0] | codes[1];
    }
    if (outside & 4) {
        float t = (points[0].Vector.Y - ScreenMax.Vector.Y) / (points[0].Vector.Y - points[1].Vector.Y);
        int k = (codes[0] & 4) == 0;
        float dx = t * (points[0].Vector.X - points[1].Vector.X);
        float dz = t * (points[0].Vector.Z - points[1].Vector.Z);
        float dw = t * (points[0].Vector.W - points[1].Vector.W);
        points[k].Vector.X = points[0].Vector.X - dx;
        points[k].Vector.Y = ScreenMax.Vector.Y;
        points[k].Vector.Z = points[0].Vector.Z - dz;
        points[k].Vector.W = points[0].Vector.W - dw;
        vertices[k].u = vertices[0].u + t * (vertices[1].u - vertices[0].u);
        vertices[k].v = vertices[0].v + t * (vertices[1].v - vertices[0].v);
        vertices[k].r = static_cast<int>(static_cast<float>(static_cast<unsigned int>(vertices[0].r)) +
                                         t * static_cast<float>(static_cast<unsigned int>(vertices[1].r) -
                                                                   static_cast<unsigned int>(vertices[0].r)));
        vertices[k].g = static_cast<int>(static_cast<float>(static_cast<unsigned int>(vertices[0].g)) +
                                         t * static_cast<float>(static_cast<unsigned int>(vertices[1].g) -
                                                                   static_cast<unsigned int>(vertices[0].g)));
        vertices[k].b = static_cast<int>(static_cast<float>(static_cast<unsigned int>(vertices[0].b)) +
                                         t * static_cast<float>(static_cast<unsigned int>(vertices[1].b) -
                                                                   static_cast<unsigned int>(vertices[0].b)));
        vertices[k].a = static_cast<int>(static_cast<float>(static_cast<unsigned int>(vertices[0].a)) +
                                         t * static_cast<float>(static_cast<unsigned int>(vertices[1].a) -
                                                                   static_cast<unsigned int>(vertices[0].a)));
        codes[k] = 0;
        if (points[k].Vector.X < ScreenMin.Vector.X) {
            codes[k] |= 2;
        }
        if (points[k].Vector.X > ScreenMax.Vector.X) {
            codes[k] |= 1;
        }
        if (codes[0] & codes[1]) {
            return false;
        }
        outside = codes[0] | codes[1];
    }
    if (outside & 2) {
        float plane = ScreenMin.Vector.X;
        float t = (points[0].Vector.X - plane) / (points[0].Vector.X - points[1].Vector.X);
        int k = (codes[0] & 2) == 0;
        float dy = t * (points[0].Vector.Y - points[1].Vector.Y);
        float dz = t * (points[0].Vector.Z - points[1].Vector.Z);
        float dw = t * (points[0].Vector.W - points[1].Vector.W);
        points[k].Vector.X = plane;
        points[k].Vector.Y = points[0].Vector.Y - dy;
        points[k].Vector.Z = points[0].Vector.Z - dz;
        points[k].Vector.W = points[0].Vector.W - dw;
        vertices[k].u = vertices[0].u + t * (vertices[1].u - vertices[0].u);
        vertices[k].v = vertices[0].v + t * (vertices[1].v - vertices[0].v);
        vertices[k].r = static_cast<int>(static_cast<float>(static_cast<unsigned int>(vertices[0].r)) +
                                         t * static_cast<float>(static_cast<unsigned int>(vertices[1].r) -
                                                                   static_cast<unsigned int>(vertices[0].r)));
        vertices[k].g = static_cast<int>(static_cast<float>(static_cast<unsigned int>(vertices[0].g)) +
                                         t * static_cast<float>(static_cast<unsigned int>(vertices[1].g) -
                                                                   static_cast<unsigned int>(vertices[0].g)));
        vertices[k].b = static_cast<int>(static_cast<float>(static_cast<unsigned int>(vertices[0].b)) +
                                         t * static_cast<float>(static_cast<unsigned int>(vertices[1].b) -
                                                                   static_cast<unsigned int>(vertices[0].b)));
        vertices[k].a = static_cast<int>(static_cast<float>(static_cast<unsigned int>(vertices[0].a)) +
                                         t * static_cast<float>(static_cast<unsigned int>(vertices[1].a) -
                                                                   static_cast<unsigned int>(vertices[0].a)));
        codes[k] = 0;
    }
    if (outside & 1) {
        float plane = ScreenMax.Vector.X;
        float t = (points[0].Vector.X - plane) / (points[0].Vector.X - points[1].Vector.X);
        int k = (codes[0] & 1) == 0;
        float dy = t * (points[0].Vector.Y - points[1].Vector.Y);
        float dz = t * (points[0].Vector.Z - points[1].Vector.Z);
        float dw = t * (points[0].Vector.W - points[1].Vector.W);
        points[k].Vector.X = plane;
        points[k].Vector.Y = points[0].Vector.Y - dy;
        points[k].Vector.Z = points[0].Vector.Z - dz;
        points[k].Vector.W = points[0].Vector.W - dw;
        vertices[k].u = vertices[0].u + t * (vertices[1].u - vertices[0].u);
        vertices[k].v = vertices[0].v + t * (vertices[1].v - vertices[0].v);
        vertices[k].r = static_cast<int>(static_cast<float>(static_cast<unsigned int>(vertices[0].r)) +
                                         t * static_cast<float>(static_cast<unsigned int>(vertices[1].r) -
                                                                   static_cast<unsigned int>(vertices[0].r)));
        vertices[k].g = static_cast<int>(static_cast<float>(static_cast<unsigned int>(vertices[0].g)) +
                                         t * static_cast<float>(static_cast<unsigned int>(vertices[1].g) -
                                                                   static_cast<unsigned int>(vertices[0].g)));
        vertices[k].b = static_cast<int>(static_cast<float>(static_cast<unsigned int>(vertices[0].b)) +
                                         t * static_cast<float>(static_cast<unsigned int>(vertices[1].b) -
                                                                   static_cast<unsigned int>(vertices[0].b)));
        vertices[k].a = static_cast<int>(static_cast<float>(static_cast<unsigned int>(vertices[0].a)) +
                                         t * static_cast<float>(static_cast<unsigned int>(vertices[1].a) -
                                                                   static_cast<unsigned int>(vertices[0].a)));
        codes[k] = 0;
    }
    return true;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", __12cLineBuilderRPUl);
#ifdef SKIP_ASM
cLineBuilder::cLineBuilder(unsigned long*& packet)
{
    mppPacket = &packet;
    VifPtr = UNCACHED_ACCEL(unsigned long*, packet);
    DMATag = 0;
    CurrentPrim = 0;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", CloseStrip__12cLineBuilder);
#ifdef SKIP_ASM
// Pads the packet to a quadword and writes the open strip's tags (its vertex count in the GIF tag).
void cLineBuilder::CloseStrip()
{
    if (StripLen & 1) {
        *VifPtr++ = 0;
    }
    CurrentPrim[0] = (unsigned long)0x14000000 << 32 | 1;
    CurrentPrim[1] = 0;
    CurrentPrim[2] = 0x4A;
    CurrentPrim[3] = 0;
    CurrentPrim[4] = SCE_GIF_SET_TAG(StripLen, 1, 0, 0, SCE_GIF_REGLIST, 3);
    CurrentPrim[5] = 0x521;
    CurrentPrim += 6;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", _$_12cLineBuilder);
#ifdef SKIP_ASM
// 97.07%: registers only (see docs/problematic_functions.md).
cLineBuilder::~cLineBuilder()
{
    if (DMATag != 0) {
        if (CurrentPrim != 0) {
            CloseStrip();
        }
        unsigned long* header = DMATag;
        int qwc = (VifPtr - header) / 2;
        header[0] = (qwc - 1) | DMA_TAG_CNT;
        DMATag[1] = 0;
        DMATag[2] = 0;
        unsigned int count = qwc;
        DMATag[3] = static_cast<unsigned long>((count - 2) | VIF_DIRECT) << 32;
        unsigned long* start =
            reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(DMATag) & 0x0FFFFFFF);
        unsigned long* end =
            reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(VifPtr) & 0x0FFFFFFF);
        VifPtr = end;
        DMATag = start;
        static_cast<cPS2GraphicsMan*>(GrMan)->AddDMAToWorld(start, end, false);
        VifPtr += 2;
        *mppPacket = VifPtr;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", AddVertex__12cLineBuilderRC9tBxVertexRC8t4Vector);
#ifdef SKIP_ASM
// RGBAQ, ST and XYZ for one vertex (pos.Vector.W is Q).
void cLineBuilder::AddVertex(const tBxVertex& vertex, const t4Vector& pos)
{
    VifPtr[0] = vertex.r | (unsigned long)vertex.g << 8 | (unsigned long)vertex.b << 16 |
                    (unsigned long)vertex.a << 24 | (unsigned long)*(const int*)&pos.Vector.W << 32;
    union {
        float f;
        int i;
    } us, ut;
    us.f = vertex.u * pos.Vector.W;
    ut.f = vertex.v * pos.Vector.W;
    VifPtr[1] = (unsigned long)us.i | ((unsigned long)ut.i << 32);
    VifPtr[2] = (int)pos.Vector.X | (unsigned long)(int)pos.Vector.Y << 16 | (unsigned long)(int)(pos.Vector.Z * pos.Vector.W) << 32;
    VifPtr += 3;
    StripLen++;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", BeginStrip__12cLineBuilderRC9tBxVertexRC8t4Vector);
#ifdef SKIP_ASM
void cLineBuilder::BeginStrip(const tBxVertex& vertex, const t4Vector& pos)
{
    if (DMATag == 0) {
        DMATag = VifPtr;
        VifPtr += 4;
    } else if (CurrentPrim != 0) {
        CloseStrip();
    }
    CurrentPrim = VifPtr;
    VifPtr += 6;
    StripLen = 0;
    AddVertex(vertex, pos);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", __12cPS2GridMeshiiP15cPS2GraphicsMani);
#ifdef SKIP_ASM
// One block holds both packed vertex buffers and both strip arrays; mbOK says whether it was allocated.
cPS2GridMesh::cPS2GridMesh(int width, int height, cPS2GraphicsMan* gfxMan, int flags)
{
    int pitch = width * 2;
    int rows = height - 1;
    m_iNumStrip = rows;
    m_iStripLen = pitch;
    m_pGfxMan = gfxMan;
    Scale = 20000.0f;
    PackScale = 32767.0f / 20000.0f;
    m_iWidth = width;
    m_iHeight = height;
    int size = GetPacketSize(rows, pitch);
    char* mem = new ("GridMeshMem", flags, 0) char[size * 2 + (m_iNumStrip << 5)];
    m_pMem = mem;
    if (mem == 0) {
        mbOK = false;
    } else {
        char* cursor = mem + size;
        int rowCount = m_iNumStrip;
        Packets[1] = cursor;
        cursor += size;
        Strips[0] = reinterpret_cast<tGridStrip*>(cursor);
        mbOK = true;
        cursor += rowCount * 16;
        Strips[1] = reinterpret_cast<tGridStrip*>(cursor);
        Packets[0] = mem;
        BuildPacket(rowCount, m_iStripLen, Strips[0], mem);
        BuildPacket(m_iNumStrip, m_iStripLen, Strips[1], Packets[1]);
        m_bUpdate = 0;
        m_ActiveHandle = -1;
    }
}
#endif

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
    delete[] m_pMem;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", Update__12cPS2GridMeshP8t3Vector);
#ifdef SKIP_ASM
// Packs each strip's two rows of vertices, interleaved, into the buffer not in use.
void cPS2GridMesh::Update(t3Vector* verts)
{
    int buffer = m_ActiveHandle == 0;
    for (int strip = 0; strip < m_iNumStrip; strip++) {
        int width = m_iWidth;
        tGridStrip* pAStrip = &Strips[buffer][strip];
        int row = strip * width;
        int nextRow = row + width;
        int k = 0;
        int i = 0;
        if (i < m_iWidth) {
            t3Vector* lower = &verts[nextRow];
            t3Vector* upper = &verts[row];
            do {
                PackVertex(pAStrip->Verts, k, *upper);
                PackVertex(pAStrip->Verts, k + 1, *lower);
                k += 2;
                upper++;
                lower++;
                i++;
            } while (i < m_iWidth);
        }
    }
    m_bUpdate = 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", Update__12cPS2GridMeshP8t2Vector);
#ifdef SKIP_ASM
// As Update(t3Vector*), for the UVs.
void cPS2GridMesh::Update(t2Vector* uvs)
{
    int buffer = m_ActiveHandle == 0;
    for (int strip = 0; strip < m_iNumStrip; strip++) {
        int width = m_iWidth;
        tGridStrip* pAStrip = &Strips[buffer][strip];
        int row = strip * width;
        int nextRow = row + width;
        int k = 0;
        int i = 0;
        if (i < m_iWidth) {
            t2Vector* lower = reinterpret_cast<t2Vector*>((nextRow << 3) + reinterpret_cast<int>(uvs));
            t2Vector* upper = reinterpret_cast<t2Vector*>((row << 3) + reinterpret_cast<int>(uvs));
            do {
                PackUv(pAStrip->Uvs, k, *upper);
                PackUv(pAStrip->Uvs, k + 1, *lower);
                k += 2;
                upper++;
                lower++;
                i++;
            } while (i < m_iWidth);
        }
    }
    m_bUpdate = 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", Update__12cPS2GridMeshP8t3VectorP5tARGB);
#ifdef SKIP_ASM
// As Update(t3Vector*), packing each vertex's colour too.
void cPS2GridMesh::Update(t3Vector* verts, tARGB* colours)
{
    int buffer = m_ActiveHandle == 0;
    for (int strip = 0; strip < m_iNumStrip; strip++) {
        tGridStrip* pAStrip = &Strips[buffer][strip];
        int width = m_iWidth;
        int row = strip * width;
        int nextRow = row + width;
        int k = 0;
        int i = 0;
        if (i < m_iWidth) {
            t3Vector* nextVert = &verts[nextRow];
            t3Vector* vert = &verts[row];
            // The colour rows as byte offsets added to the base (DevvyDont form); &colours[row] adds the base
            // first (98.78%).
            tARGB* nextColour =
                reinterpret_cast<tARGB*>(nextRow * static_cast<int>(sizeof(tARGB)) + reinterpret_cast<int>(colours));
            tARGB* colour =
                reinterpret_cast<tARGB*>(row * static_cast<int>(sizeof(tARGB)) + reinterpret_cast<int>(colours));
            do {
                PackColour(pAStrip->Colours, k, *colour);
                PackVertex(pAStrip->Verts, k, *vert);
                PackColour(pAStrip->Colours, k + 1, *nextColour);
                PackVertex(pAStrip->Verts, k + 1, *nextVert);
                k += 2;
                vert++;
                colour++;
                nextVert++;
                nextColour++;
                i++;
            } while (i < m_iWidth);
        }
    }
    m_bUpdate = 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", Update__12cPS2GridMeshP8t3VectorP5tARGBP8t2Vector);
#ifdef SKIP_ASM
// As Update(t3Vector*), for positions, colours and UVs. The first time, it fills both strip buffers.
void cPS2GridMesh::Update(t3Vector* verts, tARGB* colours, t2Vector* uvs)
{
    int first = 0;
    if (m_ActiveHandle < 0) {
        m_ActiveHandle = 0;
        first = 1;
    }
    int buffer = m_ActiveHandle == 0;
    int strip;
    for (strip = 0; strip < m_iNumStrip; strip++) {
        tGridStrip* pAStrip = &Strips[buffer][strip];
        int row = strip * m_iWidth;
        int nextRow = row + m_iWidth;
        int k = 0;
        for (int i = 0; i < m_iWidth; i++) {
            PackUv(pAStrip->Uvs, k, uvs[row]);
            PackColour(pAStrip->Colours, k, colours[row]);
            PackVertex(pAStrip->Verts, k, verts[row]);
            PackUv(pAStrip->Uvs, k + 1, uvs[nextRow]);
            PackColour(pAStrip->Colours, k + 1, colours[nextRow]);
            PackVertex(pAStrip->Verts, k + 1, verts[nextRow]);
            k += 2;
            row++;
            nextRow++;
        }
    }
    // The first time, the other buffer too: the same loop again, sharing the strip counter.
    if (first) {
        buffer = 0;
        for (strip = 0; strip < m_iNumStrip; strip++) {
            tGridStrip* pAStrip = &Strips[buffer][strip];
            int row = strip * m_iWidth;
            int nextRow = row + m_iWidth;
            int k = 0;
            for (int i = 0; i < m_iWidth; i++) {
                PackUv(pAStrip->Uvs, k, uvs[row]);
                PackColour(pAStrip->Colours, k, colours[row]);
                PackVertex(pAStrip->Verts, k, verts[row]);
                PackUv(pAStrip->Uvs, k + 1, uvs[nextRow]);
                PackColour(pAStrip->Colours, k + 1, colours[nextRow]);
                PackVertex(pAStrip->Verts, k + 1, verts[nextRow]);
                k += 2;
                row++;
                nextRow++;
            }
        }
    }
    m_bUpdate = 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", PackVertex__12cPS2GridMeshPsiRC8t3Vector);
#ifdef SKIP_ASM
void cPS2GridMesh::PackVertex(short* verts, int index, const t3Vector& pos)
{
    float scale = PackScale;
    t3Vector p;
    p.Vector.X = pos.Vector.X * scale;
    p.Vector.Y = pos.Vector.Y * scale;
    p.Vector.Z = pos.Vector.Z * scale;
    int i = index * 3;
    verts[i] = (short)p.Vector.X;
    verts[i + 1] = (short)p.Vector.Y;
    verts[i + 2] = (short)p.Vector.Z;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", PackColour__12cPS2GridMeshPsiRC5tARGB);
#ifdef SKIP_ASM
// Each channel is clamped to 0..1 and scaled to 5 bits (31 at most); alpha only keeps whether it is non-zero.
void cPS2GridMesh::PackColour(short* colours, int index, const tARGB& colour)
{
    unsigned char r = (int)(bracket(0.0f, colour.R, 1.0f) * 32.0f);
    unsigned char g = (int)(bracket(0.0f, colour.G, 1.0f) * 32.0f);
    unsigned char b = (int)(bracket(0.0f, colour.B, 1.0f) * 32.0f);
    unsigned char a = (int)(bracket(0.0f, colour.A, 1.0f) * 32.0f);
    if (r >= 32) {
        r = 31;
    }
    if (g >= 32) {
        g = 31;
    }
    if (b >= 32) {
        b = 31;
    }
    unsigned int bit = a; // the alpha bit: set for any non-zero alpha
    if (bit) {
        bit = 1;
    }
    colours[index] = bit << 15 | b << 10 | g << 5 | r;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", PackUv__12cPS2GridMeshPsiRC8t2Vector);
#ifdef SKIP_ASM
void cPS2GridMesh::PackUv(short* uvs, int index, const t2Vector& uv)
{
    uvs[index * 2 + 0] = (int)(uv.Vector.X * 4096.0f);
    uvs[index * 2 + 1] = (int)(uv.Vector.Y * 4096.0f);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", Render__12cPS2GridMeshPC8t4MatrixPC20tMaterialBlockRecordP8t4Matrix);
#ifdef SKIP_ASM
void cPS2GridMesh::Render(const t4Matrix* instanceMatrix, const tMaterialBlockRecord* materials, t4Matrix* textureMatrix)
{
    Render(instanceMatrix, materials->m_Materials[0].m_pMaterial->m_sTexture, textureMatrix);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", Render__12cPS2GridMeshPC8t4MatrixiP8t4Matrix);
#ifdef SKIP_ASM
// 97.09%: registers in the deferred packet code, as in the AddDMAToWorld users. See docs/problematic_functions.md.
// Flips to the strip buffer just updated, then queues the grid: the transform packet (the instance matrix scaled
// by the mesh's scale) and a call into the current strip buffer.
void cPS2GridMesh::Render(const t4Matrix* instanceMatrix, int texture, t4Matrix* textureMatrix)
{
    if (m_bUpdate) {
        m_bUpdate = 0;
        m_ActiveHandle = (m_ActiveHandle + 1) & 1;
    }
    if (m_pGfxMan->NetMatrixValid == 0) {
        m_pGfxMan->ComputeNetMatrix();
    }
    m_pGfxMan->CurrentDrawState()->m_bitGroups[0] =
        (m_pGfxMan->CurrentDrawState()->m_bitGroups[0] & ~DS_VIFCODESTATE_BITS) | (VIFCODE_OBJECT << DS_VIFCODESTATE_SHIFT);
    m_pGfxMan->CurrentDrawState()->m_bitGroups[3] &= ~DS_DMADATAPTR_BITS;
    m_pGfxMan->SetTexture(texture, 0);
    unsigned long* cursor = m_pGfxMan->VifPtr;
    t4Matrix matrix = *instanceMatrix;
    t4Vector scale(Scale, Scale, Scale, 1.0f);
    t4Matrix scaled = instanceMatrix->scale(scale);
    unsigned long* packet =
        reinterpret_cast<unsigned long*>(SPRMan->GetBuffer(reinterpret_cast<char*>(cursor), -1, 0));
    m_pGfxMan->WriteModelHeader(scaled, reinterpret_cast<const t4Vector*>(&matrix), reinterpret_cast<int>(&scale),
                             textureMatrix, 0, textureMatrix ? 0x22 : 0x20, packet);
    packet[0] = static_cast<unsigned long>(reinterpret_cast<unsigned int>(Packets[m_ActiveHandle])) << 32 | DMA_TAG_CALL;
    packet[1] = 0;
    packet += 2;
    cursor = reinterpret_cast<unsigned long*>(SPRMan->FlushTo(reinterpret_cast<char*>(packet), 4));
    cPS2DeferManager* deferMan = m_pGfxMan->mpDeferMan;
    sDrawState* state = m_pGfxMan->m_pCurrentDrawState;
    unsigned long* current = m_pGfxMan->VifPtr;
    if (deferMan->mNumSubmitDMA < 0xA28) {
        state->m_bitGroups[2] =
            (state->m_bitGroups[2] & ~DS_VIEWPORT_BITS) | (deferMan->mActivePortIndex & DS_VIEWPORT_BITS);
        int unknown = deferMan->mCurViewState;
        tDeferPacket* deferPacket = reinterpret_cast<tDeferPacket*>(
            (deferMan->mNumSubmitDMA++ << 7) + (reinterpret_cast<unsigned int>(deferMan->Packets) | 0x30000000));
        deferPacket->DrawState = *state;
        deferPacket->Start = current;
        deferPacket->End = cursor;
        deferPacket->ViewState = unknown;
        deferPacket->Flag = false;
    }
    m_pGfxMan->VifPtr = cursor + 2;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetPacketSize__12cPS2GridMeshii);
#ifdef SKIP_ASM
// Splits the strips into chunks of at most 0xDB quadwords, then totals the DMA packet quadwords of one buffer.
int cPS2GridMesh::GetPacketSize(int numStrip, int stripLen)
{
    int step = stripLen * 3 + 1;
    int nextHeader = 2;
    int firstHeader = 0x1D;
    NumChunks = 0;
    Chunks[0].NumStrips = 0;
    Chunks[0].NumVertices = 0;
    do {
        if (NumChunks == 0) {
            Chunks[NumChunks].Size = firstHeader;
        } else {
            Chunks[NumChunks].Size = nextHeader;
        }
        Chunks[NumChunks].Size += Chunks[NumChunks].NumStrips;
        Chunks[NumChunks].Size += Chunks[NumChunks].NumVertices * 3;
        int size = Chunks[NumChunks].Size + step;
        if (size < 0xDB) {
            Chunks[NumChunks].Size = size;
            numStrip--;
            Chunks[NumChunks].NumStrips++;
            Chunks[NumChunks].NumVertices += stripLen;
            if (numStrip == 0) {
                NumChunks++;
            }
        } else {
            NumChunks++;
            Chunks[NumChunks].NumStrips = 0;
            Chunks[NumChunks].NumVertices = 0;
        }
    } while (numStrip > 0);
    m_iDMASize = 1;
    for (int i = 0; i < NumChunks; i++) {
        // Each array's size in quadwords, rounded up (bytes / 16 plus one for a remainder).
        int total = 6;
        total += ((Chunks[i].NumStrips * 2) & 15 ? 1 : 0) + (Chunks[i].NumStrips * 2) / 16;
        total += 1;
        total += ((Chunks[i].NumVertices * 4) & 15 ? 1 : 0) + (Chunks[i].NumVertices * 4) / 16;
        total += 1;
        total += ((Chunks[i].NumVertices * 2) & 15 ? 1 : 0) + (Chunks[i].NumVertices * 2) / 16;
        total += 1;
        total += ((Chunks[i].NumVertices * 6) & 15 ? 1 : 0) + (Chunks[i].NumVertices * 6) / 16;
        total += 1;
        m_iDMASize += total;
    }
    m_iDMASize += 2;
    return m_iDMASize << 4;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", BuildPacket__12cPS2GridMeshiiP10tGridStripPc);
#ifdef SKIP_ASM
extern char D_2320[], D_2358[]; // the VU1 grid mesh programs (first chunk, later chunks)

// A VIF UNPACK code: VU address, element count, FLG bit (address relative to TOPS) and the command byte, as the
// high word. An inline, not a macro: the count and the FLG bit are ORed together before the address, as retail
// does (a single expression folds the FLG constant into the address). No PSP counterpart (DevvyDont's inline).
static inline unsigned int VifUnpackCode(int addr, int num, int flg, unsigned int cmd)
{
    return addr | ((num << 16) | (flg << 15)) | cmd;
}

// 87.85%: same logic; register allocation differs (retail's i/base are a6/a7, ours a5/a6) and retail moves each
// section's new p through a temporary register. See docs/problematic_functions.md.
// Unnamed: builds one strip buffer's DMA packet in mem (a VIF unpack of the strip lengths, UVs, vertices and
// colours for each chunk, then the program call) and points the strips at their data in it.
void cPS2GridMesh::BuildPacket(int numStrip, int stripLen, tGridStrip* strips, char* mem)
{
    unsigned int first = reinterpret_cast<unsigned int>(D_2320) >> 3;
    unsigned int next = reinterpret_cast<unsigned int>(D_2358) >> 3;
    MEM_fill(mem, 0, m_iDMASize << 4);
    unsigned long* p = reinterpret_cast<unsigned long*>(mem);
    p[0] = (m_iDMASize - 3) | DMA_TAG_CNT;
    p[1] = 0;
    int strip = 0;
    unsigned long nreg = 3;
    unsigned long regs = 0x412;
    p += 2;
    // Each chunk: the row/mode set-up, a GIF tag, the strip lengths, then the UVs, vertices and colours
    // (each padded to a quadword), then the program call.
    for (int i = 0; i < NumChunks; i++) {
        int base = 0x1B;
        if (i != 0) {
            base = 0;
        }
        p[0] = 0x0500000001000101;
        p[1] = static_cast<unsigned long>(DMA_TAG_REF) << 32;
        p[2] = 0x3F8000003F800000;
        p[3] = 0x3F8000003F800000;
        p += 4;
        p[0] = 0x0400000000000000;
        p[1] = static_cast<unsigned long>(base | 0x6C028000) << 32;
        p[2] = SCE_GIF_SET_TAG(Chunks[i].NumVertices, 1, 1, 0x5C, SCE_GIF_PACKED, 0);
        p[2] |= nreg << 60;
        p[3] = regs;
        p[4] = Chunks[i].NumStrips;
        p[5] = Chunks[i].NumVertices;
        p[6] = 0;
        p[7] = static_cast<unsigned long>(VifUnpackCode(base + 2, Chunks[i].NumStrips, 1, 0x66000000)) << 32;
        p += 8;
        short* lengths = reinterpret_cast<short*>(p);
        for (int j = 0; j < Chunks[i].NumStrips; j++) {
            lengths[j] = stripLen;
        }
        int lengthQwords = (Chunks[i].NumStrips * 2) / 16;
        p += (((Chunks[i].NumStrips * 2) & 15) ? lengthQwords + 1 : lengthQwords) * 2;
        int vertAddr = base + 2 + Chunks[i].NumStrips;
        p[0] = 0x5050505020000000;
        int uvAddr = vertAddr + Chunks[i].NumVertices;
        int colourAddr = uvAddr + Chunks[i].NumVertices;
        p[1] = static_cast<unsigned long>(VifUnpackCode(uvAddr, Chunks[i].NumVertices, 1, 0x75000000)) << 32;
        p += 2;
        short* uvs = reinterpret_cast<short*>(p);
        int uvQwords = (Chunks[i].NumVertices * 4) / 16;
        p += (((Chunks[i].NumVertices * 4) & 15) ? uvQwords + 1 : uvQwords) * 2;
        p[0] = 0x4040404020000000;
        p[1] = static_cast<unsigned long>(VifUnpackCode(vertAddr, Chunks[i].NumVertices, 1, 0x79000000)) << 32;
        p += 2;
        short* verts = reinterpret_cast<short*>(p);
        int vertQwords = (Chunks[i].NumVertices * 6) / 16;
        p += (((Chunks[i].NumVertices * 6) & 15) ? vertQwords + 1 : vertQwords) * 2;
        p[0] = 0x0100010100000000;
        p[1] = static_cast<unsigned long>(VifUnpackCode(colourAddr, Chunks[i].NumVertices, 1, 0x6F000000)) << 32;
        p += 2;
        short* colours = reinterpret_cast<short*>(p);
        int colourQwords = (Chunks[i].NumVertices * 2) / 16;
        p += (((Chunks[i].NumVertices * 2) & 15) ? colourQwords + 1 : colourQwords) * 2;
        if (i == 0) {
            p[0] = 0;
            p[1] = static_cast<unsigned long>(first | VIF_MSCAL) << 32;
        } else {
            p[0] = 0;
            p[1] = static_cast<unsigned long>(next | VIF_MSCAL) << 32;
        }
        p += 2;
        for (int j = 0; j < Chunks[i].NumStrips; j++) {
            int vertex = j * stripLen;
            strips[strip].Uvs = uvs + vertex * 2;
            strips[strip].Colours = colours + vertex;
            strips[strip].cnt = stripLen;
            strips[strip].Verts = verts + vertex * 3;
            strip++;
        }
    }
    p[3] = 0x0100010100000000;
    p[0] = DMA_TAG_RET | 1;
    p[2] = 0;
    p[1] = 0;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", addGarbageNode__FP12tGarbageNodePP12tGarbageNode);
#ifdef SKIP_ASM
void addGarbageNode(tGarbageNode* node, tGarbageNode** head)
{
    node->mNext = *head;
    *head = node;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", purgeGarbageNodes__FP12tGarbageNode);
#ifdef SKIP_ASM
void purgeGarbageNodes(tGarbageNode* node)
{
    tGarbageNode* next;
    while (node) {
        next = node->mNext;
        delete node;
        node = next;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", UpdateFullScreenEffects__15cPS2GraphicsMani);
#ifdef SKIP_ASM
void cPS2GraphicsMan::UpdateFullScreenEffects(int index)
{
    CopyFogSettings(index);
    SaveScreenTint(index);
    CopyGlowSettings(index);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", RenderFullScreenEffects__15cPS2GraphicsMani);
#ifdef SKIP_ASM
void cPS2GraphicsMan::RenderFullScreenEffects(int index)
{
    SavedScreenMatrix[index] = ScreenMatrix;
    SavedScissor[index] = Scissor;
    NumPathEventsCur0 = index + 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetLensFXCallBack__15cPS2GraphicsManPFPv_vPv);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetLensFXCallBack(void (*callback)(void* data), void* data)
{
    m_lensFxCallback = callback;
    m_lensFxCallbackArg = data;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", ResolveCharModel__15cPS2GraphicsManP15tMdfModelHeaderPcPiRiP17tMdfBlendedMatrixPf);
#ifdef SKIP_ASM
// Gives the matrix the id of an equal blended matrix in the table, adding it to the table when there is none.
static inline void resolveBlendedMatrixId(tMdfBlendedMatrix* matrix, tMdfBlendedMatrix* blendedMats, int& numParts)
{
    for (int k = 0;; k++) {
        if (k == numParts) {
            blendedMats[numParts].m_iNumMatrices = matrix->m_iNumMatrices;
            blendedMats[numParts].m_matrixList = matrix->m_matrixList;
            blendedMats[numParts].m_iMatrixId = numParts;
            matrix->m_iMatrixId = numParts;
            numParts++;
            return;
        }
        if (isSameBlendedMatrix(matrix, &blendedMats[k], 0, 0, 0)) {
            matrix->m_iMatrixId = k;
            return;
        }
    }
}

// Fixes up a loaded character model: turns the header's offsets into pointers into data, resolves the materials'
// texture names (and their alpha and environment map flags), rebases the bones' parents and the blended matrices'
// bones by parts' bone offsets, and shares the blended matrices through the list blendedMats (numBlendedMats
// entries, extended as needed). Ported from DevvyDont's matching body.
void cPS2GraphicsMan::ResolveCharModel(tMdfModelHeader* header, char* data, int* parts, int& numParts,
                                       tMdfBlendedMatrix* blendedMats, float* morphWeights)
{
    header->mpBoneWeights = reinterpret_cast<tMdfBlendedMatrix*>(data + header->mOffsetBoneWeights);
    header->mpWeightRefs = reinterpret_cast<tMpfMatrixBlock*>(data + header->mOffsetWeightRefs);
    tMdfBone* bones = reinterpret_cast<tMdfBone*>(data + header->mOffsetBones);
    tMdfMaterial* materials = reinterpret_cast<tMdfMaterial*>(data + header->mOffsetMaterialGroups);
    header->mpMorphWeights = morphWeights;
    for (int i = 0; i < header->mNumWeightRefs; i++) {
        header->mpWeightRefs[i].Ids = reinterpret_cast<int*>(data + reinterpret_cast<int>(header->mpWeightRefs[i].Ids));
    }
    for (int i = 0; i < header->mNumMaterialGroups; i++) {
        materials[i].Tracks =
            reinterpret_cast<tMdfTrack*>(data + reinterpret_cast<int>(materials[i].Tracks));
        for (int j = 0; j < materials[i].NumTracks; j++) {
            materials[i].Tracks[j].Keys = reinterpret_cast<tMdfKey*>(
                data + reinterpret_cast<int>(materials[i].Tracks[j].Keys));
            for (int k = 0; k < materials[i].Tracks[j].NumKeys; k++) {
                materials[i].Tracks[j].Keys[k].Unknown0 =
                    reinterpret_cast<int>(data) + materials[i].Tracks[j].Keys[k].Unknown0;
                materials[i].Tracks[j].Keys[k].Unknown4 += materials[i].Tracks[j].Keys[k].Unknown0;
            }
        }
        tMdfTextureName* name = reinterpret_cast<tMdfTextureName*>(data + materials[i].TextureId * 32);
        char* nameText = name->Name;
        char* secondName = name->SecondName;
        if (secondName[0]) {
            materials[i].Alpha = (int)(name->Alpha * 128.0f);
        } else {
            materials[i].Alpha = 0;
        }
        if (strncmp(nameText, "alph", 4) == 0 || (nameText[0] == 'e' && nameText[1] == 'a')) {
            materials[i].Flags |= 0x8000;
        }
        int envMap = 0;
        if (secondName[0] != 0) {
            if (secondName[0] == 'e' && secondName[1] == 'n' && secondName[2] == 'v') {
                unsigned char digit = secondName[3];
                if ((unsigned)(digit - '0') < 10) {
                    envMap = (char)digit - '0';
                }
            }
        }
        materials[i].TextureId = GetTextureID(nameText);
        materials[i].EnvMap = envMap;
    }
    for (int i = 0; i < header->mNumBones; i++) {
        if (bones[i].mParentId >= 0) {
            bones[i].mParentId = parts[bones[i].mParentPartId] + bones[i].mParentId;
        }
    }
    for (int i = 0; i < header->mNumBoneWeights; i++) {
        tMdfBlendedMatrix* matrix = &header->mpBoneWeights[i];
        matrix->m_matrixList = reinterpret_cast<tMdfBlendedMatrixComponent*>(
            data + reinterpret_cast<int>(matrix->m_matrixList));
        for (int j = 0; j < matrix->m_iNumMatrices; j++) {
            matrix->m_matrixList[j].m_iMatrixId += parts[matrix->m_matrixList[j].m_iPartId];
        }
        AddBlendedMatrix(*matrix);
        resolveBlendedMatrixId(matrix, blendedMats, numParts);
    }
    for (int i = 0; i < header->mNumWeightRefs; i++) {
        tMpfMatrixBlock* refs = &header->mpWeightRefs[i];
        for (int j = 0; j < refs->Count; j++) {
            refs->Ids[j] = header->mpBoneWeights[refs->Ids[j]].m_iMatrixId;
        }
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GenerateBlendedMatrices__15cPS2GraphicsManPC8t4MatrixPiPC17tMdfBlendedMatrixiP8t4Matrix);
#ifdef SKIP_ASM
// Builds each blended matrix as the weighted sum of its bone matrices (weights in hundredths) on VU0.
void cPS2GraphicsMan::GenerateBlendedMatrices(const t4Matrix* matrices, int* unknown, const tMdfBlendedMatrix* table,
                                              int count, t4Matrix* out)
{
    int i;

    if (out == 0) {
        out = BlendedMatrixBuffer;
    }
    // I = 0.01f. The clobber "$21" (s5, presumably meant for vi21) is why retail saves and restores s5.
    asm volatile("ctc2.ni %0, $vi21" : : "r"(0x3C23D70A) : "$21");
    for (i = 0; i < count; i++) {
        t4Matrix* dst = out++;
        const tMdfBlendedMatrix* m = &table[i];
        const tMdfBlendedMatrixComponent* c = m->m_matrixList;
        int j;
        asm volatile("qmtc2.ni %0, $vf5\n"
                     "vitof0.x $vf5, $vf5\n"
                     "lqc2 $vf1, 0x0(%1)\n"
                     "lqc2 $vf2, 0x10(%1)\n"
                     "vmuli.x $vf5, $vf5, I\n"
                     "lqc2 $vf3, 0x20(%1)\n"
                     "lqc2 $vf4, 0x30(%1)\n"
                     "vmulx.xyzw $vf1, $vf1, $vf5x\n"
                     "vmulx.xyzw $vf2, $vf2, $vf5x\n"
                     "vmulx.xyzw $vf3, $vf3, $vf5x\n"
                     "vmulx.xyzw $vf4, $vf4, $vf5x"
                     :
                     : "r"((int)c->m_iWeight), "r"(&matrices[c->m_iMatrixId]));
        c++;
        for (j = 1; j < m->m_iNumMatrices; j++) {
            asm volatile("qmtc2.ni %0, $vf5\n"
                         "vitof0.x $vf5, $vf5\n"
                         "lqc2 $vf6, 0x0(%1)\n"
                         "lqc2 $vf7, 0x10(%1)\n"
                         "vmuli.x $vf5, $vf5, I\n"
                         "lqc2 $vf8, 0x20(%1)\n"
                         "lqc2 $vf9, 0x30(%1)\n"
                         "vmulaw.xyzw ACC, $vf1, $vf0w\n"
                         "vmaddx.xyzw $vf1, $vf6, $vf5x\n"
                         "vmulaw.xyzw ACC, $vf2, $vf0w\n"
                         "vmaddx.xyzw $vf2, $vf7, $vf5x\n"
                         "vmulaw.xyzw ACC, $vf3, $vf0w\n"
                         "vmaddx.xyzw $vf3, $vf8, $vf5x\n"
                         "vmulaw.xyzw ACC, $vf4, $vf0w\n"
                         "vmaddx.xyzw $vf4, $vf9, $vf5x"
                         :
                         : "r"((int)c->m_iWeight), "r"(&matrices[c->m_iMatrixId]));
            c++;
        }
        asm volatile("sqc2 $vf1, 0x0(%0)\n"
                     "sqc2 $vf2, 0x10(%0)\n"
                     "sqc2 $vf3, 0x20(%0)\n"
                     "sqc2 $vf4, 0x30(%0)"
                     :
                     : "r"(dst));
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", update__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::update()
{
    cGraphicsMan::update();
}
#endif

INCLUDE_ASM("render/ps2graphicsman", DrawTrailStrips__15cPS2GraphicsManPC15BoardTrailInfoTiiibff);
#ifdef SKIP_ASM
// Draws each strip of 2 or more vertices with the same two values.
void cPS2GraphicsMan::DrawTrailStrips(const BoardTrailInfoT* strips, int numStrips, int unknown1, int unknown2,
                                    bool unknown3, float unknown4, float unknown5)
{
    for (; numStrips > 0; numStrips--, strips++) {
        if (strips->stripLength >= 2) {
            SendTrailRibbon(strips->verts, strips->startIndex, strips->stripLength, unknown1, unknown2, unknown3, unknown4,
                          unknown5);
        }
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", DrawTrailStripsEach__15cPS2GraphicsManPC15BoardTrailInfoTiiib);
#ifdef SKIP_ASM
// Draws each strip of 2 or more vertices with its own two values.
void cPS2GraphicsMan::DrawTrailStripsEach(const BoardTrailInfoT* strips, int numStrips, int unknown1, int unknown2,
                                    bool unknown3)
{
    for (; numStrips > 0; numStrips--, strips++) {
        if (strips->stripLength >= 2) {
            SendTrailRibbon(strips->verts, strips->startIndex, strips->stripLength, unknown1, unknown2, unknown3,
                          strips->alphaMultiplier, strips->alphaDelta);
        }
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", RenderMultipleBoardTrails__15cPS2GraphicsManP15BoardTrailInfoTi);
#ifdef SKIP_ASM
// The packet builder RenderMultipleBoardTrails keeps in scratchpad (gpScratchpadWork): the open DMA tag, VIF code and
// GIF tag of the packet at cur. No PSP counterpart; the helpers below are DevvyDont's inlines.
struct tPacketBuilder {
    /* 0x00 */ unsigned long* cur;
    /* 0x04 */ unsigned long* dma;
    /* 0x08 */ unsigned long* vif;
    /* 0x0C */ unsigned long* gif;
    /* 0x10 */ int Unknown10[2];
    /* 0x18 */ int cl;
    /* 0x1C */ int wl;
    /* 0x20 */ int fmt;
    /* 0x24 */ int addr;
    /* 0x28 */ int flg;
    /* 0x2C */ unsigned int state;
};

// Opens a DMA cnt packet at addr (uncached).
static inline void PacketBuilder_dmaBegin(tPacketBuilder* pkt, unsigned int addr)
{
    unsigned long* p = UNCACHED_ACCEL(unsigned long*, addr);
    pkt->state = 0;
    pkt->dma = p;
    pkt->cur = p + 2;
    pkt->cl = 1;
    pkt->wl = 1;
    pkt->fmt = 0xC;
    pkt->addr = 0;
}

// A VIF FLUSH.
static inline void PacketBuilder_flush(tPacketBuilder* pkt)
{
    pkt->cur[0] = 0;
    pkt->cur[1] = static_cast<unsigned long>(0x11000000) << 32;
    pkt->cur += 2;
}

// Opens a DIRECT block with an A+D GIF tag.
static inline void PacketBuilder_gifBegin(tPacketBuilder* pkt)
{
    pkt->state = 6;
    unsigned long* p = pkt->cur;
    pkt->vif = p;
    pkt->gif = p + 2;
    pkt->cur = p + 4;
}

// One A+D register write.
static inline void PacketBuilder_addReg(tPacketBuilder* pkt, unsigned long data, unsigned long reg)
{
    pkt->cur[0] = data;
    pkt->cur[1] = reg;
    pkt->cur += 2;
}

static inline void PacketBuilder_gifEnd(tPacketBuilder* pkt)
{
    pkt->state &= ~4;
    pkt->gif[0] = SCE_GIF_SET_TAG((reinterpret_cast<int>(pkt->cur) - reinterpret_cast<int>(pkt->gif) - 16) / 16, 1, 0, 0,
                                  SCE_GIF_PACKED, 1);
    pkt->gif[1] = SCE_GIF_PACKED_AD;
}

static inline void PacketBuilder_directEnd(tPacketBuilder* pkt)
{
    int size = reinterpret_cast<int>(pkt->cur) - reinterpret_cast<int>(pkt->vif);
    pkt->vif[0] = 0;
    pkt->vif[1] = static_cast<unsigned long>(static_cast<unsigned int>(((size - 16) / 16 & 0xFF) | VIF_DIRECT)) << 32;
    pkt->state = 0;
}

// Opens a VIF UNPACK to VU address 4.
static inline void PacketBuilder_unpackBegin(tPacketBuilder* pkt)
{
    pkt->state = 1;
    unsigned long* p = pkt->cur;
    pkt->addr = 4;
    pkt->vif = p;
    pkt->cur = p + 2;
    pkt->flg = 0;
}

static inline void PacketBuilder_addQuad(tPacketBuilder* pkt, const t4Vector& q)
{
    *reinterpret_cast<t4Vector*>(pkt->cur) = q;
    pkt->cur += 2;
}

static inline void PacketBuilder_unpackEnd(tPacketBuilder* pkt)
{
    pkt->state = 0;
    int size = reinterpret_cast<int>(pkt->cur) - reinterpret_cast<int>(pkt->vif);
    pkt->vif[0] = static_cast<unsigned long>(VIF_STCYCL | 0x101) << 32;
    int num = (size - 16) / 16 & 0xFF;
    unsigned long* dst = pkt->vif + 1;
    *dst = static_cast<unsigned long>(pkt->addr | (pkt->flg ? 0x8000 : 0) | num << 16 | 0x6C000000) << 32;
}

// Closes the DMA tag and moves the manager's packet pointer past it.
static inline void PacketBuilder_dmaEnd(tPacketBuilder* pkt, cPS2GraphicsMan* gm)
{
    pkt->dma[0] = ((pkt->cur - pkt->dma) / 2 - 1) | DMA_TAG_CNT;
    pkt->dma[1] = 0;
    unsigned long* p = pkt->cur;
    pkt->cur = 0;
    gm->VifPtr = reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(p) & 0x0FFFFFFF);
}

// Draws the board trails in passes (DevvyDont: RenderMultipleBoardTrails): marks their area in the destination
// alpha (FRAME alpha only, depth always), keeps it where the depth passes, clears it where it is behind, then
// draws the trails' edges with their own alpha where it is set (and, with cBoardTrail::m_DrawFixupLayer, a fix-up
// layer with FBA), all queued as one packet.
void cPS2GraphicsMan::RenderMultipleBoardTrails(BoardTrailInfoT* trails, int count)
{
    SetDefaultDrawState();
    CurrentDrawState()->drawLayer(3);
    CurrentDrawState()->m_bitGroups[0] =
        (CurrentDrawState()->m_bitGroups[0] & ~DS_VIFCODESTATE_BITS) | (VIFCODE_OBJECT << DS_VIFCODESTATE_SHIFT);
    CurrentDrawState()->DMADataPtr(0);
    if (NetMatrixValid == 0) {
        ComputeNetMatrix();
    }
    CurrentDrawState()->depthMaskMode(GM_ZMASK_ON);
    CurrentDrawState()->depthTestMode(GM_DEPTH_ALWAYS);
    CurrentDrawState()->alphaTestMode(GM_ATEST_NONE);
    CurrentDrawState()->alphaTestRef(0);
    CurrentDrawState()->blendMode(GM_SRCxSRC_ALPHA__DSTxONE_MINUS_SRC_ALPHA);
    SetTexture(getEffectTexMap(cBoardTrail::Texture()), 0);

    int width = GetScreenWidth();
    tPacketBuilder* pkt = static_cast<tPacketBuilder*>(gpScratchpadWork);
    unsigned int frame = FrameBufferPage;
    unsigned int zbuf = ZBufferPage;
    unsigned long* start = VifPtr;
    MEM_fill(pkt, 0, 0x30);

    {
        unsigned long* base = UNCACHED_ACCEL(unsigned long*, VifPtr);
        pkt->dma = base;
        pkt->cur = base + 2;
        pkt->cl = 1;
        pkt->wl = 1;
        pkt->fmt = 0xC;
        pkt->addr = 0;
    }
    PacketBuilder_gifBegin(pkt);
    PacketBuilder_addReg(pkt, static_cast<unsigned long>(frame) | static_cast<unsigned long>(width / 64) << 16 |
                                  static_cast<unsigned long>(0xFFFFFF) << 32, 76);
    PacketBuilder_addReg(pkt, static_cast<unsigned long>(zbuf | 0x1000000) | static_cast<unsigned long>(1) << 32, 78);
    PacketBuilder_addReg(pkt, 0x30000, 71);
    PacketBuilder_gifEnd(pkt);
    PacketBuilder_directEnd(pkt);
    PacketBuilder_unpackBegin(pkt);
    PacketBuilder_addQuad(pkt, GuardBandScale);
    PacketBuilder_addQuad(pkt, GuardBandOffset);
    PacketBuilder_unpackEnd(pkt);
    PacketBuilder_dmaEnd(pkt, this);
    DrawTrailStrips(trails, count, 0, 1, false, 0.0f, 0.0f);

    PacketBuilder_dmaBegin(pkt, reinterpret_cast<unsigned int>(VifPtr));
    PacketBuilder_flush(pkt);
    PacketBuilder_gifBegin(pkt);
    PacketBuilder_addReg(pkt, 0x50000, 71);
    PacketBuilder_addReg(pkt, 1, 74);
    PacketBuilder_gifEnd(pkt);
    PacketBuilder_directEnd(pkt);
    PacketBuilder_dmaEnd(pkt, this);
    DrawTrailStrips(trails, count, 0, 1, false, 0.0f, 0.0f);

    PacketBuilder_dmaBegin(pkt, reinterpret_cast<unsigned int>(VifPtr));
    PacketBuilder_flush(pkt);
    PacketBuilder_gifBegin(pkt);
    PacketBuilder_addReg(pkt, static_cast<unsigned long>(zbuf | 0x1000000), 78);
    PacketBuilder_addReg(pkt, 0x3C000, 71);
    PacketBuilder_addReg(pkt, 0, 74);
    PacketBuilder_gifEnd(pkt);
    PacketBuilder_directEnd(pkt);
    PacketBuilder_unpackBegin(pkt);
    {
        t4Vector flatScale;
        t4Vector flatOffset;
        flatScale.Vector.X = GuardBandScale.Vector.X;
        flatScale.Vector.Y = GuardBandScale.Vector.Y;
        flatScale.Vector.Z = 0.0f;
        flatScale.Vector.W = GuardBandScale.Vector.W;
        flatOffset.Vector.X = GuardBandOffset.Vector.X;
        flatOffset.Vector.Y = GuardBandOffset.Vector.Y;
        flatOffset.Vector.Z = 0.0f;
        flatOffset.Vector.W = GuardBandOffset.Vector.W;
        PacketBuilder_addQuad(pkt, flatScale);
        PacketBuilder_addQuad(pkt, flatOffset);
    }
    PacketBuilder_unpackEnd(pkt);
    PacketBuilder_dmaEnd(pkt, this);
    DrawTrailStrips(trails, count, 0, 1, false, 0.0f, 0.0f);

    PacketBuilder_dmaBegin(pkt, reinterpret_cast<unsigned int>(VifPtr));
    PacketBuilder_flush(pkt);
    PacketBuilder_gifBegin(pkt);
    PacketBuilder_addReg(pkt, static_cast<unsigned long>(frame) | static_cast<unsigned long>(width / 64) << 16, 76);
    PacketBuilder_addReg(pkt, 0x50000, 71);
    if (cBoardTrail::DrawFixupLayer()) {
        PacketBuilder_addReg(pkt, 1, 74);
    }
    PacketBuilder_gifEnd(pkt);
    PacketBuilder_directEnd(pkt);
    PacketBuilder_unpackBegin(pkt);
    PacketBuilder_addQuad(pkt, GuardBandScale);
    PacketBuilder_addQuad(pkt, GuardBandOffset);
    PacketBuilder_unpackEnd(pkt);
    PacketBuilder_dmaEnd(pkt, this);
    DrawTrailStripsEach(trails, count, 2, 0, true);
    DrawTrailStripsEach(trails, count, 0, 3, true);
    DrawTrailStripsEach(trails, count, 3, 4, true);
    DrawTrailStripsEach(trails, count, 4, 1, true);
    DrawTrailStripsEach(trails, count, 1, 5, true);

    if (cBoardTrail::DrawFixupLayer()) {
        PacketBuilder_dmaBegin(pkt, reinterpret_cast<unsigned int>(VifPtr));
        PacketBuilder_flush(pkt);
        PacketBuilder_gifBegin(pkt);
        PacketBuilder_addReg(pkt, 0x54000, 71);
        PacketBuilder_addReg(pkt, 0, 74);
        PacketBuilder_gifEnd(pkt);
        PacketBuilder_directEnd(pkt);
        PacketBuilder_dmaEnd(pkt, this);
        DrawTrailStripsEach(trails, count, 0, 1, true);

        PacketBuilder_dmaBegin(pkt, reinterpret_cast<unsigned int>(VifPtr));
        PacketBuilder_flush(pkt);
        PacketBuilder_gifBegin(pkt);
        PacketBuilder_addReg(pkt, 0x50000, 71);
        PacketBuilder_gifEnd(pkt);
        PacketBuilder_directEnd(pkt);
        PacketBuilder_dmaEnd(pkt, this);
    }

    AddDMAToWorld(start, VifPtr, false);
    VifPtr += 2;
    CurrentDrawState()->vifCodeState(VIFCODE_EMPTY);
    CurrentDrawState()->DMADataPtr(0);
    SetDefaultDrawState();
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SendTrailRibbon__15cPS2GraphicsManPP9tBxVertexiiiibff);
#ifdef SKIP_ASM
extern int gTrailUseAltProgram;  // set: the next trail uses the micro program at 0x3A00 (else 0x3A08); cleared on use
extern char Vu1RibbonAltEntry[]; // VU1 micro addresses 0x3A00 and 0x3A08 in draw type 3's image: the trail and wake ribbon programs
                                 // (descriptive names)
extern char Vu1RibbonEntry[];
struct tBoardTrailPair {
    /* 0x0 */ int Unknown0;
    /* 0x4 */ int Unknown4;
};
extern tBoardTrailPair kNoTrailPair[]; // [0] is (-1, -1): no closing pair

// Sends one board trail to VU1 (DevvyDont: sendTrailRibbon): the trail is a ring of 54 vertices per side in
// verts[unknown1] and verts[unknown2]; each batch of up to 36 is unpacked from the ring (wrapping), the last batch
// re-sending its closing pair, with the alpha stepped by alphaDelta per vertex.
void cPS2GraphicsMan::SendTrailRibbon(tBxVertex** verts, int startIndex, int stripLength, int unknown1, int unknown2,
                                    bool unknown3, float alphaMultiplier, float alphaDelta)
{
    unsigned int program = reinterpret_cast<unsigned int>(gTrailUseAltProgram ? Vu1RibbonAltEntry : Vu1RibbonEntry) >> 3;
    int prim;
    long regs;
    gTrailUseAltProgram = 0;
    if (unknown3) {
        prim = 92;
        regs = 1042;
    } else {
        prim = 4;
        regs = 1055;
    }
    unsigned long* packet = UNCACHED_ACCEL(unsigned long*, VifPtr);
    if (stripLength != 0) {
        do {
            unsigned long tag = SCE_GIF_SET_TAG(0, 0, 1, prim, SCE_GIF_PACKED, 0);
            int batch = stripLength < 37 ? stripLength : 36;
            int room = 54 - startIndex;
            int head = batch < room ? batch : room;
            int wrap = batch - head;
            tBoardTrailPair last = kNoTrailPair[0];
            if (wrap < 0) {
                wrap = 0;
            }
            if (stripLength <= batch) {
                last.Unknown0 = (startIndex + batch - 2) % 54;
                last.Unknown4 = (startIndex + batch - 1) % 54;
                if (wrap >= 2) {
                    wrap -= 2;
                } else {
                    int trimmed = head - 2;
                    head = trimmed + wrap;
                    wrap = 0;
                }
            }
            unsigned int unpack = 0x6C000000;
            packet[0] = DMA_TAG_CNT | 3;
            packet[3] = static_cast<unsigned long>(55301) << 47;
            packet[4] = static_cast<unsigned long>((batch * 2) | 0x8000) | tag | SCE_GIF_SET_TAG(0, 0, 0, 0, SCE_GIF_PACKED, 3);
            packet[6] = static_cast<long>(batch * 3) | static_cast<long>(batch) << 32;
            packet[7] = *reinterpret_cast<unsigned int*>(&alphaDelta) |
                        static_cast<unsigned long>(*reinterpret_cast<unsigned int*>(&alphaMultiplier)) << 32;
            packet[1] = 0;
            packet[2] = static_cast<unsigned long>(VIF_STCYCL | 0x101) << 32;
            packet[5] = regs;
            packet += 8;
            unsigned int vuAddr = 2;
            if (head != 0) {
                packet[0] = DMA_TAG_CNT | 1;
                packet[1] = 0;
                packet[2] = static_cast<unsigned long>(VIF_STCYCL | 0x101) << 32;
                int qwords = head * 3;
                unsigned int mode = (qwords << 16) | 0x8000;
                packet[3] = static_cast<unsigned long>((vuAddr | mode) | unpack) << 32;
                packet[4] = static_cast<unsigned long>(qwords | DMA_TAG_REF) |
                            static_cast<unsigned long>(reinterpret_cast<unsigned int>(verts[unknown1] + startIndex)) << 32;
                packet[5] = 0;
                vuAddr = qwords + 2;
                packet += 6;
            }
            if (wrap != 0) {
                packet[0] = DMA_TAG_CNT | 1;
                packet[1] = 0;
                packet[2] = static_cast<unsigned long>(VIF_STCYCL | 0x101) << 32;
                int qwords = wrap * 3;
                unsigned int mode = (qwords << 16) | 0x8000;
                packet[3] = static_cast<unsigned long>((vuAddr | mode) | unpack) << 32;
                packet[4] = static_cast<unsigned long>(qwords | DMA_TAG_REF) |
                            static_cast<unsigned long>(reinterpret_cast<unsigned int>(verts[unknown1])) << 32;
                packet[5] = 0;
                vuAddr += qwords;
                packet += 6;
            }
            if (last.Unknown0 >= 0) {
                packet[0] = DMA_TAG_CNT | 7;
                packet[1] = 0;
                packet[2] = static_cast<unsigned long>(VIF_STCYCL | 0x101) << 32;
                unsigned int mode = vuAddr | 0x68000;
                packet[3] = static_cast<unsigned long>(mode | unpack) << 32;
                vuAddr += 6;
                packet += 4;
                *reinterpret_cast<tBxVertex*>(packet) = verts[unknown1][last.Unknown0];
                packet += 6;
                *reinterpret_cast<tBxVertex*>(packet) = verts[unknown1][last.Unknown4];
                packet += 6;
            }
            if (head != 0) {
                packet[0] = DMA_TAG_CNT | 1;
                packet[1] = 0;
                packet[2] = static_cast<unsigned long>(VIF_STCYCL | 0x101) << 32;
                int qwords = head * 3;
                unsigned int mode = (qwords << 16) | 0x8000;
                packet[3] = static_cast<unsigned long>((vuAddr | mode) | unpack) << 32;
                packet[4] = static_cast<unsigned long>(qwords | DMA_TAG_REF) |
                            static_cast<unsigned long>(reinterpret_cast<unsigned int>(verts[unknown2] + startIndex)) << 32;
                packet[5] = 0;
                vuAddr += qwords;
                packet += 6;
            }
            if (wrap != 0) {
                packet[0] = DMA_TAG_CNT | 1;
                packet[1] = 0;
                packet[2] = static_cast<unsigned long>(VIF_STCYCL | 0x101) << 32;
                int qwords = wrap * 3;
                unsigned int mode = (qwords << 16) | 0x8000;
                packet[3] = static_cast<unsigned long>((vuAddr | mode) | unpack) << 32;
                packet[4] = static_cast<unsigned long>(qwords | DMA_TAG_REF) |
                            static_cast<unsigned long>(reinterpret_cast<unsigned int>(verts[unknown2])) << 32;
                packet[5] = 0;
                vuAddr += qwords;
                packet += 6;
            }
            if (last.Unknown0 >= 0) {
                packet[0] = DMA_TAG_CNT | 7;
                packet[1] = 0;
                packet[2] = static_cast<unsigned long>(VIF_STCYCL | 0x101) << 32;
                unsigned int mode = vuAddr | 0x68000;
                packet[3] = static_cast<unsigned long>(mode | unpack) << 32;
                packet += 4;
                *reinterpret_cast<tBxVertex*>(packet) = verts[unknown2][last.Unknown0];
                packet += 6;
                *reinterpret_cast<tBxVertex*>(packet) = verts[unknown2][last.Unknown4];
                packet += 6;
            }
            packet[0] = DMA_TAG_CNT | 1;
            packet[1] = 0;
            packet[2] = 0;
            packet[3] = static_cast<unsigned long>(program | VIF_MSCAL) << 32;
            packet += 4;
            alphaMultiplier += alphaDelta * static_cast<float>(batch);
            stripLength -= batch;
            if (stripLength > 0) {
                stripLength += 1;
                startIndex = (startIndex + batch - 1) % 54;
            }
        } while (stripLength != 0);
    }
    VifPtr = reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(packet) & 0x0FFFFFFF);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", RenderBoardWake__15cPS2GraphicsManPP16tBoardWakeVertexiiiiff);
#ifdef SKIP_ASM
// Draws the wake strips segment by segment into one packet, then restores the default draw state.
void cPS2GraphicsMan::RenderBoardWake(tBoardWakeVertex** verts, int numSegs, int currentLine, int maxLines,
                                      int numLines, float taperStart, float taperStep)
{
    CurrentDrawState()->m_bitGroups[0] =
        (CurrentDrawState()->m_bitGroups[0] & ~DS_VIFCODESTATE_BITS) | (VIFCODE_OBJECT << DS_VIFCODESTATE_SHIFT);
    CurrentDrawState()->m_bitGroups[3] &= ~DS_DMADATAPTR_BITS;
    if (NetMatrixValid == 0) {
        ComputeNetMatrix();
    }
    unsigned long* start = VifPtr;
    MEM_fill(gpScratchpadWork, 0, 0x30);
    for (int i = 0; i < numSegs - 1; i++) {
        SendWakeRibbon(verts, currentLine, maxLines, numLines, i, i + 1, taperStart, taperStep);
    }
    AddDMAToWorld(start, VifPtr, false);
    VifPtr += 2;
    CurrentDrawState()->m_bitGroups[0] &= ~DS_VIFCODESTATE_BITS;
    CurrentDrawState()->m_bitGroups[3] &= ~DS_DMADATAPTR_BITS;
    SetDefaultDrawState();
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SendWakeRibbon__15cPS2GraphicsManPP16tBoardWakeVertexiiiiiff);
#ifdef SKIP_ASM
extern int gWakeUseAltProgram; // set: the next wake uses the micro program at 0x3A00 (else 0x3A08); cleared on use

// Sends one wake segment to VU1 (DevvyDont: sendWakeRibbon): lines seg and nextSeg of the ring of maxLines,
// numLines from currentLine, in batches of up to 36 (wrapping); the first batch starts with the line before
// currentLine. The alpha starts at taperStart and steps by taperStep per line.
void cPS2GraphicsMan::SendWakeRibbon(tBoardWakeVertex** verts, int currentLine, int maxLines, int numLines, int seg,
                                    int nextSeg, float taperStart, float taperStep)
{
    unsigned int program = reinterpret_cast<unsigned int>(gWakeUseAltProgram ? Vu1RibbonAltEntry : Vu1RibbonEntry) >> 3;
    int prim = 92;
    unsigned long regs = 1042;
    int first = 1;
    unsigned long* packet = UNCACHED_ACCEL(unsigned long*, VifPtr);
    gWakeUseAltProgram = 0;
    while (numLines != 0) {
        int batch = numLines < 37 ? numLines : 36;
        int head = maxLines - currentLine;
        if (batch < head) {
            head = batch;
        }
        int lead = 1;
        int wrap = batch - head;
        if (wrap < 0) {
            wrap = 0;
        }
        if (first) {
            lead = currentLine;
            head--;
            currentLine++;
        }
        unsigned int unpack = 0x6C000000;
        packet[0] = DMA_TAG_CNT | 3;
        packet[1] = 0;
        packet[2] = static_cast<unsigned long>(VIF_STCYCL | 0x101) << 32;
        packet[3] = static_cast<unsigned long>(VifUnpackCode(0, 2, 1, unpack)) << 32;
        packet[4] = SCE_GIF_SET_TAG(batch * 2, 1, 1, prim, SCE_GIF_PACKED, 3);
        packet[5] = regs;
        packet[6] = static_cast<unsigned long>(batch * 3) | static_cast<unsigned long>(batch) << 32;
        packet[7] = static_cast<unsigned long>(*reinterpret_cast<unsigned int*>(&taperStep)) |
                    static_cast<unsigned long>(*reinterpret_cast<unsigned int*>(&taperStart)) << 32;
        packet += 8;
        int addr = 2;
        if (lead >= 0) {
            packet[0] = DMA_TAG_CNT | 4;
            packet[1] = 0;
            packet[2] = static_cast<unsigned long>(VIF_STCYCL | 0x101) << 32;
            packet[3] = static_cast<unsigned long>(VifUnpackCode(addr, 3, 1, unpack)) << 32;
            addr += 3;
            packet += 4;
            *reinterpret_cast<tBoardWakeVertex*>(packet) = verts[seg][lead];
            packet += 6;
        }
        if (head != 0) {
            int qwords = head * 3;
            packet[0] = DMA_TAG_CNT | 1;
            packet[1] = 0;
            packet[2] = static_cast<unsigned long>(VIF_STCYCL | 0x101) << 32;
            packet[3] = static_cast<unsigned long>(VifUnpackCode(addr, qwords, 1, unpack)) << 32;
            addr += qwords;
            packet[4] = static_cast<unsigned long>(qwords | DMA_TAG_REF) |
                        static_cast<unsigned long>(reinterpret_cast<unsigned int>(&verts[seg][currentLine])) << 32;
            packet[5] = 0;
            packet += 6;
        }
        if (wrap != 0) {
            int qwords = wrap * 3;
            packet[0] = DMA_TAG_CNT | 1;
            packet[1] = 0;
            packet[2] = static_cast<unsigned long>(VIF_STCYCL | 0x101) << 32;
            packet[3] = static_cast<unsigned long>(VifUnpackCode(addr, qwords, 1, unpack)) << 32;
            addr += qwords;
            packet[4] = static_cast<unsigned long>(qwords | DMA_TAG_REF) |
                        static_cast<unsigned long>(reinterpret_cast<unsigned int>(verts[seg])) << 32;
            packet[5] = 0;
            packet += 6;
        }
        if (lead >= 0) {
            packet[0] = DMA_TAG_CNT | 4;
            packet[1] = 0;
            packet[2] = static_cast<unsigned long>(VIF_STCYCL | 0x101) << 32;
            packet[3] = static_cast<unsigned long>(VifUnpackCode(addr, 3, 1, unpack)) << 32;
            addr += 3;
            packet += 4;
            *reinterpret_cast<tBoardWakeVertex*>(packet) = verts[nextSeg][lead];
            packet += 6;
        }
        if (head != 0) {
            int qwords = head * 3;
            packet[0] = DMA_TAG_CNT | 1;
            packet[1] = 0;
            packet[2] = static_cast<unsigned long>(VIF_STCYCL | 0x101) << 32;
            packet[3] = static_cast<unsigned long>(VifUnpackCode(addr, qwords, 1, unpack)) << 32;
            addr += qwords;
            packet[4] = static_cast<unsigned long>(qwords | DMA_TAG_REF) |
                        static_cast<unsigned long>(reinterpret_cast<unsigned int>(&verts[nextSeg][currentLine])) << 32;
            packet[5] = 0;
            packet += 6;
        }
        if (wrap != 0) {
            int qwords = wrap * 3;
            packet[0] = DMA_TAG_CNT | 1;
            packet[1] = 0;
            packet[2] = static_cast<unsigned long>(VIF_STCYCL | 0x101) << 32;
            packet[3] = static_cast<unsigned long>(VifUnpackCode(addr, qwords, 1, unpack)) << 32;
            addr += qwords;
            packet[4] = static_cast<unsigned long>(qwords | DMA_TAG_REF) |
                        static_cast<unsigned long>(reinterpret_cast<unsigned int>(verts[nextSeg])) << 32;
            packet[5] = 0;
            packet += 6;
        }
        packet[0] = DMA_TAG_CNT | 1;
        packet[1] = 0;
        packet[2] = 0;
        packet[3] = static_cast<unsigned long>(program | VIF_MSCAL) << 32;
        packet += 4;
        numLines -= batch;
        taperStart += taperStep * static_cast<float>(batch);
        if (numLines > 0) {
            currentLine = (currentLine + batch - 1) % maxLines;
            numLines++;
            first = 0;
        }
    }
    VifPtr = reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(packet) & 0x0FFFFFFF);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetTexel__15cPS2GraphicsManUiff13eGMFilterMode);
#ifdef SKIP_ASM
// 94.53%: same logic; register allocation differs (retail keeps the return slot in s0, a 0x10 bigger frame).
// See docs/problematic_functions.md.
// Samples a texture at (u, v), wrapped into the texture: the four texels around the point are read from the
// texture's own copy of the data (32-bit, or 8-bit/4-bit indices into the clut, in GS-swizzled order) and blended
// bilinearly. filter is ignored. A missing texture gives opaque magenta.
tARGB cPS2GraphicsMan::GetTexel(unsigned int texture, float u, float v, eGMFilterMode filter)
{
    tPS2TexInfo* info = mTexMan->m_pTexInfo[texture].pTexInfo;
    if (info == 0) {
        return tARGB(1.0f, 1.0f, 0.0f, 1.0f);
    }

    u -= static_cast<int>(u);
    v -= static_cast<int>(v);
    u *= (1 << info->mTex0.TW);
    v *= (1 << info->mTex0.TH);
    void* data = info->mData;
    float u0 = u - 0.5f;
    float u1 = u + 0.5f;
    float v0 = v - 0.5f;
    float v1 = v + 0.5f;
    if (u0 < 0.0f) {
        u0 = 0.0f;
    } else if (u0 > (1 << info->mTex0.TW)) {
        u0 = (1 << info->mTex0.TW);
    }
    if (u1 < 0.0f) {
        u1 = 0.0f;
    } else if (u1 > (1 << info->mTex0.TW)) {
        u1 = (1 << info->mTex0.TW);
    }
    if (v0 < 0.0f) {
        v0 = 0.0f;
    } else if (v0 > (1 << info->mTex0.TH)) {
        v0 = (1 << info->mTex0.TH);
    }
    if (v1 < 0.0f) {
        v1 = 0.0f;
    } else if (v1 > (1 << info->mTex0.TH)) {
        v1 = (1 << info->mTex0.TH);
    }

    int coords[4];
    {
        int c = static_cast<int>(u0);
        int max = 1 << info->mTex0.TW;
        if (c >= 0) {
            if (max < c) {
                c = max;
            }
        } else {
            c = 0;
        }
        coords[0] = c;
    }
    {
        int c = static_cast<int>(u1);
        int max = 1 << info->mTex0.TW;
        if (c >= 0) {
            if (max < c) {
                c = max;
            }
        } else {
            c = 0;
        }
        coords[1] = c;
    }
    {
        int c = static_cast<int>(v0);
        int max = 1 << info->mTex0.TH;
        if (c >= 0) {
            if (max < c) {
                c = max;
            }
        } else {
            c = 0;
        }
        coords[2] = c;
    }
    {
        int c = static_cast<int>(v1);
        int max = 1 << info->mTex0.TH;
        if (c >= 0) {
            if (max < c) {
                c = max;
            }
        } else {
            c = 0;
        }
        coords[3] = c;
    }

    int colour = 0x7FFFFFFF;
    t4Vector samples[4];
    t4Vector* sample = samples;
    for (int i = 0; i < 4; i++, sample++) {
        int x = coords[i >> 1];
        int y = coords[(i & 1) + 2];
        int bit;
        if (info->mType == GM_TEXEL_ARGB8888) {
            int width = 1 << info->mTex0.TW;
            colour = static_cast<int*>(data)[y * width + x];
        } else if (info->mType == GM_TEXEL_INDEX8S) {
            int width = 1 << info->mTex0.TW;
            int y2 = y & 2;
            int y4 = y & 4;
            y = ((y >> 6) << 5) + (((y & 0x3C) >> 1) + (y & 1));
            int x8 = x & 8;
            x = ((x >> 7) << 6) + (((x & 0x70) >> 1) + (((x & 7) ^ (y2 << 1)) ^ y4));
            bit = (((y * width) / 2 + x) << 5) + ((x8 << 1) + (y2 << 2));
            unsigned int index = static_cast<unsigned char*>(data)[bit >> 3];
            index = (index & 7) | ((index & 8) << 1) | ((index & 0x10) >> 1) | (index & 0xE0);
            colour = static_cast<int*>(info->mCLUTData)[index];
        } else if (info->mType == GM_TEXEL_INDEX4S) {
            int width = 1 << info->mTex0.TW;
            int y2 = y & 2;
            int y4 = y & 4;
            int y70 = y & 0x70;
            y = ((y >> 7) << 5) + ((((x & 0x60) >> 2) + ((y & 0xC) >> 1)) + (y & 1));
            int x18 = x & 0x18;
            x = ((x >> 7) << 6) + ((y70 >> 1) + (((x & 7) ^ (y2 << 1)) ^ y4));
            bit = (((y * width) / 2 + x) << 5) + (x18 + (y2 << 1));
            unsigned int index = static_cast<unsigned char*>(data)[bit >> 3];
            if (bit & 4) {
                index >>= 4;
            } else {
                index &= 0xF;
            }
            colour = static_cast<int*>(info->mCLUTData)[index];
        }
        sample->Vector.W = static_cast<int>(static_cast<unsigned int>(colour) >> 24);
        sample->Vector.X = (colour >> 16) & 0xFF;
        sample->Vector.Y = (colour >> 8) & 0xFF;
        sample->Vector.Z = colour & 0xFF;
    }

    float fracU = u0 - static_cast<int>(u0);
    float fracV = v0 - static_cast<int>(v0);
    samples[0] = samples[0] * ((1.0f - fracU) * (1.0f - fracV)) + samples[1] * ((1.0f - fracU) * fracV) +
                   samples[2] * (fracU * (1.0f - fracV)) + samples[3] * (fracU * fracV);
    tARGB result(samples[0].Vector.W * (1.0f / 255.0f), samples[0].Vector.Z * (1.0f / 255.0f), samples[0].Vector.Y * (1.0f / 255.0f),
                 samples[0].Vector.X * (1.0f / 255.0f));
    return result;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetScreenClearColour__15cPS2GraphicsManRC4tRGB);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetScreenClearColour(const tRGB& colour)
{
    ScreenClearColour = (unsigned int)(colour.R * 255.0f) | (unsigned int)(colour.G * 255.0f) << 8 |
                        (unsigned int)(colour.B * 255.0f) << 16;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", loadexecpurge__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// Takes the GS interrupt and DMA channel 0 handlers out again.
void cPS2GraphicsMan::loadexecpurge()
{
    DisableIntc(2);
    RemoveIntcHandler(2, IntcHandlerId);
    DisableDmac(1);
    RemoveDmacHandler(0, DmacHandlerId);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", __11tTenVectorsffffffffffffffffffffffffffffff);
#ifdef SKIP_ASM
// Constructor of a struct of ten 3-float vectors (w = 0), 0xA0 bytes. No caller, no source name; descriptive
// placeholder (docs/unnamed_symbols.md).
struct tTenVectors {
    float v[10][4];
    tTenVectors(float v0x, float v0y, float v0z, float v1x, float v1y, float v1z, float v2x, float v2y, float v2z, float v3x, float v3y, float v3z, float v4x, float v4y, float v4z, float v5x, float v5y, float v5z, float v6x, float v6y, float v6z, float v7x, float v7y, float v7z, float v8x, float v8y, float v8z, float v9x, float v9y, float v9z);
};

tTenVectors::tTenVectors(float v0x, float v0y, float v0z, float v1x, float v1y, float v1z, float v2x, float v2y, float v2z, float v3x, float v3y, float v3z, float v4x, float v4y, float v4z, float v5x, float v5y, float v5z, float v6x, float v6y, float v6z, float v7x, float v7y, float v7z, float v8x, float v8y, float v8z, float v9x, float v9y, float v9z)
{
    v[0][0] = v0x;
    v[1][0] = v1x;
    v[2][0] = v2x;
    v[3][0] = v3x;
    v[4][0] = v4x;
    v[5][0] = v5x;
    v[6][0] = v6x;
    v[7][0] = v7x;
    v[8][0] = v8x;
    v[9][0] = v9x;
    v[0][1] = v0y;
    v[1][1] = v1y;
    v[2][1] = v2y;
    v[3][1] = v3y;
    v[4][1] = v4y;
    v[5][1] = v5y;
    v[6][1] = v6y;
    v[7][1] = v7y;
    v[8][1] = v8y;
    v[9][1] = v9y;
    v[0][2] = v0z;
    v[1][2] = v1z;
    v[2][2] = v2z;
    v[3][2] = v3z;
    v[4][2] = v4z;
    v[5][2] = v5z;
    v[6][2] = v6z;
    v[7][2] = v7z;
    v[8][2] = v8z;
    v[9][2] = v9z;
    v[0][3] = 0.0f;
    v[1][3] = 0.0f;
    v[2][3] = 0.0f;
    v[3][3] = 0.0f;
    v[4][3] = 0.0f;
    v[5][3] = 0.0f;
    v[6][3] = 0.0f;
    v[7][3] = 0.0f;
    v[8][3] = 0.0f;
    v[9][3] = 0.0f;
}
#endif

INCLUDE_RODATA("render/ps2graphicsman", D_00492E18);

INCLUDE_RODATA("render/ps2graphicsman", jtbl_00492E30);

INCLUDE_RODATA("render/ps2graphicsman", jtbl_00492E50);

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
int gTrailUseAltProgram = 0;
int gWakeUseAltProgram = 0;
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
int cHeightFog::m_Enable = 0;
float cHeightFog::m_StartHeight = -50000.0f;
float cHeightFog::m_Thickness = 100.0f;
#endif

#ifdef SKIP_ASM
// Defined at the end of the file, after the functions that read it: defined above them, GCC sees the
// initialiser and compiles them differently (the linked build takes the data from the asm piece).
tBoardTrailPair kNoTrailPair[] = {{-1, -1}};
#endif
