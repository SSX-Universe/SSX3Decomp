// Out-of-line copies of the inlines in menu.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/bxps2memcard_2D37D8. They come from util/menu.h (and one from opaquevirtual.h) through #pragma
// implementation; compareItems, util/menu's static qsort comparator, is emitted after them.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "menu.h"
#pragma implementation "opaquevirtual.h"
#endif
#include "util/menu.h"
#include "_Unknown/opaquevirtual.h"

INCLUDE_ASM("inline/menu_2D39F8", zeroValue__9cMenuItem);

INCLUDE_ASM("inline/menu_2D39F8", setID__9cMenuItemi);

INCLUDE_ASM("inline/menu_2D39F8", getID__9cMenuItem);

INCLUDE_ASM("inline/menu_2D39F8", setArg__9cMenuItemPv);

INCLUDE_ASM("inline/menu_2D39F8", getArg__9cMenuItem);

INCLUDE_ASM("inline/menu_2D39F8", getNumItems__5cMenu);

INCLUDE_ASM("inline/menu_2D39F8", getItem__5cMenui);

INCLUDE_ASM("inline/menu_2D39F8", getMenu__9cMenuItem);

INCLUDE_ASM("inline/menu_2D39F8", getMenuSys__5cMenu);

INCLUDE_ASM("inline/menu_2D39F8", getFont__5cMenu);

INCLUDE_ASM("inline/menu_2D39F8", getFont__9cMenuItem);

INCLUDE_ASM("inline/menu_2D39F8", _$_13cBoolMenuItem);

INCLUDE_ASM("inline/menu_2D39F8", setValue__13cBoolMenuItemPb);

INCLUDE_ASM("inline/menu_2D39F8", setCaption__13cBoolMenuItemPCc);

INCLUDE_ASM("inline/menu_2D39F8", _$_13cEnumMenuItem);

INCLUDE_ASM("inline/menu_2D39F8", setEnumTags__13cEnumMenuItemiPC11tCFMEnumTag);

INCLUDE_ASM("inline/menu_2D39F8", setEnum__13cEnumMenuItemPi);

INCLUDE_ASM("inline/menu_2D39F8", setCaption__13cEnumMenuItemPCc);

INCLUDE_ASM("inline/menu_2D39F8", getCaption__C13cEnumMenuItem);

INCLUDE_ASM("inline/menu_2D39F8", _$_12cSubMenuItem);

INCLUDE_ASM("inline/menu_2D39F8", setMenu__12cSubMenuItemP5cMenu);

INCLUDE_ASM("inline/menu_2D39F8", getSubMenu__12cSubMenuItem);

INCLUDE_ASM("inline/menu_2D39F8", _$_12cPopMenuItem);

INCLUDE_ASM("inline/menu_2D39F8", setCaption__12cPopMenuItemPCc);

INCLUDE_ASM("inline/menu_2D39F8", _$_16cCommandMenuItem);

INCLUDE_ASM("inline/menu_2D39F8", setStateText__16cCommandMenuItemPCc);

INCLUDE_ASM("inline/menu_2D39F8", setCaption__16cCommandMenuItemPCc);

INCLUDE_ASM("inline/menu_2D39F8", getCaption__16cCommandMenuItem);

INCLUDE_ASM("inline/menu_2D39F8", setData__16cCommandMenuItemPv);

INCLUDE_ASM("inline/menu_2D39F8", getData__16cCommandMenuItem);

INCLUDE_ASM("inline/menu_2D39F8", _$_17cCallbackMenuItem);

INCLUDE_ASM("inline/menu_2D39F8", setCaption__17cCallbackMenuItemPCc);

INCLUDE_ASM("inline/menu_2D39F8", getCaption__17cCallbackMenuItem);

INCLUDE_ASM("inline/menu_2D39F8", _$_13cNullMenuItem);

INCLUDE_ASM("inline/menu_2D39F8", setCaption__13cNullMenuItemPCc);

INCLUDE_ASM("inline/menu_2D39F8", setStateText__13cNullMenuItemPCc);

INCLUDE_ASM("inline/menu_2D39F8", _$_14cSpaceMenuItem);

INCLUDE_ASM("inline/menu_2D39F8", _$_13cCharMenuItem);

INCLUDE_ASM("inline/menu_2D39F8", setValue__13cCharMenuItemPc);

INCLUDE_ASM("inline/menu_2D39F8", setCaption__13cCharMenuItemPCc);

INCLUDE_ASM("inline/menu_2D39F8", _$_12cIntMenuItem);

INCLUDE_ASM("inline/menu_2D39F8", setValue__12cIntMenuItemPi);

INCLUDE_ASM("inline/menu_2D39F8", setCaption__12cIntMenuItemPCc);

INCLUDE_ASM("inline/menu_2D39F8", _$_14cFloatMenuItem);

INCLUDE_ASM("inline/menu_2D39F8", setValue__14cFloatMenuItemPf);

INCLUDE_ASM("inline/menu_2D39F8", setMinMax__14cFloatMenuItemff);

INCLUDE_ASM("inline/menu_2D39F8", setCaption__14cFloatMenuItemPCc);

INCLUDE_ASM("inline/menu_2D39F8", setValueScale__14cFloatMenuItemff);

INCLUDE_ASM("inline/menu_2D39F8", setValue__14cFloatMenuItemf);

INCLUDE_ASM("inline/menu_2D39F8", getValue__14cFloatMenuItem);

INCLUDE_ASM("inline/menu_2D39F8", _$_14cAngleMenuItem);

INCLUDE_ASM("inline/menu_2D39F8", setValue__14cAngleMenuItemPf);

INCLUDE_ASM("inline/menu_2D39F8", setMinMax__14cAngleMenuItemff);

INCLUDE_ASM("inline/menu_2D39F8", setCaption__14cAngleMenuItemPCc);

INCLUDE_ASM("inline/menu_2D39F8", _$_13cTextMenuItem);

INCLUDE_ASM("inline/menu_2D39F8", gettext__13cTextMenuItem);

INCLUDE_ASM("inline/menu_2D39F8", settext__13cTextMenuItemPCc);

INCLUDE_ASM("inline/menu_2D39F8", _$_14cColorMenuItem);

INCLUDE_ASM("inline/menu_2D39F8", _$_19cExpandMenuItemMenu);

INCLUDE_ASM("inline/menu_2D39F8", _$_15cExpandMenuItem);

INCLUDE_ASM("inline/menu_2D39F8", _$_17cRGBTitleMenuItem);

INCLUDE_ASM("inline/menu_2D39F8", setCaption__17cRGBTitleMenuItemPCc);

INCLUDE_ASM("inline/menu_2D39F8", _$_13cARGBMenuItem);

INCLUDE_ASM("inline/menu_2D39F8", setCaption__13cARGBMenuItemPCc);

INCLUDE_ASM("inline/menu_2D39F8", _$_20cVectorTitleMenuItem);

INCLUDE_ASM("inline/menu_2D39F8", setCaption__20cVectorTitleMenuItemPCc);

INCLUDE_ASM("inline/menu_2D39F8", _$_15cVectorMenuItem);

INCLUDE_ASM("inline/menu_2D39F8", setCaption__15cVectorMenuItemPCc);

INCLUDE_ASM("inline/menu_2D39F8", _$_14cGraphMenuItem);

INCLUDE_ASM("inline/menu_2D39F8", setCaption__14cGraphMenuItemPCc);

INCLUDE_ASM("inline/menu_2D39F8", _$_10cErrorMenu);

// A second out-of-line copy of cOpaqueVirtual's inline destructor (the first, _Unknown/func_002D4030, carries the
// name); config/copy_names.txt gives this copy the retail placeholder name.
INCLUDE_ASM("inline/menu_2D39F8", func_002D3FD8);

INCLUDE_ASM("inline/menu_2D39F8", compareItems__FPCvT0);
#ifdef SKIP_ASM
// cMenu::sortItems' qsort comparator: compares the two items with the function sortItems was given.
int compareItems(const void* a, const void* b)
{
    return gpMenuSortCompare(*static_cast<cMenuItem* const*>(a), *static_cast<cMenuItem* const*>(b));
}
#endif
