#include "common.h"
#include "movie/movieplayer.h"

INCLUDE_ASM("_UnknownLib/func_003B0538", FreeChosenCodec__Q24RCMP7DECODER);
#ifdef SKIP_ASM
void RCMP::DECODER::FreeChosenCodec()
{
    if (m_codec != 0) {
        delete m_codec;
        m_codec = 0;
    }
}
#endif
