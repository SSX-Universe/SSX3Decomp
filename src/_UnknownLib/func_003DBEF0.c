#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003DBEF0", func_003DBEF0);
#ifdef SKIP_ASM
void USTR_copy(unsigned short* dest, const unsigned short* source);
int USTR_length(const unsigned short* text);

// Copies the format string, replacing %1 and %2 with the two strings.
void func_003DBEF0(unsigned short* output, const unsigned short* format, const unsigned short* first,
                   const unsigned short* second)
{
    while (*format) {
        if (*format == '%') {
            if (format[1] == '1') {
                USTR_copy(output, first);
                format += 2;
                output += USTR_length(first);
                continue;
            }
            if (format[1] == '2') {
                USTR_copy(output, second);
                format += 2;
                output += USTR_length(second);
                continue;
            }
        }
        *output++ = *format++;
    }
    *output = 0;
}
#endif
