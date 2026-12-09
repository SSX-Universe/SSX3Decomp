#include "common.h"
#include "util/comm/commendian.h"

INCLUDE_ASM("_Unknown/func_002D2478", func_002D2478);
#ifdef SKIP_ASM
// Writes a word / a byte to the stream (unnamed). Return the bytes written.
extern "C" int func_002D2210(char** stream, unsigned int value);
extern "C" int func_002D23C8(char** stream, char value);

// Writes a counted byte array to a comm stream (the writer of get_data; unnamed). Returns the bytes written.
extern "C" int func_002D2478(char** stream, tUnknownCommDataArray*& data)
{
    int size = func_002D2210(stream, data->Count);
    for (unsigned int i = 0; i < data->Count; i++) {
        size += func_002D23C8(stream, data->Data[i]);
    }
    return size;
}
#endif
