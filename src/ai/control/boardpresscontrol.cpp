#include "common.h"
#include "ai/control/boardpresscontrol.h"

INCLUDE_ASM("ai/control/boardpresscontrol", gainFocus__18cBoardPressControl13eControlState);
#ifdef SKIP_ASM
void cBoardPressControl::gainFocus(eControlState prev)
{
    State = 0;
    JumpHeldSec = 0.0f;
    BalanceSec = 0.0f;
    OffBalanceSec = 0.0f;
    PressTimer = 0.0f;
    IsOllieHeld = false;
}
#endif

INCLUDE_ASM("ai/control/boardpresscontrol", update__18cBoardPressControlRC14tBoardPressCmd);

INCLUDE_ASM("ai/control/boardpresscontrol", loseFocus__18cBoardPressControl13eControlState);
#ifdef SKIP_ASM
void cBoardPressControl::loseFocus(eControlState next)
{
    PressMode = kPM_None;
    {
        cRider* rider = this;
        rider->BoardPressBal.Rate = 1.0f / 60.0f;
        rider->BoardPressBal.Terminus = 0.0f;
    }
    {
        cRider* rider = this;
        rider->BoardPressInto.Rate = 2.0f * (1.0f / 60.0f);
        rider->BoardPressInto.Terminus = 0.0f;
    }
}
#endif

INCLUDE_ASM("ai/control/boardpresscontrol", func_0012FEC8);

INCLUDE_ASM("ai/control/boardpresscontrol", func_0012FFF8);

INCLUDE_ASM("ai/control/boardpresscontrol", func_00130228);

INCLUDE_ASM("ai/control/boardpresscontrol", func_001303E0);

INCLUDE_ASM("ai/control/boardpresscontrol", func_001304D0__18cBoardPressControl);
#ifdef SKIP_ASM
void cBoardPressControl::func_001304D0()
{
    State = 1;
}
#endif

INCLUDE_ASM("ai/control/boardpresscontrol", func_001304E0);

INCLUDE_ASM("ai/control/boardpresscontrol", func_001306B0);

INCLUDE_ASM("ai/control/boardpresscontrol", func_001307B8);

INCLUDE_ASM("ai/control/boardpresscontrol", func_001308D8);

INCLUDE_ASM("ai/control/boardpresscontrol", func_00130DD0);

INCLUDE_ASM("ai/control/boardpresscontrol", func_00131200);

INCLUDE_ASM("ai/control/boardpresscontrol", func_00131348);

INCLUDE_ASM("ai/control/boardpresscontrol", func_001313A8);

INCLUDE_ASM("ai/control/boardpresscontrol", func_00131428);

