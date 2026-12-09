#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E4968", func_003E4968);
#ifdef SKIP_ASM
extern int D_00450C5C[];
extern char* D_00519C78[];
int func_003E4508(const char* name, unsigned int mode, int* index);

// Looks the name up and gives its entry (name length D_00450C5C bytes plus 12 of header; see func_003E48D8), 0 if
// it isn't there.
char* func_003E4968(const char* name)
{
    int index;
    if (func_003E4508(name, 0, &index)) {
        return D_00519C78[0] + (index - 1) * (D_00450C5C[0] + 0xC);
    }
    return 0;
}
#endif
