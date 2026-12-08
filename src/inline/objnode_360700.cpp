// Out-of-line copies of the inlines in objnode.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_0035FE10.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "objnode.h"
#endif
#include "object/objnode.h"
// Out-of-line copies of the inlines in object/objnode.h (#pragma implementation).

INCLUDE_ASM("inline/objnode_360700", __8cObjNode);

INCLUDE_ASM("inline/objnode_360700", update__8cObjNode);
#ifdef SKIP_ASM
// Empty in the base class (slot name from the PSP vtable).
void cObjNode::update()
{
}
#endif

INCLUDE_ASM("inline/objnode_360700", apply__8cObjNode);
#ifdef SKIP_ASM
void cObjNode::apply() {}
#endif

INCLUDE_ASM("inline/objnode_360700", render__8cObjNode);
#ifdef SKIP_ASM
// Empty in the base class (slot name from the PSP vtable).
void cObjNode::render()
{
}
#endif

INCLUDE_ASM("inline/objnode_360700", renderModel__8cObjNodePC8t4Matrixi);
#ifdef SKIP_ASM
void cObjNode::renderModel(const t4Matrix *, int) {}
#endif

INCLUDE_ASM("inline/objnode_360700", compare__C8cObjNodeP8cObjNode);
#ifdef SKIP_ASM
bool cObjNode::compare(cObjNode* node) const
{
    return false;
}
#endif

INCLUDE_ASM("inline/objnode_360700", equal__C8cObjNodeP8cObjNode);
#ifdef SKIP_ASM
bool cObjNode::equal(cObjNode* node) const
{
    return false;
}
#endif

INCLUDE_ASM("inline/objnode_360700", getSortIndex__C8cObjNode);
#ifdef SKIP_ASM
unsigned int cObjNode::getSortIndex() const
{
    return 0;
}
#endif

INCLUDE_ASM("inline/objnode_360700", hasParent__C8cObjNode);
#ifdef SKIP_ASM
bool cObjNode::hasParent() const
{
    return false;
}
#endif

INCLUDE_ASM("inline/objnode_360700", isType__C8cObjNodei);
#ifdef SKIP_ASM
bool cObjNode::isType(int type) const
{
    return false;
}
#endif

INCLUDE_ASM("inline/objnode_360700", getSectionId__8cObjNode);
#ifdef SKIP_ASM
unsigned int cObjNode::getSectionId()
{
    return 0xFFFFFFFF;
}
#endif

INCLUDE_ASM("inline/objnode_360700", writeToReplayFrame__8cObjNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cObjNode::writeToReplayFrame(cBxReplayFrame *) {}
#endif

INCLUDE_ASM("inline/objnode_360700", readFromReplayFrame__8cObjNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cObjNode::readFromReplayFrame(cBxReplayFrame *) {}
#endif

INCLUDE_ASM("inline/objnode_360700", update__12cTypeObjNode);
#ifdef SKIP_ASM
// Empty in the base class (slot name from the PSP vtable).
void cTypeObjNode::update()
{
}
#endif

INCLUDE_ASM("inline/objnode_360700", render__12cTypeObjNode);
#ifdef SKIP_ASM
// Empty in the base class (slot name from the PSP vtable).
void cTypeObjNode::render()
{
}
#endif

INCLUDE_ASM("inline/objnode_360700", shouldRebound__12cTypeObjNode);
#ifdef SKIP_ASM
bool cTypeObjNode::shouldRebound()
{
    return true;
}
#endif

INCLUDE_ASM("inline/objnode_360700", isType__C12cTypeObjNodei);
#ifdef SKIP_ASM
bool cTypeObjNode::isType(int type) const
{
    return ObjNodeType == type;
}
#endif

INCLUDE_ASM("inline/objnode_360700", getType__C12cTypeObjNode);

INCLUDE_ASM("inline/objnode_360700", setRootTransformDirty__12cTypeObjNode);

INCLUDE_ASM("inline/objnode_360700", isRootTransformDirty__C12cTypeObjNode);

INCLUDE_ASM("inline/objnode_360700", resetRootTransformDirty__12cTypeObjNode);
