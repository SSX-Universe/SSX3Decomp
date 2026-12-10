#include "common.h"
#include "sound/speechsys.h"

INCLUDE_ASM("_Unknown/func_002AF8A8", func_002AF8A8__Fi);
#ifdef SKIP_ASM
int func_002AF8A8(int request)
{
    int result;
    if (!gSpeechEnabled)
        result = gpSpeechSys->SPEECH_FindBank(request);
    else
        result = -1;
    return result;
}
#endif
