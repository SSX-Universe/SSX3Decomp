#include "common.h"
#include "main/game.h"
#include "bx/appman.h"
#include "fe/messagecenter.h"

// This unit's .sdata: the message centre's state words (no source names) and a texture name nothing reads.
char D_004A20B0[] = "ps2tri";
char* D_004A20B8 = D_004A20B0;
int gLastMessageUpdateTick = 0;
int gMessageCenterOpen = 0;
int gMessageCenterSeriesMode = 0;
int gMessageCategoriesInit = 0;
unsigned int gNetworkErrorMessage = 0xFFFFFFFF;

INCLUDE_ASM("_Unknown/func_001E1458", updateMessages__Fv);
#ifdef SKIP_ASM
void updateMessages()
{
    if (gMessageCenterOpen == 0) {
        if (gMessageCategoriesInit == 0) {
            gMessageCategoriesInit = 1;
            initMessageCategories();
        }
        int tick = cAppMan::TheAppMan->Tick;
        if (tick - gLastMessageUpdateTick > 600) {
            postDueCategoryMessages(1);
            gLastMessageUpdateTick = tick;
        }
    }
}
#endif
