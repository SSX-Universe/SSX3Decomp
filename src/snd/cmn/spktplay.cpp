#include "common.h"
#include "snd.h"

// A queued packet (PSP type and field names). Size 0x20.
struct SNDPACKETENTRY {
    /* 0x00 */ int handle;
    /* 0x04 */ int numframes : 31;
    /* 0x04 */ int continuation : 1;
    /* 0x08 */ void* psamples[6];
};

// A packet-player channel (PSP type and field names, at the PS2 offsets: the PS2 has no
// outstandingplatformframes).
struct SNDPACKETCHAN {
    /* 0x00 */ volatile int shandle; // the bank sound playing the channel
    /* 0x04 */ volatile int lastpackethandle;
    /* 0x08 */ volatile unsigned int masterReleasePacket;
    /* 0x0C */ volatile unsigned int masterCurrentPacket;
    /* 0x10 */ volatile unsigned int numPacketsProcessed[6];
    /* 0x28 */ volatile short playpacket[6];
    /* 0x34 */ volatile short outstandingpackets[6];
    /* 0x40 */ volatile short maxpackets;
    /* 0x42 */ volatile signed char masterpacketchan;
    /* 0x43 */ char pad;
    /* 0x44 */ volatile short releasepacket;
    /* 0x46 */ volatile short submitpacket;
    /* 0x48 */ volatile unsigned int totalframes;
    /* 0x4C */ volatile unsigned int outstandingframes;
    /* 0x50 */ void* pplatformmem;
    /* 0x54 */ void (*preleasefunc)(void* data, void* clientdata);
    /* 0x58 */ void (*pframesfunc)(int chan, int frames, void* clientdata);
    /* 0x5C */ void* pclientdata;
    /* 0x60 */ SNDSAMPLEFORMAT sampleformat;
    /* 0x64 */ void* ptsdata[6]; // SNDPKTPLAY_stop frees these (SNDMEMI_free)
    /* 0x7C */ SNDPACKETENTRY pe[1];
};

// A callback the packet players queue for SNDPKTPLAYI_flushcallbackdata (PSP type and field names; the union's
// member names are not in the DWARF). Size 0x8.
struct SNDIPACKETCALLBACK {
    /* 0x0 */ unsigned short type; // 0: frames freed; 1: a packet released
    /* 0x2 */ unsigned short chan;
    /* 0x4 */ union {
        int frames;
        void* data;
    } u;
};

// The packet players' state (PSP type, field names and global name).
struct SNDPACKETSTATE {
    /* 0x000 */ int callbackindex;
    /* 0x004 */ SNDIPACKETCALLBACK spcb[96];
    /* 0x304 */ SNDPACKETCHAN* ppc[32];
};
extern SNDPACKETSTATE sndpps;

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAYI_gethighchannel__Fii);
#ifdef SKIP_ASM
// The index of the highest-numbered voice among the first numchan of a channel.
int SNDPKTPLAYI_gethighchannel(int chan, int channels)
{
    int high = -1;
    int index = -1;

    for (int i = 0; i < channels; i++) {
        if (sndgs.chan[chan].voices[i] > high) {
            high = sndgs.chan[chan].voices[i];
            index = i;
        }
    }
    return index;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAYI_overhead__Fi);
#ifdef SKIP_ASM
// Bytes a packet player needs for channels channels: 0x9C of header plus 0x20 per channel.
int SNDPKTPLAYI_overhead(int maxpackets)
{
    return maxpackets * 0x20 + 0x9C;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_overhead);
#ifdef SKIP_ASM
int SNDPKTPLAY_overhead(int channels)
{
    return SNDPKTPLAYI_overhead(channels) + SNDPLATFORM_packetoverhead();
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_create);
#ifdef SKIP_ASM
int SNDPKTPLAY_create(void* preleasefunc, void* pframesfunc, void* pclientdata, void* mem, int memsize)
{
    SNDPACKETCHAN* pc;
    int handle;
    void* platformmem;
    int i;

    SNDSYS_entercritical();
    for (i = 0; i < sndgs.sso.set.maxstreams; i++) {
        if (sndpps.ppc[i] == 0) {
            handle = i;
            goto found;
        }
    }
    SNDSYS_leavecritical();
    return -9;
found:
    if (SNDPLATFORM_packetplaycreate(handle, mem) < 0) {
        SNDSYS_leavecritical();
        return -6;
    }
    // The platform's part of mem comes first; the channel follows it.
    platformmem = mem;
    mem = (char*)mem + SNDPLATFORM_packetoverhead();
    memsize -= SNDPLATFORM_packetoverhead();
    pc = (SNDPACKETCHAN*)mem;
    pc->maxpackets = (unsigned int)(memsize - 0x9C) >> 5;
    pc->pplatformmem = platformmem;
    pc->preleasefunc = (void (*)(void*, void*))preleasefunc;
    pc->pframesfunc = (void (*)(int, int, void*))pframesfunc;
    pc->pclientdata = pclientdata;
    pc->shandle = -1;
    sndpps.ppc[handle] = pc;
    SNDSYS_leavecritical();
    return handle;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_start);
#ifdef SKIP_ASM
// Sets a voice up for the channel's packets and starts it, trying each render mode until one plays.
// Returns the sound's handle, or a negative error.
int SNDPKTPLAY_start(int channel, void* format, void* attributes, void* opts)
{
    SNDSAMPLEFORMAT* sampleformat = (SNDSAMPLEFORMAT*)format;
    SNDSAMPLEATTR* attr = (SNDSAMPLEATTR*)attributes;
    SNDPLAYOPTS* options = (SNDPLAYOPTS*)opts;
    SNDIPATCHHEADER patch;
    SNDPACKETCHAN* pc;
    int first;
    int end;
    int handle;
    int index = 0;
    int rendermode;
    int voice;
    int error;
    int numchan = 1;
    int i;
    int done = 0;
    CHANPUB* chan;

    numchan = sampleformat->channels;
    pc = sndpps.ppc[channel];
    index = 0;
    patch.numchan = sampleformat->channels;
    patch.rendermode = attr->rendermode;
    pc->sampleformat = *sampleformat;
    pc->lastpackethandle = 0;
    pc->totalframes = 0;
    pc->outstandingframes = 0;
    pc->masterCurrentPacket = 0;
    pc->masterReleasePacket = 0;
    pc->submitpacket = 0;
    pc->releasepacket = 0;
    for (i = 0; i < pc->sampleformat.channels; i++) {
        pc->numPacketsProcessed[i] = 0;
        pc->outstandingpackets[i] = 0;
        pc->playpacket[i] = 0;
        pc->ptsdata[i] = attr->ptsdata[i];
    }
    while (!done) {
        rendermode = SNDI_validrendermode(&index, &patch);
        if (rendermode == 0) {
            break;
        }
        SNDPLATFORM_getvoicerange(rendermode, &first, &end);
        voice = SNDVOICEI_alloc(numchan, 0x65, &handle, first, end);
        if (voice < 0) {
            pc->shandle = -9;
        } else {
            pc->shandle = handle;
            pc->masterpacketchan = SNDPKTPLAYI_gethighchannel(voice, sampleformat->channels);
            chan = &sndgs.chan[voice];
            chan->builtinazimuth = 0;
            chan->azimuth = options->azimuth;
            chan->bhandle = -1;
            chan->initialdetune = attr->detune;
            chan->progpitch = options->pitchmult;
            chan->fadePer100Hz = 0;
            chan->programmedVol = options->vol << 16;
            chan->envduration = 0x7FFFFFFF;
            chan->envvol = 0x7F0000;
            chan->envpertick = 0;
            chan->builtinvol = attr->vol;
            chan->pitchbend = options->bend;
            chan->numenvelopes = 1;
            chan->curenvelope = 0;
            chan->releaseenvelope = 0;
            chan->Unknown60[0] = attr->fxlevel0;
            chan->drylevel = options->drylevel;
            chan->progfxlevel[0] = options->fxlevel0;
            chan->bendrange = attr->bendrange * 100;
            chan->patchkey = 0;
            chan->ismaster = 0;
            chan->paenvelope = 0;
            chan->pvoltable = 0;
            chan->pbendtable = 0;
            chan->pvollfo = 0;
            chan->ppitchlfo = 0;
            for (i = 0; i < sampleformat->channels; i++) {
                chan->azimuthOffsets[i] = attr->azimuth[i];
            }
            chan->frames = 0;
            chan->sustainend = -1;
            chan->samplerate = sampleformat->samplerate;
            chan->samplerep = sampleformat->samplerep;
            chan->numchan = sampleformat->channels;
            chan->rendermode = rendermode;
            chan->detunepitch = 0;
            iSNDcalcpitch(voice);
            iSNDcalcvol(voice);
            SNDI_calcfxlevel(0, voice);
            error = SNDPLATFORM_packetplay(channel, voice, options->timemult, options->pad2, options->lowpasscutoff,
                                           options->highpasscutoff, sampleformat, attr);
            if (error >= 0) {
                break;
            }
            for (i = 0; i < numchan; i++) {
                SNDVOICEI_free(sndgs.chan[voice].voices[i]);
            }
            pc->shandle = error;
        }
    }
    return pc->shandle;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_submit);
#ifdef SKIP_ASM
// Queues a packet on every platform channel. Returns its handle, or -13 when a queue is full.
int SNDPKTPLAY_submit(int chan, SNDPACKET* packet)
{
    SNDPACKETCHAN* pc = sndpps.ppc[chan];
    SNDPACKETENTRY* pe;
    int handle;
    int i;

    for (i = 0; i < pc->sampleformat.channels; i++) {
        if (pc->outstandingpackets[i] >= pc->maxpackets - 1) {
            handle = -13;
            goto done;
        }
    }
    pe = &pc->pe[pc->submitpacket];
    pe->numframes = packet->numframes;
    pe->continuation = packet->continuation;
    pe->handle = pc->lastpackethandle;
    for (i = 0; i < pc->sampleformat.channels; i++) {
        pe->psamples[i] = packet->psamples[i];
        pc->outstandingpackets[i]++;
    }
    pc->totalframes += packet->numframes;
    handle = pc->lastpackethandle;
    pc->lastpackethandle++;
    pc->submitpacket++;
    if (pc->submitpacket >= pc->maxpackets) {
        pc->submitpacket = 0;
    }
done:
    return handle;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_submitspace);
#ifdef SKIP_ASM
// How many more packets can be submitted.
int SNDPKTPLAY_submitspace(int chan)
{
    SNDPACKETCHAN* pc = sndpps.ppc[chan];
    int most = 0;

    for (int i = 0; i < pc->sampleformat.channels; i++) {
        if (pc->outstandingpackets[i] >= most) {
            most = pc->outstandingpackets[i];
        }
    }
    return pc->maxpackets - most - 1;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_framesoutstanding);
#ifdef SKIP_ASM
int SNDPKTPLAY_framesoutstanding(int chan)
{
    SNDPACKETCHAN* pc = sndpps.ppc[chan];
    return pc->totalframes + pc->outstandingframes;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_hardwareframesoutstanding);
#ifdef SKIP_ASM
int SNDPKTPLAY_hardwareframesoutstanding(int chan)
{
    return sndpps.ppc[chan]->outstandingframes;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_purge);
#ifdef SKIP_ASM
// Purging queued packets isn't supported by this build; always fails with -15.
int SNDPKTPLAY_purge(int chan, int a, int b)
{
    return -15;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_stop);
#ifdef SKIP_ASM
int SNDPKTPLAY_stop(int chan)
{
    SNDPACKETCHAN* pc = sndpps.ppc[chan];
    int i;

    SNDstop(pc->shandle);
    SNDPKTPLAYI_flushcallbackdata();
    SNDPKTPLAY_purge(chan, 0, 0x7FFFFFFF);
    pc->shandle = -1;
    for (i = 0; i < pc->sampleformat.channels; i++) {
        if (pc->ptsdata[i] != 0) {
            SNDMEMI_free(pc->ptsdata[i]);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_destroy);
#ifdef SKIP_ASM
int SNDPKTPLAY_destroy(int chan)
{
    SNDPLATFORM_packetplaydestroy(chan);
    sndpps.ppc[chan] = 0;
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAYI_get__FiiPiT2);
#ifdef SKIP_ASM
// Gives the platform channel its next packet: the samples (or -1 when the packet has none), their length and whether
// they continue the last ones. Returns 0 when nothing is queued. First releases the oldest packet once every
// channel is past it.
void* SNDPKTPLAYI_get(int packetinstancehandle, int chan, int* pframes, int* pcontinuation)
{
    SNDPACKETCHAN* pc = sndpps.ppc[packetinstancehandle];
    SNDPACKETENTRY* pe;
    void* samples;
    int released = 1;
    int current = 1;
    int i;

    for (i = 0; i < pc->sampleformat.channels; i++) {
        if (pc->numPacketsProcessed[i] <= pc->masterReleasePacket) {
            released = 0;
        }
    }
    if (released) {
        SNDPACKETENTRY* old = &pc->pe[pc->releasepacket];
        if (pc->preleasefunc != 0) {
            SNDIPACKETCALLBACK* cb = &sndpps.spcb[sndpps.callbackindex];
            cb->type = 1;
            cb->chan = packetinstancehandle;
            cb->u.data = old->psamples[0];
            sndpps.callbackindex++;
        }
        pc->releasepacket++;
        pc->masterReleasePacket++;
        if (pc->releasepacket >= pc->maxpackets) {
            pc->releasepacket = 0;
        }
    }
    if (pc->outstandingpackets[chan] == 0) {
        return 0;
    }
    pe = &pc->pe[pc->playpacket[chan]];
    *pframes = pe->numframes;
    *pcontinuation = pe->continuation;
    pc->playpacket[chan]++;
    pc->numPacketsProcessed[chan]++;
    i = 0;
    do {
        if (pc->numPacketsProcessed[i] <= pc->masterCurrentPacket) {
            current = 0;
        }
        i++;
    } while (current == 1 && i < pc->sampleformat.channels);
    if (current) {
        pc->masterCurrentPacket++;
        pc->totalframes -= pe->numframes;
        pc->outstandingframes += pe->numframes;
    }
    if (pc->playpacket[chan] >= pc->maxpackets) {
        pc->playpacket[chan] = 0;
    }
    pc->outstandingpackets[chan]--;
    samples = pe->psamples[chan];
    return samples != 0 ? samples : reinterpret_cast<void*>(-1);
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAYI_freeframes__Fiii);
#ifdef SKIP_ASM
// The platform played frames: counted (and queued for pframesfunc) for the master channel only.
void SNDPKTPLAYI_freeframes(int packetinstancehandle, int chan, int frames)
{
    SNDPACKETCHAN* ppchan = sndpps.ppc[packetinstancehandle];

    if (chan == ppchan->masterpacketchan) {
        ppchan->outstandingframes -= frames;
        if (ppchan->pframesfunc != 0) {
            SNDIPACKETCALLBACK* cb = &sndpps.spcb[sndpps.callbackindex];
            cb->u.frames = frames;
            cb->chan = packetinstancehandle;
            cb->type = 0;
            sndpps.callbackindex++;
        }
    }
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAYI_flushcallbackdata__Fv);
#ifdef SKIP_ASM
// Calls the queued callbacks.
void SNDPKTPLAYI_flushcallbackdata(void)
{
    for (int i = 0; i < sndpps.callbackindex; i++) {
        SNDIPACKETCALLBACK* cb = &sndpps.spcb[i];
        SNDPACKETCHAN* pc = sndpps.ppc[cb->chan];

        if (cb->type == 0) {
            pc->pframesfunc(cb->chan, cb->u.frames, pc->pclientdata);
        } else {
            pc->preleasefunc(cb->u.data, pc->pclientdata);
        }
    }
    sndpps.callbackindex = 0;
}
#endif
