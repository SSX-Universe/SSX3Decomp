#include "common.h"
#include "wscript/wscriptargs.h"
#include "object/meshanimnode.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/MakeMeshAnimFunc", MakeMeshAnimFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Gives an instance (the argument's, or the script's own) its MeshAnim behaviour.
luno::cLunoVar MakeMeshAnimFunc(int numArgs, luno::cLunoCArg* args)
{
    static tMakeMeshAnimData sDefaults = tMakeMeshAnimData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {
        luno::kLunoVarInt, luno::kLunoVarInt, luno::kLunoVarFloat, luno::kLunoVarFloat,
        luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat,
        luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat, luno::kLunoVarFloat,
        luno::kLunoVarFloat, luno::kLunoVarInt, luno::kLunoVarInt};
    tMakeMeshAnimData data;
    tMakeMeshAnimData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    tInstanceRecord* inst = GetScriptInstance(params->InstId);
    if (inst == 0) {
        return D_004C9098;
    }
    if (inst->m_pActiveNode != 0 && checkActiveNode(inst->m_pActiveNode, 11, params)) {
        return D_004C9098;
    }
    new ("MeshAnim", 0x20000000, 0)
        cMeshAnimNode(1, inst, params, cWScriptMan::TheWScriptMan->CollideInfo, 0);
    return D_004C9098;
}
#endif
