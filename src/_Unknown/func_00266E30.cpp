#include "common.h"
#include "dirtysock.h"
#include "online/voipman.h"

INCLUDE_ASM("_Unknown/func_00266E30", voipStartSession__FPv);
#ifdef SKIP_ASM
// Starts the VoIP session (IopRpcVoipStartSession) when connected, not yet started and the level is at least 10.
void voipStartSession(void* voip)
{
    cVoipMan* self = static_cast<cVoipMan*>(voip);
    if (self->Unknown0 != 0 && self->Unknown4 == 0 && gVoipLevel >= 10) {
        IopRpcVoipStartSession();
        self->Unknown4 = 1;
    }
}
#endif
