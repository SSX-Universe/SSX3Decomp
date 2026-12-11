#include "common.h"
#include "sndblkdecf.h"

INCLUDE_ASM("_UnknownLib/func_003CCEF0", __nw__Q23Snd12CEAXABLKDecfUi);
#ifdef SKIP_ASM
void* Snd::CEAXABLKDecf::operator new(unsigned int size)
{
    return codanewhook[0](size);
}
#endif
