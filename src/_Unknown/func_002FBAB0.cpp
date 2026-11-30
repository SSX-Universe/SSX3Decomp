#include "common.h"
#include "wscript/wscriptargs.h"
#include "object/floatingnode.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/func_002FBAB0", MakeFloatingFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Gives an instance (the argument's, or the script's own) its Floating behaviour.
luno::cLunoVar MakeFloatingFunc(int numArgs, luno::cLunoCArg* args)
{
    static tMakeFloatingData sDefaults = tMakeFloatingData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {
        luno::kLunoVarInt, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat,
        luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat};
    tMakeFloatingData data;
    tMakeFloatingData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    tInstanceRecord* inst = GetScriptInstance(params->InstId);
    if (inst == 0) {
        return D_004C9098;
    }
    if (inst->m_pActiveNode != 0 && checkActiveNode(inst->m_pActiveNode, 14, params)) {
        return D_004C9098;
    }
    new ("Floating", 0x20000000, 0)
        cFloatingNode(1, inst, params);
    return D_004C9098;
}
#endif
