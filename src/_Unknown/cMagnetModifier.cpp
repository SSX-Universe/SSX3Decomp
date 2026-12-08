#include "common.h"
#include "object/magnetmodifier.h"

INCLUDE_ASM("_Unknown/cMagnetModifier", _$_15cMagnetModifier);
#ifdef SKIP_ASM
cMagnetModifier::~cMagnetModifier() {}
#endif

INCLUDE_ASM("_Unknown/cMagnetModifier", isRootTransformDirty__C15cMagnetModifier);
#ifdef SKIP_ASM
bool cMagnetModifier::isRootTransformDirty() const
{
    return RootTransformDirty != 0;
}
#endif

INCLUDE_ASM("_Unknown/cMagnetModifier", hasIntersect__C15cMagnetModifier);
#ifdef SKIP_ASM
bool cMagnetModifier::hasIntersect() const
{
    return true;
}
#endif

INCLUDE_ASM("_Unknown/cMagnetModifier", getBoundBox__C15cMagnetModifier);
#ifdef SKIP_ASM
const tBoundBox* cMagnetModifier::getBoundBox() const
{
    return &BoundBox;
}
#endif

INCLUDE_ASM("_Unknown/cMagnetModifier", setBoundBox__15cMagnetModifierRC9tBoundBox);
#ifdef SKIP_ASM
void cMagnetModifier::setBoundBox(const tBoundBox& box)
{
    BoundBox = box;
}
#endif

INCLUDE_ASM("_Unknown/cMagnetModifier", getRadius__C15cMagnetModifier);
#ifdef SKIP_ASM
float cMagnetModifier::getRadius() const
{
    return Radius;
}
#endif

INCLUDE_ASM("_Unknown/cMagnetModifier", setRadius__15cMagnetModifierf);
#ifdef SKIP_ASM
void cMagnetModifier::setRadius(float radius)
{
}
#endif

INCLUDE_ASM("_Unknown/cMagnetModifier", getTransformType__C15cMagnetModifier);
#ifdef SKIP_ASM
int cMagnetModifier::getTransformType() const
{
    return 6;
}
#endif

INCLUDE_ASM("_Unknown/cMagnetModifier", getRootTransform__15cMagnetModifier);
#ifdef SKIP_ASM
const t4Matrix* cMagnetModifier::getRootTransform()
{
    if (RootTransformDirty) {
        updateRootTransform();
    }
    return &Transform;
}
#endif
