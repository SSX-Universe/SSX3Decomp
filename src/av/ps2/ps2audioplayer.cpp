#include "common.h"
#include "movie/movieplayer.h"
#include "snd.h"

#include "movie/movieplayer.h"
#include "snd.h"

extern char D_00495250[]; // the "AV_audiobuff" allocation name
void DEBUG_break();     // debug break

INCLUDE_ASM("av/ps2/ps2audioplayer", CreateAudio__FPQ24RCMP14Ps2AudioPlayerii);
#ifdef SKIP_ASM
// Builds the movie audio stream in mem: a tap stream on the given source with a buffer sized by SNDSTRM_overheadtap,
// with a request queued by the given id and the speed set to 1.0. Without the sound system only the debug break runs.
RCMP::Ps2AudioPlayer* CreateAudio(RCMP::Ps2AudioPlayer* self, int tap, int requestId)
{
    SNDPLAYOPTS options;
    if (SNDSYS_inited() != 0) {
        self->mSoundBuffer = 0;
        self->Request = -1;
        self->Stream = -1;
        SNDplaysetdef(&options);
        int size = SNDSTRM_overheadtap(1, 0x1E);
        void* mem = RCMP::rcmp_sys.Alloc(D_00495250, size, 0, 0, RCMP::rcmp_sys.m_DefaultMemDir);
        self->mSoundBuffer = mem;
        self->Stream = SNDSTRM_createtap(tap, &options, 1, 0x1E, mem, size);
        self->Request = SNDSTRM_queuerequestid(self->Stream, -1, requestId);
        self->mSpeed = 1.0f;
        return self;
    }
    DEBUG_break();
    return self;
}
#endif

#include "movie/movieplayer.h"
#include "snd.h"

INCLUDE_ASM("av/ps2/ps2audioplayer", DestroyAudio__FPQ24RCMP14Ps2AudioPlayeri);
#ifdef SKIP_ASM
// The audio player's destructor: destroys the SND stream and frees the buffer, then frees itself when bit 0 of the
// flags is set.
void DestroyAudio(RCMP::Ps2AudioPlayer* self, int flags)
{
    if (self->mSoundBuffer) {
        SNDSTRM_destroy(self->Stream);
        RCMP::rcmp_sys.Free(self->mSoundBuffer);
        self->mSoundBuffer = 0;
    }
    if (flags & 1) {
        RCMP::rcmp_sys.Free(self);
    }
}
#endif

#include "snd.h"

INCLUDE_ASM("av/ps2/ps2audioplayer", SetAudioPitch__FPvUi);
#ifdef SKIP_ASM
// Sets the movie's audio stream pitch multiplier (SNDSTRM_pitchmult under the sound critical section). The stream
// handle is at 0xC of the audio object; -1 (no stream) returns 0.
int SetAudioPitch(void* audio, unsigned int pitch)
{
    int* fields = (int*)audio;
    if (fields[0xC / 4] != -1) {
        SNDSYS_entercritical();
        int result = SNDSTRM_pitchmult(fields[0xC / 4], pitch);
        SNDSYS_leavecritical();
        return result;
    }
    return 0;
}
#endif

#include "snd.h"

INCLUDE_ASM("av/ps2/ps2audioplayer", func_003AEEF8__FPv);
#ifdef SKIP_ASM
// Releases the hold on the movie's audio stream (SNDSTRM_modifyhold with 0 under the sound critical section). The
// stream handle is at 0x10 of the audio object; -1 (no stream) returns 0.
int func_003AEEF8(void* audio)
{
    int* fields = (int*)audio;
    if (fields[0x10 / 4] != -1) {
        SNDSYS_entercritical();
        int result = SNDSTRM_modifyhold(fields[0x10 / 4], 0);
        SNDSYS_leavecritical();
        return result;
    }
    return 0;
}
#endif

#include "snd.h"

INCLUDE_ASM("av/ps2/ps2audioplayer", SetAudioVolume__FPvi);
#ifdef SKIP_ASM
// Sets the movie's audio stream volume (SNDSTRM_vol under the sound critical section). The stream handle is at 0xC of
// the audio object; -1 (no stream) returns 0.
int SetAudioVolume(void* audio, int volume)
{
    int* fields = (int*)audio;
    if (fields[0xC / 4] != -1) {
        SNDSYS_entercritical();
        int result = SNDSTRM_vol(fields[0xC / 4], volume);
        SNDSYS_leavecritical();
        return result;
    }
    return 0;
}
#endif

INCLUDE_ASM("av/ps2/ps2audioplayer", IsAudioFinished__Q24RCMP14Ps2AudioPlayer);
#ifdef SKIP_ASM
// Whether the stream's current request has no time left to play (0 if the status can't be read).
bool RCMP::Ps2AudioPlayer::IsAudioFinished()
{
    SNDREQUESTSTATUS request;
    SNDSTREAMSTATUS status;

    SNDSYS_entercritical();
    if (SNDSTRM_status(Stream, &status) >= 0 && SNDSTRM_requeststatus(status.currentrequest, &request) >= 0) {
        SNDSYS_leavecritical();
        return request.timetoend == 0;
    }
    SNDSYS_leavecritical();
    return false;
}
#endif

INCLUDE_RODATA("av/ps2/ps2audioplayer", D_00495250);

