#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "parentmodifier.h"
#endif
#include "object/parentmodifier.h"

// An inline destructor (object/parentmodifier.h); this is its out-of-line copy.
INCLUDE_ASM("_Unknown/cParentModifier", _$_15cParentModifier);

INCLUDE_ASM("_Unknown/cParentModifier", update__15cParentModifier);
#ifdef SKIP_ASM
void cParentModifier::update()
{
    RootTransformDirty = true;
}
#endif

INCLUDE_ASM("_Unknown/cParentModifier", getMesh__C15cParentModifier);
#ifdef SKIP_ASM
int cParentModifier::getMesh() const
{
    return Mesh;
}
#endif

INCLUDE_ASM("_Unknown/cParentModifier", getTransformType__C15cParentModifier);
#ifdef SKIP_ASM
int cParentModifier::getTransformType() const
{
    return 4;
}
#endif
