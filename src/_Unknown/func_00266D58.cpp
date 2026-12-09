#include "common.h"
#include "be/be.h"
#include "be/beintoption.h"
#include "dirtysock.h"
#include "online/voipman.h"

extern "C" void func_003F6AB8(unsigned int address, int port, int port2); // connects the voice module to a peer
extern "C" void func_003F6C10(int level, int unknown);                     // sets the voice level

INCLUDE_ASM("_Unknown/func_00266D58", func_00266D58__FPvUi);
#ifdef SKIP_ASM
// Connects voice chat to a peer once (DevvyDont's cVoipMan_connect, structure only): connects to the address on
// ports 6000/6000, marks it connected, applies the voice level (85 as the second value), then turns the voice off
// when the level is below 10, or on when bit 18 of the first option word is set.
void func_00266D58(void* voip, unsigned int address)
{
    int* words = static_cast<int*>(voip);
    if (words[0] == 0) {
        func_003F6AB8(address, 6000, 6000);
        int level = D_004A33F8;
        words[0] = 1;
        func_003F6C10(level, 85);
        if (D_004A33F8 < 10) {
            func_00266E88(voip);
        } else {
            cBE::getBE()->getInterface(kInt_Option);
            if ((*reinterpret_cast<int*>(&cBEOptionInterface::mOption) >> 18) & 1) {
                func_00266E30(voip);
            }
        }
    }
}
#endif
