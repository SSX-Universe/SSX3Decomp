#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B16E0", group_of_pictures_header);
#ifdef SKIP_ASM
extern char D_00509648[];
extern char* D_0050A088[];
extern int D_0044C378[];
extern int D_0044C37C[];
extern int D_0044C380[];
extern int drop_flag[];
extern int D_0050962C[];
extern int D_00509630[];
extern int D_00509634[];
extern int D_00509638[];
extern int closed_gop[];
extern int broken_link[];
extern char D_00495468[];

int Get_Bits(int bits);
void marker_bit(char* label);
void extension_and_user_data(void);

void group_of_pictures_header(void)
{
    if (D_0050A088[0] == D_00509648) {
        D_0044C378[0] = D_0044C37C[0] + 1;
        D_0044C380[0] = 1;
    }
    drop_flag[0] = Get_Bits(1);
    D_0050962C[0] = Get_Bits(5);
    D_00509630[0] = Get_Bits(6);
    marker_bit(D_00495468);
    D_00509634[0] = Get_Bits(6);
    D_00509638[0] = Get_Bits(6);
    closed_gop[0] = Get_Bits(1);
    broken_link[0] = Get_Bits(1);
    extension_and_user_data();
}
#endif
