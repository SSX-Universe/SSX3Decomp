#include "common.h"
#include "snd.h"
#include "stream.h"

INCLUDE_ASM("snd/cmn/sststat", SNDSTRM_status);
#ifdef SKIP_ASM
int SNDSTRM_status(int handle, SNDSTREAMSTATUS* status)
{
    status->timebuffered = 0;
    status->currentrequest = 0;
    status->outstandingrequests = 0;
    SNDSTREAMCHANNEL* stream = SNDSTRMI_getstreamptr(handle);
    if (stream == 0) {
        return -8;
    }
    status->outstandingrequests = stream->allocatedrequests.items;
    if (status->outstandingrequests != 0) {
        SNDSTREAMREQUEST* request = (SNDSTREAMREQUEST*)stream->allocatedrequests.phead;
        status->currentrequest = request->sndrequesthandle;
        if (stream->cursf.samplerate == 0) {
            return 0;
        }
        status->timebuffered =
            static_cast<unsigned int>(SNDPKTPLAY_framesoutstanding(stream->packetinstancehandle) * 1000) /
            stream->cursf.samplerate;
        if (status->timebuffered == 0) {
            request = SNDSTRMI_getrequestptr(status->currentrequest);
            if (request->avgdatarate == 0) {
                return 0;
            }
            // const_cast: a plain load, without the volatile on the handle, so it can sit in the delay slot
            unsigned int bytes = STREAM_gettable(const_cast<int&>(stream->streamhandle));
            if (bytes > 4000000) {
                bytes = 4000000;
            }
            status->timebuffered = bytes * 1000 / request->avgdatarate;
        }
    }
    return 0;
}
#endif
