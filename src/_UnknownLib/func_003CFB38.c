#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CFB38", SNDI_echolength);
#ifdef SKIP_ASM
int SNDI_primelength(int value1, int value2);

int SNDI_echolength(int value1, int value2)
{
    return SNDI_primelength(value1, value2 / 16) * 16;
}
#endif
