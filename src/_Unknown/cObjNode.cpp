#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "objnode.h"
#endif
#include "object/objnode.h"

// Out-of-line copies of the inlines in object/objnode.h (#pragma implementation).
INCLUDE_ASM("_Unknown/cObjNode", __8cObjNode);

INCLUDE_ASM("_Unknown/cObjNode", update__8cObjNode);
#ifdef SKIP_ASM
// Empty in the base class (slot name from the PSP vtable).
void cObjNode::update()
{
}
#endif

INCLUDE_ASM("_Unknown/cObjNode", apply__8cObjNode);
#ifdef SKIP_ASM
void cObjNode::apply() {}
#endif

INCLUDE_ASM("_Unknown/cObjNode", render__8cObjNode);
#ifdef SKIP_ASM
// Empty in the base class (slot name from the PSP vtable).
void cObjNode::render()
{
}
#endif

INCLUDE_ASM("_Unknown/cObjNode", renderModel__8cObjNodePC8t4Matrixi);
#ifdef SKIP_ASM
void cObjNode::renderModel(const t4Matrix *, int) {}
#endif

INCLUDE_ASM("_Unknown/cObjNode", compare__C8cObjNodeP8cObjNode);
#ifdef SKIP_ASM
bool cObjNode::compare(cObjNode* node) const
{
    return false;
}
#endif

INCLUDE_ASM("_Unknown/cObjNode", equal__C8cObjNodeP8cObjNode);
#ifdef SKIP_ASM
bool cObjNode::equal(cObjNode* node) const
{
    return false;
}
#endif

INCLUDE_ASM("_Unknown/cObjNode", getSortIndex__C8cObjNode);
#ifdef SKIP_ASM
unsigned int cObjNode::getSortIndex() const
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/cObjNode", hasParent__C8cObjNode);
#ifdef SKIP_ASM
bool cObjNode::hasParent() const
{
    return false;
}
#endif

INCLUDE_ASM("_Unknown/cObjNode", isType__C8cObjNodei);
#ifdef SKIP_ASM
bool cObjNode::isType(int type) const
{
    return false;
}
#endif

INCLUDE_ASM("_Unknown/cObjNode", getSectionId__8cObjNode);
#ifdef SKIP_ASM
unsigned int cObjNode::getSectionId()
{
    return 0xFFFFFFFF;
}
#endif

INCLUDE_ASM("_Unknown/cObjNode", writeToReplayFrame__8cObjNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cObjNode::writeToReplayFrame(cBxReplayFrame *) {}
#endif

INCLUDE_ASM("_Unknown/cObjNode", readFromReplayFrame__8cObjNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cObjNode::readFromReplayFrame(cBxReplayFrame *) {}
#endif
