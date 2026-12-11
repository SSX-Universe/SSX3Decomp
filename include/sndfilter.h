#ifndef SNDFILTER_H
#define SNDFILTER_H

/* EA SND's software filter graph (SFILTER_*; PSP DWARF names and layouts). Each filter's state starts with its
   graph node. */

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

#endif
