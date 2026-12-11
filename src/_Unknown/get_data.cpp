#include "common.h"
#include "util/comm/commendian.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/get_data", get_data__FPPcRP14tCommDataBlock);
#ifdef SKIP_ASM
// Reads a count followed by that many bytes into a new block. Returns the bytes read.
int get_data(char** cursor, tCommDataBlock*& data)
{
    data = new (D_00486778, 0x100, 0) tCommDataBlock;
    int size = get_uint(cursor, data->Count);
    data->Data = new (D_00486788, 0x100, 0) char[data->Count];
    for (unsigned int i = 0; i < data->Count; i++)
        size += get_char(cursor, data->Data[i]);
    return size;
}
#endif
