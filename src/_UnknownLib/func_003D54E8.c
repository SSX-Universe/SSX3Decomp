#include "common.h"

int PATHI_service(); // signature not known yet

INCLUDE_ASM("_UnknownLib/func_003D54E8", PATHI_servicetimer);
#ifdef SKIP_ASM
int PATHI_servicetimer(void)
{
    return PATHI_service(0x42);
}
#endif
