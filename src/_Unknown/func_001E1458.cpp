#include "common.h"
#include "main/game.h"
#include "bx/appman.h"
#include "fe/messagecenter.h"

// This unit's .sdata: the message centre's state words (no source names) and a texture name nothing reads.
char D_004A20B0[] = "ps2tri";
char* D_004A20B8 = D_004A20B0;
int D_004A20BC = 0;
int D_004A20C0 = 0;
int D_004A20C4 = 0;
int D_004A20C8 = 0;
unsigned int D_004A20CC = 0xFFFFFFFF;

INCLUDE_ASM("_Unknown/func_001E1458", updateMessages__Fv);
#ifdef SKIP_ASM
void updateMessages()
{
    if (D_004A20C0 == 0) {
        if (D_004A20C8 == 0) {
            D_004A20C8 = 1;
            initMessageCategories();
        }
        int tick = cAppMan::TheAppMan->Tick;
        if (tick - D_004A20BC > 600) {
            func_001E14C0(1);
            D_004A20BC = tick;
        }
    }
}
#endif
