#include "common.h"
#include "fe/fefullkeyboard.h"

INCLUDE_ASM("_Unknown/func_001DE340", setClearOnFirstCharacter__14cKeyboardPopupb);
#ifdef SKIP_ASM
void cKeyboardPopup::setClearOnFirstCharacter(bool clear)
{
    mbClearOnFirst = clear;
}
#endif
