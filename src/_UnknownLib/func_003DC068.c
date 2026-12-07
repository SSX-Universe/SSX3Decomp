#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003DC068", func_003DC068);
#ifdef SKIP_ASM
char* func_00418D48(double value, int digits, int* point, int* sign);
unsigned int strlen(const char* text);

// Writes the number backwards from end as wide characters.
unsigned short* func_003DC068(unsigned short* end, double value, int decimals)
{
    int point;
    int sign;
    int i = 0;
    int used = 0;
    char* digits = func_00418D48(value, decimals, &point, &sign);
    int length = strlen(digits);
    int total = point + decimals;
    for (; i != total + 1; i++) {
        if (i == decimals) {
            *--end = '.';
        } else {
            int index = total - used;
            if (length < index) {
                *--end = '0';
            } else {
                *--end = (signed char)digits[index - 1];
            }
            used++;
        }
    }
    return end;
}
#endif
