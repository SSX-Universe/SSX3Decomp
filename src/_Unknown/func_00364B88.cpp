#include "common.h"
#include "render/ps2defermanager.h"
#include "render/ps2graphicsman.h"

INCLUDE_ASM("_Unknown/func_00364B88", func_00364B88__16cPS2DeferManagerRC15tUnknownScissor);
#ifdef SKIP_ASM
// Finds the scissor in the table and makes it current, or appends it (there is no capacity check).
void cPS2DeferManager::func_00364B88(const tUnknownScissor& scissor)
{
    int i;
    mActivePortIndex = -1;
    for (i = 0; i < Unknown6AED0; i++) {
        if (Unknown6AED4[i].X == scissor.X && Unknown6AED4[i].Y == scissor.Y && Unknown6AED4[i].Width == scissor.W &&
            Unknown6AED4[i].Height == scissor.H) {
            mActivePortIndex = i;
            break;
        }
    }
    if (mActivePortIndex < 0) {
        Unknown6AED4[Unknown6AED0].X = scissor.X;
        Unknown6AED4[Unknown6AED0].Y = scissor.Y;
        Unknown6AED4[Unknown6AED0].Width = scissor.W;
        Unknown6AED4[Unknown6AED0].Height = scissor.H;
        mActivePortIndex = Unknown6AED0;
        Unknown6AED0++;
    }
}
#endif
