#include "common.h"
#include "snd.h"
#include "stream.h"

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_startstream);
#ifdef SKIP_ASM
void SNDSTRMI_startstream(tUnknownSndStream* stream)
{
    unsigned int i;

    stream->Unknown04 =
        SNDPKTPLAY_start(stream->Unknown08, &stream->Unknown014, stream->Unknown01A + 0x2, &stream->Unknown0EC);
    for (i = 0; i < 1; i++) {
        if (stream->Unknown104[i].Unknown10 != 0) {
            func_003B8CC8(stream->Unknown04, &stream->Unknown104[i]);
        }
    }
    stream->Unknown10 = 1;
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_calcdatarate);
#ifdef SKIP_ASM
int SNDSTRMI_calcdatarate(tUnknownSndFormat* format)
{
    int channels = format->Unknown2;
    int bytes = 0;
    int codec = format->Unknown3;
    int rate = format->Unknown0;

    rate *= channels;
    if (codec == 5) {
        bytes = 0x92;
    } else if (codec == 0xA) {
        bytes = 0x88;
    } else if (codec == 4) {
        bytes = 0x33;
    } else if (codec == 0x16) {
        bytes = 0x66;
    } else if (codec == 8) {
        bytes = 0x200;
    } else if (codec == 0x10) {
        return channels << 3;
    } else if (codec == 0x17) {
        return channels << 3;
    }
    return (rate * bytes) >> 8;
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_destroyall);
#ifdef SKIP_ASM
int SNDSTRMI_destroyall()
{
    int i;

    for (i = 0; i < D_0050A8E8.sso.set.maxstreams; i++) {
        SNDSTRM_destroy(i);
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_getstreamptr__Fi);
#ifdef SKIP_ASM
tUnknownSndStream* SNDSTRMI_getstreamptr(int handle)
{
    if (handle >= D_0050A8E8.sso.set.maxstreams || handle < 0) {
        return 0;
    }
    return D_0050A0A0[handle];
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_removerequest);
#ifdef SKIP_ASM
void SNDSTRMI_removerequest(int request)
{
    tUnknownSndStream* stream = D_0050A0A0[request & 0xFF];
    tUnknownSndRequest* pRequest = SNDSTRMI_getrequestptr(request);

    func_003C6320(&stream->Unknown11C, pRequest);
    func_003C6288(stream->Unknown128, pRequest);
    if (stream->Unknown134 == pRequest) {
        stream->Unknown134 = 0;
    }
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_releasecallback);
#ifdef SKIP_ASM
void SNDSTRMI_releasecallback(void* frames)
{
    // The word before the frames points at their stream chunk, whose first byte holds the stream's handle.
    void* chunk = static_cast<void**>(frames)[-1];

    // const_cast: retail reads the handle without volatile here (it fills the delay slot).
    STREAM_release(const_cast<int&>(D_0050A0A0[*static_cast<unsigned char*>(chunk)]->Unknown00), chunk);
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_framescallback);

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_parseheader);

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_parsedata);

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_parsechunk);
#ifdef SKIP_ASM
int SNDSTRMI_parsechunk(int handle, void* chunk)
{
    tUnknownSndStream* stream = D_0050A0A0[handle];
    int type = *static_cast<int*>(chunk);

    if (type == 0x6C444353) { // "SCDl", a data chunk
        SNDSTRMI_parsedata(stream, chunk);
    } else if (type == 0x6C484353) { // "SCHl", a header chunk
        SNDSTRMI_parseheader(handle, chunk);
        return 0;
    } else {
        // const_cast: retail reads the handle without volatile here (it fills the delay slot).
        STREAM_release(const_cast<int&>(stream->Unknown00), chunk);
    }
    return 1;
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_isheld);

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_service);

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_numcreated);
#ifdef SKIP_ASM
int SNDSTRMI_numcreated()
{
    int count = 0;
    int i;

    for (i = 0; i < D_0050A8E8.sso.set.maxstreams; i++) {
        if (D_0050A0A0[i] != 0) {
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_create);

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_queue);

INCLUDE_ASM("snd/cmn/sst", SNDSTRM_create);
#ifdef SKIP_ASM
int SNDSTRM_create(SNDPLAYOPTS* opts, int requests, int priority, void* buffer, int size)
{
    return SNDSTRMI_create(opts, requests, priority, buffer, size, 0, 0);
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRM_destroy);
#ifdef SKIP_ASM
// 93.38%, see docs/problematic_functions.md.
int SNDSTRM_destroy(int handle)
{
    tUnknownSndStream* stream = SNDSTRMI_getstreamptr(handle);

    if (stream == 0) {
        return -8;
    }
    SNDSTRM_purge(handle);
    if (SNDSTRMI_numcreated() == 1) {
        iSNDserverremoveclient(SNDSTRMI_service);
        D_0050A8E8.streamrestore = 0;
    }
    SNDPKTPLAY_destroy(stream->Unknown08);
    char keepStream = stream->Unknown11;
    int realStream = stream->Unknown00;
    D_0050A0A0[handle] = 0;
    if (!keepStream) {
        STREAM_destroy(realStream);
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRM_queuefile);
#ifdef SKIP_ASM
int SNDSTRM_queuefile(int handle, int priority, const char* name, int offset)
{
    return SNDSTRMI_queue(handle, priority, name, offset, 0);
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRM_purge);
