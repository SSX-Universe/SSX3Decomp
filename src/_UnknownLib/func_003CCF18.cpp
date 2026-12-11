#include "common.h"
#include "sndblkdecf.h"

INCLUDE_ASM("_UnknownLib/func_003CCF18", __dl__Q23Snd12CEAXABLKDecfPv);
#ifdef SKIP_ASM
void Snd::CEAXABLKDecf::operator delete(void* p)
{
    codadeletehook[0](p);
}
#endif
