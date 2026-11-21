#include "common.h"
#include "util/menu.h"
#include "input/input.h"

INCLUDE_ASM("util/menu", func_002CB880);

INCLUDE_ASM("util/menu", func_002CB8C8);

INCLUDE_ASM("util/menu", func_002CBAC8);

INCLUDE_ASM("util/menu", cMenu_addItem);

INCLUDE_ASM("util/menu", func_002CBD50);

INCLUDE_ASM("util/menu", remAllItems__5cMenu);
#ifdef SKIP_ASM
void cMenu::remAllItems()
{
    FocusItem = 0;
    NumItems = 0;
}
#endif

INCLUDE_ASM("util/menu", func_002CBE20);

INCLUDE_ASM("util/menu", func_002CBE68);

INCLUDE_ASM("util/menu", getFocus__5cMenu);
#ifdef SKIP_ASM
int cMenu::getFocus()
{
    checkFocus();
    return FocusItem;
}
#endif

INCLUDE_ASM("util/menu", getFocusItem__5cMenu);
#ifdef SKIP_ASM
cMenuItem* cMenu::getFocusItem()
{
    return Items[getFocus()];
}
#endif

INCLUDE_ASM("util/menu", onGainFocus__5cMenuP8cMenuSys);
#ifdef SKIP_ASM
void cMenu::onGainFocus(cMenuSys* menuSys)
{
    MenuSys = menuSys;

    // Items may have been removed since this menu was last open.
    if (FocusItem >= NumItems) {
        FocusItem = NumItems - 1;
    }

    Items[FocusItem]->gainFocus(MIGF_FromOutside);
    checkFocus();
}
#endif

INCLUDE_ASM("util/menu", onLoseFocus__5cMenu);
#ifdef SKIP_ASM
void cMenu::onLoseFocus()
{
    Items[FocusItem]->loseFocus();
    MenuSys = 0;
}
#endif

INCLUDE_ASM("util/menu", __8cMenuSys);
#ifdef SKIP_ASM
cMenuSys::cMenuSys()
{
    MenuDepth = 0;
    init();
}
#endif

INCLUDE_ASM("util/menu", _$_8cMenuSys);
#ifdef SKIP_ASM
cMenuSys::~cMenuSys()
{
}
#endif

INCLUDE_ASM("util/menu", init__8cMenuSys);
#ifdef SKIP_ASM
void cMenuSys::init()
{
    Key = kMenuKeyNull;
    setFont(0);
    Active = 0;
    MenuDepth = 0;
    MenuYOffset = 0;
    VKey = -1;
    AsciiKey = -1;
}
#endif

INCLUDE_ASM("util/menu", isActive__8cMenuSys);
#ifdef SKIP_ASM
bool cMenuSys::isActive()
{
    return MenuDepth != 0 && Active != 0;
}
#endif

INCLUDE_ASM("util/menu", activate__8cMenuSysi);
#ifdef SKIP_ASM
void cMenuSys::activate(int active)
{
    Active = active;
}
#endif

INCLUDE_ASM("util/menu", func_002CC0C0);

INCLUDE_ASM("util/menu", getKey__8cMenuSys);
#ifdef SKIP_ASM
tMenuKeys cMenuSys::getKey()
{
    return Key;
}
#endif

INCLUDE_ASM("util/menu", getVKey__8cMenuSys);
#ifdef SKIP_ASM
int cMenuSys::getVKey()
{
    return VKey;
}
#endif

INCLUDE_ASM("util/menu", getAsciiKey__8cMenuSys);
#ifdef SKIP_ASM
int cMenuSys::getAsciiKey()
{
    return AsciiKey;
}
#endif

INCLUDE_ASM("util/menu", getLeft__8cMenuSys);
#ifdef SKIP_ASM
float cMenuSys::getLeft()
{
    return Input->getValue(kIS_MenuLeft);
}
#endif

INCLUDE_ASM("util/menu", getRight__8cMenuSys);
#ifdef SKIP_ASM
float cMenuSys::getRight()
{
    return Input->getValue(kIS_MenuRight);
}
#endif

INCLUDE_ASM("util/menu", getUp__8cMenuSys);
#ifdef SKIP_ASM
float cMenuSys::getUp()
{
    return Input->getValue(kIS_MenuUp);
}
#endif

INCLUDE_ASM("util/menu", getDown__8cMenuSys);
#ifdef SKIP_ASM
float cMenuSys::getDown()
{
    return Input->getValue(kIS_MenuDown);
}
#endif

INCLUDE_ASM("util/menu", getLeftShift__8cMenuSys);
#ifdef SKIP_ASM
bool cMenuSys::getLeftShift()
{
    return Input->getValue(kIS_MenuLeftShift) != 0.0f;
}
#endif

INCLUDE_ASM("util/menu", getRightShift__8cMenuSys);
#ifdef SKIP_ASM
bool cMenuSys::getRightShift()
{
    return Input->getValue(kIS_MenuRightShift) != 0.0f;
}
#endif

INCLUDE_ASM("util/menu", func_002CC350);

INCLUDE_ASM("util/menu", func_002CC3B8);

INCLUDE_ASM("util/menu", func_002CC460);

INCLUDE_ASM("util/menu", func_002CC500);

INCLUDE_ASM("util/menu", func_002CC578);

INCLUDE_ASM("util/menu", func_002CC648);

INCLUDE_ASM("util/menu", func_002CC758);

INCLUDE_ASM("util/menu", func_002CC7B0);

INCLUDE_ASM("util/menu", func_002CC7F8);

INCLUDE_ASM("util/menu", func_002CC838);

INCLUDE_ASM("util/menu", func_002CC8B0);

INCLUDE_ASM("util/menu", func_002CC8F0);

INCLUDE_ASM("util/menu", func_002CCB18);

INCLUDE_ASM("util/menu", func_002CCC38);

INCLUDE_ASM("util/menu", cSubMenuItem_cSubMenuItem);

INCLUDE_ASM("util/menu", func_002CCD20);

INCLUDE_ASM("util/menu", func_002CCD90);

INCLUDE_ASM("util/menu", func_002CCDC8);

INCLUDE_ASM("util/menu", func_002CCDF0);

INCLUDE_ASM("util/menu", func_002CCE38);

INCLUDE_ASM("util/menu", func_002CCEA8);

INCLUDE_ASM("util/menu", func_002CCEE0);

INCLUDE_ASM("util/menu", func_002CCF08);

INCLUDE_ASM("util/menu", func_002CCF50);

INCLUDE_ASM("util/menu", func_002CCF98);

INCLUDE_ASM("util/menu", func_002CCFF8);

INCLUDE_ASM("util/menu", func_002CD008);

INCLUDE_ASM("util/menu", func_002CD090);

INCLUDE_ASM("util/menu", func_002CD0E8);

INCLUDE_ASM("util/menu", func_002CD128);

INCLUDE_ASM("util/menu", func_002CD168);

INCLUDE_ASM("util/menu", func_002CD1C0);

INCLUDE_ASM("util/menu", func_002CD1D0);

INCLUDE_ASM("util/menu", func_002CD240);

INCLUDE_ASM("util/menu", func_002CD278);

INCLUDE_ASM("util/menu", cNullMenuItem_cNullMenuItem);

INCLUDE_ASM("util/menu", func_002CD2E8);

INCLUDE_ASM("util/menu", func_002CD2F0);

INCLUDE_ASM("util/menu", func_002CD328);

INCLUDE_ASM("util/menu", cSpaceMenuItem_cSpaceMenuItem);

INCLUDE_ASM("util/menu", func_002CD398);

INCLUDE_ASM("util/menu", func_002CD3A0);

INCLUDE_ASM("util/menu", func_002CD3F0__Fv);

INCLUDE_ASM("util/menu", func_002CD3F8);

INCLUDE_ASM("util/menu", func_002CD450);

INCLUDE_ASM("util/menu", func_002CD4A0);

INCLUDE_ASM("util/menu", func_002CD528);

INCLUDE_ASM("util/menu", zeroValue__12cIntMenuItem);

INCLUDE_ASM("util/menu", input__12cIntMenuItem);

INCLUDE_ASM("util/menu", preRender__12cIntMenuItem);

INCLUDE_ASM("util/menu", render__12cIntMenuItemRC5tRect);

INCLUDE_ASM("util/menu", func_002CD850);

INCLUDE_ASM("util/menu", func_002CD8A8);

INCLUDE_ASM("util/menu", cIntMenuItem_cIntMenuItem);

INCLUDE_ASM("util/menu", func_002CD978);

INCLUDE_ASM("util/menu", func_002CD9B8);

INCLUDE_ASM("util/menu", func_002CD9D8);

INCLUDE_ASM("util/menu", func_002CDBF0);

INCLUDE_ASM("util/menu", func_002CDC28);

INCLUDE_ASM("util/menu", func_002CDC88);

INCLUDE_ASM("util/menu", cFloatMenuItem_cFloatMenuItem);

INCLUDE_ASM("util/menu", input__14cFloatMenuItem);

INCLUDE_ASM("util/menu", zeroValue__14cFloatMenuItem);

INCLUDE_ASM("util/menu", preRender__14cFloatMenuItem);

INCLUDE_ASM("util/menu", prettyFloat__Ff);

INCLUDE_ASM("util/menu", render__14cFloatMenuItemRC5tRect);

INCLUDE_ASM("util/menu", func_002CE170);

INCLUDE_ASM("util/menu", func_002CE1F0);

INCLUDE_ASM("util/menu", func_002CE368);

INCLUDE_ASM("util/menu", cAngleMenuItem_render);

INCLUDE_ASM("util/menu", func_002CE418);

INCLUDE_ASM("util/menu", func_002CE488);

INCLUDE_ASM("util/menu", func_002CE820);

INCLUDE_ASM("util/menu", func_002CE910);

INCLUDE_ASM("util/menu", cColorMenuItem__cColorMenuItem);

INCLUDE_ASM("util/menu", input__14cColorMenuItem);

INCLUDE_ASM("util/menu", preRender__14cColorMenuItem);

INCLUDE_ASM("util/menu", render__14cColorMenuItemRC5tRect);

INCLUDE_ASM("util/menu", func_002CF788);

INCLUDE_ASM("util/menu", func_002CF7B8);

INCLUDE_ASM("util/menu", func_002CF7E8);

INCLUDE_ASM("util/menu", func_002CF860);

INCLUDE_ASM("util/menu", func_002CF8D8);

INCLUDE_ASM("util/menu", cExpandMenuItem_addItem);

INCLUDE_ASM("util/menu", func_002CF928);

INCLUDE_ASM("util/menu", func_002CF948);

INCLUDE_ASM("util/menu", func_002CF988);

INCLUDE_ASM("util/menu", func_002CFA08);

INCLUDE_ASM("util/menu", func_002CFAF8);

INCLUDE_ASM("util/menu", func_002CFB28);

INCLUDE_ASM("util/menu", func_002CFB58);

INCLUDE_ASM("util/menu", func_002CFD28);

INCLUDE_ASM("util/menu", func_002CFE78);

INCLUDE_ASM("util/menu", func_002CFEF8);

INCLUDE_ASM("util/menu", cRGBTitleMenuItem_cRGBTitleMenuItem);

INCLUDE_ASM("util/menu", func_002CFF80);

INCLUDE_ASM("util/menu", func_002CFF88);

INCLUDE_ASM("util/menu", func_002D0008);

INCLUDE_ASM("util/menu", cARGBMenuItem_cARGBMenuItem);

INCLUDE_ASM("util/menu", func_002D03D0);

INCLUDE_ASM("util/menu", func_002D03F0);

INCLUDE_ASM("util/menu", func_002D0448);

INCLUDE_ASM("util/menu", func_002D0450);

INCLUDE_ASM("util/menu", func_002D0500);

INCLUDE_ASM("util/menu", func_002D05A8);

INCLUDE_ASM("util/menu", func_002D06E8);

