#include "common.h"

INCLUDE_ASM("_Unknown/func_00394D50", func_00394D50);
#ifdef SKIP_ASM
inline void* operator new(unsigned int, void* where) { return where; }

void* clearBlock(void* dst, int c, int n) __asm__("memset");

// A texture key: a 16-byte zeroed state and two texture ids of -1.
struct tUnknownDeferKey {
    char Unknown00[0x10];
    short Unknown10[2];
    tUnknownDeferKey()
    {
        for (unsigned int i = 0; i < 2; i++) {
            Unknown10[i] = -1;
        }
        clearBlock(Unknown00, 0, 0x10);
    }
};

struct tUnknownDeferRecord {
    tUnknownDeferKey Unknown00;
    char Unknown14[0x6C];
};

struct tUnknownDeferState {
    tUnknownDeferKey Unknown00;
    int Unknown14;
};

struct tUnknownDeferWord24 {
    int Unknown00;
    tUnknownDeferWord24() {}
};

struct tUnknownDeferWordC {
    int Unknown00;
    tUnknownDeferWordC() {}
};

// The deferred-draw manager (what the graphics manager mpDeferMan points to).
struct tUnknownDeferManager {
    char Unknown00[0x80];
    tUnknownDeferRecord Unknown80[0xA28];
    int Unknown51480;
    tUnknownDeferState Unknown51484[0x400];
    tUnknownDeferWord24 Unknown57484[0x800];
    char Unknown59484[0x69CA8 - 0x59484];
    tUnknownDeferKey Unknown69CA8;
    tUnknownDeferWordC Unknown69CBC[0xC];
    tUnknownDeferManager() {}
};

void* func_00394D50_(void* self) __asm__("func_00394D50");

// Constructs the deferred-draw manager in place and returns it (cPS2DeferManager::cPS2DeferManager in the DevvyDont
// decomp; name kept func_): runs the element constructors of its tables, the 2600 draw records, the 1024 state entries
// and the key at 0x69CA8, plus the two empty word tables. Neither count is set here.
void* func_00394D50_(void* self)
{
    new (self) tUnknownDeferManager;
    return self;
}
#endif
