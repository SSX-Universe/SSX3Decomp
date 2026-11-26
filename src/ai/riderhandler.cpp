#include "common.h"
#include "ai/riderhandler.h"

INCLUDE_ASM("ai/riderhandler", __13cRiderHandler);

INCLUDE_ASM("ai/riderhandler", _setMotionState__13cRiderHandler12eMotionState);
#ifdef SKIP_ASM
// Leaving the old state is told the new one, entering the new state is told the old one.
void cRiderHandler::_setMotionState(eMotionState state)
{
    loseMotionState(state);
    eMotionState previous = MotionState;
    MotionState = state;
    gainMotionState(previous);
}
#endif

INCLUDE_ASM("ai/riderhandler", loseMotionState__13cRiderHandler12eMotionState);

INCLUDE_ASM("ai/riderhandler", gainMotionState__13cRiderHandler12eMotionState);

INCLUDE_ASM("ai/riderhandler", stepMotion__13cRiderHandler);

INCLUDE_ASM("ai/riderhandler", func_001114A0);

INCLUDE_ASM("ai/riderhandler", _setControlState__13cRiderHandler13eControlState);
#ifdef SKIP_ASM
void cRiderHandler::_setControlState(eControlState state)
{
    loseControlState(state);
    eControlState previous = ControlState;
    ControlState = state;
    gainControlState(previous);
}
#endif

INCLUDE_ASM("ai/riderhandler", loseControlState__13cRiderHandler13eControlState);

INCLUDE_ASM("ai/riderhandler", gainControlState__13cRiderHandler13eControlState);

INCLUDE_ASM("ai/riderhandler", func_00111728);

INCLUDE_ASM("ai/riderhandler", func_00111830);

INCLUDE_ASM("ai/riderhandler", _getControlStateName__C13cRiderHandler);
#ifdef SKIP_ASM
// The bound lets CS_Num through, one past the end of the table, as retail does.
const char* cRiderHandler::_getControlStateName() const
{
    return ControlState >= 0 && ControlState <= CS_Num ? ControlStateNames[ControlState] : " -- Invalid -- ";
}
#endif

