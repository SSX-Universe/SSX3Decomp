// Out-of-line copies of cBEInterface's inline virtuals in beintplayer.h (see docs/decomp_workflow.md, "Inline
// copies").
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "beintplayer.h"
#endif
#include "be/beintplayer.h"

INCLUDE_ASM("inline/beintplayer_15BB00", submit__12cBEInterface);

INCLUDE_ASM("inline/beintplayer_15BB00", discard__12cBEInterface);

INCLUDE_ASM("inline/beintplayer_15BB00", writeToReplayFrame__12cBEInterfaceP15cReplayFramePtr);

INCLUDE_ASM("inline/beintplayer_15BB00", readFromReplayFrame__12cBEInterfaceP15cReplayFramePtr);
