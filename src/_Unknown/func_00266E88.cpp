#include "common.h"
#include "dirtysock.h"
#include "online/voipman.h"

INCLUDE_ASM("_Unknown/func_00266E88", voipStopSession__FPv);
#ifdef SKIP_ASM
// Turns the voice off when a session exists and the voice is on (+0x4), and clears the voice-on word.
void voipStopSession(void* voip)
{
    int* words = static_cast<int*>(voip);
    if (words[0] != 0 && words[1] != 0) {
        IopRpcVoipStopSession();
        words[1] = 0;
    }
}
#endif
