#include "common.h"
#include "dirtysock.h"

INCLUDE_ASM("dirtysock/dirtylibps2", NetTick);
#ifdef SKIP_ASM
unsigned int NetTick()
{
    return RpcElapsed();
}
#endif

INCLUDE_ASM("dirtysock/dirtylibps2", NetCompare);
#ifdef SKIP_ASM
int NetCompare(const void* a, const void* b, int len)
{
    const unsigned char* s1 = (const unsigned char*)a;
    const unsigned char* s2 = (const unsigned char*)b;
    int diff;

    if (len < 0) {
        for (; *s1 != 0; s1++, s2++) {
            if (*s1 != *s2) {
                return *s1 - *s2;
            }
        }
        return 0;
    }
    for (; len > 0; len--, s2++) {
        diff = *s1++ - *s2;
        if (diff != 0) {
            return diff;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/dirtylibps2", NetPrintfCode);
#ifdef SKIP_ASM
int NetPrintfCode(const char* format, ...)
{
    return 1;
}
#endif
