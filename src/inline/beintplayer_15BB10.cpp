// Out-of-line copies of the inlines in beintplayer.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/beintreward_15BB00.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "beintplayer.h"
#endif
#include "be/beintplayer.h"

INCLUDE_ASM("inline/beintplayer_15BB10", writeToReplayFrame__12cBEInterfaceP15cReplayFramePtr);

INCLUDE_ASM("inline/beintplayer_15BB10", readFromReplayFrame__12cBEInterfaceP15cReplayFramePtr);
