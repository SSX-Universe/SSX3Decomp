#include "common.h"

INCLUDE_ASM("_UnknownLib/inbetween", inbetween__FPcN20);
#ifdef SKIP_ASM
// Whether ptr lies in [start, end) of a circular buffer; end may have wrapped below start.
int inbetween(char* start, char* end, char* ptr)
{
    if (start <= end) {
        return ptr >= start && ptr < end;
    }
    return ptr >= start || ptr < end;
}
#endif
