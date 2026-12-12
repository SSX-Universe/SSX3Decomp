#include "common.h"
#include "snd.h"
#include "stream.h"
#include <string.h>

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_startstream);
#ifdef SKIP_ASM
void SNDSTRMI_startstream(SNDSTREAMCHANNEL* stream)
{
    unsigned int i;

    stream->Unknown04 =
        SNDPKTPLAY_start(stream->Unknown08, &stream->Unknown014, &stream->Unknown01C, &stream->Unknown0EC);
    for (i = 0; i < 1; i++) {
        if (stream->Unknown104[i].Unknown10 != 0) {
            SNDCTRL_filteradd(stream->Unknown04, &stream->Unknown104[i]);
        }
    }
    stream->Unknown10 = 1;
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_calcdatarate);
#ifdef SKIP_ASM
int SNDSTRMI_calcdatarate(SNDSAMPLEFORMAT* format)
{
    int channels = format->channels;
    int bytes = 0;
    int codec = format->samplerep;
    int rate = format->samplerate;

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

    for (i = 0; i < sndgs.sso.set.maxstreams; i++) {
        SNDSTRM_destroy(i);
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_getstreamptr__Fi);
#ifdef SKIP_ASM
SNDSTREAMCHANNEL* SNDSTRMI_getstreamptr(int handle)
{
    if (handle >= sndgs.sso.set.maxstreams || handle < 0) {
        return 0;
    }
    return sndss[handle];
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_removerequest);
#ifdef SKIP_ASM
void SNDSTRMI_removerequest(int request)
{
    SNDSTREAMCHANNEL* stream = sndss[request & 0xFF];
    SNDSTREAMREQUEST* pRequest = SNDSTRMI_getrequestptr(request);

    SNDLINKI_remove((SNDLINKLIST*)&stream->Unknown11C, (SNDLINKNODE*)pRequest);
    SNDLINKI_push((SNDLINKLIST*)stream->Unknown128, (SNDLINKNODE*)pRequest);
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
    STREAM_release(const_cast<int&>(sndss[*static_cast<unsigned char*>(chunk)]->Unknown00), chunk);
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_framescallback);
#ifdef SKIP_ASM
void SNDSTRMI_framescallback(int channel, unsigned int frames, void* clientdata)
{
    SNDSTREAMCHANNEL* stream = static_cast<SNDSTREAMCHANNEL*>(clientdata);
    unsigned int extra = 0;
    int count = 0;

    // An endless loop with the exit at the end: a while or do loop is rotated, and retail keeps the give-up test at
    // the top.
    for (;;) {
        count++;
        SNDSTREAMREQUEST* request = stream->Unknown11C;
        if (count > 200) {
            SNDSTRMI_removerequest(request->handle);
            return;
        }
        if (request->Unknown1C < frames) {
            extra = frames - request->Unknown1C;
            frames -= extra;
        }
        request->Unknown14 += frames;
        request->Unknown1C -= frames;
        if (request->Unknown14 >= request->Unknown18) {
            SNDSTRMI_removerequest(request->handle);
        }
        if (extra) {
            frames = extra;
            extra = 0;
            continue;
        }
        break;
    }
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_parseheader);
#ifdef SKIP_ASM
// 96.37%: the head load and one store are scheduled differently; see docs/problematic_functions.md.
int SNDSTRMI_parseheader(int handle, void* chunk)
{
    SNDSTREAMCHANNEL* stream = sndss[handle];
    SNDSTREAMREQUEST* request;
    SNDSAMPLEDESC desc;
    SNDUSERDATACBINFO info;
    int i = 0;
    int j;

    SNDSTREAMREQUEST* current = stream->Unknown134;
    if (current) {
        stream->Unknown134 = current->next;
    } else {
        stream->Unknown134 = stream->Unknown11C;
    }
    request = stream->Unknown134;
    SNDI_patchtohdr(0, reinterpret_cast<TAGGEDPATCH*>(static_cast<char*>(chunk) + 8), &stream->Unknown018,
                    &stream->Unknown084, &desc, request->Unknown25);
    request->Unknown18 = desc.totalframes;
    request->Unknown24 = 0;
    while (stream->Unknown084.puserdata[i] != 0) {
        info.type = 3;
        info.pdata = stream->Unknown084.puserdata[i];
        info.size = stream->Unknown084.userdatasize[i];
        info.sndstrmrequest = request->handle;
        stream->Unknown084.puserdata[i] = 0;
        stream->Unknown084.userdatasize[i++] = 0;
        for (j = 0; j < sndgs.numuserdataclients; j++) {
            sndgs.userdataclient[j](&info);
        }
    }
    STREAM_release(const_cast<int&>(stream->Unknown00), chunk);
    request->Unknown10 = SNDSTRMI_calcdatarate(&stream->Unknown018);
    if (memcmp(&stream->Unknown014, &stream->Unknown018, sizeof(SNDSAMPLEFORMAT)) != 0
        || memcmp(&stream->Unknown01C, &stream->Unknown084, sizeof(SNDSAMPLEATTR)) != 0
        || stream->Unknown084.ptsdata[0]) {
        if (stream->Unknown014.samplerate) {
            stream->Unknown10 = 2;
            return 0;
        }
        stream->Unknown014 = stream->Unknown018;
        stream->Unknown01C = stream->Unknown084;
        stream->Unknown084.ptsdata[0] = 0;
    }
    if (stream->Unknown10 != 1) {
        SNDSTRMI_startstream(stream);
        stream->Unknown10 = 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_parsedata);
#ifdef SKIP_ASM
void SNDSTRMI_parsedata(SNDSTREAMCHANNEL* stream, void* chunk)
{
    SNDSTREAMREQUEST* request = stream->Unknown134;
    SNDPACKET packet;
    int* words = static_cast<int*>(chunk);

    if (request->Unknown25[0]) {
        int value = words[2];
        int result;
        char* out = reinterpret_cast<char*>(&result);
        char* in = reinterpret_cast<char*>(&value);
        out[0] = in[3];
        out[1] = in[2];
        out[2] = in[1];
        out[3] = in[0];
        packet.numframes = result;
    } else {
        packet.numframes = words[2];
    }
    int channels = stream->Unknown014.channels;
    int* offsets = &words[3];
    char* samples = reinterpret_cast<char*>(&offsets[channels]);
    for (int i = 0; i < channels; i++) {
        int offset = offsets[i];
        if (request->Unknown25[0]) {
            int value = offset;
            int result;
            char* out = reinterpret_cast<char*>(&result);
            char* in = reinterpret_cast<char*>(&value);
            out[0] = in[3];
            out[1] = in[2];
            out[2] = in[1];
            out[3] = in[0];
            offset = result;
        }
        packet.psamples[i] = samples + offset;
    }
    if (!packet.numframes) {
        STREAM_release(const_cast<int&>(stream->Unknown00), chunk);
        return;
    }
    // The word before the samples points at their chunk, whose first word becomes the request's handle.
    static_cast<void**>(packet.psamples[0])[-1] = chunk;
    words[0] = request->handle;
    request->Unknown1C += packet.numframes;
    packet.continuation = request->Unknown24;
    SNDPKTPLAY_submit(stream->Unknown08, &packet);
    request->Unknown24 = 1;
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_parsechunk);
#ifdef SKIP_ASM
int SNDSTRMI_parsechunk(int handle, void* chunk)
{
    SNDSTREAMCHANNEL* stream = sndss[handle];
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
#ifdef SKIP_ASM
int SNDSTRMI_isheld(SNDSTREAMCHANNEL* stream)
{
    SNDSTREAMREQUEST* request = stream->Unknown134;

    if (!request) {
        return 0;
    }
    if (!request->Unknown10) {
        return 0;
    }
    if (request->Unknown20 < 0) {
        return 1;
    }
    if (!request->Unknown20) {
        return 0;
    }
    // const_cast (here and below): retail reads the handle without volatile (it fills the delay slot).
    unsigned int bytes = STREAM_gettable(const_cast<int&>(stream->Unknown00));
    if (bytes > 4000000) {
        bytes = 4000000;
    }
    // Retail puts the "buffered enough" exit before the stream state tests.
    if (bytes * 1000 / request->Unknown10 >= static_cast<unsigned int>(request->Unknown20)) {
    ready:
        request->Unknown20 = 0;
        return 0;
    }
    if (STREAM_state(const_cast<int&>(stream->Unknown00)) == 2) {
        goto ready;
    }
    if (stream->Unknown130 > 0) {
        return 1;
    }
    if (STREAM_state(const_cast<int&>(stream->Unknown00)) == 0) {
        goto ready;
    }
    return 1;
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_service);
#ifdef SKIP_ASM
void SNDSTRMI_service()
{
    SNDSYS_entercritical();
    for (int i = 0; i < sndgs.sso.set.maxstreams; i++) {
        SNDSTREAMCHANNEL* stream = sndss[i];

        if (!stream || !stream->Unknown124) {
            continue;
        }
        if (stream->Unknown10 == 2) {
            if (SNDPKTPLAY_framesoutstanding(stream->Unknown08) > 0) {
                continue;
            }
            stream->Unknown014 = stream->Unknown018;
            stream->Unknown01C = stream->Unknown084;
            stream->Unknown084.ptsdata[0] = 0;
            SNDPKTPLAY_stop(stream->Unknown08);
            SNDSTRMI_startstream(stream);
        }
        if (!SNDSTRMI_isheld(stream)) {
            int space;
            if (stream->Unknown10 == 1) {
                space = SNDPKTPLAY_submitspace(stream->Unknown08);
                if (space <= 0) {
                    continue;
                }
            } else {
                space = 8;
            }
            int more = 0;
            do {
                space--;
                void* chunk = STREAM_get(const_cast<int&>(stream->Unknown00));
                if (chunk) {
                    more = SNDSTRMI_parsechunk(i, chunk);
                }
            } while (more && space > 0);
        }
    }
    SNDSYS_leavecritical();
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_numcreated);
#ifdef SKIP_ASM
int SNDSTRMI_numcreated()
{
    int count = 0;
    int i;

    for (i = 0; i < sndgs.sso.set.maxstreams; i++) {
        if (sndss[i] != 0) {
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_create);
#ifdef SKIP_ASM
// 94.7%: see docs/problematic_functions.md.
int SNDSTRMI_create(SNDPLAYOPTS* opts, int requests, int priority, void* buffer, int size, int arg5, int arg6)
{
    SNDSTREAMCHANNEL* stream;
    int i;
    int handle;
    int packetSize;
    SNDSTREAMREQUEST* node;
    char* packetMemory;
    char* mem;

    mem = static_cast<char*>(buffer);
    for (i = 0; i < sndgs.sso.set.maxstreams; i++) {
        if (!sndss[i]) {
            goto found;
        }
    }
    return -9;
found:

    // The buffer holds the stream, its request nodes, the packet player's memory and the realcore stream's.
    handle = i;
    stream = reinterpret_cast<SNDSTREAMCHANNEL*>(mem);
    memset(stream, 0, sizeof(SNDSTREAMCHANNEL));
    mem += sizeof(SNDSTREAMCHANNEL);
    node = reinterpret_cast<SNDSTREAMREQUEST*>(mem);
    mem += requests * sizeof(SNDSTREAMREQUEST);
    size -= sizeof(SNDSTREAMCHANNEL);
    size -= requests * sizeof(SNDSTREAMREQUEST);
    packetSize = SNDPKTPLAY_overhead(priority);
    packetMemory = mem;
    mem += packetSize;
    size -= packetSize;
    SNDLINKI_init((SNDLINKLIST*)&stream->Unknown11C);
    SNDLINKI_init((SNDLINKLIST*)stream->Unknown128);
    for (i = 0; i < requests; i++) {
        SNDLINKI_push((SNDLINKLIST*)stream->Unknown128, (SNDLINKNODE*)&node[i]);
    }
    stream->Unknown08 = SNDPKTPLAY_create(reinterpret_cast<void*>(reinterpret_cast<int>(SNDSTRMI_releasecallback)),
                                          reinterpret_cast<void*>(reinterpret_cast<int>(SNDSTRMI_framescallback)), stream, packetMemory,
                                          SNDPKTPLAY_overhead(priority));
    if (stream->Unknown08 < 0) {
        return stream->Unknown08;
    }
    if (arg6) {
        stream->Unknown00 = arg5;
        stream->Unknown11 = 1;
    } else {
        int realStream = STREAM_create(requests + 2, 1, 1, mem, size);
        if (!realStream) {
            SNDPKTPLAY_destroy(stream->Unknown08);
            return -9;
        }
        stream->Unknown00 = realStream;
        stream->Unknown11 = 0;
    }
    stream->Unknown0C = 0;
    stream->Unknown04 = -1;
    // The stream's settings from 0xEC on have SNDPLAYOPTS' layout.
    *reinterpret_cast<SNDPLAYOPTS*>(&stream->Unknown0EC) = *opts;
    if (!SNDSTRMI_numcreated()) {
        iSNDserveraddclient(SNDSTRMI_service);
        sndgs.streamrestore = SNDSTRMI_destroyall;
    }
    sndss[handle] = stream;
    if (!arg6) {
        SNDSTRM_setgreedylevel(handle, STREAM_buffersize(stream->Unknown00) / 3);
    }
    stream->Unknown084.ptsdata[0] = 0;
    SNDSTRM_purge(handle);
    return handle;
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_queue);
#ifdef SKIP_ASM
int SNDSTRMI_queue(int handle, int priority, const char* name, int offset, int flags)
{
    SNDSTREAMCHANNEL* stream = SNDSTRMI_getstreamptr(handle);

    if (!stream) {
        return -8;
    }
    if (!stream->Unknown130) {
        return -13;
    }
    if (flags == 0) {
        offset = STREAM_queuefile(const_cast<int&>(stream->Unknown00), name, offset, 0x6C454353); // up to the "SCEl" chunk
    } else if (flags == 1) {
        offset = STREAM_queuemem(const_cast<int&>(stream->Unknown00), const_cast<char*>(name), 0, 0x6C454353);
    }
    if (!offset) {
        return -1;
    }
    SNDSYS_entercritical();
    SNDSTREAMREQUEST* request = (SNDSTREAMREQUEST*)SNDLINKI_pop((SNDLINKLIST*)stream->Unknown128);
    memset(request, 0, sizeof(SNDSTREAMREQUEST));
    SNDLINKI_pushtail((SNDLINKLIST*)&stream->Unknown11C, (SNDLINKNODE*)request);
    request->Unknown08 = offset;
    stream->Unknown0C += 0x100;
    if (stream->Unknown0C < 0) {
        stream->Unknown0C = 0;
    }
    request->handle = stream->Unknown0C | handle;
    request->Unknown20 = priority;
    int result = request->handle;
    SNDSYS_leavecritical();
    return result;
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRM_create);
#ifdef SKIP_ASM
int SNDSTRM_create(SNDPLAYOPTS* opts, int requests, int priority, void* buffer, int size)
{
    return SNDSTRMI_create(opts, requests, priority, buffer, size, 0, 0);
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRM_destroy);
#ifdef SKIP_ASM
int SNDSTRM_destroy(int handle)
{
    SNDSTREAMCHANNEL* stream = SNDSTRMI_getstreamptr(handle);

    if (stream == 0) {
        return -8;
    }
    SNDSTRM_purge(handle);
    if (SNDSTRMI_numcreated() == 1) {
        iSNDserverremoveclient(SNDSTRMI_service);
        sndgs.streamrestore = 0;
    }
    SNDPKTPLAY_destroy(stream->Unknown08);
    int realStream = stream->Unknown00;
    signed char keepStream = static_cast<unsigned char>(stream->Unknown11);
    sndss[handle] = 0;
    if (keepStream == 0) {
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
#ifdef SKIP_ASM
int SNDSTRM_purge(int handle)
{
    SNDSYS_entercritical();
    SNDSTREAMCHANNEL* stream = SNDSTRMI_getstreamptr(handle);

    if (!stream) {
        SNDSYS_leavecritical();
        return -8;
    }
    if (stream->Unknown04 >= 0) {
        SNDPKTPLAY_stop(stream->Unknown08);
    }
    stream->Unknown04 = -1;
    if (!stream->Unknown11) {
        STREAM_kill(const_cast<int&>(stream->Unknown00));
    }
    if (stream->Unknown084.ptsdata[0]) {
        for (int i = 0; i < stream->Unknown018.channels; i++) {
            SNDMEMI_free(stream->Unknown084.ptsdata[i]);
        }
    }
    do {
        void* request = SNDLINKI_pop((SNDLINKLIST*)&stream->Unknown11C);
        if (!request) {
            break;
        }
        SNDLINKI_push((SNDLINKLIST*)stream->Unknown128, (SNDLINKNODE*)request);
    } while (1);
    stream->Unknown10 = 0;
    stream->Unknown134 = 0;
    memset(&stream->Unknown014, 0, 4);
    memset(&stream->Unknown018, 0, 4);
    memset(&stream->Unknown01C, 0, sizeof(SNDSAMPLEATTR));
    memset(&stream->Unknown084, 0, sizeof(SNDSAMPLEATTR));
    SNDSYS_leavecritical();
    return 0;
}
#endif
