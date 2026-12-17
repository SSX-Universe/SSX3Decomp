#ifndef SNDFILTER_H
#define SNDFILTER_H

/* EA SND's software filter graph (SFILTER_*; PSP DWARF names and layouts). Each filter's state starts with its
   graph node. */

// The settings MIX_create creates the software mixer with (PSP names; the PS2 has the callback last). Size 0xC.
struct MIXCONFIG {
    /* 0x0 */ int outputrate;
    /* 0x4 */ unsigned char inputchannels;     // the number of voices (sso.set.voicesmaincpu)
    /* 0x5 */ unsigned char outputchannels;    // the number of buses (the output channels, LFE included)
    /* 0x6 */ unsigned char outputinterleaved;
    /* 0x8 */ void (*chanovercallback)(void* voice); // SNDDRV_freegroupvoice
};

typedef struct SFILTERNODE SFILTERNODE;

/* The type names of the two callbacks are made up; the PSP DWARF only has the members. */
#ifndef SFILTERFN_DEFINED
#define SFILTERFN_DEFINED
typedef int (*SFILTERFN)(void* pstate, int frames, void* psrc, void* pdst, int requester);
typedef void (*SFILTERRESTOREFN)(void* pstate);
#endif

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

// The clip node's state (no source names): each level is repeated 8 times for the vector code.
typedef struct CLIPSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x1C */ char Unknown1C[4];
    /* 0x20 */ short Min[8];
    /* 0x30 */ short Max[8];
    /* 0x40 */ short Gain[8]; // the scale, in 1/128ths
} CLIPSTATE;

// The low-pass FIR filter's state (MOH European Assault symbols name the type LPFSTATE).
typedef struct LPFSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x1C */ char fir[4];
    /* 0x20 */ char Fir[0xF8];     // the FIR filter (SNDI_fir8)
    /* 0x118 */ float Cutoff;      // 2 * frequency / rate
} LPFSTATE;

// The band-pass FIR filter's state (MOH European Assault symbols name the type BPFSTATE).
typedef struct BPFSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x1C */ char fir[4];
    /* 0x20 */ char Fir[0xF4];     // the FIR filter (SNDI_fir8)
    /* 0x114 */ float Low;         // the band edges, over the rate
    /* 0x118 */ float High;
} BPFSTATE;

// The mixer node's state (MOH European Assault symbols name the type MIXERSTATE); it adds its two inputs.
typedef struct MIXERSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x1C */ float* Scratch;    // the second input's buffer
    /* 0x20 */ int ScratchFrames; // its capacity
} MIXERSTATE;

// The two-pole resonator's state (layout as nflstreet2 src/engine/sfreson.c RESONSTATE; names kept Unknown).
typedef struct RESONSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x1C */ int samplerate;   // the rate
    /* 0x20 */ float resonfreq; // the frequency
    /* 0x24 */ float bw; // the bandwidth
    /* 0x28 */ float r;
    /* 0x2C */ float costheta;
    /* 0x30 */ float a0; // the gain
    /* 0x34 */ float xn;
    /* 0x38 */ float ynminus1; // the last output
    /* 0x3C */ float ynminus2; // the one before it
} RESONSTATE;

// The splitter node's state (MOH European Assault symbols name the type SPLITSTATE).
typedef struct SPLITSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x1C */ void* pdatabuf;  // the copy buffer
    /* 0x20 */ int sizebuf;    // its capacity in floats
    /* 0x24 */ short mustempty;  // set when the next call must pull fresh input
    /* 0x26 */ short isempty;  // set while the copy buffer is empty
} SPLITSTATE;

// The source node: it hands out data from memory (size 0x20).
typedef struct SRCSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x1C */ char* data; // the next data to hand out
} SRCSTATE;

// The echo node's state (PSP type and field names, with PS2 padding before the levels, which VU0 loads as a vector).
typedef struct ECHOSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x1C */ float* pdelaybuf;         // the circular delay line, aligned to 16 bytes
    /* 0x20 */ void* punaligneddelaybuf; // the allocation it sits in
    /* 0x24 */ int sampleindex;
    /* 0x28 */ int bufsamples;           // its length in samples
    /* 0x2C */ char Unknown2C[4];
    /* 0x30 */ float fblevels;           // the feedback
    /* 0x34 */ float fbneglevels;        // and its negative
    /* 0x38 */ float pad[2];
} ECHOSTATE;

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
    /* 0x54 */ void* Unknown54;         /* not cleared by MIX_playinit (the PSP has plps here) */
    /* 0x58 */ LPFRCSTATE* plps;        /* MIX_setlowpass's filter */
    /* 0x5C */ SFILTERNODE* phps;       /* the high pass filter (MIX_sethighpass) */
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


#endif
