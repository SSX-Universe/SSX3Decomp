#include "common.h"
#include "fe/messagecenter.h"
#include "main/game.h"
#include "be/beintnewrace.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "bx/hashname.h"
#include "be/be.h"
#include "be/beintplayer.h"
#include "be/beintecon.h"
#include "input/padcache.h"
#include "input/paddevice.h"
#include "be/beintreward.h"
#include "bx/bxutil.h"
#include "ui/uistatestack.h"
#include "main/ssxapp.h"
#include "fe/felocale.h"
#include "fe/ovstates.h"
#include <stdio.h>
#include "util/bxustr.h"
#include "ui/uitext.h"
#include "ui/uimenu.h"
#include "ui/uithing.h"
#include "ui/uithread.h"
#include "ui/uiicon.h"
#include "bx/memman.h"

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A20D8[] = "folder";
char D_004A20E0[] = "btext3";
char D_004A20E8[] = "btext1";
char D_004A20F0[] = "arr_up";
char D_004A20F8[] = "From%d";
char D_004A2100[] = "+";
char D_004A2108[] = "-";
char D_004A2110[] = " >";
char D_004A2118[] = "%d.";
char D_004A2120[] = "From";
char D_004A2128[] = "Subject";
char D_004A2130[] = "Number";
char D_004A2138[] = "%d";
char D_004A2140[] = "%s - %s";
char D_004A2148[] = "title";
#endif

INCLUDE_ASM("fe/messagecenter", getNumMessageSlots__Fib);
#ifdef SKIP_ASM
// The number of message slots in the categories of one type: a category counts all its records when `flag` is set
// or when it has a folder and the first rider has already been posted that category's message, else one.
int getNumMessageSlots(int type, bool flag)
{
    int total = 0;
    for (int i = 0; i < 61; i++) {
        if (kCareerMessageCategories[i].Type == type) {
            if (flag || (kCareerMessageCategories[i].Folder != 0 && getMessageFlag(i))) {
                total += kCareerMessageCategories[i].Count;
            } else {
                total++;
            }
        }
    }
    return total;
}
#endif

INCLUDE_ASM("fe/messagecenter", getNumCategoryRecords__Fi);
#ifdef SKIP_ASM
// The number of records in a category.
int getNumCategoryRecords(int category)
{
    return kCareerMessageCategories[category].Count;
}
#endif

INCLUDE_ASM("fe/messagecenter", getSlotRecord__Fiib);
#ifdef SKIP_ASM
// The record at a slot of the categories of one type (see getNumMessageSlots for how the slots are counted), or -1.
int getSlotRecord(int type, int index, bool flag)
{
    int slot = 0;
    int result = -1;
    for (int i = 0; i < 61; i++) {
        if (kCareerMessageCategories[i].Type == type) {
            int n;
            if (!flag || kCareerMessageCategories[i].Folder == 0 || getMessageFlag(i)) {
                n = kCareerMessageCategories[i].Count;
            } else {
                n = 1;
            }
            n += slot;
            if (index < n) {
                result = kCareerMessageCategories[i].FirstItem + (index - slot);
                break;
            }
            slot = n;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("fe/messagecenter", isRecordOfKind__Fii);
#ifdef SKIP_ASM
// Whether a record's category is of the given kind.
bool isRecordOfKind(int kind, int item)
{
    const tUnknownMessageRecord* r = &gCareerMessageRecords[item];
    const tUnknownMessageCategory* c = &kCareerMessageCategories[r->Category];
    return c->Kind == kind;
}
#endif

INCLUDE_ASM("fe/messagecenter", isCategoryOfKind__Fii);
#ifdef SKIP_ASM
// Whether a category is of the given kind.
bool isCategoryOfKind(int kind, int category)
{
    const tUnknownMessageCategory* c = &kCareerMessageCategories[category];
    return c->Kind == kind;
}
#endif

INCLUDE_ASM("fe/messagecenter", getRecordPosition__Fi);
#ifdef SKIP_ASM
// The position of a record among the records of all the categories of its kind, or -1.
int getRecordPosition(int item)
{
    int pos = 0;
    int j = 0;
    const tUnknownMessageRecord* rec = &gCareerMessageRecords[item];
    const tUnknownMessageCategory* cat = &kCareerMessageCategories[rec->Category];
    while (j <= item) {
        const tUnknownMessageRecord* r = &gCareerMessageRecords[j];
        const tUnknownMessageCategory* c = &kCareerMessageCategories[r->Category];
        if (c->FirstItem + c->Count - 1 >= item) {
            if (c->Kind == cat->Kind) {
                pos += 1 + (item - c->FirstItem);
            }
            break;
        }
        if (c->Kind == cat->Kind) {
            pos += c->Count;
        }
        j += c->Count;
    }
    return pos - 1;
}
#endif

INCLUDE_ASM("fe/messagecenter", getCategoryRecord__Fii);
#ifdef SKIP_ASM
// The nth record of a category.
int getCategoryRecord(int category, int n)
{
    return kCareerMessageCategories[category].FirstItem + n;
}
#endif

INCLUDE_RODATA("fe/messagecenter", D_0046DE60);

INCLUDE_RODATA("fe/messagecenter", D_0046DE70);

INCLUDE_RODATA("fe/messagecenter", D_0046DE80);

INCLUDE_RODATA("fe/messagecenter", D_0046DE90);

INCLUDE_RODATA("fe/messagecenter", D_0046DEA0);

INCLUDE_RODATA("fe/messagecenter", D_0046DEB0);

INCLUDE_RODATA("fe/messagecenter", D_0046DEC0);

INCLUDE_RODATA("fe/messagecenter", D_0046DED0);

INCLUDE_RODATA("fe/messagecenter", D_0046DEE0);

INCLUDE_RODATA("fe/messagecenter", D_0046DEF0);

INCLUDE_RODATA("fe/messagecenter", D_0046DF00);

INCLUDE_RODATA("fe/messagecenter", D_0046DF10);

INCLUDE_RODATA("fe/messagecenter", D_0046DF20);

INCLUDE_ASM("fe/messagecenter", getSenderNameKey__Fi);
#ifdef SKIP_ASM
// The key of the text that names a message's sender: 0..9 the riders, 10 the game title (FAQs), 11 the DJ
// (mountain notices), 12 the FAQ folder.
unsigned int getSenderNameKey(int sender)
{
    switch (sender) {
    case 0:
        return GetHashValue32("kT_CHARMoby");
    case 1:
        return GetHashValue32("kT_CHARKaori");
    case 2:
        return GetHashValue32("kT_CHARAllegra");
    case 3:
        return GetHashValue32("kT_CHARMac");
    case 4:
        return GetHashValue32("kT_CHARZoe");
    case 5:
        return GetHashValue32("kT_CHARGriff");
    case 6:
        return GetHashValue32("kT_CHARElise");
    case 7:
        return GetHashValue32("kT_CHARNate");
    case 8:
        return GetHashValue32("kT_CHARPsymon");
    case 9:
        return GetHashValue32("kT_CHARViggo");
    case 10:
        return GetHashValue32("kT_CMNGameTitle");
    case 11:
        return GetHashValue32("kT_CMNDJAtomica");
    case 12:
        return GetHashValue32("kT_FAQFolder");
    default:
        return 0;
    }
}
#endif

INCLUDE_ASM("fe/messagecenter", postMessage__FiUc);
#ifdef SKIP_ASM
// Posts a message (a full inbox drops its oldest one first) and tells the HUD.
void postMessage(int item, unsigned char variant)
{
    tUnknownMessageList* list = getMessageList();
    if (list->Count == 25) {
        remMessage(0);
    }
    if (gCareerMessageRecords[item].Flag == 1) {
        variant = getRandomVariant(item);
    }
    list->Entries[list->Count].Item = item;
    list->Entries[list->Count].Variant = variant;
    list->ReadFlags &= ~(1 << list->Count);
    cUIEngine* ui = SSXApp->getGame()->getUI();
    if (ui != 0) {
        cUIState* hud = ui->getStateStack()->findState(GetHashValue32("hud"));
        if (hud != 0) {
            hud->handleEvent(8, 0);
        }
    }
    list->Count++;
}
#endif

INCLUDE_ASM("fe/messagecenter", getRandomVariant__Fi);
#ifdef SKIP_ASM
// The variant of a message whose record has the flag 1: a random number that depends on the kind of its category
// (0xFF when the kind has none).
unsigned char getRandomVariant(int item)
{
    unsigned char variant = 0xFF;
    if (isRecordOfKind(3, item)) {
        variant = BXrand() % 10;
    } else if (isRecordOfKind(5, item)) {
        variant = BXrand() % 11;
    } else if (isRecordOfKind(8, item)) {
        variant = BXrand() & 3;
    } else if (isRecordOfKind(4, item)) {
        variant = BXrand() % 10;
    }
    return variant;
}
#endif

INCLUDE_ASM("fe/messagecenter", remMessage__Fi);
#ifdef SKIP_ASM
// Removes a message from the first rider's list, shifting the later ones (and their read flags) down.
void remMessage(int index)
{
    tUnknownMessageList* list = getMessageList();
    for (int i = index; i < list->Count - 1; i++) {
        list->Entries[i] = list->Entries[i + 1];
        if (list->ReadFlags & (1 << (i + 1))) {
            list->ReadFlags |= 1 << i;
        } else {
            list->ReadFlags &= ~(1 << i);
        }
    }
    list->Count--;
}
#endif

INCLUDE_ASM("fe/messagecenter", remMessageByRecord__Fi);
#ifdef SKIP_ASM
// Removes the first message with the given record from the list.
void remMessageByRecord(int item)
{
    tUnknownMessageList* list = getMessageList();
    for (int i = 0; i < list->Count; i++) {
        if (item == list->Entries[i].Item) {
            remMessage(i);
            break;
        }
    }
}
#endif

INCLUDE_ASM("fe/messagecenter", remCategoryMessages__Fi);
#ifdef SKIP_ASM
// Removes every message whose record is in the given category from the list.
void remCategoryMessages(int category)
{
    tUnknownMessageList* list = getMessageList();
    int j = 0;
    for (int i = 0; i < list->Count; i++) {
        const tUnknownMessageRecord* rec = &gCareerMessageRecords[list->Entries[j].Item];
        if (category == rec->Category) {
            remMessage(j);
        } else {
            j++;
        }
    }
}
#endif

INCLUDE_ASM("fe/messagecenter", findMessage__Fi);
#ifdef SKIP_ASM
// The index in the list of the first message with the given record, or -1.
int findMessage(int item)
{
    tUnknownMessageList* list = getMessageList();
    for (int i = 0; i < list->Count; i++) {
        if (item == list->Entries[i].Item) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/messagecenter", getNumMessages__Fv);
#ifdef SKIP_ASM
// The number of messages in the list.
int getNumMessages()
{
    return getMessageList()->Count;
}
#endif

INCLUDE_ASM("fe/messagecenter", getNumUnreadMessages__Fv);
#ifdef SKIP_ASM
int getNumUnreadMessages()
{
    tUnknownMessageList* list = getMessageList();
    int unread = 0;
    for (int i = 0; i < list->Count; i++) {
        if (!(list->ReadFlags & (1 << i))) {
            unread++;
        }
    }
    return unread;
}
#endif

INCLUDE_ASM("fe/messagecenter", getFirstUnreadMessage__FPi);
#ifdef SKIP_ASM
// The first unread message in the list: stores its index and returns its record, or -1.
int getFirstUnreadMessage(int* index)
{
    tUnknownMessageList* list = getMessageList();
    for (int i = 0; i < list->Count; i++) {
        if (!(list->ReadFlags & (1 << i))) {
            *index = i;
            return getMessageRecord(i);
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/messagecenter", getNextCategoryRecord__Fi);
#ifdef SKIP_ASM
// The record after this one when it is in the same category, else -1.
int getNextCategoryRecord(int item)
{
    const tUnknownMessageRecord* a = &gCareerMessageRecords[item];
    int next = item + 1;
    int result = -1;
    const tUnknownMessageRecord* b = &gCareerMessageRecords[next];
    if (b->Category == a->Category) {
        result = next;
    }
    return result;
}
#endif

INCLUDE_ASM("fe/messagecenter", addMessage__FUiUi);
#ifdef SKIP_ASM
// The message itself isn't stored here: on the world circuit, the first rider's new-message flag is raised and the
// pending network error code is cleared.
void addMessage(unsigned int titleId, unsigned int msgId)
{
    if (static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace))->getGamePath() == kGAMEPATH_WORLDCIRCUIT) {
        gNetworkErrorMessage = 0;
        static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))->setHelpDone(0, true);
    }
}
#endif

INCLUDE_ASM("fe/messagecenter", canPostMessage__Fii);
#ifdef SKIP_ASM
// Whether the first rider's message list can take a new message (world circuit, and not events 6 and 9).
bool canPostMessage(int titleId, int messageId)
{
    cBENewRaceInterface* newRace = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (newRace->getGamePath() != kGAMEPATH_WORLDCIRCUIT) {
        return false;
    }
    int event = newRace->getGameEvent();
    if (event == 6 || event == 9) {
        return false;
    }
    return static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))->getHelpDone(0) == 0;
}
#endif

INCLUDE_ASM("fe/messagecenter", getMessage__Fi);
#ifdef SKIP_ASM
// A message of the list.
tUnknownMessageEntry* getMessage(int index)
{
    return &getMessageList()->Entries[index];
}
#endif

INCLUDE_ASM("fe/messagecenter", getMessageRecord__Fi);
#ifdef SKIP_ASM
// The record of a message of the list.
int getMessageRecord(int index)
{
    return getMessageList()->Entries[index].Item;
}
#endif

INCLUDE_ASM("fe/messagecenter", getMessageVariant__Fi);
#ifdef SKIP_ASM
// The variant of a message of the list.
unsigned char getMessageVariant(int index)
{
    return getMessageList()->Entries[index].Variant;
}
#endif

INCLUDE_ASM("fe/messagecenter", getMessagePosition__Fi);
#ifdef SKIP_ASM
// The position of a record in the message center's list of type-4 messages (the list's messages count backwards
// from the end, then the category slots), or 0xFF.
unsigned char getMessagePosition(int item)
{
    if (gMessageCenterSeriesMode) {
        return item;
    }
    int slots = getNumMessageSlots(4, false);
    int count = getNumMessages();
    for (int i = 0; i < slots + count; i++) {
        int j = count - 1 - i;
        if (j >= 0) {
            if (getMessageRecord(j) == item) {
                return i;
            }
        } else if (j + slots >= 0) {
            if (getSlotRecord(4, ~j, true) == item) {
                return i;
            }
        }
    }
    return 0xFF;
}
#endif

INCLUDE_ASM("fe/messagecenter", postEarningsTargetMessages__Fii);
#ifdef SKIP_ASM
// Posts the message for a peak's earnings target (items 0xF7 and 0xF8, flags 0x34 and 0x35) once the first rider's
// total money plus `amount` reaches it. Does nothing for riders other than the first.
void postEarningsTargetMessages(int rider, int amount)
{
    if (rider == 0) {
        cBEEconInterface* econ = static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy));
        cBERewardInterface* rewards = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
        cBENewPlayerInterface* newPlayer = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
        if (newPlayer->isPeakLocked(0, kPEAK_2)) {
            if (!(econ->getTotalMoneyEarned(0) + amount < static_cast<unsigned int>(rewards->getEarningsTarget(0)))) {
                if (!getMessageFlag(0x34)) {
                    setMessageFlag(0x34, true);
                    postMessage(0xF7, 0);
                }
            }
        }
        if (newPlayer->isPeakLocked(rider, kPEAK_3)) {
            if (!(econ->getTotalMoneyEarned(rider) + amount < static_cast<unsigned int>(rewards->getEarningsTarget(1)))) {
                if (!getMessageFlag(0x35)) {
                    setMessageFlag(0x35, true);
                    postMessage(0xF8, 0);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/messagecenter", postPeakTrophyMessages__Fi);
#ifdef SKIP_ASM
// Posts the message for owning a peak's trophy 2 (items 0xF9 and 0xFA, flags 0x36 and 0x37) for the first rider.
// Does nothing for riders other than the first.
void postPeakTrophyMessages(int rider)
{
    if (rider == 0) {
        cBERewardInterface* rewards = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
        cBENewPlayerInterface* newPlayer = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
        int character = newPlayer->getRiderCharID(newPlayer->getHumanRider(false));
        if (newPlayer->isPeakLocked(0, kPEAK_2)) {
            if (rewards->isTrophyOwned(0, character, 0, 2)) {
                if (!getMessageFlag(0x36)) {
                    setMessageFlag(0x36, true);
                    postMessage(0xF9, 0);
                }
            }
        }
        if (newPlayer->isPeakLocked(rider, kPEAK_3)) {
            if (rewards->isTrophyOwned(rider, character, 1, 2)) {
                if (!getMessageFlag(0x37)) {
                    setMessageFlag(0x37, true);
                    postMessage(0xFA, 0);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/messagecenter", getMessageList__Fv);
#ifdef SKIP_ASM
tUnknownMessageList* getMessageList()
{
    return static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))->getMessages(0);
}
#endif

INCLUDE_ASM("fe/messagecenter", getMessageFlag__Fi);
#ifdef SKIP_ASM
bool getMessageFlag(int flag)
{
    return static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))->getFlag(0, flag) != 0;
}
#endif

INCLUDE_ASM("fe/messagecenter", setMessageFlag__Fib);
#ifdef SKIP_ASM
void setMessageFlag(int flag, bool value)
{
    static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))->setFlag(0, flag, value);
}
#endif

INCLUDE_ASM("fe/messagecenter", setPadVibration__Fffc);
#ifdef SKIP_ASM
// Sets the two actuators (vibration motors) of a pad that has two from two scaled inputs; no source name.
void setPadVibration(float a, float b, char pad)
{
    float zero = 0.0f;
    float scaled = a * 0.91333336f - 18.518518f;
    float lo = zero;
    if (zero <= scaled) {
        lo = scaled;
    }
    b = b * 0.9916667f;
    cPadDevice* device = 0;
    if (PadCache) {
        device = PadCache->PadDevices[pad];
    }
    if (device->numActuators() == 2) {
        device->setActuator(0, (((b - 0.5f) * 0.01f) >? ((lo - 2.0f) / 972.2222f)) >? zero);
        device->setActuator(1, (((b - 70.0f) * 0.00625f) >? ((lo - 100.0f) / 5000.0f)) >? zero);
    }
}
#endif

#ifdef SKIP_ASM
// Button names the message center looks up (retail keeps them as pointers in .sdata; no source names, see
// docs/unnamed_symbols.md).
static char* sCrossButtonName = "ps2x";
static char* sSquareButtonName = "ps2sq";
#endif

INCLUDE_ASM("fe/messagecenter", __22cOVState_MESSAGECENTERP9cUIEngine12tOVStateEnum);
#ifdef SKIP_ASM
cOVState_MESSAGECENTER::cOVState_MESSAGECENTER(cUIEngine* engine, tOVStateEnum id) : cOVState(engine, id)
{
    for (int i = 0; i < 8; i++) {
        mUnreadMail[i] = 0;
        mFAQIcon[i] = 0;
        mFrom[i] = 0;
        mSubject[i] = 0;
        mNumber[i] = 0;
    }
    mTotalMessagesLabel = 0;
    mUnreadMessagesLabel = 0;
    mMenuFroms = 0;
    mButtonSquare = 0;
    mButtonText3 = 0;
    mButtonCross = 0;
    mButtonText1 = 0;
    mArrowUp = 0;
    mArrowDown = 0;
    {
        cUIEngine* e = mpEngine;
        mFolderTexture = e->getElement(GetHashValue32("folder"));
    }
    {
        cUIEngine* e = mpEngine;
        mMinusFolderTexture = e->getElement(GetHashValue32("minus folder"));
    }
    {
        cUIEngine* e = mpEngine;
        mQuestmarkTexture = e->getElement(GetHashValue32("questmark"));
    }
    if (~gNetworkErrorMessage) {
        if (getMessageFlag(7)) {
            miMiscData = 0;
        } else {
            miMiscData = 1;
        }
        setMessageFlag(7, true);
    } else {
        miMiscData = 2;
    }
}
#endif

INCLUDE_ASM("fe/messagecenter", onCreateScreen__22cOVState_MESSAGECENTER);
#ifdef SKIP_ASM
void cOVState_MESSAGECENTER::onCreateScreen()
{
    mMessageScreen = getEngine()->addScreenByHashName(this, GetHashValue32("112messagecenter"), 0);
    if (mMessageScreen) {
        mMessageScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cOVState::onCreateScreen();
    if (getMiscData() == 0 || getMiscData() == 1) {
        cOVStateManager::addPDATemplate();
    }
    mFirstRow = 0;
    int unread = getNumMessages();
    mMenuFroms->setScrollableMenu(unread + getNumMessageSlots(4, true));
    updateMessageCount();
    updateMessageCounts();
    updateButtons();
    updateArrows();
    gMessageCenterOpen = 1;
}
#endif

INCLUDE_ASM("fe/messagecenter", onDestroyScreen__22cOVState_MESSAGECENTER);
#ifdef SKIP_ASM
void cOVState_MESSAGECENTER::onDestroyScreen()
{
    if (miMiscData == 1) {
        setMessageFlag(7, false);
        cOVStateManager::removePDATemplate();
        cPauseState::pop();
    } else if (miMiscData == 0) {
        setMessageFlag(7, true);
        cOVStateManager::removePDATemplate();
        cPauseState::pop();
    }
    cOVState::onDestroyScreen();
}
#endif

INCLUDE_ASM("fe/messagecenter", onWidgetCreate__22cOVState_MESSAGECENTERP8cUIThing);
#ifdef SKIP_ASM
void cOVState_MESSAGECENTER::onWidgetCreate(cUIThing* widget)
{
    unsigned int hash = widget->getHashName();
    if (hash == GetHashValue32(sSquareButtonName)) {
        mButtonSquare = widget;
    } else if (hash == GetHashValue32("btext3")) {
        mButtonText3 = widget;
    }
    if (hash == GetHashValue32(sCrossButtonName)) {
        mButtonCross = widget;
    } else if (hash == GetHashValue32("btext1")) {
        mButtonText1 = static_cast<cUIText*>(widget);
    } else if (hash == GetHashValue32("TotalMessagesLabel")) {
        mTotalMessagesLabel = static_cast<cUIText*>(widget);
    } else if (hash == GetHashValue32("UnreadMessagesLabel")) {
        mUnreadMessagesLabel = static_cast<cUIText*>(widget);
    } else if (hash == GetHashValue32("MessageView")) {
        widget->setVisible(false);
    } else if (hash == GetHashValue32("MenuFroms")) {
        mMenuFroms = static_cast<cUIMenu*>(widget);
    } else if (hash == GetHashValue32("arr_down")) {
        mArrowDown = widget;
    } else if (hash == GetHashValue32("arr_up")) {
        mArrowUp = widget;
    } else if (hash == GetHashValue32("NoMessage")) {
        mNoMessage = widget;
        widget->setVisible(false);
    } else {
        for (int i = 0; i < 8; i++) {
            char name[32];
            sprintf(name, "UnreadMail%d", i);
            if (hash == GetHashValue32(name)) {
                mUnreadMail[i] = widget;
                break;
            }
            sprintf(name, "FAQIcon%d", i);
            if (hash == GetHashValue32(name)) {
                mFAQIcon[i] = static_cast<cUIIcon*>(widget);
                break;
            }
            sprintf(name, "From%d", i);
            if (hash == GetHashValue32(name)) {
                mFrom[i] = static_cast<cUIText*>(widget);
                break;
            }
            sprintf(name, "Subject%d", i);
            if (hash == GetHashValue32(name)) {
                mSubject[i] = static_cast<cUIText*>(widget);
                mSubject[i]->setEllipses(true);
                break;
            }
            sprintf(name, "Number%d", i);
            if (hash == GetHashValue32(name)) {
                mNumber[i] = static_cast<cUIText*>(widget);
                break;
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/messagecenter", onGainFocus__22cOVState_MESSAGECENTERP8cUIState);
#ifdef SKIP_ASM
void cOVState_MESSAGECENTER::onGainFocus(cUIState*)
{
    if (getMiscData() == 0 || getMiscData() == 1) {
        mMenuFroms->setSelectedByIndex(getMessagePosition(0x25));
        mMenuFroms->setFocus(true);
        openViewPopup(0x25, -1);
    } else {
        mMenuFroms->setFocus(true);
    }
}
#endif

INCLUDE_ASM("fe/messagecenter", onWidgetEvent__22cOVState_MESSAGECENTERP8cUIThingUi);
#ifdef SKIP_ASM
void cOVState_MESSAGECENTER::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (!widget) {
        return;
    }
    tUnknownMessageList* list = getMessageList();
    int extra = getNumMessageSlots(4, true);
    int total = getNumMessages();
    switch (event) {
    case cUIState::kONNEXT: {
        if (extra + total <= 0) {
            return;
        }
        unsigned char current = mMenuFroms->mScrollItemCurrent;
        int index = total - current - 1;
        if (index >= 0) {
            int item = getMessageRecord(index);
            list->ReadFlags |= 1 << index;
            openViewPopup(item, current + 1);
        } else if (index + extra >= 0) {
            int item = widget->mMiscData;
            tUnknownMessageRecord* entry = &gCareerMessageRecords[item];
            tUnknownMessageCategory* info = &kCareerMessageCategories[entry->Category];
            if (info->Folder != 0 && item == info->FirstItem) {
                setMessageFlag(entry->Category, !getMessageFlag(entry->Category));
                updateMessageCount();
                updateArrows();
                updateButtons();
            } else {
                openViewPopup(item, current + 1);
            }
        }
        break;
    }
    case cUIState::kONOPTION:
        mCanDelete = 0;
        if (total <= 0) {
            return;
        }
        {
            int index = total - mMenuFroms->mScrollItemCurrent - 1;
            if (index >= 0) {
                deleteMessage(index);
                mCanDelete = 1;
            }
        }
        updateButtons();
        break;
    case cUIState::kONPREV: {
        int frame = mMessageScreen->getFrameByLabel(GetHashValue32("TransitionOut"));
        if (frame != 0xFFFF) {
            mMessageScreen->playFrame(static_cast<unsigned short>(frame), cUIThread::kTHREAD_NORMAL);
        }
        mpEngine->mStateStack.pop(1);
        gMessageCenterOpen = 0;
        break;
    }
    case cUIState::kONGAINFOCUS:
        for (int i = 0; i < 8; i++) {
            mSubject[i]->setCached(false);
        }
        break;
    }
}
#endif

INCLUDE_ASM("fe/messagecenter", updateButtons__22cOVState_MESSAGECENTER);
#ifdef SKIP_ASM
void cOVState_MESSAGECENTER::updateButtons()
{
    unsigned char current = mMenuFroms->mScrollItemCurrent;
    int row = getNumMessages() - current;
    if (row - 1 >= 0) {
        showWidgetSafe(mButtonSquare);
        showWidgetSafe(mButtonText3);
        if (mButtonText1) {
            mButtonText1->setUnicodeStringByID(GetHashValue32("kT_BTNView"));
        }
    } else {
        hideWidgetSafe(mButtonSquare);
        hideWidgetSafe(mButtonText3);
        if (mButtonText1) {
            int record = getSlotRecord(4, -row, true);
            tUnknownMessageRecord* entry = &gCareerMessageRecords[record];
            int category = entry->Category;
            tUnknownMessageCategory* info = &kCareerMessageCategories[category];
            if (record == info->FirstItem) {
                if (getMessageFlag(category)) {
                    mButtonText1->setUnicodeStringByID(GetHashValue32("kT_BTNCollapse"));
                } else {
                    mButtonText1->setUnicodeStringByID(GetHashValue32("kT_BTNExpand"));
                }
            } else {
                mButtonText1->setUnicodeStringByID(GetHashValue32("kT_BTNView"));
            }
        }
    }
}
#endif

INCLUDE_RODATA("fe/messagecenter", D_0046DF68);

INCLUDE_RODATA("fe/messagecenter", D_0046DF78);

INCLUDE_RODATA("fe/messagecenter", D_0046DF88);

INCLUDE_RODATA("fe/messagecenter", D_0046DFA0);

INCLUDE_RODATA("fe/messagecenter", D_0046DFB8);

INCLUDE_RODATA("fe/messagecenter", D_0046DFD0);

INCLUDE_RODATA("fe/messagecenter", D_0046DFE0);

INCLUDE_RODATA("fe/messagecenter", D_0046DFF0);

INCLUDE_RODATA("fe/messagecenter", D_0046E000);

INCLUDE_RODATA("fe/messagecenter", D_0046E010);

INCLUDE_RODATA("fe/messagecenter", D_0046E020);

INCLUDE_RODATA("fe/messagecenter", D_0046E030);

INCLUDE_RODATA("fe/messagecenter", D_0046E040);

INCLUDE_RODATA("fe/messagecenter", D_0046E050);

INCLUDE_RODATA("fe/messagecenter", D_0046E060);

INCLUDE_RODATA("fe/messagecenter", D_0046E070);

INCLUDE_RODATA("fe/messagecenter", D_0046E080);

INCLUDE_ASM("fe/messagecenter", onWidgetMenu__22cOVState_MESSAGECENTERP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cOVState_MESSAGECENTER::onWidgetMenu(cUIMenu*, unsigned int event, unsigned int value)
{
    switch (event) {
    case cUIMenu::kSCROLLUPDATE:
        mFirstRow = value;
        updateArrows();
        updateMessageCount();
        break;
    case cUIMenu::kSCROLLCHANGE:
        updateButtons();
        break;
    case cUIMenu::kONMISC:
        return cUIThing::kDONOTHING;
    case cUIMenu::kONOPTION:
        return mCanDelete != 0;
    case cUIMenu::kONNEXT:
    case cUIMenu::kONPREVIOUS:
        return cUIThing::kDEFAULTSOUND;
    }
    return defaultWidgetMenuResult();
}
#endif

INCLUDE_ASM("fe/messagecenter", onPopupEvent__22cOVState_MESSAGECENTERP8cUIStateUi);
#ifdef SKIP_ASM
void cOVState_MESSAGECENTER::onPopupEvent(cUIState*, unsigned int event)
{
    if (event == 0x14) {
        updateMessageCount();
        updateMessageCounts();
        mpEngine->mStateStack.pop(1);
    }
}
#endif

INCLUDE_ASM("fe/messagecenter", updateArrows__22cOVState_MESSAGECENTER);
#ifdef SKIP_ASM
void cOVState_MESSAGECENTER::updateArrows()
{
    if (mFirstRow == 0) {
        mArrowUp->setVisible(false);
    } else {
        mArrowUp->setVisible(true);
    }
    int count;
    if (gMessageCenterSeriesMode) {
        count = getNumMessages() + getNumMessageSlots(4, true);
    } else {
        count = getNumMessages() + getNumMessageSlots(4, false);
    }
    if (count <= mFirstRow + 8) {
        mArrowDown->setVisible(false);
    } else {
        mArrowDown->setVisible(true);
    }
}
#endif

INCLUDE_ASM("fe/messagecenter", updateMessageCounts__22cOVState_MESSAGECENTER);
#ifdef SKIP_ASM
void cOVState_MESSAGECENTER::updateMessageCounts()
{
    unsigned short text[56];
    if (mTotalMessagesLabel) {
        sprintf(text, SSXApp->FELocale->getStringByHash(GetHashValue32("kT_OVRCMNTotalMsg")), getNumMessages());
        mTotalMessagesLabel->setUnicodeString(text);
    }
    if (mUnreadMessagesLabel) {
        sprintf(text, SSXApp->FELocale->getStringByHash(GetHashValue32("kT_OVRCMNUnread")), getNumUnreadMessages());
        mUnreadMessagesLabel->setUnicodeString(text);
    }
}
#endif

INCLUDE_ASM("fe/messagecenter", hideWidgetSafe__22cOVState_MESSAGECENTERP8cUIThing);
#ifdef SKIP_ASM
void cOVState_MESSAGECENTER::hideWidgetSafe(cUIThing* thing)
{
    if (thing) {
        thing->setVisible(false);
    }
}
#endif

INCLUDE_ASM("fe/messagecenter", showWidgetSafe__22cOVState_MESSAGECENTERP8cUIThing);
#ifdef SKIP_ASM
void cOVState_MESSAGECENTER::showWidgetSafe(cUIThing* thing)
{
    if (thing) {
        thing->setVisible(true);
    }
}
#endif

INCLUDE_ASM("fe/messagecenter", updateMessageCount__22cOVState_MESSAGECENTER);
#ifdef SKIP_ASM
void cOVState_MESSAGECENTER::updateMessageCount()
{
    int extra;
    if (gMessageCenterSeriesMode) {
        extra = getNumMessageSlots(4, true);
    } else {
        extra = getNumMessageSlots(4, false);
    }
    int total = getNumMessages();
    int sum = total + extra;
    int count;
    if (sum == 0) {
        count = 0;
        hideObjSafe("MessageNumbers");
        hideObjSafe("MessageFroms");
        hideObjSafe("MessageSubjects");
        hideObjSafe("UnreadMailBitmaps");
        hideObjSafe("MessageHighlights");
        showObjSafe("NoMessages");
        hideWidgetSafe(mButtonCross);
        hideWidgetSafe(mButtonText1);
        hideWidgetSafe(mButtonSquare);
        hideWidgetSafe(mButtonText3);
    } else {
        showObjSafe("MessageNumbers");
        count = sum;
        showObjSafe("MessageFroms");
        showObjSafe("MessageSubjects");
        showObjSafe("UnreadMailBitmaps");
        hideObjSafe("NoMessages");
        showWidgetSafe(mButtonCross);
        showWidgetSafe(mButtonText1);
        int row = 0;
        do {
            int next = row + 1;
            int index = total - mFirstRow - next;
            if (index >= 0) {
                int record = getMessageRecord(index);
                func_001E4C78(index, row, record, getMessageVariant(index));
            } else if (index + extra >= 0) {
                int inverse = ~index;
                int record;
                if (gMessageCenterSeriesMode) {
                    record = getSlotRecord(4, inverse, false);
                } else {
                    record = getSlotRecord(4, inverse, true);
                }
                int variant = getSeriesPosition(record);
                func_001E4C78(-1, row, record, variant);
            } else {
                hideWidgetSafe(mUnreadMail[row]);
                hideWidgetSafe(mFAQIcon[row]);
                hideWidgetSafe(mFrom[row]);
                hideWidgetSafe(mNumber[row]);
                hideWidgetSafe(mSubject[row]);
            }
            row++;
        } while (row < 8);
    }
    unsigned char selected = mMenuFroms->mScrollItemCurrent;
    mMenuFroms->setScrollableMenu(count);
    mMenuFroms->mScrollItemCurrent = selected;
    unsigned char firstRow = mFirstRow;
    mMenuFroms->mScrollItemOffset = firstRow;
}
#endif

INCLUDE_ASM("fe/messagecenter", getSeriesPosition__22cOVState_MESSAGECENTERi);
#ifdef SKIP_ASM
unsigned char cOVState_MESSAGECENTER::getSeriesPosition(int record)
{
    unsigned char result = 0xFF;
    if (gMessageCenterSeriesMode == 0) {
        return 0xFF;
    }
    tUnknownMessageRecord* entry = &gCareerMessageRecords[record];
    if (entry->Flag == 1) {
        int n = getRecordPosition(record);
        int divisor = 1;
        tUnknownMessageCategory* info = &kCareerMessageCategories[entry->Category];
        switch (info->Kind) {
        case 3:
            divisor = 10;
            n /= 2;
            break;
        case 5:
            divisor = 11;
            break;
        case 4:
            divisor = 10;
            break;
        case 8:
            divisor = 4;
            break;
        }
        result = n % divisor;
    }
    return result;
}
#endif

INCLUDE_ASM("fe/messagecenter", func_001E4C78__22cOVState_MESSAGECENTERiiiUc);
#ifdef SKIP_ASM
void cOVState_MESSAGECENTER::func_001E4C78(int item, int row, int record, unsigned char variant)
{
    char text[16];
    tUnknownMessageRecord* entry = &gCareerMessageRecords[record];
    tUnknownMessageCategory* info = &kCareerMessageCategories[entry->Category];
    tUnknownMessageList* list = getMessageList();
    if (item == -1) {
        if (info->Folder != 0) {
            if (record == info->FirstItem) {
                if (getMessageFlag(entry->Category) == 0) {
                    mFAQIcon[row]->setElement(mFolderTexture);
                } else {
                    mFAQIcon[row]->setElement(mMinusFolderTexture);
                }
            } else {
                mFAQIcon[row]->setElement(mQuestmarkTexture);
            }
        }
        hideWidgetSafe(mUnreadMail[row]);
        showWidgetSafe(mFAQIcon[row]);
    } else {
        int mask = 1 << item;
        if (list->ReadFlags & mask) {
            hideWidgetSafe(mUnreadMail[row]);
            hideWidgetSafe(mFAQIcon[row]);
        } else {
            showWidgetSafe(mUnreadMail[row]);
            hideWidgetSafe(mFAQIcon[row]);
        }
    }
    if (mNumber[row] != 0) {
        if (info->Folder != 0) {
            if (record == info->FirstItem) {
                if (getMessageFlag(entry->Category) == 0) {
                    sprintf(text, "+");
                } else {
                    sprintf(text, "-");
                }
            } else {
                sprintf(text, " >");
            }
        } else {
            sprintf(text, "%d.", mFirstRow + row + 1);
        }
        mNumber[row]->setAsciiString(text);
        mNumber[row]->setVisible(true);
    }
    if (mFrom[row] != 0) {
        mFrom[row]->setUnicodeStringByID(getSenderNameKey(entry->Sender));
        mFrom[row]->setVisible(true);
        mFrom[row]->setMiscData(record);
    }
    if (entry->Flag == 1) {
        func_001E4F70(row, record, variant);
    } else if (mSubject[row] != 0) {
        mSubject[row]->setUnicodeStringByID(entry->SubjectKey);
        mSubject[row]->setVisible(true);
    }
}
#endif

INCLUDE_RODATA("fe/messagecenter", D_0046E0A8);

INCLUDE_RODATA("fe/messagecenter", D_0046E0C0);

INCLUDE_RODATA("fe/messagecenter", D_0046E0D0);

INCLUDE_RODATA("fe/messagecenter", D_0046E0E0);

INCLUDE_RODATA("fe/messagecenter", D_0046E0F0);

INCLUDE_RODATA("fe/messagecenter", D_0046E100);

INCLUDE_RODATA("fe/messagecenter", D_0046E118);

INCLUDE_RODATA("fe/messagecenter", D_0046E130);

INCLUDE_RODATA("fe/messagecenter", D_0046E140);

INCLUDE_RODATA("fe/messagecenter", D_0046E160);

INCLUDE_RODATA("fe/messagecenter", D_0046E180);

INCLUDE_RODATA("fe/messagecenter", D_0046E1A0);

INCLUDE_RODATA("fe/messagecenter", D_0046E1C0);

INCLUDE_ASM("fe/messagecenter", func_001E4F70__22cOVState_MESSAGECENTERiiUc);
#ifdef SKIP_ASM
void cOVState_MESSAGECENTER::func_001E4F70(int row, int record, unsigned char variant)
{
    char name[48];
    if (isRecordOfKind(3, record)) {
        switch (record) {
        case 0x73:
        case 0x75:
        case 0x77:
        case 0x79:
        case 0x7B:
        case 0x7D:
        case 0x7F:
        case 0x81:
        case 0x83:
        case 0x85:
        case 0x87:
        case 0x89:
            sprintf(name, "kT_MSGSubjectBCFinishLoss%d", variant);
            break;
        case 0x74:
        case 0x76:
        case 0x78:
        case 0x7A:
        case 0x7C:
        case 0x7E:
        case 0x80:
        case 0x82:
        case 0x84:
        case 0x86:
        case 0x88:
        case 0x8A:
            sprintf(name, "kT_MSGSubjectBCFinishWin%d", variant);
            break;
        }
    } else if (isRecordOfKind(5, record)) {
        sprintf(name, "kT_MSGSubjectAggression%d", variant);
    } else if (isRecordOfKind(4, record)) {
        sprintf(name, "kT_MSGSubjectForeshadow%d", variant);
    } else if (isRecordOfKind(8, record)) {
        sprintf(name, "kT_MSGSubjectBeatThePeak%d", variant);
    }
    if (mSubject[row]) {
        mSubject[row]->setUnicodeStringByID(GetHashValue32(name));
        mSubject[row]->setVisible(true);
    }
}
#endif

INCLUDE_ASM("fe/messagecenter", openViewPopup__22cOVState_MESSAGECENTERii);
#ifdef SKIP_ASM
void cOVState_MESSAGECENTER::openViewPopup(int item, int row)
{
    cOVState_ViewPopup* popup = new ("cOVState_ViewPopup", 0, 0) cOVState_ViewPopup(mpEngine, this, item, row);
    mMessageScreen->getEngine()->mStateStack.pushPopup(popup);
}
#endif

INCLUDE_ASM("fe/messagecenter", deleteMessage__22cOVState_MESSAGECENTERi);
#ifdef SKIP_ASM
void cOVState_MESSAGECENTER::deleteMessage(int item)
{
    remMessage(item);
    int selected = mMenuFroms->mScrollItemCurrent;
    int count = getNumMessageSlots(4, true) + getNumMessages();
    if (count <= selected) {
        selected--;
    }
    mMenuFroms->mScrollItemCurrent = selected;
    updateMessageCount();
    updateMessageCounts();
    updateArrows();
}
#endif

INCLUDE_ASM("fe/messagecenter", __18cOVState_ViewPopupP9cUIEngineP8cUIStateii);
#ifdef SKIP_ASM
cOVState_ViewPopup::cOVState_ViewPopup(cUIEngine* engine, cUIState* parent, int item, int row)
    : cUIState(engine, parent), mItem(item), mRow(row)
{
    mNumberLabel = 0;
    mNumber = 0;
    mFrom = 0;
    mSubject = 0;
    mButtonCross = 0;
    mDeleteMessage = 0;
    mKeepMessage = 0;
    mMessageLine0 = 0;
}
#endif

INCLUDE_ASM("fe/messagecenter", onCreateScreen__18cOVState_ViewPopup);
#ifdef SKIP_ASM
void cOVState_ViewPopup::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("113ViewMessage"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}
#endif

INCLUDE_ASM("fe/messagecenter", onUpdate__18cOVState_ViewPopup);
#ifdef SKIP_ASM
void cOVState_ViewPopup::onUpdate()
{
    cUIState::onUpdate();
}
#endif

INCLUDE_ASM("fe/messagecenter", onGainTransition__18cOVState_ViewPopupb);
#ifdef SKIP_ASM
bool cOVState_ViewPopup::onGainTransition(bool gain)
{
    if (gain) {
        updateMessage();
    }
    return false;
}
#endif

INCLUDE_ASM("fe/messagecenter", onWidgetCreate__18cOVState_ViewPopupP8cUIThing);
#ifdef SKIP_ASM
void cOVState_ViewPopup::onWidgetCreate(cUIThing* widget)
{
    unsigned int hash = widget->getHashName();
    widget->setVisible(true);
    if (hash == GetHashValue32("From")) {
        mFrom = static_cast<cUIText*>(widget);
    } else if (hash == GetHashValue32("Subject")) {
        mSubject = static_cast<cUIText*>(widget);
    } else if (hash == GetHashValue32("NumberLabel")) {
        mNumberLabel = widget;
    } else if (hash == GetHashValue32("Number")) {
        mNumber = static_cast<cUIText*>(widget);
    } else if (hash == GetHashValue32("MV_KeepMessage")) {
        mKeepMessage = static_cast<cUIText*>(widget);
    } else if (hash == GetHashValue32(sCrossButtonName)) {
        mButtonCross = widget;
    } else if (hash == GetHashValue32("MV_DeleteMessage")) {
        mDeleteMessage = widget;
    } else if (hash == GetHashValue32("MessageLine0")) {
        mMessageLine0 = static_cast<cUIText*>(widget);
    } else if (hash == GetHashValue32("MenuDummy")) {
        static_cast<cUIMenu*>(widget)->mDisableDirSound = true;
    }
}
#endif

INCLUDE_ASM("fe/messagecenter", updateMessage__18cOVState_ViewPopup);
#ifdef SKIP_ASM
// Fills in the popup's widgets from the message record being shown.
void cOVState_ViewPopup::updateMessage()
{
    tUnknownMessageRecord* rec = &gCareerMessageRecords[mItem];
    tUnknownMessageCategory* cat = &kCareerMessageCategories[rec->Category];
    if (cat->Type == 4) {
        if (mButtonCross) {
            mButtonCross->setVisible(false);
        }
        if (mDeleteMessage) {
            mDeleteMessage->setVisible(false);
        }
        if (mKeepMessage) {
            mKeepMessage->setUnicodeStringByID(GetHashValue32("kT_BTNKeepMsg"));
        }
    }
    if (mNumber) {
        if (cat->Type == 4) {
            unsigned short text[24];
            sprintf(text, SSXApp->FELocale->getStringByHash(GetHashValue32("kT_MSGFAQNumber")), getRecordPosition(mItem));
            mNumber->setUnicodeString(text);
        } else {
            char text[48];
            sprintf(text, "%d", mRow);
            mNumber->setAsciiString(text);
        }
    }
    if (mFrom) {
        mFrom->setUnicodeStringByID(getSenderNameKey(rec->Sender));
    }
    setSubject(mItem);
    setBody(mItem);
}
#endif

INCLUDE_ASM("fe/messagecenter", setSubject__18cOVState_ViewPopupi);
#ifdef SKIP_ASM
// Sets the subject line (a message flagged 1 builds its own, see setNumberedSubject).
void cOVState_ViewPopup::setSubject(int item)
{
    tUnknownMessageRecord* rec = &gCareerMessageRecords[item];
    if (rec->Flag == 1) {
        setNumberedSubject(item);
    } else if (mSubject) {
        mSubject->setUnicodeStringByID(rec->SubjectKey);
    }
}
#endif

INCLUDE_RODATA("fe/messagecenter", D_0046E240);

INCLUDE_RODATA("fe/messagecenter", D_0046E258);

INCLUDE_RODATA("fe/messagecenter", D_0046E268);

INCLUDE_RODATA("fe/messagecenter", D_0046E278);

INCLUDE_RODATA("fe/messagecenter", D_0046E288);

INCLUDE_RODATA("fe/messagecenter", D_0046E2A0);

INCLUDE_RODATA("fe/messagecenter", D_0046E2B0);

INCLUDE_RODATA("fe/messagecenter", D_0046E2C0);

INCLUDE_RODATA("fe/messagecenter", D_0046E2D0);

INCLUDE_ASM("fe/messagecenter", setNumberedSubject__18cOVState_ViewPopupi);
#ifdef SKIP_ASM
// Sets the subject line of a generated message from a "kT_MSGSubject..." string, numbered by its position.
void cOVState_ViewPopup::setNumberedSubject(int item)
{
    char name[32];
    int number;
    if (gMessageCenterSeriesMode) {
        number = getSeriesPosition(item);
    } else {
        number = getMessageVariant(findMessage(item));
    }
    if (isRecordOfKind(3, item)) {
        switch (item) {
        case 0x73:
        case 0x75:
        case 0x77:
        case 0x79:
        case 0x7B:
        case 0x7D:
        case 0x7F:
        case 0x81:
        case 0x83:
        case 0x85:
        case 0x87:
        case 0x89:
            sprintf(name, "kT_MSGSubjectBCFinishLoss%d", number);
            break;
        case 0x74:
        case 0x76:
        case 0x78:
        case 0x7A:
        case 0x7C:
        case 0x7E:
        case 0x80:
        case 0x82:
        case 0x84:
        case 0x86:
        case 0x88:
        case 0x8A:
            sprintf(name, "kT_MSGSubjectBCFinishWin%d", number);
            break;
        }
    } else if (isRecordOfKind(5, item)) {
        sprintf(name, "kT_MSGSubjectAggression%d", number);
    } else if (isRecordOfKind(4, item)) {
        sprintf(name, "kT_MSGSubjectForeshadow%d", number);
    } else if (isRecordOfKind(8, item)) {
        sprintf(name, "kT_MSGSubjectBeatThePeak%d", number);
    }
    if (mSubject) {
        mSubject->setUnicodeStringByID(GetHashValue32(name));
    }
}
#endif

INCLUDE_ASM("fe/messagecenter", setBody__18cOVState_ViewPopupi);
#ifdef SKIP_ASM
// Shows the message body for a message flagged 0 or 1.
void cOVState_ViewPopup::setBody(int item)
{
    tUnknownMessageRecord* rec = &gCareerMessageRecords[item];
    int flag = rec->Flag;
    if (flag < 2) {
        if (flag >= 0) {
            mMessageLine0->mAttr.mWrap = 1;
            mMessageLine0->setUnicodeStringByID(rec->BodyKey);
            mMessageLine0->setVisible(true);
        }
    }
}
#endif

INCLUDE_ASM("fe/messagecenter", onWidgetEvent__18cOVState_ViewPopupP8cUIThingUi);
#ifdef SKIP_ASM
void cOVState_ViewPopup::onWidgetEvent(cUIThing*, unsigned int event)
{
    switch (event) {
    case cUIState::kONOPTION: {
        tUnknownMessageRecord* rec = &gCareerMessageRecords[mItem];
        if (kCareerMessageCategories[rec->Category].Type == 4) {
            break;
        }
        remMessageByRecord(mItem);
    }
    // fall through
    case cUIState::kONNEXT:
        mpParentState->onPopupEvent(this, 0x14);
        break;
    case cUIState::kONPREV:
        mpParentState->onPopupEvent(this, 0x14);
        break;
    }
}
#endif

INCLUDE_ASM("fe/messagecenter", showNextMessage__18cOVState_ViewPopup);
#ifdef SKIP_ASM
// Moves on to the next message (the next FAQ message, or the next unread one), or closes the popup when there is none.
void cOVState_ViewPopup::showNextMessage()
{
    int item = mItem;
    tUnknownMessageRecord* rec = &gCareerMessageRecords[item];
    if (kCareerMessageCategories[rec->Category].Type == 4) {
        int next = getNextCategoryRecord(item);
        if (next == -1) {
            mpParentState->onPopupEvent(this, 0x14);
            return;
        }
        mItem = next;
        mRow = mRow + 1;
        updateMessage();
    } else if (getNumUnreadMessages() > 0) {
        int index;
        tUnknownMessageList* list = getMessageList();
        mItem = getFirstUnreadMessage(&index);
        list->ReadFlags |= 1 << index;
        mRow = getNumMessages() - index;
        updateMessage();
    } else {
        mpParentState->onPopupEvent(this, 0x14);
    }
}
#endif

INCLUDE_ASM("fe/messagecenter", onWidgetMenu__18cOVState_ViewPopupP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cOVState_ViewPopup::onWidgetMenu(cUIMenu*, unsigned int event, unsigned int)
{
    switch (event) {
    case cUIMenu::kONNEXT:
    case cUIMenu::kONPREVIOUS:
        return cUIThing::kDEFAULTSOUND;
    case cUIMenu::kONMISC:
        return cUIThing::kDONOTHING;
    case cUIMenu::kONOPTION: {
        tUnknownMessageRecord* rec = &gCareerMessageRecords[mItem];
        return kCareerMessageCategories[rec->Category].Type != 4;
    }
    }
    return cUIThing::kDODEFAULT;
}
#endif

INCLUDE_ASM("fe/messagecenter", getSeriesPosition__18cOVState_ViewPopupi);
#ifdef SKIP_ASM
// The position of a message within its numbered series (for the "kT_MSGSubject..." strings), or 0xFF when the
// message center is not shown.
unsigned char cOVState_ViewPopup::getSeriesPosition(int item)
{
    if (gMessageCenterSeriesMode == 0) {
        return 0xFF;
    }
    int number = getRecordPosition(item);
    int divisor = 1;
    tUnknownMessageRecord* rec = &gCareerMessageRecords[item];
    tUnknownMessageCategory* cat = &kCareerMessageCategories[rec->Category];
    switch (cat->Kind) {
    case 3:
        divisor = 10;
        number /= 2;
        break;
    case 5:
        divisor = 11;
        break;
    case 4:
        divisor = 10;
        break;
    case 8:
        divisor = 4;
        break;
    }
    return number % divisor;
}
#endif
