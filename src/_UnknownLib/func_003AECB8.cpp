#include "common.h"
#include "movie/movieplayer.h"

// The codec's get-data callback: asks the streamer's first member (func_003AEAD0) for the next chunk.
void func_003AEAD0(void* source, RCMP::DECODER* decoder, RCMP::CHUNK** chunk);

INCLUDE_ASM("_UnknownLib/func_003AECB8", func_003AECB8__FPQ24RCMP7DECODERPQ24RCMP8STREAMERPPQ24RCMP5CHUNK);
#ifdef SKIP_ASM
// A CODEC_IDATA get-data callback.
void func_003AECB8(RCMP::DECODER* decoder, RCMP::STREAMER* streamer, RCMP::CHUNK** chunk)
{
    func_003AEAD0(*reinterpret_cast<void**>(streamer), decoder, chunk);
}
#endif
