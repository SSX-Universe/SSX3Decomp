#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "objnode.h"
#endif
#include "object/objnode.h"

// Out-of-line copies of the inlines in object/objnode.h (#pragma implementation).
INCLUDE_ASM("_Unknown/cTypeObjNode", update__12cTypeObjNode);
#ifdef SKIP_ASM
// Empty in the base class (slot name from the PSP vtable).
void cTypeObjNode::update()
{
}
#endif

INCLUDE_ASM("_Unknown/cTypeObjNode", render__12cTypeObjNode);
#ifdef SKIP_ASM
// Empty in the base class (slot name from the PSP vtable).
void cTypeObjNode::render()
{
}
#endif

INCLUDE_ASM("_Unknown/cTypeObjNode", shouldRebound__12cTypeObjNode);
#ifdef SKIP_ASM
bool cTypeObjNode::shouldRebound()
{
    return true;
}
#endif

INCLUDE_ASM("_Unknown/cTypeObjNode", isType__C12cTypeObjNodei);
#ifdef SKIP_ASM
bool cTypeObjNode::isType(int type) const
{
    return ObjNodeType == type;
}
#endif

INCLUDE_ASM("_Unknown/cTypeObjNode", getType__C12cTypeObjNode);

INCLUDE_ASM("_Unknown/cTypeObjNode", setRootTransformDirty__12cTypeObjNode);

INCLUDE_ASM("_Unknown/cTypeObjNode", isRootTransformDirty__C12cTypeObjNode);

INCLUDE_ASM("_Unknown/cTypeObjNode", resetRootTransformDirty__12cTypeObjNode);
