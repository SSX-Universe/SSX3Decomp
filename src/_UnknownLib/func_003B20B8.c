#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B20B8", picture_coding_extension);
#ifdef SKIP_ASM
typedef struct {
    char Unknown000[0x428];
    int Unknown428;
    int Unknown42C;
} tUnknown0050A088;

extern tUnknown0050A088* D_0050A088[];
extern int f_code[];
extern int intra_dc_precision[];
extern int picture_structure[];
extern int top_field_first[];
extern int frame_pred_frame_dct[];
extern int concealment_motion_vectors[];
extern int intra_vlc_format[];
extern int repeat_first_field[];
extern int chroma_420_type[];
extern int progressive_frame[];
extern int composite_display_flag[];
extern int v_axis[];
extern int field_sequence[];
extern int sub_carrier[];
extern int burst_amplitude[];
extern int sub_carrier_phase[];

int Get_Bits(int bits); // reads the next bits of the stream

// Reads the header fields of the stream (no source names).
void picture_coding_extension(void)
{
    f_code[0] = Get_Bits(4);
    f_code[1] = Get_Bits(4);
    f_code[2] = Get_Bits(4);
    f_code[3] = Get_Bits(4);
    intra_dc_precision[0] = Get_Bits(2);
    picture_structure[0] = Get_Bits(2);
    top_field_first[0] = Get_Bits(1);
    frame_pred_frame_dct[0] = Get_Bits(1);
    concealment_motion_vectors[0] = Get_Bits(1);
    D_0050A088[0]->Unknown428 = Get_Bits(1);
    intra_vlc_format[0] = Get_Bits(1);
    D_0050A088[0]->Unknown42C = Get_Bits(1);
    repeat_first_field[0] = Get_Bits(1);
    chroma_420_type[0] = Get_Bits(1);
    progressive_frame[0] = Get_Bits(1);
    composite_display_flag[0] = Get_Bits(1);
    if (composite_display_flag[0]) {
        v_axis[0] = Get_Bits(1);
        field_sequence[0] = Get_Bits(3);
        sub_carrier[0] = Get_Bits(1);
        burst_amplitude[0] = Get_Bits(7);
        sub_carrier_phase[0] = Get_Bits(8);
    }
}
#endif
