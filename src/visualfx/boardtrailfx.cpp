#include "common.h"
#include "visualfx/boardtrailfx.h"
#include "bx/memman.h"
#include "realmem.h"
#include "ai/riderhandler.h"
#include "ai/rideranim.h"
#include "animation/animsequencer.h"
#include "render/graphicsman.h"
#include "render/rendertoggles.h"
#include "visualfx/renderstateman.h"
#include "visualfx/angerfx.h"
#include "visualfx/splashfx.h"
#include "animation/animmodel.h"
#include "eamath.h"
#include "visualfx/fxloader.h"

INCLUDE_ASM("visualfx/boardtrailfx", __13cBoardTrailFXi);
#ifdef SKIP_ASM
cBoardTrailFX::cBoardTrailFX()
{
    CurSliceCap = 0;
    int i;
    for (i = 0; i < 48; i++) {
        SliceCaps[i] = -1;
    }
    BufVerts[0] = new ("BoardTrailVertices", 0, 0) tBoardTrailVertex[6 * 54];
    // The same index as the loop above: a second variable swaps the registers.
    for (i = 1; i < 6; i++) {
        BufVerts[i] = BufVerts[0] + i * 54;
    }
    BufId = 0;
    MEM_fill(BufVerts[0], 0, 6 * 54 * sizeof(tBoardTrailVertex));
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
    State = eBTSNormal;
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
    if (State == eBTSLand || dist >= minDist || cosTurn < 0.999f) {
        if (State == eBTSLand) {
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
    } else if (getMotionState() != MS_Ground) {
        if (!(DoForceBoardVisualFXForNIS() && IsOnGroundInNIS())) {
            return false;
        }
    }
    if (RiderAnim->getCurrentAnimID(kSEQR_Body) == kAID_GetGoing) {
        if (RiderAnim->getCurrentAnimSequence(kSEQR_Body)->isEventSet(0)
            && !RiderAnim->getCurrentAnimSequence(kSEQR_Body)->isEventSet(1)) {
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

// A bone's scaled matrix (no PSP counterpart; retail forms the address as the base plus the index).
static inline const t4Matrix* boardTrailBone(cAnimModel* model, int bone)
{
    return &model->SkelMatricesScaled[bone];
}

INCLUDE_ASM("visualfx/boardtrailfx", update__13cBoardTrailFX);
#ifdef SKIP_ASM
// Adds this frame's slice to the trail ring (six strips of kTrailNumSeg vertices). Off the snow the trail is
// closed: faded out to alpha 0, or rewound when it had only just landed. On the snow it takes the board's
// outermost edges across the direction of travel (the board corners, or the hands and feet when not riding),
// drops them to the ground, builds the six strip points (random inner widths, the trail's height and the snow
// depth) coloured from the view's render state, and moves the head on when shouldSample agrees. A new trail
// starts with three slices.
void cBoardTrailFX::update()
{
    int prev = (BufHead + kTrailNumSeg - 1) % kTrailNumSeg;
    if (!shouldPlow()) {
        if (State == eBTSInAir) {
            return;
        }
        if (State == eBTSLand) {
            BufHead = (BufHead + kTrailNumSeg - 3) % kTrailNumSeg;
            prev = (BufHead + kTrailNumSeg - 1) % kTrailNumSeg;
            int len = BufLen - 3;
            if (len < 0) {
                len = 0;
            }
            BufLen = len;
        } else {
            BufVerts[2][prev].Position = BufVerts[3][prev].Position = BufVerts[0][prev].Position;
            BufVerts[5][prev].Position = BufVerts[4][prev].Position = BufVerts[1][prev].Position;
            for (int i = 0; i < 6; i++) {
                BufVerts[i][BufHead].Position = BufVerts[1][prev].Position;
                BufVerts[i][BufHead].Position.Vector.W = 1.0f;
                BufVerts[i][BufHead].A = BufVerts[1][prev].A = 0;
                BufVerts[i][BufHead].R = BufVerts[1][prev].R;
                BufVerts[i][BufHead].G = BufVerts[1][prev].G;
                BufVerts[i][BufHead].B = BufVerts[1][prev].B;
            }
        }
        State = eBTSInAir;
        return;
    }
    if (State == eBTSInAir) {
        BufHead = (BufHead + 3) % kTrailNumSeg;
        prev = (BufHead + kTrailNumSeg - 1) % kTrailNumSeg;
    }
    CurHeight = cBoardTrail::HeightScale() - CurDepth * cBoardTrail::Depth2HeightScale();

    // The four points that can make the trail's edges.
    t4Vector corner0;
    t4Vector corner1;
    t4Vector corner2;
    t4Vector corner3;
    const t4Vector& boardPos = boardTrailBone(AnimModel, BoardChildSkelIndex)->getOffset();
    t4Vector boardSide = boardTrailBone(AnimModel, BoardChildSkelIndex)->getZAxis();
    const t4Vector& boardFront = boardTrailBone(AnimModel, BoardChildSkelIndex)->getXAxis();
    t4Vector halfLength = boardFront * 87.5f;
    t4Vector halfWidth = boardSide * 17.5f;
    if (getMotionState() == MS_Ground || (DoForceBoardVisualFXForNIS() && IsOnGroundInNIS())) {
        t4Vector back = boardPos - halfLength;
        float pressSide = 0.0f;
        t4Vector front = boardPos + halfLength;
        if (PressMode != kPM_None) {
            int anim = RiderAnim->getCurrentAnimID(kSEQR_Body);
            if (anim >= 23 && anim <= 30) {
                pressSide = -1.0f;
                if (IsRidingFakie) {
                    pressSide = 1.0f;
                }
            } else {
                pressSide = 1.0f;
                if (IsRidingFakie) {
                    pressSide = -1.0f;
                }
            }
        }
        if (0.0f < pressSide) {
            back += boardFront * (pressSide * 175.0f <? 140.0f);
        } else if (pressSide < 0.0f) {
            front += boardFront * (pressSide * 175.0f >? -140.0f);
        }
        corner0 = front + halfWidth;
        corner2 = back + halfWidth;
        corner1 = front - halfWidth;
        corner3 = back - halfWidth;
    } else {
        corner0 = boardTrailBone(AnimModel, LHandSkelIndex)->getOffset();
        corner1 = boardTrailBone(AnimModel, RHandSkelIndex)->getOffset();
        if (UseBoardOrientation) {
            corner2 = boardTrailBone(AnimModel, LeftLeg.FootSkelIndex)->getOffset();
            corner3 = boardTrailBone(AnimModel, RightLeg.FootSkelIndex)->getOffset();
        } else {
            t4Vector back = boardPos - halfLength;
            corner2 = back + halfWidth;
            corner3 = back - halfWidth;
        }
    }

    // The direction of travel along the ground, and across it.
    float speed = ~Velocity;
    t4Vector dir;
    if (speed < 0.01f) {
        dir = LastVel;
    } else {
        dir = Velocity / speed;
    }
    dir = !(dir - GroundNormal * (dir * GroundNormal));
    t4Vector across = dir % GroundNormal;
    if (across * LastSide < 0.0f) {
        across = across * -1.0f;
    }

    // The outermost corners on each side, dropped to the ground.
    t4Vector toCorner1 = corner1 - SurfacePos;
    t4Vector toCorner0 = corner0 - SurfacePos;
    t4Vector toCorner3 = corner3 - SurfacePos;
    t4Vector toCorner2 = corner2 - SurfacePos;
    float side1 = toCorner1 * across;
    float side0 = toCorner0 * across;
    float side3 = toCorner3 * across;
    float side2 = toCorner2 * across;
    t4Vector top;
    t4Vector bottom;
    if (side0 < side1 && side3 < side1 && side2 < side1) {
        top = corner1 - GroundNormal * (GroundNormal * toCorner1 - gBoardTrailTime);
    } else if (side1 < side0 && side3 < side0 && side2 < side0) {
        top = corner0 - GroundNormal * (GroundNormal * toCorner0 - gBoardTrailTime);
    } else if (side1 < side3 && side0 < side3 && side2 < side3) {
        top = corner3 - GroundNormal * (GroundNormal * toCorner3 - gBoardTrailTime);
    } else {
        top = corner2 - GroundNormal * (GroundNormal * toCorner2 - gBoardTrailTime);
    }
    if (side1 < side0 && side1 < side3 && side1 < side2) {
        bottom = corner1 - GroundNormal * (GroundNormal * toCorner1 - gBoardTrailTime);
    } else if (side0 < side1 && side0 < side3 && side0 < side2) {
        bottom = corner0 - GroundNormal * (GroundNormal * toCorner0 - gBoardTrailTime);
    } else if (side3 < side1 && side3 < side0 && side3 < side2) {
        bottom = corner3 - GroundNormal * (GroundNormal * toCorner3 - gBoardTrailTime);
    } else {
        bottom = corner2 - GroundNormal * (GroundNormal * toCorner2 - gBoardTrailTime);
    }
    t4Vector topOffset = top - SurfacePos;
    t4Vector bottomOffset = bottom - SurfacePos;
    float topAlong = topOffset * dir;
    float bottomAlong = bottomOffset * dir;
    float topSide = topOffset * across;
    float bottomSide = bottomOffset * across;
    if (getMotionState() == MS_Wipeout) {
        top = SurfacePos + across * (topSide * 0.75f) + GroundNormal * gBoardTrailTime;
        bottom = SurfacePos + across * (bottomSide * 0.75f) + GroundNormal * gBoardTrailTime;
    }
    BufVerts[2][BufHead].Position = top;
    BufVerts[0][BufHead].Position = top;
    BufVerts[3][BufHead].Position = top;
    BufVerts[4][BufHead].Position = bottom;
    BufVerts[1][BufHead].Position = bottom;
    BufVerts[5][BufHead].Position = bottom;

    // Pull the slice's centre back toward the board by how much it is turned across the travel.
    float angle = EA::Math::fATan2(EA::Math::fAbs(topAlong), EA::Math::fAbs(topSide));
    float pull;
    if (0.7853982448577881f < angle) {
        pull = bracket(0.0f, 2.0f - angle * 1.2732393741607666f, 1.0f);
    } else {
        pull = bracket(0.0f, angle * 1.2732393741607666f, 1.0f);
    }
    if (speed * 0.0036000001709908247f <= 1.0f) {
        pull *= speed * 0.0036000001709908247f;
    }
    t4Vector ground = SurfacePos + GroundNormal * gBoardTrailTime;
    t4Vector centre;
    if (topAlong < bottomAlong) {
        centre = ground + dir * (pull * topAlong);
    } else {
        centre = ground + dir * (pull * bottomAlong);
    }
    t4Vector topEdge = centre + across * topSide;
    t4Vector bottomEdge = centre + across * bottomSide;
    t4Vector edgeDir = !(bottomEdge - topEdge);
    t4Vector innerWidth = edgeDir * cBoardTrail::InnerWidthScale();
    t4Vector outerWidth = edgeDir * cBoardTrail::OuterWidthScale() * (EA::Math::fAbs(SnowOffset <? 0.0f) + 10.0f);
    t4Vector height = GroundNormal * CurHeight;
    t4Vector depth = GroundNormal * (SnowOffset <? 0.0f);
    BufVerts[2][prev].Position = topEdge - outerWidth + depth + depth;
    BufVerts[0][prev].Position = topEdge - innerWidth * LeftRandWidth + height;
    BufVerts[3][prev].Position = topEdge + depth;
    BufVerts[4][prev].Position = bottomEdge + depth;
    BufVerts[1][prev].Position = bottomEdge + innerWidth * RightRandWidth + height;
    BufVerts[5][prev].Position = bottomEdge + outerWidth + depth + depth;

    tARGB colour = cRenderStateMan::m_state[getAIIndex()].m_colour;
    for (int i = 0; i < 6; i++) {
        BufVerts[i][BufHead].A = BufVerts[i][prev].A = static_cast<int>(bracket(0.0f, colour.A * 255.0f, 255.0f));
        BufVerts[i][BufHead].R = BufVerts[i][prev].R = static_cast<int>(bracket(0.0f, colour.R * 255.0f, 255.0f));
        BufVerts[i][BufHead].G = BufVerts[i][prev].G = static_cast<int>(bracket(0.0f, colour.G * 255.0f, 255.0f));
        BufVerts[i][BufHead].B = BufVerts[i][prev].B = static_cast<int>(bracket(0.0f, colour.B * 255.0f, 255.0f));
    }
    for (int i = 0; i < 6; i++) {
        BufVerts[i][BufHead].Position.Vector.W = 1.0f;
    }

    // Never let the inner edges step backwards.
    t4Vector step0 = BufVerts[0][BufHead].Position - BufVerts[0][prev].Position;
    t4Vector step1 = BufVerts[1][BufHead].Position - BufVerts[1][prev].Position;
    bool back0 = step0 * dir < 0.0f;
    bool back1 = step1 * dir < 0.0f;
    if (back0) {
        if (back1) {
            BufVerts[0][BufHead].Position = BufVerts[2][BufHead].Position = BufVerts[3][BufHead].Position
                = BufVerts[0][prev].Position + dir * kBoardTrailRate;
            BufVerts[1][BufHead].Position = BufVerts[5][BufHead].Position = BufVerts[4][BufHead].Position
                = BufVerts[1][prev].Position + dir * kBoardTrailRate;
        } else {
            BufVerts[0][BufHead].Position = BufVerts[2][BufHead].Position = BufVerts[3][BufHead].Position
                = BufVerts[1][BufHead].Position;
        }
    } else if (back1) {
        BufVerts[1][BufHead].Position = BufVerts[5][BufHead].Position = BufVerts[4][BufHead].Position
            = BufVerts[0][BufHead].Position;
    }

    if (State == eBTSInAir) {
        int start = (prev + kTrailNumSeg - 1) % kTrailNumSeg;
        for (int i = 0; i < 6; i++) {
            BufVerts[i][start].Position = BufVerts[1][prev].Position;
            BufVerts[i][start].R = BufVerts[1][prev].R;
            BufVerts[i][start].G = BufVerts[1][prev].G;
            BufVerts[i][start].B = BufVerts[1][prev].B;
            BufVerts[i][start].A = BufVerts[i][prev].A = 0;
        }
        BufVerts[2][prev].Position = BufVerts[3][prev].Position = BufVerts[0][prev].Position;
        BufVerts[5][prev].Position = BufVerts[4][prev].Position = BufVerts[1][prev].Position;
        if (BufLen < kTrailNumSeg) {
            BufLen++;
        }
        if (BufLen < kTrailNumSeg) {
            BufLen++;
        }
        if (BufLen < kTrailNumSeg) {
            BufLen++;
        }
        State = eBTSLand;
    }
    if (shouldSample(dir * LastVel)) {
        int head = BufHead;
        LastSide = across;
        LeftRandWidth = FXRand(cBoardTrail::InnerPositionJitter()) + 1.0f;
        RightRandWidth = FXRand(cBoardTrail::InnerPositionJitter()) + 1.0f;
        BufHead = (head + 1) % kTrailNumSeg;
        if (BufLen < kTrailNumSeg) {
            BufLen++;
        }
        for (int i = 0; i < 6; i++) {
            BufVerts[i][BufHead].Position = BufVerts[i][head].Position;
            BufVerts[i][BufHead].A = BufVerts[i][head].A;
            BufVerts[i][BufHead].R = BufVerts[i][head].R;
            BufVerts[i][BufHead].G = BufVerts[i][head].G;
            BufVerts[i][BufHead].B = BufVerts[i][head].B;
        }
        State = eBTSNormal;
    }
    LastVel = dir;
    BufId = 1 - BufId;
}
#endif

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

// One trail's strip, as the graphics manager draws it (PSP layout, size 0x14).
struct BoardTrailInfoT {
    /* 0x00 */ tBoardTrailVertex** verts;
    /* 0x04 */ int startIndex;
    /* 0x08 */ int stripLength;
    /* 0x0C */ float alphaMultiplier;
    /* 0x10 */ float alphaDelta;
};

INCLUDE_ASM("visualfx/boardtrailfx", renderBoardTrails__FPP13cBoardTrailFXi);
#ifdef SKIP_ASM
// Draws the board trails of several riders in one batch: for each trail with enough samples it builds a strip (the
// vertex rings, where the ring starts, how many segments and the fade step); at most 16 strips go to
// RenderMultipleBoardTrails.
void renderBoardTrails(cBoardTrailFX** trails, int count)
{
    BoardTrailInfoT strips[16];
    int numStrips = 0;
    cGraphicsMan* graphics = cGraphicsMan::TheGraphicsMan;

    graphics->PushDrawState();
    if (count > 0) {
        do {
            cBoardTrailFX* trail = *trails;
            int length = trail->BufLen;
            if (length < 2) {
                continue;
            }
            int ringBase = length - 57;
            int start = trail->BufHead - ringBase;
            int segments = length - 2;
            int excess = length - 50;
            if (excess > 0) {
                segments -= excess;
                start += excess;
            }
            if (segments < 2) {
                continue;
            }
            int index = start % 54;
            float fade = 1.0f / static_cast<float>(cBoardTrail::m_NumFadeSegments);
            if (numStrips < 16) {
                strips[numStrips].verts = trail->BufVerts;
                strips[numStrips].startIndex = index;
                strips[numStrips].stripLength = segments;
                strips[numStrips].alphaMultiplier = 0.0f;
                strips[numStrips].alphaDelta = fade;
                numStrips++;
            }
        } while (trails++, --count > 0);
    }
    cGraphicsMan::TheGraphicsMan->RenderMultipleBoardTrails(strips, numStrips);
    cGraphicsMan::TheGraphicsMan->PopDrawState();
}
#endif

INCLUDE_RODATA("visualfx/boardtrailfx", D_00488CB0);

INCLUDE_RODATA("visualfx/boardtrailfx", D_00488CF8);

INCLUDE_RODATA("visualfx/boardtrailfx", D_00488DA8);

INCLUDE_RODATA("visualfx/boardtrailfx", D_00488DF0);

INCLUDE_RODATA("visualfx/boardtrailfx", gAngerGlowAPulseA);
#ifdef SKIP_ASM
const float gAngerGlowAPulseA[41] = {
    1.0f, 0.74572134f, 0.4315643f, 0.23716402f, 0.34215567f, 1.4631771f, 3.486589f, 5.3466115f,
    5.977464f, 5.5055127f, 4.8383946f, 4.082237f, 3.343165f, 2.727306f, 2.2472274f, 1.8476626f,
    1.5329857f, 1.3075714f, 1.1762363f, 1.1209881f, 1.1119888f, 1.1193999f, 1.1133832f, 1.0962139f,
    1.0877845f, 1.0846819f, 1.0834928f, 1.080804f, 1.0771741f, 1.0748949f, 1.0731547f, 1.0711411f,
    1.0680422f, 1.0630459f, 1.054987f, 1.0442045f, 1.032143f, 1.0202473f, 1.0099618f, 1.0027312f,
    1.0f,
};
#endif

INCLUDE_RODATA("visualfx/boardtrailfx", gAngerGlowBPulseA);
#ifdef SKIP_ASM
const float gAngerGlowBPulseA[41] = {
    1.0f, 0.78541106f, 0.5127793f, 0.26916894f, 0.14164433f, 0.21726975f, 0.5344968f, 1.0252376f,
    1.6167473f, 2.236281f, 2.8110936f, 3.2684405f, 3.4442286f, 3.212196f, 2.585199f, 1.7655294f,
    1.0213399f, 0.62078387f, 0.6657242f, 0.9763196f, 1.3981665f, 1.7768615f, 1.9580013f, 1.8772476f,
    1.6375364f, 1.3353745f, 1.0672685f, 0.9297254f, 1.0169306f, 1.2579852f, 1.5017705f, 1.5971669f,
    1.4923958f, 1.2806594f, 1.0283107f, 0.80170196f, 0.66718614f, 0.6818654f, 0.8004171f, 0.9355568f,
    1.0f,
};
#endif

INCLUDE_RODATA("visualfx/boardtrailfx", gAngerGlowAPulseB);
#ifdef SKIP_ASM
const float gAngerGlowAPulseB[31] = {
    1.0f, 1.0216318f, 1.0206712f, 1.0197107f, 1.0413425f, 1.1081592f, 1.242753f, 1.6629074f,
    2.321741f, 2.8448508f, 3.0530891f, 2.8949835f, 1.9171548f, 1.2358817f, 1.6573304f, 2.3909924f,
    3.2134485f, 3.9012792f, 4.2310653f, 3.7340233f, 2.6561522f, 1.8462037f, 1.5306742f, 1.3409111f,
    1.2329432f, 1.1627989f, 1.0865071f, 1.0241576f, 1.0070556f, 1.0080526f, 1.0f,
};
#endif

INCLUDE_RODATA("visualfx/boardtrailfx", gAngerGlowBPulseB);
#ifdef SKIP_ASM
const float gAngerGlowBPulseB[31] = {
    1.0f, 0.8624859f, 0.702139f, 0.54179215f, 0.40427807f, 0.31242952f, 0.28907934f, 0.39425203f,
    0.61896676f, 0.8825481f, 1.1043205f, 1.2036088f, 0.9528453f, 0.5112467f, 0.3783129f, 0.76113534f,
    1.3896563f, 2.0476522f, 2.5188992f, 2.6792345f, 2.6357045f, 2.5188992f, 2.3841097f, 2.2112546f,
    2.0178635f, 1.8214667f, 1.6395946f, 1.4747077f, 1.3153633f, 1.1582359f, 1.0f,
};
#endif

INCLUDE_RODATA("visualfx/boardtrailfx", gAngerGlowAPulseC);
#ifdef SKIP_ASM
const float gAngerGlowAPulseC[24] = {
    1.0f, 0.52041924f, 0.20647466f, 0.16234334f, 0.14726889f, 0.14451852f, 0.14855666f, 0.15568754f,
    0.16221537f, 0.16235925f, 0.15525848f, 0.14459749f, 0.13406073f, 0.12733263f, 0.12809762f, 0.14004016f,
    0.16684468f, 0.21219563f, 0.29110163f, 0.40773183f, 0.5495115f, 0.7038659f, 0.85822034f, 1.0f,
};
#endif

INCLUDE_RODATA("visualfx/boardtrailfx", gAngerGlowBPulseC);
#ifdef SKIP_ASM
const float gAngerGlowBPulseC[24] = {
    1.0f, 0.60010296f, 0.29205325f, 0.17565846f, 0.31888503f, 0.9133091f, 1.6568657f, 2.036873f,
    1.9558268f, 1.708363f, 1.370012f, 1.0163039f, 0.72276837f, 0.56493574f, 0.52071023f, 0.5133105f,
    0.53623784f, 0.5829936f, 0.6470791f, 0.7219957f, 0.8012448f, 0.8783276f, 0.9467456f, 1.0f,
};
#endif

INCLUDE_RODATA("visualfx/boardtrailfx", gFXShape);
#ifdef SKIP_ASM
const tFXShape gFXShape[81] = {
    {"part", GM_TEXTYPE_DYNAMIC},
    {"ftr0", GM_TEXTYPE_DYNAMIC},
    {"ftr1", GM_TEXTYPE_DYNAMIC},
    {"ftr2", GM_TEXTYPE_DYNAMIC},
    {"fog0", GM_TEXTYPE_DYNAMIC},
    {"spry", GM_TEXTYPE_DYNAMIC},
    {"impt", GM_TEXTYPE_DYNAMIC},
    {"nois", GM_TEXTYPE_DYNAMIC},
    {"sfal", GM_TEXTYPE_DYNAMIC},
    {"ftr3", GM_TEXTYPE_DYNAMIC},
    {"ftr4", GM_TEXTYPE_DYNAMIC},
    {"spla", GM_TEXTYPE_DYNAMIC},
    {"ftr5", GM_TEXTYPE_DYNAMIC},
    {"star", GM_TEXTYPE_DYNAMIC},
    {"tmb1", GM_TEXTYPE_DYNAMIC},
    {"tmb2", GM_TEXTYPE_DYNAMIC},
    {"tmb3", GM_TEXTYPE_DYNAMIC},
    {"tmb4", GM_TEXTYPE_DYNAMIC},
    {"tmb5", GM_TEXTYPE_DYNAMIC},
    {"tmb6", GM_TEXTYPE_DYNAMIC},
    {"tmb7", GM_TEXTYPE_DYNAMIC},
    {"tmb8", GM_TEXTYPE_DYNAMIC},
    {"sprk", GM_TEXTYPE_DYNAMIC},
    {"exlm", GM_TEXTYPE_DYNAMIC},
    {"ospk", GM_TEXTYPE_DYNAMIC},
    {"brth", GM_TEXTYPE_DYNAMIC},
    {"spx0", GM_TEXTYPE_DYNAMIC},
    {"spx1", GM_TEXTYPE_DYNAMIC},
    {"spx2", GM_TEXTYPE_DYNAMIC},
    {"spx3", GM_TEXTYPE_DYNAMIC},
    {"spx4", GM_TEXTYPE_DYNAMIC},
    {"spx5", GM_TEXTYPE_DYNAMIC},
    {"spx6", GM_TEXTYPE_DYNAMIC},
    {"mnav", GM_TEXTYPE_DYNAMIC},
    {"ftr7", GM_TEXTYPE_DYNAMIC},
    {"ftr8", GM_TEXTYPE_DYNAMIC},
    {"ftr9", GM_TEXTYPE_DYNAMIC},
    {"blha", GM_TEXTYPE_DYNAMIC},
    {"bsha", GM_TEXTYPE_DYNAMIC},
    {"gcha", GM_TEXTYPE_DYNAMIC},
    {"orha", GM_TEXTYPE_DYNAMIC},
    {"rdha", GM_TEXTYPE_DYNAMIC},
    {"whha", GM_TEXTYPE_DYNAMIC},
    {"beam", GM_TEXTYPE_DYNAMIC},
    {"halo", GM_TEXTYPE_DYNAMIC},
    {"lens", GM_TEXTYPE_DYNAMIC},
    {"spec", GM_TEXTYPE_DYNAMIC},
    {"rim_", GM_TEXTYPE_DYNAMIC},
    {"glow", GM_TEXTYPE_DYNAMIC},
    {"pspc", GM_TEXTYPE_DYNAMIC},
    {"shad", GM_TEXTYPE_DYNAMIC},
    {"sun1", GM_TEXTYPE_DYNAMIC},
    {"sun2", GM_TEXTYPE_DYNAMIC},
    {"shal", GM_TEXTYPE_DYNAMIC},
    {"mhal", GM_TEXTYPE_DYNAMIC},
    {"btrl", GM_TEXTYPE_DYNAMIC},
    {"wake", GM_TEXTYPE_DYNAMIC},
    {"yrbn", GM_TEXTYPE_DYNAMIC},
    {"orbn", GM_TEXTYPE_DYNAMIC},
    {"rrbn", GM_TEXTYPE_DYNAMIC},
    {"brbn", GM_TEXTYPE_DYNAMIC},
    {"prbn", GM_TEXTYPE_DYNAMIC},
    {"psmr", GM_TEXTYPE_DYNAMIC},
    {"strm", GM_TEXTYPE_DYNAMIC},
    {"smal", GM_TEXTYPE_DYNAMIC},
    {"flsh", GM_TEXTYPE_DYNAMIC},
    {"ices", GM_TEXTYPE_DYNAMIC},
    {"icel", GM_TEXTYPE_DYNAMIC},
    {"gltr", GM_TEXTYPE_DYNAMIC},
    {"mist", GM_TEXTYPE_DYNAMIC},
    {"load", GM_TEXTYPE_DYNAMIC},
    {"env0", GM_TEXTYPE_DYNAMIC},
    {"env1", GM_TEXTYPE_DYNAMIC},
    {"env2", GM_TEXTYPE_DYNAMIC},
    {"env3", GM_TEXTYPE_DYNAMIC},
    {"env4", GM_TEXTYPE_DYNAMIC},
    {"env5", GM_TEXTYPE_DYNAMIC},
    {"env6", GM_TEXTYPE_DYNAMIC},
    {"env7", GM_TEXTYPE_DYNAMIC},
    {"env8", GM_TEXTYPE_DYNAMIC},
    {"env9", GM_TEXTYPE_DYNAMIC}
};
#endif

