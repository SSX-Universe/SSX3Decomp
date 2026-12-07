#include "common.h"

INCLUDE_ASM("snd/cmn/spantoaz", SNDI_pantoazimuth__Fi);
#ifdef SKIP_ASM
extern unsigned short sndpantoazimuthtab[];

int SNDI_pantoazimuth__Fi(int index) {
    return sndpantoazimuthtab[index];
}
#endif
