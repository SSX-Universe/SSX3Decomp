#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B1CC0", sequence_display_extension);
#ifdef SKIP_ASM
extern int video_format[];
extern int color_description[];
extern int color_primaries[];
extern int transfer_characteristics[];
extern int matrix_coefficients[];
extern int display_horizontal_size[];
extern int display_vertical_size[];
extern char D_004954D0[]; // "sequence_display_extension", the marker bit's label
int Get_Bits(int bits); // reads that many bits from the bit reader
void marker_bit(char* label); // checks a marker bit

// Parses an MPEG-2 sequence display extension: video format, the optional colour description and the display size
// (sequence_display_extension in DevvyDont's decomp; name kept func_).
void sequence_display_extension(void)
{
    video_format[0] = Get_Bits(3);
    color_description[0] = Get_Bits(1);
    if (color_description[0] != 0) {
        color_primaries[0] = Get_Bits(8);
        transfer_characteristics[0] = Get_Bits(8);
        matrix_coefficients[0] = Get_Bits(8);
    }
    display_horizontal_size[0] = Get_Bits(0xE);
    marker_bit(D_004954D0);
    display_vertical_size[0] = Get_Bits(0xE);
}
#endif
