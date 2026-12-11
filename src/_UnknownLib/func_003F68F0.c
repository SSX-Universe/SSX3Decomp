#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F68F0", UsbKbdGetKeyText);
#ifdef SKIP_ASM
void UsbKbdKeyToAscii(char* output, const int* flags, int shift, int key);
void UsbKbdConvertRaw(char* output, const int* flags, int shift, int key);

extern char D_004A5B10[2];

typedef struct {
    int Unknown0[3];
    unsigned short Unknown0C[1];
} tUnknown003F68F0;

char* UsbKbdGetKeyText(const tUnknown003F68F0* keys, int shift, int index)
{
    int key = keys->Unknown0C[index];
    UsbKbdKeyToAscii(D_004A5B10, (const int*)keys, shift, key);
    UsbKbdConvertRaw(D_004A5B10, (const int*)keys, shift, key);
    return D_004A5B10;
}
#endif
