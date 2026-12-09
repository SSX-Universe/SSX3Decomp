#include "common.h"
#include "ui/uimenu.h"
#include "ui/uiscreen.h"
#include "ui/uiengine.h"
#include "ui/uiinput.h"
#include "ui/uipair.h"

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
            getScreen()->getParentState()->onWidgetEvent(mpSelected, cUIState::kONGAINFOCUS);
        }
    } else if (mpSelected != 0) {
        unsigned short frame = mpSelected->getKeyframerEvent(1);
        if (frame != 0xFFFF && mpSelected->getScreen() != 0) {
            mpSelected->getScreen()->playFrame(frame, static_cast<cUIThread::tType>(1));
        }
        mpSelected->setFocus(false);
        getScreen()->getParentState()->onWidgetEvent(mpSelected, cUIState::kONLOSEFOCUS);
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
                if (getScreen()->getParentState()->onWidgetMenu(this, cUIMenu::kISHIGHLIGHTABLE, i)) {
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
                if (getScreen()->getParentState()->onWidgetMenu(this, cUIMenu::kISHIGHLIGHTABLE, i)) {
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
        getScreen()->getParentState()->onWidgetEvent(mpSelected, cUIState::kONLOSEFOCUS);
    }
    mpSelected = thing;
    getScreen()->getParentState()->onWidgetEvent(thing, cUIState::kONGAINFOCUS);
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
            getScreen()->getParentState()->onWidgetMenu(this, cUIMenu::kSCROLLUP, mScrollItemOffset);
            getScreen()->getParentState()->onWidgetMenu(this, cUIMenu::kSCROLLUPDATE, mScrollItemOffset);
        } else if (row >= mScrollItemNumVisible) {
            mScrollItemOffset = mScrollItemCurrent - mScrollItemNumVisible + 1;
            row = mScrollItemNumVisible - 1;
            getScreen()->getParentState()->onWidgetMenu(this, cUIMenu::kSCROLLDOWN, mScrollItemOffset);
            getScreen()->getParentState()->onWidgetMenu(this, cUIMenu::kSCROLLUPDATE, mScrollItemOffset);
        }
        setSelected(static_cast<cUIThing*>(mList.getByIndex(row)), mCreateThread);
        getScreen()->getParentState()->onWidgetMenu(this, cUIMenu::kSCROLLCHANGE, mScrollItemOffset);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("ui/uimenu", onInput__7cUIMenuPC8cUIInput);
#ifdef SKIP_ASM
// 98.0%, see docs/problematic_functions.md: cUIThing::isEnabled and isHorizontal are written as mAttr reads
// because their out-of-line copies are separate _Unknown units, so uithing.h can't define them inline.
// The selected item gets the input first. Otherwise the menu's two direction keys move the selection, and the
// button presses go to the screen's state (widget events 4 to 8, then widget menu events 6 to 9), which says
// whether to play the item's keyframe and which sound.
bool cUIMenu::onInput(const cUIInput* input)
{
    if (isStatic() || mpSelected == 0 || !isFocused()) {
        return false;
    }
    if (mpSelected->mAttr.mEnabled && !mpSelected->isStatic() && mpSelected->onInput(input)) {
        return true;
    }

    int sound = 0;
    unsigned char previous = mScrollItemCurrent;
    if ((input->getState(mInputMap[3]) && !mAttr.mOrientation) || (input->getState(mInputMap[1]) && mAttr.mOrientation)) {
        unsigned short frame;
        if (input->getState(mInputMap[3]) && !mAttr.mOrientation) {
            frame = getKeyframerEvent(9);
        } else {
            frame = getKeyframerEvent(7);
        }
        if (frame != 0xFFFF && getScreen() != 0) {
            getScreen()->playFrame(frame, static_cast<cUIThread::tType>(1));
        }
        mScrollItemCurrent = getNext();
        bool changed = onInputChangeItem(previous);
        if (!isDisableDirSound()) {
            if (changed) {
                sound = 1;
            } else {
                sound = mpSelected->getSound(cUIThing::kSOUNDERROR);
            }
        }
    } else if ((input->getState(mInputMap[2]) && !mAttr.mOrientation) ||
               (input->getState(mInputMap[0]) && mAttr.mOrientation)) {
        unsigned short frame;
        if (input->getState(mInputMap[2]) && !mAttr.mOrientation) {
            frame = getKeyframerEvent(8);
        } else {
            frame = getKeyframerEvent(6);
        }
        if (frame != 0xFFFF && getScreen() != 0) {
            getScreen()->playFrame(frame, static_cast<cUIThread::tType>(1));
        }
        mScrollItemCurrent = getPrev();
        bool changed = onInputChangeItem(previous);
        if (!isDisableDirSound()) {
            if (changed) {
                sound = 1;
            } else {
                sound = mpSelected->getSound(cUIThing::kSOUNDERROR);
            }
        }
    } else if (input->isNext()) {
        cUIThing* item = static_cast<cUIThing*>(mList.getByIndex(mScrollItemCurrent - mScrollItemOffset));
        getScreen()->getParentState()->onWidgetEvent(item, cUIState::kONNEXT);
        int flags = getScreen()->getParentState()->onWidgetMenu(this, cUIMenu::kONNEXT, mScrollItemCurrent - mScrollItemOffset);
        if (flags & cUIThing::kDEFAULTFRAMEJUMP) {
            unsigned short frame = item->getKeyframerEvent(2);
            if (frame != 0xFFFF && item->getScreen() != 0) {
                item->getScreen()->playFrame(frame, static_cast<cUIThread::tType>(1));
            }
        }
        if (flags & cUIThing::kDEFAULTSOUND) {
            sound = mpSelected->getSound(cUIThing::kSOUNDSELECT);
        } else if (flags & cUIThing::kERRORSOUND) {
            sound = mpSelected->getSound(cUIThing::kSOUNDERROR);
        }
    } else if (input->isPrevious()) {
        cUIThing* item = static_cast<cUIThing*>(mList.getByIndex(mScrollItemCurrent - mScrollItemOffset));
        getScreen()->getParentState()->onWidgetEvent(item, cUIState::kONPREV);
        int flags = getScreen()->getParentState()->onWidgetMenu(this, cUIMenu::kONPREVIOUS, mScrollItemCurrent - mScrollItemOffset);
        if (flags & cUIThing::kDEFAULTFRAMEJUMP) {
            unsigned short frame = item->getKeyframerEvent(3);
            if (frame != 0xFFFF && item->getScreen() != 0) {
                item->getScreen()->playFrame(frame, static_cast<cUIThread::tType>(1));
            }
        }
        if (flags & cUIThing::kDEFAULTSOUND) {
            sound = mpSelected->getSound(cUIThing::kSOUNDSELECT);
        } else if (flags & cUIThing::kERRORSOUND) {
            sound = mpSelected->getSound(cUIThing::kSOUNDERROR);
        }
    } else if (input->isMisc()) {
        cUIThing* item = static_cast<cUIThing*>(mList.getByIndex(mScrollItemCurrent - mScrollItemOffset));
        getScreen()->getParentState()->onWidgetEvent(item, cUIState::kONMISC);
        int flags = getScreen()->getParentState()->onWidgetMenu(this, cUIMenu::kONMISC, mScrollItemCurrent - mScrollItemOffset);
        if (flags & cUIThing::kDEFAULTFRAMEJUMP) {
            unsigned short frame = item->getKeyframerEvent(5);
            if (frame != 0xFFFF && item->getScreen() != 0) {
                item->getScreen()->playFrame(frame, static_cast<cUIThread::tType>(1));
            }
        }
        if (flags & cUIThing::kDEFAULTSOUND) {
            sound = mpSelected->getSound(cUIThing::kSOUNDSELECT);
        } else if (flags & cUIThing::kERRORSOUND) {
            sound = mpSelected->getSound(cUIThing::kSOUNDERROR);
        }
    } else if (input->isOption()) {
        cUIThing* item = static_cast<cUIThing*>(mList.getByIndex(mScrollItemCurrent - mScrollItemOffset));
        getScreen()->getParentState()->onWidgetEvent(item, cUIState::kONOPTION);
        int flags = getScreen()->getParentState()->onWidgetMenu(this, cUIMenu::kONOPTION, mScrollItemCurrent - mScrollItemOffset);
        if (flags & cUIThing::kDEFAULTFRAMEJUMP) {
            unsigned short frame = item->getKeyframerEvent(4);
            if (frame != 0xFFFF && item->getScreen() != 0) {
                item->getScreen()->playFrame(frame, static_cast<cUIThread::tType>(1));
            }
        }
        if (flags & cUIThing::kDEFAULTSOUND) {
            sound = mpSelected->getSound(cUIThing::kSOUNDSELECT);
        } else if (flags & cUIThing::kERRORSOUND) {
            sound = mpSelected->getSound(cUIThing::kSOUNDERROR);
        }
    } else if (input->isSelect()) {
        cUIThing* item = static_cast<cUIThing*>(mList.getByIndex(mScrollItemCurrent - mScrollItemOffset));
        getScreen()->getParentState()->onWidgetEvent(item, cUIState::kONSELECT);
    } else {
        return false;
    }

    cUISoundInterface* engineSound = getEngine()->mpSound;
    cUISoundInterface* soundInterface = &D_004A5A58;
    if (engineSound) {
        soundInterface = engineSound;
    }
    if (soundInterface) {
        soundInterface->playSound(sound);
    }
    return true;
}
#endif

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

INCLUDE_ASM("ui/uimenu", setScrollBar__7cUIMenuP12cUIScrollBar);
#ifdef SKIP_ASM
void cUIMenu::setScrollBar(cUIScrollBar* scrollBar)
{
    mpScrollBar = scrollBar;
}
#endif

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
            if (getScreen()->getParentState()->onWidgetMenu(this, cUIMenu::kISHIGHLIGHTABLE, i)) {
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

INCLUDE_ASM("ui/uimenu", reverseFindFirstHighlightable__7cUIMenuUc);
#ifdef SKIP_ASM
// The last item from start (clamped to the last one) upwards that can take the highlight, or 0xFF.
unsigned char cUIMenu::reverseFindFirstHighlightable(unsigned char start)
{
    if (start >= mScrollItemNum) {
        start = mScrollItemNum - 1;
    }
    for (short i = start; i >= 0; i--) {
        cUIThing* item = static_cast<cUIThing*>(mList.getByIndex(i));
        if (mScrollMenu) {
            if (getScreen()->getParentState()->onWidgetMenu(this, cUIMenu::kISHIGHLIGHTABLE, i)) {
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
        getScreen()->getParentState()->onWidgetMenu(this, cUIMenu::kSCROLLDOWN, mScrollItemOffset);
        getScreen()->getParentState()->onWidgetMenu(this, cUIMenu::kSCROLLUPDATE, mScrollItemOffset);
    } else if (index < mScrollItemOffset) {
        mScrollItemOffset = index;
        getScreen()->getParentState()->onWidgetMenu(this, cUIMenu::kSCROLLUP, mScrollItemOffset);
        getScreen()->getParentState()->onWidgetMenu(this, cUIMenu::kSCROLLUPDATE, mScrollItemOffset);
    }
    setSelected(static_cast<cUIThing*>(mList.getByIndex(index - mScrollItemOffset)), true);
}
#endif

