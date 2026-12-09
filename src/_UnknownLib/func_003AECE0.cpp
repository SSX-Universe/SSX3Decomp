#include "common.h"
#include "movie/movieplayer.h"
#include "stream.h"

INCLUDE_ASM("_UnknownLib/func_003AECE0", func_003AECE0__FPvPQ24RCMP5CHUNK);
#ifdef SKIP_ASM
// Releases a chunk the codec has finished with: hands it back to the stream, then frees it through the movie
// library memory callbacks (the first member of the streamer is the stream handle).
void func_003AECE0(void* streamer, RCMP::CHUNK* chunk)
{
    STREAM_release(*reinterpret_cast<int*>(reinterpret_cast<char*>(streamer) + 0x30), reinterpret_cast<void*>(chunk->Unknown0));
    if (chunk) {
        RCMP::rcmp_sys.Free(chunk);
    }
}
#endif
