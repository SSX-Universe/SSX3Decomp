#include "common.h"
#include "fe/festatebigradio.h"

INCLUDE_ASM("_Unknown/cFEStateRequestLine_countBits", countBits__19cFEStateRequestLineUl);
#ifdef SKIP_ASM
int cFEStateRequestLine::countBits(unsigned long bits)
{
    int num = 0;

    for (int i = 0; i < 64; i++) {
        num += (bits >> i) & 1;
    }
    return num;
}
#endif
