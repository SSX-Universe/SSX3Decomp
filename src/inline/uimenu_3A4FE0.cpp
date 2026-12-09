// Out-of-line copies of the inlines in uimenu.h (see src/inline/README.md). In retail they follow
// _Unknown/func_003A4FB8 (cUIIcon::setTileUV(float, float)).
// __Q27cUIMenu9tAttrMenu is the PSP tAttrMenu constructor; the PS2 header declares its bits directly in
// cUIMenu, so that copy stays asm.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "uimenu.h"
#endif
#include "ui/uimenu.h"

INCLUDE_ASM("inline/uimenu_3A4FE0", __8cUIGroup);

INCLUDE_ASM("inline/uimenu_3A4FE0", __8cUIGroupP9cUIScreenP8cUIThing);

INCLUDE_ASM("inline/uimenu_3A4FE0", _$_8cUIGroup);

INCLUDE_ASM("inline/uimenu_3A4FE0", getType__8cUIGroup);

INCLUDE_ASM("inline/uimenu_3A4FE0", first__8cUIGroup);

INCLUDE_ASM("inline/uimenu_3A4FE0", last__8cUIGroup);

INCLUDE_ASM("inline/uimenu_3A4FE0", getByIndex__8cUIGroupi);

INCLUDE_ASM("inline/uimenu_3A4FE0", addToFront__8cUIGroupP9cListNode);

INCLUDE_ASM("inline/uimenu_3A4FE0", addToEnd__8cUIGroupP9cListNode);

INCLUDE_ASM("inline/uimenu_3A4FE0", traverseFlat__8cUIGroupP13cListOperator);

INCLUDE_ASM("inline/uimenu_3A4FE0", traverseRecurse__8cUIGroupP13cListOperator);

INCLUDE_ASM("inline/uimenu_3A4FE0", __7cUIMenuP9cUIScreenP8cUIThing);

INCLUDE_ASM("inline/uimenu_3A4FE0", _$_7cUIMenu);

INCLUDE_ASM("inline/uimenu_3A4FE0", getType__7cUIMenu);

INCLUDE_ASM("inline/uimenu_3A4FE0", __Q27cUIMenu9tAttrMenu);

INCLUDE_ASM("inline/uimenu_3A4FE0", isFlipInput__C7cUIMenu);

INCLUDE_ASM("inline/uimenu_3A4FE0", setFlipInput__7cUIMenub);

INCLUDE_ASM("inline/uimenu_3A4FE0", isDisableDirSound__C7cUIMenu);

INCLUDE_ASM("inline/uimenu_3A4FE0", setDisableDirSound__7cUIMenub);

INCLUDE_ASM("inline/uimenu_3A4FE0", isCreateThead__C7cUIMenu);

INCLUDE_ASM("inline/uimenu_3A4FE0", setCreateThread__7cUIMenub);

INCLUDE_ASM("inline/uimenu_3A4FE0", getScrollIndex__C7cUIMenu);

INCLUDE_ASM("inline/uimenu_3A4FE0", getScrollOffset__C7cUIMenu);

INCLUDE_ASM("inline/uimenu_3A4FE0", getScrollNum__C7cUIMenu);

INCLUDE_ASM("inline/uimenu_3A4FE0", setScrollIndex__7cUIMenuUc);

INCLUDE_ASM("inline/uimenu_3A4FE0", setScrollNum__7cUIMenuUc);

INCLUDE_ASM("inline/uimenu_3A4FE0", setScrollOffset__7cUIMenuUc);

INCLUDE_ASM("inline/uimenu_3A4FE0", getSelected__C7cUIMenu);

INCLUDE_ASM("inline/uimenu_3A4FE0", getSelectedIndex__C7cUIMenu);
