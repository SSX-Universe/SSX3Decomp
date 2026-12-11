#include "common.h"
#include "sndblkdecf.h"

INCLUDE_ASM("snd/extern/coda/cmn/coda", CODASetNew__3SndPFUiPCc_Pv);
#ifdef SKIP_ASM
void Snd::CODASetNew(void* (*newfn)(unsigned int size, const char* name))
{
    codanewhook[0] = (void* (*)(unsigned int))newfn;
}
#endif

INCLUDE_ASM("snd/extern/coda/cmn/coda", CODASetDelete__3SndPFPv_v);
#ifdef SKIP_ASM
void Snd::CODASetDelete(void (*deletefn)(void* p))
{
    codadeletehook[0] = deletefn;
}
#endif
