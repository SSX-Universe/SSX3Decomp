#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B23A0", copyright_extension);
#ifdef SKIP_ASM
extern int copyright_flag[];
extern int copyright_identifier[];
extern int original_or_copy[];
extern int copyright_number_1[];
extern int copyright_number_2[];
extern int copyright_number_3[];
extern char D_00495630[];
extern char D_00495658[];
extern char D_00495688[];

int Get_Bits(int bits);
void marker_bit(char* label);

void copyright_extension(void)
{
    copyright_flag[0] = Get_Bits(1);
    copyright_identifier[0] = Get_Bits(8);
    original_or_copy[0] = Get_Bits(1);
    Get_Bits(7);
    marker_bit(D_00495630);
    copyright_number_1[0] = Get_Bits(0x14);
    marker_bit(D_00495658);
    copyright_number_2[0] = Get_Bits(0x16);
    marker_bit(D_00495688);
    copyright_number_3[0] = Get_Bits(0x16);
}
#endif
