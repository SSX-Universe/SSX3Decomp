// Out-of-line copies of the inlines in movenode.h (see src/inline/README.md). In retail they follow
// inline/frame_360D98.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "movenode.h"
#endif
#include "object/movenode.h"

INCLUDE_ASM("inline/movenode_360DA0", apply__9cMoveNode);

INCLUDE_ASM("inline/movenode_360DA0", updateAnimState__9cMoveNode);

INCLUDE_ASM("inline/movenode_360DA0", isMoveNode__9cMoveNode);

INCLUDE_ASM("inline/movenode_360DA0", updateRootTransform__9cMoveNode);

INCLUDE_ASM("inline/movenode_360DA0", getParentMesh__C9cMoveNode);

INCLUDE_ASM("inline/movenode_360DA0", getTransformModifier__C9cMoveNode);

INCLUDE_ASM("inline/movenode_360DA0", hasTextureMat__C9cMoveNode);

INCLUDE_ASM("inline/movenode_360DA0", hasMaterialBlock__C9cMoveNode);

INCLUDE_ASM("inline/movenode_360DA0", getMaterialBlock__C9cMoveNode);

INCLUDE_ASM("inline/movenode_360DA0", getTextureMat__C9cMoveNodeR8t4Matrix);

INCLUDE_ASM("inline/movenode_360DA0", remTransformModifier__9cMoveNode);

INCLUDE_ASM("inline/movenode_360DA0", remUVScrollModifier__9cMoveNode);

INCLUDE_ASM("inline/movenode_360DA0", remTexFlipModifier__9cMoveNode);

INCLUDE_ASM("inline/movenode_360DA0", remPhysicsModifier__9cMoveNode);

INCLUDE_ASM("inline/movenode_360DA0", remHaloModifier__9cMoveNode);

INCLUDE_ASM("inline/movenode_360DA0", remEffectModifier__9cMoveNode);

INCLUDE_ASM("inline/movenode_360DA0", fadeEffectModifier__9cMoveNode);

INCLUDE_ASM("inline/movenode_360DA0", _$_11cObjectNode);
