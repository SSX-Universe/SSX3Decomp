#include "common.h"
#include "bx/dlmall.h"

INCLUDE_ASM("bx/dlmall", func_0031E1D8);

INCLUDE_ASM("bx/dlmall", func_0031E260);

INCLUDE_ASM("bx/dlmall", func_0031E2D8);

INCLUDE_ASM("bx/dlmall", func_0031E6D8);

INCLUDE_ASM("bx/dlmall", func_0031E818);

INCLUDE_ASM("bx/dlmall", dlfree__14cDynamicMemManPv);

INCLUDE_ASM("bx/dlmall", func_0031EEE8);

INCLUDE_ASM("bx/dlmall", func_0031F018);

INCLUDE_ASM("bx/dlmall", func_0031F2C8);

INCLUDE_ASM("bx/dlmall", func_0031F4E8);

INCLUDE_ASM("bx/dlmall", func_0031F718);

INCLUDE_ASM("bx/dlmall", func_0031F7F0);

INCLUDE_ASM("bx/dlmall", func_0031F810);

INCLUDE_ASM("bx/dlmall", func_0031F838);

INCLUDE_ASM("bx/dlmall", func_0031F858);

INCLUDE_ASM("bx/dlmall", func_0031FAA8);

INCLUDE_ASM("bx/dlmall", func_0031FB00);

INCLUDE_ASM("bx/dlmall", func_0031FB68);

INCLUDE_ASM("bx/dlmall", func_0031FBB8);

INCLUDE_ASM("bx/dlmall", func_0031FC20);

INCLUDE_ASM("bx/dlmall", func_0031FE28__Fv);
#ifdef SKIP_ASM
void func_0031FE28() {}
#endif

INCLUDE_ASM("bx/dlmall", func_0031FE30);

INCLUDE_ASM("bx/dlmall", func_0031FF20);

INCLUDE_ASM("bx/dlmall", func_0031FF38);

INCLUDE_ASM("bx/dlmall", init__14cDynamicMemManPvUi);

INCLUDE_ASM("bx/dlmall", func_0031FFD8);

INCLUDE_ASM("bx/dlmall", func_00320038);

INCLUDE_ASM("bx/dlmall", func_00320058);

INCLUDE_ASM("bx/dlmall", func_00320078);

INCLUDE_ASM("bx/dlmall", func_00320098);

INCLUDE_ASM("bx/dlmall", free__14cDynamicMemManPv);
#ifdef SKIP_ASM
void cDynamicMemMan::free(void* ptr)
{
    dlfree(ptr);
}
#endif

