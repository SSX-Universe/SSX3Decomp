#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003DBAA8", func_003DBAA8);
#ifdef SKIP_ASM
void func_003DBAA8(unsigned char* data, int skip, unsigned int value)
{
    if (!skip) {
        *(unsigned short*)(data + 0xE) = value;
        data[0xE] = value;
        data[0xF] = value >> 8;
    }
}
#endif
