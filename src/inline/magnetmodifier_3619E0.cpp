// Out-of-line copies of the inlines in magnetmodifier.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_003619D8.
#include "common.h"
#include "object/magnetmodifier.h"

INCLUDE_ASM("inline/magnetmodifier_3619E0", _$_15cMagnetModifier);
#ifdef SKIP_ASM
cMagnetModifier::~cMagnetModifier() {}
#endif

INCLUDE_ASM("inline/magnetmodifier_3619E0", isRootTransformDirty__C15cMagnetModifier);
#ifdef SKIP_ASM
bool cMagnetModifier::isRootTransformDirty() const
{
    return RootTransformDirty != 0;
}
#endif

INCLUDE_ASM("inline/magnetmodifier_3619E0", hasIntersect__C15cMagnetModifier);
#ifdef SKIP_ASM
bool cMagnetModifier::hasIntersect() const
{
    return true;
}
#endif

INCLUDE_ASM("inline/magnetmodifier_3619E0", getBoundBox__C15cMagnetModifier);
#ifdef SKIP_ASM
const tBoundBox* cMagnetModifier::getBoundBox() const
{
    return &BoundBox;
}
#endif

INCLUDE_ASM("inline/magnetmodifier_3619E0", setBoundBox__15cMagnetModifierRC9tBoundBox);
#ifdef SKIP_ASM
void cMagnetModifier::setBoundBox(const tBoundBox& box)
{
    BoundBox = box;
}
#endif

INCLUDE_ASM("inline/magnetmodifier_3619E0", getRadius__C15cMagnetModifier);
#ifdef SKIP_ASM
float cMagnetModifier::getRadius() const
{
    return Radius;
}
#endif

INCLUDE_ASM("inline/magnetmodifier_3619E0", setRadius__15cMagnetModifierf);
#ifdef SKIP_ASM
void cMagnetModifier::setRadius(float radius)
{
}
#endif

INCLUDE_ASM("inline/magnetmodifier_3619E0", getTransformType__C15cMagnetModifier);
#ifdef SKIP_ASM
int cMagnetModifier::getTransformType() const
{
    return 6;
}
#endif

INCLUDE_ASM("inline/magnetmodifier_3619E0", getRootTransform__15cMagnetModifier);
#ifdef SKIP_ASM
const t4Matrix* cMagnetModifier::getRootTransform()
{
    if (RootTransformDirty) {
        updateRootTransform();
    }
    return &Transform;
}
#endif
