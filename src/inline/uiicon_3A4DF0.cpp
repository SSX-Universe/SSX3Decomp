// Out-of-line copies of the inlines in ui/uiicon.h (see src/inline/README.md). In retail they follow
// _Unknown/func_003A4DE8. func_003A4EB0 is a second copy of the tAttrIcon constructor (the named one is at
// 0x0021CCC8).
#ifdef SKIP_ASM
#pragma implementation "uiicon.h"
#endif
#include "common.h"
#include "ui/uiicon.h"

INCLUDE_ASM("inline/uiicon_3A4DF0", __7cUIIcon);

INCLUDE_ASM("inline/uiicon_3A4DF0", __7cUIIconP9cUIScreenP8cUIThing);

INCLUDE_ASM("inline/uiicon_3A4DF0", _$_7cUIIcon);

INCLUDE_ASM("inline/uiicon_3A4DF0", getType__7cUIIcon);

INCLUDE_ASM("inline/uiicon_3A4DF0", func_003A4EB0);
#ifdef SKIP_ASM
// Retail's second copy of the constructor (the named one is inline/ovstatehud_21CBA0's). Built here from the same body so
// it can be compared; config/copy_names.txt gives it the retail placeholder name.
cUIIcon::tAttrIcon::tAttrIcon()
{
    mIconTiled = false;
    mIconFlip = false;
    mIconRotate = 0;
}
#endif

INCLUDE_ASM("inline/uiicon_3A4DF0", isTiled__C7cUIIcon);

INCLUDE_ASM("inline/uiicon_3A4DF0", setTiled__7cUIIconb);

INCLUDE_ASM("inline/uiicon_3A4DF0", isIconFlip__C7cUIIcon);

INCLUDE_ASM("inline/uiicon_3A4DF0", setIconFlip__7cUIIconb);

INCLUDE_ASM("inline/uiicon_3A4DF0", isIconRotate__C7cUIIcon);

INCLUDE_ASM("inline/uiicon_3A4DF0", setIconRotate__7cUIIconb);

INCLUDE_ASM("inline/uiicon_3A4DF0", getElement__C7cUIIcon);

INCLUDE_ASM("inline/uiicon_3A4DF0", setElement__7cUIIconPC15cTextureElement);

INCLUDE_ASM("inline/uiicon_3A4DF0", getTexture__C7cUIIcon);

INCLUDE_ASM("inline/uiicon_3A4DF0", setTexture__7cUIIconi);

INCLUDE_ASM("inline/uiicon_3A4DF0", getTileUV__7cUIIcon);

INCLUDE_ASM("inline/uiicon_3A4DF0", setTileUV__7cUIIconG8t2Vector);

INCLUDE_ASM("inline/uiicon_3A4DF0", setTileUV__7cUIIconff);
