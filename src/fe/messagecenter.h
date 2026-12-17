#ifndef FE_MESSAGECENTER_H
#define FE_MESSAGECENTER_H

#pragma interface

#include "common.h"
#include "ui/uistate.h"
#include "fe/ovstates.h"
class cUIText;
class cUIIcon;
class cTextureElement;
#include "be/belibrary.h" // tMessageList (kept in each character's career record)

#include "fe/messagerecord.h" // tMessageCategory, tMessageRecord and their tables

// Unnamed (see docs/unnamed_symbols.md).
int getNumMessageSlots(int type, bool flag);
int getNumCategoryRecords(int category);
int getSlotRecord(int type, int index, bool flag);
bool isRecordOfKind(int kind, int item);
bool isCategoryOfKind(int kind, int category);
int getRecordPosition(int item);
int getCategoryRecord(int category, int n);
unsigned int getSenderNameKey(int sender);
void postMessage(int item, unsigned char variant);
unsigned char getRandomVariant(int item);
void remMessage(int index);
void remMessageByRecord(int item);
void remCategoryMessages(int category);
int findMessage(int item);
int getNumMessages();
int getFirstUnreadMessage(int* index);
int getNextCategoryRecord(int item);
tMessageEntry* getMessage(int index);
int getMessageRecord(int index);
unsigned char getMessageVariant(int index);
tMessageList* getMessageList();
// The message list's per-message flags of the first rider (see docs/unnamed_symbols.md).
bool getMessageFlag(int flag);
void setMessageFlag(int flag, bool value);
// Adds a message by its title and text string IDs.
void addMessage(unsigned int titleId, unsigned int msgId);
// The number of unread messages.
int getNumUnreadMessages();
// Whether the first rider's message list can take a new message.
bool canPostMessage(int titleId, int messageId); // both ignored
// Posts the peak earnings-target messages for the first rider (see docs/unnamed_symbols.md).
void postEarningsTargetMessages(int rider, int amount);
// Posts the peak trophy messages for the first rider (see docs/unnamed_symbols.md).
void postPeakTrophyMessages(int rider);
// The position of a record among the message center's type-4 messages, or 0xFF.
unsigned char getMessagePosition(int item);
// Unnamed global (see docs/unnamed_symbols.md): when set, getMessagePosition returns its argument unchanged.
extern int gMessageCenterSeriesMode;
// Unnamed global (see docs/unnamed_symbols.md): set while the message center is shown.
extern int gMessageCenterOpen;
extern int gMessageCategoriesInit; // set once initMessageCategories has run
extern int gLastMessageUpdateTick; // the tick of the last postDueCategoryMessages(1)
// The button icon names (nothing in the game reads them).
extern const char* kpCrossButtonIcon;
extern const char* kSquareButtonIcon;
void initMessageCategories();
void postDueCategoryMessages(int unknown);
void postRaceRankMessage(int location, int rank);
void postFreestyleRankMessage(int location, int rank);
void postCategoryMessage(int category); // empty
bool isMessageFromChar(int sender, int character);
int pickRandomMessage(tMessageCategory* category, int character);
void postPeakMessage(int peak, int second);
int getCharMessageCategory(int index);
void postPeakMessage2(int peak, int second);
void postFlaggedPeakMessages();
void postAggressionMessage(int character, int tick);

// The career message center overlay (screen 112messagecenter). No PSP class: unnamed methods keep placeholders.
class cOVState_MESSAGECENTER : public cOVState {
public:
    cOVState_MESSAGECENTER(cUIEngine* engine, tOVStateEnum id);
    virtual ~cOVState_MESSAGECENTER();
    virtual void onCreateScreen();
    virtual void onDestroyScreen();
    virtual void onGainFocus(cUIState* state);
    virtual void onPopupEvent(cUIState* popup, unsigned int event);
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int value);

    // Unnamed (see docs/unnamed_symbols.md).
    void updateButtons(); // descriptive name
    void updateArrows(); // descriptive name
    void updateMessageCounts(); // descriptive name
    void hideWidgetSafe(cUIThing* thing); // descriptive name
    void showWidgetSafe(cUIThing* thing); // descriptive name
    void updateMessageCount();
    unsigned char getSeriesPosition(int record); // descriptive name
    void updateMessageRow(int item, int row, int record, unsigned char variant); // descriptive name
    void setSeriesSubject(int row, int record, unsigned char variant); // descriptive name
    void openViewPopup(int item, int row); // descriptive name
    void deleteMessage(int item); // descriptive name

    /* 0x09C */ cUIThing* mUnreadMail[8];   // UnreadMail%d
    /* 0x0BC */ cUIIcon* mFAQIcon[8];       // FAQIcon%d
    /* 0x0DC */ cUIText* mFrom[8];          // From%d
    /* 0x0FC */ cUIText* mSubject[8];       // Subject%d
    /* 0x11C */ cUIText* mNumber[8];        // Number%d
    /* 0x13C */ cUIText* mTotalMessagesLabel;
    /* 0x140 */ cUIText* mUnreadMessagesLabel;
    /* 0x144 */ cUIMenu* mMenuFroms;
    /* 0x148 */ cUIThing* mNoMessage;
    /* 0x14C */ cUIThing* mButtonSquare;    // ps2sq
    /* 0x150 */ cUIThing* mButtonText3;     // btext3
    /* 0x154 */ cUIThing* mButtonCross;     // ps2x
    /* 0x158 */ cUIText* mButtonText1;      // btext1
    /* 0x15C */ cUIThing* mArrowUp;         // arr_up
    /* 0x160 */ cUIThing* mArrowDown;       // arr_down
    /* 0x164 */ cTextureElement* mFolderTexture;      // folder
    /* 0x168 */ cTextureElement* mMinusFolderTexture; // minus folder
    /* 0x16C */ cTextureElement* mQuestmarkTexture;   // questmark
    /* 0x170 */ int mCanDelete;
    /* 0x174 */ int mFirstRow; // the index of the message shown in the first row
    /* 0x178 */ char Unknown178[0x4];
    /* 0x17C */ cUIScreen* mMessageScreen;
};

// The popup that shows one message (screen 113ViewMessage). It derives from cUIState directly: its onUpdate calls
// cUIState's.
class cOVState_ViewPopup : public cUIState {
public:
    cOVState_ViewPopup();
    cOVState_ViewPopup(cUIEngine* engine, cUIState* parent, int item, int row);
    virtual ~cOVState_ViewPopup();
    virtual void onCreateScreen();
    virtual bool onLoseTransition();
    virtual void onUpdate();
    virtual bool onGainTransition(bool gain);
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int value);

    // Unnamed (see docs/unnamed_symbols.md).
    void updateMessage(); // descriptive name
    void setSubject(int item); // descriptive name
    void setNumberedSubject(int item); // descriptive name
    void setBody(int item); // descriptive name
    void showNextMessage(); // descriptive name
    unsigned char getSeriesPosition(int item); // descriptive name

    /* 0x48 */ cUIThing* mNumberLabel; // NumberLabel
    /* 0x4C */ cUIText* mNumber;       // Number
    /* 0x50 */ cUIText* mFrom;         // From
    /* 0x54 */ cUIText* mSubject;      // Subject
    /* 0x58 */ cUIText* mMessageLine0; // MessageLine0
    /* 0x5C */ cUIThing* mButtonCross; // ps2x
    /* 0x60 */ cUIThing* mDeleteMessage; // MV_DeleteMessage
    /* 0x64 */ cUIText* mKeepMessage;  // MV_KeepMessage
    /* 0x68 */ int mItem; // the message record shown (or 0x25 for the folder)
    /* 0x6C */ int mRow;  // the row it was opened from (-1 for none)
};


// Out-of-line copies in inline/messagecenter_21CAE0 (#pragma implementation).

inline cOVState_MESSAGECENTER::~cOVState_MESSAGECENTER()
{
}

inline cOVState_ViewPopup::cOVState_ViewPopup() : cUIState(0) {}

inline cOVState_ViewPopup::~cOVState_ViewPopup()
{
}

inline bool cOVState_ViewPopup::onLoseTransition()
{
    return true;
}

#endif /* FE_MESSAGECENTER_H */
