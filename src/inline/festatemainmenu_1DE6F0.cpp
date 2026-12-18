// Out-of-line copies of the inlines in festatemainmenu.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/festatetitle_1DE690.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "festatemainmenu.h"
#endif
#include "fe/festatemainmenu.h"

INCLUDE_ASM("inline/festatemainmenu_1DE6F0", __16cFEStateMainMenu);

INCLUDE_ASM("inline/festatemainmenu_1DE6F0", _$_16cFEStateMainMenu);

#ifdef VERSION_EU200 // v2.00 overrides cUIState::onRender2D (it only calls it; its vtable slot 0x7C)
INCLUDE_ASM("inline/festatemainmenu_1DE6F0", onRender2D__16cFEStateMainMenu);
#endif
