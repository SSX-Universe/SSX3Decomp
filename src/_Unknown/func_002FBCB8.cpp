#include "common.h"
#include "wscript/wscriptargs.h"
#include "object/animobject.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/func_002FBCB8", MakeAnimObjectFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Gives an instance (the argument's, or the script's own) its AnimObject behaviour.
luno::cLunoVar MakeAnimObjectFunc(int numArgs, luno::cLunoCArg* args)
{
    static tMakeAnimObjectData sDefaults = tMakeAnimObjectData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {
        luno::kLunoVarInt, luno::kLunoVarInt, luno::kLunoVarInt, luno::kLunoVarFloat,
        luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat,
        luno::kLunoVarInt, luno::kLunoVarInt};
    tMakeAnimObjectData data;
    tMakeAnimObjectData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    tInstanceRecord* inst = GetScriptInstance(params->InstId);
    if (inst == 0) {
        return D_004C9098;
    }
    if (inst->m_pActiveNode != 0 && checkActiveNode(inst->m_pActiveNode, 1, params)) {
        return D_004C9098;
    }
    new ("AnimObject", 0x20000000, 0)
        cAnimObjectNode(1, static_cast<tObjNodeType>(1), inst, params);
    return D_004C9098;
}
#endif
