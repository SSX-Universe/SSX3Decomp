#ifndef FE_FEPOPUP_H
#define FE_FEPOPUP_H

// The cPopupInfo setters are inline; their out-of-line copies are the fe/fepopup* units
// (#pragma implementation).
#pragma interface

#include "common.h"
#include "fe/festate.h"
#include "bx/bxstring.h"
#include "ui/uistate.h"
#include "vector.h"
#include "ui/uimenu.h"
#include "util/menu.h"
#include "argb.h"

// A front-end message box with buttons. The PS2 positions are 8 bytes further on than the PSP build's, and the
// PS2 bools are 4 bytes. Only the members used by decompiled code are declared.
class cUIThing;
class cKeyboardPopup;
class cUIText;
class cUIMenu;

// How many option buttons a popup has (-1 for an entry box).
enum ePopupType {
    ePopupType_EntryBox = -1,
    ePopupType_NoButton = 0,
    ePopupType_1Option = 1,
    ePopupType_2Option = 2,
    ePopupType_3Option = 3,
    ePopupType_4Option = 4,
    ePopupType_5Option = 5,
};

// What a popup element's data holds (PSP values).
enum ePopupStringType {
    ePopupStringType_Invalid = 0,
    ePopupStringType_Unicode = 1,
    ePopupStringType_Ascii = 2,
    ePopupStringType_ID = 3,
};

// One piece of popup text (ePopupStringType plus its data). Size 0x8.
struct tPopupElement {
    /* 0x0 */ int eType;
    /* 0x4 */ int Data;
};

// What choosing one option asks the player to confirm. Size 0xC.
struct tConfirmElement : public tPopupElement {
    /* 0x8 */ int iDefaultOption;
};

// A popup's background art (PSP values).
enum ePopupBackground {
    ePopupBackground_Online = 0,
    ePopupBackground_Blue = 1,
    ePopupBackground_Black = 2,
};

// What a popup shows. Only the members used by decompiled code are declared.
class cPopupInfo {
public:
    cPopupInfo(); // retail's copy is in fe/festatenetmainmenu
    virtual ~cPopupInfo(); // retail's out-of-line copy is in fe/festatenetmainmenu
    t3Vector getOffset();
    void setOffset(t3Vector vOffset);
    tPopupElement* getPopupTitle() { return &mtTitle; }
    tPopupElement* getPopupOptionNames(int iEntryNum);
    tConfirmElement* getPopupConfirmation(int iEntryNum);
    void clear(); // PSP name
    void setPopupOptionNames(int iEntryNum, const char* pustrOptionNames);
    void setPopupOptionNames(int iEntryNum, const unsigned short* pustrOptionNames);
    void setPopupOptionNames(int index, unsigned int stringID);
    void setPopupOptionNames(int index, const tPopupElement* element);
    void setPopupConfirmation(int index, const char* message, int defaultOption);
    void setPopupConfirmation(int index, const unsigned short* message, int defaultOption);
    void clearPopupConfirmation(int index);
    void setPopupConfirmation(int index, unsigned int stringID, int defaultOption);
    void setPopupConfirmation(int index, const tConfirmElement* element);
    void setPopupType(int eType) { meType = eType; }
    int getPopupType() { return meType; } // PSP name
    int getMiscData() { return miMiscData; } // PSP name
    tPopupElement* getPopupPostPending() { return &mtPostPending; } // PSP name
    void setDefaultOption(int iDefaultOption) { miDefaultOption = iDefaultOption; }
    void setPassUpdate(bool bPassUpdate) { mbPassUpdate = bPassUpdate; }
    void setReceivePrevCommand(bool bReceivePrev) { mbReceivePrev = bReceivePrev; }
    void setLayerOffset(int iLayerOffset) { miLayerOffset = iLayerOffset; }
    void setMiscData(int data) { miMiscData = data; }
    bool getPassUpdate() { return mbPassUpdate; }      // PSP name
    int getDefaultOption() { return miDefaultOption; } // PSP name
    bool getReceivePrevCommand() { return mbReceivePrev; } // PSP name
    int getLayerOffset() { return miLayerOffset; }     // PSP name
    void setBackgroundType(ePopupBackground eBackgroundType) { meBackgroundType = eBackgroundType; } // PSP name
    ePopupBackground getBackgroundType() { return meBackgroundType; }         // PSP name
    void setMaxCharacters(int maxChars) { miMaxChars = maxChars; } // descriptive name
    int getMaxCharacters() { return miMaxChars; }                  // PSP name
    void setMinBackgroundSize(float size) { mfMinSize = size; }    // descriptive name
    float getMinBackgroundSize() { return mfMinSize; }             // PSP name
    void setUseCenterAlignedOptions(bool center) { mbCenterOptions = center; } // descriptive name
    bool getUseCenterAlignedOptions() { return mbCenterOptions; }              // PSP name
    void setUseCenterAlignedText(bool center) { mbCenterText = center; }       // descriptive name
    bool getUseCenterAlignedText() { return mbCenterText; }                    // PSP name
    void setDeferEventsFlag(bool defer) { mbDeferEventsFlag = defer; } // descriptive name
    bool getDeferEventsFlag() { return mbDeferEventsFlag; }            // descriptive name
    tPopupElement* getPopupMessage() { return &mtMessage; }                // PSP name
    tPopupElement* getPopupEntryBoxTitle() { return &mtEntryBoxTitle; }    // PSP name
    tPopupElement* getPopupEntryBoxInitial() { return &mtEntryBoxInitial; } // PSP name
    // Each sets one element to an ASCII string, a wide string or a string ID (retail linkonce names).
    void setPopupMessage(const char* pustrMessage)
    {
        mtMessage.eType = ePopupStringType_Ascii;
        mtMessage.Data = reinterpret_cast<int>(pustrMessage);
    }
    void setPopupMessage(const unsigned short* pustrMessage)
    {
        mtMessage.Data = reinterpret_cast<int>(pustrMessage);
        mtMessage.eType = ePopupStringType_Unicode;
    }
    void setPopupMessage(unsigned int stringID)
    {
        mtMessage.eType = ePopupStringType_ID;
        mtMessage.Data = stringID;
    }
    void setPopupMessage(const tPopupElement* ptMessage) { mtMessage = *ptMessage; }
    void setPopupTitle(const char* text)
    {
        mtTitle.eType = ePopupStringType_Ascii;
        mtTitle.Data = reinterpret_cast<int>(text);
    }
    void setPopupTitle(const unsigned short* text)
    {
        mtTitle.eType = ePopupStringType_Unicode;
        mtTitle.Data = reinterpret_cast<int>(text);
    }
    void setPopupTitle(unsigned int stringID)
    {
        mtTitle.eType = ePopupStringType_ID;
        mtTitle.Data = stringID;
    }
    void setPopupTitle(const tPopupElement* element) { mtTitle = *element; }
    void setPopupEntryBoxTitle(const char* text)
    {
        mtEntryBoxTitle.eType = ePopupStringType_Ascii;
        mtEntryBoxTitle.Data = reinterpret_cast<int>(text);
    }
    void setPopupEntryBoxTitle(const unsigned short* text)
    {
        mtEntryBoxTitle.eType = ePopupStringType_Unicode;
        mtEntryBoxTitle.Data = reinterpret_cast<int>(text);
    }
    void setPopupEntryBoxTitle(unsigned int stringID)
    {
        mtEntryBoxTitle.eType = ePopupStringType_ID;
        mtEntryBoxTitle.Data = stringID;
    }
    void setPopupEntryBoxTitle(const tPopupElement* element) { mtEntryBoxTitle = *element; }
    void setPopupEntryBoxInitial(const char* text)
    {
        mtEntryBoxInitial.eType = ePopupStringType_Ascii;
        mtEntryBoxInitial.Data = reinterpret_cast<int>(text);
    }
    void setPopupEntryBoxInitial(const unsigned short* text)
    {
        mtEntryBoxInitial.eType = ePopupStringType_Unicode;
        mtEntryBoxInitial.Data = reinterpret_cast<int>(text);
    }
    void setPopupEntryBoxInitial(unsigned int stringID)
    {
        mtEntryBoxInitial.eType = ePopupStringType_ID;
        mtEntryBoxInitial.Data = stringID;
    }
    void setPopupEntryBoxInitial(const tPopupElement* element) { mtEntryBoxInitial = *element; }
    void setPopupPostPending(const char* text)
    {
        mtPostPending.eType = ePopupStringType_Ascii;
        mtPostPending.Data = reinterpret_cast<int>(text);
    }
    void setPopupPostPending(const unsigned short* text)
    {
        mtPostPending.eType = ePopupStringType_Unicode;
        mtPostPending.Data = reinterpret_cast<int>(text);
    }
    void setPopupPostPending(unsigned int stringID)
    {
        mtPostPending.eType = ePopupStringType_ID;
        mtPostPending.Data = stringID;
    }
    void setPopupPostPending(const tPopupElement* element) { mtPostPending = *element; }

    /* 0x00 */ int meType;
    /* 0x04 */ tPopupElement mtMessage;
    /* 0x0C */ tPopupElement mtTitle;
    /* 0x14 */ tPopupElement mtEntryBoxTitle;
    /* 0x1C */ tPopupElement mtEntryBoxInitial;
    /* 0x24 */ tPopupElement mtOptionNames[5];
    /* 0x4C */ tPopupElement mtPostPending;
    /* 0x54 */ tConfirmElement mtConfirmation[5];
    /* 0x90 */ int miLayerOffset;
    /* 0x94 */ int miMiscData;
    /* 0x98 */ bool mbPassUpdate;
    /* 0x9C */ t3Vector mvOffset;
    /* 0xA8 */ bool mbReceivePrev;
    /* 0xAC */ int miDefaultOption;
    /* 0xB0 */ float mfMinSize;
    /* 0xB4 */ bool mbDeferEventsFlag;
    /* 0xB8 */ bool mbCenterOptions;
    /* 0xBC */ bool mbCenterText;
    /* 0xC0 */ ePopupBackground meBackgroundType; // PSP 0xB8
    /* 0xC4 */ int miMaxChars;                    // PSP 0xBC
    /* 0xC8 */ // vtable pointer
};

// What the buy popup shows (PSP layout). Size 0x24.
class cBuyPopupInfo {
public:
    cBuyPopupInfo() { clear(); }
    void clear();
    void setCost(int cost) { mCost = cost; }
    void setCash(int money) { mMoney = money; }
    void setCreditsLeft(int credit) { mCreditsLeft = credit; }
    void initBuyReward(int kind, const char* name, int cost, int cash); // PSP name
    void initBuySongByCredit(const char* songName, int creditsLeft);
    void initBuySong(const char* songName, int cost, int money);
    void initBuyBolt(const char* name, int cost, int cash); // buying an equipment item. PSP name by elimination: the PSP declares clear, initBuySongByCredit, initBuySong, initBuyReward, initBuyBolt as the out-of-line methods, in the same order as the PS2 addresses; the rest (ctor, getCost, set*) are header inlines
    // Element type 2 is a literal string, 3 a string ID.
    void setItemType(unsigned int uiMessage)
    {
        mItemType.eType = ePopupStringType_ID;
        mItemType.Data = uiMessage;
    }
    void setItemName(const char* pszMessage)
    {
        mItemName.Data = reinterpret_cast<int>(pszMessage);
        mItemName.eType = ePopupStringType_Ascii;
    }
    void setQuestion(unsigned int uiMessage)
    {
        mQuestion.eType = ePopupStringType_ID;
        mQuestion.Data = uiMessage;
    }
    void setQuestion(const char* text)
    {
        mQuestion.eType = ePopupStringType_Ascii;
        mQuestion.Data = reinterpret_cast<int>(text);
    }

    /* 0x00 */ int mCost;
    /* 0x04 */ int mMoney;
    /* 0x08 */ int mCreditsLeft;
    /* 0x0C */ tPopupElement mItemName;
    /* 0x14 */ tPopupElement mItemType;
    /* 0x1C */ tPopupElement mQuestion;
};

class cUIStateBuyPopup : public cFEState {
public:
    virtual ~cUIStateBuyPopup();
    cUIStateBuyPopup(); // out-of-line copy next to the destructor's
    cUIStateBuyPopup(cUIEngine* pEngine, cUIState* pParentState, char userNum);
    virtual void onCreateScreen();
    virtual void onWidgetCreate(cUIThing* pWidget);
    void onWidgetEvent(cUIThing* pWidget, unsigned int Event);
    virtual int onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index);
    void initBuyTrick(const char* name, int cost, int cash);
    void initBuyAttributes(int unknown, int cost, int cash); // buying attribute levels (unnamed)
    void initBuySong(const char* songName, int cost, int money) { mInfo.initBuySong(songName, cost, money); }
    void initBuySongByCredit(const char* songName, int creditsLeft) { mInfo.initBuySongByCredit(songName, creditsLeft); }
    void initBuyReward(int kind, const char* name, int cost, int cash) { mInfo.initBuyReward(kind, name, cost, cash); }
    cBuyPopupInfo* getPopupInfo() { return &mInfo; } // PSP name
    bool isAccept() { return mAccept; }              // PSP name

    /* 0x48 */ cBuyPopupInfo mInfo;
    /* 0x6C */ bool mAccept;
};

class cScreenPopup : public cUIState {
public:
    // The option a confirmation popup starts on (PSP names).
    enum eConfirmDefault {
        eConfirmDefault_Yes = 0,
        eConfirmDefault_No = 1,
    };

    // PSP names and signatures.
    void getTextBoxSize(cUIText* pText, const unsigned short* pustrString, t3Vector& vSize);
    void getTextBoxSize(cUIText* pText, const char* szString, t3Vector& vSize);
    cScreenPopup() : cUIState(0, 0) {}
    cScreenPopup(cUIEngine* pEngine, cUIState* pParentState);
    cPopupInfo* getPopupInfo() { return &info; }           // PSP name
    void setPassUpdate(bool passUpdate) { mbPassUpdate = passUpdate; } // PSP name
    bool getPassUpdate() { return mbPassUpdate; }          // PSP name
    const char* getEntryBoxText() { return mszInputText; } // PSP name
    bool isShowing() { return mbShowing; }                 // PSP name
    virtual ~cScreenPopup();
    virtual void onCreateScreen();
    virtual void onGainFocus(cUIState* pPrevState);
    virtual int onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index);
    virtual bool onGainTransition(bool bFirstTime);
    virtual bool onLoseTransition();
    virtual void onUpdate();
    virtual void onRender2D();
    virtual void onDestroyScreen();
    virtual int handleEvent(int msg, void* pParam);
    virtual void onPopupEvent(cUIState* pPopup, unsigned int Event);
    void redrawPopup();
    void SetTextObjectsAlpha(float fAlpha);
    void handlePostPending(cPopupInfo* pInfo);
    void setPopupMessage(cPopupInfo* pInfo);
    void setTextObjectSize(t3Vector& vSize);
    void adjustMenuPosition();
    void SetTextObjectsVisibility(bool visible); // PSP name
    int getCurrentlySelected();       // PSP name
    void setStatic(int index, bool isStatic); // see docs/unnamed_symbols.md
    void getTextBoxSize(tPopupElement* element, t3Vector& size, float margin, bool flag); // see docs/unnamed_symbols.md
    void getStringSize(cUIText* pText, const char* szString, tRect* pRect);
    void getStringSize(cUIText* pText, const unsigned short* ustrString, tRect* pRect);
    void getTextBoxWrapSize(tPopupElement* ptElement, t3Vector& vSize, float fGapDistance, bool bMessage);
    // Wraps a string into text and adds its height to size.
    void getTextBoxWrapSize(cUIText* pText, const unsigned short* pustrString, t3Vector& vSize);
    void getTextBoxWrapSize(cUIText* pText, const char* pString, t3Vector& vSize);
    void changePivot(cUIText* pText, unsigned char ucPivot, float fOffset);
    // Adds the wrapped size of a message to size.
    void getMessageLineWrapSize(tPopupElement* ptElement, t3Vector& vSize);
    void getMessageLineWrapSize(cUIText* pText, const unsigned short* pustrString, t3Vector& vSize);
    void getMessageLineWrapSize(cUIText* pText, const char* pString, t3Vector& vSize);
    void FillOptions(cPopupInfo* pInfo);
    bool handleEntryBox(cPopupInfo* pInfo);
    void FillObjectPointers();
    void setupBackgroundType(ePopupBackground eType);
    void adjustLayer(int iLayerOffset);
    void FillTextEntryBox();
    void restoreElements();
    void initScreenPopup(cPopupInfo* pInfo);
    void scaleBackground(t3Vector vScale);
    // Sets mvCurrentScale so that the background art holds a box of this size.
    void determineAndSetScaling(t3Vector vSize);
    void hideWidgetSafe(cUIThing* pWidget);
    void showWidgetSafe(cUIThing* pWidget);
    void adjustButtonPosition();
    void increaseBoxSize(t3Vector& vBox, tRect& rectString);
    float centerOffset();
    void centerPopup();
    void resizeBackground(t3Vector vSize, float fXOffset, float fYOffset);
    void createConfirmationPopup(int iEntryNum);
    void checkAndFixTextEntry(cUIText* pText, const char* szNewString);
    virtual void onWidgetEvent(cUIThing* pWidget, unsigned int Event);
    void getStringSize(cUIText* pText, tRect* pRect);
    void getStringSize(cUIText* pText, const tPopupElement* ptElement, tRect* pRect);
    void createTitleBar(cPopupInfo* pInfo);
    void setPrivateDefaultOption(cUIMenu* pMenu, int iDefaultOption, ePopupType eType);
    void setTextString(cUIText* pText, const tPopupElement* ptElement);
    void setTextString(cBXString& bxString, const tPopupElement* ptElement);
    void setTextString(cBXString& bxString, cUIText* pText);

    /* 0x048 */ cUIThing* mpBackGroundWhite; // PSP cUIVector
    /* 0x04C */ cUIThing* mpBackGroundRed; // PSP cUIVector
    /* 0x050 */ cUIThing* mpBackGroundLarge; // PSP cUIVector
    /* 0x054 */ cUIThing* mpBackGroundLargeOutline; // PSP cUIVector
    /* 0x058 */ cUIThing* mpBackGroundSmall; // PSP cUIVector
    /* 0x05C */ cUIThing* mpBackGroundSmallOutline; // PSP cUIVector
    /* 0x060 */ cUIThing* mpBackGroundShadow; // PSP cUIVector
    /* 0x064 */ cUIThing* mpBackGroundGreyFade; // PSP cUIVector
    /* 0x068 */ cUIThing* mpBackGroundBlack; // PSP cUIVector
    /* 0x06C */ cUIMenu* mpMenu;
    /* 0x070 */ cUIGroup* mpButtonGroup;
    /* 0x074 */ cUIText* mpMessageText;
    /* 0x078 */ cUIText* mpPostText;
    /* 0x07C */ cUIText* mpTitleText;
    /* 0x080 */ cUIText* mpEntryText; // shows what the keyboard popup entered
    /* 0x084 */ cUIThing* mpStaticBox;   // PSP cUIText
    /* 0x088 */ cUIThing* mpTextBoxPair; // PSP cUIPair
    /* 0x08C */ cUIThing* mpEnterBoxBackground; // PSP cUIVector
    /* 0x090 */ cUIText* mpOptions[5];
    /* 0x0A4 */ int miGainTransistionCount;
    /* 0x0A8 */ int miStartFrame;
    /* 0x0AC */ t3Vector mvAnimateIncrement;
    /* 0x0B8 */ bool mbNoEntryOnNext;
    /* 0x0BC */ cPopupInfo info;
    /* 0x188 */ t3Vector mvPosBackWhite; // PSP 0x180
    /* 0x194 */ t3Vector mvPosBackRed;
    /* 0x1A0 */ t3Vector mvPosMenu; // PSP 0x198
    /* 0x1AC */ t3Vector mvPosButtons;
    /* 0x1B8 */ t3Vector mvPosTitle;
    /* 0x1C4 */ t3Vector mvPosText; // PSP 0x1BC
    /* 0x1D0 */ t3Vector mvPosPost;
    /* 0x1DC */ t3Vector mvPosEntryText;
    /* 0x1E8 */ t3Vector mvPosTextBoxPair;
    /* 0x1F4 */ t3Vector mvSizeBackWhite; // PSP 0x1EC
    /* 0x200 */ t3Vector mvPosBackEnterBox; // PSP 0x1F8
    /* 0x20C */ t3Vector mvSizeBackEnterBox; // PSP 0x204
    /* 0x218 */ t3Vector mvSizeBackSmall; // PSP 0x210
    /* 0x224 */ t3Vector mvPosBackLarge; // PSP 0x21C
    /* 0x230 */ t3Vector mvPosBackLargeOutline;
    /* 0x23C */ t3Vector mvPosBackSmall;
    /* 0x248 */ t3Vector mvPosBackSmallOutline;
    /* 0x254 */ t3Vector mvPosBackShadow;
    /* 0x260 */ t3Vector mvCurSize;
    /* 0x26C */ t3Vector mvOffset; // PSP 0x264
    /* 0x278 */ t3Vector mvCurrentScale; // PSP 0x270
    /* 0x284 */ t3Vector mvMenuSize; // PSP 0x27C
    /* 0x290 */ t3Vector mvButtonOffset;
    /* 0x29C */ t3Vector mvLargestOption; // PSP 0x294
    /* 0x2A8 */ cKeyboardPopup* mpKeyboard;   // PSP 0x2A0
    /* 0x2AC */ cScreenPopup* mpConfirmPopup; // PSP 0x2A4
    /* 0x2B0 */ cBXString mszInputText;
    /* 0x2B4 */ cBXString mszStaticText;
    /* 0x2B8 */ bool mbShowing;
    /* 0x2BC */ bool mbFirstGainTran;
    /* 0x2C0 */ bool mbPassUpdate;
    /* 0x2C4 */ int miDefaultOption;
    /* 0x2C8 */ bool mbCenterOptions; // PSP 0x2B8
    /* 0x2CC */ bool mbCenterText;
    /* 0x2D0 */ tConfirmElement mtConfirmation[5]; // PSP 0x2BC
    /* 0x30C */ ePopupType meType;
    /* 0x310 */ bool mbReceivePrev; // PSP 0x2FC
    /* 0x314 */ int miLayerOffset; // PSP 0x300
    /* 0x318 */ float mfMinSize;
    /* 0x31C */ ePopupBackground meBackgroundType; // PSP 0x308
    /* 0x320 */ int miConfimationReturnCode; // PSP 0x30C (the PSP spelling)
    /* 0x324 */ int miActiveConfirmation;    // PSP 0x310
    /* 0x328 */ int miMaxCharacters; // the keyboard popup's limit
    /* 0x32C */ tARGB mtHighlightedColor; // PSP 0x320
    /* 0x33C */ tARGB mtUnhighlightColor; // PSP 0x330
    /* 0x34C */ tARGB mtIndicatorColor;
    /* 0x35C */ float mfIndicatorAlpha;
};

// The confirmation popup. Only what decompiled code uses is declared.
class cFEPopupConfirm : public cScreenPopup {
public:
    cFEPopupConfirm() : cScreenPopup(0, 0) {} // never called; only #pragma implementation emits it
    cFEPopupConfirm(cUIEngine* pEngine, cUIState* pParentState, unsigned short* ustrDisplay, bool bYesOnly, bool bNoButtons, int layerOffset, bool passUpdate,
                    bool bSnowFlake);
    virtual ~cFEPopupConfirm();
    // Retail vtable 0x0046C890 slots 25-27, in the PSP order (initPopup is slot 28).
    virtual void setDefaultButton(unsigned int uiButton);
    virtual void setButtonText(unsigned short* ustrText, unsigned int uiButton);
    virtual void setMessage(unsigned short* ustrText);
    virtual void initPopup(unsigned short* ustrDisplay, bool bYesOnly, bool bNoButtons, int layerOffset, bool passUpdate, bool bSnowFlake);
    static void setUsePreFE(bool use) { mUsePreFE = use; }

    static bool mUsePreFE;

    /* 0x360 */ unsigned short mDisplayText[800];
    /* 0x9A0 */ unsigned short mButtonText[3][100]; // copies of the button names (descriptive name)
    /* 0xBF8 */ int mNumButtons; // size 0xBFC (getPopup and cFEStateOptionsSaveLoad::onWidgetEvent allocate 0xBFC)
};


// Out-of-line copies in inline/fepopup_1DD920 (#pragma implementation).

inline cUIStateBuyPopup::cUIStateBuyPopup() : cFEState(0, 0)
{
}

inline cUIStateBuyPopup::~cUIStateBuyPopup()
{
}


// Out-of-line copies in inline/fepopup_1DDE78 (#pragma implementation).

inline cFEPopupConfirm::~cFEPopupConfirm()
{
}


inline void cPopupInfo::setOffset(t3Vector vOffset)
{
    mvOffset = vOffset;
}

inline t3Vector cPopupInfo::getOffset()
{
    return mvOffset;
}

#endif /* FE_FEPOPUP_H */
