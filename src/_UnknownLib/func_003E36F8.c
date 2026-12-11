#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E36F8", CDVD_hashname);
#ifdef SKIP_ASM
unsigned int strlen(const char* s);

// A hash of a non-empty string, last character first.
int CDVD_hashname(const char* name, int hash)
{
    const char* p = name + strlen(name) - 1;
    do {
        int c = *p;
        p--;
        hash = hash * 33 + c;
    } while (p >= name);
    return hash;
}
#endif
