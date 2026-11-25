#include "common.h"
#include "ui/uilistbox.h"
#include "ui/uiengine.h"

INCLUDE_ASM("ui/uilistbox", func_00399768);

INCLUDE_ASM("ui/uilistbox", setUIData__10cUIListBoxP13tUIBaseObject);

INCLUDE_ASM("ui/uilistbox", getFont__10cUIListBox);
#ifdef SKIP_ASM
// 97%: retail keeps the engine in a0 and the font index in v1 (register allocation only); see problematic_functions.md
cFont* cUIListBox::getFont()
{
    cUIEngine* engine = getEngine();
    if (engine) {
        return engine->mpFontInterface->mFontEntry[mAttrListBox.mFont].mpFont;
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/uilistbox", onInput__10cUIListBoxPC8cUIInput);

INCLUDE_ASM("ui/uilistbox", setUnicodePrivate__10cUIListBoxUcPCUs);

INCLUDE_ASM("ui/uilistbox", updateLocale__10cUIListBox);

INCLUDE_ASM("ui/uilistbox", render2D__10cUIListBoxff);

INCLUDE_ASM("ui/uilistbox", cUIListBox_addEntryByAsciiString);

INCLUDE_ASM("ui/uilistbox", func_0039A4B0);

INCLUDE_ASM("ui/uilistbox", cUIListBox_addEntryByStringID);

INCLUDE_ASM("ui/uilistbox", func_0039A670);

INCLUDE_ASM("ui/uilistbox", func_0039A708);

INCLUDE_ASM("ui/uilistbox", func_0039A738);

INCLUDE_ASM("ui/uilistbox", func_0039A768);

INCLUDE_ASM("ui/uilistbox", func_0039A7A8);

INCLUDE_ASM("ui/uilistbox", func_0039A7C8);

INCLUDE_ASM("ui/uilistbox", cUIListBox_setEntryByAsciiString);

INCLUDE_RODATA("ui/uilistbox", D_00493DC0);

INCLUDE_RODATA("ui/uilistbox", D_00493DD0);

INCLUDE_RODATA("ui/uilistbox", D_00493DE0);

INCLUDE_RODATA("ui/uilistbox", D_00493DF0);

