// Out-of-line copies of the inlines in animcombo.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/railmannode_361D78.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "animcombo.h"
#endif
#include "object/animcombo.h"

INCLUDE_ASM("inline/animcombo_361D88", getNodeState__14cAnimComboNode);

#include "object/animcombo.h"

INCLUDE_ASM("inline/animcombo_361D88", getAnimDir__C14cAnimComboNode);
#ifdef SKIP_ASM
// The direction of whichever animation is playing.
int cAnimComboNode::getAnimDir() const
{
    if (AnimActive2) {
        return AnimSpeed2 >= 0.0f ? 1 : -1;
    }
    return AnimSpeed >= 0.0f ? 1 : -1;
}
#endif
