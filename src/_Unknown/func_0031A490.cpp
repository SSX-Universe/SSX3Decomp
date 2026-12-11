#include "common.h"

INCLUDE_ASM("_Unknown/func_0031A490", callWithFpuSaved__FiPvT1);
#ifdef SKIP_ASM
#include "bx/ps2main.h"

// Eight FPU registers ($f<r0> to $f<r0 + 7>) to or from save[i] to save[i + 7], through $2.
#define FPR_SAVE8(i, r0, r1, r2, r3, r4, r5, r6, r7)                                                                \
    __asm__ __volatile__("mfc1 $2, $f" #r0 "\n\tsw $2, %0\n\tmfc1 $2, $f" #r1 "\n\tsw $2, %1\n\t"                   \
                         "mfc1 $2, $f" #r2 "\n\tsw $2, %2\n\tmfc1 $2, $f" #r3 "\n\tsw $2, %3\n\t"                   \
                         "mfc1 $2, $f" #r4 "\n\tsw $2, %4\n\tmfc1 $2, $f" #r5 "\n\tsw $2, %5\n\t"                   \
                         "mfc1 $2, $f" #r6 "\n\tsw $2, %6\n\tmfc1 $2, $f" #r7 "\n\tsw $2, %7"                       \
                         : "=m"(save[i]), "=m"(save[i + 1]), "=m"(save[i + 2]), "=m"(save[i + 3]),                  \
                           "=m"(save[i + 4]), "=m"(save[i + 5]), "=m"(save[i + 6]), "=m"(save[i + 7])               \
                         :                                                                                          \
                         : "$2")
#define FPR_LOAD8(i, r0, r1, r2, r3, r4, r5, r6, r7)                                                                \
    __asm__ __volatile__("lw $2, %0\n\tmtc1 $2, $f" #r0 "\n\tlw $2, %1\n\tmtc1 $2, $f" #r1 "\n\t"                   \
                         "lw $2, %2\n\tmtc1 $2, $f" #r2 "\n\tlw $2, %3\n\tmtc1 $2, $f" #r3 "\n\t"                   \
                         "lw $2, %4\n\tmtc1 $2, $f" #r4 "\n\tlw $2, %5\n\tmtc1 $2, $f" #r5 "\n\t"                   \
                         "lw $2, %6\n\tmtc1 $2, $f" #r6 "\n\tlw $2, %7\n\tmtc1 $2, $f" #r7                          \
                         :                                                                                          \
                         : "m"(save[i]), "m"(save[i + 1]), "m"(save[i + 2]), "m"(save[i + 3]), "m"(save[i + 4]),    \
                           "m"(save[i + 5]), "m"(save[i + 6]), "m"(save[i + 7])                                     \
                         : "$2")

// The INTC 3 handler (installed by the execution manager's init): calls arg, the timer signal function, with the
// cause, keeping all 32 FPU registers, then syncs and enables interrupts again (DevvyDont: intc_callWithFpuSaved).
int callWithFpuSaved(int cause, void* arg, void* addr)
{
    int save[32];
    FPR_SAVE8(0, 0, 1, 2, 3, 4, 5, 6, 7);
    FPR_SAVE8(8, 8, 9, 10, 11, 12, 13, 14, 15);
    FPR_SAVE8(16, 16, 17, 18, 19, 20, 21, 22, 23);
    FPR_SAVE8(24, 24, 25, 26, 27, 28, 29, 30, 31);
    reinterpret_cast<void (*)(int)>(reinterpret_cast<unsigned int>(arg))(cause);
    FPR_LOAD8(0, 0, 1, 2, 3, 4, 5, 6, 7);
    FPR_LOAD8(8, 8, 9, 10, 11, 12, 13, 14, 15);
    FPR_LOAD8(16, 16, 17, 18, 19, 20, 21, 22, 23);
    FPR_LOAD8(24, 24, 25, 26, 27, 28, 29, 30, 31);
    __asm__ __volatile__("sync\n\tei");
    return 1;
}

#undef FPR_SAVE8
#undef FPR_LOAD8
#endif
