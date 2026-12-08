// Out-of-line copies of the inlines in splinemodifier.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/avasplinemodifier_361AA8.
#include "common.h"
#include "object/splinemodifier.h"

INCLUDE_ASM("inline/splinemodifier_361B18", _$_15cSplineModifier);
#ifdef SKIP_ASM
cSplineModifier::~cSplineModifier()
{
}
#endif

INCLUDE_ASM("inline/splinemodifier_361B18", isComplete__15cSplineModifier);
#ifdef SKIP_ASM
bool cSplineModifier::isComplete()
{
    return State.Complete;
}
#endif

INCLUDE_ASM("inline/splinemodifier_361B18", clearComplete__15cSplineModifier);
#ifdef SKIP_ASM
void cSplineModifier::clearComplete()
{
    State.Complete = false;
}
#endif

INCLUDE_ASM("inline/splinemodifier_361B18", getBoundBox__C15cSplineModifier);
#ifdef SKIP_ASM
const tBoundBox* cSplineModifier::getBoundBox() const
{
    return &State.BoundBox;
}
#endif

INCLUDE_ASM("inline/splinemodifier_361B18", setBoundBox__15cSplineModifierRC9tBoundBox);
#ifdef SKIP_ASM
void cSplineModifier::setBoundBox(const tBoundBox& box)
{
    State.BoundBox = box;
}
#endif

INCLUDE_ASM("inline/splinemodifier_361B18", getRadius__C15cSplineModifier);
#ifdef SKIP_ASM
float cSplineModifier::getRadius() const
{
    return State.Radius;
}
#endif

INCLUDE_ASM("inline/splinemodifier_361B18", setRadius__15cSplineModifierf);
#ifdef SKIP_ASM
void cSplineModifier::setRadius(float radius)
{
    State.Radius = radius;
}
#endif

INCLUDE_ASM("inline/splinemodifier_361B18", isRootTransformDirty__C15cSplineModifier);
#ifdef SKIP_ASM
bool cSplineModifier::isRootTransformDirty() const
{
    return State.RootTransformDirty;
}
#endif

INCLUDE_ASM("inline/splinemodifier_361B18", getRootTransform__15cSplineModifier);
#ifdef SKIP_ASM
const t4Matrix* cSplineModifier::getRootTransform()
{
    if (State.RootTransformDirty) {
        updateRootTransform();
    }
    return &Transform;
}
#endif

INCLUDE_ASM("inline/splinemodifier_361B18", getTransformType__C15cSplineModifier);
#ifdef SKIP_ASM
int cSplineModifier::getTransformType() const
{
    return 1;
}
#endif
