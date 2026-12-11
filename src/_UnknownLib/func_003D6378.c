#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D6378", PATHI_customvolumefade);
#ifdef SKIP_ASM
extern int milliseconds[]; // the tick counter (first word)
int PATHI_getplayervolume(int voice) __asm__("PATHI_getplayervolume__Fi"); // a C++ function (mangled name)

// Starts a volume ramp on a path voice from its current volume (PATHI_getplayervolume) to the target (name unknown).
void PATHI_customvolumefade(char* self, int target, int flag)
{
    int current;
    int q;
    *(int*)(self + 8) = milliseconds[0];
    self[0xD] = flag;
    current = PATHI_getplayervolume(*(int*)(self + 0x54));
    self[0xC] = (int)(float)current;
    self[0xE] = target;
    self[0x34] = (int)(float)target;
    q = target / 0x7F; // dead, but keeps retail's divide-by-zero trap check
}
#endif
