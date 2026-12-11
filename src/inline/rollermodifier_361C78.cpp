// Out-of-line copies of the inlines in rollermodifier.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/cMultiSplineModifier.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "rollermodifier.h"
#endif
#include "object/rollermodifier.h"

INCLUDE_ASM("inline/rollermodifier_361C78", _$_15cRollerModifier);

INCLUDE_ASM("inline/rollermodifier_361C78", shouldRebound__15cRollerModifier);

INCLUDE_ASM("inline/rollermodifier_361C78", isComplete__15cRollerModifier);

INCLUDE_ASM("inline/rollermodifier_361C78", collide__15cRollerModifierPC12tCollideInfoPC14tIntersectInfo);

INCLUDE_ASM("inline/rollermodifier_361C78", runCollide__15cRollerModifieri);

INCLUDE_ASM("inline/rollermodifier_361C78", setBoundBox__15cRollerModifierRC9tBoundBox);

INCLUDE_ASM("inline/rollermodifier_361C78", getBoundBox__C15cRollerModifier);

INCLUDE_ASM("inline/rollermodifier_361C78", getRadius__C15cRollerModifier);

INCLUDE_ASM("inline/rollermodifier_361C78", setRadius__15cRollerModifierf);

INCLUDE_ASM("inline/rollermodifier_361C78", getRootTransform__15cRollerModifier);

INCLUDE_ASM("inline/rollermodifier_361C78", getRootTransform__15cRollerModifierP15tInstanceRecord);

INCLUDE_ASM("inline/rollermodifier_361C78", getTransformType__C15cRollerModifier);

INCLUDE_ASM("inline/rollermodifier_361C78", func_00361D48__FPc);
#ifdef SKIP_ASM
// Returns the word at +0x10 of its argument (a member getter; the class is not known).
int func_00361D48(char* self)
{
    return *reinterpret_cast<int*>(self + 0x10);
}
#endif
