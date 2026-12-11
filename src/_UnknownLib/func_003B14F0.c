#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B14F0", sequence_header);
#ifdef SKIP_ASM
// The bit reader layer state, as far as the sequence header touches it (the layer_data of the MPEG-2 reference decoder).
struct tUnknownLayerData {
    /* 0x000 */ int Unknown000[4];
    /* 0x010 */ int IntraMatrix[64];
    /* 0x110 */ int NonIntraMatrix[64];
    /* 0x210 */ int ChromaIntraMatrix[64];
    /* 0x310 */ int ChromaNonIntraMatrix[64];
    /* 0x410 */ int LoadIntraMatrix;
    /* 0x414 */ int LoadNonIntraMatrix;
};

extern struct tUnknownLayerData* D_0050A088;
extern int horizontal_size; // horizontal size
extern int vertical_size; // vertical size
extern int aspect_ratio_information; // aspect ratio code
extern int frame_rate_code; // frame rate code
extern int bit_rate_value; // bit rate value
extern int vbv_buffer_size; // vbv buffer size
extern int constrained_parameters_flag; // constrained parameters flag
extern unsigned char D_0044C218[]; // the zigzag scan order
extern unsigned char default_intra_quantizer_matrix[]; // the default intra matrix
extern char D_00495450[];          // "sequence_header"

int Get_Bits(int bits);     // reads that many bits
void marker_bit(char* where); // checks a marker bit
void extension_and_user_data(void);        // extension and user data

// Parses an MPEG sequence header (sequence_header in the reference decoder): the picture size, aspect ratio, frame
// rate, bit rate, buffer size and the quantiser matrices (read in zigzag order, or the defaults), then the extension
// and user data that follow.
void sequence_header(void)
{
    int i;
    int pos = D_0050A088->Unknown000[0]; /* the reference decoder reads the bit position for a trace; unused */
    horizontal_size = Get_Bits(12);
    vertical_size = Get_Bits(12);
    aspect_ratio_information = Get_Bits(4);
    frame_rate_code = Get_Bits(4);
    bit_rate_value = Get_Bits(18);
    marker_bit(D_00495450);
    vbv_buffer_size = Get_Bits(10);
    constrained_parameters_flag = Get_Bits(1);
    if ((D_0050A088->LoadIntraMatrix = Get_Bits(1)) != 0) {
        for (i = 0; i < 64; i++) {
            D_0050A088->IntraMatrix[D_0044C218[i]] = Get_Bits(8);
        }
    } else {
        for (i = 0; i < 64; i++) {
            D_0050A088->IntraMatrix[i] = default_intra_quantizer_matrix[i];
        }
    }
    if ((D_0050A088->LoadNonIntraMatrix = Get_Bits(1)) != 0) {
        for (i = 0; i < 64; i++) {
            D_0050A088->NonIntraMatrix[D_0044C218[i]] = Get_Bits(8);
        }
    } else {
        for (i = 0; i < 64; i++) {
            D_0050A088->NonIntraMatrix[i] = 16;
        }
    }
    for (i = 0; i < 64; i++) {
        D_0050A088->ChromaIntraMatrix[i] = D_0050A088->IntraMatrix[i];
        D_0050A088->ChromaNonIntraMatrix[i] = D_0050A088->NonIntraMatrix[i];
    }
    extension_and_user_data();
}
#endif
