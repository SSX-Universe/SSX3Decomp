#include "common.h"
#include "ui/uilistbox.h"

INCLUDE_ASM("_Unknown/cUIListBox_getType", getType__10cUIListBox);
#ifdef SKIP_ASM
char cUIListBox::getType()
{
    return 0x12;
}
#endif
