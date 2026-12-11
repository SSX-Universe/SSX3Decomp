#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B17A8", picture_header);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x430];
    int Unknown430;
} tUnknown0050A088;

extern tUnknown0050A088* D_0050A088[];
extern int temporal_reference[];
extern unsigned int picture_coding_type[];
extern int vbv_delay[];
extern int full_pel_forward_vector[];
extern int forward_f_code[];
extern int full_pel_backward_vector[];
extern int backward_f_code[];

int Get_Bits(int bits);
void extra_bit_information(void);
void extension_and_user_data(void);
void Update_Temporal_Reference_Tacking_Data(void);

void picture_header(void)
{
    D_0050A088[0]->Unknown430 = 0;
    temporal_reference[0] = Get_Bits(0xA);
    picture_coding_type[0] = Get_Bits(3);
    vbv_delay[0] = Get_Bits(0x10);
    if (picture_coding_type[0] - 2 < 2) {
        full_pel_forward_vector[0] = Get_Bits(1);
        forward_f_code[0] = Get_Bits(3);
    }
    if (picture_coding_type[0] == 3) {
        full_pel_backward_vector[0] = Get_Bits(1);
        backward_f_code[0] = Get_Bits(3);
    }
    extra_bit_information();
    extension_and_user_data();
    Update_Temporal_Reference_Tacking_Data();
}
#endif
