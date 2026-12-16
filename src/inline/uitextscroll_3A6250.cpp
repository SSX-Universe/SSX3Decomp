// Out-of-line copies of the inlines in uitextscroll.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/uitextscroll_3A6250.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "uitextscroll.h"
#endif
#include "ui/uitextscroll.h"

INCLUDE_ASM("inline/uitextscroll_3A6250", __13cUITextScroll);
#ifdef SKIP_ASM
// A cUITextScroll built with no screen or parent: the base class constructor with (0, 0), the attribute byte's
// constructor and the line list's.
cUITextScroll::cUITextScroll() : cUIThing(0, 0)
{
}
#endif

INCLUDE_ASM("inline/uitextscroll_3A6250", _$_13cUITextScroll);

INCLUDE_ASM("inline/uitextscroll_3A6250", getType__13cUITextScroll);

INCLUDE_ASM("inline/uitextscroll_3A6250", setFontIndex__13cUITextScrollUc);

INCLUDE_ASM("inline/uitextscroll_3A6250", hasShadow__C13cUITextScroll);

INCLUDE_ASM("inline/uitextscroll_3A6250", isUnicode__C13cUITextScroll);

INCLUDE_ASM("inline/uitextscroll_3A6250", setShadow__13cUITextScrollb);

INCLUDE_ASM("inline/uitextscroll_3A6250", setUnicode__13cUITextScrollb);

INCLUDE_ASM("inline/uitextscroll_3A6250", setShadowColour__13cUITextScrollP5tARGB);

INCLUDE_ASM("inline/uitextscroll_3A6250", first__13cUITextScroll);

INCLUDE_ASM("inline/uitextscroll_3A6250", last__13cUITextScroll);

INCLUDE_ASM("inline/uitextscroll_3A6250", getByIndex__13cUITextScrolli);

INCLUDE_ASM("inline/uitextscroll_3A6250", addToFront__13cUITextScrollP9cListNode);

INCLUDE_ASM("inline/uitextscroll_3A6250", addToEnd__13cUITextScrollP9cListNode);

INCLUDE_ASM("inline/uitextscroll_3A6250", setChatWindowMode__13cUITextScroll);

INCLUDE_ASM("inline/uitextscroll_3A6250", isChatWindowMode__C13cUITextScroll);

INCLUDE_ASM("inline/uitextscroll_3A6250", setSelectedColour__13cUITextScrollRC5tARGB);

INCLUDE_ASM("inline/uitextscroll_3A6250", setScrollBar__13cUITextScrollP12cUIScrollBar);

INCLUDE_ASM("inline/uitextscroll_3A6250", setLinesOffset__13cUITextScrollUs);

INCLUDE_ASM("inline/uitextscroll_3A6250", getLineOffset__C13cUITextScroll);

INCLUDE_ASM("inline/uitextscroll_3A6250", getLineSize__C13cUITextScroll);

INCLUDE_ASM("inline/uitextscroll_3A6250", setSelectedIndex__13cUITextScrollUs);

INCLUDE_ASM("inline/uitextscroll_3A6250", getSelectedIndex__C13cUITextScroll);
