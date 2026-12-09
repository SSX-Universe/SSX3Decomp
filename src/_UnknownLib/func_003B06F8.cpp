#include "common.h"
#include "movie/movieplayer.h"

INCLUDE_ASM("_UnknownLib/func_003B06F8", ReleaseChunk__Q24RCMP7DECODERPQ24RCMP5CHUNK);
#ifdef SKIP_ASM
void RCMP::DECODER::ReleaseChunk(CHUNK* chunk)
{
    m_IData.m_ReleaseDataFunc(this, m_IData.m_Streamer, chunk);
}
#endif
