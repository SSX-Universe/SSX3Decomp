#include "common.h"
#include "wscript/wscriptargs.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/MakeDeadFadeFunc", MakeDeadFadeFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Gives an instance (the argument's, or the script's own) its DeadFade behaviour.
luno::cLunoVar MakeDeadFadeFunc(int numArgs, luno::cLunoCArg* args)
{
    static tMakeDeadFadeData sDefaults = tMakeDeadFadeData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {
        luno::kLunoVarInt, luno::kLunoVarInt, luno::kLunoVarFloat, luno::kLunoVarFloat};
    tMakeDeadFadeData data;
    tMakeDeadFadeData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    tInstanceRecord* inst = GetScriptInstance(params->InstId);
    if (inst == 0) {
        return D_004C9098;
    }
    if (inst->m_pActiveNode != 0 && checkActiveNode(inst->m_pActiveNode, 22, params)) {
        return D_004C9098;
    }
    new ("DeadFade", 0x20000000, 0)
        cDeadFadeNode(1, inst, params, 0);
    return D_004C9098;
}
#endif
