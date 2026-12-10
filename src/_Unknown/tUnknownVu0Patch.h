#ifndef UNKNOWN_TUNKNOWNVU0PATCH_H
#define UNKNOWN_TUNKNOWNVU0PATCH_H

#include "common.h"
#include "vector.h"
#include "eamath.h"

// The object at D_004A5A20 that cAIFwdDiffCache::TesselatePatch runs the VU0 patch tesselation through (unnamed,
// PS2 only; the PSP evaluates patches in C). Its methods are EA hand-written VU0 code and don't use this. The render
// statics (func_00393048) build it, and its constructor fills cSinCosTable::gSinCosTable.
struct tUnknownVu0Patch {
    tUnknownVu0Patch()
    {
        Unknown0 = 0;
        func_00392DF0(cSinCosTable::gSinCosTable);
    }
    // Loads the patch's four basis matrices into VU0 vf1-vf16 and starts the microprogram at VU0 address 0.
    void func_00391418(const t4Matrix* basis);
    // Copies the 10 x 10 evaluated points from VU0 data memory to dest.
    void func_00391480(t4Vector* dest);
    // Reads vi1, which waits for the running microprogram to finish.
    int func_003914F8();

    /* 0x0 */ int Unknown0;
};

extern tUnknownVu0Patch D_004A5A20;

#endif /* UNKNOWN_TUNKNOWNVU0PATCH_H */
