#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "splashfx.h"
#endif
#include "visualfx/splashfx.h"
#include "visualfx/transitionman.h"

INCLUDE_ASM("inline/splashfx_2F7F90", _$_14cSplashToggles);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "splashfx.h".
#endif

INCLUDE_ASM("inline/splashfx_2F7F90", func_002F7FC0__FPc);
#ifdef SKIP_ASM
// Returns the word at +0xa0 of its argument (a member getter; the class is not known).
int func_002F7FC0(char* self)
{
    return *reinterpret_cast<int*>(self + 0xa0);
}
#endif

INCLUDE_ASM("inline/splashfx_2F7F90", func_002F7FC8__Fv);
#ifdef SKIP_ASM
void func_002F7FC8() {}
#endif

INCLUDE_ASM("inline/splashfx_2F7F90", func_002F7FD0__Fv);
#ifdef SKIP_ASM
void func_002F7FD0() {}
#endif

INCLUDE_ASM("inline/splashfx_2F7F90", func_002F7FD8__FPc);
#ifdef SKIP_ASM
// Returns the word at +0x44 of its argument (a member getter; the class is not known).
int func_002F7FD8(char* self)
{
    return *reinterpret_cast<int*>(self + 0x44);
}
#endif

INCLUDE_ASM("inline/splashfx_2F7F90", func_002F7FE0__FPc);
#ifdef SKIP_ASM
// Returns the word at +0x64 of its argument (a member getter; the class is not known).
int func_002F7FE0(char* self)
{
    return *reinterpret_cast<int*>(self + 0x64);
}
#endif

INCLUDE_ASM("inline/splashfx_2F7F90", func_002F7FE8__FPc);
#ifdef SKIP_ASM
// Returns the word at +0x78 of its argument (a member getter; the class is not known).
int func_002F7FE8(char* self)
{
    return *reinterpret_cast<int*>(self + 0x78);
}
#endif

INCLUDE_ASM("inline/splashfx_2F7F90", GetViewIndex__14cTransitionMan);
#ifdef SKIP_ASM
// cTransitionMan's view index (slot 9 of its cScriptObjTransition vtable). Retail places it among this unit's
// getters, before inline/transitionman_2F8000; it may be an inline copy from transitionman.h (final inline pass).
int cTransitionMan::GetViewIndex()
{
    return mViewIndex;
}
#endif

INCLUDE_ASM("inline/splashfx_2F7F90", func_002F7FF8__FPc);
#ifdef SKIP_ASM
// Returns the word at +0x60 of its argument (a member getter; the class is not known).
int func_002F7FF8(char* self)
{
    return *reinterpret_cast<int*>(self + 0x60);
}
#endif
