#include "common.h"
#include "ui/uitext.h"

INCLUDE_ASM("_Unknown/cUIText_dtor", _$_7cUIText);
#ifdef SKIP_ASM
cUIText::~cUIText()
{
    deleteText();
}
#endif
