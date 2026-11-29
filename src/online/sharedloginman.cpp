#include "common.h"
#include "online/sharedloginman.h"
#include "realmem.h"
#include "bx/memman.h"
#include <string.h>

INCLUDE_ASM("online/sharedloginman", func_00265880);

INCLUDE_ASM("online/sharedloginman", func_002658B8);

INCLUDE_ASM("online/sharedloginman", func_002658E0);

INCLUDE_ASM("online/sharedloginman", func_00265908);

INCLUDE_ASM("online/sharedloginman", func_00265950);

INCLUDE_ASM("online/sharedloginman", func_002659C0);

INCLUDE_ASM("online/sharedloginman", func_002659E8);

INCLUDE_ASM("online/sharedloginman", func_00265A38);

INCLUDE_ASM("online/sharedloginman", func_00265A68);

INCLUDE_ASM("online/sharedloginman", func_00265CB0);

INCLUDE_ASM("online/sharedloginman", func_00265D08);

INCLUDE_ASM("online/sharedloginman", func_00265D38);

INCLUDE_ASM("online/sharedloginman", func_00265D68);

INCLUDE_ASM("online/sharedloginman", func_00265D98);

INCLUDE_ASM("online/sharedloginman", func_00265DF0__18tUnknownLoginState);
#ifdef SKIP_ASM
void tUnknownLoginState::func_00265DF0()
{
    State = 2;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00265E00__18tUnknownLoginState);
#ifdef SKIP_ASM
void tUnknownLoginState::func_00265E00()
{
    State = 6;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00265E10__18tUnknownLoginState);
#ifdef SKIP_ASM
void tUnknownLoginState::func_00265E10()
{
    State = 0xA;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00265E20__18tUnknownLoginState);
#ifdef SKIP_ASM
void tUnknownLoginState::func_00265E20()
{
    State = 0xE;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00265E30__18tUnknownLoginState);
#ifdef SKIP_ASM
void tUnknownLoginState::func_00265E30()
{
    State = 0x12;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00265E40__18tUnknownLoginState);
#ifdef SKIP_ASM
int tUnknownLoginState::func_00265E40()
{
    Unknown4 = 0;
    D_004A33E0 = 0;
    int result = func_003F8048(D_00536760);
    State = 7;
    return result;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00265E80__18tUnknownLoginState);
#ifdef SKIP_ASM
int tUnknownLoginState::func_00265E80()
{
    Unknown4 = 0;
    D_004A33E0 = 0;
    int result = func_003F7F48(D_00442A60, D_00536760);
    State = 0xB;
    return result;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00265EC8__18tUnknownLoginState);
#ifdef SKIP_ASM
int tUnknownLoginState::func_00265EC8()
{
    Unknown4 = 0;
    D_004A33E0 = 0;
    int result = func_003F80C0();
    State = 0xF;
    return result;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00265F00__18tUnknownLoginState);
#ifdef SKIP_ASM
void tUnknownLoginState::func_00265F00()
{
    Unknown4 = 0;
    D_004A33E0 = 0;
    State = 0x13;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00265F18__FPCc);
#ifdef SKIP_ASM
void func_00265F18(const char* string)
{
    MEM_fill(D_00536760, 0, 0x11);
    strcpy(D_00536760, string);
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00265F68__FPCc);
#ifdef SKIP_ASM
void func_00265F68(const char* string)
{
    MEM_fill(D_00536771, 0, 0x11);
    strcpy(D_00536771, string);
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00265FB8);

INCLUDE_ASM("online/sharedloginman", func_00266010__FPCv);
#ifdef SKIP_ASM
int func_00266010(const void* source)
{
    char text[16];
    int result = func_003FA1D0(source, text);
    D_004A33D4 = 9;
    return result;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00266038__FPCv);
#ifdef SKIP_ASM
int func_00266038(const void* source)
{
    char text[16];
    int result = func_003FA1D0(source, text);
    D_004A33D4 = 0xA;
    return result;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00266060);

INCLUDE_ASM("online/sharedloginman", func_002660A0__FPCv);
#ifdef SKIP_ASM
int func_002660A0(const void* source)
{
    char text[16];
    int result = func_003FA1D0(source, text);
    D_004A33D4 = 3;
    return result;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_002660C8);

INCLUDE_ASM("online/sharedloginman", func_00266148);

INCLUDE_ASM("online/sharedloginman", func_00266170);

INCLUDE_ASM("online/sharedloginman", func_002661D8);

INCLUDE_ASM("online/sharedloginman", func_00266240);

INCLUDE_ASM("online/sharedloginman", func_00266298);

INCLUDE_ASM("online/sharedloginman", func_002662C0);

INCLUDE_ASM("online/sharedloginman", func_002662E8);

INCLUDE_ASM("online/sharedloginman", func_00266320);

INCLUDE_ASM("online/sharedloginman", func_00266348__Fv);
#ifdef SKIP_ASM
void func_00266348()
{
    D_004A33D4 = 0xF;
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00266358);

INCLUDE_ASM("online/sharedloginman", func_00266550);

INCLUDE_ASM("online/sharedloginman", func_00266578);

INCLUDE_ASM("online/sharedloginman", func_00266728__FPvii);
#ifdef SKIP_ASM
// The library's allocator callback: 0x400 spare bytes; 0x20 asks for another kind of memory.
void* func_00266728(void* context, int size, int alignment)
{
    int flags = alignment == 0x20 ? 0x23000000 : 0x20000000;
    return new ("TibExtMemAlloc", flags, 0) char[size + 0x400];
}
#endif

INCLUDE_ASM("online/sharedloginman", func_00266760__FPvPc);
#ifdef SKIP_ASM
// The matching free callback.
void func_00266760(void* context, char* memory)
{
    if (memory) {
        delete[] memory;
    }
}
#endif

