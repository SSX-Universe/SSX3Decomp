#include "common.h"
#include "string.h"

INCLUDE_ASM("_Unknown/func_002D23E8", func_002D23E8);
#ifdef SKIP_ASM
// Writes one byte to the stream (unnamed). Returns the bytes written.
int put_char(char** stream, char value);

// Writes a zero-terminated string to the stream, one byte at a time (unnamed). Returns the bytes written.
extern "C" int func_002D23E8(char** stream, const char* string)
{
    const char* p = string;
    int size = 0;
    for (unsigned int i = 0; i < strlen(string); i++) {
        size += put_char(stream, *p++);
    }
    put_char(stream, 0);
    return size + 1;
}
#endif
