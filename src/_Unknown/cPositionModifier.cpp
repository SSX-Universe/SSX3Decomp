#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "parentmodifier.h"
#endif
#include "object/parentmodifier.h"

// An inline destructor (object/parentmodifier.h); this is its out-of-line copy.
INCLUDE_ASM("_Unknown/cPositionModifier", _$_17cPositionModifier);

INCLUDE_ASM("_Unknown/cPositionModifier", update__17cPositionModifier);
#ifdef SKIP_ASM
void cPositionModifier::update()
{
}
#endif

INCLUDE_ASM("_Unknown/cPositionModifier", isRootTransformDirty__C17cPositionModifier);
#ifdef SKIP_ASM
bool cPositionModifier::isRootTransformDirty() const
{
    return RootTransformDirty;
}
#endif

INCLUDE_ASM("_Unknown/cPositionModifier", getTransformType__C17cPositionModifier);
#ifdef SKIP_ASM
int cPositionModifier::getTransformType() const
{
    return 3;
}
#endif

INCLUDE_ASM("_Unknown/cPositionModifier", getBoundBox__C17cPositionModifier);
#ifdef SKIP_ASM
const tBoundBox* cPositionModifier::getBoundBox() const
{
    return &BoundBox;
}
#endif

INCLUDE_ASM("_Unknown/cPositionModifier", setBoundBox__17cPositionModifierRC9tBoundBox);
#ifdef SKIP_ASM
void cPositionModifier::setBoundBox(const tBoundBox& box)
{
    BoundBox = box;
}
#endif

INCLUDE_ASM("_Unknown/cPositionModifier", getRadius__C17cPositionModifier);
#ifdef SKIP_ASM
float cPositionModifier::getRadius() const
{
    return Radius;
}
#endif

INCLUDE_ASM("_Unknown/cPositionModifier", setRadius__17cPositionModifierf);
#ifdef SKIP_ASM
void cPositionModifier::setRadius(float radius)
{
    Radius = radius;
}
#endif

INCLUDE_ASM("_Unknown/cPositionModifier", getRootTransform__17cPositionModifier);
#ifdef SKIP_ASM
const t4Matrix* cPositionModifier::getRootTransform()
{
    if (RootTransformDirty) {
        updateRootTransform();
    }
    return &Transform;
}
#endif
