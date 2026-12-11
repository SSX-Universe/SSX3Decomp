#include "common.h"
#include "render/ps2graphicsman.h"
#include "render/irradiance.h"
#include "util/menu.h"
#include "eamath.h"

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", __15cPS2GraphicsMan);
#ifdef SKIP_ASM
cPS2GraphicsMan::cPS2GraphicsMan()
{
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", GetNumDisplayModes__15cPS2GraphicsMan);

#ifdef SKIP_ASM
int cPS2GraphicsMan::GetNumDisplayModes()
{
    return NumDisplayModes;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", GetDTV__C15cPS2GraphicsMan);
#ifdef SKIP_ASM
bool cPS2GraphicsMan::GetDTV() const
{
    return mDTV;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", GetDisplayMode__15cPS2GraphicsMan);

#ifdef SKIP_ASM
int cPS2GraphicsMan::GetDisplayMode()
{
    return CurrentDisplayMode;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", GetScreenWidth__15cPS2GraphicsMan);

#ifdef SKIP_ASM
unsigned int cPS2GraphicsMan::GetScreenWidth()
{
    return DisplayModes[CurrentDisplayMode].Unknown88;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", GetScreenHeight__15cPS2GraphicsMan);

#ifdef SKIP_ASM
unsigned int cPS2GraphicsMan::GetScreenHeight()
{
    return DisplayModes[CurrentDisplayMode].Unknown8C;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", SetViewportWindow__15cPS2GraphicsManRC5tRectb);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetViewportWindow(const tRect& rect, bool flag)
{
    SetViewportWindow(rect.X, rect.Y, rect.W, rect.H, flag);
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", GetTVDisplayFormat__15cPS2GraphicsMan);

#ifdef SKIP_ASM
const tTVDisplayFormat& cPS2GraphicsMan::GetTVDisplayFormat()
{
    return mTVDisplayFormat;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", GetNetMatrix__15cPS2GraphicsMan);
#ifdef SKIP_ASM
t4Matrix cPS2GraphicsMan::GetNetMatrix()
{
    updateNetMat();
    return Unknown58A0;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", GetGuardBandMatrix__15cPS2GraphicsMan);
#ifdef SKIP_ASM
const t4Matrix& cPS2GraphicsMan::GetGuardBandMatrix()
{
    return Unknown5800;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", ClearProjTextures__15cPS2GraphicsMan);

#ifdef SKIP_ASM
void cPS2GraphicsMan::ClearProjTextures()
{
    NumProjTextures = 0;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", GetNumProjTextures__C15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::GetNumProjTextures() const
{
    return NumProjTextures;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", GetProjTexInfo__C15cPS2GraphicsManUi);
#ifdef SKIP_ASM
const tUnknownProjTexInfo& cPS2GraphicsMan::GetProjTexInfo(unsigned int index) const
{
    return ProjTextures[index];
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", SetVifCodeState__15cPS2GraphicsMan12VifCodeState);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetVifCodeState(VifCodeState state)
{
    m_pCurrentDrawState->Unknown0[0] = (m_pCurrentDrawState->Unknown0[0] & ~0x3C0) | ((state << 6) & 0x3C0);
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", SetVUCodeInitType__15cPS2GraphicsMan14VUCodeInitType);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetVUCodeInitType(VUCodeInitType type)
{
    m_pCurrentDrawState->Unknown0[0] = (m_pCurrentDrawState->Unknown0[0] & ~0xC00) | ((type << 10) & 0xC00);
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", SetFixAlpha__15cPS2GraphicsManiUi);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetFixAlpha(int alpha, unsigned int context)
{
    unsigned int shift = context * 8 + 12;
    int* bits = &m_pCurrentDrawState->Unknown0[0];
    *bits = (*bits & ~(0xFF << shift)) | (((alpha & 0xFF) << shift) & (0xFF << shift));
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", SetIrradiance__15cPS2GraphicsManRC11cIrradiancei);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetIrradiance(const cIrradiance& irradiance, int unknown)
{
    *reinterpret_cast<cIrradiance*>(mIrradiance) = irradiance;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", GetIrradiance__15cPS2GraphicsMan);
#ifdef SKIP_ASM
cIrradiance& cPS2GraphicsMan::GetIrradiance()
{
    return *reinterpret_cast<cIrradiance*>(mIrradiance);
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", InitCharModelPart__15cPS2GraphicsManP15tMdfModelHeaderiP17tMdfBlendedMatrixPC8t4Matrix);
#ifdef SKIP_ASM
void cPS2GraphicsMan::InitCharModelPart(tMdfModelHeader* header, int part, tMdfBlendedMatrix* table,
                                        const t4Matrix* matrices)
{
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", getCurrentFrameCount__15cPS2GraphicsMan);

#ifdef SKIP_ASM
int cPS2GraphicsMan::getCurrentFrameCount()
{
    return Unknown5A74;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", GetCurrentFrameBufferPage__C15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::GetCurrentFrameBufferPage() const
{
    return Unknown5A84;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", GetCurrentZBufferPage__C15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::GetCurrentZBufferPage() const
{
    return Unknown5A80;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", GetCurrentFBFormat__C15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::GetCurrentFBFormat() const
{
    return Unknown5A3C;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", GetCurrentZBFormat__C15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::GetCurrentZBFormat() const
{
    return Unknown5A40;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", GetTextureMan__15cPS2GraphicsMan);
#ifdef SKIP_ASM
cPS2TexMan* cPS2GraphicsMan::GetTextureMan()
{
    return mpTexMan;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", SetMinFlipWait__15cPS2GraphicsMani);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetMinFlipWait(int wait)
{
    Unknown5AB8 = wait;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", GetDisplayBufferAddress__15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::GetDisplayBufferAddress()
{
    return Unknown5A88;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", GetFrameBufferHeight__15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::GetFrameBufferHeight()
{
    return Unknown5A5C;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", GetFrameBufferWidth__15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::GetFrameBufferWidth()
{
    return Unknown5A50;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", GetPSMFormat__15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::GetPSMFormat()
{
    return Unknown5A3C;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", EnableFilter__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::EnableFilter()
{
    Unknown59E8 = 1;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", DisableFilter__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::DisableFilter()
{
    Unknown59E8 = 0;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", SetFilterBrightness__15cPS2GraphicsManf);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetFilterBrightness(float brightness)
{
    float level = 0.0f;
    float max = 2.0f;
    if (brightness >= 0.0f) {
        level = brightness <? max;
    }
    Unknown59FC = level;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", GetFilterBrightness__15cPS2GraphicsMan);
#ifdef SKIP_ASM
float cPS2GraphicsMan::GetFilterBrightness()
{
    return Unknown59FC;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", AddDMAToWorldNoVif__15cPS2GraphicsManPUlT1b);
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
        tUnknownDeferPacket* packet = reinterpret_cast<tUnknownDeferPacket*>(
            (deferMan->mNumSubmitDMA++ << 7) + (reinterpret_cast<unsigned int>(deferMan->Packets) | 0x30000000));
        packet->DrawState = *drawState;
        packet->Start = start;
        packet->End = end;
        packet->Unknown1C = unknown;
        packet->Flag = flag;
    }
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", GetDeferMan__C15cPS2GraphicsMan);
#ifdef SKIP_ASM
cPS2DeferManager* cPS2GraphicsMan::GetDeferMan() const
{
    return mpDeferMan;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", GS_Revision__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// The GS chip's revision (GS_CSR bits 16-23).
int cPS2GraphicsMan::GS_Revision()
{
    return (*reinterpret_cast<volatile unsigned long*>(0x12001000) >> 16) & 0xFF;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", GS_ID__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// The GS chip's ID (GS_CSR bits 24-31).
int cPS2GraphicsMan::GS_ID()
{
    return (*reinterpret_cast<volatile unsigned long*>(0x12001000) >> 24) & 0xFF;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", updateNetMat__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::updateNetMat()
{
    if (!Unknown6B90) {
        ComputeNetMatrix();
    }
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", GetNumPathEvents__15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::GetNumPathEvents()
{
    return NumPathEventsCur0;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", SetShinyBoarder__15cPS2GraphicsManb);

#ifdef SKIP_ASM
void cPS2GraphicsMan::SetShinyBoarder(bool shiny)
{
    Unknown6D14 = shiny;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", PushView__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::PushView()
{
    CurrentView[1] = CurrentView[0];
    CurrentView++;
    mViewStackIdx++;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", PopView__15cPS2GraphicsMan);

#ifdef SKIP_ASM
void cPS2GraphicsMan::PopView()
{
    CurrentView--;
    mViewStackIdx--;
    Unknown6B90 = 0;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", SetView__15cPS2GraphicsManfffRC8t4Vector);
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

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", SetView__15cPS2GraphicsManRC8t4Matrix);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetView(const t4Matrix& view)
{
    *CurrentView = view;
    Unknown6B90 = 0;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", GetView__15cPS2GraphicsMan);

#ifdef SKIP_ASM
const t4Matrix& cPS2GraphicsMan::GetView()
{
    return *CurrentView;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", AppendView__15cPS2GraphicsManRC8t4Matrix);
#ifdef SKIP_ASM
void cPS2GraphicsMan::AppendView(const t4Matrix& view)
{
    *CurrentView *= view;
    Unknown6B90 = 0;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", IdentityView__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::IdentityView()
{
    *CurrentView = t4Matrix::Identity;
    Unknown6B90 = 0;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", TranslateView__15cPS2GraphicsManRC8t4Vector);
#ifdef SKIP_ASM
void cPS2GraphicsMan::TranslateView(const t4Vector& translation)
{
    CurrentView->translate(translation);
    Unknown6B90 = 0;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", RotateView__15cPS2GraphicsManfRC8t4Vector);
#ifdef SKIP_ASM
void cPS2GraphicsMan::RotateView(float angle, const t4Vector& axis)
{
    CurrentView->rotate(axis, angle);
    Unknown6B90 = 0;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", CalcSortZ__15cPS2GraphicsManPv);
#ifdef SKIP_ASM
// The integer depth-sort key of a point: rebuilds the matrices first when they are stale, then on VU0 transforms the
// point by the 0x58A0 matrix, scales its w by the vector at 0x5920 (w), clamps it to 0..its x and converts it
// (DevvyDont's cPS2GraphicsMan_CalcSortZ, structure only; one hand-written block).
int cPS2GraphicsMan::CalcSortZ(void* point)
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
                         : "r"(this), "r"(point), "r"(&Unknown58A0)
                         : "memory");
    return (int)sortZ;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", IsRenderReady__15cPS2GraphicsMan);
#ifdef SKIP_ASM
bool cPS2GraphicsMan::IsRenderReady()
{
    return IsFrameReady();
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", IsRenderIdle__15cPS2GraphicsMan);
#ifdef SKIP_ASM
bool cPS2GraphicsMan::IsRenderIdle()
{
    return IsFlipIdle();
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", SetLightMats__15cPS2GraphicsManRC10tLightMats);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetLightMats(const tLightMats& mats)
{
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", projOutCode__15cPS2GraphicsManRC8t4Vector);
#ifdef SKIP_ASM
int cPS2GraphicsMan::projOutCode(const t4Vector& pos)
{
    int code = 0;
    if (pos.x < Unknown6B70.x) {
        code |= 2;
    }
    if (Unknown6B80.x < pos.x) {
        code |= 1;
    }
    if (pos.y < Unknown6B70.y) {
        code |= 8;
    }
    if (Unknown6B80.y < pos.y) {
        code |= 4;
    }
    if (pos.w < 0.0f) {
        code ^= 0x2F;
    } else {
        if (Unknown6B70.z < pos.z) {
            code |= 0x20;
        }
        if (pos.z < Unknown6B80.z) {
            code |= 0x10;
        }
    }
    return code;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", GetCurrentField__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// The GS control and status register (GS_CSR). Bit 13 is FIELD.
int cPS2GraphicsMan::GetCurrentField()
{
    return (*reinterpret_cast<volatile unsigned long*>(0x12001000) >> 13) & 1;
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", WaitVSync__15cPS2GraphicsMan);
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

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_395288", PageFlip__15cPS2GraphicsManb);
#ifdef SKIP_ASM
void cPS2GraphicsMan::PageFlip(bool flag)
{
    FlipDisplayBuffers(flag, true);
}
#endif
