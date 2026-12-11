#ifndef MPEG2DEC_H
#define MPEG2DEC_H

/* The MPEG Software Simulation Group's MPEG-2 reference decoder (mpeg2decode), which the movie library's Sony
   codec uses to read the stream headers. Names are the reference decoder's. */

/* The decoder's layer state (struct layer_data in the reference decoder's global.h). The PS2 copy has no file
   buffer of its own, so its layout differs from the reference one; only the members used by decompiled code are
   named. The decoder keeps one (base) and points ld at it. */
typedef struct layer_data {
    /* 0x000 */ unsigned char* Rdptr; /* the next byte */
    /* 0x004 */ unsigned int Bfr;     /* the bit buffer, read from the top */
    /* 0x008 */ int Incnt;            /* 32 less than the number of bits in Bfr */
    /* 0x00C */ int Unknown00C;
    /* 0x010 */ int intra_quantizer_matrix[64];
    /* 0x110 */ int non_intra_quantizer_matrix[64];
    /* 0x210 */ int chroma_intra_quantizer_matrix[64];
    /* 0x310 */ int chroma_non_intra_quantizer_matrix[64];
    /* 0x410 */ int load_intra_quantizer_matrix;
    /* 0x414 */ int load_non_intra_quantizer_matrix;
    /* 0x418 */ int load_chroma_intra_quantizer_matrix;
    /* 0x41C */ int load_chroma_non_intra_quantizer_matrix;
    /* 0x420 */ int MPEG2_Flag;
    /* 0x424 */ int scalable_mode;   /* the scalable extension's mode plus one */
} layer_data;

#endif
