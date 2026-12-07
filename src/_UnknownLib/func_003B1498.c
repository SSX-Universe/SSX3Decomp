#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B1498", func_003B1498);
#ifdef SKIP_ASM
typedef struct {
    int Unknown0;
    int Unknown4;
    int Unknown8;
} tUnknown0050A088;

extern tUnknown0050A088* D_0050A088[];
unsigned int func_003B1258(int bits);
void func_003B1290(int bits);

// Aligns to a byte and skips bytes until the next 24 bits are 1.
void func_003B1498()
{
    func_003B1290(D_0050A088[0]->Unknown8 & 7);
    while (func_003B1258(24) != 1) {
        func_003B1290(8);
    }
}
#endif
