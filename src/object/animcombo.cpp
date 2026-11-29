#include "common.h"
#include "object/animcombo.h"
#include "bx/memman.h"
#include "bx/replayframe.h"

INCLUDE_ASM("object/animcombo", __14cAnimComboNodeiP15tInstanceRecordPC18tMakeAnimComboData);

INCLUDE_ASM("object/animcombo", __14cAnimComboNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cAnimComboNode::cAnimComboNode(const int id, cBxReplayFrame* data) : cAnimObjectNode(id, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cAnimComboNodeState*>(this)), sizeof(cAnimComboNodeState));
    ComboXform = new ("ComboXform", 0x20000000, 0) t4Matrix[NumAnimMeshes];
    setComboXform();
}
#endif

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
#ifdef SKIP_ASM
void cAnimComboNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cAnimObjectNode::writeToReplayFrame(data);
    data->write(reinterpret_cast<const char*>(static_cast<cAnimComboNodeState*>(this)), sizeof(cAnimComboNodeState));
}
#endif

INCLUDE_ASM("object/animcombo", cacheFrame__14cAnimComboNode);

