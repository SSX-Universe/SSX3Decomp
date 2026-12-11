#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B16E0", group_of_pictures_header);
#ifdef SKIP_ASM
extern char base[];
extern char* ld[];
extern int D_0044C378[];
extern int D_0044C37C[];
extern int D_0044C380[];
extern int drop_flag[];
extern int hour[];
extern int minute[];
extern int sec[];
extern int frame[];
extern int closed_gop[];
extern int broken_link[];
extern char D_00495468[];

int Get_Bits(int bits);
void marker_bit(char* label);
void extension_and_user_data(void);

void group_of_pictures_header(void)
{
    if (ld[0] == base) {
        D_0044C378[0] = D_0044C37C[0] + 1;
        D_0044C380[0] = 1;
    }
    drop_flag[0] = Get_Bits(1);
    hour[0] = Get_Bits(5);
    minute[0] = Get_Bits(6);
    marker_bit(D_00495468);
    sec[0] = Get_Bits(6);
    frame[0] = Get_Bits(6);
    closed_gop[0] = Get_Bits(1);
    broken_link[0] = Get_Bits(1);
    extension_and_user_data();
}
#endif
