// Out-of-line copies of the inlines in objnode.h (see src/inline/README.md). In retail they follow
// _Unknown/func_003607E8.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "objnode.h"
#endif
#include "object/objnode.h"

INCLUDE_ASM("inline/objnode_360800", compare__C12cSortObjNodeP8cObjNode);

INCLUDE_ASM("inline/objnode_360800", equal__C12cSortObjNodeP8cObjNode);

INCLUDE_ASM("inline/objnode_360800", getSortIndex__C12cSortObjNode);

INCLUDE_ASM("inline/objnode_360800", init__12cSortObjNode);

INCLUDE_ASM("inline/objnode_360800", nextSortIndex__12cSortObjNode);

INCLUDE_ASM("inline/objnode_360800", nextNoSortIndex__12cSortObjNode);

INCLUDE_ASM("inline/objnode_360800", getStaticSortIndex__12cSortObjNode);

INCLUDE_ASM("inline/objnode_360800", getStaticNoSortIndex__12cSortObjNode);

INCLUDE_ASM("inline/objnode_360800", setStaticSortIndex__12cSortObjNodei);

INCLUDE_ASM("inline/objnode_360800", setStaticNoSortIndex__12cSortObjNodei);
