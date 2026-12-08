#include "common.h"
#include "object/splinemodifier.h"
#include "object/instancenode.h"

INCLUDE_ASM("_Unknown/cMultiSplineModifier", getBoundBox__C20cMultiSplineModifier);
#ifdef SKIP_ASM
const tBoundBox* cMultiSplineModifier::getBoundBox() const
{
    return &Nodes[0].BoundBox;
}
#endif

INCLUDE_ASM("_Unknown/cMultiSplineModifier", setBoundBox__20cMultiSplineModifierRC9tBoundBox);
#ifdef SKIP_ASM
void cMultiSplineModifier::setBoundBox(const tBoundBox& box)
{
    Nodes->BoundBox = box;
}
#endif

INCLUDE_ASM("_Unknown/cMultiSplineModifier", func_00361C08);

INCLUDE_ASM("_Unknown/cMultiSplineModifier", getRadius__C20cMultiSplineModifier);
#ifdef SKIP_ASM
float cMultiSplineModifier::getRadius() const
{
    return Radius;
}
#endif

INCLUDE_ASM("_Unknown/cMultiSplineModifier", setRadius__20cMultiSplineModifierf);
#ifdef SKIP_ASM
void cMultiSplineModifier::setRadius(float radius)
{
    Radius = radius;
}
#endif

INCLUDE_ASM("_Unknown/cMultiSplineModifier", getRootTransform__20cMultiSplineModifier);
#ifdef SKIP_ASM
const t4Matrix* cMultiSplineModifier::getRootTransform()
{
    if (RootTransformDirty) {
        updateRootTransform();
    }
    return &NodeInst[0]->m_fmTransform;
}
#endif

INCLUDE_ASM("_Unknown/cMultiSplineModifier", getTransformType__C20cMultiSplineModifier);
#ifdef SKIP_ASM
int cMultiSplineModifier::getTransformType() const
{
    return 2;
}
#endif
