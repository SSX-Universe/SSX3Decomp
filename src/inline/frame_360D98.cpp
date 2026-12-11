// Out-of-line copies of the inlines in frame.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/railmodifier_360D40.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "frame.h"
#endif
#include "replay/frame.h"

INCLUDE_ASM("inline/frame_360D98", getFrameStartTick__C12cReplayFrame);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in replay/frame.h (#pragma implementation).
#endif
