#include "common.h"
#include "object/railmodifier.h"
#include "object/physicsmodifier.h"
#include "object/transformmodifier.h"
#include "object/effectmodifier.h"
#include "object/movenode.h"
#include "object/modifierblock.h"

INCLUDE_ASM("_Unknown/cMoveNode_getParentMesh", getParentMesh__C9cMoveNode);
#ifdef SKIP_ASM
// The root transform modifier's mesh, or 0 without one.
int cMoveNode::getParentMesh() const
{
    if (ModifierBlock != 0) {
        cTransformModifier* modifier = ModifierBlock->getTransformModifier();
        if (modifier != 0) {
            return modifier->getMesh();
        }
    }
    return 0;
}
#endif
