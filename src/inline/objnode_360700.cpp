// Out-of-line copies of the inlines in objnode.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow object/uvscrollmodifier.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "objnode.h"
#endif
#include "object/objnode.h"

INCLUDE_ASM("inline/objnode_360700", __8cObjNode);

INCLUDE_ASM("inline/objnode_360700", update__8cObjNode);

INCLUDE_ASM("inline/objnode_360700", apply__8cObjNode);

INCLUDE_ASM("inline/objnode_360700", render__8cObjNode);

INCLUDE_ASM("inline/objnode_360700", renderModel__8cObjNodePC8t4Matrixi);

INCLUDE_ASM("inline/objnode_360700", compare__C8cObjNodeP8cObjNode);

INCLUDE_ASM("inline/objnode_360700", equal__C8cObjNodeP8cObjNode);

INCLUDE_ASM("inline/objnode_360700", getSortIndex__C8cObjNode);

INCLUDE_ASM("inline/objnode_360700", hasParent__C8cObjNode);

INCLUDE_ASM("inline/objnode_360700", isType__C8cObjNodei);

INCLUDE_ASM("inline/objnode_360700", getSectionId__8cObjNode);

INCLUDE_ASM("inline/objnode_360700", writeToReplayFrame__8cObjNodeP14cBxReplayFrame);

INCLUDE_ASM("inline/objnode_360700", readFromReplayFrame__8cObjNodeP14cBxReplayFrame);

INCLUDE_ASM("inline/objnode_360700", update__12cTypeObjNode);

INCLUDE_ASM("inline/objnode_360700", render__12cTypeObjNode);

INCLUDE_ASM("inline/objnode_360700", shouldRebound__12cTypeObjNode);

INCLUDE_ASM("inline/objnode_360700", isType__C12cTypeObjNodei);

INCLUDE_ASM("inline/objnode_360700", getType__C12cTypeObjNode);

INCLUDE_ASM("inline/objnode_360700", setRootTransformDirty__12cTypeObjNode);

INCLUDE_ASM("inline/objnode_360700", isRootTransformDirty__C12cTypeObjNode);

INCLUDE_ASM("inline/objnode_360700", resetRootTransformDirty__12cTypeObjNode);

INCLUDE_ASM("inline/objnode_360700", getObjNodeCount__12cTypeObjNodei);

INCLUDE_ASM("inline/objnode_360700", compare__C12cSortObjNodeP8cObjNode);

INCLUDE_ASM("inline/objnode_360700", equal__C12cSortObjNodeP8cObjNode);

INCLUDE_ASM("inline/objnode_360700", getSortIndex__C12cSortObjNode);

INCLUDE_ASM("inline/objnode_360700", init__12cSortObjNode);

INCLUDE_ASM("inline/objnode_360700", nextSortIndex__12cSortObjNode);

INCLUDE_ASM("inline/objnode_360700", nextNoSortIndex__12cSortObjNode);

INCLUDE_ASM("inline/objnode_360700", getStaticSortIndex__12cSortObjNode);

INCLUDE_ASM("inline/objnode_360700", getStaticNoSortIndex__12cSortObjNode);

INCLUDE_ASM("inline/objnode_360700", setStaticSortIndex__12cSortObjNodei);

INCLUDE_ASM("inline/objnode_360700", setStaticNoSortIndex__12cSortObjNodei);
