#include "common.h"
#include "snd.h"
#include "stream.h"
#include <string.h>

// The stream table, indexed by handle (PSP name; 32 entries in retail's .bss).
SNDSTREAMCHANNEL* sndss[32];

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_startstream);
#ifdef SKIP_ASM
void SNDSTRMI_startstream(SNDSTREAMCHANNEL* stream)
{
    unsigned int i;

    stream->shandle =
        SNDPKTPLAY_start(stream->packetinstancehandle, &stream->cursf, &stream->cursa, &stream->po);
    for (i = 0; i < 1; i++) {
        if (stream->filter[i].filter != 0) {
            SNDCTRL_filteradd(stream->shandle, &stream->filter[i]);
        }
    }
    stream->state = 1;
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
SNDSTREAMCHANNEL* SNDSTRMI_getstreamptr(int sndstreamhandle)
{
    if (sndstreamhandle >= sndgs.sso.set.maxstreams || sndstreamhandle < 0) {
        return 0;
    }
    return sndss[sndstreamhandle];
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_removerequest);
#ifdef SKIP_ASM
void SNDSTRMI_removerequest(int request)
{
    SNDSTREAMCHANNEL* stream = sndss[request & 0xFF];
    SNDSTREAMREQUEST* pRequest = SNDSTRMI_getrequestptr(request);

    SNDLINKI_remove(&stream->allocatedrequests, (SNDLINKNODE*)pRequest);
    SNDLINKI_push(&stream->freerequests, (SNDLINKNODE*)pRequest);
    if (stream->parsingrequest == pRequest) {
        stream->parsingrequest = 0;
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
    STREAM_release(const_cast<int&>(sndss[*static_cast<unsigned char*>(chunk)]->streamhandle), chunk);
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
        SNDSTREAMREQUEST* request = (SNDSTREAMREQUEST*)stream->allocatedrequests.phead;
        if (count > 200) {
            SNDSTRMI_removerequest(request->sndrequesthandle);
            return;
        }
        if (request->outstandingframes < frames) {
            extra = frames - request->outstandingframes;
            frames -= extra;
        }
        request->currentframe += frames;
        request->outstandingframes -= frames;
        if (request->currentframe >= request->totalframes) {
            SNDSTRMI_removerequest(request->sndrequesthandle);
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

    SNDSTREAMREQUEST* current = stream->parsingrequest;
    if (!current) {
        stream->parsingrequest = (SNDSTREAMREQUEST*)stream->allocatedrequests.phead;
    } else {
        stream->parsingrequest = (SNDSTREAMREQUEST*)current->node.pnext;
    }
    request = stream->parsingrequest;
    SNDI_patchtohdr(0, reinterpret_cast<TAGGEDPATCH*>(static_cast<char*>(chunk) + 8), &stream->newsf,
                    &stream->newsa, &desc, &request->isgeneric);
    request->totalframes = desc.totalframes;
    request->continuation = 0;
    while (stream->newsa.puserdata[i] != 0) {
        info.type = 3;
        info.pdata = stream->newsa.puserdata[i];
        info.size = stream->newsa.userdatasize[i];
        info.sndstrmrequest = request->sndrequesthandle;
        stream->newsa.puserdata[i] = 0;
        stream->newsa.userdatasize[i++] = 0;
        for (j = 0; j < sndgs.numuserdataclients; j++) {
            sndgs.userdataclient[j](&info);
        }
    }
    STREAM_release(const_cast<int&>(stream->streamhandle), chunk);
    request->avgdatarate = SNDSTRMI_calcdatarate(&stream->newsf);
    if (memcmp(&stream->cursf, &stream->newsf, sizeof(SNDSAMPLEFORMAT)) != 0
        || memcmp(&stream->cursa, &stream->newsa, sizeof(SNDSAMPLEATTR)) != 0
        || stream->newsa.ptsdata[0]) {
        if (stream->cursf.samplerate) {
            stream->state = 2;
            return 0;
        }
        stream->cursf = stream->newsf;
        stream->cursa = stream->newsa;
        stream->newsa.ptsdata[0] = 0;
    }
    if (stream->state != 1) {
        SNDSTRMI_startstream(stream);
        stream->state = 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_parsedata);
#ifdef SKIP_ASM
// One pointer local walks the sample offsets and then marks the chunk header (a second value of the same
// variable; separate locals leave the frame mask and the header pointer in other registers).
void SNDSTRMI_parsedata(SNDSTREAMCHANNEL* stream, void* chunk)
{
    SNDSTREAMREQUEST* request = stream->parsingrequest;
    SNDPACKET packet;
    int* words = static_cast<int*>(chunk);
    int result;

    if (request->isgeneric) {
        int value = words[2];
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
    int channels = stream->cursf.channels;
    int* p = &words[3];
    char* samples = reinterpret_cast<char*>(&p[channels]);
    for (int i = 0; i < channels; i++) {
        if (request->isgeneric) {
            int value = p[i];
            char* out = reinterpret_cast<char*>(&result);
            char* in = reinterpret_cast<char*>(&value);
            out[0] = in[3];
            out[1] = in[2];
            out[2] = in[1];
            out[3] = in[0];
            packet.psamples[i] = samples + result;
        } else {
            packet.psamples[i] = samples + p[i];
        }
    }
    if (!packet.numframes) {
        STREAM_release(const_cast<int&>(stream->streamhandle), chunk);
        return;
    }
    // The word before the samples points at their chunk, whose first word becomes the request's handle.
    p = static_cast<int*>(packet.psamples[0]);
    p[-1] = reinterpret_cast<int>(chunk);
    words[0] = request->sndrequesthandle;
    request->outstandingframes += packet.numframes;
    packet.continuation = request->continuation;
    SNDPKTPLAY_submit(stream->packetinstancehandle, &packet);
    request->continuation = 1;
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
        STREAM_release(const_cast<int&>(stream->streamhandle), chunk);
    }
    return 1;
}
#endif

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_isheld);
#ifdef SKIP_ASM
int SNDSTRMI_isheld(SNDSTREAMCHANNEL* stream)
{
    SNDSTREAMREQUEST* request = stream->parsingrequest;

    if (!request) {
        return 0;
    }
    if (!request->avgdatarate) {
        return 0;
    }
    if (request->holdtime < 0) {
        return 1;
    }
    if (!request->holdtime) {
        return 0;
    }
    // const_cast (here and below): retail reads the handle without volatile (it fills the delay slot).
    unsigned int bytes = STREAM_gettable(const_cast<int&>(stream->streamhandle));
    if (bytes > 4000000) {
        bytes = 4000000;
    }
    // Retail puts the "buffered enough" exit before the stream state tests.
    if (bytes * 1000 / request->avgdatarate >= static_cast<unsigned int>(request->holdtime)) {
    ready:
        request->holdtime = 0;
        return 0;
    }
    if (STREAM_state(const_cast<int&>(stream->streamhandle)) == 2) {
        goto ready;
    }
    if (stream->freerequests.items > 0) {
        return 1;
    }
    if (STREAM_state(const_cast<int&>(stream->streamhandle)) == 0) {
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

        if (!stream || !stream->allocatedrequests.items) {
            continue;
        }
        if (stream->state == 2) {
            if (SNDPKTPLAY_framesoutstanding(stream->packetinstancehandle) > 0) {
                continue;
            }
            stream->cursf = stream->newsf;
            stream->cursa = stream->newsa;
            stream->newsa.ptsdata[0] = 0;
            SNDPKTPLAY_stop(stream->packetinstancehandle);
            SNDSTRMI_startstream(stream);
        }
        if (!SNDSTRMI_isheld(stream)) {
            int space;
            if (stream->state == 1) {
                space = SNDPKTPLAY_submitspace(stream->packetinstancehandle);
                if (space <= 0) {
                    continue;
                }
            } else {
                space = 8;
            }
            int more = 0;
            do {
                space--;
                void* chunk = STREAM_get(const_cast<int&>(stream->streamhandle));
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
int SNDSTRMI_create(SNDPLAYOPTS* opts, int requests, int priority, void* buffer, int size, int arg5, int arg6)
{
    SNDSTREAMCHANNEL* stream;
    int i;
    int handle;
    int packetSize;
    SNDSTREAMREQUEST* node;
    char* packetMemory;

    for (i = 0; i < sndgs.sso.set.maxstreams; i++) {
        if (!sndss[i]) {
            goto found;
        }
    }
    return -9;
found:

    // The buffer holds the stream, its request nodes, the packet player's memory and the realcore stream's.
    handle = i;
    stream = static_cast<SNDSTREAMCHANNEL*>(buffer);
    memset(stream, 0, sizeof(SNDSTREAMCHANNEL));
    buffer = stream + 1;
    node = static_cast<SNDSTREAMREQUEST*>(buffer);
    buffer = static_cast<char*>(buffer) + requests * sizeof(SNDSTREAMREQUEST);
    size -= sizeof(SNDSTREAMCHANNEL);
    size -= requests * sizeof(SNDSTREAMREQUEST);
    packetSize = SNDPKTPLAY_overhead(priority);
    packetMemory = static_cast<char*>(buffer);
    buffer = static_cast<char*>(buffer) + packetSize;
    size -= packetSize;
    SNDLINKI_init(&stream->allocatedrequests);
    SNDLINKI_init(&stream->freerequests);
    for (i = 0; i < requests; i++) {
        SNDLINKI_push(&stream->freerequests, (SNDLINKNODE*)&node[i]);
    }
    stream->packetinstancehandle = SNDPKTPLAY_create(reinterpret_cast<void*>(reinterpret_cast<int>(SNDSTRMI_releasecallback)),
                                          reinterpret_cast<void*>(reinterpret_cast<int>(SNDSTRMI_framescallback)), stream, packetMemory,
                                          SNDPKTPLAY_overhead(priority));
    if (stream->packetinstancehandle < 0) {
        return stream->packetinstancehandle;
    }
    if (arg6) {
        stream->streamhandle = arg5;
        stream->fromtap = 1;
    } else {
        int realStream = STREAM_create(requests + 2, 1, 1, buffer, size);
        if (!realStream) {
            SNDPKTPLAY_destroy(stream->packetinstancehandle);
            return -9;
        }
        stream->streamhandle = realStream;
        stream->fromtap = 0;
    }
    stream->lastsndrequesthandle = 0;
    stream->shandle = -1;
    // The stream's settings from 0xEC on have SNDPLAYOPTS' layout.
    stream->po = *opts;
    if (!SNDSTRMI_numcreated()) {
        iSNDserveraddclient(SNDSTRMI_service);
        sndgs.streamrestore = SNDSTRMI_destroyall;
    }
    sndss[handle] = stream;
    if (!arg6) {
        SNDSTRM_setgreedylevel(handle, STREAM_buffersize(stream->streamhandle) / 3);
    }
    stream->newsa.ptsdata[0] = 0;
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
    if (!stream->freerequests.items) {
        return -13;
    }
    if (flags == 0) {
        offset = STREAM_queuefile(const_cast<int&>(stream->streamhandle), name, offset, 0x6C454353); // up to the "SCEl" chunk
    } else if (flags == 1) {
        offset = STREAM_queuemem(const_cast<int&>(stream->streamhandle), const_cast<char*>(name), 0, 0x6C454353);
    }
    if (!offset) {
        return -1;
    }
    SNDSYS_entercritical();
    SNDSTREAMREQUEST* request = (SNDSTREAMREQUEST*)SNDLINKI_pop(&stream->freerequests);
    memset(request, 0, sizeof(SNDSTREAMREQUEST));
    SNDLINKI_pushtail(&stream->allocatedrequests, (SNDLINKNODE*)request);
    request->streamrequestid = offset;
    stream->lastsndrequesthandle += 0x100;
    if (stream->lastsndrequesthandle < 0) {
        stream->lastsndrequesthandle = 0;
    }
    request->sndrequesthandle = stream->lastsndrequesthandle | handle;
    request->holdtime = priority;
    int result = request->sndrequesthandle;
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
    SNDPKTPLAY_destroy(stream->packetinstancehandle);
    int realStream = stream->streamhandle;
    signed char keepStream = static_cast<unsigned char>(stream->fromtap);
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
    if (stream->shandle >= 0) {
        SNDPKTPLAY_stop(stream->packetinstancehandle);
    }
    stream->shandle = -1;
    if (!stream->fromtap) {
        STREAM_kill(const_cast<int&>(stream->streamhandle));
    }
    if (stream->newsa.ptsdata[0]) {
        for (int i = 0; i < stream->newsf.channels; i++) {
            SNDMEMI_free(stream->newsa.ptsdata[i]);
        }
    }
    do {
        void* request = SNDLINKI_pop(&stream->allocatedrequests);
        if (!request) {
            break;
        }
        SNDLINKI_push(&stream->freerequests, (SNDLINKNODE*)request);
    } while (1);
    stream->state = 0;
    stream->parsingrequest = 0;
    memset(&stream->cursf, 0, 4);
    memset(&stream->newsf, 0, 4);
    memset(&stream->cursa, 0, sizeof(SNDSAMPLEATTR));
    memset(&stream->newsa, 0, sizeof(SNDSAMPLEATTR));
    SNDSYS_leavecritical();
    return 0;
}
#endif
