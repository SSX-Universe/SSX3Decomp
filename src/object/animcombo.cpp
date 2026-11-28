#include "common.h"
#include "object/animcombo.h"

INCLUDE_ASM("object/animcombo", __14cAnimComboNodeiP15tInstanceRecordPC18tMakeAnimComboData);

INCLUDE_ASM("object/animcombo", __14cAnimComboNodeiP14cBxReplayFrame);

INCLUDE_ASM("object/animcombo", _$_14cAnimComboNode);

INCLUDE_ASM("object/animcombo", updateNode__14cAnimComboNode);

INCLUDE_ASM("object/animcombo", updateIntersectInfo__14cAnimComboNodeR14tIntersectInfo);

INCLUDE_ASM("object/animcombo", signal__14cAnimComboNodeif);

INCLUDE_ASM("object/animcombo", setComboXform__14cAnimComboNode);

INCLUDE_ASM("object/animcombo", loseFocus__14cAnimComboNode);
#ifdef SKIP_ASM
// The node is only released once the second animation has finished with it.
void cAnimComboNode::loseFocus()
{
    if (!AnimComplete2) {
        cInstanceNode::loseFocus();
    }
}
#endif

INCLUDE_ASM("object/animcombo", writeToReplayFrame__14cAnimComboNodeP14cBxReplayFrame);

INCLUDE_ASM("object/animcombo", cacheFrame__14cAnimComboNode);

