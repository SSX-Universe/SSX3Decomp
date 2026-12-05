#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/sst3dpos", SNDSTRM_setazimuth);
#ifdef SKIP_ASM
// Places a stream in 3D: keeps the azimuth and elevation and passes them on to its voice.
// 76.36%: same instructions, retail uses beql for the bad-handle test; see docs/problematic_functions.md.
int SNDSTRM_setazimuth(int handle, int azimuth, int elevation)
{
    tUnknownSndStream* stream = SNDSTRMI_getstreamptr(handle);
    if (stream == 0) {
        return -8;
    }
    stream->Unknown0F4 = azimuth;
    stream->Unknown0F6 = elevation;
    SND3dpos(stream->Unknown04, azimuth, elevation);
    return 0;
}
#endif
