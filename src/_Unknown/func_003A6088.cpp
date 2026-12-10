#include "common.h"
#include <string.h>
#include "ui/uiscreen.h"

INCLUDE_ASM("_Unknown/func_003A6088", setDownHighlight__FP12cUIScrollBarPc);
#ifdef SKIP_ASM
// The out-of-line copy of cUIScrollBar::setDownHighlight (the real method is inline in the header; the class name
// of this copy is unknown): a name that doesn't fit leaves an empty string.
void setDownHighlight(cUIScrollBar* self, char* name)
{
    if (strlen(name) >= 25U) {
        self->mszDownHighlight[0] = 0;
        return;
    }
    strcpy(self->mszDownHighlight, name);
}
#endif
