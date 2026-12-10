#include "common.h"
#include "kbreader.h"
#include "online/usbkeyboard.h"

// One keyboard's ring of key pairs: the count taken in, the read position and 64 (key, character) pairs. Size 0x8C.
struct tUnknownKeySlot {
    int Count;
    int Read;
    unsigned char Keys[64][2];
    int Unknown88;
};

// The USB keyboard reader, the slots from +0 and the enable flag at +0x460 (only what this function uses).
struct tUnknownKeyReader {
    tUnknownKeySlot Slots[8];
    int Enabled;
};

INCLUDE_ASM("_Unknown/func_00266BA8", func_00266BA8__FPviPiT2);
#ifdef SKIP_ASM
// Pops the next (key, character) pair from a keyboard's 64-entry ring (cUsbKeyboard::readKey in DevvyDont's decomp; name
// kept func_): both outputs start at -1 and a zero byte leaves its output at -1; nothing happens when the reader is
// disabled or the slot is not below the keyboard count. Returns whether a pair was taken.
bool func_00266BA8(void* keyboard, int port, int* vkey, int* asciiKey)
{
    tUnknownKeyReader* reader = static_cast<tUnknownKeyReader*>(keyboard);

    *vkey = -1;
    *asciiKey = -1;
    if (reader->Enabled != 0 && port < func_003F6348()) {
        if (reader->Slots[port].Read < reader->Slots[port].Count) {
            int i = reader->Slots[port].Read;
            i %= 64;
            if (reader->Slots[port].Keys[i][0] != 0) {
                *vkey = reader->Slots[port].Keys[i][0];
            }
            if (reader->Slots[port].Keys[i][1] != 0) {
                *asciiKey = reader->Slots[port].Keys[i][1];
            }
            reader->Slots[port].Read++;
            return true;
        }
    }
    return false;
}
#endif
