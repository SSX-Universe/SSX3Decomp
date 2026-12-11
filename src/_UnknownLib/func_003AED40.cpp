#include "common.h"
#include "movie/movieplayer.h"
#include "snd.h"

extern char D_00495250[]; // the "AV_audiobuff" allocation name
void DEBUG_break();     // debug break

INCLUDE_ASM("_UnknownLib/func_003AED40", CreateAudio__FPQ24RCMP14Ps2AudioPlayerii);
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
        void* mem = RCMP::rcmp_sys.Alloc(D_00495250, size, 0, 0, RCMP::rcmp_sys.Unknown8);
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
