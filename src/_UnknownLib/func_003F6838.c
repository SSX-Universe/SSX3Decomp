#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F6838", UsbKbdIsKeyDown);
#ifdef SKIP_ASM
typedef struct {
    int Unknown00;
    int Unknown04;
    char Unknown08[4];
    unsigned short Unknown0C[1];
} tUnknown003F6838;

int UsbKbdModifierState(int flags, int code, int* value);
int UsbKbdLockState(int flags, int code, int* value);
void UsbKbdKeyToAscii(unsigned char* output, tUnknown003F6838* table, int shift, int key);

int UsbKbdIsKeyDown(tUnknown003F6838* table, int shift, int index, int code)
{
    unsigned char output[16];
    int result;
    int key = table->Unknown0C[index];
    result = 0;
    if (!UsbKbdModifierState(table->Unknown04, code, &result) && !UsbKbdLockState(table->Unknown00, code, &result)) {
        UsbKbdKeyToAscii(output, table, shift, key);
        if (output[0] == code) {
            result = 1;
        }
    }
    return result;
}
#endif
