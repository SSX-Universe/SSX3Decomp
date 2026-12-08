// Mixed unit: hasShadow is the out-of-line copy of an inline in ui/uitextscroll.h (see src/inline/README.md).
#ifdef SKIP_ASM
#pragma implementation "uitextscroll.h"
#endif
#include "common.h"
#include "ui/uitextscroll.h"

INCLUDE_ASM("_Unknown/cUITextScroll", _$_13cUITextScroll);
#ifdef SKIP_ASM
cUITextScroll::~cUITextScroll()
{
    clearBuffer();
}
#endif

INCLUDE_ASM("_Unknown/cUITextScroll", getType__13cUITextScroll);
#ifdef SKIP_ASM
char cUITextScroll::getType()
{
    return 0x20;
}
#endif

INCLUDE_ASM("_Unknown/cUITextScroll", setFontIndex__13cUITextScrollUc);
#ifdef SKIP_ASM
void cUITextScroll::setFontIndex(unsigned char font)
{
    mAttrTextScroll.mFont = font;
}
#endif

INCLUDE_ASM("_Unknown/cUITextScroll", hasShadow__C13cUITextScroll);

INCLUDE_ASM("_Unknown/cUITextScroll", isUnicode__C13cUITextScroll);
#ifdef SKIP_ASM
bool cUITextScroll::isUnicode() const
{
    return mAttrTextScroll.mUnicode;
}
#endif

INCLUDE_ASM("_Unknown/cUITextScroll", setShadow__13cUITextScrollb);
#ifdef SKIP_ASM
void cUITextScroll::setShadow(bool shadow)
{
    mAttrTextScroll.mShadow = shadow != 0;
}
#endif

INCLUDE_ASM("_Unknown/cUITextScroll", setUnicode__13cUITextScrollb);
#ifdef SKIP_ASM
void cUITextScroll::setUnicode(bool unicode)
{
    mAttrTextScroll.mUnicode = unicode != 0;
}
#endif

INCLUDE_ASM("_Unknown/cUITextScroll", setShadowColour__13cUITextScrollP5tARGB);
#ifdef SKIP_ASM
void cUITextScroll::setShadowColour(tARGB* colour)
{
    mShadowColour = *colour;
}
#endif
