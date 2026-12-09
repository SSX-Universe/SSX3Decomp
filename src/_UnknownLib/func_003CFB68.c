#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CFB68", func_003CFB68);
#ifdef SKIP_ASM
// The integer square root of value, rounded down.
int func_003CFB68(int value)
{
    int root = 0;
    int square;
    for (;;) {
        square = root * root;
        root++;
        if (square != value) {
            if (value < square) {
                return root - 2;
            }
        } else {
            return root - 1;
        }
    }
}
#endif
