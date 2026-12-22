#include "common.h"
#include "sndblkdecf.h"

// The allocation hooks CODASetNew and CODASetDelete set (PSP names).
void* (*Snd::CODANew)(unsigned int size);
void (*Snd::CODADelete)(void* p);

INCLUDE_ASM("snd/extern/coda/cmn/coda", CODASetNew__3SndPFUiPCc_Pv);
#ifdef SKIP_ASM
void Snd::CODASetNew(void* (*newfn)(unsigned int size, const char* name))
{
    CODANew = (void* (*)(unsigned int))newfn;
}
#endif

INCLUDE_ASM("snd/extern/coda/cmn/coda", CODASetDelete__3SndPFPv_v);
#ifdef SKIP_ASM
void Snd::CODASetDelete(void (*deletefn)(void* p))
{
    CODADelete = deletefn;
}
#endif
