#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "ps2graphicsman.h"
#endif
// eamath.h first, so that the header's view inlines can inline t4Matrix::rotate.
#include "eamath.h"
#include "render/ps2graphicsman.h"

INCLUDE_ASM("inline/ps2graphicsman_3950C0", __as__Q215cPS2GraphicsMan14sViewportStackRCQ215cPS2GraphicsMan14sViewportStack);
#ifdef SKIP_ASM
// The compiler-generated assignment, out of line: every member in order. Its body stays in this unit:
// render/ps2graphicsman's PushViewport calls it, and from the header GCC inlines it there.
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
INCLUDE_ASM("inline/ps2graphicsman_3950C0", _$_15cPS2GraphicsMan);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", __15cPS2GraphicsMan);
#ifdef SKIP_ASM
// Kept in this unit: cGraphicsMan::construct calls it, and from the header GCC inlines it there.
cPS2GraphicsMan::cPS2GraphicsMan()
{
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetNumDisplayModes__15cPS2GraphicsMan);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetDTV__C15cPS2GraphicsMan);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetDisplayMode__15cPS2GraphicsMan);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetScreenWidth__15cPS2GraphicsMan);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetScreenHeight__15cPS2GraphicsMan);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", SetViewportWindow__15cPS2GraphicsManRC5tRectb);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetTVDisplayFormat__15cPS2GraphicsMan);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetNetMatrix__15cPS2GraphicsMan);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetGuardBandMatrix__15cPS2GraphicsMan);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", ClearProjTextures__15cPS2GraphicsMan);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetNumProjTextures__C15cPS2GraphicsMan);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetProjTexInfo__C15cPS2GraphicsManUi);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", SetVifCodeState__15cPS2GraphicsMan12VifCodeState);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", SetVUCodeInitType__15cPS2GraphicsMan14VUCodeInitType);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", SetFixAlpha__15cPS2GraphicsManiUi);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", SetIrradiance__15cPS2GraphicsManRC11cIrradiancei);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetIrradiance__15cPS2GraphicsMan);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", InitCharModelPart__15cPS2GraphicsManP15tMdfModelHeaderiP17tMdfBlendedMatrixPC8t4Matrix);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", getCurrentFrameCount__15cPS2GraphicsMan);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetCurrentFrameBufferPage__C15cPS2GraphicsMan);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetCurrentZBufferPage__C15cPS2GraphicsMan);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetCurrentFBFormat__C15cPS2GraphicsMan);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetCurrentZBFormat__C15cPS2GraphicsMan);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetTextureMan__15cPS2GraphicsMan);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", SetMinFlipWait__15cPS2GraphicsMani);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetDisplayBufferAddress__15cPS2GraphicsMan);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetFrameBufferHeight__15cPS2GraphicsMan);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetFrameBufferWidth__15cPS2GraphicsMan);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetPSMFormat__15cPS2GraphicsMan);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", EnableFilter__15cPS2GraphicsMan);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", DisableFilter__15cPS2GraphicsMan);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", SetFilterBrightness__15cPS2GraphicsManf);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetFilterBrightness__15cPS2GraphicsMan);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", AddDMAToWorldNoVif__15cPS2GraphicsManPUlT1b);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetDeferMan__C15cPS2GraphicsMan);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GS_Revision__15cPS2GraphicsMan);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GS_ID__15cPS2GraphicsMan);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", updateNetMat__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// Kept in this unit: GetNetMatrix (in the header) calls it, and from the header GCC inlines it there.
void cPS2GraphicsMan::updateNetMat()
{
    if (!NetMatrixValid) {
        ComputeNetMatrix();
    }
}
#endif

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetNumPathEvents__15cPS2GraphicsMan);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", SetShinyBoarder__15cPS2GraphicsManb);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", PushView__15cPS2GraphicsMan);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", PopView__15cPS2GraphicsMan);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", SetView__15cPS2GraphicsManfffRC8t4Vector);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", SetView__15cPS2GraphicsManRC8t4Matrix);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetView__15cPS2GraphicsMan);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", AppendView__15cPS2GraphicsManRC8t4Matrix);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", IdentityView__15cPS2GraphicsMan);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", TranslateView__15cPS2GraphicsManRC8t4Vector);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", RotateView__15cPS2GraphicsManfRC8t4Vector);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", CalcSortZ__15cPS2GraphicsManRC8t4Vector);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", IsRenderReady__15cPS2GraphicsMan);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", IsRenderIdle__15cPS2GraphicsMan);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", SetLightMats__15cPS2GraphicsManRC10tLightMats);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", projOutCode__15cPS2GraphicsManRC8t4Vector);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", GetCurrentField__15cPS2GraphicsMan);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", WaitVSync__15cPS2GraphicsMan);

INCLUDE_ASM("inline/ps2graphicsman_3950C0", PageFlip__15cPS2GraphicsManb);
