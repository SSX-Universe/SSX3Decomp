#include "common.h"
#include "object/railmodifier.h"
#include "object/instancenode.h"
#include "util/objectinterface.h"
#include "intersect/bxnash.h"
#include "replay/frameptr.h"

INCLUDE_ASM("object/railmodifier", add__9cRailLinkP9cRailLink);
#ifdef SKIP_ASM
// Inserts the link directly after this one.
void cRailLink::add(cRailLink* link)
{
    if (Next) {
        Next->Prev = link;
    }
    link->Prev = this;
    link->Next = Next;
    Next = link;
}
#endif

INCLUDE_ASM("object/railmodifier", append__9cRailLinkP9cRailLink);
#ifdef SKIP_ASM
// Links link in at the end of this list.
void cRailLink::append(cRailLink* link)
{
    cRailLink* last = this;
    while (last->Next) {
        last = last->Next;
    }
    link->Next = 0;
    link->Prev = last;
    last->Next = link;
}
#endif

INCLUDE_ASM("object/railmodifier", unlink__9cRailLink);
#ifdef SKIP_ASM
void cRailLink::unlink()
{
    if (Next) {
        Next->Prev = Prev;
    }
    if (Prev) {
        Prev->Next = Next;
    }
    Next = 0;
    Prev = 0;
}
#endif

INCLUDE_ASM("object/railmodifier", __13cRailModifierRC12tAddRailDataP15tInstanceRecord);

INCLUDE_ASM("object/railmodifier", func_0035BA88);

INCLUDE_ASM("object/railmodifier", _$_13cRailModifier);

INCLUDE_ASM("object/railmodifier", updateBoundBox__13cRailModifier);
#ifdef SKIP_ASM
// Takes the instance node's bounds, grown by 100 on every side.
void cRailModifier::updateBoundBox()
{
    if (Instance->m_pActiveNode->hasBoundBox()) {
        BoundBox = *Instance->m_pActiveNode->getBoundBox();
        BoundBox.expand(100.0f);
    }
}
#endif

INCLUDE_ASM("object/railmodifier", buildXform__13cRailModifier);

INCLUDE_ASM("object/railmodifier", update__13cRailModifier);
#ifdef SKIP_ASM
// Recomputes the bounds and moves the rail's octree node to match.
void cRailModifier::update()
{
    tBoundBox oldBox = BoundBox;
    const tBoundBox& box = BoundBox;
    updateBoundBox();
    cObjectInterface::getNash()->movenode(nash::kNodeType2, Node, box, oldBox);
}
#endif

INCLUDE_ASM("object/railmodifier", writeToReplayFrame__13cRailModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRailModifier::writeToReplayFrame(cBxReplayFrame* data)
{
    const cRailModifierState* state = this;
    data->write(reinterpret_cast<const char*>(state), sizeof(cRailModifierState));
    data->writeReplayInstance(Instance);
}
#endif

INCLUDE_RODATA("object/railmodifier", D_0048EA60);

INCLUDE_ASM("object/railmodifier", func_0035C5A0);

INCLUDE_ASM("object/railmodifier", splineIntersect__13cRailModifierRC8t4VectorN21UiRbRfP14tIntersectInfo);

