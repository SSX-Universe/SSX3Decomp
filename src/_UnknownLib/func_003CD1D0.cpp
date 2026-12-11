#include "common.h"
#include "sndblkdecf.h"

INCLUDE_ASM("_UnknownLib/func_003CD1D0", __dl__Q23Snd10CMTBLKDecfPv);
#ifdef SKIP_ASM
void Snd::CMTBLKDecf::operator delete(void* p)
{
    codadeletehook[0](p);
}
#endif
