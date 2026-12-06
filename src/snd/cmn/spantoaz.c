#include "common.h"

INCLUDE_ASM("snd/cmn/spantoaz", SNDI_pantoazimuth__Fi);
#ifdef SKIP_ASM
extern unsigned short D_0044C590[];

int SNDI_pantoazimuth__Fi(int index) {
    return D_0044C590[index];
}
#endif
