#include "common.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/SNDSTRMI_getrequestptr", SNDSTRMI_getrequestptr__Fi);
#ifdef SKIP_ASM
// The request with this handle; the stream is the handle's low byte. Null when there is none.
tUnknownSndRequest* SNDSTRMI_getrequestptr(int handle)
{
    tUnknownSndStream* stream;
    tUnknownSndRequest* request;

    if (handle < 0) {
        return 0;
    }
    stream = SNDSTRMI_getstreamptr(handle & 0xFF);
    if (stream == 0) {
        return 0;
    }
    for (request = stream->Unknown11C; request != 0; request = request->next) {
        if (request->handle == handle) {
            break;
        }
    }
    return request;
}
#endif
