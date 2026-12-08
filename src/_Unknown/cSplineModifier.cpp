#include "common.h"
#include "object/splinemodifier.h"

INCLUDE_ASM("_Unknown/cSplineModifier", _$_15cSplineModifier);
#ifdef SKIP_ASM
cSplineModifier::~cSplineModifier()
{
}
#endif

INCLUDE_ASM("_Unknown/cSplineModifier", isComplete__15cSplineModifier);
#ifdef SKIP_ASM
bool cSplineModifier::isComplete()
{
    return State.Complete;
}
#endif

INCLUDE_ASM("_Unknown/cSplineModifier", clearComplete__15cSplineModifier);
#ifdef SKIP_ASM
void cSplineModifier::clearComplete()
{
    State.Complete = false;
}
#endif

INCLUDE_ASM("_Unknown/cSplineModifier", getBoundBox__C15cSplineModifier);
#ifdef SKIP_ASM
const tBoundBox* cSplineModifier::getBoundBox() const
{
    return &State.BoundBox;
}
#endif

INCLUDE_ASM("_Unknown/cSplineModifier", setBoundBox__15cSplineModifierRC9tBoundBox);
#ifdef SKIP_ASM
void cSplineModifier::setBoundBox(const tBoundBox& box)
{
    State.BoundBox = box;
}
#endif

INCLUDE_ASM("_Unknown/cSplineModifier", getRadius__C15cSplineModifier);
#ifdef SKIP_ASM
float cSplineModifier::getRadius() const
{
    return State.Radius;
}
#endif

INCLUDE_ASM("_Unknown/cSplineModifier", setRadius__15cSplineModifierf);
#ifdef SKIP_ASM
void cSplineModifier::setRadius(float radius)
{
    State.Radius = radius;
}
#endif

INCLUDE_ASM("_Unknown/cSplineModifier", isRootTransformDirty__C15cSplineModifier);
#ifdef SKIP_ASM
bool cSplineModifier::isRootTransformDirty() const
{
    return State.RootTransformDirty;
}
#endif

INCLUDE_ASM("_Unknown/cSplineModifier", getRootTransform__15cSplineModifier);
#ifdef SKIP_ASM
const t4Matrix* cSplineModifier::getRootTransform()
{
    if (State.RootTransformDirty) {
        updateRootTransform();
    }
    return &Transform;
}
#endif

INCLUDE_ASM("_Unknown/cSplineModifier", getTransformType__C15cSplineModifier);
#ifdef SKIP_ASM
int cSplineModifier::getTransformType() const
{
    return 1;
}
#endif
