#include "common.h"
#include "scripter/ssxscriptengine.h"

INCLUDE_ASM("_Unknown/cSSXScriptEngine_2849C8", IsVideoEngineBusy__10cVidEngine);
#ifdef SKIP_ASM
bool cVidEngine::IsVideoEngineBusy()
{
    return mpPlayer != 0;
}
#endif

INCLUDE_ASM("_Unknown/cSSXScriptEngine_2849C8", IsVideoEnginePlaying__10cVidEngine);
#ifdef SKIP_ASM
int cVidEngine::IsVideoEnginePlaying()
{
    return mIsPlaying;
}
#endif

INCLUDE_ASM("_Unknown/cSSXScriptEngine_2849C8", IsNISActive__16cSSXScriptEngine);

INCLUDE_ASM("_Unknown/cSSXScriptEngine_2849C8", GetActiveNIS__16cSSXScriptEngine);
#ifdef SKIP_ASM
int cSSXScriptEngine::GetActiveNIS()
{
    return mPlayingNISList;
}
#endif

INCLUDE_ASM("_Unknown/cSSXScriptEngine_2849C8", IsBankAvailable__16cSSXScriptEnginei);
#ifdef SKIP_ASM
bool cSSXScriptEngine::IsBankAvailable(int bank)
{
    return mScriptDataBanks[bank].asyncHandle == 0 && mScriptDataBanks[bank].dataBankHandle == 0;
}
#endif
