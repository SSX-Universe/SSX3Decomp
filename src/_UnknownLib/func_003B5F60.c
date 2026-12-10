#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B5F60", SNDPROFILE_outputlatency);
#ifdef SKIP_ASM
int func_003C51E0(void);
extern signed char D_0050AA5C[];

int SNDPROFILE_outputlatency()
{
    int result;
    if (D_0050AA5C[0]) {
        result = func_003C51E0();
    } else {
        result = 0;
    }
    return result;
}
#endif
