#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003BFC50", DTSENC_transform6);
#ifdef SKIP_ASM
typedef struct {
    float lanes[4];
} __attribute__((aligned(16))) tUnknownV4;

// The VU0 steps of the transform below, each a small inline-asm block (as in the DevvyDont decomp).
static inline void vu0LoadTwiddle(const tUnknownV4* p)
{
    __asm__ volatile("lqc2 $vf16, 0x0(%0)\n" : : "r"(p) : "memory");
}

static inline void vu0LoadRows1to8(const tUnknownV4* p)
{
    __asm__ volatile("lqc2 $vf1, 0x0(%0)\n"
                     "lqc2 $vf2, 0x10(%0)\n"
                     "lqc2 $vf3, 0x20(%0)\n"
                     "lqc2 $vf4, 0x30(%0)\n"
                     "lqc2 $vf5, 0x40(%0)\n"
                     "lqc2 $vf6, 0x50(%0)\n"
                     "lqc2 $vf7, 0x60(%0)\n"
                     "lqc2 $vf8, 0x70(%0)\n"
                     :
                     : "r"(p)
                     : "memory");
}

static inline void vu0ScaleHead()
{
    __asm__ volatile("vadd.xyzw $vf9, $vf1, $vf2\n"
                     "vmulx.xyzw $vf10, $vf4, $vf16x\n"
                     "vmulx.xyzw $vf11, $vf6, $vf16x\n"
                     "vmulx.xyzw $vf12, $vf8, $vf16x\n"
                     "vmulx.xyzw $vf9, $vf9, $vf16x\n");
}

static inline void vu0ButterflyHead()
{
    __asm__ volatile("vsub.xyzw $vf4, $vf3, $vf10\n"
                     "vadd.xyzw $vf3, $vf3, $vf10\n"
                     "vsub.xyzw $vf6, $vf5, $vf11\n"
                     "vadd.xyzw $vf5, $vf5, $vf11\n"
                     "vsub.xyzw $vf2, $vf1, $vf9\n"
                     "vadd.xyzw $vf1, $vf1, $vf9\n"
                     "vsub.xyzw $vf8, $vf7, $vf12\n"
                     "vadd.xyzw $vf7, $vf7, $vf12\n");
}

static inline void vu0ScaleY2Z1()
{
    __asm__ volatile("vmuly.xyzw $vf2, $vf2, $vf16y\n"
                     "vmulz.xyzw $vf1, $vf1, $vf16z\n");
}

static inline void vu0StoreHeadInPlace(tUnknownV4* p)
{
    __asm__ volatile("sqc2 $vf3, 0x20(%0)\n"
                     "sqc2 $vf4, 0x30(%0)\n"
                     "sqc2 $vf5, 0x40(%0)\n"
                     "sqc2 $vf6, 0x50(%0)\n"
                     "sqc2 $vf7, 0x60(%0)\n"
                     "sqc2 $vf8, 0x70(%0)\n"
                     "sqc2 $vf1, 0x0(%0)\n"
                     :
                     : "r"(p)
                     : "memory");
}

static inline void vu0StoreV2At10(tUnknownV4* p)
{
    __asm__ volatile("sqc2 $vf2, 0x10(%0)\n" : : "r"(p) : "memory");
}

static inline void vu0ScaleEvenRows()
{
    __asm__ volatile("vmulx.xyzw $vf9, $vf2, $vf16x\n"
                     "vmulx.xyzw $vf10, $vf4, $vf16x\n"
                     "vmulx.xyzw $vf11, $vf6, $vf16x\n"
                     "vmulx.xyzw $vf12, $vf8, $vf16x\n");
}

static inline void vu0ButterflyPairs()
{
    __asm__ volatile("vsub.xyzw $vf2, $vf1, $vf9\n"
                     "vadd.xyzw $vf1, $vf1, $vf9\n"
                     "vsub.xyzw $vf4, $vf3, $vf10\n"
                     "vadd.xyzw $vf3, $vf3, $vf10\n"
                     "vsub.xyzw $vf6, $vf5, $vf11\n"
                     "vadd.xyzw $vf5, $vf5, $vf11\n"
                     "vsub.xyzw $vf8, $vf7, $vf12\n"
                     "vadd.xyzw $vf7, $vf7, $vf12\n");
}

static inline void vu0StoreRows1to7(tUnknownV4* p)
{
    __asm__ volatile("sqc2 $vf1, 0x0(%0)\n"
                     "sqc2 $vf2, 0x10(%0)\n"
                     "sqc2 $vf3, 0x20(%0)\n"
                     "sqc2 $vf4, 0x30(%0)\n"
                     "sqc2 $vf5, 0x40(%0)\n"
                     "sqc2 $vf6, 0x50(%0)\n"
                     "sqc2 $vf7, 0x60(%0)\n"
                     :
                     : "r"(p)
                     : "memory");
}

static inline void vu0StoreV8At70(tUnknownV4* p)
{
    __asm__ volatile("sqc2 $vf8, 0x70(%0)\n" : : "r"(p) : "memory");
}

// One stage of the DTS filterbank's transform (DTSENC_transformStage6 in the DevvyDont decomp; name kept func_):
// twiddle-scaled butterflies done in place over four blocks of eight rows. The twiddle vector comes from the second
// argument.
void DTSENC_transform6(tUnknownV4* src, tUnknownV4* dst)
{
    int i;
    vu0LoadTwiddle(dst);
    vu0LoadRows1to8(src);
    vu0ScaleHead();
    vu0ButterflyHead();
    vu0ScaleY2Z1();
    vu0StoreHeadInPlace(src);
    i = 3;
    vu0StoreV2At10(src);
    src += 8;
top:
    vu0LoadRows1to8(src);
    vu0ScaleEvenRows();
    vu0ButterflyPairs();
    vu0StoreRows1to7(src);
    i--;
    vu0StoreV8At70(src);
    src += 8;
    if (i != 0)
        goto top;
}
#endif
