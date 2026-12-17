#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/sstgetrp", SNDSTRMI_getrequestptr__Fi);
#ifdef SKIP_ASM
// The request with this handle; the stream is the handle's low byte. Null when there is none.
SNDSTREAMREQUEST* SNDSTRMI_getrequestptr(int sndrequesthandle)
{
    SNDSTREAMCHANNEL* stream;
    SNDSTREAMREQUEST* request;
    SNDLINKNODE* node;

    if (sndrequesthandle < 0) {
        return 0;
    }
    stream = SNDSTRMI_getstreamptr(sndrequesthandle & 0xFF);
    if (stream == 0) {
        return 0;
    }
    // The requests are walked as plain list nodes: a request's own next pointer is volatile.
    for (node = stream->allocatedrequests.phead; node != 0; node = node->pnext) {
        request = reinterpret_cast<SNDSTREAMREQUEST*>(node);
        if (request->sndrequesthandle == sndrequesthandle) {
            break;
        }
    }
    return reinterpret_cast<SNDSTREAMREQUEST*>(node);
}
#endif
