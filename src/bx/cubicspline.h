#ifndef BX_CUBICSPLINE_H
#define BX_CUBICSPLINE_H

#include "common.h"

class cCSICubicSpline;

// Interpolates a set of cubic splines. Layout from the PSP build. Size 0xC; only what decompiled code uses
// is declared.
class cCubicSplineInterpolant {
public:
    void initCommon(int numSplines);
    void initAsNatural(int numSplines);

    /* 0x0 */ unsigned int Type : 1; // 0 natural, 1 clamped
    /* 0x0 */ unsigned int Initialized : 1;
    /* 0x0 */ unsigned int Loaded : 1;
    /* 0x0 */ unsigned int LoadingIndex : 8;
    /* 0x0 */ unsigned int NumSplines : 8;
    /* 0x0 */ unsigned int LastEvaluatedIndex : 8;
    /* 0x4 */ float MaxX;
    /* 0x8 */ cCSICubicSpline* CubicSplines;
};

#endif /* BX_CUBICSPLINE_H */
