#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C3780", SNDDRV_mirrorgains);
#ifdef SKIP_ASM
// Mirrors a pair of speaker gains into the quadrant of a direction (SNDDRV_mirrorGains in DevvyDont's decomp; name kept
// func_): classifies the direction (dx, dy) into one of four regions by its signs and which component is larger, and the
// gains into another by the azimuth (front or rear half) and which gain is larger; negates x for a negative dx and y for
// a negative dy, then one more axis when the two regions disagree.
void SNDDRV_mirrorgains(int ang, float* x, float* y, int dx, int dy)
{
    int deltaRegion, flipAxis, pointRegion;
    if (dx < 0 && dy < 0) {
        deltaRegion = dx < dy ? 1 : 2;
    } else if (dx >= 0 && dy >= 0) {
        deltaRegion = dx < dy ? 2 : 1;
    } else {
        int ax = dx > -1 ? dx : -dx;
        if (dy < 0 ? -dy < ax : dy < ax)
            deltaRegion = 4;
        else
            deltaRegion = 3;
    }
    flipAxis = 0;
    if ((unsigned)(ang - 0x4000) < 0x8000) {
        pointRegion = 4;
        if (*x < *y)
            pointRegion = 3;
        if (deltaRegion < 3)
            flipAxis = (pointRegion == 3 && deltaRegion == 2) ? 1 : 2;
    } else {
        pointRegion = 1;
        if (*x < *y)
            pointRegion = 2;
        if (deltaRegion >= 3)
            flipAxis = (pointRegion == 2 && deltaRegion == 3) ? 1 : 2;
    }
    if (dx < 0)
        *x = -*x;
    if (dy < 0)
        *y = -*y;
    if (flipAxis == 1)
        *x = -*x;
    else if (flipAxis == 2)
        *y = -*y;
}
#endif
