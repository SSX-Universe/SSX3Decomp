#include "common.h"
#include "realmem.h"

INCLUDE_ASM("mem/memvalid", func_00252248);

INCLUDE_ASM("mem/memvalid", func_002522B0);

INCLUDE_ASM("mem/memvalid", MEM_validate);
#ifdef SKIP_ASM
// Always reports the heaps as valid in this build.
int MEM_validate(void)
{
    return 1;
}
#endif
