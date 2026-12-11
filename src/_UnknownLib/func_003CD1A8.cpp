#include "common.h"
#include "sndblkdecf.h"

INCLUDE_ASM("_UnknownLib/func_003CD1A8", __nw__Q23Snd10CMTBLKDecfUi);
#ifdef SKIP_ASM
void* Snd::CMTBLKDecf::operator new(unsigned int size)
{
    return codanewhook[0](size);
}
#endif
