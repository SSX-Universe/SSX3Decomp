#include "common.h"
#include "sound/speechsys.h"

INCLUDE_ASM("_Unknown/func_002AF8A8", func_002AF8A8__Fi);
#ifdef SKIP_ASM
int func_002AF8A8(int request)
{
    int result;
    if (!D_004A37BC)
        result = D_004A37B4->func_002B0F48(request);
    else
        result = -1;
    return result;
}
#endif
