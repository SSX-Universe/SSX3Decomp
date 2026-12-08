// Out-of-line copies of the inlines in uitextscroll.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_003A6250.
#ifdef SKIP_ASM
#pragma implementation "uitextscroll.h"
#endif
#include "common.h"
#include "ui/uitextscroll.h"

INCLUDE_ASM("inline/uitextscroll_3A62A0", _$_13cUITextScroll);
#ifdef SKIP_ASM
cUITextScroll::~cUITextScroll()
{
    clearBuffer();
}
#endif

INCLUDE_ASM("inline/uitextscroll_3A62A0", getType__13cUITextScroll);
#ifdef SKIP_ASM
char cUITextScroll::getType()
{
    return 0x20;
}
#endif

INCLUDE_ASM("inline/uitextscroll_3A62A0", setFontIndex__13cUITextScrollUc);
#ifdef SKIP_ASM
void cUITextScroll::setFontIndex(unsigned char font)
{
    mAttrTextScroll.mFont = font;
}
#endif

INCLUDE_ASM("inline/uitextscroll_3A62A0", hasShadow__C13cUITextScroll);

INCLUDE_ASM("inline/uitextscroll_3A62A0", isUnicode__C13cUITextScroll);
#ifdef SKIP_ASM
bool cUITextScroll::isUnicode() const
{
    return mAttrTextScroll.mUnicode;
}
#endif

INCLUDE_ASM("inline/uitextscroll_3A62A0", setShadow__13cUITextScrollb);
#ifdef SKIP_ASM
void cUITextScroll::setShadow(bool shadow)
{
    mAttrTextScroll.mShadow = shadow != 0;
}
#endif

INCLUDE_ASM("inline/uitextscroll_3A62A0", setUnicode__13cUITextScrollb);
#ifdef SKIP_ASM
void cUITextScroll::setUnicode(bool unicode)
{
    mAttrTextScroll.mUnicode = unicode != 0;
}
#endif

INCLUDE_ASM("inline/uitextscroll_3A62A0", setShadowColour__13cUITextScrollP5tARGB);
#ifdef SKIP_ASM
void cUITextScroll::setShadowColour(tARGB* colour)
{
    mShadowColour = *colour;
}
#endif
