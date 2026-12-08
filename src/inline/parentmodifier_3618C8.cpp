// Out-of-line copies of the inlines in parentmodifier.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/floatingnode_361768.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "parentmodifier.h"
#endif
#include "object/parentmodifier.h"
// An inline destructor (object/parentmodifier.h); this is its out-of-line copy.

INCLUDE_ASM("inline/parentmodifier_3618C8", _$_17cPositionModifier);

INCLUDE_ASM("inline/parentmodifier_3618C8", update__17cPositionModifier);
#ifdef SKIP_ASM
void cPositionModifier::update()
{
}
#endif

INCLUDE_ASM("inline/parentmodifier_3618C8", isRootTransformDirty__C17cPositionModifier);
#ifdef SKIP_ASM
bool cPositionModifier::isRootTransformDirty() const
{
    return RootTransformDirty;
}
#endif

INCLUDE_ASM("inline/parentmodifier_3618C8", getTransformType__C17cPositionModifier);
#ifdef SKIP_ASM
int cPositionModifier::getTransformType() const
{
    return 3;
}
#endif

INCLUDE_ASM("inline/parentmodifier_3618C8", getBoundBox__C17cPositionModifier);
#ifdef SKIP_ASM
const tBoundBox* cPositionModifier::getBoundBox() const
{
    return &BoundBox;
}
#endif

INCLUDE_ASM("inline/parentmodifier_3618C8", setBoundBox__17cPositionModifierRC9tBoundBox);
#ifdef SKIP_ASM
void cPositionModifier::setBoundBox(const tBoundBox& box)
{
    BoundBox = box;
}
#endif

INCLUDE_ASM("inline/parentmodifier_3618C8", getRadius__C17cPositionModifier);
#ifdef SKIP_ASM
float cPositionModifier::getRadius() const
{
    return Radius;
}
#endif

INCLUDE_ASM("inline/parentmodifier_3618C8", setRadius__17cPositionModifierf);
#ifdef SKIP_ASM
void cPositionModifier::setRadius(float radius)
{
    Radius = radius;
}
#endif

INCLUDE_ASM("inline/parentmodifier_3618C8", getRootTransform__17cPositionModifier);
#ifdef SKIP_ASM
const t4Matrix* cPositionModifier::getRootTransform()
{
    if (RootTransformDirty) {
        updateRootTransform();
    }
    return &Transform;
}
#endif

INCLUDE_ASM("inline/parentmodifier_3618C8", _$_15cParentModifier);

INCLUDE_ASM("inline/parentmodifier_3618C8", update__15cParentModifier);
#ifdef SKIP_ASM
void cParentModifier::update()
{
    RootTransformDirty = true;
}
#endif

INCLUDE_ASM("inline/parentmodifier_3618C8", getMesh__C15cParentModifier);
#ifdef SKIP_ASM
int cParentModifier::getMesh() const
{
    return Mesh;
}
#endif

INCLUDE_ASM("inline/parentmodifier_3618C8", getTransformType__C15cParentModifier);
#ifdef SKIP_ASM
int cParentModifier::getTransformType() const
{
    return 4;
}
#endif

INCLUDE_ASM("inline/parentmodifier_3618C8", setParent__15cParentModifierP15tInstanceRecord);
