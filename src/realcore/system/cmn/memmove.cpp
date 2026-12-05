#include "common.h"
#include "realmem.h"

INCLUDE_ASM("realcore/system/cmn/memmove", MEM_move);
#ifdef SKIP_ASM
// Copies c bytes; when the destination overlaps the end of the source it copies backwards.
void MEM_move(void* d, const void* s, int c)
{
    char* dp = (char*)d;
    const char* sp = (const char*)s;

    if (sp >= dp || dp >= sp + c) {
        MEM_copy(d, s, c);
    } else {
        dp += c;
        sp += c;
        while (c-- != 0) {
            *--dp = *--sp;
        }
    }
}
#endif
