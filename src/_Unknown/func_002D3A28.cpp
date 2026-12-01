#include "common.h"
#include "util/menu.h"

INCLUDE_ASM("_Unknown/func_002D3A28", getItem__5cMenui);
#ifdef SKIP_ASM
cMenuItem* cMenu::getItem(int index) {
    return Items[index];
}
#endif
