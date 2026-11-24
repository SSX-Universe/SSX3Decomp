#ifndef UI_UIMENU_H
#define UI_UIMENU_H

#include "common.h"
#include "ui/uithing.h"

// A linked list of UI things. Size 0x1C. Only the members used by decompiled code are declared.
// A list node. The list's mStart and mEnd are sentinels; mEnd links to itself.
class cListNode {
public:
    bool isSentinel() { return mpNext == this; }

    /* 0x0 */ cListNode* mpPrev;
    /* 0x4 */ cListNode* mpNext;
    /* 0x8 */ char Unknown8[0x4];
};

// A linked list of UI things. Size 0x1C.
class cList {
public:
    int size();
    cListNode* first();
    void clear();
    void addToFront(cListNode* node);
    void addToEnd(cListNode* node);

    /* 0x00 */ cListNode mStart;
    /* 0x0C */ cListNode mEnd;
    /* 0x18 */ char Unknown18[0x4];
};

// A UI thing holding a list of child things. The PS2 cUIThing is 0xC smaller than the PSP one, so mList is at
// 0x74 (PSP 0x80).
class cUIGroup : public cUIThing {
public:
    /* 0x74 */ cList mList;
};

// A menu: a group whose children are selectable items. Only the members used by decompiled code are declared.
class cUIMenu : public cUIGroup {
public:
    void setUIData(tUIBaseObject* data);
    void setInputMap(char map);
    void setScrollableMenu(unsigned char numItems);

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
};

#endif /* UI_UIMENU_H */
