#ifndef UI_UISTATE_H
#define UI_UISTATE_H

#include "common.h"
#include "ui/uithing.h"
#include "ui/uimenu.h"

class cUIGroup;
class cUIInput;
class cUIListBox;
class cUIPair;
class cUIMenu;
class cUIScreen;
class cUIThing;
class cUIEngine;

// cUIState::onWidgetMenu's body (inline in the original header; its callers only match through an inline).
static inline int defaultWidgetMenuResult()
{
    return 0x101;
}

// A front-end state. Virtual order from the retail vtable: slots 2 and 3 are cListNode's traverseFlat and
// traverseRecurse. Only the members used by decompiled code are declared.
class cUIState : public cListNode {
protected:
    // For the derived classes whose constructors aren't declared yet.
    cUIState() {}

public:
    cUIState(cUIEngine* engine);
    cUIState(cUIEngine* engine, cUIState* parentState);
    cUIEngine* getEngine() { return mpEngine; }
    cUIState* getParentState();
    unsigned int getHashName() const { return mHashName; }
    void setHashName(unsigned int hashName) { mHashName = hashName; }
    unsigned int getMiscData() const { return miMiscData; }
    void setEnabled(bool enabled) { mEnabled = enabled; }
    void setFirstTime(bool firstTime) { mFirstTime = firstTime; }
    void setVisible(bool visible) { mVisible = visible; }
    bool isVisible() const { return mVisible; }
    void setExplicit(bool isExplicit) { mExplicit = isExplicit; }
    void setMode(unsigned char mode) { mMode = mode; }
    void setUserNum(char userNum);
    char getUserNum() const; // PSP name
    unsigned char getMode() const { return mMode; }
    bool isPopup() const { return mIsPopup; }
    void setPopup(bool isPopup) { mIsPopup = isPopup; }
    void incrementPopup() { mHasPopup++; }
    bool isEnabled() const { return mEnabled; }
    bool isExplicit() const { return mExplicit; }
    void setPushCheck(bool pushCheck) { mPushCheck = pushCheck; }
    bool isPopFloor() const { return mPopFloor; }
    void setPendingDelete(bool pendingDelete) { mPendingDelete = pendingDelete; }

    // Show or hide the named screen object, if there is one.
    void updateScreens();
    void showObjSafe(char* name);
    void hideObjSafe(char* name);
    void addScreen(cUIScreen* screen);
    virtual ~cUIState();
    virtual void onCreateScreen();
    virtual void onDestroyScreen();
    virtual void onGainFocus(cUIState*);
    virtual bool onGainTransition(bool);
    virtual bool onInputBegin(cUIInput *);
    virtual void onInputAlways(cUIInput *);
    virtual bool onLoseTransition();
    virtual void onLoseFocus(cUIState *);
    virtual void onUpdate();
    virtual void onMenuGainFocus(cUIGroup*);
    virtual void onPreRender2D();
    virtual void onRender2D();
    virtual bool onScreenEvent(cUIScreen *, unsigned int);
    virtual void onPopupEvent(cUIState *, unsigned int);
    virtual void onWidgetCreate(cUIThing *);
    virtual void onWidgetEvent(cUIThing *, unsigned int);
    virtual int onWidgetMenu(cUIMenu *, unsigned int, unsigned int);
    virtual int onWidgetPair(cUIPair *, unsigned int);
    virtual int onWidgetListBox(cUIListBox *, unsigned int);
    virtual void* getData(int);
    virtual int handleEvent(int, void *);

    /* 0x0C */ unsigned int mHashName;
    /* 0x10 */ cUIEngine* mpEngine;
    /* 0x14 */ char mCurrentCtrl;
    /* 0x15 */ unsigned char mCtrlBits;
    /* 0x16 */ char Unknown16[0x2];
    /* 0x18 */ unsigned int miMiscData;
    // tAttrState (PSP name): bit fields from the least significant bit in one 16-bit word, as in the PSP build.
    // The constructors set the whole word with one sh (see docs/problematic_functions.md, cUIState ctors).
    /* 0x1C */ unsigned short mIsPopup : 1;
    /* 0x1C */ unsigned short mHasPopup : 2;
    /* 0x1C */ unsigned short mVisible : 1;
    /* 0x1C */ unsigned short mFirstTime : 1;
    /* 0x1C */ unsigned short mEnabled : 1;
    /* 0x1C */ unsigned short mExplicit : 1;
    /* 0x1C */ unsigned short mPendingDelete : 1;
    /* 0x1C */ unsigned short mMode : 6;
    /* 0x1C */ unsigned short mPushCheck : 1;
    /* 0x1C */ unsigned short mPopFloor : 1;
    /* 0x20 */ cUIState* mpParentState;
    /* 0x24 */ cList mScreens;
    /* 0x40 */ cUIScreen* mpScreen;
    /* 0x44 */ char mUserNum;
};

#endif /* UI_UISTATE_H */
