#include "common.h"
#include "visualfx/boardwakefx.h"

INCLUDE_ASM("_Unknown/func_002F7A70", IsWakeActive__12cBoardWakeFX);
#ifdef SKIP_ASM
bool cBoardWakeFX::IsWakeActive() {
    return mNumWakeLines > 0;
}
#endif
