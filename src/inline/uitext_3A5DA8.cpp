// Out-of-line copies of the inlines in uitext.h (see src/inline/README.md). In retail they follow
// _Unknown/func_003A5D60.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "uitext.h"
#endif
#include "ui/uitext.h"

INCLUDE_ASM("inline/uitext_3A5DA8", __7cUIText);
#ifdef SKIP_ASM
// A cUIText built with no screen or parent (for the derived classes whose constructors aren't declared yet): the
// base class constructor with (0, 0) and the attribute byte's constructor; the colours and strings stay unset.
cUIText::cUIText() : cUIThing(0, 0)
{
}
#endif

INCLUDE_ASM("inline/uitext_3A5DA8", _$_7cUIText);

INCLUDE_ASM("inline/uitext_3A5DA8", getType__7cUIText);

INCLUDE_ASM("inline/uitext_3A5DA8", setFontIndex__7cUITextUc);

INCLUDE_ASM("inline/uitext_3A5DA8", hasShadow__C7cUIText);

INCLUDE_ASM("inline/uitext_3A5DA8", isUnicode__C7cUIText);

INCLUDE_ASM("inline/uitext_3A5DA8", getUseStaticColour__C7cUIText);

INCLUDE_ASM("inline/uitext_3A5DA8", getUseDisabledColour__C7cUIText);

INCLUDE_ASM("inline/uitext_3A5DA8", isEllipses__C7cUIText);

INCLUDE_ASM("inline/uitext_3A5DA8", setShadow__7cUITextb);

INCLUDE_ASM("inline/uitext_3A5DA8", setUnicode__7cUITextb);

INCLUDE_ASM("inline/uitext_3A5DA8", setUseStaticColour__7cUITextb);

INCLUDE_ASM("inline/uitext_3A5DA8", setUseDisabledColour__7cUITextb);

INCLUDE_ASM("inline/uitext_3A5DA8", setEllipses__7cUITextb);

INCLUDE_ASM("inline/uitext_3A5DA8", setShadowColour__7cUITextP5tARGB);

INCLUDE_ASM("inline/uitext_3A5DA8", setStaticColour__7cUITextP5tARGB);
