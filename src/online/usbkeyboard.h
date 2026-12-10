#ifndef ONLINE_USBKEYBOARD_H
#define ONLINE_USBKEYBOARD_H

#include "common.h"

// The USB keyboard (the class name is retail's allocation tag; July 17 has online/usbkeyboard.{h,cpp}).
// Only what decompiled code reads is declared. Size 0x464.
class cUsbKeyboard {
public:
    cUsbKeyboard();
    ~cUsbKeyboard();
    void clearKeys(int port); // descriptive name: empties one keyboard's key ring
    // Polls the reader: marks the connected keyboards and adds each one's new keys to its ring (unnamed; the
    // app's preUpdate calls it).
    void func_002668E8();

    // One of the eight keyboards the library can report. Size 0x8C.
    struct tUnknownKeyboard {
        /* 0x00 */ int Unknown00; // the key ring's count (cleared by clearKeys)
        /* 0x04 */ int Unknown04; // the key ring's read position
        /* 0x08 */ unsigned char Keys[64][2]; // the ring: the reader's two translated bytes per key
        // Bit 0: connected (the lobby login reports it); bits 1-3: the first LED bit of the last read;
        // cKeyboardPopup starts with caps on when bit 1 of the first is set. Bit 4: shift is down.
        union {
            /* 0x88 */ unsigned int Flags;
            struct {
                unsigned int Connected : 1;
                unsigned int Led1 : 1;
                unsigned int Led2 : 1;
                unsigned int Led3 : 1;
                unsigned int Shift : 1;
            } Bits;
        };
    };
    /* 0x000 */ tUnknownKeyboard mKeyboards[8];
    /* 0x460 */ int mbInitialised; // the library started; the destructor shuts it down
};

// The one keyboard (small data).
extern cUsbKeyboard* gpUsbKeyboard;

// Create and destroy gpUsbKeyboard (unnamed; see docs/unnamed_symbols.md).
void createUsbKeyboard();
void destroyUsbKeyboard();
// Reads a key from a keyboard (unnamed; see docs/unnamed_symbols.md): true when one was ready, with its
// Windows virtual key and ASCII code.
bool func_00266BA8(void* keyboard, int port, int* vkey, int* asciiKey);
// The library's per-keyboard callback (unnamed; see docs/unnamed_symbols.md).
void func_002668A8(int keyboard, int unknown);

#endif /* ONLINE_USBKEYBOARD_H */
