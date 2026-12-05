#include "common.h"
#include "movie/movieplayer.h"

INCLUDE_ASM("_UnknownLib/HasCodec", HasCodec__Q24RCMP7DECODER);
#ifdef SKIP_ASM
bool RCMP::DECODER::HasCodec()
{
    return m_codec != 0;
}
#endif
