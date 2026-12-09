#include "common.h"
#include "movie/movieplayer.h"

INCLUDE_ASM("_UnknownLib/func_003B0430", __Q24RCMP7DECODERPCQ24RCMP11CODEC_IDATA);
#ifdef SKIP_ASM
RCMP::DECODER::DECODER(const CODEC_IDATA* idata)
{
    m_IData = *idata;
    m_codec = 0;
    m_FirstChunk = 0;
}
#endif
