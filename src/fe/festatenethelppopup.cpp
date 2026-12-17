#include "common.h"
#include "fe/festatenethelppopup.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "bx/hashname.h"
#include "main/ssxapp.h"
#include "input/input.h"
#include "input/inputpad.h"
#include "ui/uistatestack.h"
#include "ui/uitext.h"
#include "ui/uiicon.h"
#include <stdio.h>
#include "fe/felocale.h"
#include "bx/memman.h"
#include "ustr.h"
#include "util/bxustr.h"

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A2040[] = "TopText";
char D_004A2048[] = "xselect";
char D_004A2050[] = "ps2l1";
char D_004A2058[] = "ps2r1";
char D_004A2060[] = "actrl";
char D_004A2068[] = "ps2sel";
char D_004A2070[] = "";
char D_004A2078[] = "";
char D_004A2080[] = "";
#endif

INCLUDE_ASM("fe/festatenethelppopup", __20cFEStateNetHelpPopupP9cUIEngineP8cUIState);
#ifdef SKIP_ASM
cFEStateNetHelpPopup::cFEStateNetHelpPopup(cUIEngine* engine, cUIState* parentState)
    : cUIState(engine, parentState)
{
    mHashName = 0x4C;
    miReleasedCount = 0;
    mbReferEventsToParent = 0;
    clear();
}
#endif

INCLUDE_ASM("fe/festatenethelppopup", onCreateScreen__20cFEStateNetHelpPopup);
#ifdef SKIP_ASM
void cFEStateNetHelpPopup::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("help_popup"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}
#endif

INCLUDE_ASM("fe/festatenethelppopup", handleEvent__20cFEStateNetHelpPopupiPv);
#ifdef SKIP_ASM
// Passes events on to the parent state when mbReferEventsToParent is set.
int cFEStateNetHelpPopup::handleEvent(int event, void* data)
{
    if (mbReferEventsToParent) {
        if (mpParentState) {
            return mpParentState->handleEvent(event, data);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/festatenethelppopup", onUpdate__20cFEStateNetHelpPopup);
#ifdef SKIP_ASM
// Closes the popup once no pad holds up any more.
void cFEStateNetHelpPopup::onUpdate()
{
    bool held = false;
    for (int i = 0; i < 2; i++) {
        cInput* input = SSXApp->getInput(i);
        if (input->isActive() && input->getValue(kIS_UIOptionHeld) != 0.0f) {
            held = true;
        }
    }
    if (!held) {
        getEngine()->getStateStack()->pop(1);
    }
}
#endif

INCLUDE_ASM("fe/festatenethelppopup", onInputBegin__20cFEStateNetHelpPopupP8cUIInput);
#ifdef SKIP_ASM
bool cFEStateNetHelpPopup::onInputBegin(cUIInput* input)
{
    return true;
}
#endif

INCLUDE_ASM("fe/festatenethelppopup", onWidgetCreate__20cFEStateNetHelpPopupP8cUIThing);
#ifdef SKIP_ASM
// Takes the popup's texts, button icons and option lines.
void cFEStateNetHelpPopup::onWidgetCreate(cUIThing* widget)
{
    unsigned int hash = widget->getHashName();
    if (hash == GetHashValue32("OnlineAccSetup")) {
        mpScreenName = static_cast<cUIText*>(widget);
        widget->setWrap(true);
    } else if (hash == GetHashValue32("TopText")) {
        mpDescription = static_cast<cUIText*>(widget);
        widget->setWrap(true);
    } else if (hash == GetHashValue32("BottomNote")) {
        mpBottom = static_cast<cUIText*>(widget);
        widget->setWrap(true);
    } else if (widget->getHashName() == GetHashValue32("xselect")) {
        mpObject[eHelpObjectType_X] = static_cast<cUIIcon*>(widget);
    } else if (widget->getHashName() == GetHashValue32("ps2triangle")) {
        mpObject[eHelpObjectType_Tri] = static_cast<cUIIcon*>(widget);
    } else if (widget->getHashName() == GetHashValue32("ps2circle")) {
        mpObject[eHelpObjectType_Circle] = static_cast<cUIIcon*>(widget);
    } else if (widget->getHashName() == GetHashValue32("updownarrows")) {
        mpObject[eHelpObjectType_VArrows] = static_cast<cUIIcon*>(widget);
    } else if (widget->getHashName() == GetHashValue32("leftrightarrows")) {
        mpObject[eHelpObjectType_HArrows] = static_cast<cUIIcon*>(widget);
    } else if (widget->getHashName() == GetHashValue32("ps2l1")) {
        mpObject[eHelpObjectType_L1] = static_cast<cUIIcon*>(widget);
    } else if (widget->getHashName() == GetHashValue32("ps2r1")) {
        mpObject[eHelpObjectType_R1] = static_cast<cUIIcon*>(widget);
    } else if (widget->getHashName() == GetHashValue32("actrl")) {
        mpObject[eHelpObjectType_Analog] = static_cast<cUIIcon*>(widget);
    } else if (widget->getHashName() == GetHashValue32("ps2sel")) {
        mpObject[eHelpObjectType_Sel] = static_cast<cUIIcon*>(widget);
    } else {
        char name[16];
        for (int i = 0; i < 7; i++) {
            sprintf(name, "TextOption%d", i);
            if (hash == GetHashValue32(name)) {
                mpOptions[i] = static_cast<cUIText*>(widget);
                break;
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenethelppopup", createAndSetDescriptionString__20cFEStateNetHelpPopup);
#ifdef SKIP_ASM
// Joins the (up to three) description strings into one buffer for the description text.
void cFEStateNetHelpPopup::createAndSetDescriptionString()
{
    unsigned short* strings[3];
    int numStrings = 0;
    int length = 0;
    unsigned short* description = 0;
    int i = 0;
    do {
        unsigned int hash = muiDescription[i];
        if (hash == 0) {
            break;
        }
        numStrings++;
        strings[i] = SSXApp->FELocale->getStringByHash(hash);
        length += USTR_length(strings[i]) + 1;
        i++;
    } while (i < 3);
    if (length > 0) {
        description = new ("cFEStateNetHelpPopup", 0x100, 0) unsigned short[length];
        description[0] = 0;
        for (int i = 0; i < numStrings; i++) {
            strcat(description, strings[i]);
        }
    }
    mpDescription->setUnicodeStringWrap(description);
    if (description) {
        delete[] description;
    }
}
#endif

extern const char D_004A1408[];

INCLUDE_ASM("fe/festatenethelppopup", onGainTransition__20cFEStateNetHelpPopupb);
#ifdef SKIP_ASM
// On the first gain, fills in the screen name, description and bottom text, then shows one option line per
// option with its button picture beside it.
bool cFEStateNetHelpPopup::onGainTransition(bool firstTime)
{
    if (firstTime) {
        if (muiScreenName != 0) {
            mpScreenName->setUnicodeStringByID(muiScreenName);
        } else {
            mpScreenName->setAsciiString(D_004A1408);
        }
        if (muiDescription[0] != 0) {
            createAndSetDescriptionString();
        } else {
            mpDescription->setAsciiString(D_004A1408);
        }
        if (muiBottomText != 0) {
            mpBottom->setUnicodeStringByID(muiBottomText);
        } else {
            mpBottom->setAsciiString(D_004A1408);
        }
        for (int i = 0; i < 9; i++) {
            mpObject[i]->setVisible(false);
        }
        for (int i = 0; i < 7; i++) {
            if (i < miNumOptions) {
                mpOptions[i]->setVisible(true);
                mpObject[meObject[i]]->setVisible(true);
                t3Vector pos;
                mpObject[meObject[i]]->getPosition(pos);
                pos.Vector.Y += i * 22.0f;
                mpObject[meObject[i]]->setPosition(pos);
                if (muiOptions[i] != 0) {
                    mpOptions[i]->setUnicodeStringByID(muiOptions[i]);
                } else {
                    mpOptions[i]->setAsciiString(D_004A1408);
                }
            } else {
                mpOptions[i]->setVisible(false);
            }
        }
    }
    return true;
}
#endif

INCLUDE_ASM("fe/festatenethelppopup", onWidgetEvent__20cFEStateNetHelpPopupP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateNetHelpPopup::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (event == cUIState::kONPREV) {
        getEngine()->getStateStack()->pop(1);
    }
}
#endif

INCLUDE_ASM("fe/festatenethelppopup", clear__20cFEStateNetHelpPopup);
#ifdef SKIP_ASM
void cFEStateNetHelpPopup::clear()
{
    miNumOptions = 0;
    muiScreenName = 0;
    for (int i = 2; i >= 0; i--) {
        muiDescription[i] = 0;
    }
    muiBottomText = 0;
    for (int i = 0; i < 7; i++) {
        muiOptions[i] = 0;
        meObject[i] = eHelpObjectType_Invalid;
    }
}
#endif

INCLUDE_ASM("fe/festatenethelppopup", setOption__20cFEStateNetHelpPopupiUii);
#ifdef SKIP_ASM
void cFEStateNetHelpPopup::setOption(int index, unsigned int stringID, int object)
{
    muiOptions[index] = stringID;
    meObject[index] = object;
}
#endif

INCLUDE_ASM("fe/festatenethelppopup", setNumHelpOptions__20cFEStateNetHelpPopupi);
#ifdef SKIP_ASM
void cFEStateNetHelpPopup::setNumHelpOptions(int numOptions)
{
    miNumOptions = numOptions;
}
#endif

INCLUDE_ASM("fe/festatenethelppopup", setDescription__20cFEStateNetHelpPopupiUi);
#ifdef SKIP_ASM
void cFEStateNetHelpPopup::setDescription(int index, unsigned int stringID)
{
    muiDescription[index] = stringID;
}
#endif

INCLUDE_RODATA("fe/festatenethelppopup", D_004679A0);

INCLUDE_RODATA("fe/festatenethelppopup", D_004679B0);

INCLUDE_RODATA("fe/festatenethelppopup", D_004679C0);

INCLUDE_RODATA("fe/festatenethelppopup", D_004679D0);

INCLUDE_RODATA("fe/festatenethelppopup", D_004679E0);

INCLUDE_RODATA("fe/festatenethelppopup", D_004679F0);

INCLUDE_RODATA("fe/festatenethelppopup", D_00467A00);

INCLUDE_RODATA("fe/festatenethelppopup", D_00467A10);

INCLUDE_ASM("fe/festatenethelppopup", func_001DA540__FPCce);
#ifdef SKIP_ASM
// A variadic stub (retail has its debug printing compiled out) that returns its format string.
const char* func_001DA540(const char* format, ...)
{
    return format;
}
#endif

INCLUDE_ASM("fe/festatenethelppopup", func_001DA580);
#ifdef SKIP_ASM
// Another linkonce copy of the STL instance lexicographical_compare__H2ZPCcZPCc_X01X01X11X11_b (named at 0x002126C0); config/copy_names.txt
// gives the compiled symbol this copy's retail name.
template <class InputIterator1, class InputIterator2>
bool lexicographical_compare(InputIterator1 first1, InputIterator1 last1, InputIterator2 first2, InputIterator2 last2)
{
    for (; first1 != last1 && first2 != last2; ++first1, ++first2) {
        if (*first1 < *first2) {
            return true;
        }
        if (*first2 < *first1) {
            return false;
        }
    }
    return first1 == last1 && first2 != last2;
}

template bool lexicographical_compare(const char* first1, const char* last1, const char* first2, const char* last2);
#endif

INCLUDE_ASM("fe/festatenethelppopup", func_001DA5E8);
#ifdef SKIP_ASM
// Another linkonce copy of the STL instance __lexicographical_compare_3way__H2ZPCcZPCc_X01X01X11X11_i (named at 0x00212728); config/copy_names.txt
// gives the compiled symbol this copy's retail name.
template <class InputIterator1, class InputIterator2>
int __lexicographical_compare_3way(InputIterator1 first1, InputIterator1 last1, InputIterator2 first2,
                                   InputIterator2 last2)
{
    while (first1 != last1 && first2 != last2) {
        if (*first1 < *first2)
            return -1;
        if (*first2 < *first1)
            return 1;
        first1++;
        first2++;
    }
    if (first2 == last2)
        return first1 != last1;
    return -1;
}

template int __lexicographical_compare_3way(const char* first1, const char* last1, const char* first2,
                                            const char* last2);
#endif
