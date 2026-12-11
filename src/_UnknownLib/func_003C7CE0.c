#include "common.h"

int SNDMEMI_free__FPv(); // signature not known yet

INCLUDE_ASM("_UnknownLib/func_003C7CE0", SNDI_Delete);
#ifdef SKIP_ASM
int SNDI_Delete(void)
{
    return SNDMEMI_free__FPv();
}
#endif
