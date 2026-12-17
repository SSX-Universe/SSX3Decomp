#ifndef LIBGRAPH_H
#define LIBGRAPH_H

// Sony GS library (the SDK's libgraph.h). Only what decompiled code uses is declared.

// GIF tag (the first doubleword of sceGifTag): NLOOP in bits 0-14, EOP bit 15, PRE bit 46, PRIM bits 47-57, FLG
// bits 58-59, NREG bits 60-63. The second doubleword lists NREG 4-bit register descriptors.
#define SCE_GIF_SET_TAG(nloop, eop, pre, prim, flg, nreg) \
    ((unsigned long)(nloop) | ((unsigned long)(eop) << 15) | ((unsigned long)(pre) << 46) | \
     ((unsigned long)(prim) << 47) | ((unsigned long)(flg) << 58) | ((unsigned long)(nreg) << 60))
#define SCE_GIF_PACKED 0
#define SCE_GIF_REGLIST 1
#define SCE_GIF_IMAGE 2
#define SCE_GIF_PACKED_AD 0x0E // the A+D register descriptor: each quadword is data, then a GS register address

// GS register addresses, as written after the data of an A+D quadword (or as REGLIST descriptors 0-0xD).
#define SCE_GS_PRIM 0x00
#define SCE_GS_RGBAQ 0x01
#define SCE_GS_ST 0x02
#define SCE_GS_UV 0x03
#define SCE_GS_XYZF2 0x04
#define SCE_GS_XYZ2 0x05
#define SCE_GS_TEX0_1 0x06
#define SCE_GS_TEX0_2 0x07
#define SCE_GS_CLAMP_1 0x08
#define SCE_GS_CLAMP_2 0x09
#define SCE_GS_FOG 0x0A
#define SCE_GS_XYZF3 0x0C
#define SCE_GS_XYZ3 0x0D
#define SCE_GS_TEX1_1 0x14
#define SCE_GS_TEX1_2 0x15
#define SCE_GS_TEX2_1 0x16
#define SCE_GS_TEX2_2 0x17
#define SCE_GS_XYOFFSET_1 0x18
#define SCE_GS_XYOFFSET_2 0x19
#define SCE_GS_PRMODECONT 0x1A
#define SCE_GS_PRMODE 0x1B
#define SCE_GS_TEXCLUT 0x1C
#define SCE_GS_SCANMSK 0x22
#define SCE_GS_MIPTBP1_1 0x34
#define SCE_GS_MIPTBP1_2 0x35
#define SCE_GS_MIPTBP2_1 0x36
#define SCE_GS_MIPTBP2_2 0x37
#define SCE_GS_TEXA 0x3B
#define SCE_GS_FOGCOL 0x3D
#define SCE_GS_TEXFLUSH 0x3F
#define SCE_GS_SCISSOR_1 0x40
#define SCE_GS_SCISSOR_2 0x41
#define SCE_GS_ALPHA_1 0x42
#define SCE_GS_ALPHA_2 0x43
#define SCE_GS_DIMX 0x44
#define SCE_GS_DTHE 0x45
#define SCE_GS_COLCLAMP 0x46
#define SCE_GS_TEST_1 0x47
#define SCE_GS_TEST_2 0x48
#define SCE_GS_PABE 0x49
#define SCE_GS_FBA_1 0x4A
#define SCE_GS_FBA_2 0x4B
#define SCE_GS_FRAME_1 0x4C
#define SCE_GS_FRAME_2 0x4D
#define SCE_GS_ZBUF_1 0x4E
#define SCE_GS_ZBUF_2 0x4F
#define SCE_GS_BITBLTBUF 0x50
#define SCE_GS_TRXPOS 0x51
#define SCE_GS_TRXREG 0x52
#define SCE_GS_TRXDIR 0x53
#define SCE_GS_HWREG 0x54
#define SCE_GS_SIGNAL 0x60
#define SCE_GS_FINISH 0x61
#define SCE_GS_LABEL 0x62

// Pixel storage formats (the PSM fields of FRAME, ZBUF, TEX0, BITBLTBUF and the display modes).
#define SCE_GS_PSMCT32 0
#define SCE_GS_PSMCT24 1
#define SCE_GS_PSMCT16 2
#define SCE_GS_PSMCT16S 0xA
#define SCE_GS_PSMT8 0x13
#define SCE_GS_PSMT4 0x14
#define SCE_GS_PSMT8H 0x1B
#define SCE_GS_PSMT4HL 0x24
#define SCE_GS_PSMT4HH 0x2C
#define SCE_GS_PSMZ32 0x30
#define SCE_GS_PSMZ24 0x31
#define SCE_GS_PSMZ16 0x32
#define SCE_GS_PSMZ16S 0x3A

// PRIM register: the primitive type and its flags.
#define SCE_GS_PRIM_POINT 0
#define SCE_GS_PRIM_LINE 1
#define SCE_GS_PRIM_LINESTRIP 2
#define SCE_GS_PRIM_TRI 3
#define SCE_GS_PRIM_TRISTRIP 4
#define SCE_GS_PRIM_TRIFAN 5
#define SCE_GS_PRIM_SPRITE 6
#define SCE_GS_PRIM_IIP (1 << 3)  // Gouraud shading
#define SCE_GS_PRIM_TME (1 << 4)  // textured
#define SCE_GS_PRIM_FGE (1 << 5)  // fogged
#define SCE_GS_PRIM_ABE (1 << 6)  // alpha blended
#define SCE_GS_PRIM_AA1 (1 << 7)  // antialiased
#define SCE_GS_PRIM_FST (1 << 8)  // UV (not STQ) texture coordinates
#define SCE_GS_PRIM_CTXT1 (1 << 9) // the second drawing context
#define SCE_GS_PRIM_FIX (1 << 10)

#ifdef __cplusplus
extern "C" {
#endif
int sceGsSyncPath(int mode, unsigned short timeout);
int sceGsResetPath(void);
// void: retail returns without setting v0 on its early path (asm/sce/libgraph/graph001.s), and an int return makes
// the ignored call a call_value whose unused v0 moves the next constant out of v0 (ApplyDisplayMode).
void sceGsResetGraph(short mode, short inter, short omode, short ffmode);

// sceGsResetGraph's interlace, output and field/frame modes (the SDK's names and values).
#define SCE_GS_NOINTERLACE 0
#define SCE_GS_INTERLACE 1
#define SCE_GS_FIELD 0
#define SCE_GS_FRAME 1
#define SCE_GS_NTSC 2
#define SCE_GS_PAL 3
#define SCE_GS_DTV480P 0x50

// The GS set-up sceGsResetGraph chose (the SDK's sceGsGParam); only the first fields are declared.
struct sceGsGParam {
    /* 0x0 */ short sceGsInterMode;
    /* 0x2 */ short sceGsOutMode; // SCE_GS_NTSC or SCE_GS_PAL
};
struct sceGsGParam* sceGsGetGParam(void);
#ifdef __cplusplus
}
#endif

#endif /* LIBGRAPH_H */
