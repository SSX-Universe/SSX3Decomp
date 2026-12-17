#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "uiscreen.h"
#endif
#include "ui/uiscreen.h"

INCLUDE_ASM("inline/uiscreen_3A5F60", __12cUIScrollBar);

// Out-of-line copies of the cUIScrollBar inlines in uiscreen.h (see src/inline/README.md); cUIScreen::createObjectByStruct
// inlines them. In retail they follow cUIScrollBar::cUIScrollBar / cUIScrollBar::getType, above.
#include "ui/uiscreen.h"

INCLUDE_ASM("inline/uiscreen_3A5F60", __12cUIScrollBarP9cUIScreenP8cUIThing);

#include "ui/uiscreen.h"

INCLUDE_ASM("inline/uiscreen_3A5F60", getType__12cUIScrollBar);

// Out-of-line copies of the cUIScrollBar inlines in uiscreen.h (see src/inline/README.md); cUIScreen::createObjectByStruct
// inlines them. In retail they follow cUIScrollBar::cUIScrollBar / cUIScrollBar::getType, above.
#include "ui/uiscreen.h"

INCLUDE_ASM("inline/uiscreen_3A5F60", setBackgroundObject__12cUIScrollBarP8cUIThing);

INCLUDE_ASM("inline/uiscreen_3A5F60", setKnobObject__12cUIScrollBarP8cUIThing);

#include "ui/uiscreen.h"

INCLUDE_ASM("inline/uiscreen_3A5F60", setUpArrow__12cUIScrollBarP8cUIThing);

#include "ui/uiscreen.h"

INCLUDE_ASM("inline/uiscreen_3A5F60", setDownArrow__12cUIScrollBarP8cUIThing);

#include "ui/uiscreen.h"

INCLUDE_ASM("inline/uiscreen_3A5F60", setHideOnEmpty__12cUIScrollBarP8cUIThing);

#include "ui/uiscreen.h"

INCLUDE_ASM("inline/uiscreen_3A5F60", setHideState__12cUIScrollBari);

#include <string.h>
#include "ui/uiscreen.h"

INCLUDE_ASM("inline/uiscreen_3A5F60", setUpHighlight__FP12cUIScrollBarPc);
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

#include <string.h>
#include "ui/uiscreen.h"

INCLUDE_ASM("inline/uiscreen_3A5F60", setDownHighlight__FP12cUIScrollBarPc);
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

#include "ui/uiscreen.h"

INCLUDE_ASM("inline/uiscreen_3A5F60", getValue__12cUIScrollBar);
