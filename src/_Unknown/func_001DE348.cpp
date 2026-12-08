#include "common.h"
#include "fe/fefullkeyboard.h"

INCLUDE_ASM("_Unknown/func_001DE348", setDisableSpaceForFirst__14cKeyboardPopupb);
#ifdef SKIP_ASM
void cKeyboardPopup::setDisableSpaceForFirst(bool disable)
{
    mbDisableForFirst = disable;
}
#endif
