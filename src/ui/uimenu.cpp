#include "common.h"
#include "ui/uimenu.h"
#include "ui/uiscreen.h"

INCLUDE_ASM("ui/uimenu", setFocus__7cUIMenub);

INCLUDE_ASM("ui/uimenu", setUIData__7cUIMenuP13tUIBaseObject);
#ifdef SKIP_ASM
void cUIMenu::setUIData(tUIBaseObject* data)
{
    cUIThing::setUIData(data);
    mScrollItemNum = mScrollItemNumVisible = mList.size();
    setInputMap(0);
}
#endif

INCLUDE_ASM("ui/uimenu", setInputMap__7cUIMenuc);
#ifdef SKIP_ASM
// Map 0 is up/down, any other map uses the other four directions.
void cUIMenu::setInputMap(char map)
{
    if (map == 0)
    {
        mInputMap[0] = 0;
        mInputMap[1] = 1;
        mInputMap[2] = 2;
        mInputMap[3] = 3;
    }
    else
    {
        mInputMap[0] = 4;
        mInputMap[1] = 5;
        mInputMap[2] = 6;
        mInputMap[3] = 7;
    }
}
#endif

INCLUDE_ASM("ui/uimenu", getNext__7cUIMenu);

INCLUDE_ASM("ui/uimenu", getPrev__7cUIMenu);

INCLUDE_ASM("ui/uimenu", setSelected__7cUIMenuP8cUIThingb);

INCLUDE_ASM("ui/uimenu", onInputChangeItem__7cUIMenuUc);

INCLUDE_ASM("ui/uimenu", onInput__7cUIMenuPC8cUIInput);

INCLUDE_ASM("ui/uimenu", render2D__7cUIMenuff);
#ifdef SKIP_ASM
void cUIMenu::render2D(float x, float y)
{
    if (mpScrollBar) {
        mpScrollBar->setValues(mScrollItemOffset, mScrollItemNumVisible, mScrollItemNum);
    }
    cListNode* node = mList.first();
    if (node) {
        do {
            cUIThing* thing = static_cast<cUIThing*>(node);
            if (thing->isVisible()) {
                thing->render2D(mPosition.x + x, mPosition.y + y);
            }
            node = node->next();
        } while (!node->isSentinel());
    }
}
#endif

INCLUDE_ASM("ui/uimenu", setScrollableMenu__7cUIMenuUc);
#ifdef SKIP_ASM
void cUIMenu::setScrollableMenu(unsigned char numItems)
{
    mScrollItemCurrent = 0;
    mScrollItemNum = numItems;
    mScrollMenu = true;
    mScrollItemNumVisible = mList.size();
    mScrollItemOffset = 0;
}
#endif

INCLUDE_ASM("ui/uimenu", func_0039B7A8);

INCLUDE_ASM("ui/uimenu", findFirstHighlightable__7cUIMenuUc);

INCLUDE_ASM("ui/uimenu", func_0039B878);

INCLUDE_ASM("ui/uimenu", setSelectedByIndex__7cUIMenuUc);

