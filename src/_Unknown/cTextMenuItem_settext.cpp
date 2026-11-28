#include "common.h"
#include "util/menu.h"
#include <string.h>

INCLUDE_ASM("_Unknown/cTextMenuItem_settext", settext__13cTextMenuItemPCc);
#ifdef SKIP_ASM
void cTextMenuItem::settext(const char* text)
{
    Text[0] = 0;
    strncat(Text, text, sizeof(Text) - 1);
}
#endif
