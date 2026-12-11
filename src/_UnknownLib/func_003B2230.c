#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B2230", picture_spatial_scalable_extension);
#ifdef SKIP_ASM
extern char* D_0050A088[]; // the stream decoder state
extern int lower_layer_temporal_reference[];
extern int lower_layer_horizontal_offset[];
extern int lower_layer_vertical_offset[];
extern int spatial_temporal_weight_code_table_index[];
extern int lower_layer_progressive_frame[];
extern int lower_layer_deinterlaced_field_select[];
extern char D_00495598[];
extern char D_004955D0[];

int Get_Bits(int bits);
void marker_bit(char* label);

// Reads an MPEG-2 picture spatial scalable extension header (picture_spatial_scalable_extension in DevvyDont's
// decomp; name kept func_): the lower layer's temporal reference, its signed 15-bit horizontal and vertical offsets
// (each followed by a checked marker bit), the spatial-temporal weight table index and two lower-layer field flags;
// marks the stream as spatially scalable (+0x430).
void picture_spatial_scalable_extension(void)
{
    *(int*)(D_0050A088[0] + 0x430) = 1;
    lower_layer_temporal_reference[0] = Get_Bits(10);
    marker_bit(D_00495598);
    lower_layer_horizontal_offset[0] = Get_Bits(0xF);
    if (lower_layer_horizontal_offset[0] >= 0x4000) {
        lower_layer_horizontal_offset[0] -= 0x8000;
    }
    marker_bit(D_004955D0);
    lower_layer_vertical_offset[0] = Get_Bits(0xF);
    if (lower_layer_vertical_offset[0] >= 0x4000) {
        lower_layer_vertical_offset[0] -= 0x8000;
    }
    spatial_temporal_weight_code_table_index[0] = Get_Bits(2);
    lower_layer_progressive_frame[0] = Get_Bits(1);
    lower_layer_deinterlaced_field_select[0] = Get_Bits(1);
}
#endif
