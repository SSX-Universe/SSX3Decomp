#ifndef KBREADER_H
#define KBREADER_H

// The EA library's USB keyboard reader routines that are real C functions (unmangled symbols).

#ifdef __cplusplus
extern "C" {
#endif

// One keyboard's read block (unnamed). Size 0x8C.
struct tUnknownKbRead {
    /* 0x00 */ unsigned int Led; // bit 0: num lock
    /* 0x04 */ unsigned int Modifiers;
    /* 0x08 */ int Length; // key codes in Keys
    /* 0x0C */ unsigned short Keys[62];
    /* 0x88 */ unsigned char Ready;
};

// The number of keyboards the reader knows.
int UsbKbdGetState(void);
void UsbKbdUpdate(void); // polls the reader
int UsbKbdIsConnected(int keyboard); // 1 when a keyboard is connected there
struct tUnknownKbRead* UsbKbdFetch(int keyboard); // the keyboard's ready read block, or 0
unsigned char* UsbKbdGetKeyText(struct tUnknownKbRead* read, int map, int index); // a key's two translated bytes
int UsbKbdIsKeyDown(struct tUnknownKbRead* read, int unknown1, int unknown2, int key); // nonzero while key is down

#ifdef __cplusplus
}
#endif

#endif /* KBREADER_H */
