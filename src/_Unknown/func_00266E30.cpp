#include "common.h"
#include "online/voipman.h"

extern "C" void func_003F6B20();

INCLUDE_ASM("_Unknown/func_00266E30", func_00266E30__FPv);
#ifdef SKIP_ASM
// Starts the VoIP session (func_003F6B20) when connected, not yet started and the level is at least 10.
void func_00266E30(void* voip)
{
    cVoipMan* self = static_cast<cVoipMan*>(voip);
    if (self->Unknown0 != 0 && self->Unknown4 == 0 && D_004A33F8 >= 10) {
        func_003F6B20();
        self->Unknown4 = 1;
    }
}
#endif
