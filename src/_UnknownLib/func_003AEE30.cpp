#include "common.h"
#include "movie/movieplayer.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003AEE30", func_003AEE30);
#ifdef SKIP_ASM
// The audio stream object func_003AED40 builds (name unknown).
struct tUnknown003AEE30 {
    char Unknown00[4];
    void* Unknown04; // freed through rcmp_sys
    char Unknown08[4];
    int Unknown0C;   // the SND stream
};

// Its destructor: destroys the SND stream and frees the buffer, then frees itself when bit 0 of the flags is set.
extern "C" void func_003AEE30(tUnknown003AEE30* self, int flags)
{
    if (self->Unknown04) {
        SNDSTRM_destroy(self->Unknown0C);
        RCMP::rcmp_sys.Free(self->Unknown04);
        self->Unknown04 = 0;
    }
    if (flags & 1) {
        RCMP::rcmp_sys.Free(self);
    }
}
#endif
