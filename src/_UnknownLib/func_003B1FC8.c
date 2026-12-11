#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B1FC8", picture_display_extension);
#ifdef SKIP_ASM
extern int progressive_sequence; // progressive sequence
extern int picture_structure; // picture structure (3: a frame picture)
extern int top_field_first; // top field first
extern int repeat_first_field; // repeat first field
extern int frame_center_horizontal_offset[]; // the frame centre offsets
extern int frame_center_vertical_offset[];
extern char D_00495538[]; // "picture_display_extension", the first marker bit's label
extern char D_00495568[]; // the second marker bit's label
int Get_Bits(int bits); // reads that many bits from the bit reader
void marker_bit(char* label); // checks a marker bit

// Parses an MPEG-2 picture display extension (picture_display_extension in DevvyDont's decomp; name kept func_): the
// number of frame centre offsets depends on the sequence and picture structure, each one is two 16-bit values.
void picture_display_extension(void)
{
    int n;
    int i;
    if (progressive_sequence != 0) {
        if (repeat_first_field == 0) {
            n = 1;
        } else {
            n = top_field_first != 0 ? 3 : 2;
        }
    } else if (picture_structure != 3) {
        n = 1;
    } else {
        n = repeat_first_field != 0 ? 3 : 2;
    }
    for (i = 0; i < n; i++) {
        frame_center_horizontal_offset[i] = Get_Bits(0x10);
        marker_bit(D_00495538);
        frame_center_vertical_offset[i] = Get_Bits(0x10);
        marker_bit(D_00495568);
    }
}
#endif
