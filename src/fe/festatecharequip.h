#ifndef FE_FESTATECHAREQUIP_H
#define FE_FESTATECHAREQUIP_H

#pragma interface

#include "common.h"
#include "be/beintbolt.h"
#include "fe/festate.h"
#include "argb.h"

class cUIText;
class cBEProfileLib;
class cTextureElement;
class cUIIcon;
class cUnknownBoltDB;
struct tBEProfileSlot;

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
    /* 0x18 */ char Unknown18[0x18];
    /* 0x30 */ const char* mpPreviewName;
    /* 0x34 */ int mFlags; // 0x20: a folder of items
};


// The character equipment screen (the July 17 prototype's class name, vtable _vt$17cFEStateCharEquip; the
// retail vtable at 0x46A548 follows cUIState's slot order). Only what decompiled code uses is declared.
class cFEStateCharEquip : public cFEState {
public:
    cFEStateCharEquip(cUIEngine* engine, char userNum, bool equip, bool canSwitch);
    virtual ~cFEStateCharEquip();
    virtual void onCreateScreen();
    virtual void onDestroyScreen();
    virtual void onGainFocus(cUIState* previous);
    virtual bool onInputBegin(cUIInput* input);
    virtual void onLoseFocus(cUIState* next);
    virtual void onUpdate();
    virtual void onPopupEvent(cUIState* popup, unsigned int event);
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item);

    static int func_00198DA0(const void* first, const void* second); // qsort order of two items
    void func_0019A1E0(); // shows the item once its file has loaded
    int func_0019A098(const char* name); // the texture of the named shape in the icon file, or -1
    void func_0019A238();
    void func_0019A4E8(bool delay); // requests the selected item's preview
    // Whether a folder holds a listed item (for the two lists).
    int func_0019AFD0(cUnknownBoltDB* db, cBEProfileLib* profile, int folder);
    int func_0019B098(cUnknownBoltDB* db, cBEProfileLib* profile, int folder);
    bool func_0019BEE8(); // equips the selected item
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
    void func_0019AD18(int delta); // scrolls the visible rows
    int func_0019B180(int folder); // lists the folder's items; returns how many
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
    void update3DPositions(); // PSP name
    void func_0019C7E8(tUnknownEquipItem* item); // opens the buy popup
    void updateHeading(int unknown);
    bool isEquipMode(); // descriptive name (mMode == 1), after switchEquipMode
    // PSP names; the PSP's return bool, the PS2 copies pass the int members straight through.
    int isIconsLoaded();
    void setCanSwitchEquipMode(int canSwitch);
    int canSwitchEquipMode();

    /* 0x048 */ cUIText* mpTitleText;
    /* 0x04C */ cUIText* mpHelpText;
    /* 0x050 */ cUIText* mpBuyText;
    /* 0x054 */ cUIThing* mpButtonIcon; // the switch-mode button's icon
    /* 0x058 */ cUIText* mpHeadingText;
    /* 0x05C */ cUIMenu* mpMenu;
    /* 0x060 */ cUIThing* mpMoneyGroup;
    /* 0x064 */ cUIText* mpPriceText;
    /* 0x068 */ cUIText* mpItemCostText;
    /* 0x06C */ cUIThing* mpPointsGroup;
    /* 0x070 */ cUIThing* mpScrollThumb;
    /* 0x074 */ cUIThing* mpOutfitBar;
    /* 0x078 */ cUIThing* mpPointsBarValue;
    /* 0x07C */ cUIThing* mpPointsCost;
    /* 0x080 */ cUIThing* mpSmallIconPreviewGroup;
    /* 0x084 */ cUIIcon* mpIcon;
    /* 0x088 */ cUIIcon* mpPreviewIcon;
    /* 0x08C */ cUIText* mpRowText[6];
    /* 0x0A4 */ cUIIcon* mpRowIcon[6];
    /* 0x0BC */ int mCategory;
    /* 0x0C0 */ int mPrice;
    /* 0x0C4 */ int mScrollValue;
    /* 0x0C8 */ int mMode; // 1 while equipping
    /* 0x0CC */ int mStoreNum; // -1, or the value an item's byte 2 must have
    /* 0x0D0 */ int mFolderStack[20]; // the folders opened, from the root (D_004A11D0)
    /* 0x120 */ int mCurrentStackPos; // PSP name
    /* 0x124 */ tUnknownEquipItem* mItems[525];
    /* 0x958 */ int mNumItems;
    /* 0x95C */ int Unknown95C;
    /* 0x960 */ char Unknown960[0x100];
    /* 0xA60 */ int mLoaded;
    /* 0xA64 */ int mFileSlot;
    /* 0xA68 */ int mIconTexture;
    /* 0xA6C */ int mPreviewSlot;
    /* 0xA70 */ int mPreviewTexture;
    /* 0xA74 */ int mOldPreviewTexture;
    /* 0xA78 */ int mRowWidth[6];
    /* 0xA90 */ const cTextureElement* mpAffordElement;
    /* 0xA94 */ const cTextureElement* mpTooDearElement;
    /* 0xA98 */ const cTextureElement* UnknownA98;
    /* 0xA9C */ const cTextureElement* UnknownA9C;
    /* 0xAA0 */ const cTextureElement* mpFolderElement;
    /* 0xAA4 */ float mZoom;           // the PSP build's names for these camera members
    /* 0xAA8 */ float mPan;
    /* 0xAAC */ float mPlayerRotation; // degrees
    /* 0xAB0 */ float mBoardRotation;
    /* 0xAB4 */ char UnknownAB4[0xC];
    /* 0xAC0 */ t4Vector mCharPos;
    /* 0xAD0 */ t4Vector mBoardPos;
    /* 0xAE0 */ int mCameraState;
    /* 0xAE4 */ int mCanSwitchMode;
};

// The size of Unknown0D0's fill value, and the scroll bar's maximum (small data).
extern int D_004A11D0;
extern int D_004A18D8;
// A folder id: opening it moves the camera (camera state 3), leaving it moves it back (4).
extern int D_004A11E0;
// The outfit bar's colours: over the limit, and within it.
extern tARGB kInvalidColour;
extern tARGB kOriginalColour;
// The colour of the "empty" row.
extern tARGB kColourEnabled;
// The widget names of the six rows' texts and icons.
extern const char* D_00441218[6];
extern const char* D_00441230[6];

// The text for a money amount, e.g. "$1,000".
const char* getDollarString(int amount);


// Out-of-line copies in inline/festatecharequip_1DF9B0 (#pragma implementation).

inline bool cFEStateCharEquip::isEquipMode()
{
    bool equipping = mMode == 1;
    return equipping;
}

inline int cFEStateCharEquip::isIconsLoaded()
{
    return mLoaded;
}

inline void cFEStateCharEquip::setCanSwitchEquipMode(int canSwitch)
{
    mCanSwitchMode = canSwitch;
}

inline int cFEStateCharEquip::canSwitchEquipMode()
{
    return mCanSwitchMode;
}

#endif /* FE_FESTATECHAREQUIP_H */
