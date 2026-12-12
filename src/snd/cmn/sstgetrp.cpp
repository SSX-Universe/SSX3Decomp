#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/sstgetrp", SNDSTRMI_getrequestptr__Fi);
#ifdef SKIP_ASM
// The request with this handle; the stream is the handle's low byte. Null when there is none.
SNDSTREAMREQUEST* SNDSTRMI_getrequestptr(int handle)
{
    SNDSTREAMCHANNEL* stream;
    SNDSTREAMREQUEST* request;
    SNDLINKNODE* node;

    if (handle < 0) {
        return 0;
    }
    stream = SNDSTRMI_getstreamptr(handle & 0xFF);
    if (stream == 0) {
        return 0;
    }
    // The requests are walked as plain list nodes: a request's own next pointer is volatile.
    for (node = reinterpret_cast<SNDLINKNODE*>(stream->Unknown11C); node != 0; node = node->pnext) {
        request = reinterpret_cast<SNDSTREAMREQUEST*>(node);
        if (request->handle == handle) {
            break;
        }
    }
    return reinterpret_cast<SNDSTREAMREQUEST*>(node);
}
#endif
