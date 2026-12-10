#include "common.h"
#include "movie/movieplayer.h"
#include "asyncfile.h"
#include "realmem.h"
#include "snd.h"
#include "stream.h"

extern char D_00495218[]; // "AV_VideoStreamBuffer"
extern char D_00495230[]; // "AV_AudioStreamBuffer"
void func_003E62B0();     // debug break

static inline bool MemoryCallbacksSet(tRealMemFuncs* sys)
{
    return sys->Alloc && sys->Free;
}

INCLUDE_ASM("_UnknownLib/func_003ADEC8", func_003ADEC8__Q24RCMP11PspAvPlayerPCciiT1iiii);
#ifdef SKIP_ASM
// Clears the player, allocates its stream buffers and queues its sources. With an audio file the video and the audio
// each get a stream; without one there is a single interleaved stream.
void RCMP::PspAvPlayer::func_003ADEC8(const char* videoFile, int videoDataSize, int videoBufferSize,
                                      const char* audioFile, int audioDataSize, int audioBufferSize, int preload,
                                      int noSound)
{
    if (SNDSYS_inited() == 0) {
        noSound = 1;
    }
    MEM_fill(this, 0, sizeof(PspAvPlayer));
    Unknown18 = preload;
    Unknown1C = noSound;
    Unknown20 = 0;
    Unknown28 = 0;
    Unknown24 = 0;
    Unknown2C = 0;
    mCurrentFrame = 0;
    Unknown5C = 0;
    mDecoder = 0;
    Unknown00 = 0;
    Unknown70 = 0;
    mFrame = 0;
    Unknown0C = videoFile;
    Unknown10 = audioFile;
    if (!MemoryCallbacksSet(&rcmp_sys)) {
        func_003E62B0();
        return;
    }
    if (audioFile != 0) {
        Unknown14 = 1;
        Unknown04 = rcmp_sys.Alloc(D_00495218, videoBufferSize, 0, 0, rcmp_sys.Unknown8);
        Unknown08 = rcmp_sys.Alloc(D_00495230, audioBufferSize, 0, 0, rcmp_sys.Unknown8);
        Unknown30 = STREAM_create(2, 2, 1, Unknown04, videoBufferSize);
        Unknown34 = STREAM_create(2, 2, 1, Unknown08, audioBufferSize);
        STREAM_setpriority(Unknown34, 152, 52);
        STREAM_setpriority(Unknown30, 152, 52);
        STREAM_setfilter(Unknown30, 1, 0xFF, 77, 1);
        STREAM_setfilter(Unknown30, 2, 0, 0, -2);
        if (Unknown1C == 0) {
            STREAM_setfilter(Unknown34, 1, 0xFFFF, 17235, 1);
        } else {
            STREAM_setfilter(Unknown34, 1, 0xFFFF, 17235, -1);
        }
        STREAM_setfilter(Unknown34, 2, 0, 0, -2);
        int type = Unknown18;
        if (type == 1) {
            Unknown2C = ASYNCFILE_load(audioFile, rcmp_sys.Unknown8);
            Unknown24 = ASYNCFILE_load(videoFile, rcmp_sys.Unknown8);
        } else if (type == 0) {
            Unknown3C = STREAM_queuefile(Unknown34, audioFile, 0, 0);
            Unknown38 = STREAM_queuefile(Unknown30, videoFile, 0, 0);
        } else if (type == 2) {
            Unknown38 = STREAM_queuemem(Unknown30, (void*)Unknown0C, videoDataSize, 0);
            Unknown3C = STREAM_queuemem(Unknown34, (void*)Unknown10, audioDataSize, 0);
        }
    } else {
        Unknown14 = 0;
        Unknown04 = rcmp_sys.Alloc(D_00495218, videoBufferSize, 0, 0, rcmp_sys.Unknown8);
        Unknown08 = 0;
        Unknown30 = STREAM_create(2, 3, 2, Unknown04, videoBufferSize);
        Unknown34 = STREAM_taphandle(Unknown30, 2);
        STREAM_setpriority(Unknown34, 152, 52);
        STREAM_setpriority(Unknown30, 152, 52);
        STREAM_setfilter(Unknown30, 1, 0xFF, 77, 1);
        STREAM_setfilter(Unknown30, 3, 0, 0, -2);
        if (Unknown1C == 0) {
            STREAM_setfilter(Unknown30, 2, 0xFFFF, 17235, 2);
        } else {
            STREAM_setfilter(Unknown30, 2, 0xFFFF, 17235, -1);
        }
        int type = Unknown18;
        if (type == 1) {
            Unknown24 = ASYNCFILE_load(videoFile, rcmp_sys.Unknown8);
        } else if (type == 0) {
            Unknown38 = STREAM_queuefile(Unknown30, videoFile, 0, 0);
        } else if (type == 2) {
            Unknown38 = STREAM_queuemem(Unknown30, (void*)Unknown0C, videoDataSize, 0);
        }
    }
}
#endif
