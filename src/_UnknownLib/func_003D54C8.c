#include "common.h"

int PATHI_service(); // signature not known yet

INCLUDE_ASM("_UnknownLib/func_003D54C8", PATHI_servicetask);
#ifdef SKIP_ASM
int PATHI_servicetask(void)
{
    return PATHI_service(0x20);
}
#endif
