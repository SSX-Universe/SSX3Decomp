#include "common.h"
#include "movie/movieplayer.h"

// The codec's get-data callback: asks the streamer's first member (GetChunk) for the next chunk.
void GetChunk(void* source, RCMP::DECODER* decoder, RCMP::CHUNK** chunk);

INCLUDE_ASM("_UnknownLib/func_003AECB8", GetChunkCallback__FPQ24RCMP7DECODERPQ24RCMP8STREAMERPPQ24RCMP5CHUNK);
#ifdef SKIP_ASM
// A CODEC_IDATA get-data callback.
void GetChunkCallback(RCMP::DECODER* decoder, RCMP::STREAMER* streamer, RCMP::CHUNK** chunk)
{
    GetChunk(*reinterpret_cast<void**>(streamer), decoder, chunk);
}
#endif
