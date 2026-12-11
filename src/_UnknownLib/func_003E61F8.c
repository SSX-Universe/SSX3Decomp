#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E61F8", MEM_bcopy);
#ifdef SKIP_ASM
void MEM_move(void* dest, const void* source, int count);

// MEM_move with the source first (bcopy order).
void MEM_bcopy(const void* source, void* dest, int count) {
    MEM_move(dest, source, count);
}
#endif
