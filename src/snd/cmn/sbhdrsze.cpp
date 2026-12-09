#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/sbhdrsze", SNDbankheadersize);
#ifdef SKIP_ASM
// The size in bytes of a bank's header.
int SNDbankheadersize(int bankHandle)
{
    return ((BANKVER5*)sndgs.banklist[bankHandle].phdr)->hdrsize;
}
#endif
