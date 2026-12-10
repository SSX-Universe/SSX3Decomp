#ifndef FE_MESSAGECENTER_H
#define FE_MESSAGECENTER_H

#pragma interface

#include "common.h"
#include "ui/uistate.h"
#include "fe/ovstates.h"
class cUIText;
class cUIIcon;
class cTextureElement;
#include "be/belibrary.h" // tUnknownMessageList (kept in each character's career record)

// One career message category (no source name; table at 0x00441630, 61 entries). See docs/notes/data.md.
struct tUnknownMessageCategory {
    /* 0x00 */ int Type;
    /* 0x04 */ int FirstItem; // the first message record of the category
    /* 0x08 */ int Count;     // the number of message records
    /* 0x0C */ int Kind;
    /* 0x10 */ int Folder;
};

// One career message record (no source name; table at 0x004C6C08, 256 entries).
struct tUnknownMessageRecord {
    /* 0x00 */ int Item;
    /* 0x04 */ int Category;
    /* 0x08 */ int Flag;
    /* 0x0C */ int Sender;
    /* 0x10 */ unsigned int SubjectKey;
    /* 0x14 */ unsigned int BodyKey;
};

extern tUnknownMessageCategory kCareerMessageCategories[61];
extern tUnknownMessageRecord gCareerMessageRecords[256];

// Unnamed (see docs/unnamed_symbols.md).
int func_001E2BB8(int type, bool flag);
int func_001E2C60(int category);
int func_001E2C80(int type, int index, bool flag);
bool func_001E2D58(int kind, int item);
bool func_001E2D98(int kind, int category);
int func_001E2DC0(int item);
int func_001E2E80(int category, int n);
unsigned int func_001E2EA0(int sender);
void func_001E2FE0(int item, unsigned char variant);
unsigned char func_001E3100(int item);
void func_001E31B8(int index);
void func_001E3268(int item);
void func_001E32C8(int category);
int func_001E3388(int item);
int func_001E33E8();
int func_001E3460(int* index);
int func_001E34D8(int item);
tUnknownMessageEntry* func_001E35F0(int index);
int func_001E3620(int index);
unsigned char func_001E3650(int index);
tUnknownMessageList* func_001E39F8();
// The message list's per-message flags of the first rider (see docs/unnamed_symbols.md).
bool func_001E3A30(int flag);
void func_001E3A78(int flag, bool value);
// Adds a message by its title and text string IDs.
void func_001E3510(unsigned int titleId, unsigned int msgId);
// The number of unread messages.
int func_001E3408();
// Whether the first rider's message list can take a new message.
bool func_001E3570(int titleId, int messageId); // both ignored
// Posts the peak earnings-target messages for the first rider (see docs/unnamed_symbols.md).
void func_001E3760(int rider, int amount);
// Posts the peak trophy messages for the first rider (see docs/unnamed_symbols.md).
void func_001E38B8(int rider);
// The position of a record among the message center's type-4 messages, or 0xFF.
unsigned char func_001E3680(int item);
// Unnamed global (see docs/unnamed_symbols.md): when set, func_001E3680 returns its argument unchanged.
extern int D_004A20C4;
// Unnamed global (see docs/unnamed_symbols.md): set while the message center is shown.
extern int D_004A20C0;
extern int D_004A20C8; // set once func_001E12F0 has run
extern int D_004A20BC; // the tick of the last func_001E14C0(1)
void func_001E12F0();
void func_001E14C0(int unknown);
void func_001E2648(int location, int rank);
void func_001E2828(int location, int rank);
void func_001E1548(int category); // empty
bool func_001E1A30(int sender, int character);
int func_001E1AD0(tUnknownMessageCategory* category, int character);
void func_001E20D0(int peak, int second);
int func_001E2B38(int index);
void func_001E2220(int peak, int second);
void func_001E1EB8();
void func_001E2A08(int character, int tick);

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
    void func_001E4458();
    void func_001E4658();
    void func_001E4758();
    void func_001E4840(cUIThing* thing);
    void func_001E4878(cUIThing* thing);
    void func_001E48B0();
    unsigned char func_001E4B80(int record);
    void func_001E4C78(int item, int row, int record, unsigned char variant);
    void func_001E4F70(int row, int record, unsigned char variant);
    void func_001E50C8(int item, int row);
    void func_001E5148(int item);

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
    void func_001E5428();
    void func_001E55D0(int item);
    void func_001E5638(int item);
    void func_001E5780(int item);
    void func_001E58E0();
    unsigned char func_001E5AA0(int item);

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
