#include "common.h"
#include "movie/movieplayer.h"
#include "stream.h"

extern "C" void func_003AEE30(void* audio, int flags); // the movie audio stream's destructor
// The memory callbacks func_003DE928 fills in (the caller sets size first); Unknown8 frees a block.
struct tUnknownMemCallbacks {
    int size;
    void* Unknown4;
    void (*Free)(void* ptr);
    char Unknown0C[0x14];
};
extern "C" void func_003DE928(tUnknownMemCallbacks* callbacks);

INCLUDE_ASM("_UnknownLib/___Q24RCMP11PspAvPlayer", _$_Q24RCMP11PspAvPlayer);
#ifdef SKIP_ASM
RCMP::PspAvPlayer::~PspAvPlayer()
{
    if (mDecoder) {
        delete mDecoder;
        mDecoder = 0;
    }
    if (Unknown00) {
        func_003AEE30(Unknown00, 3);
        Unknown00 = 0;
    }
    if (Unknown5C) {
        RCMP::rcmp_sys.Free(Unknown5C);
        Unknown5C = 0;
    }
    STREAM_destroy(Unknown30);
    Unknown30 = 0;
    if (Unknown14) {
        STREAM_destroy(Unknown34);
        Unknown34 = 0;
    }
    void* buffer20 = Unknown20;
    if (buffer20) {
        tUnknownMemCallbacks callbacks;
        callbacks.size = 0x20;
        func_003DE928(&callbacks);
        callbacks.Free(buffer20);
        Unknown20 = 0;
    }
    void* buffer28 = Unknown28;
    if (buffer28) {
        tUnknownMemCallbacks callbacks;
        callbacks.size = 0x20;
        func_003DE928(&callbacks);
        callbacks.Free(buffer28);
        Unknown28 = 0;
    }
    if (Unknown04) {
        RCMP::rcmp_sys.Free(Unknown04);
        Unknown04 = 0;
    }
    if (Unknown08) {
        RCMP::rcmp_sys.Free(Unknown08);
        Unknown08 = 0;
    }
}
#endif
