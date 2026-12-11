#include "common.h"
#include "_UnknownLib/avsubtitle.h"
#include "stdlib.h"

INCLUDE_ASM("_UnknownLib/func_003AF560", ReadNumber__FPPcPUiPi);
#ifdef SKIP_ASM
// Parses a decimal number from a text span: the text is temporarily ended at the first tab or newline, converted with
// strtol and the length shortened by the characters read (PSP name). Returns true when a
// number was read.
bool ReadNumber(char** text, unsigned int* length, int* result)
{
    unsigned int i;
    int saved = 9;
    char* end;
    long value;
    for (i = 0; i < *length; i++) {
        unsigned char c = (*text)[i];
        if ((unsigned int)(c - 9) < 2) {
            saved = (signed char)c;
            (*text)[i] = 0;
            break;
        }
    }
    value = strtol(*text, &end, 10);
    *length = *length - (end - *text);
    if (i != *length) {
        (*text)[i] = saved;
    }
    if (end == *text) {
        return false;
    }
    *result = value;
    return true;
}
#endif
