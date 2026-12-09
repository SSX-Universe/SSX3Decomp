#include "common.h"
#include "movie/movieplayer.h"

// The deleting destructor inlines the operator (its own copy is out of line in func_0042E350).
inline void RCMP::DECODER::operator delete(void* ptr)
{
    RCMP::rcmp_sys.Free(ptr);
}

INCLUDE_ASM("_UnknownLib/func_003B04A0", _$_Q24RCMP7DECODER);
#ifdef SKIP_ASM
RCMP::DECODER::~DECODER()
{
    FreeChosenCodec();
}
#endif
