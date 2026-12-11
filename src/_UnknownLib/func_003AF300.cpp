#include "common.h"
#include "_UnknownLib/avsubtitle.h"
#include "ctype.h"

INCLUDE_ASM("_UnknownLib/func_003AF300", SkipWhiteSpace__FPPcPUi);
#ifdef SKIP_ASM
// Skips leading white space in a counted string: advances *text and shortens *length (PSP name).
void SkipWhiteSpace(char** text, unsigned int* length)
{
    unsigned int i;
    char* string = *text;
    for (i = 0; i < *length && isspace(string[i]); i++) {
    }
    *text = string + i;
    *length -= i;
}
#endif
