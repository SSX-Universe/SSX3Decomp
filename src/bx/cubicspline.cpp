#include "common.h"
#include "bx/cubicspline.h"
#include "bx/memman.h"

INCLUDE_ASM("bx/cubicspline", evaluate__15cCSICubicSplinef);
#ifdef SKIP_ASM
// 91%: same operations, the float registers are assigned differently; see docs/problematic_functions.md
float cCSICubicSpline::evaluate(float x)
{
    float dx = x - X0;
    float dx2 = dx * dx;
    return dx * A * dx2 + (C * dx + D + B * dx2);
}
#endif

INCLUDE_ASM("bx/cubicspline", __23cCubicSplineInterpolant);
#ifdef SKIP_ASM
cCubicSplineInterpolant::cCubicSplineInterpolant()
{
    Initialized = 0;
    Loaded = 0;
    NumSplines = 0;
    CubicSplines = 0;
}
#endif

INCLUDE_ASM("bx/cubicspline", _$_23cCubicSplineInterpolant);
#ifdef SKIP_ASM
cCubicSplineInterpolant::~cCubicSplineInterpolant()
{
    purge();
}
#endif

INCLUDE_ASM("bx/cubicspline", initCommon__23cCubicSplineInterpolanti);
#ifdef SKIP_ASM
// Allocates the splines between numSplines points.
void cCubicSplineInterpolant::initCommon(int numSplines)
{
    if (CubicSplines) {
        purge();
    }
    NumSplines = numSplines - 1;
    CubicSplines = new ("cCSICubicSpline", 0, 0) cCSICubicSpline[NumSplines];
    Initialized = 1;
    LoadingIndex = 0;
}
#endif

INCLUDE_ASM("bx/cubicspline", initAsNatural__23cCubicSplineInterpolanti);
#ifdef SKIP_ASM
void cCubicSplineInterpolant::initAsNatural(int numSplines)
{
    initCommon(numSplines);
    Type = 0;
}
#endif

INCLUDE_ASM("bx/cubicspline", initAsClamped__23cCubicSplineInterpolantiff);
#ifdef SKIP_ASM
void cCubicSplineInterpolant::initAsClamped(int numSplines, float minX, float maxX)
{
    initCommon(numSplines);
    Type = 1;
    CubicSplines[0].X0 = minX;
    MaxX = maxX;
}
#endif

INCLUDE_ASM("bx/cubicspline", purge__23cCubicSplineInterpolant);
#ifdef SKIP_ASM
void cCubicSplineInterpolant::purge()
{
    if (CubicSplines) {
        delete[] CubicSplines;
        CubicSplines = 0;
    }
    Initialized = 0;
    Loaded = 0;
}
#endif

INCLUDE_ASM("bx/cubicspline", addPoint__23cCubicSplineInterpolantff);
#ifdef SKIP_ASM
void cCubicSplineInterpolant::addPoint(float x, float y)
{
    // The points go into the splines' A/B until the last one, which lands in the last spline's C/D and
    // completes the set.
    if (LoadingIndex == NumSplines) {
        CubicSplines[LoadingIndex - 1].C = x;
        CubicSplines[LoadingIndex - 1].D = y;
        calculateSplines();
        Loaded = 1;
    } else {
        CubicSplines[LoadingIndex].A = x;
        CubicSplines[LoadingIndex].B = y;
        LoadingIndex++;
    }
}
#endif

INCLUDE_ASM("bx/cubicspline", calculateSplines__23cCubicSplineInterpolant);

INCLUDE_ASM("bx/cubicspline", evaluate__23cCubicSplineInterpolantf);
