#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C7AA8", SNDMIX_setmasterlowpass);
#ifdef SKIP_ASM
// The master low-pass filter of the mixer: an empty stub on the PS2 (and in the NASCAR GameCube build).
void SNDMIX_setmasterlowpass(float frequency) {}
#endif
