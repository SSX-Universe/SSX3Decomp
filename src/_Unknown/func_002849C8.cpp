#include "common.h"
#include "scripter/ssxscriptengine.h"

INCLUDE_ASM("_Unknown/func_002849C8", IsVideoEngineBusy__10cVidEngine);
#ifdef SKIP_ASM
bool cVidEngine::IsVideoEngineBusy()
{
    return mpPlayer != 0;
}
#endif
