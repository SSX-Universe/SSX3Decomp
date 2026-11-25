#include "common.h"
#include "bx/memman.h"
#include "main/streampause.h"

INCLUDE_ASM("main/streampause", construct__12cStreamPause);
#ifdef SKIP_ASM
cStreamPause* cStreamPause::construct()
{
    return new ("GenericStreamPause", 0x20000000, 0) cGenericStreamPause;
}
#endif

