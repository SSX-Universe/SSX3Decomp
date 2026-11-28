#include "common.h"

INCLUDE_ASM("util/huffwrite", HUFF_deltabytes__FPUcT0i);
#ifdef SKIP_ASM
// Replaces each byte by its difference from the previous one (the first is kept as is).
void HUFF_deltabytes(unsigned char* src, unsigned char* dst, int len)
{
    unsigned char* end = src + len;
    int prev = 0;
    while (src < end) {
        int c = *src++;
        *dst++ = c - prev;
        prev = c;
    }
}
#endif

INCLUDE_ASM("util/huffwrite", HUFF_writebits__FP17HuffEncodeContextP13HUFFMemStructUiUi);

INCLUDE_ASM("util/huffwrite", HUFF_treechase__FP17HuffEncodeContextUiUi);

INCLUDE_ASM("util/huffwrite", HUFF_maketree__FP17HuffEncodeContext);

INCLUDE_ASM("util/huffwrite", HUFF_minrep__FP17HuffEncodeContextUiUi);

INCLUDE_ASM("util/huffwrite", HUFF_writenum__FP17HuffEncodeContextP13HUFFMemStructUi);

INCLUDE_ASM("util/huffwrite", HUFF_writeexp__FP17HuffEncodeContextP13HUFFMemStructUi);

INCLUDE_ASM("util/huffwrite", HUFF_writecode__FP17HuffEncodeContextP13HUFFMemStructUi);

INCLUDE_ASM("util/huffwrite", HUFF_init__FP17HuffEncodeContext);

INCLUDE_ASM("util/huffwrite", HUFF_analysis__FP17HuffEncodeContextUiUi);

INCLUDE_ASM("util/huffwrite", HUFF_pack__FP17HuffEncodeContextP13HUFFMemStructUi);

INCLUDE_ASM("util/huffwrite", HUFF_packfile__FP17HuffEncodeContextP13HUFFMemStructT1ii);

INCLUDE_ASM("util/huffwrite", HUFF_encode);

