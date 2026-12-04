#include "common.h"
#include "wscript/wscriptargs.h"
#include "object/particlenode.h"

INCLUDE_ASM("_Unknown/func_00306CB0", MultiParticleInstFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Adds an instance to (or removes it from) one of the multi-particle manager's effects.
luno::cLunoVar MultiParticleInstFunc(int numArgs, luno::cLunoCArg* args)
{
    static tMultiParticleInstData sDefaults = tMultiParticleInstData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarInt, luno::kLunoVarInt, luno::kLunoVarInt,
                                                luno::kLunoVarNil};
    tMultiParticleInstData data;
    tMultiParticleInstData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    tInstanceRecord* inst = GetScriptInstance(params->InstId);
    if (inst != 0) {
        if (params->Cmd == 0) {
            cMultiParticleMan::TheMultiParticleMan->addInst(params->Id, inst->m_RID);
        } else {
            cMultiParticleMan::TheMultiParticleMan->remInst(params->Id, inst->m_RID);
        }
    }
    return D_004C9098;
}
#endif
