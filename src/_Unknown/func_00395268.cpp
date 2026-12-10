// cPS2GraphicsMan's implicit destructor (the class declares none; it only calls cGraphicsMan's). GCC emits it
// with the class's vtable, so this unit compiles render/ps2graphicsman.h as its implementation to compare it;
// config/copy_names.txt gives it the retail placeholder name.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "ps2graphicsman.h"
#endif
#include "render/ps2graphicsman.h"

INCLUDE_ASM("_Unknown/func_00395268", func_00395268);
