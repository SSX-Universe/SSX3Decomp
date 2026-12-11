#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B2440", Update_Temporal_Reference_Tacking_Data);
#ifdef SKIP_ASM
extern char D_00509648[];
extern char* D_0050A088[];
extern int temporal_reference[];
extern int picture_coding_type[];
extern int D_0044C378[];
extern int D_0044C37C[];
extern int D_0044C380[];
extern int D_0044C3C8[];
extern int D_0044C3CC[];
extern int True_Framenum[];

void Update_Temporal_Reference_Tacking_Data(void)
{
    if (D_0050A088[0] != D_00509648) {
        return;
    }
    if (picture_coding_type[0] != 3) {
        int previous = D_0044C3CC[0];
        if (temporal_reference[0] != previous) {
            if (D_0044C3C8[0]) {
                D_0044C3C8[0] = 0;
                D_0044C378[0] += 0x400;
            }
            if (temporal_reference[0] < previous && !D_0044C380[0]) {
                D_0044C3C8[0] = 1;
            }
            D_0044C380[0] = 0;
            D_0044C3CC[0] = temporal_reference[0];
        }
    }
    True_Framenum[0] = D_0044C378[0] + temporal_reference[0];
    if (D_0044C3C8[0] && D_0044C3CC[0] >= temporal_reference[0]) {
        True_Framenum[0] += 0x400;
    }
    D_0044C37C[0] = D_0044C37C[0] < True_Framenum[0] ? True_Framenum[0] : D_0044C37C[0];
}
#endif
