// Out-of-line copies of the inlines in riderhandler.h and computer.h (see docs/decomp_workflow.md, "Inline copies").
// In retail they follow inline/riderhandler_142A50.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "riderhandler.h"
#pragma implementation "computer.h"
#endif
#include "ai/computer.h"

INCLUDE_ASM("inline/computer_143FF0", _getMotionState__C13cRiderHandler);

INCLUDE_ASM("inline/computer_143FF0", _getControlState__C13cRiderHandler);

INCLUDE_ASM("inline/computer_143FF0", setInput__9cComputerP6cInput);

INCLUDE_ASM("inline/computer_143FF0", getCurrentTarget__9cComputer);

INCLUDE_ASM("inline/computer_143FF0", isAboutToRail__C9cComputerf);

INCLUDE_ASM("inline/computer_143FF0", setCruiseLogic__9cComputeri);
