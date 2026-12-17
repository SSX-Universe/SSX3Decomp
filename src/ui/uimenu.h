#ifndef UI_UIMENU_H
#define UI_UIMENU_H
#pragma interface

#include "common.h"
#include "ui/uithing.h"

class cUIScrollBar;

// A linked list of UI things. Size 0x1C.
class cList {
public:
    cList();
    virtual ~cList() { destroyList(); }

    int size();
    cListNode* first();
    cListNode* last(); // the last node, or 0 when empty (PSP name, by method order)
    cListNode* getByID(int id); // always 0, no callers. PSP name by method order; the PSP emits no body, so the int parameter is inferred from getByIndex
    void* traverseFlat(cListOperator* pOperator);
    void* traverseRecurse(cListOperator* pOperator);
    void clear();
    void destroyList();
    cListNode* getByIndex(int index);
    void addToFront(cListNode* pNode);
    void addToEnd(cListNode* pNode);

    /* 0x00 */ cListNode mStart;
    /* 0x0C */ cListNode mEnd;
    // vtable pointer at 0x18
};

// A UI thing holding a list of child things. The PS2 cUIThing is 0xC smaller than the PSP one, so mList is at
// 0x74 (PSP 0x80).
class cUIGroup : public cUIThing {
public:
    cUIGroup() : cUIThing(0, 0) {}
    cUIGroup(cUIScreen* screen, cUIThing* parent) : cUIThing(screen, parent) {} // PSP name
    virtual ~cUIGroup() {}
    virtual cUIThing* getObjectByHashName(unsigned int hashname);
    virtual void* traverseFlat(cListOperator* pOperator) { return pOperator->onListNode(this); }
    virtual void* traverseRecurse(cListOperator* pOperator)
    {
        if (pOperator->onListNode(this)) {
            return this;
        }
        return mList.traverseRecurse(pOperator);
    }
    virtual void updateLocale();
    virtual void render2D(float x, float y);
    virtual void update(unsigned short FrameNum);
    virtual void render3D(cUIRenderContext* pRenCon);
    virtual bool onInput(const cUIInput* pInput);
    virtual void setFocus(bool focus);
    virtual void setUIData(tUIBaseObject* pUIBase); // PSP name
    virtual char getType() { return 0x10; } // PSP name

    // Forwarders to mList. getByIndex and addToEnd are PSP names; first, last and addToFront are descriptive
    // (after the cList methods they call).
    cListNode* first() { return mList.first(); }
    cListNode* last() { return mList.last(); }
    cListNode* getByIndex(int index) { return mList.getByIndex(index); }
    void addToFront(cListNode* node) { mList.addToFront(node); }
    void addToEnd(cListNode* node) { mList.addToEnd(node); }

    /* 0x74 */ cList mList;
};

// A menu: a group whose children are selectable items. Only the members used by decompiled code are declared.
class cUIMenu : public cUIGroup {
public:
    // Menu events passed to onWidgetMenu (PSP names).
    enum tUIMenuEvent {
        kISSELECTABLE = 0,
        kISHIGHLIGHTABLE = 1,
        kSCROLLUP = 2,
        kSCROLLDOWN = 3,
        kSCROLLUPDATE = 4,
        kSCROLLCHANGE = 5,
        kONNEXT = 6,
        kONPREVIOUS = 7,
        kONOPTION = 8,
        kONMISC = 9,
    };

    // PSP name. The PS2 header declares its four flag bits directly at 0x90 (so the chars after them share the
    // word); the constructor, out of line in inline/uimenu_3A4FE0, clears them through this struct's bits.
    struct tAttrMenu {
        tAttrMenu();
        unsigned char mCreateThread : 1;
        unsigned char mFlipInput : 1;
        unsigned char mScrollMenu : 1;
        unsigned char mDisableDirSound : 1;
        // Constructs it in place over the bits (not a PSP member).
        static void* operator new(unsigned int, void* place) { return place; }
    };

    // PSP name.
    cUIMenu(cUIScreen* pScreen, cUIThing* parent) : cUIGroup(pScreen, parent)
    {
        new (reinterpret_cast<char*>(this) + 0x90) tAttrMenu;
        mScrollItemCurrent = 0;
        mScrollItemNum = 0;
        mScrollItemNumVisible = 0;
        mScrollItemOffset = 0;
        mpScrollBar = 0;
        mpSelected = 0;
        mStoredIndex = 0xFF;
    }
    virtual ~cUIMenu() {}
    virtual char getType() { return 0x13; }
    virtual void setFocus(bool focus);
    // PSP names; the PS2 emits these as out-of-line copies in inline/uimenu_3A52A0.
    bool isFlipInput() const { return mFlipInput; }
    void setFlipInput(bool flip) { mFlipInput = flip != 0; }
    bool isDisableDirSound() const { return mDisableDirSound; }
    void setDisableDirSound(bool a) { mDisableDirSound = a != 0; }
    bool isCreateThead() const { return mCreateThread; }
    void setCreateThread(bool create) { mCreateThread = create != 0; }
    unsigned char getScrollIndex() const { return mScrollItemCurrent; }
    unsigned char getScrollOffset() const { return mScrollItemOffset; }
    unsigned char getScrollNum() const { return mScrollItemNum; }
    void setScrollIndex(unsigned char index) { mScrollItemCurrent = index; }
    void setScrollNum(unsigned char num) { mScrollItemNum = num; }
    void setScrollOffset(unsigned char offset) { mScrollItemOffset = offset; }
    void setUIData(tUIBaseObject* pUIBase);
    virtual void render2D(float x, float y);
    virtual bool onInput(const cUIInput* input);
    void setInputMap(char value);
    void setScrollableMenu(unsigned char NumItems);
    void setSelectedByIndex(unsigned char Index);
    // Moves the selection to thing; playAnim plays its gain-focus animation instead of jumping to it.
    void setSelected(cUIThing* pWidget, bool createContext);
    bool onInputChangeItem(unsigned char OldScrollItemCurrent);
    unsigned char getSelectedIndex() const { return mScrollItemCurrent; }
    cUIThing* getSelected() const { return mpSelected; }
    unsigned char findFirstHighlightable(unsigned char startIndex);
    unsigned char reverseFindFirstHighlightable(unsigned char start);
    void setScrollBar(cUIScrollBar* scrollBar);
    unsigned char getNext();
    unsigned char getPrev();

    // mAttrMenu (tAttrMenu in the PSP build); declared inline so the chars after it share its word, as on PS2.
    /* 0x90 */ unsigned int mCreateThread : 1;
    /* 0x90 */ unsigned int mFlipInput : 1;
    /* 0x90 */ unsigned int mScrollMenu : 1;
    /* 0x90 */ unsigned int mDisableDirSound : 1;
    /* 0x91 */ char mInputMap[4];
    /* 0x95 */ unsigned char mScrollItemCurrent;
    /* 0x96 */ unsigned char mScrollItemNum;
    /* 0x97 */ unsigned char mScrollItemNumVisible;
    /* 0x98 */ unsigned char mScrollItemOffset;
    /* 0x99 */ char Unknown99[0x3];
    /* 0x9C */ cUIScrollBar* mpScrollBar;
    /* 0xA0 */ cUIThing* mpSelected; // PSP 0xB0
    /* 0xA4 */ unsigned char mStoredIndex; // PSP 0xB4: kept while the menu can't take a selection
};

// Defined after cUIMenu, so its constructor calls this (as retail does) instead of inlining it.
inline cUIMenu::tAttrMenu::tAttrMenu()
{
    mCreateThread = 0;
    mFlipInput = 0;
    mScrollMenu = 0;
    mDisableDirSound = 0;
}

#endif /* UI_UIMENU_H */
