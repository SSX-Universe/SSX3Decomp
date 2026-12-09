#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D6378", func_003D6378);
#ifdef SKIP_ASM
extern int D_0044F438[]; // the tick counter (first word)
int func_002AF428(int voice) __asm__("func_002AF428__Fi"); // a C++ function (mangled name)

// Starts a volume ramp on a path voice from its current volume (func_002AF428) to the target (name unknown).
void func_003D6378(char* self, int target, int flag)
{
    int current;
    int q;
    *(int*)(self + 8) = D_0044F438[0];
    self[0xD] = flag;
    current = func_002AF428(*(int*)(self + 0x54));
    self[0xC] = (int)(float)current;
    self[0xE] = target;
    self[0x34] = (int)(float)target;
    q = target / 0x7F; // dead, but keeps retail's divide-by-zero trap check
}
#endif
