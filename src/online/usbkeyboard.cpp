#include "common.h"
#include "kbreader.h"
#include "online/usbkeyboard.h"
#include "realmem.h"
#include "usbkb.h"
#include "bx/memman.h"

// The keyboard library's state buffer.
#ifdef SKIP_ASM
tKbRead D_005371D0[8]; // the keyboards' read blocks (UsbKbdInit's buffer)
#endif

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
    if (UsbKbdInit(0, 0, D_005371D0, initKeyboard, 0) >= 0) {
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
        UsbKbdShutdown();
        mbInitialised = 0;
    }
}
#endif

INCLUDE_ASM("online/usbkeyboard", initKeyboard__Fii);
#ifdef SKIP_ASM
void initKeyboard(int keyboard, int unknown)
{
    UsbKbdConfigure(keyboard, unknown);
    func_0040C7C0(keyboard, 0);
    func_0040D430(keyboard, 0);
}
#endif

INCLUDE_RODATA("online/usbkeyboard", D_00481090);

INCLUDE_ASM("online/usbkeyboard", poll__12cUsbKeyboard);
#ifdef SKIP_ASM

static inline int ringIndex(int count)
{
    return count % 64;
}

void cUsbKeyboard::poll()
{
    if (!mbInitialised) {
        return;
    }
    UsbKbdUpdate();
    for (int i = 0; i < 8; i++) {
        tKeyboard* keyboard = &mKeyboards[i];
        keyboard->Bits.Connected = UsbKbdIsConnected(i) == 1;
        if (!keyboard->Bits.Connected) {
            keyboard->Flags = 0;
        }
    }
    int count = UsbKbdGetState();
    for (int j = 0; j < count; j++) {
        if (mKeyboards[j].Bits.Connected) {
            tKbRead* read = UsbKbdFetch(j);
            if (read) {
                for (int k = 0; k < read->Length; k++) {
                    unsigned char* key = UsbKbdGetKeyText(read, 0, k);
                    if (key[0] || key[1]) {
                        int written = mKeyboards[j].Count;
                        int index = ringIndex(written);
                        int first = mKeyboards[j].ReadPos;
                        if (written - first >= 0x40) {
                            mKeyboards[j].ReadPos = first + 1;
                        }
                        mKeyboards[j].Keys[index][0] = key[0];
                        mKeyboards[j].Keys[index][1] = key[1];
                        mKeyboards[j].Count++;
                    }
                }
                if (UsbKbdIsKeyDown(read, 0, 0, 0x10)) {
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
        mKeyboards[port].ReadPos = 0;
        mKeyboards[port].Count = 0;
    }
}
#endif

// One keyboard's ring of key pairs: the count taken in, the read position and 64 (key, character) pairs. Size 0x8C.
struct tKeySlot {
    int Count;
    int Read;
    unsigned char Keys[64][2];
    int Unknown88;
};

// The USB keyboard reader, the slots from +0 and the enable flag at +0x460 (only what this function uses).
struct cUSBKeyReader {
    tKeySlot Slots[8];
    int Enabled;
};

INCLUDE_ASM("online/usbkeyboard", readKey__FPviPiT2);
#ifdef SKIP_ASM
// Pops the next (key, character) pair from a keyboard's 64-entry ring (cUsbKeyboard::readKey in DevvyDont's decomp; name
// kept func_): both outputs start at -1 and a zero byte leaves its output at -1; nothing happens when the reader is
// disabled or the slot is not below the keyboard count. Returns whether a pair was taken.
bool readKey(void* keyboard, int port, int* vkey, int* asciiKey)
{
    cUSBKeyReader* reader = static_cast<cUSBKeyReader*>(keyboard);

    *vkey = -1;
    *asciiKey = -1;
    if (reader->Enabled != 0 && port < UsbKbdGetState()) {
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

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
cUsbKeyboard* gpUsbKeyboard = 0;
#endif
