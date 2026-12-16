#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "ps2graphicsman.h"
#endif
#include "render/ps2graphicsman.h"

INCLUDE_ASM("inline/ps2graphicsman_3950C0", __as__Q215cPS2GraphicsMan14sViewportStackRCQ215cPS2GraphicsMan14sViewportStack);
#ifdef SKIP_ASM
// The compiler-generated assignment, out of line: every member in order.
cPS2GraphicsMan::sViewportStack& cPS2GraphicsMan::sViewportStack::operator=(const sViewportStack& other)
{
    Window.X = other.Window.X;
    Window.Y = other.Window.Y;
    Window.W = other.Window.W;
    Window.H = other.Window.H;
    NearZ = other.NearZ;
    FarZ = other.FarZ;
    FOV = other.FOV;
    ZBias = other.ZBias;
    Orthographic = other.Orthographic;
    CurrentFarZ = other.CurrentFarZ;
    CurrentFOV = other.CurrentFOV;
    SortZRange = other.SortZRange;
    ScreenMin = other.ScreenMin;
    ScreenMax = other.ScreenMax;
    SortZScale = other.SortZScale;
    ScreenMatrix = other.ScreenMatrix;
    ViewMatrix = other.ViewMatrix;
    GuardBandProjMatrix = other.GuardBandProjMatrix;
    GuardBandMatrix = other.GuardBandMatrix;
    GuardBandScale = other.GuardBandScale;
    GuardBandOffset = other.GuardBandOffset;
    ProjMatrix = other.ProjMatrix;
    CurrentNetMatrix = other.CurrentNetMatrix;
    ScreenScale = other.ScreenScale;
    ScreenOffset = other.ScreenOffset;
    Scissor = other.Scissor;
    ScissorIndex = other.ScissorIndex;
    return *this;
}
#endif

// cPS2GraphicsMan's implicit destructor (the class declares none; it only calls cGraphicsMan's). GCC emits it
// with the class's vtable, so this unit compiles render/ps2graphicsman.h as its implementation to compare it.
#include "render/ps2graphicsman.h"

INCLUDE_ASM("inline/ps2graphicsman_3950C0", _$_15cPS2GraphicsMan);

#include "render/ps2graphicsman.h"
#include "render/irradiance.h"
#include "util/menu.h"
#include "eamath.h"

INCLUDE_ASM("inline/ps2graphicsman_3950C0", __15cPS2GraphicsMan);
#ifdef SKIP_ASM
cPS2GraphicsMan::cPS2GraphicsMan()
{
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetNumDisplayModes__15cPS2GraphicsMan);

#ifdef SKIP_ASM
int cPS2GraphicsMan::GetNumDisplayModes()
{
    return NumDisplayModes;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetDTV__C15cPS2GraphicsMan);
#ifdef SKIP_ASM
bool cPS2GraphicsMan::GetDTV() const
{
    return mDTV;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetDisplayMode__15cPS2GraphicsMan);

#ifdef SKIP_ASM
int cPS2GraphicsMan::GetDisplayMode()
{
    return CurrentDisplayMode;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetScreenWidth__15cPS2GraphicsMan);

#ifdef SKIP_ASM
unsigned int cPS2GraphicsMan::GetScreenWidth()
{
    return DisplayModes[CurrentDisplayMode].FrameWidth;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetScreenHeight__15cPS2GraphicsMan);

#ifdef SKIP_ASM
unsigned int cPS2GraphicsMan::GetScreenHeight()
{
    return DisplayModes[CurrentDisplayMode].FrameHeight;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", SetViewportWindow__15cPS2GraphicsManRC5tRectb);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetViewportWindow(const tRect& rect, bool flag)
{
    SetViewportWindow(rect.X, rect.Y, rect.W, rect.H, flag);
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetTVDisplayFormat__15cPS2GraphicsMan);

#ifdef SKIP_ASM
const tTVDisplayFormat& cPS2GraphicsMan::GetTVDisplayFormat()
{
    return mTVDisplayFormat;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetNetMatrix__15cPS2GraphicsMan);
#ifdef SKIP_ASM
t4Matrix cPS2GraphicsMan::GetNetMatrix()
{
    updateNetMat();
    return CurrentNetMatrix;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetGuardBandMatrix__15cPS2GraphicsMan);
#ifdef SKIP_ASM
const t4Matrix& cPS2GraphicsMan::GetGuardBandMatrix()
{
    return GuardBandMatrix;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", ClearProjTextures__15cPS2GraphicsMan);

#ifdef SKIP_ASM
void cPS2GraphicsMan::ClearProjTextures()
{
    NumProjTextures = 0;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetNumProjTextures__C15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::GetNumProjTextures() const
{
    return NumProjTextures;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetProjTexInfo__C15cPS2GraphicsManUi);
#ifdef SKIP_ASM
const tShdwRend& cPS2GraphicsMan::GetProjTexInfo(unsigned int index) const
{
    return ProjTextures[index];
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", SetVifCodeState__15cPS2GraphicsMan12VifCodeState);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetVifCodeState(VifCodeState state)
{
    m_pCurrentDrawState->Unknown0[0] = (m_pCurrentDrawState->Unknown0[0] & ~0x3C0) | ((state << 6) & 0x3C0);
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", SetVUCodeInitType__15cPS2GraphicsMan14VUCodeInitType);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetVUCodeInitType(VUCodeInitType type)
{
    m_pCurrentDrawState->Unknown0[0] = (m_pCurrentDrawState->Unknown0[0] & ~0xC00) | ((type << 10) & 0xC00);
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", SetFixAlpha__15cPS2GraphicsManiUi);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetFixAlpha(int alpha, unsigned int context)
{
    unsigned int shift = context * 8 + 12;
    int* bits = &m_pCurrentDrawState->Unknown0[0];
    *bits = (*bits & ~(0xFF << shift)) | (((alpha & 0xFF) << shift) & (0xFF << shift));
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", SetIrradiance__15cPS2GraphicsManRC11cIrradiancei);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetIrradiance(const cIrradiance& irradiance, int unknown)
{
    *reinterpret_cast<cIrradiance*>(mIrradiance) = irradiance;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetIrradiance__15cPS2GraphicsMan);
#ifdef SKIP_ASM
cIrradiance& cPS2GraphicsMan::GetIrradiance()
{
    return *reinterpret_cast<cIrradiance*>(mIrradiance);
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", InitCharModelPart__15cPS2GraphicsManP15tMdfModelHeaderiP17tMdfBlendedMatrixPC8t4Matrix);
#ifdef SKIP_ASM
void cPS2GraphicsMan::InitCharModelPart(tMdfModelHeader* header, int part, tMdfBlendedMatrix* table,
                                        const t4Matrix* matrices)
{
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", getCurrentFrameCount__15cPS2GraphicsMan);

#ifdef SKIP_ASM
int cPS2GraphicsMan::getCurrentFrameCount()
{
    return m_iRenderFrame;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetCurrentFrameBufferPage__C15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::GetCurrentFrameBufferPage() const
{
    return FrameBufferPage;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetCurrentZBufferPage__C15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::GetCurrentZBufferPage() const
{
    return ZBufferPage;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetCurrentFBFormat__C15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::GetCurrentFBFormat() const
{
    return mFramePSM;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetCurrentZBFormat__C15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::GetCurrentZBFormat() const
{
    return mZPSM;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetTextureMan__15cPS2GraphicsMan);
#ifdef SKIP_ASM
cPS2TexMan* cPS2GraphicsMan::GetTextureMan()
{
    return mTexMan;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", SetMinFlipWait__15cPS2GraphicsMani);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetMinFlipWait(int wait)
{
    MinFlipWait = wait;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetDisplayBufferAddress__15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::GetDisplayBufferAddress()
{
    return DisplayBufferAddress;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetFrameBufferHeight__15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::GetFrameBufferHeight()
{
    return DisplayBufferWidth;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetFrameBufferWidth__15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::GetFrameBufferWidth()
{
    return FrameBufferWidth;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetPSMFormat__15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::GetPSMFormat()
{
    return mFramePSM;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", EnableFilter__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::EnableFilter()
{
    FilterEnabled = 1;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", DisableFilter__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::DisableFilter()
{
    FilterEnabled = 0;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", SetFilterBrightness__15cPS2GraphicsManf);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetFilterBrightness(float brightness)
{
    float level = 0.0f;
    float max = 2.0f;
    if (brightness >= 0.0f) {
        level = brightness <? max;
    }
    FilterBrightness = level;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetFilterBrightness__15cPS2GraphicsMan);
#ifdef SKIP_ASM
float cPS2GraphicsMan::GetFilterBrightness()
{
    return FilterBrightness;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", AddDMAToWorldNoVif__15cPS2GraphicsManPUlT1b);
#ifdef SKIP_ASM
// The body of AddDMAToWorld without the VifPtr step (DevvyDont's cPS2GraphicsMan_AddDMAToWorld, structure only):
// queues the packet from start to end with the current draw state, unless the defer manager already holds 0xA28.
void cPS2GraphicsMan::AddDMAToWorldNoVif(unsigned long* start, unsigned long* end, bool flag)
{
    sDrawState* drawState = m_pCurrentDrawState;
    cPS2DeferManager* deferMan = mpDeferMan;
    if (deferMan->mNumSubmitDMA < 0xA28) {
        drawState->Unknown8 = (drawState->Unknown8 & ~0x1F) | (deferMan->mActivePortIndex & 0x1F);
        int unknown = deferMan->Unknown69CC0;
        // The packet is written through the uncached alias of the packet array (address | 0x30000000), so the index
        // is added to the aliased address.
        tDeferPacket* packet = reinterpret_cast<tDeferPacket*>(
            (deferMan->mNumSubmitDMA++ << 7) + (reinterpret_cast<unsigned int>(deferMan->Packets) | 0x30000000));
        packet->DrawState = *drawState;
        packet->Start = start;
        packet->End = end;
        packet->Unknown1C = unknown;
        packet->Flag = flag;
    }
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetDeferMan__C15cPS2GraphicsMan);
#ifdef SKIP_ASM
cPS2DeferManager* cPS2GraphicsMan::GetDeferMan() const
{
    return mpDeferMan;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GS_Revision__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// The GS chip's revision (GS_CSR bits 16-23).
int cPS2GraphicsMan::GS_Revision()
{
    return (*reinterpret_cast<volatile unsigned long*>(0x12001000) >> 16) & 0xFF;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GS_ID__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// The GS chip's ID (GS_CSR bits 24-31).
int cPS2GraphicsMan::GS_ID()
{
    return (*reinterpret_cast<volatile unsigned long*>(0x12001000) >> 24) & 0xFF;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", updateNetMat__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::updateNetMat()
{
    if (!Unknown6B90) {
        ComputeNetMatrix();
    }
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetNumPathEvents__15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::GetNumPathEvents()
{
    return NumPathEventsCur0;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", SetShinyBoarder__15cPS2GraphicsManb);

#ifdef SKIP_ASM
void cPS2GraphicsMan::SetShinyBoarder(bool shiny)
{
    mShinyBoarder = shiny;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", PushView__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::PushView()
{
    CurrentView[1] = CurrentView[0];
    CurrentView++;
    mViewStackIdx++;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", PopView__15cPS2GraphicsMan);

#ifdef SKIP_ASM
void cPS2GraphicsMan::PopView()
{
    CurrentView--;
    mViewStackIdx--;
    Unknown6B90 = 0;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", SetView__15cPS2GraphicsManfffRC8t4Vector);
#ifdef SKIP_ASM
// A view looking from position with the three angles (rotations about x, z and y, in that order; the world is
// turned so that z is up).
void cPS2GraphicsMan::SetView(float xAngle, float zAngle, float yAngle, const t4Vector& position)
{
    *CurrentView = t4Matrix::Identity;
    CurrentView->Unknown00[1][1] = 0.0f;
    CurrentView->Unknown00[2][1] = 1.0f;
    CurrentView->Unknown00[1][2] = 1.0f;
    CurrentView->Unknown00[2][2] = 0.0f;
    CurrentView->rotate(t4Vector::XAxis, -xAngle);
    CurrentView->rotate(t4Vector::ZAxis, -zAngle);
    CurrentView->rotate(t4Vector::YAxis, -yAngle);
    t4Vector offset = position * -1.0f;
    offset.w = -offset.w;
    asm("lqc2 $vf4, 0x0(%0)
"
        "lqc2 $vf5, 0x10(%0)
"
        "lqc2 $vf6, 0x20(%0)
"
        "lqc2 $vf7, 0x30(%0)
"
        "lqc2 $vf8, %1
"
        "vmulax.xyzw ACC, $vf4, $vf8x
"
        "vmadday.xyzw ACC, $vf5, $vf8y
"
        "vmaddaz.xyzw ACC, $vf6, $vf8z
"
        "vmaddw.xyzw $vf12, $vf7, $vf8w
"
        "sqc2 $vf12, 0x30(%0)"
        :
        : "r"(CurrentView), "o"(offset)
        : "memory");
    Unknown6B90 = 0;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", SetView__15cPS2GraphicsManRC8t4Matrix);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetView(const t4Matrix& view)
{
    *CurrentView = view;
    Unknown6B90 = 0;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetView__15cPS2GraphicsMan);

#ifdef SKIP_ASM
const t4Matrix& cPS2GraphicsMan::GetView()
{
    return *CurrentView;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", AppendView__15cPS2GraphicsManRC8t4Matrix);
#ifdef SKIP_ASM
void cPS2GraphicsMan::AppendView(const t4Matrix& view)
{
    *CurrentView *= view;
    Unknown6B90 = 0;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", IdentityView__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::IdentityView()
{
    *CurrentView = t4Matrix::Identity;
    Unknown6B90 = 0;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", TranslateView__15cPS2GraphicsManRC8t4Vector);
#ifdef SKIP_ASM
void cPS2GraphicsMan::TranslateView(const t4Vector& translation)
{
    CurrentView->translate(translation);
    Unknown6B90 = 0;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", RotateView__15cPS2GraphicsManfRC8t4Vector);
#ifdef SKIP_ASM
void cPS2GraphicsMan::RotateView(float angle, const t4Vector& axis)
{
    CurrentView->rotate(axis, angle);
    Unknown6B90 = 0;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", CalcSortZ__15cPS2GraphicsManRC8t4Vector);
#ifdef SKIP_ASM
// The integer depth-sort key of a point: rebuilds the matrices first when they are stale, then on VU0 transforms the
// point by the 0x58A0 matrix, scales its w by the vector at 0x5920 (w), clamps it to 0..its x and converts it
// (DevvyDont's cPS2GraphicsMan_CalcSortZ, structure only; one hand-written block).
int cPS2GraphicsMan::CalcSortZ(const t4Vector& point)
{
    long sortZ;
    if (Unknown6B90 == 0) {
        ComputeNetMatrix();
    }
    __asm__ __volatile__("lqc2      $vf5, 0x5920(%1)
"
                         "lqc2      $vf10, 0x0(%2)
"
                         "lqc2      $vf1, 0x0(%3)
"
                         "lqc2      $vf2, 0x10(%3)
"
                         "lqc2      $vf3, 0x20(%3)
"
                         "lqc2      $vf4, 0x30(%3)
"
                         "vmulax.xyzw ACC, $vf1, $vf10x
"
                         "vmadday.xyzw ACC, $vf2, $vf10y
"
                         "vmaddaz.xyzw ACC, $vf3, $vf10z
"
                         "vmaddw.xyzw $vf11, $vf4, $vf10w
"
                         "vmulw.w    $vf11, $vf11, $vf5w
"
                         "vmaxx.w    $vf11, $vf11, $vf0x
"
                         "vminix.w   $vf11, $vf11, $vf5x
"
                         "vftoi0.xyzw $vf11, $vf11
"
                         "vmtir      $vi1, $vf11w
"
                         "cfc2.ni    %0, $vi1
"
                         : "=&r"(sortZ)
                         : "r"(this), "r"(&point), "r"(&CurrentNetMatrix)
                         : "memory");
    return (int)sortZ;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", IsRenderReady__15cPS2GraphicsMan);
#ifdef SKIP_ASM
bool cPS2GraphicsMan::IsRenderReady()
{
    return IsFrameReady();
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", IsRenderIdle__15cPS2GraphicsMan);
#ifdef SKIP_ASM
bool cPS2GraphicsMan::IsRenderIdle()
{
    return IsFlipIdle();
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", SetLightMats__15cPS2GraphicsManRC10tLightMats);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetLightMats(const tLightMats& mats)
{
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", projOutCode__15cPS2GraphicsManRC8t4Vector);
#ifdef SKIP_ASM
int cPS2GraphicsMan::projOutCode(const t4Vector& pos)
{
    int code = 0;
    if (pos.x < ScreenMin.x) {
        code |= 2;
    }
    if (ScreenMax.x < pos.x) {
        code |= 1;
    }
    if (pos.y < ScreenMin.y) {
        code |= 8;
    }
    if (ScreenMax.y < pos.y) {
        code |= 4;
    }
    if (pos.w < 0.0f) {
        code ^= 0x2F;
    } else {
        if (ScreenMin.z < pos.z) {
            code |= 0x20;
        }
        if (pos.z < ScreenMax.z) {
            code |= 0x10;
        }
    }
    return code;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetCurrentField__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// The GS control and status register (GS_CSR). Bit 13 is FIELD.
int cPS2GraphicsMan::GetCurrentField()
{
    return (*reinterpret_cast<volatile unsigned long*>(0x12001000) >> 13) & 1;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", WaitVSync__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// Waits for the next vertical sync and returns the field being displayed (GS_CSR bit 13).
int cPS2GraphicsMan::WaitVSync()
{
    *reinterpret_cast<volatile unsigned long*>(0x12001000) = 8; // clear the VSync interrupt flag
    if (!(*reinterpret_cast<volatile unsigned long*>(0x12001000) & 8)) {
        unsigned long ready;
        do {
            ready = *reinterpret_cast<volatile unsigned long*>(0x12001000) & 8;
            asm volatile("nop\n"
                         "nop\n"
                         "nop");
        } while (!ready);
    }
    return (*reinterpret_cast<volatile unsigned long*>(0x12001000) >> 13) & 1;
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", PageFlip__15cPS2GraphicsManb);
#ifdef SKIP_ASM
void cPS2GraphicsMan::PageFlip(bool flag)
{
    FlipDisplayBuffers(flag, true);
}
#endif
