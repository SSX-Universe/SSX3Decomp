#include "common.h"
#include "main/gamemode.h"

INCLUDE_ASM("main/mghelpers", mixArray__FPii);
#ifdef SKIP_ASM
// Shuffles an array with 25 random swaps (unnamed).
void mixArray(int* iArray, int iSize)
{
    for (int i = 24; i >= 0; i--) {
        unsigned int a = GMrand() % iSize;
        unsigned int b = GMrand() % iSize;
        int t = iArray[a];
        iArray[a] = iArray[b];
        iArray[b] = t;
    }
}
#endif
