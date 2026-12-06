#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/sbhdrsze", SNDbankheadersize);
#ifdef SKIP_ASM
// The size in bytes of a bank's header.
int SNDbankheadersize(int bankHandle)
{
    return ((BANKVER5*)D_0050A8E8.banklist[bankHandle].phdr)->hdrsize;
}
#endif
