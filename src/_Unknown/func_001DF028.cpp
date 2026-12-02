#include "common.h"
#include "fe/fepopupscreenpos.h"

INCLUDE_ASM("_Unknown/func_001DF028", getData__17cFEPopupScreenPosi);
#ifdef SKIP_ASM
// 0 and 1 give the position, anything else whether it was accepted.
void* cFEPopupScreenPos::getData(int index)
{
    switch (index) {
    case 0:
        return reinterpret_cast<void*>(mX);
    case 1:
        return reinterpret_cast<void*>(mY);
    }
    return reinterpret_cast<void*>(mAccept);
}
#endif
