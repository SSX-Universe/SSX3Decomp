#include "common.h"
#include "scripter/scriptobjevent.h"

INCLUDE_ASM("_Unknown/func_002808D8", IsMatchingEntity__15cScriptObjEventP19cScriptPlayerEntityi);
#ifdef SKIP_ASM
// PSP: the entity argument is unused; only type 7 matches.
bool cScriptObjEvent::IsMatchingEntity(cScriptPlayerEntity* entity, int type)
{
    if (type == 7) {
        return true;
    }
    return false;
}
#endif
