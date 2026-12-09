#include "common.h"

INCLUDE_ASM("_Unknown/func_002105D0", func_002105D0__FPc);
#ifdef SKIP_ASM
extern char* D_004A2750;
extern char* D_004A2754;
extern char* D_004A2758;

void func_002108F8();

// Sets up three pointers into a loaded data block (the header's words 1 and 3 are offsets) and calls
// func_002108F8; func_00210608 clears them.
void func_002105D0(char* data)
{
    char* second = data + ((int*)data)[1];
    char* third = data + ((int*)data)[3];
    D_004A2750 = data;
    D_004A2754 = second;
    D_004A2758 = third;
    func_002108F8();
}
#endif
