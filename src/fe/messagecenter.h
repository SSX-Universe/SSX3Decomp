#ifndef FE_MESSAGECENTER_H
#define FE_MESSAGECENTER_H

#include "common.h"
#include "ui/uistate.h"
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

extern tUnknownMessageCategory D_00441630[61];
extern tUnknownMessageRecord D_004C6C08[256];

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
bool func_001E3570();
// Posts the peak earnings-target messages for the first rider (see docs/unnamed_symbols.md).
void func_001E3760(int rider, int amount);
// Posts the peak trophy messages for the first rider (see docs/unnamed_symbols.md).
void func_001E38B8(int rider);
// The position of a record among the message center's type-4 messages, or 0xFF.
unsigned char func_001E3680(int item);
// Unnamed global (see docs/unnamed_symbols.md): when set, func_001E3680 returns its argument unchanged.
extern int D_004A20C4;

// The popup that shows one message (screen 113ViewMessage). It derives from cUIState directly: its onUpdate calls
// cUIState's.
class cOVState_ViewPopup : public cUIState {
public:
    virtual ~cOVState_ViewPopup();
    virtual void onCreateScreen();
    virtual bool onLoseTransition();
    virtual void onUpdate();
};

#endif /* FE_MESSAGECENTER_H */
