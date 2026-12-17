#include "common.h"
#include "movie/movieplayer.h"

INCLUDE_ASM("av/ps2/ps2avplayer", __Q24RCMP11Ps2AvPlayerPCciii);
#ifdef SKIP_ASM
RCMP::Ps2AvPlayer::Ps2AvPlayer(const char* videoFile, int videoBufferSize, int preload, int noSound)
{
    Unknown60 = 0;
    Init(videoFile, 0, videoBufferSize, 0, 0, 0, preload, noSound);
}
#endif

#include "movie/movieplayer.h"

INCLUDE_ASM("av/ps2/ps2avplayer", __Q24RCMP11Ps2AvPlayerPCciT1iii);
#ifdef SKIP_ASM
// The constructor for a movie with its own audio file.
RCMP::Ps2AvPlayer::Ps2AvPlayer(const char* videoFile, int videoBufferSize, const char* audioFile, int audioBufferSize,
                               int preload, int noSound)
{
    Unknown60 = 0;
    Init(videoFile, 0, videoBufferSize, audioFile, 0, audioBufferSize, preload, noSound);
}
#endif

#include "movie/movieplayer.h"

INCLUDE_ASM("av/ps2/ps2avplayer", __Q24RCMP11Ps2AvPlayerPCciiT1iiii);
#ifdef SKIP_ASM
// The constructor that takes every argument of Init.
RCMP::Ps2AvPlayer::Ps2AvPlayer(const char* videoFile, int unknown1, int videoBufferSize, const char* audioFile,
                               int unknown2, int audioBufferSize, int preload, int noSound)
{
    Unknown60 = 0;
    Init(videoFile, unknown1, videoBufferSize, audioFile, unknown2, audioBufferSize, preload, noSound);
}
#endif

#include "movie/movieplayer.h"

INCLUDE_ASM("av/ps2/ps2avplayer", __Q24RCMP11Ps2AvPlayerPCciiT1iii);
#ifdef SKIP_ASM
// The same without the preload argument (it is 2).
RCMP::Ps2AvPlayer::Ps2AvPlayer(const char* videoFile, int unknown1, int videoBufferSize, const char* audioFile,
                               int unknown2, int audioBufferSize, int noSound)
{
    Unknown60 = 0;
    Init(videoFile, unknown1, videoBufferSize, audioFile, unknown2, audioBufferSize, 2, noSound);
}
#endif

#include "movie/movieplayer.h"
#include "asyncfile.h"
#include "realmem.h"
#include "snd.h"
#include "stream.h"

extern char D_00495218[]; // "AV_VideoStreamBuffer"
extern char D_00495230[]; // "AV_AudioStreamBuffer"
void DEBUG_break();     // debug break

static inline bool MemoryCallbacksSet(tRealMemFuncs* sys)
{
    return sys->Alloc && sys->Free;
}

INCLUDE_ASM("av/ps2/ps2avplayer", Init__Q24RCMP11Ps2AvPlayerPCciiT1iiii);
#ifdef SKIP_ASM
// Clears the player, allocates its stream buffers and queues its sources. With an audio file the video and the audio
// each get a stream; without one there is a single interleaved stream.
void RCMP::Ps2AvPlayer::Init(const char* videoFile, int videoDataSize, int videoBufferSize,
                                      const char* audioFile, int audioDataSize, int audioBufferSize, int preload,
                                      int noSound)
{
    if (SNDSYS_inited() == 0) {
        noSound = 1;
    }
    MEM_fill(this, 0, sizeof(Ps2AvPlayer));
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
    mSubtitleArray = 0;
    mFrame = 0;
    Unknown0C = videoFile;
    Unknown10 = audioFile;
    if (!MemoryCallbacksSet(&rcmp_sys)) {
        DEBUG_break();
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

#include "av/cmn/avsubtitle.h"

INCLUDE_ASM("av/ps2/ps2avplayer", SetSubtitle__Q24RCMP11Ps2AvPlayerPQ24RCMP17AV_SUBTITLE_ARRAY);
#ifdef SKIP_ASM
void RCMP::Ps2AvPlayer::SetSubtitle(AV_SUBTITLE_ARRAY* SubtitleArray)
{
    mSubtitleArray = SubtitleArray;
}
#endif

#include "movie/movieplayer.h"
#include "stream.h"

#include "filesys.h"

// The options block as RCMP fills it in: the first 0x20 bytes of FILESYSOPTS (size = 0x20; the library predates the
// later 0x24-byte block, and a 0x24-byte local grows the destructor's frame).
struct tRCMPMemCallbacks {
    /* 0x00 */ int size;
    /* 0x04 */ void* Unknown4;
    /* 0x08 */ void (*Free)(void* ptr);
    /* 0x0C */ char Unknown0C[0x14];
};

// RCMP calls FILESYS_getopts as if it returned nothing: through an int-returning call the callback is loaded into
// another register (v1 instead of v0).
static inline void RCMPGetFileSysOpts(tRCMPMemCallbacks* callbacks)
{
    reinterpret_cast<void (*)(tRCMPMemCallbacks*)>(FILESYS_getopts)(callbacks);
}

INCLUDE_ASM("av/ps2/ps2avplayer", _$_Q24RCMP11Ps2AvPlayer);
#ifdef SKIP_ASM
RCMP::Ps2AvPlayer::~Ps2AvPlayer()
{
    if (mDecoder) {
        delete mDecoder;
        mDecoder = 0;
    }
    if (Unknown00) {
        DestroyAudio(Unknown00, 3);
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
        tRCMPMemCallbacks callbacks;
        callbacks.size = 0x20;
        RCMPGetFileSysOpts(&callbacks);
        callbacks.Free(buffer20);
        Unknown20 = 0;
    }
    void* buffer28 = Unknown28;
    if (buffer28) {
        tRCMPMemCallbacks callbacks;
        callbacks.size = 0x20;
        RCMPGetFileSysOpts(&callbacks);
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

#include "movie/movieplayer.h"
#include "asyncfile.h"
#include "realtimer.h"
#include "stream.h"

inline void* operator new(unsigned int, void* ptr) { return ptr; }
extern const char D_00495210[]; // the empty allocation name
void GetChunkCallback(RCMP::DECODER* decoder, RCMP::STREAMER* streamer, RCMP::CHUNK** chunk);
void ReleaseChunkCallback(RCMP::DECODER* decoder, RCMP::STREAMER* streamer, RCMP::CHUNK* chunk);
int func_003AEEF8(void* audio); // releases the audio stream hold

INCLUDE_ASM("av/ps2/ps2avplayer", GetFirstFrame__Q24RCMP11Ps2AvPlayerUii);
#ifdef SKIP_ASM
// Queues the movie's data, builds the audio stream, the decoder and the timer, and returns the first frame.
RCMP::FRAME* RCMP::Ps2AvPlayer::GetFirstFrame(unsigned int flags, int timeout)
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
            static_cast<Ps2AudioPlayer*>(rcmp_sys.Alloc(D_00495210, 0x14, 0, 0, rcmp_sys.Unknown8)), Unknown34, Unknown3C);
        Unknown54 = Unknown00->Stream >= 0;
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

#include "movie/movieplayer.h"

INCLUDE_ASM("av/ps2/ps2avplayer", GetFrame__Q24RCMP11Ps2AvPlayerf);
#ifdef SKIP_ASM
// Decodes the frame at the goal frame number and remembers it with the decoder's current frame number.
RCMP::FRAME* RCMP::Ps2AvPlayer::GetFrame(float frame)
{
    mGoalFrame = frame;
    mFrame = mDecoder->GetFrame(static_cast<unsigned int>(frame));
    mCurrentFrame = mDecoder->GetCurrentFrameNumber();
    return mFrame;
}
#endif

#include "av/cmn/avsubtitle.h"

INCLUDE_ASM("av/ps2/ps2avplayer", GetSubtitle__Q24RCMP11Ps2AvPlayer);
#ifdef SKIP_ASM
// The subtitle for the decoded frame, or for the goal frame before the first decode (PSP name).
RCMP::AV_SUBTITLE* RCMP::Ps2AvPlayer::GetSubtitle()
{
    if (mSubtitleArray != 0) {
        if (mFrame != 0) {
            return mSubtitleArray->FindSubtitle(mCurrentFrame);
        } else {
            return mSubtitleArray->FindSubtitle((unsigned int)mGoalFrame);
        }
    }
    return 0;
}
#endif

#include "movie/movieplayer.h"

// The decoder's frame rate scale is GetFrameRate (declared in movie/movieplayer.h).

INCLUDE_ASM("av/ps2/ps2avplayer", IsTimeForDecode__Q24RCMP11Ps2AvPlayer);
#ifdef SKIP_ASM
// Works out the frame the movie should be showing now (mGoalFrame) and says whether that is a whole frame past the one
// shown.
bool RCMP::Ps2AvPlayer::IsTimeForDecode()
{
    unsigned int count = SyncedAudioTime();
    float scale = GetFrameRate(mDecoder);
    float goal = static_cast<float>(count + Unknown40) * 0.001f * scale;
    mGoalFrame = goal;
    float frame = static_cast<float>(mCurrentFrame);
    if (mGoalFrame < frame + 1.0f) {
        return false;
    }
    return true;
}
#endif

#include "movie/movieplayer.h"

// Whether the audio stream has finished (EA movie library); a movie without audio counts as finished.
INCLUDE_ASM("av/ps2/ps2avplayer", IsAudioFinished__Q24RCMP11Ps2AvPlayer);
#ifdef SKIP_ASM
bool RCMP::Ps2AvPlayer::IsAudioFinished()
{
    bool finished = true;
    if (Unknown00) {
        finished = static_cast<Ps2AudioPlayer*>(Unknown00)->IsAudioFinished();
    }
    return finished;
}
#endif

#include "movie/movieplayer.h"
#include "realtimer.h"

// Unnamed (src/av/ps2/ps2audioplayer): sets the audio stream's speed (PSP PspAudioPlayer::SetSpeed).
void SetAudioPitch(void* audio, unsigned int speed);

INCLUDE_ASM("av/ps2/ps2avplayer", SetSpeed__Q24RCMP11Ps2AvPlayerUi);
#ifdef SKIP_ASM
// Caps the speed at 0x4000, hands it to the audio stream and the clock (retail has AV_MS_TIMER::Update inline here, but
// it is a call in GetFirstFrame, so it can't be an inline in the header; it is expanded by hand instead; the
// out-of-line copy is in ai/dangerman).
int RCMP::Ps2AvPlayer::SetSpeed(unsigned int speed)
{
    unsigned int capped;
    if (speed > 0x4000) {
        capped = 0x4000;
    } else {
        capped = speed;
    }
    if (Unknown00 != 0) {
        SetAudioPitch(Unknown00, capped);
    }
    AV_MS_TIMER* timer = Unknown5C;
    unsigned int now = TIMER_gettick();
    if (timer->Unknown10 == 0x1000) {
        timer->Unknown8 += static_cast<unsigned int>(now - timer->Unknown0);
    } else {
        timer->Unknown8 += (static_cast<unsigned long>(timer->Unknown10) * (now - timer->Unknown0)) >> 12;
    }
    timer->Unknown10 = capped;
    timer->Unknown0 = now;
    return 0;
}
#endif

#include "movie/movieplayer.h"

INCLUDE_ASM("av/ps2/ps2avplayer", Pause__Q24RCMP11Ps2AvPlayer);
#ifdef SKIP_ASM
int RCMP::Ps2AvPlayer::Pause()
{
    return SetSpeed(0);
}
#endif

#include "movie/movieplayer.h"

INCLUDE_ASM("av/ps2/ps2avplayer", UnPause__Q24RCMP11Ps2AvPlayer);
#ifdef SKIP_ASM
int RCMP::Ps2AvPlayer::UnPause()
{
    return SetSpeed(0x1000);
}
#endif

#include "movie/movieplayer.h"

// Sets the audio stream's volume (SNDSTRM_vol under the sound critical section); 0 for a movie without audio.
int SetAudioVolume(void* audio, int volume);

INCLUDE_ASM("av/ps2/ps2avplayer", SetVolume__Q24RCMP11Ps2AvPlayeri);
#ifdef SKIP_ASM
int RCMP::Ps2AvPlayer::SetVolume(int volume)
{
    int result = 0;
    if (Unknown00) {
        result = SetAudioVolume(Unknown00, volume);
    }
    return result;
}
#endif

#include "movie/movieplayer.h"
#include "snd.h"
#include "realtimer.h"

INCLUDE_ASM("av/ps2/ps2avplayer", SyncedAudioTime__Q24RCMP11Ps2AvPlayer);
#ifdef SKIP_ASM
// The playback time of the movie in ms, kept in step with the audio: it
// is the timer's elapsed time less the start time. When the audio stream is ahead of the last position seen, the
// difference feeds a filtered drift; once that passes 264 the start time moves by an eighth of it.
unsigned int RCMP::Ps2AvPlayer::SyncedAudioTime()
{
    SNDREQUESTSTATUS request;
    SNDSTREAMSTATUS stream;
    RCMP::AV_MS_TIMER* timer = Unknown5C;
    timer->Update();
    unsigned int elapsed = (unsigned int)(timer->Unknown8 * 1000) / TIMER_getfrequency();
    int result = elapsed - Unknown4C;
    if (Unknown54 != 0) {
        SNDSYS_entercritical();
        SNDSTRM_status(static_cast<Ps2AudioPlayer*>(Unknown00)->Stream, &stream);
        SNDSTRM_requeststatus(stream.currentrequest, &request);
        SNDSYS_leavecritical();
        int audioTime = request.currenttime - SNDPROFILE_outputlatency();
        if (Unknown50 < audioTime) {
            Unknown50 = audioTime;
            int drift = Unknown58 - Unknown58 / 8 + (audioTime - result);
            Unknown58 = drift;
            int magnitude = -drift;
            if (magnitude < drift) {
                magnitude = drift;
            }
            if (magnitude > 264) {
                Unknown58 = 0;
                Unknown4C -= drift / 8;
                result = elapsed - Unknown4C;
            }
        }
    }
    return result;
}
#endif

INCLUDE_RODATA("av/ps2/ps2avplayer", D_00495218);

INCLUDE_RODATA("av/ps2/ps2avplayer", D_00495230);

