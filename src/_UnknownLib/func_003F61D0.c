#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F61D0", UsbKbdInit);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x88];
    unsigned char Unknown88;
    char Unknown89[3];
} tUnknown00525F80Entry;

typedef struct {
    char Unknown00[0x10];
    unsigned char Unknown10[0x80];
    int Unknown90; // the number of entries
    unsigned char Unknown94[8];
    int Unknown9C;
    char UnknownA0;
    char UnknownA1[3];
    int UnknownA4;
    tUnknown00525F80Entry* UnknownA8;
    int UnknownAC;
    int UnknownB0;
    int UnknownB4;
    int UnknownB8;
    void (*UnknownBC)();
    void (*UnknownC0)();
} tUnknown00525F80;

extern tUnknown00525F80 usbkbdstate;

int UsbKbdLoadModule(const char* path, const char* args);
int func_0040C028(int* count);
void UsbKbdConfigure();
void UsbKbdNullCallback();
void UsbKbdUpdateInfo(void);
int UsbKbdCheckConnections(void);

int UsbKbdInit(const char* path, const char* args, tUnknown00525F80Entry* entries, void (*first)(),
                  void (*second)())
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
        entries[i].Unknown88 = 0;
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
