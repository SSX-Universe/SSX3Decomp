#include "common.h"
#include "ui/uilistbox.h"

INCLUDE_ASM("_Unknown/func_003A5738", setWrapping__10cUIListBoxb);
#ifdef SKIP_ASM
void cUIListBox::setWrapping(bool wrap)
{
    setWrap(wrap != 0);
}
#endif
