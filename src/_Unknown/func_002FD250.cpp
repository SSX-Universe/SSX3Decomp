#include "common.h"
#include "wscript/wscriptargs.h"

INCLUDE_ASM("_Unknown/func_002FD250", AddRollerFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Gives a moving instance a roller, with the script's current intersection and collision info.
luno::cLunoVar AddRollerFunc(int numArgs, luno::cLunoCArg* args)
{
    static tAddRollerData sDefaults = tAddRollerData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarInt, luno::kLunoVarFloat, luno::kLunoVarFloat,
                                                luno::kLunoVarFloat, luno::kLunoVarInt};
    tAddRollerData data;
    tAddRollerData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    tInstanceRecord* inst = GetScriptInstance(params->InstId);
    cMoveNode* node = static_cast<cMoveNode*>(inst->m_pActiveNode);
    if (node != 0 && node->isMoveNode()) {
        node->addRoller(*params, cWScriptMan::TheWScriptMan->IntersectInfo, cWScriptMan::TheWScriptMan->CollideInfo);
    }
    return D_004C9098;
}
#endif
