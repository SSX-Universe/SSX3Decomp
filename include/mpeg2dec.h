#ifndef MPEG2DEC_H
#define MPEG2DEC_H

/* The MPEG Software Simulation Group's MPEG-2 reference decoder (mpeg2decode), which the movie library's Sony
   codec uses to read the stream headers. Names are the reference decoder's. */

/* The decoder's layer state (struct layer_data in the reference decoder's global.h). The PS2 copy has no file
   buffer of its own, so its layout differs from the reference one. The decoder keeps one (base) and points ld at
   it. */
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
    /* 0x428 */ int q_scale_type;
    /* 0x42C */ int alternate_scan;
    /* 0x430 */ int pict_scal;       /* set by a picture spatial scalable extension */
    /* 0x434 */ int priority_breakpoint;
    /* 0x438 */ int quantizer_scale;
    /* 0x43C */ int intra_slice;
    /* 0x440 */ short block[12][64]; /* the macroblock's coefficients (not used by the PS2 build's header reader) */
} layer_data; /* size 0xA40 (base runs from 0x00509648 to ld at 0x0050A088) */

/* The reference decoder's functions keep C names (its getbits.c and gethdr.c); the PS2 build compiled gethdr as C++,
   so its call to Error (the Sony codec's, C++) is mangled. */
#ifdef __cplusplus
extern "C" {
#endif

extern layer_data base;
extern layer_data* ld;

/* getbits */
void Initialize_Buffer(int data);
unsigned int Show_Bits(int n);
int Get_Bits1(void);
void Flush_Buffer(int n);
int Get_Bits(int n);
void Flush_Buffer32(void);
unsigned int Get_Bits32(void);

/* gethdr */
int Get_Hdr(void);
void next_start_code(void);
int slice_header(void);
void marker_bit(char* text);

#ifdef __cplusplus
}

void Error(char* text);
#endif

#endif
