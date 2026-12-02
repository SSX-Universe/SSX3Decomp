#include "common.h"
#include "util/menu.h"

INCLUDE_ASM("_Unknown/func_002D3CA0", setValueScale__14cFloatMenuItemff);

#ifdef SKIP_ASM
void cFloatMenuItem::setValueScale(float scale, float offset)
{
    ValueScale = scale;
    ValueOffset = offset;
}
#endif
