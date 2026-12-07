#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F6838", func_003F6838);
#ifdef SKIP_ASM
typedef struct {
    int Unknown00;
    int Unknown04;
    char Unknown08[4];
    unsigned short Unknown0C[1];
} tUnknown003F6838;

int func_003F6700(int flags, int code, int* value);
int func_003F67E0(int flags, int code, int* value);
void func_003F65F8(unsigned char* output, tUnknown003F6838* table, int shift, int key);

int func_003F6838(tUnknown003F6838* table, int shift, int index, int code)
{
    unsigned char output[16];
    int result;
    int key = table->Unknown0C[index];
    result = 0;
    if (!func_003F6700(table->Unknown04, code, &result) && !func_003F67E0(table->Unknown00, code, &result)) {
        func_003F65F8(output, table, shift, key);
        if (output[0] == code) {
            result = 1;
        }
    }
    return result;
}
#endif
