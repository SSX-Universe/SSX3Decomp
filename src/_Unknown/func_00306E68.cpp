#include "common.h"
#include "wscript/wscriptargs.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"

// .data
unsigned int D_00446980[4] = {0x1, 0x1, 0x1, 0x0};

INCLUDE_ASM("_Unknown/func_00306E68", CheckGateFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Script function: checks the rider's progress through the gates (cWScriptMan::checkGate of the previous, the
// checked and the next gate; 1 passed, 0 near, -1 missed) and plays world sound 92 at the checked gate when it
// passed. Returns the result (devvy: CheckGateFunc; no source name).
luno::cLunoVar CheckGateFunc(int numArgs, luno::cLunoCArg* args)
{
    static tCheckGateData sDefaults = tCheckGateData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarInt, luno::kLunoVarInt, luno::kLunoVarInt,
                                                luno::kLunoVarNil};
    tCheckGateData data;
    tCheckGateData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    int result = cWScriptMan::TheWScriptMan->checkGate(params->InstId1, params->InstId2, params->InstId3);
    if (result == 1) {
        tInstanceRecord* inst = cWorld::getTheWorld()->getInstanceResource(params->InstId2);
        if (inst != 0) {
            cAudioInterface::bxAudio()->WorldSound(inst, 0x5C);
        }
    }
    return luno::cLunoVar(result);
}
#endif
