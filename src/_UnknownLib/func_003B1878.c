#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B1878", slice_header);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x420];
    int Unknown420;
    int Unknown424;
    int Unknown428;
    char Unknown42C[8];
    int Unknown434;
    int Unknown438;
    int Unknown43C;
} tUnknown0050A088;

extern tUnknown0050A088* D_0050A088[];
extern int vertical_size[];
extern unsigned char Non_Linear_quantizer_scale[];

int Get_Bits(int bits);
void extra_bit_information(void);

int slice_header(void)
{
    int result;
    int value;
    if (D_0050A088[0]->Unknown420 && vertical_size[0] > 0xAF0) {
        result = Get_Bits(3);
    } else {
        result = 0;
    }
    if (D_0050A088[0]->Unknown424 == 1) {
        D_0050A088[0]->Unknown434 = Get_Bits(7);
    }
    value = Get_Bits(5);
    D_0050A088[0]->Unknown438 = D_0050A088[0]->Unknown420
                                    ? (D_0050A088[0]->Unknown428 ? Non_Linear_quantizer_scale[value] : value << 1)
                                    : value;
    if (Get_Bits(1)) {
        D_0050A088[0]->Unknown43C = Get_Bits(1);
        Get_Bits(1);
        Get_Bits(6);
        extra_bit_information();
    } else {
        D_0050A088[0]->Unknown43C = 0;
    }
    return result;
}
#endif
