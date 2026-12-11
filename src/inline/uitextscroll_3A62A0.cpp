// Out-of-line copies of the inlines in uitextscroll.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/uitextscroll_3A62A0.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "uitextscroll.h"
#endif
#include "ui/uitextscroll.h"

INCLUDE_ASM("inline/uitextscroll_3A62A0", __13cUITextScroll);
#ifdef SKIP_ASM
// A cUITextScroll built with no screen or parent: the base class constructor with (0, 0), the attribute byte's
// constructor and the line list's.
cUITextScroll::cUITextScroll() : cUIThing(0, 0)
{
}
#endif

INCLUDE_ASM("inline/uitextscroll_3A62A0", _$_13cUITextScroll);

INCLUDE_ASM("inline/uitextscroll_3A62A0", getType__13cUITextScroll);

INCLUDE_ASM("inline/uitextscroll_3A62A0", setFontIndex__13cUITextScrollUc);

INCLUDE_ASM("inline/uitextscroll_3A62A0", hasShadow__C13cUITextScroll);

INCLUDE_ASM("inline/uitextscroll_3A62A0", isUnicode__C13cUITextScroll);

INCLUDE_ASM("inline/uitextscroll_3A62A0", setShadow__13cUITextScrollb);

INCLUDE_ASM("inline/uitextscroll_3A62A0", setUnicode__13cUITextScrollb);

INCLUDE_ASM("inline/uitextscroll_3A62A0", setShadowColour__13cUITextScrollP5tARGB);

INCLUDE_ASM("inline/uitextscroll_3A62A0", first__13cUITextScroll);

INCLUDE_ASM("inline/uitextscroll_3A62A0", last__13cUITextScroll);

INCLUDE_ASM("inline/uitextscroll_3A62A0", getByIndex__13cUITextScrolli);

INCLUDE_ASM("inline/uitextscroll_3A62A0", addToFront__13cUITextScrollP9cListNode);

INCLUDE_ASM("inline/uitextscroll_3A62A0", addToEnd__13cUITextScrollP9cListNode);

INCLUDE_ASM("inline/uitextscroll_3A62A0", setChatWindowMode__13cUITextScroll);

INCLUDE_ASM("inline/uitextscroll_3A62A0", isChatWindowMode__C13cUITextScroll);

INCLUDE_ASM("inline/uitextscroll_3A62A0", setSelectedColour__13cUITextScrollRC5tARGB);

INCLUDE_ASM("inline/uitextscroll_3A62A0", setScrollBar__13cUITextScrollP12cUIScrollBar);

INCLUDE_ASM("inline/uitextscroll_3A62A0", setLinesOffset__13cUITextScrollUs);

INCLUDE_ASM("inline/uitextscroll_3A62A0", getLineOffset__C13cUITextScroll);

INCLUDE_ASM("inline/uitextscroll_3A62A0", getLineSize__C13cUITextScroll);

INCLUDE_ASM("inline/uitextscroll_3A62A0", setSelectedIndex__13cUITextScrollUs);

INCLUDE_ASM("inline/uitextscroll_3A62A0", getSelectedIndex__C13cUITextScroll);
