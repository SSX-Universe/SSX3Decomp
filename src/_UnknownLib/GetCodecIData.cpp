#include "common.h"
#include "movie/movieplayer.h"

INCLUDE_ASM("_UnknownLib/GetCodecIData", GetCodecIData__Q24RCMP7DECODER);
#ifdef SKIP_ASM
RCMP::CODEC_IDATA* RCMP::DECODER::GetCodecIData()
{
    return &m_IData;
}
#endif
