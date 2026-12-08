#include "common.h"
#include "movie/movieplayer.h"

INCLUDE_ASM("_UnknownLib/func_0042E3D8", __vn__Q24RCMP7DECODERUi);
#ifdef SKIP_ASM
void* RCMP::DECODER::operator new[](unsigned int size)
{
    return RCMP::rcmp_sys.Alloc("", size, 0, 0, RCMP::rcmp_sys.Unknown8);
}
#endif
