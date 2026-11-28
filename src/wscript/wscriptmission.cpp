#include "common.h"
#include "sound/ssxaudio.h"
#include "sound/audiointerface.h"
#include "wscript/wscriptmission.h"
#include "be/be.h"
#include "be/beintmission.h"
#include "wscript/wscriptman.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "ai/ai.h"
#include "ai/rider.h"

INCLUDE_ASM("wscript/wscriptmission", __15cWScriptMissionP11cWScriptManUiPC19tWScriptMissionDatai);
#ifdef SKIP_ASM
cWScriptMission::cWScriptMission(cWScriptMan* manager, unsigned int processId, const tWScriptMissionData* data, int sortKey)
    : cWScriptProcess(manager, processId, data)
{
    Scope = data->MissionScope;
    SortKey = sortKey;
    for (int i = 0; i < 4; i++) {
        MissionScriptCode[i] = Manager->getScriptCode(data->MissionScriptId[i]);
    }
}
#endif

INCLUDE_ASM("wscript/wscriptmission", _$_15cWScriptMission);
#ifdef SKIP_ASM
cWScriptMission::~cWScriptMission()
{
}
#endif

INCLUDE_ASM("wscript/wscriptmission", processStart__15cWScriptMission);
#ifdef SKIP_ASM
void cWScriptMission::processStart()
{
    SSXApp->getGame()->getAI()->getRider(Manager->getBeing())->flagEventMissionStart();
    cWScriptProcess::processStart();
}
#endif

INCLUDE_ASM("wscript/wscriptmission", processComplete__15cWScriptMission);
#ifdef SKIP_ASM
void cWScriptMission::processComplete()
{
    if (Manager->isProcessActive(this)) {
        processEnd();
        missionPass();
        cAudioInterface::bxAudio()->func_0029D8E0();
    }
}
#endif

INCLUDE_ASM("wscript/wscriptmission", missionRestart__15cWScriptMission);
#ifdef SKIP_ASM
void cWScriptMission::missionRestart()
{
    if (State == 2) {
        processEnd();
    }
    processStart();
}
#endif

INCLUDE_RODATA("wscript/wscriptmission", _vt$15cWScriptMission);

INCLUDE_ASM("wscript/wscriptmission", missionPass__15cWScriptMission);

INCLUDE_ASM("wscript/wscriptmission", missionFail__15cWScriptMission);
#ifdef SKIP_ASM
// Makes the mission available again and runs its fail script (or the world update), then ends it.
void cWScriptMission::missionFail()
{
    cBEMissionInterface* missions = static_cast<cBEMissionInterface*>(cBE::getBE()->getInterface(kInt_Mission));
    if (!missions->isMissionAvailable(ProcessId)) {
        missions->setIsAvailable(ProcessId, true);
    }
    if (MissionScriptCode[2] != 0) {
        Manager->runScriptCode(this, MissionScriptCode[2]);
    } else {
        missionUpdateWorld();
    }
    if (State == 2) {
        end();
    }
}
#endif

INCLUDE_ASM("wscript/wscriptmission", missionUpdateWorld__15cWScriptMission);
#ifdef SKIP_ASM
void cWScriptMission::missionUpdateWorld()
{
    if (MissionScriptCode[3] != 0) {
        Manager->runScriptCode(this, MissionScriptCode[3]);
    }
}
#endif

