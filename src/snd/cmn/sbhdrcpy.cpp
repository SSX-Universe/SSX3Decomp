#include "common.h"
#include "snd.h"
#include "string.h"

INCLUDE_ASM("snd/cmn/sbhdrcpy", SNDbankheadercopy);
#ifdef SKIP_ASM
// Copies a bank's header to dest and makes the bank use the copy.
int SNDbankheadercopy(void* dest, int bankHandle)
{
    int result = 0;
    int size = SNDbankheadersize(bankHandle);

    if (size < 0) {
        result = size;
    } else {
        memmove(dest, D_0050A8E8.banklist[bankHandle].phdr, size);
        D_0050A8E8.banklist[bankHandle].phdr = dest;
    }
    return result;
}
#endif
