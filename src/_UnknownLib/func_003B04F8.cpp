#include "common.h"
#include "movie/movieplayer.h"

INCLUDE_ASM("_UnknownLib/func_003B04F8", ChooseCodec__Q24RCMP7DECODERPQ24RCMP5CODECPQ24RCMP5CHUNK);
#ifdef SKIP_ASM
int RCMP::DECODER::ChooseCodec(CODEC* codec, CHUNK* chunk)
{
    m_codec = codec;
    m_FirstChunk = chunk;
    return codec->Init(this, chunk);
}
#endif
