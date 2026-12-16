// Out-of-line copies of the inlines in uitext.h (see src/inline/README.md). In retail they follow
// inline/uitext_3A5D60.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "uitext.h"
#endif
#include "ui/uitext.h"

INCLUDE_ASM("inline/uitext_3A5D60", __7cUIText);
#ifdef SKIP_ASM
// A cUIText built with no screen or parent (for the derived classes whose constructors aren't declared yet): the
// base class constructor with (0, 0) and the attribute byte's constructor; the colours and strings stay unset.
cUIText::cUIText() : cUIThing(0, 0)
{
}
#endif

INCLUDE_ASM("inline/uitext_3A5D60", _$_7cUIText);

INCLUDE_ASM("inline/uitext_3A5D60", getType__7cUIText);

INCLUDE_ASM("inline/uitext_3A5D60", setFontIndex__7cUITextUc);

INCLUDE_ASM("inline/uitext_3A5D60", hasShadow__C7cUIText);

INCLUDE_ASM("inline/uitext_3A5D60", isUnicode__C7cUIText);

INCLUDE_ASM("inline/uitext_3A5D60", getUseStaticColour__C7cUIText);

INCLUDE_ASM("inline/uitext_3A5D60", getUseDisabledColour__C7cUIText);

INCLUDE_ASM("inline/uitext_3A5D60", isEllipses__C7cUIText);

INCLUDE_ASM("inline/uitext_3A5D60", setShadow__7cUITextb);

INCLUDE_ASM("inline/uitext_3A5D60", setUnicode__7cUITextb);

INCLUDE_ASM("inline/uitext_3A5D60", setUseStaticColour__7cUITextb);

INCLUDE_ASM("inline/uitext_3A5D60", setUseDisabledColour__7cUITextb);

INCLUDE_ASM("inline/uitext_3A5D60", setEllipses__7cUITextb);

INCLUDE_ASM("inline/uitext_3A5D60", setShadowColour__7cUITextP5tARGB);

INCLUDE_ASM("inline/uitext_3A5D60", setStaticColour__7cUITextP5tARGB);
