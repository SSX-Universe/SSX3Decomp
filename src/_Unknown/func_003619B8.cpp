#include "common.h"
#include "object/parentmodifier.h"

INCLUDE_ASM("_Unknown/func_003619B8", update__15cParentModifier);
#ifdef SKIP_ASM
void cParentModifier::update()
{
    RootTransformDirty = true;
}
#endif
