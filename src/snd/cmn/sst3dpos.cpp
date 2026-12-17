#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/sst3dpos", SNDSTRM_setazimuth);
#ifdef SKIP_ASM
// Places a stream in 3D: keeps the azimuth and elevation and passes them on to its voice.
int SNDSTRM_setazimuth(int handle, int azimuth, int elevation)
{
    SNDSTREAMCHANNEL* stream = SNDSTRMI_getstreamptr(handle);
    if (stream == 0) {
        return -8;
    }
    stream->po.azimuth = azimuth;
    stream->po.elevation = elevation;
    SND3dpos(stream->shandle, azimuth, elevation);
    return 0;
}
#endif
