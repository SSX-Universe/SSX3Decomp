#include "common.h"
#include <string.h>
#include "bx/memman.h"
#include "util/comm/commendian.h"

// The buffer a string is read into before it is copied.
extern char D_004D49B8[1000];

INCLUDE_ASM("_Unknown/get_string", get_string__FPPcRPc);

#ifdef SKIP_ASM
int get_string(char** stream, char*& value)
{
    char c = 1;
    int length = 0;
    do {
        length += func_002D2790(stream, c);
        D_004D49B8[length - 1] = c;
    } while (c != 0 && length < 1000);
    if (length == 1000) {
        D_004D49B8[999] = 0;
    }
    value = new ("Comm String", 0x100, 0) char[length];
    strcpy(value, D_004D49B8);
    return length;
}
#endif
