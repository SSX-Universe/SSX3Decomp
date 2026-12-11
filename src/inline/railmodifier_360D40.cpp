// Out-of-line copies of the inlines in railmodifier.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/effectmodifier_360C98.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "railmodifier.h"
#endif
#include "object/railmodifier.h"

INCLUDE_ASM("inline/railmodifier_360D40", _$_9cRailLink);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in object/railmodifier.h (#pragma implementation).
#endif

#include "object/railmodifier.h"

INCLUDE_ASM("inline/railmodifier_360D40", writeToReplayFrame__9cRailLinkP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRailLink::writeToReplayFrame(cBxReplayFrame* data) {}
#endif
