#include "common.h"
#include "snd.h"
#include "stream.h"

INCLUDE_ASM("snd/cmn/sststat", SNDSTRM_status);
#ifdef SKIP_ASM
int SNDSTRM_status(int handle, tUnknownStreamStatus* status)
{
    status->Unknown8 = 0;
    status->CurrentRequest = 0;
    status->Unknown0 = 0;
    tUnknownSndStream* stream = SNDSTRMI_getstreamptr(handle);
    if (stream == 0) {
        return -8;
    }
    status->Unknown0 = stream->Unknown124;
    if (status->Unknown0 != 0) {
        tUnknownSndRequest* request = stream->Unknown11C;
        status->CurrentRequest = request->handle;
        if (stream->Unknown014.samplerate == 0) {
            return 0;
        }
        status->Unknown8 =
            static_cast<unsigned int>(SNDPKTPLAY_framesoutstanding(stream->Unknown08) * 1000) /
            stream->Unknown014.samplerate;
        if (status->Unknown8 == 0) {
            request = SNDSTRMI_getrequestptr(status->CurrentRequest);
            if (request->Unknown10 == 0) {
                return 0;
            }
            // const_cast: a plain load, without the volatile on the handle, so it can sit in the delay slot
            unsigned int bytes = STREAM_gettable(const_cast<int&>(stream->Unknown00));
            if (bytes > 4000000) {
                bytes = 4000000;
            }
            status->Unknown8 = bytes * 1000 / request->Unknown10;
        }
    }
    return 0;
}
#endif
