#include "common.h"
#include "movie/movieplayer.h"

INCLUDE_ASM("_UnknownLib/func_0042E328", __vd__Q24RCMP7DECODERPv);
#ifdef SKIP_ASM
void RCMP::DECODER::operator delete[](void* ptr)
{
    RCMP::rcmp_sys.Free(ptr);
}
#endif
