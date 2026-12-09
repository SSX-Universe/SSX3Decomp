// Out-of-line copies of the inlines in transformmodifier.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/boostnode_360AF0.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "transformmodifier.h"
#endif
#include "object/transformmodifier.h"

INCLUDE_ASM("inline/transformmodifier_360B00", _$_18cTransformModifier);

INCLUDE_ASM("inline/transformmodifier_360B00", update__18cTransformModifier);

INCLUDE_ASM("inline/transformmodifier_360B00", updateRootTransform__18cTransformModifier);

INCLUDE_ASM("inline/transformmodifier_360B00", postUpdate__18cTransformModifier);

INCLUDE_ASM("inline/transformmodifier_360B00", signal__18cTransformModifierif);

INCLUDE_ASM("inline/transformmodifier_360B00", isComplete__18cTransformModifier);

INCLUDE_ASM("inline/transformmodifier_360B00", clearComplete__18cTransformModifier);

INCLUDE_ASM("inline/transformmodifier_360B00", shouldRebound__18cTransformModifier);

INCLUDE_ASM("inline/transformmodifier_360B00", runCollide__18cTransformModifieri);

INCLUDE_ASM("inline/transformmodifier_360B00", collide__18cTransformModifierPC12tCollideInfoPC14tIntersectInfo);

INCLUDE_ASM("inline/transformmodifier_360B00", render__18cTransformModifier);

INCLUDE_ASM("inline/transformmodifier_360B00", getBoundBox__C18cTransformModifier);

INCLUDE_ASM("inline/transformmodifier_360B00", setBoundBox__18cTransformModifierRC9tBoundBox);

INCLUDE_ASM("inline/transformmodifier_360B00", getRadius__C18cTransformModifier);

INCLUDE_ASM("inline/transformmodifier_360B00", setRadius__18cTransformModifierf);

INCLUDE_ASM("inline/transformmodifier_360B00", getMesh__C18cTransformModifier);

INCLUDE_ASM("inline/transformmodifier_360B00", isRootTransformDirty__C18cTransformModifier);

INCLUDE_ASM("inline/transformmodifier_360B00", getRootTransform__18cTransformModifier);

INCLUDE_ASM("inline/transformmodifier_360B00", getRootTransform__18cTransformModifierP15tInstanceRecord);

INCLUDE_ASM("inline/transformmodifier_360B00", hasIntersect__C18cTransformModifier);

INCLUDE_ASM("inline/transformmodifier_360B00", intersect__18cTransformModifierR19cWorldIntersectTypeP14tIntersectInfoii);

INCLUDE_ASM("inline/transformmodifier_360B00", updateIntersectInfo__18cTransformModifierR14tIntersectInfo);

INCLUDE_ASM("inline/transformmodifier_360B00", getAnimMats__18cTransformModifierP15tInstanceRecord);

INCLUDE_ASM("inline/transformmodifier_360B00", updateOverlapSystem__18cTransformModifier);

INCLUDE_ASM("inline/transformmodifier_360B00", getParent__C18cTransformModifier);

INCLUDE_ASM("inline/transformmodifier_360B00", getTransformType__C18cTransformModifier);

INCLUDE_ASM("inline/transformmodifier_360B00", writeToReplayFrame__18cTransformModifierP14cBxReplayFrame);
