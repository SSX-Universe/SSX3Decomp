// Out-of-line copies of the cUIScrollBar inlines in uiscreen.h (see src/inline/README.md); cUIScreen::createObjectByStruct
// inlines them. In retail they follow _Unknown/func_003A5F60 / _Unknown/func_003A6000 (cUIScrollBar::getType).
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "uiscreen.h"
#endif
#include "ui/uiscreen.h"

INCLUDE_ASM("inline/uiscreen_3A6008", setBackgroundObject__12cUIScrollBarP8cUIThing);

INCLUDE_ASM("inline/uiscreen_3A6008", setKnobObject__12cUIScrollBarP8cUIThing);
