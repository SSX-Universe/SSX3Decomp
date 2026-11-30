#include "common.h"
#include "visualfx/boardtrailfx.h"

INCLUDE_ASM("visualfx/boardtrailfx", __13cBoardTrailFXi);

INCLUDE_ASM("visualfx/boardtrailfx", func_002E83F0);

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

INCLUDE_ASM("visualfx/boardtrailfx", func_002E86F0);

INCLUDE_ASM("visualfx/boardtrailfx", shouldPlow__13cBoardTrailFXP6cRider);

