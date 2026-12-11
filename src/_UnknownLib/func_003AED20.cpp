#include "common.h"
#include "movie/movieplayer.h"

// Releases a chunk the codec has finished with (ReleaseChunk: STREAM_release, then frees it through the movie
// library memory callbacks).
void ReleaseChunk(void* streamer, RCMP::CHUNK* chunk);

INCLUDE_ASM("_UnknownLib/func_003AED20", ReleaseChunkCallback__FPQ24RCMP7DECODERPQ24RCMP8STREAMERPQ24RCMP5CHUNK);
#ifdef SKIP_ASM
// A CODEC_IDATA release callback (GetFirstFrame passes it to the CODEC_IDATA constructor). The streamer's first
// member is what ReleaseChunk wants.
void ReleaseChunkCallback(RCMP::DECODER* decoder, RCMP::STREAMER* streamer, RCMP::CHUNK* chunk)
{
    ReleaseChunk(*reinterpret_cast<void**>(streamer), chunk);
}
#endif
