#include "common.h"
#include "mpeg2dec.h"

INCLUDE_ASM("_UnknownLib/func_003B14F0", sequence_header);
#ifdef SKIP_ASM
extern layer_data* ld;
extern int horizontal_size; // horizontal size
extern int vertical_size; // vertical size
extern int aspect_ratio_information; // aspect ratio code
extern int frame_rate_code; // frame rate code
extern int bit_rate_value; // bit rate value
extern int vbv_buffer_size; // vbv buffer size
extern int constrained_parameters_flag; // constrained parameters flag
extern unsigned char scan[]; // the zigzag scan order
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
    int pos = (int)ld->Rdptr; /* the reference decoder reads the bit position for a trace; unused */
    horizontal_size = Get_Bits(12);
    vertical_size = Get_Bits(12);
    aspect_ratio_information = Get_Bits(4);
    frame_rate_code = Get_Bits(4);
    bit_rate_value = Get_Bits(18);
    marker_bit(D_00495450);
    vbv_buffer_size = Get_Bits(10);
    constrained_parameters_flag = Get_Bits(1);
    if ((ld->load_intra_quantizer_matrix = Get_Bits(1)) != 0) {
        for (i = 0; i < 64; i++) {
            ld->intra_quantizer_matrix[scan[i]] = Get_Bits(8);
        }
    } else {
        for (i = 0; i < 64; i++) {
            ld->intra_quantizer_matrix[i] = default_intra_quantizer_matrix[i];
        }
    }
    if ((ld->load_non_intra_quantizer_matrix = Get_Bits(1)) != 0) {
        for (i = 0; i < 64; i++) {
            ld->non_intra_quantizer_matrix[scan[i]] = Get_Bits(8);
        }
    } else {
        for (i = 0; i < 64; i++) {
            ld->non_intra_quantizer_matrix[i] = 16;
        }
    }
    for (i = 0; i < 64; i++) {
        ld->chroma_intra_quantizer_matrix[i] = ld->intra_quantizer_matrix[i];
        ld->chroma_non_intra_quantizer_matrix[i] = ld->non_intra_quantizer_matrix[i];
    }
    extension_and_user_data();
}
#endif
