// Out-of-line copies of the inlines in ssxscriptengine.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/scriptobj_2847C8.
#include "common.h"
#include "scripter/ssxscriptengine.h"

INCLUDE_ASM("inline/ssxscriptengine_2847E8", OnInSeqUpdate__15cBXScriptEngineP17cScriptPlayerMainff);
#ifdef SKIP_ASM
void cBXScriptEngine::OnInSeqUpdate(cScriptPlayerMain* pPlayer, float currFrame, float frameDelta) {}
#endif

INCLUDE_ASM("inline/ssxscriptengine_2847E8", OnInSeqPlayStopping__15cBXScriptEngineP17cScriptPlayerMain);
#ifdef SKIP_ASM
void cBXScriptEngine::OnInSeqPlayStopping(cScriptPlayerMain* pPlayer) {}
#endif

INCLUDE_ASM("inline/ssxscriptengine_2847E8", OnInSeqLoop__15cBXScriptEngineP17cScriptPlayerMain);
#ifdef SKIP_ASM
bool cBXScriptEngine::OnInSeqLoop(cScriptPlayerMain* pPlayer)
{
    return true;
}
#endif

INCLUDE_ASM("inline/ssxscriptengine_2847E8", OnInSeqRemoteDisconnect__15cBXScriptEngine);
#ifdef SKIP_ASM
void cBXScriptEngine::OnInSeqRemoteDisconnect() {}
#endif

INCLUDE_ASM("inline/ssxscriptengine_2847E8", OnInSeqRemoteMessageSend__15cBXScriptEnginePCci);
#ifdef SKIP_ASM
void cBXScriptEngine::OnInSeqRemoteMessageSend(const char* message, int size) {}
#endif

INCLUDE_ASM("inline/ssxscriptengine_2847E8", IsInSeqReadyForRemotePlayCommands__15cBXScriptEngineRi);
#ifdef SKIP_ASM
bool cBXScriptEngine::IsInSeqReadyForRemotePlayCommands(int&)
{
    return true;
}
#endif

INCLUDE_ASM("inline/ssxscriptengine_2847E8", GetScriptDatabaseSize__15cBXScriptEngine);
#ifdef SKIP_ASM
int cBXScriptEngine::GetScriptDatabaseSize()
{
    return mScriptDatabaseSize;
}
#endif

INCLUDE_ASM("inline/ssxscriptengine_2847E8", OnDataUnavailable__15cBXScriptEnginei);
#ifdef SKIP_ASM
// The base class has no data to fetch.
bool cBXScriptEngine::OnDataUnavailable(int scriptDataIndex)
{
    return false;
}
#endif

INCLUDE_ASM("inline/ssxscriptengine_2847E8", OnPendingDataCancelled__15cBXScriptEnginei);
#ifdef SKIP_ASM
void cBXScriptEngine::OnPendingDataCancelled(int dataIdentifier) {}
#endif

INCLUDE_ASM("inline/ssxscriptengine_2847E8", OnScriptDataReleased__15cBXScriptEnginei);
#ifdef SKIP_ASM
void cBXScriptEngine::OnScriptDataReleased(int dataIdentifier) {}
#endif

INCLUDE_ASM("inline/ssxscriptengine_2847E8", OnStartScript__15cBXScriptEngineP17cScriptPlayerMainiPv);
#ifdef SKIP_ASM
void cBXScriptEngine::OnStartScript(cScriptPlayerMain* pPlayer, int scriptIndex, void* pUserData) {}
#endif

INCLUDE_ASM("inline/ssxscriptengine_2847E8", OnStopScript__15cBXScriptEngineP17cScriptPlayerMainiPv);
#ifdef SKIP_ASM
void cBXScriptEngine::OnStopScript(cScriptPlayerMain* pPlayer, int scriptIndex, void* pUserData) {}
#endif

INCLUDE_ASM("inline/ssxscriptengine_2847E8", OnReleaseRequest__15cBXScriptEngineiPv);
#ifdef SKIP_ASM
void cBXScriptEngine::OnReleaseRequest(int requestHandle, void* pUserData) {}
#endif
