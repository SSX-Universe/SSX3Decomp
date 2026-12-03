#include "common.h"
#include "shape.h"

INCLUDE_ASM("shape/cmn/shplongname", SHAPE_longname);
#ifdef SKIP_ASM
char* SHAPE_longname(const SHAPE* shape)
{
    if (shape != 0) {
        do {
            if (*reinterpret_cast<const unsigned char*>(shape) == 0x70) {
                return const_cast<char*>(reinterpret_cast<const char*>(shape) + 4);
            }
            int next = shape->Unknown00 >> 8;
            const SHAPE* nextShape = 0;
            if (next != 0) {
                nextShape = reinterpret_cast<const SHAPE*>(reinterpret_cast<const char*>(shape) + next);
            }
            shape = nextShape;
        } while (shape != 0);
    }
    return 0;
}
#endif
