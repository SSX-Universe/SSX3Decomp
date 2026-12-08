#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "menu.h"
#endif
#include "util/menu.h"

// Out-of-line copies of the inlines in util/menu.h (#pragma implementation).
INCLUDE_ASM("_Unknown/cFloatMenuItem", _$_14cFloatMenuItem);
#ifdef SKIP_ASM
// The out-of-line copy of the implicit destructor of cFloatMenuItem in util/menu.h (#pragma implementation).
#endif

INCLUDE_ASM("_Unknown/cFloatMenuItem", func_002D3C80);

INCLUDE_ASM("_Unknown/cFloatMenuItem", func_002D3C88);

INCLUDE_ASM("_Unknown/cFloatMenuItem", func_002D3C98);

INCLUDE_ASM("_Unknown/cFloatMenuItem", setValueScale__14cFloatMenuItemff);
#ifdef SKIP_ASM
void cFloatMenuItem::setValueScale(float scale, float offset)
{
    ValueScale = scale;
    ValueOffset = offset;
}
#endif

INCLUDE_ASM("_Unknown/cFloatMenuItem", setValue__14cFloatMenuItemf);

INCLUDE_ASM("_Unknown/cFloatMenuItem", getValue__14cFloatMenuItem);
