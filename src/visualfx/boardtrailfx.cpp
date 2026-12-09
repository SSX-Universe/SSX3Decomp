#include "common.h"
#include "visualfx/boardtrailfx.h"
#include "bx/memman.h"
#include "realmem.h"
#include "ai/riderhandler.h"
#include "ai/rideranim.h"
#include "animation/animsequencer.h"
#include "render/graphicsman.h"
#include "render/rendertoggles.h"

INCLUDE_ASM("visualfx/boardtrailfx", __13cBoardTrailFXi);
#ifdef SKIP_ASM
cBoardTrailFX::cBoardTrailFX()
{
    CurSliceCap = 0;
    int i;
    for (i = 0; i < 48; i++) {
        SliceCaps[i] = -1;
    }
    BufVerts[0] = new ("BoardTrailVertices", 0, 0) tUnknownBoardTrailVertex[6 * 54];
    // The same index as the loop above: a second variable swaps the registers.
    for (i = 1; i < 6; i++) {
        BufVerts[i] = BufVerts[0] + i * 54;
    }
    BufId = 0;
    MEM_fill(BufVerts[0], 0, 6 * 54 * sizeof(tUnknownBoardTrailVertex));
    reset();
}
#endif

INCLUDE_ASM("visualfx/boardtrailfx", _$_13cBoardTrailFX);
#ifdef SKIP_ASM
cBoardTrailFX::~cBoardTrailFX()
{
    if (BufVerts[0]) {
        delete[] BufVerts[0];
    }
}
#endif

INCLUDE_ASM("visualfx/boardtrailfx", reset__13cBoardTrailFX);
#ifdef SKIP_ASM
void cBoardTrailFX::reset()
{
    BufLen = 0;
    BufHead = 0;
    State = 2; // eBoardTrailState
    CurAlpha = 0.0f;
    CurDepth = 0.0f;
    CurHeight = 0.0f;
    LightSide = 0.0f;
    LastCen = t4Vector::Origin;
    LastVel = t4Vector::Zero;
    LastSide = t4Vector::Zero;
    LeftRandWidth = 1.0f;
    RightRandWidth = 1.0f;
    DelaySampling = 0;

    // Every vertex row: the texture column of each of the six strips, then the shared v and q.
    for (int i = 0; i < 54; i++) {
        BufVerts[2][i].u = cBoardTrail::OuterU();
        BufVerts[0][i].u = cBoardTrail::InnerU();
        BufVerts[3][i].u = cBoardTrail::BaseU();
        BufVerts[4][i].u = 1.0f - cBoardTrail::BaseU();
        BufVerts[1][i].u = 1.0f - cBoardTrail::InnerU();
        BufVerts[5][i].u = 1.0f - cBoardTrail::OuterU();

        // The rows alternate between the two ends of the texture.
        float v = static_cast<float>(i & 1);
        BufVerts[2][i].v = BufVerts[0][i].v = BufVerts[3][i].v = BufVerts[4][i].v = BufVerts[1][i].v = BufVerts[5][i].v
            = v;

        BufVerts[2][i].q = BufVerts[0][i].q = BufVerts[3][i].q = BufVerts[4][i].q = BufVerts[1][i].q = BufVerts[5][i].q
            = 1.0f;
    }
}
#endif

INCLUDE_RODATA("visualfx/boardtrailfx", D_00488BB8);

INCLUDE_RODATA("visualfx/boardtrailfx", D_00488C00);

INCLUDE_ASM("visualfx/boardtrailfx", shouldSample__13cBoardTrailFXf);
#ifdef SKIP_ASM
bool cBoardTrailFX::shouldSample(float cosTurn)
{
    if (DelaySampling > 0) {
        DelaySampling--;
        return false;
    }
    float dist = ~(SurfacePos - LastCen);
    float minDist = 110.0f;
    if (DoForceBoardVisualFXForNIS()) {
        minDist = 30.0f;
    }
    if (State == 1 || dist >= minDist || cosTurn < 0.999f) {
        if (State == 1) {
            DelaySampling = 2;
        }
        LastCen = SurfacePos;
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("visualfx/boardtrailfx", shouldPlow__13cBoardTrailFX);
#ifdef SKIP_ASM
bool cBoardTrailFX::shouldPlow()
{
    if (getMotionState() == MS_Wipeout) {
        if (RiderHandler->getWipeoutMotionState() != cWipeoutMotionState::kWMS_Ground) {
            return false;
        }
    } else if (getMotionState() != 0) {
        if (!(DoForceBoardVisualFXForNIS() && IsOnGroundInNIS())) {
            return false;
        }
    }
    if (RiderAnim->getCurrentAnimID(static_cast<tAIAnimSequencerID>(2)) == 0x16) {
        if (RiderAnim->getCurrentAnimSequence(static_cast<tAIAnimSequencerID>(2))->isEventSet(0)
            && !RiderAnim->getCurrentAnimSequence(static_cast<tAIAnimSequencerID>(2))->isEventSet(1)) {
            return false;
        }
    }
    switch (SurfaceType) {
    case 1:
        CurDepth = cBoardTrail::LooseDepthScale();
        return true;
    case 0:
    case 5:
    case 6:
    case 12:
        CurDepth = cBoardTrail::PackedDepthScale();
        return true;
    case 2:
    case 13:
        CurDepth = cBoardTrail::PowderDepthScale();
        return true;
    case 3:
        CurDepth = cBoardTrail::DeepPowderDepthScale();
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("visualfx/boardtrailfx", update__13cBoardTrailFX);

INCLUDE_ASM("visualfx/boardtrailfx", render__13cBoardTrailFX);
#ifdef SKIP_ASM
// Only pushes and pops a draw state on the PS2; the PSP draws the trail here.
void cBoardTrailFX::render()
{
    if (cRenderToggles::m_DisableBoardTrail) {
        return;
    }
    if (cRenderToggles::m_DisableAIBoardTrail && isComputer()) {
        return;
    }
    if (BufLen < 2) {
        return;
    }
    cGraphicsMan::TheGraphicsMan->PushDrawState();
    cGraphicsMan::TheGraphicsMan->PopDrawState();
}
#endif

