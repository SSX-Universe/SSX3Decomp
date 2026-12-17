#include "common.h"
#include "movie/movieplayer.h"

INCLUDE_ASM("av/ps2/ps2avplayer", __Q24RCMP11Ps2AvPlayerPCciii);
#ifdef SKIP_ASM
RCMP::Ps2AvPlayer::Ps2AvPlayer(const char* videoFile, int videoBufferSize, int preload, int noSound)
{
    mStreamer = 0;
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
    mStreamer = 0;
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
    mStreamer = 0;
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
    mStreamer = 0;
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
    mLoadMode = preload;
    mSndMode = noSound;
    mVideoData = 0;
    mAudioData = 0;
    mVideoLoad = 0;
    mAudioLoad = 0;
    mCurFrame = 0;
    mMSTimer = 0;
    mDecoder = 0;
    mAudioPlayer = 0;
    mSubtitleArray = 0;
    mCurRCMPFrame = 0;
    mVideoFileName = videoFile;
    mAudioFileName = audioFile;
    if (!MemoryCallbacksSet(&rcmp_sys)) {
        DEBUG_break();
        return;
    }
    if (audioFile != 0) {
        mSndFromDifferentFile = 1;
        mVideoBuffer = rcmp_sys.Alloc(D_00495218, videoBufferSize, 0, 0, rcmp_sys.m_DefaultMemDir);
        mAudioBuffer = rcmp_sys.Alloc(D_00495230, audioBufferSize, 0, 0, rcmp_sys.m_DefaultMemDir);
        mVideoStream = STREAM_create(2, 2, 1, mVideoBuffer, videoBufferSize);
        mAudioStream = STREAM_create(2, 2, 1, mAudioBuffer, audioBufferSize);
        STREAM_setpriority(mAudioStream, 152, 52);
        STREAM_setpriority(mVideoStream, 152, 52);
        STREAM_setfilter(mVideoStream, 1, 0xFF, 77, 1);
        STREAM_setfilter(mVideoStream, 2, 0, 0, -2);
        if (mSndMode == 0) {
            STREAM_setfilter(mAudioStream, 1, 0xFFFF, 17235, 1);
        } else {
            STREAM_setfilter(mAudioStream, 1, 0xFFFF, 17235, -1);
        }
        STREAM_setfilter(mAudioStream, 2, 0, 0, -2);
        int type = mLoadMode;
        if (type == 1) {
            mAudioLoad = ASYNCFILE_load(audioFile, rcmp_sys.m_DefaultMemDir);
            mVideoLoad = ASYNCFILE_load(videoFile, rcmp_sys.m_DefaultMemDir);
        } else if (type == 0) {
            mAudioRequest = STREAM_queuefile(mAudioStream, audioFile, 0, 0);
            mVideoRequest = STREAM_queuefile(mVideoStream, videoFile, 0, 0);
        } else if (type == 2) {
            mVideoRequest = STREAM_queuemem(mVideoStream, (void*)mVideoFileName, videoDataSize, 0);
            mAudioRequest = STREAM_queuemem(mAudioStream, (void*)mAudioFileName, audioDataSize, 0);
        }
    } else {
        mSndFromDifferentFile = 0;
        mVideoBuffer = rcmp_sys.Alloc(D_00495218, videoBufferSize, 0, 0, rcmp_sys.m_DefaultMemDir);
        mAudioBuffer = 0;
        mVideoStream = STREAM_create(2, 3, 2, mVideoBuffer, videoBufferSize);
        mAudioStream = STREAM_taphandle(mVideoStream, 2);
        STREAM_setpriority(mAudioStream, 152, 52);
        STREAM_setpriority(mVideoStream, 152, 52);
        STREAM_setfilter(mVideoStream, 1, 0xFF, 77, 1);
        STREAM_setfilter(mVideoStream, 3, 0, 0, -2);
        if (mSndMode == 0) {
            STREAM_setfilter(mVideoStream, 2, 0xFFFF, 17235, 2);
        } else {
            STREAM_setfilter(mVideoStream, 2, 0xFFFF, 17235, -1);
        }
        int type = mLoadMode;
        if (type == 1) {
            mVideoLoad = ASYNCFILE_load(videoFile, rcmp_sys.m_DefaultMemDir);
        } else if (type == 0) {
            mVideoRequest = STREAM_queuefile(mVideoStream, videoFile, 0, 0);
        } else if (type == 2) {
            mVideoRequest = STREAM_queuemem(mVideoStream, (void*)mVideoFileName, videoDataSize, 0);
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
    if (mAudioPlayer) {
        DestroyAudio(mAudioPlayer, 3);
        mAudioPlayer = 0;
    }
    if (mMSTimer) {
        RCMP::rcmp_sys.Free(mMSTimer);
        mMSTimer = 0;
    }
    STREAM_destroy(mVideoStream);
    mVideoStream = 0;
    if (mSndFromDifferentFile) {
        STREAM_destroy(mAudioStream);
        mAudioStream = 0;
    }
    void* buffer20 = mVideoData;
    if (buffer20) {
        tRCMPMemCallbacks callbacks;
        callbacks.size = 0x20;
        RCMPGetFileSysOpts(&callbacks);
        callbacks.Free(buffer20);
        mVideoData = 0;
    }
    void* buffer28 = mAudioData;
    if (buffer28) {
        tRCMPMemCallbacks callbacks;
        callbacks.size = 0x20;
        RCMPGetFileSysOpts(&callbacks);
        callbacks.Free(buffer28);
        mAudioData = 0;
    }
    if (mVideoBuffer) {
        RCMP::rcmp_sys.Free(mVideoBuffer);
        mVideoBuffer = 0;
    }
    if (mAudioBuffer) {
        RCMP::rcmp_sys.Free(mAudioBuffer);
        mAudioBuffer = 0;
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
int StartAudio(void* audio); // descriptive name; releases the audio stream hold

INCLUDE_ASM("av/ps2/ps2avplayer", GetFirstFrame__Q24RCMP11Ps2AvPlayerUii);
#ifdef SKIP_ASM
// Queues the movie's data, builds the audio stream, the decoder and the timer, and returns the first frame.
RCMP::FRAME* RCMP::Ps2AvPlayer::GetFirstFrame(unsigned int flags, int timeout)
{
    STREAM_setpriority(mAudioStream, 0x97, 0x33);
    STREAM_setpriority(mVideoStream, 0x97, 0x33);
    if (mVideoLoad) {
        int size;
        ASYNCFILE_release(mVideoLoad, &mVideoData, &size);
        mVideoRequest = STREAM_queuemem(mVideoStream, mVideoData, size, 0);
    }
    if (mAudioLoad) {
        int size;
        ASYNCFILE_release(mAudioLoad, &mAudioData, &size);
        mAudioRequest = STREAM_queuemem(mAudioStream, mAudioData, size, 0);
    }
    if (!mSndFromDifferentFile) {
        mAudioRequest = mVideoRequest;
    }
    if (!mSndMode) {
        mAudioPlayer = CreateAudio(
            static_cast<Ps2AudioPlayer*>(rcmp_sys.Alloc(D_00495210, 0x14, 0, 0, rcmp_sys.m_DefaultMemDir)), mAudioStream, mAudioRequest);
        mTrackingAudio = mAudioPlayer->Stream >= 0;
    } else {
        mTrackingAudio = 0;
    }
    mDecoder = 0;
    if (MemoryCallbacksSet(&rcmp_sys)) {
        mStreamer = reinterpret_cast<int>(this);
        CODEC_IDATA idata(reinterpret_cast<STREAMER*>(&mStreamer), GetChunkCallback, ReleaseChunkCallback, flags);
        DECODER* decoder = static_cast<DECODER*>(rcmp_sys.Alloc(D_00495210, 0x1C, 0, 0, rcmp_sys.m_DefaultMemDir));
        mDecoder = ::new (static_cast<void*>(decoder)) DECODER(&idata);
    }
    mCurRCMPFrame = mDecoder->GetFrame(0);
    AV_MS_TIMER* timer = static_cast<AV_MS_TIMER*>(rcmp_sys.Alloc(D_00495210, 0x18, 0, 0, rcmp_sys.m_DefaultMemDir));
    timer->m_AccTime = 0;
    timer->m_OldTime = TIMER_gettick();
    timer->m_Speed = 0x1000;
    mMSTimer = timer;
    timer->Update();
    mRefMS = static_cast<unsigned int>(timer->m_AccTime * 1000) / TIMER_getfrequency();
    mVideoLatencyInMs = timeout;
    mOldAudioTime = 0;
    mFilteredError = 0;
    if (mAudioPlayer) {
        StartAudio(mAudioPlayer);
    }
    SetSpeed(0x1000);
    return mCurRCMPFrame;
}
#endif

#include "movie/movieplayer.h"

INCLUDE_ASM("av/ps2/ps2avplayer", GetFrame__Q24RCMP11Ps2AvPlayerf);
#ifdef SKIP_ASM
// Decodes the frame at the goal frame number and remembers it with the decoder's current frame number.
RCMP::FRAME* RCMP::Ps2AvPlayer::GetFrame(float frame)
{
    mGoalFrame = frame;
    mCurRCMPFrame = mDecoder->GetFrame(static_cast<unsigned int>(frame));
    mCurFrame = mDecoder->GetCurrentFrameNumber();
    return mCurRCMPFrame;
}
#endif

#include "av/cmn/avsubtitle.h"

INCLUDE_ASM("av/ps2/ps2avplayer", GetSubtitle__Q24RCMP11Ps2AvPlayer);
#ifdef SKIP_ASM
// The subtitle for the decoded frame, or for the goal frame before the first decode (PSP name).
RCMP::AV_SUBTITLE* RCMP::Ps2AvPlayer::GetSubtitle()
{
    if (mSubtitleArray != 0) {
        if (mCurRCMPFrame != 0) {
            return mSubtitleArray->FindSubtitle(mCurFrame);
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
    float goal = static_cast<float>(count + mVideoLatencyInMs) * 0.001f * scale;
    mGoalFrame = goal;
    float frame = static_cast<float>(mCurFrame);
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
    if (mAudioPlayer) {
        finished = static_cast<Ps2AudioPlayer*>(mAudioPlayer)->IsAudioFinished();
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
    if (mAudioPlayer != 0) {
        SetAudioPitch(mAudioPlayer, capped);
    }
    AV_MS_TIMER* timer = mMSTimer;
    unsigned int now = TIMER_gettick();
    if (timer->m_Speed == 0x1000) {
        timer->m_AccTime += static_cast<unsigned int>(now - timer->m_OldTime);
    } else {
        timer->m_AccTime += (static_cast<unsigned long>(timer->m_Speed) * (now - timer->m_OldTime)) >> 12;
    }
    timer->m_Speed = capped;
    timer->m_OldTime = now;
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
    if (mAudioPlayer) {
        result = SetAudioVolume(mAudioPlayer, volume);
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
    RCMP::AV_MS_TIMER* timer = mMSTimer;
    timer->Update();
    unsigned int elapsed = (unsigned int)(timer->m_AccTime * 1000) / TIMER_getfrequency();
    int result = elapsed - mRefMS;
    if (mTrackingAudio != 0) {
        SNDSYS_entercritical();
        SNDSTRM_status(static_cast<Ps2AudioPlayer*>(mAudioPlayer)->Stream, &stream);
        SNDSTRM_requeststatus(stream.currentrequest, &request);
        SNDSYS_leavecritical();
        int audioTime = request.currenttime - SNDPROFILE_outputlatency();
        if (mOldAudioTime < audioTime) {
            mOldAudioTime = audioTime;
            int drift = mFilteredError - mFilteredError / 8 + (audioTime - result);
            mFilteredError = drift;
            int magnitude = -drift;
            if (magnitude < drift) {
                magnitude = drift;
            }
            if (magnitude > 264) {
                mFilteredError = 0;
                mRefMS -= drift / 8;
                result = elapsed - mRefMS;
            }
        }
    }
    return result;
}
#endif

INCLUDE_RODATA("av/ps2/ps2avplayer", D_00495218);

INCLUDE_RODATA("av/ps2/ps2avplayer", D_00495230);

