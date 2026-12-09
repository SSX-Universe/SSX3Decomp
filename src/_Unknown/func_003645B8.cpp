#include "common.h"
#include "render/ps2defermanager.h"

INCLUDE_ASM("_Unknown/func_003645B8", func_003645B8__16cPS2DeferManagerPC8t4Matrix);
#ifdef SKIP_ASM
static inline bool isSameMatrix(const t4Matrix& a, const t4Matrix& b)
{
    return a.Unknown00[0][0] == b.Unknown00[0][0] && a.Unknown00[0][1] == b.Unknown00[0][1] &&
           a.Unknown00[0][2] == b.Unknown00[0][2] && a.Unknown00[0][3] == b.Unknown00[0][3] &&
           a.Unknown00[1][0] == b.Unknown00[1][0] && a.Unknown00[1][1] == b.Unknown00[1][1] &&
           a.Unknown00[1][2] == b.Unknown00[1][2] && a.Unknown00[1][3] == b.Unknown00[1][3] &&
           a.Unknown00[2][0] == b.Unknown00[2][0] && a.Unknown00[2][1] == b.Unknown00[2][1] &&
           a.Unknown00[2][2] == b.Unknown00[2][2] && a.Unknown00[2][3] == b.Unknown00[2][3] &&
           a.Unknown00[3][0] == b.Unknown00[3][0] && a.Unknown00[3][1] == b.Unknown00[3][1] &&
           a.Unknown00[3][2] == b.Unknown00[3][2] && a.Unknown00[3][3] == b.Unknown00[3][3];
}

static inline bool isSameVector(const t4Vector& a, const t4Vector& b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z && a.w == b.w;
}

// Finds the cached view state with the same projection, clip matrix and screen scale and offset as the one given
// (the graphics manager's, read as a tUnknownDeferViewState) and makes it current, or adds a copy (unnamed). There
// is no capacity check.
void cPS2DeferManager::func_003645B8(const t4Matrix* matrices)
{
    const tUnknownDeferViewState* in = reinterpret_cast<const tUnknownDeferViewState*>(matrices);
    Unknown69CC0 = -1;
    for (int i = 0; i < Unknown69CC8; i++) {
        if (isSameMatrix(ViewStates[i].ViewProj, in->ViewProj) && isSameMatrix(ViewStates[i].WorldClip, in->WorldClip) &&
            isSameVector(ViewStates[i].ScreenScale, in->ScreenScale) &&
            isSameVector(ViewStates[i].ScreenOffset, in->ScreenOffset)) {
            Unknown69CC0 = i;
            break;
        }
    }
    if (Unknown69CC0 < 0) {
        ViewStates[Unknown69CC8].World = in->World;
        ViewStates[Unknown69CC8].View = in->View;
        ViewStates[Unknown69CC8].WorldView = in->WorldView;
        ViewStates[Unknown69CC8].GuardScale = in->GuardScale;
        ViewStates[Unknown69CC8].GuardOffset = in->GuardOffset;
        ViewStates[Unknown69CC8].ViewProj = in->ViewProj;
        ViewStates[Unknown69CC8].WorldClip = in->WorldClip;
        ViewStates[Unknown69CC8].ScreenScale = in->ScreenScale;
        ViewStates[Unknown69CC8].ScreenOffset = in->ScreenOffset;
        Unknown69CC0 = Unknown69CC8;
        Unknown69CC8++;
    }
}
#endif
