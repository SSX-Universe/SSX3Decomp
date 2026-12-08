#include "common.h"
#include "movie/movieplayer.h"

INCLUDE_ASM("_UnknownLib/func_0042E3A8", __nw__Q24RCMP7DECODERUiPCciii);
#ifdef SKIP_ASM
void* RCMP::DECODER::operator new(unsigned int size, const char* name, int align, int offset, int flags)
{
    return RCMP::rcmp_sys.Alloc(name, size, align, offset, flags);
}
#endif
