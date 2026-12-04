#include "common.h"
#include "ui/uilistbox.h"

INCLUDE_ASM("_Unknown/cUIListBox_dtor", _$_10cUIListBox);
#ifdef SKIP_ASM
cUIListBox::~cUIListBox()
{
    deleteAllEntries();
}
#endif
