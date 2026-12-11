#include "common.h"
#include "ctype.h"

INCLUDE_ASM("_UnknownLib/func_003AF300", SkipWhitespace__FPPcPUi);
#ifdef SKIP_ASM
// Skips leading white space in a counted string: advances *text and shortens *length (name unknown).
void SkipWhitespace(char** text, unsigned int* length)
{
    unsigned int i;
    char* string = *text;
    for (i = 0; i < *length && isspace(string[i]); i++) {
    }
    *text = string + i;
    *length -= i;
}
#endif
