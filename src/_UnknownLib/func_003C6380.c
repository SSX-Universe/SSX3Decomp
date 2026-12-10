#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C6380", func_003C6380);
#ifdef SKIP_ASM
typedef struct {
    unsigned int lo;
    unsigned int hi;
} tUnknownU64;

unsigned long __muldi3(unsigned long a, unsigned long b);

// Multiplies two unsigned 32-bit values into a 64-bit result (low word, high word) from the four 16 x 16-bit partial
// products (devvy SNDI_multiply64; name kept func_).
tUnknownU64 func_003C6380(unsigned int a, unsigned int b)
{
    unsigned long al = a & 0xFFFF;
    unsigned long bl = b & 0xFFFF;
    unsigned long ah = (a >> 16) & 0xFFFF;
    unsigned long bh = (b >> 16) & 0xFFFF;
    unsigned long ll;
    unsigned long lh;
    unsigned long hl;
    unsigned long hh;
    unsigned long mid;
    tUnknownU64 product;
    tUnknownU64 result;
    ll = __muldi3(al, bl);
    lh = __muldi3(al, bh);
    hl = __muldi3(ah, bl);
    hh = __muldi3(ah, bh);
    mid = (ll >> 16) + (lh & 0xFFFF) + (hl & 0xFFFF);
    product.lo = ll + (lh << 16) + (hl << 16);
    product.hi = (lh >> 16) + (hl >> 16) + hh + (mid >> 16);
    result = product;
    return result;
}
#endif
