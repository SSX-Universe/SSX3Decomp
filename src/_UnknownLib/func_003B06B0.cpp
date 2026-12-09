#include "common.h"
#include "movie/movieplayer.h"

INCLUDE_ASM("_UnknownLib/func_003B06B0", GetChunk__Q24RCMP7DECODER);
#ifdef SKIP_ASM
// Returns the chunk read ahead (and clears it), or asks the codec's data callback for the next one.
RCMP::CHUNK* RCMP::DECODER::GetChunk()
{
    CHUNK* chunk;
    if (m_FirstChunk != 0) {
        CHUNK* first = m_FirstChunk;
        m_FirstChunk = 0;
        chunk = first;
        return first;
    }
    m_IData.m_GetDataFunc(this, m_IData.m_Streamer, &chunk);
    return chunk;
}
#endif
