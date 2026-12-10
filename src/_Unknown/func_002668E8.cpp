#include "common.h"

INCLUDE_ASM("_Unknown/func_002668E8", func_002668E8__12cUsbKeyboard);
#ifdef SKIP_ASM
#include "online/usbkeyboard.h"
#include "kbreader.h"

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
