#include "common.h"
#include "movie/movieplayer.h"
#include "snd.h"

extern char D_00495250[]; // the "AV_audiobuff" allocation name
void func_003E62B0();     // debug break

// The audio stream object (size 0x14; name unknown, see func_003AEE30 for its destructor).
struct tUnknownMovieAudioObject {
    /* 0x00 */ float Volume;
    /* 0x04 */ void* Buffer;
    /* 0x08 */ char Unknown08[0x4];
    /* 0x0C */ int Stream;
    /* 0x10 */ int Request;
};

INCLUDE_ASM("_UnknownLib/func_003AED40", func_003AED40__FP24tUnknownMovieAudioObjectii);
#ifdef SKIP_ASM
// Builds the movie audio stream in mem: a tap stream on the given source with a buffer sized by SNDSTRM_overheadtap,
// with a request queued by the given id and the volume set to 1.0. Without the sound system only the debug break runs.
tUnknownMovieAudioObject* func_003AED40(tUnknownMovieAudioObject* self, int tap, int requestId)
{
    SNDPLAYOPTS options;
    if (SNDSYS_inited() != 0) {
        self->Buffer = 0;
        self->Request = -1;
        self->Stream = -1;
        SNDplaysetdef(&options);
        int size = SNDSTRM_overheadtap(1, 0x1E);
        void* mem = RCMP::rcmp_sys.Alloc(D_00495250, size, 0, 0, RCMP::rcmp_sys.Unknown8);
        self->Buffer = mem;
        self->Stream = SNDSTRM_createtap(tap, &options, 1, 0x1E, mem, size);
        self->Request = SNDSTRM_queuerequestid(self->Stream, -1, requestId);
        self->Volume = 1.0f;
        return self;
    }
    func_003E62B0();
    return self;
}
#endif
