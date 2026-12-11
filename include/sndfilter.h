#ifndef SNDFILTER_H
#define SNDFILTER_H

/* EA SND's software filter graph (SFILTER_*; PSP DWARF names and layouts). Each filter's state starts with its
   graph node. */

#include "sndmixconfig.h"

typedef struct SFILTERNODE SFILTERNODE;

/* The type names of the two callbacks are made up; the PSP DWARF only has the members. */
typedef int (*SFILTERFN)(SFILTERNODE* node, int frames, float* dst, float* src, int requester);
typedef void (*SFILTERRESTOREFN)(SFILTERNODE* node);

/* One node of the filter graph (size 0x1C). */
struct SFILTERNODE {
    /* 0x00 */ SFILTERFN filterfn;         /* pulls frames through the node */
    /* 0x04 */ SFILTERRESTOREFN restorefn; /* run when the node is removed or the graph released */
    /* 0x08 */ SFILTERNODE* pfnnext;       /* the next node (the input it pulls from) */
    /* 0x0C */ SFILTERNODE* pfnnext2;      /* the second input */
    /* 0x10 */ SFILTERNODE* pfnprev1;
    /* 0x14 */ SFILTERNODE* pfnprev2;
    /* 0x18 */ unsigned short priority;    /* the order nodes are linked in */
    /* 0x1A */ unsigned char requester;
    /* 0x1B */ unsigned char clean;        /* set once the graph release has visited it */
};

/* The gain filter's state (size 0x20). */
typedef struct AMPLFSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x1C */ float gain;
} AMPLFSTATE;

/* A one-pole RC low-pass filter (size 0xC). */
typedef struct LPFRC {
    /* 0x0 */ float accumulator;
    /* 0x4 */ float leakage;
    /* 0x8 */ float inverse;
} LPFRC;

/* The RC low-pass filter's state (size 0x28). */
typedef struct LPFRCSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x1C */ LPFRC lpf;
} LPFRCSTATE;

/* The resampling filter's state (size 0x38). */
typedef struct RSFSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x1C */ unsigned int incr16_16; /* 16.16 input samples per output sample */
    /* 0x20 */ unsigned int acc16_16;
    /* 0x24 */ short firstdone;
    /* 0x26 */ short centersample;
    /* 0x28 */ float history[4];
} RSFSTATE;

/* The float to 16-bit output filter's state (PSP name). Size 0x1C. */
typedef struct FT16STATE {
    /* 0x00 */ SFILTERNODE sfn;
} FT16STATE;

/* What MIX_playinit hands a decoder's init function (size 0x2C). */
typedef struct UNPACKINITPARAMS {
    /* 0x00 */ void* psample;
    /* 0x04 */ void* ploopstart;
    /* 0x08 */ int numchan;
    /* 0x0C */ int totalframes;
    /* 0x10 */ int sustainstart;
    /* 0x14 */ int sustainend;
    /* 0x18 */ int bits16;
    /* 0x1C */ int voice;
    /* 0x20 */ int cpu;
    /* 0x24 */ int platformver;
    /* 0x28 */ int (*unpackgetframe)(void* pstate); /* out: the decoder's current-frame function */
} UNPACKINITPARAMS;

/* The time-stretch filter's state (PSP names; the PS2 one is 0x1828 bytes, it has no srcBufSize and
   staticPingPongBufSize, and its output buffer is shorter). */
typedef struct TIMESTRETCHSTATE {
    /* 0x000 */ SFILTERNODE sfn;
    /* 0x01C */ unsigned char* psideband;   /* the side-band stream determineaction reads */
    /* 0x020 */ int packetinstancehandle; /* negative when the voice isn't packet-fed */
    /* 0x024 */ float stretchratio;
    /* 0x028 */ float sampleerror;
    /* 0x02C */ int windowsize;           /* in frames */
    /* 0x030 */ int framesleft;           /* the frames of input left */
    /* 0x034 */ int inputsamples;         /* the frames held in input */
    /* 0x038 */ int outputsamples;        /* the output frames ready */
    /* 0x03C */ int outputstart;          /* the output read index */
    /* 0x040 */ float input[510];         /* the window kept for the next call */
    /* 0x838 */ float output[1020];
    /* 0x1828 */ float* plocalsrc;
} TIMESTRETCHSTATE;

/* A software mixer voice (PSP names; size 0x60 on the PS2, one word more than the PSP's). */
typedef struct SNDMIXVOICE {
    /* 0x00 */ char status;            /* 1 set up, 2 playing */
    /* 0x01 */ signed char gainchanged;
    /* 0x02 */ short pad;
    /* 0x04 */ float drybusgainprev[6]; /* the gains in use, by output */
    /* 0x1C */ float drybusgain[6];     /* the gains to ramp to */
    /* 0x34 */ float wetbusgainprev[1]; /* the effect send in use (a pointer on the PSP) */
    /* 0x38 */ float wetbusgain[1];     /* the effect send to ramp to */
    /* 0x3C */ float lastmixed;         /* the last sample */
    /* 0x40 */ SFILTERNODE* filterhead;
    /* 0x44 */ int (*unpackgetframe)(void* pstate);
    /* 0x48 */ SFILTERNODE* pups;       /* the decoder */
    /* 0x4C */ SFILTERNODE* ptss;       /* the time stretcher */
    /* 0x50 */ RSFSTATE* prss;
    /* 0x54 */ LPFRCSTATE* plps;
    /* 0x58 */ SFILTERNODE* phps;
    /* 0x5C */ int Unknown5C;           /* cleared by MIX_playinit; not in the PSP struct */
} SNDMIXVOICE;

/* The software mixer's state, sndmix (PSP names; the PS2 layout differs from the PSP's). Size 0x1E4. */
typedef struct SNDMIXSTATE {
    /* 0x000 */ struct MIXCONFIG mc;
    /* 0x00C */ unsigned short outputframeincr;
    /* 0x00E */ unsigned char resamplequality;
    /* 0x00F */ signed char wetbusactive[1]; /* non-zero when that effect send is on */
    /* 0x010 */ void (*fxadd)(int frames);
    /* 0x014 */ int Unknown14;
    /* 0x018 */ void (*filterunpackinit[6][3])(void* pstate, UNPACKINITPARAMS* pupip); /* by format and play type */
    /* 0x060 */ int filterunpacksize[6][3];
    /* 0x0A8 */ float* punalignedtempbuf[2];
    /* 0x0B0 */ float* ptempbuf[2];
    /* 0x0B8 */ float* punalignedmixbuf[6];
    /* 0x0D0 */ float* pmixbuf[6];
    /* 0x0E8 */ float stoppedvoiceaccdry[6]; /* what voices stopped since the last slice left on each output */
    /* 0x100 */ float stoppedvoiceaccwet[1];
    /* 0x104 */ SFILTERNODE* outputfilterhead[6];
    /* 0x11C */ SFILTERNODE* plps[6];
    /* 0x134 */ FT16STATE ft16s[6];
    /* 0x1DC */ SNDMIXVOICE* smv;
    /* 0x1E0 */ void (*mix)(int frames, float* src, float* dst, float gain);
} SNDMIXSTATE;

extern SNDMIXSTATE sndmix;

#ifndef __cplusplus
/* The CODA block decoders are C++ (sndblkdecf.h); the C filters call them by their compiler names, with these
   C mirrors of their types. */
typedef struct CEAXABLKDecf CEAXABLKDecf;
typedef struct CMTBLKDecf CMTBLKDecf;

typedef struct XAFSTATE {
    /* 0x0 */ float sample1;
    /* 0x4 */ float sample2;
} XAFSTATE;

typedef struct MTFSTATE {
    /* 0x0 */ unsigned int shiftreg;
    /* 0x4 */ unsigned int bufframes;
    /* 0x8 */ int doWholeInit;
} MTFSTATE;

void* __nw__Q23Snd12CEAXABLKDecfUi(unsigned int size);
void __dl__Q23Snd12CEAXABLKDecfPv(void* p);
CEAXABLKDecf* __Q23Snd12CEAXABLKDecf(void* self);
int Feed__Q23Snd12CEAXABLKDecfPvii(CEAXABLKDecf* self, void* pSampleData, int sampleDataSize, int numSamples);
int Decode__Q23Snd12CEAXABLKDecfPPfi(CEAXABLKDecf* self, float** pDstBuf, int numSamples);
XAFSTATE GetState__Q23Snd12CEAXABLKDecf(CEAXABLKDecf* self);
void SetState__Q23Snd12CEAXABLKDecfPQ23Snd8XAFSTATE(CEAXABLKDecf* self, XAFSTATE* pxas);

void* __nw__Q23Snd10CMTBLKDecfUi(unsigned int size);
void __dl__Q23Snd10CMTBLKDecfPv(void* p);
CMTBLKDecf* __Q23Snd10CMTBLKDecf(void* self);
int Feed__Q23Snd10CMTBLKDecfPvii(CMTBLKDecf* self, void* pSampleData, int sampleDataSize, int numSamples);
int Decode__Q23Snd10CMTBLKDecfPPfi(CMTBLKDecf* self, float** pDstBuf, int numSamples);
MTFSTATE GetState__Q23Snd10CMTBLKDecf(CMTBLKDecf* self);
void SetState__Q23Snd10CMTBLKDecfPQ23Snd8MTFSTATEi(CMTBLKDecf* self, MTFSTATE* pstate, int ignoresamples);
void SetCodecVersion__Q23Snd10CMTBLKDecfi(CMTBLKDecf* self, int codecversion);

/* The packet player (C++ in spktplay.cpp; snd.h declares them for C++). */
void* SNDPKTPLAYI_get__FiiPiT2(int chan, int platchan, int* numframes, int* continuation);
void SNDPKTPLAYI_freeframes__Fiii(int chan, int platchan, int frames);
#endif

int SNDDRV_getmastervoice(int voice);
int SNDDRV_getsamplechan(int voice);
int SNDPKTPLAYI_voicetopackethandle(int voice);
void MIXI_convert16tofloat(int frames, short* psrc, float* pdst);

#endif
