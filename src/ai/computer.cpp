#include "common.h"
#include "ai/computer.h"

INCLUDE_ASM("ai/computer", __9cComputerb);

INCLUDE_ASM("ai/computer", Init__9cComputer);

INCLUDE_ASM("ai/computer", func_00108F88);

INCLUDE_ASM("ai/computer", func_00108FA8);

INCLUDE_ASM("ai/computer", func_0010A768);

INCLUDE_ASM("ai/computer", func_0010A898);

INCLUDE_ASM("ai/computer", func_0010A8E8);

INCLUDE_ASM("ai/computer", func_0010A960);

INCLUDE_ASM("ai/computer", func_0010AA70);

INCLUDE_ASM("ai/computer", func_0010AD78);

INCLUDE_ASM("ai/computer", func_0010AED8);

INCLUDE_ASM("ai/computer", func_0010B0E8);

INCLUDE_ASM("ai/computer", func_0010B250);

INCLUDE_ASM("ai/computer", func_0010B590);

INCLUDE_ASM("ai/computer", func_0010B750);

INCLUDE_ASM("ai/computer", func_0010B790);

INCLUDE_ASM("ai/computer", func_0010B980);

INCLUDE_ASM("ai/computer", func_0010BB18);

INCLUDE_ASM("ai/computer", func_0010BBF8);

INCLUDE_ASM("ai/computer", func_0010BC98);

INCLUDE_ASM("ai/computer", func_0010BD10);

INCLUDE_ASM("ai/computer", func_0010BFA8);

INCLUDE_ASM("ai/computer", func_0010C0A8);

INCLUDE_ASM("ai/computer", func_0010C140);

INCLUDE_ASM("ai/computer", func_0010C1D0);

INCLUDE_ASM("ai/computer", func_0010C258);

INCLUDE_ASM("ai/computer", func_0010C320);

INCLUDE_ASM("ai/computer", func_0010C3B8);

INCLUDE_ASM("ai/computer", func_0010C450);

INCLUDE_ASM("ai/computer", func_0010C4F8);

INCLUDE_ASM("ai/computer", updateRiderDifficulty__9cComputer);

INCLUDE_ASM("ai/computer", func_0010C9A8);

INCLUDE_ASM("ai/computer", initRiderDifficulty__9cComputer);
#ifdef SKIP_ASM
void cComputer::initRiderDifficulty()
{
    updateRiderDifficulty();
}
#endif

INCLUDE_ASM("ai/computer", func_0010CAD8);

INCLUDE_ASM("ai/computer", func_0010CBE0);

INCLUDE_ASM("ai/computer", func_0010CD20);

INCLUDE_ASM("ai/computer", func_0010CF68);

INCLUDE_ASM("ai/computer", resetCounters__9cComputer);
#ifdef SKIP_ASM
// Forgets which grabs, uber grabs and tweaks were used recently.
void cComputer::resetCounters()
{
    for (int i = 0; i < 15; i++) {
        GrabHistoryCounter[i] = 0;
        UberHistoryCounter[i] = 0;
        TweakHistoryCounter[i] = 0;
    }
}
#endif

INCLUDE_ASM("ai/computer", func_0010D1A0);

INCLUDE_ASM("ai/computer", func_0010D410);

INCLUDE_ASM("ai/computer", func_0010D870);

INCLUDE_ASM("ai/computer", func_0010D8F8);

INCLUDE_ASM("ai/computer", func_0010D938);

INCLUDE_ASM("ai/computer", func_0010D990);

INCLUDE_ASM("ai/computer", func_0010D9E8);

INCLUDE_ASM("ai/computer", func_0010DA10);

INCLUDE_ASM("ai/computer", func_0010DBF0);

INCLUDE_ASM("ai/computer", func_0010DEB0);

INCLUDE_ASM("ai/computer", func_0010DEF0);

INCLUDE_ASM("ai/computer", func_0010E028);

INCLUDE_ASM("ai/computer", func_0010E098);

INCLUDE_ASM("ai/computer", func_0010E228);

INCLUDE_ASM("ai/computer", func_0010E2E8);

INCLUDE_ASM("ai/computer", func_0010E3A8);

INCLUDE_ASM("ai/computer", func_0010E468);

INCLUDE_ASM("ai/computer", func_0010E558);

INCLUDE_ASM("ai/computer", func_0010E5D8);

INCLUDE_ASM("ai/computer", func_0010E770);

INCLUDE_ASM("ai/computer", func_0010E7D0);

INCLUDE_ASM("ai/computer", func_0010E830);

INCLUDE_ASM("ai/computer", func_0010E8B8);

INCLUDE_ASM("ai/computer", func_0010E910);

INCLUDE_ASM("ai/computer", func_0010EB30);

INCLUDE_ASM("ai/computer", func_0010F1C0);

INCLUDE_ASM("ai/computer", func_0010F280);

INCLUDE_ASM("ai/computer", func_0010F2B8);

INCLUDE_ASM("ai/computer", func_0010F2D8);

INCLUDE_ASM("ai/computer", func_0010F338);

INCLUDE_ASM("ai/computer", func_0010F398);

INCLUDE_ASM("ai/computer", func_0010F3B8);

INCLUDE_ASM("ai/computer", func_0010F560);

INCLUDE_ASM("ai/computer", func_0010F878);

INCLUDE_ASM("ai/computer", func_0010F998);

INCLUDE_ASM("ai/computer", func_0010FBF0);

INCLUDE_ASM("ai/computer", func_0010FC30);

