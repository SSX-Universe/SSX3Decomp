#ifndef FE_FESTATECHAREQUIP_H
#define FE_FESTATECHAREQUIP_H

#include "common.h"
#include "fe/festate.h"

class cUIText;
class cBEProfileLib;

// A piece of equipment in the list (no source name; only what decompiled code uses is declared).
struct tUnknownEquipItem {
    /* 0x00 */ char Unknown00[0x4];
    /* 0x04 */ short mId;
    /* 0x06 */ char Unknown06[0x4];
    /* 0x0A */ short mSortKey;
    /* 0x0C */ char Unknown0C[0x2];
    /* 0x0E */ short mCost; // in tens
    /* 0x10 */ char Unknown10[0x4];
    /* 0x14 */ const char* mName;
};

// The BE interface number 9 (kInt_Unknown9; its real name isn't known).
class tUnknownBEInterface9 {
public:
    cBEProfileLib* func_0014AD28(int profile, int character); // the career record
    int func_0014B560(int profile, int category, int item, int unknown); // an item's price
};

// The character equipment screen (the July 17 prototype's class name, vtable _vt$17cFEStateCharEquip; the
// retail vtable at 0x46A548 follows cUIState's slot order). Only what decompiled code uses is declared.
class cFEStateCharEquip : public cFEState {
public:
    virtual void onCreateScreen();
    virtual void onDestroyScreen();
    virtual void onGainFocus(cUIState* previous);
    virtual void onLoseFocus(cUIState* next);
    virtual void onUpdate();
    virtual void onPopupEvent(cUIState* popup, unsigned int event);

    static int func_00198DA0(const void* first, const void* second); // qsort order of two items
    void func_0019A1E0(); // shows the item once its file has loaded
    void func_0019A238();
    void func_0019A308();
    void func_0019A3D0(); // switches between buying and equipping
    void func_0019A498(); // releases the preview file
    void func_0019A638();
    void func_0019A758();
    void func_0019A798();
    void func_0019A9B8();
    void func_0019AA08();
    void func_0019AB78();
    void func_0019ACA0();
    void func_0019B180(int unknown);
    int func_0019B458(int index); // removes an item from the list
    int func_0019B518();          // fills the visible rows
    int func_0019B598();
    void func_0019B618(int unknown1, int unknown2);
    void func_0019B7E0(int row);
    void func_0019BA60(int row);
    void func_0019BBA0(); // shows the price
    void func_0019BC90(); // places the scroll thumb
    void func_0019BD48(int unknown);
    void func_0019BE80(); // looks the selected item's price up
    void func_0019BFE8();
    void func_0019C7E8(tUnknownEquipItem* item); // opens the buy popup
    void updateHeading(int unknown);

    /* 0x048 */ cUIText* mpTitleText;
    /* 0x04C */ char Unknown04C[0x4];
    /* 0x050 */ cUIText* mpBuyText;
    /* 0x054 */ char Unknown054[0x8];
    /* 0x05C */ cUIMenu* mpMenu;
    /* 0x060 */ cUIThing* Unknown060;
    /* 0x064 */ cUIText* mpPriceText;
    /* 0x068 */ char Unknown068[0x4];
    /* 0x06C */ cUIThing* Unknown06C;
    /* 0x070 */ cUIThing* mpScrollThumb;
    /* 0x074 */ char Unknown074[0xC];
    /* 0x080 */ cUIThing* Unknown080;
    /* 0x084 */ char Unknown084[0x38];
    /* 0x0BC */ int mCategory;
    /* 0x0C0 */ int mPrice;
    /* 0x0C4 */ int mScrollValue;
    /* 0x0C8 */ int mMode; // 1 while equipping
    /* 0x0CC */ char Unknown0CC[0x4];
    /* 0x0D0 */ char Unknown0D0[0x50];
    /* 0x120 */ int Unknown120;
    /* 0x124 */ tUnknownEquipItem* mItems[525];
    /* 0x958 */ int mNumItems;
    /* 0x95C */ int Unknown95C;
    /* 0x960 */ char Unknown960[0x100];
    /* 0xA60 */ int mLoaded;
    /* 0xA64 */ int mFileSlot;
    /* 0xA68 */ int UnknownA68;
    /* 0xA6C */ int mPreviewSlot;
    /* 0xA70 */ char UnknownA70[0x34];
    /* 0xAA4 */ int UnknownAA4;
    /* 0xAA8 */ float UnknownAA8;
    /* 0xAAC */ int UnknownAAC;
};

// The size of Unknown0D0's fill value, and the scroll bar's maximum (small data).
extern int D_004A11D0;
extern int D_004A18D8;

// The text for a money amount, e.g. "$1,000".
const char* getDollarString(int amount);

#endif /* FE_FESTATECHAREQUIP_H */
