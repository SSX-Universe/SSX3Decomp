#include "common.h"
#include "fe/messagecenter.h"
#include "main/game.h"
#include "be/beintnewrace.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "bx/hashname.h"
#include "be/be.h"
#include "be/beintplayer.h"
#include "bx/bxutil.h"
#include "ui/uistatestack.h"
#include "main/ssxapp.h"

INCLUDE_ASM("fe/messagecenter", func_001E2BB8__Fib);
#ifdef SKIP_ASM
// The number of message slots in the categories of one type: a category counts all its records when `flag` is set
// or when it has a folder and the first rider has already been posted that category's message, else one.
int func_001E2BB8(int type, bool flag)
{
    int total = 0;
    for (int i = 0; i < 61; i++) {
        if (D_00441630[i].Type == type) {
            if (flag || (D_00441630[i].Folder != 0 && func_001E3A30(i))) {
                total += D_00441630[i].Count;
            } else {
                total++;
            }
        }
    }
    return total;
}
#endif

INCLUDE_ASM("fe/messagecenter", func_001E2C60__Fi);
#ifdef SKIP_ASM
// The number of records in a category.
int func_001E2C60(int category)
{
    return D_00441630[category].Count;
}
#endif

INCLUDE_ASM("fe/messagecenter", func_001E2C80__Fiib);
#ifdef SKIP_ASM
// The record at a slot of the categories of one type (see func_001E2BB8 for how the slots are counted), or -1.
int func_001E2C80(int type, int index, bool flag)
{
    int slot = 0;
    int result = -1;
    for (int i = 0; i < 61; i++) {
        if (D_00441630[i].Type == type) {
            int n;
            if (!flag || D_00441630[i].Folder == 0 || func_001E3A30(i)) {
                n = D_00441630[i].Count;
            } else {
                n = 1;
            }
            n += slot;
            if (index < n) {
                result = D_00441630[i].FirstItem + (index - slot);
                break;
            }
            slot = n;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("fe/messagecenter", func_001E2D58__Fii);
#ifdef SKIP_ASM
// Whether a record's category is of the given kind.
bool func_001E2D58(int kind, int item)
{
    const tUnknownMessageRecord* r = &D_004C6C08[item];
    const tUnknownMessageCategory* c = &D_00441630[r->Category];
    return c->Kind == kind;
}
#endif

INCLUDE_ASM("fe/messagecenter", func_001E2D98__Fii);
#ifdef SKIP_ASM
// Whether a category is of the given kind.
bool func_001E2D98(int kind, int category)
{
    const tUnknownMessageCategory* c = &D_00441630[category];
    return c->Kind == kind;
}
#endif

INCLUDE_ASM("fe/messagecenter", func_001E2DC0__Fi);
#ifdef SKIP_ASM
// The position of a record among the records of all the categories of its kind, or -1.
int func_001E2DC0(int item)
{
    int pos = 0;
    int j = 0;
    const tUnknownMessageRecord* rec = &D_004C6C08[item];
    const tUnknownMessageCategory* cat = &D_00441630[rec->Category];
    while (j <= item) {
        const tUnknownMessageRecord* r = &D_004C6C08[j];
        const tUnknownMessageCategory* c = &D_00441630[r->Category];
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

INCLUDE_ASM("fe/messagecenter", func_001E2E80__Fii);
#ifdef SKIP_ASM
// The nth record of a category.
int func_001E2E80(int category, int n)
{
    return D_00441630[category].FirstItem + n;
}
#endif

INCLUDE_ASM("fe/messagecenter", func_001E2EA0__Fi);
#ifdef SKIP_ASM
// The key of the text that names a message's sender: 0..9 the riders, 10 the game title (FAQs), 11 the DJ
// (mountain notices), 12 the FAQ folder.
unsigned int func_001E2EA0(int sender)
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

INCLUDE_ASM("fe/messagecenter", func_001E2FE0__FiUc);
#ifdef SKIP_ASM
// Posts a message (a full inbox drops its oldest one first) and tells the HUD.
void func_001E2FE0(int item, unsigned char variant)
{
    tUnknownMessageList* list = func_001E39F8();
    if (list->Count == 25) {
        func_001E31B8(0);
    }
    if (D_004C6C08[item].Flag == 1) {
        variant = func_001E3100(item);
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

INCLUDE_ASM("fe/messagecenter", func_001E3100__Fi);
#ifdef SKIP_ASM
// The variant of a message whose record has the flag 1: a random number that depends on the kind of its category
// (0xFF when the kind has none).
unsigned char func_001E3100(int item)
{
    unsigned char variant = 0xFF;
    if (func_001E2D58(3, item)) {
        variant = BXrand() % 10;
    } else if (func_001E2D58(5, item)) {
        variant = BXrand() % 11;
    } else if (func_001E2D58(8, item)) {
        variant = BXrand() & 3;
    } else if (func_001E2D58(4, item)) {
        variant = BXrand() % 10;
    }
    return variant;
}
#endif

INCLUDE_ASM("fe/messagecenter", func_001E31B8__Fi);
#ifdef SKIP_ASM
// Removes a message from the first rider's list, shifting the later ones (and their read flags) down.
void func_001E31B8(int index)
{
    tUnknownMessageList* list = func_001E39F8();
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

INCLUDE_ASM("fe/messagecenter", func_001E3268__Fi);
#ifdef SKIP_ASM
// Removes the first message with the given record from the list.
void func_001E3268(int item)
{
    tUnknownMessageList* list = func_001E39F8();
    for (int i = 0; i < list->Count; i++) {
        if (item == list->Entries[i].Item) {
            func_001E31B8(i);
            break;
        }
    }
}
#endif

INCLUDE_ASM("fe/messagecenter", func_001E32C8__Fi);
#ifdef SKIP_ASM
// Removes every message whose record is in the given category from the list.
void func_001E32C8(int category)
{
    tUnknownMessageList* list = func_001E39F8();
    int j = 0;
    for (int i = 0; i < list->Count; i++) {
        const tUnknownMessageRecord* rec = &D_004C6C08[list->Entries[j].Item];
        if (category == rec->Category) {
            func_001E31B8(j);
        } else {
            j++;
        }
    }
}
#endif

INCLUDE_ASM("fe/messagecenter", func_001E3388__Fi);
#ifdef SKIP_ASM
// The index in the list of the first message with the given record, or -1.
int func_001E3388(int item)
{
    tUnknownMessageList* list = func_001E39F8();
    for (int i = 0; i < list->Count; i++) {
        if (item == list->Entries[i].Item) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/messagecenter", func_001E33E8__Fv);
#ifdef SKIP_ASM
// The number of messages in the list.
int func_001E33E8()
{
    return func_001E39F8()->Count;
}
#endif

INCLUDE_ASM("fe/messagecenter", func_001E3408__Fv);
#ifdef SKIP_ASM
int func_001E3408()
{
    tUnknownMessageList* list = func_001E39F8();
    int unread = 0;
    for (int i = 0; i < list->Count; i++) {
        if (!(list->ReadFlags & (1 << i))) {
            unread++;
        }
    }
    return unread;
}
#endif

INCLUDE_ASM("fe/messagecenter", func_001E3460__FPi);
#ifdef SKIP_ASM
// The first unread message in the list: stores its index and returns its record, or -1.
int func_001E3460(int* index)
{
    tUnknownMessageList* list = func_001E39F8();
    for (int i = 0; i < list->Count; i++) {
        if (!(list->ReadFlags & (1 << i))) {
            *index = i;
            return func_001E3620(i);
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/messagecenter", func_001E34D8__Fi);

INCLUDE_ASM("fe/messagecenter", func_001E3510__FUiUi);
#ifdef SKIP_ASM
// The message itself isn't stored here: on the world circuit, the first rider's new-message flag is raised and the
// pending network error code is cleared.
void func_001E3510(unsigned int titleId, unsigned int msgId)
{
    if (static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace))->getGamePath() == kGAMEPATH_WORLDCIRCUIT) {
        D_004A20CC = 0;
        static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))->func_001475C0(0, true);
    }
}
#endif

INCLUDE_ASM("fe/messagecenter", func_001E3570);

INCLUDE_ASM("fe/messagecenter", func_001E35F0__Fi);
#ifdef SKIP_ASM
// A message of the list.
tUnknownMessageEntry* func_001E35F0(int index)
{
    return &func_001E39F8()->Entries[index];
}
#endif

INCLUDE_ASM("fe/messagecenter", func_001E3620__Fi);
#ifdef SKIP_ASM
// The record of a message of the list.
int func_001E3620(int index)
{
    return func_001E39F8()->Entries[index].Item;
}
#endif

INCLUDE_ASM("fe/messagecenter", func_001E3650__Fi);
#ifdef SKIP_ASM
// The variant of a message of the list.
unsigned char func_001E3650(int index)
{
    return func_001E39F8()->Entries[index].Variant;
}
#endif

INCLUDE_ASM("fe/messagecenter", func_001E3680);

INCLUDE_ASM("fe/messagecenter", func_001E3760__Fii);

INCLUDE_ASM("fe/messagecenter", func_001E38B8__Fi);

INCLUDE_ASM("fe/messagecenter", func_001E39F8__Fv);
#ifdef SKIP_ASM
tUnknownMessageList* func_001E39F8()
{
    return static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))->func_00147908(0);
}
#endif

INCLUDE_ASM("fe/messagecenter", func_001E3A30__Fi);
#ifdef SKIP_ASM
bool func_001E3A30(int flag)
{
    return static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))->func_00147980(0, flag) != 0;
}
#endif

INCLUDE_ASM("fe/messagecenter", func_001E3A78__Fib);
#ifdef SKIP_ASM
void func_001E3A78(int flag, bool value)
{
    static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))->func_00147A30(0, flag, value);
}
#endif

INCLUDE_ASM("fe/messagecenter", func_001E3AC8);

INCLUDE_ASM("fe/messagecenter", func_001E3C00);

INCLUDE_ASM("fe/messagecenter", onCreateScreen__22cOVState_MESSAGECENTER);

INCLUDE_ASM("fe/messagecenter", onDestroyScreen__22cOVState_MESSAGECENTER);

INCLUDE_ASM("fe/messagecenter", onWidgetCreate__22cOVState_MESSAGECENTERP8cUIThing);

INCLUDE_ASM("fe/messagecenter", onGainFocus__22cOVState_MESSAGECENTERP8cUIState);

INCLUDE_ASM("fe/messagecenter", onWidgetEvent__22cOVState_MESSAGECENTERP8cUIThingUi);

INCLUDE_ASM("fe/messagecenter", func_001E4458);

INCLUDE_ASM("fe/messagecenter", onWidgetMenu__22cOVState_MESSAGECENTERP7cUIMenuUiUi);

INCLUDE_ASM("fe/messagecenter", onPopupEvent__22cOVState_MESSAGECENTERP8cUIStateUi);

INCLUDE_ASM("fe/messagecenter", func_001E4658);

INCLUDE_ASM("fe/messagecenter", func_001E4758);

INCLUDE_ASM("fe/messagecenter", func_001E4840);

INCLUDE_ASM("fe/messagecenter", func_001E4878);

INCLUDE_ASM("fe/messagecenter", func_001E48B0);

INCLUDE_ASM("fe/messagecenter", func_001E4B80);

INCLUDE_ASM("fe/messagecenter", func_001E4C78);

INCLUDE_ASM("fe/messagecenter", func_001E4F70);

INCLUDE_ASM("fe/messagecenter", func_001E50C8);

INCLUDE_ASM("fe/messagecenter", func_001E5148);

INCLUDE_ASM("fe/messagecenter", func_001E51D0);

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

INCLUDE_ASM("fe/messagecenter", onWidgetCreate__18cOVState_ViewPopupP8cUIThing);

INCLUDE_ASM("fe/messagecenter", func_001E5428);

INCLUDE_ASM("fe/messagecenter", func_001E55D0);

INCLUDE_ASM("fe/messagecenter", func_001E5638);

INCLUDE_ASM("fe/messagecenter", func_001E5780);

INCLUDE_ASM("fe/messagecenter", onWidgetEvent__18cOVState_ViewPopupP8cUIThingUi);

INCLUDE_ASM("fe/messagecenter", func_001E58E0);

INCLUDE_ASM("fe/messagecenter", onWidgetMenu__18cOVState_ViewPopupP7cUIMenuUiUi);

INCLUDE_ASM("fe/messagecenter", func_001E5AA0);
