#include "common.h"
#include "kbreader.h"
#include "online/usbkeyboard.h"
#include "realmem.h"
#include "usbkb.h"
#include "bx/memman.h"

// The keyboard library's state buffer.
extern char D_005371D0[];

INCLUDE_ASM("online/usbkeyboard", createUsbKeyboard__Fv);
#ifdef SKIP_ASM
void createUsbKeyboard()
{
    gpUsbKeyboard = new ("cUsbKeyboard", 0x20000000, 0) cUsbKeyboard;
}
#endif

INCLUDE_ASM("online/usbkeyboard", destroyUsbKeyboard__Fv);
#ifdef SKIP_ASM
void destroyUsbKeyboard()
{
    if (gpUsbKeyboard) {
        delete gpUsbKeyboard;
        gpUsbKeyboard = 0;
    }
}
#endif

INCLUDE_ASM("online/usbkeyboard", __12cUsbKeyboard);
#ifdef SKIP_ASM
cUsbKeyboard::cUsbKeyboard()
{
    mbInitialised = 0;
    if (func_003F61D0(0, 0, D_005371D0, func_002668A8, 0) >= 0) {
        mbInitialised = 1;
    }
    MEM_fill(this, 0, 0x460);
}
#endif

INCLUDE_ASM("online/usbkeyboard", _$_12cUsbKeyboard);
#ifdef SKIP_ASM
cUsbKeyboard::~cUsbKeyboard()
{
    if (mbInitialised) {
        func_003F62F8();
        mbInitialised = 0;
    }
}
#endif

INCLUDE_ASM("online/usbkeyboard", func_002668A8__Fii);
#ifdef SKIP_ASM
void func_002668A8(int keyboard, int unknown)
{
    func_003F6358(keyboard, unknown);
    func_0040C7C0(keyboard, 0);
    func_0040D430(keyboard, 0);
}
#endif

INCLUDE_RODATA("online/usbkeyboard", D_00481090);

INCLUDE_ASM("online/usbkeyboard", func_002668E8__12cUsbKeyboard);
#ifdef SKIP_ASM

static inline int ringIndex(int count)
{
    return count % 64;
}

void cUsbKeyboard::func_002668E8()
{
    if (!mbInitialised) {
        return;
    }
    func_003F63F0();
    for (int i = 0; i < 8; i++) {
        tUnknownKeyboard* keyboard = &mKeyboards[i];
        keyboard->Bits.Connected = func_003F6520(i) == 1;
        if (!keyboard->Bits.Connected) {
            keyboard->Flags = 0;
        }
    }
    int count = func_003F6348();
    for (int j = 0; j < count; j++) {
        if (mKeyboards[j].Bits.Connected) {
            tUnknownKbRead* read = func_003F64E0(j);
            if (read) {
                for (int k = 0; k < read->Length; k++) {
                    unsigned char* key = func_003F68F0(read, 0, k);
                    if (key[0] || key[1]) {
                        int written = mKeyboards[j].Unknown00;
                        int index = ringIndex(written);
                        int first = mKeyboards[j].Unknown04;
                        if (written - first >= 0x40) {
                            mKeyboards[j].Unknown04 = first + 1;
                        }
                        mKeyboards[j].Keys[index][0] = key[0];
                        mKeyboards[j].Keys[index][1] = key[1];
                        mKeyboards[j].Unknown00++;
                    }
                }
                if (func_003F6838(read, 0, 0, 0x10)) {
                    mKeyboards[j].Bits.Shift = 1;
                } else {
                    mKeyboards[j].Bits.Shift = 0;
                }
                mKeyboards[j].Bits.Led2 = read->Led & 1;
                mKeyboards[j].Bits.Led3 = read->Led & 1;
                mKeyboards[j].Bits.Led1 = read->Led & 1;
            }
        }
    }
}
#endif

INCLUDE_ASM("online/usbkeyboard", clearKeys__12cUsbKeyboardi);
#ifdef SKIP_ASM
void cUsbKeyboard::clearKeys(int port)
{
    if (mbInitialised) {
        mKeyboards[port].Unknown04 = 0;
        mKeyboards[port].Unknown00 = 0;
    }
}
#endif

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

INCLUDE_ASM("online/usbkeyboard", func_00266BA8__FPviPiT2);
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
