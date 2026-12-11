#include "common.h"
#include "movie/movieplayer.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003AEE30", DestroyAudio__FPQ24RCMP14Ps2AudioPlayeri);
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
