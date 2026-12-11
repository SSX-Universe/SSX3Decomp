#include "common.h"
#include "movie/movieplayer.h"
#include "asyncfile.h"
#include "realtimer.h"
#include "stream.h"

inline void* operator new(unsigned int, void* ptr) { return ptr; }
extern char D_00495210[]; // the empty allocation name
struct tUnknownMovieAudioObject;
tUnknownMovieAudioObject* CreateAudio(tUnknownMovieAudioObject* mem, int stream, int size); // builds the audio stream in mem
void GetChunkCallback(RCMP::DECODER* decoder, RCMP::STREAMER* streamer, RCMP::CHUNK** chunk);
void ReleaseChunkCallback(RCMP::DECODER* decoder, RCMP::STREAMER* streamer, RCMP::CHUNK* chunk);
int func_003AEEF8(void* audio); // releases the audio stream hold

static inline bool MemoryCallbacksSet(tRealMemFuncs* sys)
{
    return sys->Alloc && sys->Free;
}

INCLUDE_ASM("_UnknownLib/GetFirstFrame", GetFirstFrame__Q24RCMP11PspAvPlayerUii);
#ifdef SKIP_ASM
// Queues the movie's data, builds the audio stream, the decoder and the timer, and returns the first frame.
RCMP::FRAME* RCMP::PspAvPlayer::GetFirstFrame(unsigned int flags, int timeout)
{
    STREAM_setpriority(Unknown34, 0x97, 0x33);
    STREAM_setpriority(Unknown30, 0x97, 0x33);
    if (Unknown24) {
        int size;
        ASYNCFILE_release(Unknown24, &Unknown20, &size);
        Unknown38 = STREAM_queuemem(Unknown30, Unknown20, size, 0);
    }
    if (Unknown2C) {
        int size;
        ASYNCFILE_release(Unknown2C, &Unknown28, &size);
        Unknown3C = STREAM_queuemem(Unknown34, Unknown28, size, 0);
    }
    if (!Unknown14) {
        Unknown3C = Unknown38;
    }
    if (!Unknown1C) {
        Unknown00 = CreateAudio(
            static_cast<tUnknownMovieAudioObject*>(rcmp_sys.Alloc(D_00495210, 0x14, 0, 0, rcmp_sys.Unknown8)), Unknown34, Unknown3C);
        Unknown54 = *(int*)((char*)Unknown00 + 0xC) >= 0;
    } else {
        Unknown54 = 0;
    }
    mDecoder = 0;
    if (MemoryCallbacksSet(&rcmp_sys)) {
        Unknown60 = reinterpret_cast<int>(this);
        CODEC_IDATA idata(reinterpret_cast<STREAMER*>(&Unknown60), GetChunkCallback, ReleaseChunkCallback, flags);
        DECODER* decoder = static_cast<DECODER*>(rcmp_sys.Alloc(D_00495210, 0x1C, 0, 0, rcmp_sys.Unknown8));
        mDecoder = ::new (static_cast<void*>(decoder)) DECODER(&idata);
    }
    mFrame = mDecoder->GetFrame(0);
    AV_MS_TIMER* timer = static_cast<AV_MS_TIMER*>(rcmp_sys.Alloc(D_00495210, 0x18, 0, 0, rcmp_sys.Unknown8));
    timer->Unknown8 = 0;
    timer->Unknown0 = TIMER_gettick();
    timer->Unknown10 = 0x1000;
    Unknown5C = timer;
    timer->Update();
    Unknown4C = static_cast<unsigned int>(timer->Unknown8 * 1000) / TIMER_getfrequency();
    Unknown40 = timeout;
    Unknown50 = 0;
    Unknown58 = 0;
    if (Unknown00) {
        func_003AEEF8(Unknown00);
    }
    SetSpeed(0x1000);
    return mFrame;
}
#endif
