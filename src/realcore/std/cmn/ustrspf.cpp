#include "common.h"
#include "ustr.h"

INCLUDE_ASM("realcore/std/cmn/ustrspf", output_number__FPPUsdiiiiPCUs);
#ifdef SKIP_ASM
// Formats one number at *out and advances it; returns the field's length.
int output_number(unsigned short** out, double value, int base, int flags, int width, int precision,
                  const unsigned short* digits)
{
    unsigned short buffer[128];
    unsigned short* s = &buffer[127];
    unsigned short* dest = *out;
    int left;
    int length;

    *s = 0;
    // The three float styles all go through the same writer.
    if (flags & 0x40) {
        if (flags & 0x80) {
            s = func_003DC068(s, value, precision);
        } else if (flags & 0x100) {
            s = func_003DC068(s, value, precision);
        } else {
            s = func_003DC068(s, value, precision);
        }
    } else if (flags & 0x20) {
        s = func_003DBFD8(s, (unsigned int)value, base, digits);
    } else {
        s = func_003DC038(s, (int)value, base, digits);
    }

    if ((flags & 0x18) == 8) {
        unsigned short zero = '0';

        for (int n = USTR_length(s); n < width; n++) {
            *--s = zero;
        }
    }

    left = flags & 0x10;
    if (base == 10 && !(flags & 0x20)) {
        if (value < 0) {
            *--s = '-';
        }
        if (value > 0 && (flags & 1)) {
            *--s = '+';
        }
        if (value == 0 && (flags & 1)) {
            *--s = ' ';
        }
        if (value >= 0 && (flags & 5) == 4) {
            *--s = ' ';
        }
    }
    if (base == 8 && (flags & 2)) {
        *--s = '0';
    }
    if (base == 16 && (flags & 2)) {
        *--s = 'x';
        *--s = '0';
    }

    if (!left) {
        unsigned short pad = (flags & 8) ? '0' : ' ';

        for (int n = USTR_length(s); n < width; n++) {
            *--s = pad;
        }
    }

    length = USTR_length(s);
    USTR_copy(dest, s);
    dest += length;
    if (left) {
        int space = ' ';

        for (; length < width; length++) {
            *dest++ = space;
        }
    }
    *out = dest;
    return length;
}
#endif

INCLUDE_RODATA("realcore/std/cmn/ustrspf", D_00495BC0);

INCLUDE_RODATA("realcore/std/cmn/ustrspf", D_00495BD8);

INCLUDE_ASM("realcore/std/cmn/ustrspf", USTR_vsprintf);

INCLUDE_ASM("realcore/std/cmn/ustrspf", USTR_sprintf);
