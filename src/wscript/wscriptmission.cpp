#include "common.h"
#include "wscript/wscriptmission.h"
#include "wscript/wscriptman.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "ai/ai.h"
#include "ai/rider.h"

INCLUDE_ASM("wscript/wscriptmission", __15cWScriptMissionP11cWScriptManUiPC19tWScriptMissionDatai);

INCLUDE_ASM("wscript/wscriptmission", func_003071C8);

INCLUDE_ASM("wscript/wscriptmission", processStart__15cWScriptMission);
#ifdef SKIP_ASM
void cWScriptMission::processStart()
{
    SSXApp->getGame()->getAI()->getRider(Manager->getBeing())->flagEventMissionStart();
    cWScriptProcess::processStart();
}
#endif

INCLUDE_ASM("wscript/wscriptmission", func_00307240);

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

INCLUDE_RODATA("wscript/wscriptmission", D_00489A30);

