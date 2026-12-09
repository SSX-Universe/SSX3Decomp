#include "common.h"
#include "movie/movieplayer.h"

INCLUDE_ASM("_UnknownLib/func_003B0758", __Q24RCMP11CODEC_IDATAPQ24RCMP8STREAMERPFPQ24RCMP7DECODERPQ24RCMP8STREAMERPPQ24RCMP5CHUNK_vPFPQ24RCMP7DECODERPQ24RCMP8STREAMERPQ24RCMP5CHUNK_vUi);
#ifdef SKIP_ASM
RCMP::CODEC_IDATA::CODEC_IDATA(STREAMER* streamer, GetDataFunc getData, ReleaseDataFunc releaseData,
                               unsigned int maxFramesOutstanding)
{
    m_MaxFramesOutstanding = maxFramesOutstanding;
    m_Streamer = streamer;
    m_GetDataFunc = getData;
    m_ReleaseDataFunc = releaseData;
}
#endif
