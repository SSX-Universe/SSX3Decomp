// descriptive file name: the EA library's USB keyboard reader (UsbKbd*, its state usbkbdstate), between
// dirtysock/protoaries-e and lib/ioprpc. The game's side is online/usbkeyboard.
// C, as on main (include/usbkb.h declares its calls with C linkage). No other EA symbol table (Burnout 3, NFL Street
// 2/3 PS2, NASCAR/FIFA/GoldenEye GC) has this library, so the file name stays descriptive.
#include "common.h"
#include "kbreader.h"

#ifdef SKIP_ASM
#include "string.h"
#include "sifdev.h"

// The reader's state. Size 0xC4.
typedef struct {
    /* 0x00 */ int Modules[2];               // the two IRX module ids, -1 when none
    /* 0x08 */ char Unknown08[8];            // the connection query's buffer
    /* 0x10 */ unsigned char Unknown10[0x80]; // per keyboard: connected
    /* 0x90 */ int Unknown90;                // the number of keyboards (8 at most)
    /* 0x94 */ unsigned char Unknown94[8];   // per keyboard: connected at the last query
    /* 0x9C */ int Unknown9C;                // the pending request: 0 none, 1 query, 2 read, 3 the idle hook
    /* 0xA0 */ char UnknownA0;               // a request is pending
    /* 0xA4 */ int UnknownA4;                // the keyboard read last
    /* 0xA8 */ struct tKbRead* UnknownA8;    // the caller's read blocks, one per keyboard
    /* 0xAC */ int UnknownAC;                // the read block's Led and Modifiers before the read
    /* 0xB0 */ int UnknownB0;
    /* 0xB4 */ int UnknownB4;                // updates since the last connection query
    /* 0xB8 */ int UnknownB8;                // updates between connection queries
    /* 0xBC */ void (*UnknownBC)(int keyboard, int connected); // called when a keyboard comes or goes
    /* 0xC0 */ int (*UnknownC0)(int mode);   // the idle hook: nonzero holds the reader back
} tUnknownUsbKbdState;

extern tUnknownUsbKbdState usbkbdstate;
extern char D_00497038[]; // the first module's file name
extern char D_00497048[]; // the second module's file name
extern int _IopRpc_Data[];
extern int _IopRpc_Args[];
extern short _CharMap0[];
extern short _CharMap1[];
extern short _CharMap2[];
extern short _CharMap3[];
extern unsigned char _CharKeys[];
extern unsigned char D_004A5B10[2]; // UsbKbdGetKeyText's result

// The USB keyboard library calls (unnamed).
int func_0040C028(int* count);
void func_0040C220();
int func_0040C2E8(void* buffer);
int func_0040C390(int keyboard, struct tKbRead* read);
int func_0040C550(int keyboard, int mode);
int func_0040C628(int keyboard, int mode);
int func_0040C728(int keyboard, int unknown1, int unknown2);
int func_0040C770(int keyboard, int unknown);
int func_0040C810(int mode, int* result);
int func_0040D268(int shift, int modifiers, int led, int key);
int func_0040D4A0(int keyboard);

int UsbKbdLoadModule(const char* path, const char* args);
int UsbKbdUnloadModule(int module, int error);
void UsbKbdUpdateInfo(void);
int UsbKbdCheckConnections(void);
int UsbKbdNextSlot(int start);
void UsbKbdRequestRead(void);
int UsbKbdSyncRead(void);
int UsbKbdNullCallback(int mode);
void UsbKbdConfigure(int keyboard, int connected);
short* UsbKbdShiftEntry(unsigned int code);
void UsbKbdKeyToAscii(unsigned char* output, const struct tKbRead* read, int shift, int key);
void UsbKbdConvertRaw(unsigned char* output, const struct tKbRead* read, int shift, int key);
int UsbKbdModifierState(int flags, unsigned int code, int* value);
int UsbKbdLockState(int flags, unsigned int code, int* value);
#endif

INCLUDE_ASM("lib/usbkbd/usbkbd", UsbKbdLoadModule);
#ifdef SKIP_ASM
int UsbKbdLoadModule(const char* path, const char* args)
{
    char name[0x100];
    if (!path) {
        usbkbdstate.Modules[0] = -1;
        usbkbdstate.Modules[1] = -1;
        return 0;
    }
    if (args) {
        strcpy(name, path);
        strcat(name, D_00497038);
        usbkbdstate.Modules[0] = sceSifLoadModule(name, 0, 0);
        if (usbkbdstate.Modules[0] >= 0) {
            strcpy(name, path);
            strcat(name, D_00497048);
            usbkbdstate.Modules[1] = sceSifLoadModule(name, strlen(args) + 1, args);
            if (usbkbdstate.Modules[1] < 0) {
                return -1;
            }
            return 0;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("lib/usbkbd/usbkbd", UsbKbdUnloadModule);
#ifdef SKIP_ASM
// Stops and unloads a module; returns error if either step fails.
int UsbKbdUnloadModule(int module, int error)
{
    int result = 0;
    int stopResult;
    if (module >= 0) {
        if (sceSifStopModule(module, 0, 0, &stopResult) < 0) {
            result = error;
        }
        if (sceSifUnloadModule(module) < 0) {
            result = error;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("lib/usbkbd/usbkbd", UsbKbdUpdateInfo);
#ifdef SKIP_ASM
void UsbKbdUpdateInfo()
{
    int i;
    for (i = 0; i < usbkbdstate.Unknown90; i++) {
        usbkbdstate.Unknown94[i] = usbkbdstate.Unknown10[i];
    }
    if (func_0040C2E8(usbkbdstate.Unknown08) == 0) {
        usbkbdstate.Unknown9C = 1;
        usbkbdstate.UnknownA0 = 1;
    }
}
#endif

INCLUDE_ASM("lib/usbkbd/usbkbd", UsbKbdCheckConnections);
#ifdef SKIP_ASM
int UsbKbdCheckConnections(void)
{
    int status[4];
    int result = func_0040C810(1, status);
    if (result != 0) {
        return result;
    }
    {
        int i;
        for (i = 0; i < usbkbdstate.Unknown90; i++) {
            if (usbkbdstate.Unknown94[i] != usbkbdstate.Unknown10[i]) {
                usbkbdstate.UnknownBC(i, usbkbdstate.Unknown10[i]);
            }
        }
        usbkbdstate.UnknownA0 = 0;
        usbkbdstate.Unknown9C = 0;
    }
    return result;
}
#endif

INCLUDE_ASM("lib/usbkbd/usbkbd", UsbKbdNextSlot);
#ifdef SKIP_ASM
// The next entry from start (wrapping) that is present and not marked, or -1.
int UsbKbdNextSlot(int start)
{
    int i;
    for (i = 0; i < usbkbdstate.Unknown90; i++, start++) {
        if (start >= usbkbdstate.Unknown90) {
            start = 0;
        }
        if (usbkbdstate.Unknown10[start] && !usbkbdstate.UnknownA8[start].Ready) {
            return start;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("lib/usbkbd/usbkbd", UsbKbdRequestRead);
#ifdef SKIP_ASM
void UsbKbdRequestRead()
{
    int index = UsbKbdNextSlot(usbkbdstate.UnknownA4 + 1);
    if (index != -1) {
        struct tKbRead* entry;
        usbkbdstate.UnknownA4 = index;
        entry = &usbkbdstate.UnknownA8[index];
        usbkbdstate.UnknownAC = entry->Led;
        usbkbdstate.UnknownB0 = entry->Modifiers;
        if (func_0040C390(index, entry) == 0) {
            usbkbdstate.Unknown9C = 2;
            usbkbdstate.UnknownA0 = 1;
        }
    }
}
#endif

INCLUDE_ASM("lib/usbkbd/usbkbd", UsbKbdSyncRead);
#ifdef SKIP_ASM
int UsbKbdSyncRead()
{
    int result;
    int status = func_0040C810(0, &result);
    if (status != 0) {
        return status;
    }
    {
        struct tKbRead* entry = &usbkbdstate.UnknownA8[usbkbdstate.UnknownA4];
        if (entry->Length > 0 || entry->Modifiers != usbkbdstate.UnknownB0
            || entry->Led != usbkbdstate.UnknownAC) {
            entry->Ready = 1;
        }
        usbkbdstate.UnknownA0 = 0;
        usbkbdstate.Unknown9C = 0;
    }
    return status;
}
#endif

INCLUDE_ASM("lib/usbkbd/usbkbd", UsbKbdNullCallback);
#ifdef SKIP_ASM
int UsbKbdNullCallback(int mode)
{
    return 0;
}
#endif

INCLUDE_ASM("lib/usbkbd/usbkbd", UsbKbdInit);
#ifdef SKIP_ASM
// Starts the reader: loads its modules from path, takes the caller's read blocks (one per keyboard), and sets the
// connect callback and idle hook (defaults UsbKbdConfigure and UsbKbdNullCallback); then waits for the first
// connection query.
int UsbKbdInit(const char* path, const char* args, struct tKbRead* entries, void (*first)(int keyboard, int connected),
               int (*second)(int mode))
{
    int i;
    if (UsbKbdLoadModule(path, args) < 0 || func_0040C028(&usbkbdstate.Unknown90) == -1) {
        return -1;
    }
    if (usbkbdstate.Unknown90 > 8) {
        usbkbdstate.Unknown90 = 8;
    }
    usbkbdstate.UnknownA8 = entries;
    for (i = 0; i < usbkbdstate.Unknown90; i++) {
        usbkbdstate.Unknown10[i] = 0;
        usbkbdstate.Unknown94[i] = 0;
        entries[i].Ready = 0;
    }
    usbkbdstate.UnknownA4 = 0;
    usbkbdstate.UnknownB8 = 0x3C;
    usbkbdstate.UnknownB4 = 0x3C;
    usbkbdstate.UnknownA0 = 0;
    usbkbdstate.UnknownBC = first ? first : UsbKbdConfigure;
    usbkbdstate.UnknownC0 = second ? second : UsbKbdNullCallback;
    UsbKbdUpdateInfo();
    while (UsbKbdCheckConnections()) {
    }
    return 0;
}
#endif

INCLUDE_ASM("lib/usbkbd/usbkbd", UsbKbdShutdown);
#ifdef SKIP_ASM
int UsbKbdShutdown(void)
{
    int first;
    func_0040C220();
    first = UsbKbdUnloadModule(usbkbdstate.Modules[1], 1);
    return first | UsbKbdUnloadModule(usbkbdstate.Modules[0], 2);
}
#endif

INCLUDE_ASM("lib/usbkbd/usbkbd", UsbKbdGetState);
#ifdef SKIP_ASM
int UsbKbdGetState(void) {
    return _IopRpc_Data[0];
}
#endif

INCLUDE_ASM("lib/usbkbd/usbkbd", UsbKbdConfigure);
#ifdef SKIP_ASM
void UsbKbdConfigure(int keyboard, int connected)
{
    int result;
    if (connected) {
        result = func_0040C550(keyboard, 1);
        if (result == 0) {
            func_0040C810(0, &result);
        }
        result = func_0040C628(keyboard, 1);
        if (result == 0) {
            func_0040C810(0, &result);
        }
        func_0040D4A0(keyboard);
        func_0040C728(keyboard, 30, 2);
        func_0040C770(keyboard, 0);
    }
}
#endif

INCLUDE_ASM("lib/usbkbd/usbkbd", UsbKbdSetUserData);
#ifdef SKIP_ASM
void UsbKbdSetUserData(int value) {
    _IopRpc_Args[0] = value;
}
#endif

INCLUDE_ASM("lib/usbkbd/usbkbd", UsbKbdUpdate);
#ifdef SKIP_ASM
void UsbKbdUpdate(void)
{
    switch ((unsigned int)usbkbdstate.Unknown9C) {
    case 0:
        break;
    case 1:
        UsbKbdCheckConnections();
        break;
    case 2:
        UsbKbdSyncRead();
        break;
    case 3:
        if (usbkbdstate.UnknownC0(1)) {
            usbkbdstate.Unknown9C = 0;
        }
        break;
    }
    if (usbkbdstate.Unknown9C == 0) {
        if (usbkbdstate.UnknownC0(0)) {
            usbkbdstate.Unknown9C = 3;
        }
        if (usbkbdstate.Unknown9C == 0) {
            usbkbdstate.UnknownB4++;
            if (usbkbdstate.UnknownB4 > usbkbdstate.UnknownB8) {
                usbkbdstate.UnknownB4 = 0;
                UsbKbdUpdateInfo();
            } else {
                UsbKbdRequestRead();
            }
        }
    }
}
#endif

INCLUDE_ASM("lib/usbkbd/usbkbd", UsbKbdFetch);
#ifdef SKIP_ASM
struct tKbRead* UsbKbdFetch(int index)
{
    struct tKbRead* entry = (struct tKbRead*)(index * sizeof(struct tKbRead) + (int)usbkbdstate.UnknownA8);
    if (entry->Ready == 1) {
        entry->Ready = 0;
        return &usbkbdstate.UnknownA8[index];
    }
    return 0;
}
#endif

INCLUDE_ASM("lib/usbkbd/usbkbd", UsbKbdIsConnected);
#ifdef SKIP_ASM
int UsbKbdIsConnected(int index) {
    return usbkbdstate.Unknown10[index] != 0;
}
#endif

INCLUDE_ASM("lib/usbkbd/usbkbd", UsbKbdPoll);
#ifdef SKIP_ASM
int UsbKbdPoll()
{
    int i;
    UsbKbdUpdate();
    for (i = 0; i < UsbKbdGetState(); i++) {
        if (UsbKbdIsConnected(i) == 1) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("lib/usbkbd/usbkbd", UsbKbdShiftEntry);
#ifdef SKIP_ASM
short* UsbKbdShiftEntry(unsigned int code)
{
    if (code - 0x2E < 8) {
        return &_CharMap2[code];
    }
    if (code - 0x87 >= 5) {
        return &_CharMap1[code];
    }
    return &_CharMap0[code];
}
#endif

INCLUDE_ASM("lib/usbkbd/usbkbd", UsbKbdKeyToAscii);
#ifdef SKIP_ASM
void UsbKbdKeyToAscii(unsigned char* output, const struct tKbRead* read, int shift, int key)
{
    short* entry;
    unsigned int index;
    if ((read->Led & 1) && (index = key - 0x59) < 11) {
        entry = &_CharMap3[index];
    } else if (!shift) {
        entry = &_CharMap1[key];
    } else {
        entry = UsbKbdShiftEntry(key);
    }
    *output = ((const unsigned char*)entry)[1];
}
#endif

INCLUDE_ASM("lib/usbkbd/usbkbd", UsbKbdConvertRaw);
#ifdef SKIP_ASM
void UsbKbdConvertRaw(unsigned char* output, const struct tKbRead* read, int shift, int key)
{
    unsigned int index = key - 0x54;
    if (index < 16) {
        if ((unsigned int)key < 0x59 || (read->Led & 1)) {
            output[1] = _CharKeys[index];
        } else {
            output[1] = 0;
        }
    } else {
        int c = func_0040D268(shift, read->Modifiers, read->Led, (unsigned short)key);
        if (c < 0x100) {
            output[1] = c;
        } else {
            output[1] = 0;
        }
    }
}
#endif

INCLUDE_ASM("lib/usbkbd/usbkbd", UsbKbdModifierState);
#ifdef SKIP_ASM
int UsbKbdModifierState(int flags, unsigned int code, int* value)
{
    int found = 1;
    int bit = 0;
    switch (code) {
    case 0x11:
        bit = flags & 0x11;
        break;
    case 0x5B:
        bit = flags & 0x08;
        break;
    case 0x5C:
        bit = flags & 0x80;
        break;
    case 0xA3:
        bit = flags & 0x10;
        break;
    case 0xA2:
        bit = flags & 0x01;
        break;
    case 0xA1:
        bit = flags & 0x20;
        break;
    case 0xA5:
        bit = flags & 0x40;
        break;
    case 0x10:
    case 0xA0:
        bit = flags & 0x02;
        break;
    case 0x12:
    case 0xA4:
        bit = flags & 0x04;
        break;
    default:
        found = 0;
        break;
    }
    if (found) {
        *value = bit;
    }
    return found;
}
#endif

INCLUDE_ASM("lib/usbkbd/usbkbd", UsbKbdLockState);
#ifdef SKIP_ASM
int UsbKbdLockState(int flags, unsigned int code, int* value)
{
    int found = 1;
    int bit = 0;
    switch (code) {
    case 0x90:
        bit = flags & 1;
        break;
    case 0x14:
        bit = flags & 2;
        break;
    case 0x91:
        bit = flags & 4;
        break;
    default:
        found = 0;
        break;
    }
    if (found) {
        *value = bit;
    }
    return found;
}
#endif

INCLUDE_ASM("lib/usbkbd/usbkbd", UsbKbdIsKeyDown);
#ifdef SKIP_ASM
int UsbKbdIsKeyDown(struct tKbRead* table, int shift, int index, int code)
{
    unsigned char output[16];
    int result;
    int key = table->Keys[index];
    result = 0;
    if (!UsbKbdModifierState(table->Modifiers, code, &result) && !UsbKbdLockState(table->Led, code, &result)) {
        UsbKbdKeyToAscii(output, table, shift, key);
        if (output[0] == code) {
            result = 1;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("lib/usbkbd/usbkbd", UsbKbdGetKeyText);
#ifdef SKIP_ASM
unsigned char* UsbKbdGetKeyText(struct tKbRead* keys, int shift, int index)
{
    int key = keys->Keys[index];
    UsbKbdKeyToAscii(D_004A5B10, keys, shift, key);
    UsbKbdConvertRaw(D_004A5B10, keys, shift, key);
    return D_004A5B10;
}
#endif
