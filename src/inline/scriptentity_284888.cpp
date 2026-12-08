// Out-of-line copies of the inlines in scriptentity.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_00284880.
#include "common.h"
#include "scripter/scriptentity.h"

INCLUDE_ASM("inline/scriptentity_284888", IsMatchingEntity__13cScriptEntityP19cScriptPlayerEntityi);
#ifdef SKIP_ASM
bool cScriptEntity::IsMatchingEntity(cScriptPlayerEntity* pEntity, int type)
{
    return true;
}
#endif
