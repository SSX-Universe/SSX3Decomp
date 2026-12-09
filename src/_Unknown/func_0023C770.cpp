#include "common.h"
#include "main/gamemode.h"

INCLUDE_ASM("_Unknown/func_0023C770", func_0023C770__FPii);
#ifdef SKIP_ASM
// Shuffles an array with 25 random swaps (unnamed).
void func_0023C770(int* values, int count)
{
    for (int i = 24; i >= 0; i--) {
        unsigned int a = GMrand() % count;
        unsigned int b = GMrand() % count;
        int t = values[a];
        values[a] = values[b];
        values[b] = t;
    }
}
#endif
