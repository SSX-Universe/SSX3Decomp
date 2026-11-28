#include "common.h"
#include "object/splinemodifier.h"
#include "object/instancenode.h"

INCLUDE_ASM("_Unknown/cMultiSplineModifier_getRootTransform", getRootTransform__20cMultiSplineModifier);
#ifdef SKIP_ASM
const t4Matrix* cMultiSplineModifier::getRootTransform()
{
    if (RootTransformDirty) {
        updateRootTransform();
    }
    return &NodeInst[0]->m_fmTransform;
}
#endif
