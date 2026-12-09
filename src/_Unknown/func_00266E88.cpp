#include "common.h"
#include "online/voipman.h"

extern "C" void func_003F6B50(void); // a C function (src/_UnknownLib)

INCLUDE_ASM("_Unknown/func_00266E88", func_00266E88__FPv);
#ifdef SKIP_ASM
// Turns the voice off when a session exists and the voice is on (+0x4), and clears the voice-on word.
void func_00266E88(void* voip)
{
    int* words = static_cast<int*>(voip);
    if (words[0] != 0 && words[1] != 0) {
        func_003F6B50();
        words[1] = 0;
    }
}
#endif
