#include "common.h"
#include <string.h>
#include "ui/uiscreen.h"

INCLUDE_ASM("_Unknown/func_003A6038", setUpHighlight__FP12cUIScrollBarPc);
#ifdef SKIP_ASM
// The out-of-line copy of cUIScrollBar::setUpHighlight (the real method is inline in the header; the class name of
// this copy is unknown): a name that doesn't fit leaves an empty string.
void setUpHighlight(cUIScrollBar* self, char* name)
{
    if (strlen(name) >= 25U) {
        self->mszUpHighlight[0] = 0;
        return;
    }
    strcpy(self->mszUpHighlight, name);
}
#endif
