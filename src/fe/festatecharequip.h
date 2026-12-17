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
class cBEBoltDB;
struct tBEProfileSlot;

// A piece of equipment in the list (no source name; only what decompiled code uses is declared).
struct tEquipItem {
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
    // mEquipMode's values (July 17 assert names).
    enum { kEQUIP_INVENTORY = 0, kEQUIP_STORE = 1 };

    cFEStateCharEquip(cUIEngine* pEngine, char userNum, bool inStore, bool canSwitchMode);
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

    static int compareItems(const void* first, const void* second); // qsort order of two items
    void updateIconTexturesLoad(); // shows the item once its file has loaded
    int getIconID(const char* name); // the texture of the named shape in the icon file, or -1
    void initInventoryPreview();
    void startLargePreviewLoad(bool delay); // requests the selected item's preview
    // Whether a folder holds a listed item (for the two lists).
    int hasOwnedItems(cBEBoltDB* db, cBEProfileLib* profile, int folder); // descriptive name
    int isFolderSoldOut(cBEBoltDB* db, cBEProfileLib* profile, int folder); // descriptive name
    bool equipSelectedItem(); // equips the selected item
    void initStorePreview();
    void switchEquipMode(); // switches between buying and equipping
    void cancelLargePreviewLoad(); // releases the preview file
    void updatePreviewLoad();
    void cancelPreviewLoad();
    void updateHelpText();
    void updateItemInfo(); // descriptive name
    void updateEquipInfo(); // descriptive name
    void updateBuyInfo(); // descriptive name
    void updateCharacterModel();
    void scrollMenu(int delta); // scrolls the visible rows
    int buildItemList(int folder); // lists the folder's items; returns how many
    int removeItem(int index); // removes an item from the list
    int drawEquipRows();          // fills the visible rows
    int drawBuyRows(); // descriptive name
    void refreshMenu(int unknown1, int unknown2); // descriptive name
    void drawEquipRow(int row); // descriptive name
    void drawBuyRow(int row); // descriptive name
    void updateBankWidget(); // shows the price
    void updatePolyBar(); // places the scroll thumb
    void updatePolyEquipPreviewBar(int unknown);
    void printProfile(const char* title); // PSP name; empty (debug print)
    void updatePrice(); // looks the selected item's price up
    void update3DPositions(); // PSP name
    void openBuyPopup(tEquipItem* item); // opens the buy popup
    void updateHeading(int unknown);
    bool isInStore(); // mEquipMode == kEQUIP_STORE
    // PSP names; the PSP's return bool, the PS2 copies pass the int members straight through.
    int isIconsLoaded();
    void setCanSwitchEquipMode(int canSwitch);
    int canSwitchEquipMode();

    // PSP names (PSP cFEStateCharEquip, same order) except mFolderStack, mItems, mNumItems and mRowWidth, which
    // the PSP build doesn't have, and the types, which follow the PS2 code.
    /* 0x048 */ cUIText* mpTitleText;
    /* 0x04C */ cUIText* mpHelpText;
    /* 0x050 */ cUIText* mpButtonHelpText;
    /* 0x054 */ cUIThing* mpButtonHelpIcon; // the switch-mode button's icon
    /* 0x058 */ cUIText* mpHeading;
    /* 0x05C */ cUIMenu* mpMenu;
    /* 0x060 */ cUIThing* mpMoneyGroup;
    /* 0x064 */ cUIText* mpBank;
    /* 0x068 */ cUIText* mpCost;
    /* 0x06C */ cUIThing* mpPointsGroup;
    /* 0x070 */ cUIThing* mpPointsBar;
    /* 0x074 */ cUIThing* mpPointsEquipBar;
    /* 0x078 */ cUIThing* mpPointsBarValue;
    /* 0x07C */ cUIThing* mpPointsCost;
    /* 0x080 */ cUIThing* mpSmallIconPreviewGroup;
    /* 0x084 */ cUIIcon* mpSmallBoltIcon;
    /* 0x088 */ cUIIcon* mpLargePreview;
    /* 0x08C */ cUIText* mpBoltNameWidgets[6];
    /* 0x0A4 */ cUIIcon* mpBoltCheckWidgets[6];
    /* 0x0BC */ int mCharID; // the bolt file group and economy character
    /* 0x0C0 */ int mMoneyAvailable; // cBEEconInterface::getMoney
    /* 0x0C4 */ int mCurrentPolyCount; // getEquippedBoltTotal, checked against gMaxRowWidth
    /* 0x0C8 */ int mEquipMode; // kEQUIP_STORE while buying, kEQUIP_INVENTORY while equipping
    /* 0x0CC */ int mStoreNum; // -1, or the value an item's byte 2 must have
    /* 0x0D0 */ int mFolderStack[20]; // the folders opened, from the root (gRootBoltFolder)
    /* 0x120 */ int mCurrentStackPos; // PSP name
    /* 0x124 */ tEquipItem* mItems[525];
    /* 0x958 */ int mNumItems;
    /* 0x95C */ int mLargePreviewDelay; // PSP name: frames until the preview file is requested (-1 for none)
    /* 0x960 */ char mLargePreviewFileName[0x100]; // PSP name (255 bytes there)
    /* 0xA60 */ int mIconsLoaded;
    /* 0xA64 */ int mIconsFileIndex;
    /* 0xA68 */ int mIconTextureID;
    /* 0xA6C */ int mPreviewTextureFileIndex;
    /* 0xA70 */ int mPreviewTextureID;
    /* 0xA74 */ int mOldPreviewTextureID;
    /* 0xA78 */ int mRowWidth[6];
    /* 0xA90 */ const cTextureElement* mpGreenDollarSignElem; // "dollargreen"
    /* 0xA94 */ const cTextureElement* mpRedDollarSignElem;
    /* 0xA98 */ const cTextureElement* mpCheckMarkElem; // PSP name: "checkbox"
    /* 0xA9C */ const cTextureElement* mpEmptyBoxElem; // PSP name: "empty box"
    /* 0xAA0 */ const cTextureElement* mpPlusElem;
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
extern const int gRootBoltFolder;
extern int gMaxRowWidth;
// A folder id: opening it moves the camera (camera state 3), leaving it moves it back (4).
extern int gEquipCameraFolder;
// The outfit bar's colours: over the limit, and within it.
extern tARGB kInvalidColour;
extern tARGB kOriginalColour;
// The colour of the "empty" row.
extern tARGB kColourEnabled;
// The widget names of the six rows' texts and icons.
extern const char* kEquipCheckWidgetNames[6];
extern const char* kEquipCheckIconNames[6];

// The text for a money amount, e.g. "$1,000".
const char* getDollarString(int amount);


// Out-of-line copies in inline/festatecharequip_1DF9B0 (#pragma implementation).

inline bool cFEStateCharEquip::isInStore()
{
    bool inStore = mEquipMode == kEQUIP_STORE;
    return inStore;
}

inline int cFEStateCharEquip::isIconsLoaded()
{
    return mIconsLoaded;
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
