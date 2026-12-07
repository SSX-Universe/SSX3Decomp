#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F68F0", func_003F68F0);
#ifdef SKIP_ASM
void func_003F65F8(char* output, const int* flags, int shift, int key);
void func_003F6670(char* output, const int* flags, int shift, int key);

extern char D_004A5B10[2];

typedef struct {
    int Unknown0[3];
    unsigned short Unknown0C[1];
} tUnknown003F68F0;

char* func_003F68F0(const tUnknown003F68F0* keys, int shift, int index)
{
    int key = keys->Unknown0C[index];
    func_003F65F8(D_004A5B10, (const int*)keys, shift, key);
    func_003F6670(D_004A5B10, (const int*)keys, shift, key);
    return D_004A5B10;
}
#endif
