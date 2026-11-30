#include "common.h"
#include "wscript/wscriptargs.h"
#include "object/movenode.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/func_002FC0D0", MakeObjectFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Gives an instance (the argument's, or the script's own) its Object behaviour.
luno::cLunoVar MakeObjectFunc(int numArgs, luno::cLunoCArg* args)
{
    static tMakeObjectData sDefaults = tMakeObjectData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarInt, luno::kLunoVarInt, luno::kLunoVarInt};
    tMakeObjectData data;
    tMakeObjectData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    tInstanceRecord* inst = GetScriptInstance(params->InstId);
    if (inst == 0) {
        return D_004C9098;
    }
    if (inst->m_pActiveNode != 0 && checkActiveNode(inst->m_pActiveNode, 17, params)) {
        return D_004C9098;
    }
    new ("Object", 0x20000000, 0)
        cObjectNode(1, inst, params->Solid, params->ForceVisible != 0);
    return D_004C9098;
}
#endif
