#include "common.h"
#include "ui/uilistbox.h"

INCLUDE_ASM("_Unknown/func_003A5728", isWrapping__C10cUIListBox);
#ifdef SKIP_ASM
bool cUIListBox::isWrapping() const
{
    return isWrap();
}
#endif
