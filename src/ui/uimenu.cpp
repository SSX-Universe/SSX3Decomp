#include "common.h"
#include "ui/uimenu.h"
#include "ui/uiscreen.h"

INCLUDE_ASM("ui/uimenu", setFocus__7cUIMenub);
#ifdef SKIP_ASM
// Gaining the focus restores a remembered selection, or selects the first item that can take the highlight;
// otherwise the selected item gains or loses the focus along with the menu, playing its animation.
void cUIMenu::setFocus(bool focus)
{
    cUIThing::setFocus(focus);
    if (focus) {
        if (mStoredIndex != 0xFF) {
            setSelectedByIndex(mStoredIndex);
        } else if (mpSelected == 0) {
            unsigned char index = findFirstHighlightable(0);
            if (index == 0xFF) {
                index = 0;
            }
            setSelectedByIndex(index);
        } else if (!mpSelected->isFocused()) {
            unsigned short frame = mpSelected->getKeyframerEvent(0);
            if (frame != 0xFFFF && mpSelected->getScreen() != 0) {
                mpSelected->getScreen()->playFrame(frame, static_cast<cUIThread::tType>(1));
            }
            mpSelected->setFocus(true);
            getScreen()->getParentState()->onWidgetEvent(mpSelected, 1);
        }
    } else if (mpSelected != 0) {
        unsigned short frame = mpSelected->getKeyframerEvent(1);
        if (frame != 0xFFFF && mpSelected->getScreen() != 0) {
            mpSelected->getScreen()->playFrame(frame, static_cast<cUIThread::tType>(1));
        }
        mpSelected->setFocus(false);
        getScreen()->getParentState()->onWidgetEvent(mpSelected, 2);
    }
}
#endif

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
#ifdef SKIP_ASM
// The next item that can take the highlight, wrapping to the first one if the menu wraps. Returns the
// selected index if it reaches the bottom of a menu that doesn't wrap.
unsigned char cUIMenu::getNext()
{
    unsigned char count = mScrollItemNum;
    unsigned char i = mScrollItemCurrent + 1;
    do {
        if (i < mScrollItemNum) {
            if (mScrollMenu) {
                if (getScreen()->getParentState()->onWidgetMenu(this, 1, i)) {
                    return i;
                }
            } else {
                if (!static_cast<cUIThing*>(mList.getByIndex(i))->isStatic()) {
                    return i;
                }
            }
            i++;
        } else if (isWrap()) {
            i = 0;
        } else {
            return mScrollItemCurrent;
        }
    } while (count-- != 0);
    return 0;
}
#endif

INCLUDE_ASM("ui/uimenu", getPrev__7cUIMenu);
#ifdef SKIP_ASM
// The previous item that can take the highlight, wrapping to the last one if the menu wraps. Returns the
// selected index if it reaches the top of a menu that doesn't wrap.
unsigned char cUIMenu::getPrev()
{
    unsigned char count = mScrollItemNum;
    unsigned char i = mScrollItemCurrent - 1;
    do {
        if (i != 0xFF) {
            if (mScrollMenu) {
                if (getScreen()->getParentState()->onWidgetMenu(this, 1, i)) {
                    return i;
                }
            } else {
                if (!static_cast<cUIThing*>(mList.getByIndex(i))->isStatic()) {
                    return i;
                }
            }
            i--;
        } else if (isWrap()) {
            i = mScrollItemNum - 1;
        } else {
            return mScrollItemCurrent;
        }
    } while (count-- != 0);
    return 0;
}
#endif

INCLUDE_ASM("ui/uimenu", setSelected__7cUIMenuP8cUIThingb);
#ifdef SKIP_ASM
void cUIMenu::setSelected(cUIThing* thing, bool playAnim)
{
    mStoredIndex = 0xFF;
    if (mpSelected != 0 && mpSelected->isFocused()) {
        unsigned short frame = mpSelected->getKeyframerEvent(1);
        if (frame != 0xFFFF && mpSelected->getScreen() != 0) {
            mpSelected->getScreen()->playFrame(frame, static_cast<cUIThread::tType>(1));
        }
        mpSelected->setFocus(false);
        getScreen()->getParentState()->onWidgetEvent(mpSelected, 2);
    }
    mpSelected = thing;
    getScreen()->getParentState()->onWidgetEvent(thing, 1);
    mpSelected->setFocus(true);
    unsigned short frame = mpSelected->getKeyframerEvent(0);
    if (frame != 0xFFFF && mpSelected->getScreen() != 0) {
        if (playAnim) {
            mpSelected->getScreen()->playFrame(frame, static_cast<cUIThread::tType>(1));
        } else {
            mpSelected->getScreen()->jumpToFrame(frame);
        }
    }
}
#endif

INCLUDE_ASM("ui/uimenu", onInputChangeItem__7cUIMenuUc);
#ifdef SKIP_ASM
// Scrolls so the selected item is visible and highlights it. Returns false if index is already selected.
// The screen's state hears about scrolling (widget events 2 up, 3 down, then 4) and the new selection (5).
bool cUIMenu::onInputChangeItem(unsigned char index)
{
    if (index != mScrollItemCurrent) {
        short row = mScrollItemCurrent - mScrollItemOffset;
        if (row < 0) {
            mScrollItemOffset = mScrollItemCurrent;
            row = 0;
            getScreen()->getParentState()->onWidgetMenu(this, 2, mScrollItemOffset);
            getScreen()->getParentState()->onWidgetMenu(this, 4, mScrollItemOffset);
        } else if (row >= mScrollItemNumVisible) {
            mScrollItemOffset = mScrollItemCurrent - mScrollItemNumVisible + 1;
            row = mScrollItemNumVisible - 1;
            getScreen()->getParentState()->onWidgetMenu(this, 3, mScrollItemOffset);
            getScreen()->getParentState()->onWidgetMenu(this, 4, mScrollItemOffset);
        }
        setSelected(static_cast<cUIThing*>(mList.getByIndex(row)), mCreateThread);
        getScreen()->getParentState()->onWidgetMenu(this, 5, mScrollItemOffset);
        return true;
    }
    return false;
}
#endif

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
#ifdef SKIP_ASM
// The first item from start (0xFF means the top) that can take the highlight, or 0xFF. In a scrolling menu the
// screen's state is asked about each item (widget event 1); otherwise static items are skipped.
unsigned char cUIMenu::findFirstHighlightable(unsigned char start)
{
    if (start == 0xFF) {
        start = 0;
    }
    for (unsigned char i = start; i < mScrollItemNum; i++) {
        cUIThing* item = static_cast<cUIThing*>(mList.getByIndex(i));
        if (mScrollMenu) {
            if (getScreen()->getParentState()->onWidgetMenu(this, 1, i)) {
                return i;
            }
        } else {
            if (!item->isStatic()) {
                return i;
            }
        }
    }
    return 0xFF;
}
#endif

INCLUDE_ASM("ui/uimenu", func_0039B878);

INCLUDE_ASM("ui/uimenu", setSelectedByIndex__7cUIMenuUc);
#ifdef SKIP_ASM
// Selects an item, scrolling it into view; the state is told about the new offset (widget events 2 or 3, then
// 4). Without the focus, or with the state disabled, the index is only remembered.
void cUIMenu::setSelectedByIndex(unsigned char index)
{
    if (!isFocused() || !getScreen()->getParentState()->isEnabled()) {
        mStoredIndex = index;
        return;
    }
    mScrollItemCurrent = index;
    if (index >= mScrollItemOffset + mScrollItemNumVisible) {
        mScrollItemOffset = index - mScrollItemNumVisible + 1;
        getScreen()->getParentState()->onWidgetMenu(this, 3, mScrollItemOffset);
        getScreen()->getParentState()->onWidgetMenu(this, 4, mScrollItemOffset);
    } else if (index < mScrollItemOffset) {
        mScrollItemOffset = index;
        getScreen()->getParentState()->onWidgetMenu(this, 2, mScrollItemOffset);
        getScreen()->getParentState()->onWidgetMenu(this, 4, mScrollItemOffset);
    }
    setSelected(static_cast<cUIThing*>(mList.getByIndex(index - mScrollItemOffset)), true);
}
#endif

