#include "common.h"
#include "movie/movieplayer.h"

INCLUDE_ASM("_UnknownLib/func_003B0738", __Q24RCMP11CODEC_IDATA);
#ifdef SKIP_ASM
RCMP::CODEC_IDATA::CODEC_IDATA()
{
    m_Streamer = 0;
    m_MaxFramesOutstanding = 2;
    m_GetDataFunc = 0;
    m_ReleaseDataFunc = 0;
}
#endif
