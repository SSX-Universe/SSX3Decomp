#include "common.h"
#include "wscript/wscriptargs.h"
#include "object/animcombo.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/func_002FB270", MakeAnimComboFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Gives an instance (the argument's, or the script's own) its AnimCombo behaviour.
luno::cLunoVar MakeAnimComboFunc(int numArgs, luno::cLunoCArg* args)
{
    static tMakeAnimComboData sDefaults = tMakeAnimComboData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {
        luno::kLunoVarInt, luno::kLunoVarInt, luno::kLunoVarInt, luno::kLunoVarFloat,
        luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat,
        luno::kLunoVarInt, luno::kLunoVarInt, luno::kLunoVarFloat, luno::kLunoVarFloat,
        luno::kLunoVarFloat, luno::kLunoVarInt};
    tMakeAnimComboData data;
    tMakeAnimComboData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    tInstanceRecord* inst = GetScriptInstance(params->InstId);
    if (inst == 0) {
        return D_004C9098;
    }
    if (inst->m_pActiveNode != 0 && checkActiveNode(inst->m_pActiveNode, 3, params)) {
        return D_004C9098;
    }
    new ("AnimCombo", 0x20000000, 0)
        cAnimComboNode(1, inst, params);
    return D_004C9098;
}
#endif
