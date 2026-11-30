#include "common.h"
#include "wscript/wscriptargs.h"
#include "object/animteeter.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/func_002FB498", MakeAnimTeeterFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Gives an instance (the argument's, or the script's own) its AnimTeeter behaviour.
luno::cLunoVar MakeAnimTeeterFunc(int numArgs, luno::cLunoCArg* args)
{
    static tMakeAnimTeeterData sDefaults = tMakeAnimTeeterData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {
        luno::kLunoVarInt, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat,
        luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarInt,
        luno::kLunoVarFloat, luno::kLunoVarFloat};
    tMakeAnimTeeterData data;
    tMakeAnimTeeterData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    tInstanceRecord* inst = GetScriptInstance(params->InstId);
    if (inst == 0) {
        return D_004C9098;
    }
    if (inst->m_pActiveNode != 0 && checkActiveNode(inst->m_pActiveNode, 4, params)) {
        return D_004C9098;
    }
    new ("AnimTeeter", 0x20000000, 0)
        cAnimTeeterNode(1, inst, params);
    return D_004C9098;
}
#endif
