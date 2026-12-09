#include "common.h"
#include "string.h"

INCLUDE_ASM("_Unknown/func_002D23E8", func_002D23E8);
#ifdef SKIP_ASM
// Writes one byte to the stream (unnamed). Returns the bytes written.
extern "C" int func_002D23C8(char** stream, char value);

// Writes a zero-terminated string to the stream, one byte at a time (unnamed). Returns the bytes written.
extern "C" int func_002D23E8(char** stream, const char* string)
{
    const char* p = string;
    int size = 0;
    for (unsigned int i = 0; i < strlen(string); i++) {
        size += func_002D23C8(stream, *p++);
    }
    func_002D23C8(stream, 0);
    return size + 1;
}
#endif
