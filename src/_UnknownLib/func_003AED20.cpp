#include "common.h"
#include "movie/movieplayer.h"

// Releases a chunk the codec has finished with (func_003AECE0: STREAM_release, then frees it through the movie
// library memory callbacks).
void func_003AECE0(void* streamer, RCMP::CHUNK* chunk);

INCLUDE_ASM("_UnknownLib/func_003AED20", func_003AED20__FPQ24RCMP7DECODERPQ24RCMP8STREAMERPQ24RCMP5CHUNK);
#ifdef SKIP_ASM
// A CODEC_IDATA release callback (GetFirstFrame passes it to the CODEC_IDATA constructor). The streamer's first
// member is what func_003AECE0 wants.
void func_003AED20(RCMP::DECODER* decoder, RCMP::STREAMER* streamer, RCMP::CHUNK* chunk)
{
    func_003AECE0(*reinterpret_cast<void**>(streamer), chunk);
}
#endif
