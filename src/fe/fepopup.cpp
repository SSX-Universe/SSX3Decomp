#include "common.h"
#include "render/font.h"
#include "realmem.h"
#include "ui/uithing.h"
#include "ui/uitext.h"
#include "ui/uigroup.h"
#include "fe/fepopup.h"
#include "fe/fefullkeyboard.h"
#include "ui/uistatestack.h"
#include "bx/hashname.h"
#include "ui/uiscreen.h"
#include "ui/uiengine.h"
#include "fe/fecustom.h"
#include "bx/memman.h"
#include "util/bxustr.h"
#include "main/ssxapp.h"
#include "fe/felocale.h"
#include "fe/festatecharequip.h"
#include <stdio.h>
#include <string.h>
#include "ustr.h"
#include "fe/festatenetmainmenu.h"
#include "online/lobbyman.h"
#include "fe/fereal.h"
#include "ui/uithread.h"
#include "ui/uimenu.h"
#include "util/menu.h"
#include "be/beintoption.h"
#include "ui/uilistbox.h"
#include "be/beintnewrace.h"
#include "be/beintnetwork.h"
#include "ui/uisound.h"
#include "ui/uipair.h"
#include "ui/uitextscroll.h"
#include "be/berules.h"
#include "be/beintoption.h"
#include "be/be.h"
#include "fe/festatenethelppopup.h"
#include "fe/festatenetconfig.h"
#include "fe/festatenetcreate.h"
#include "fe/festateoptions.h"
#include "fe/festatemainmenu.h"
#include "bx/bxstring.h"
#include "ui/uiinput.h"

// "Start", in retail small data (shared, so not a literal here).
extern char D_004A1C48[];
// "...", in retail small data (shared, so not a literal here).
extern const char D_004A1BD0[];
// UI object names in retail small data.
extern char D_004A1C60[]; // "whitefg"
extern char D_004A1C68[]; // "redbg"
extern char D_004A1C70[]; // "Shadow"
extern char D_004A1C78[]; // "buttons"
extern char D_004A1C50[];
extern char D_004A1C58[];
extern const char D_004A15E0[];
// Front-end colours set up by the static initialiser around 0x001DBC98.
extern tARGB gPopupWhite;
extern tARGB gPopupBlack;
extern tARGB gPopupBlue;

// '\\': two in a row are a line break in popup text.
char D_004A1C38 = '\\';
#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A1C40[] = "popup";
char D_004A1C48[] = "Start";
char D_004A1C50[] = "ngca";
char D_004A1C58[] = "xba";
char D_004A1C60[] = "whitefg";
char D_004A1C68[] = "redbg";
char D_004A1C70[] = "Shadow";
char D_004A1C78[] = "buttons";
#endif

INCLUDE_ASM("fe/fepopup", __10cPopupInfo);
#ifdef SKIP_ASM
cPopupInfo::cPopupInfo()
{
    clear();
}
#endif

INCLUDE_ASM("fe/fepopup", clear__10cPopupInfo);
#ifdef SKIP_ASM
void cPopupInfo::clear()
{
    memset(&mtMessage, 0, sizeof(tPopupElement));
    memset(&mtTitle, 0, sizeof(tPopupElement));
    memset(&mtEntryBoxTitle, 0, sizeof(tPopupElement));
    memset(&mtEntryBoxInitial, 0, sizeof(tPopupElement));
    for (int i = 0; i < 5; i++) {
        memset(&mtOptionNames[i], 0, sizeof(tPopupElement));
        memset(&mtConfirmation[i], 0, sizeof(tConfirmElement));
    }
    memset(&mtPostPending, 0, sizeof(tPopupElement));
    mbPassUpdate = false;
    mbReceivePrev = true;
    mbCenterText = true;
    miMiscData = 0;
    mbCenterOptions = false;
    mfMinSize = 0.0f;
    meType = ePopupType_NoButton;
    miLayerOffset = 0;
    mvOffset = t3Vector::Zero;
    miDefaultOption = -1;
    meBackgroundType = ePopupBackground_Online;
    mbDeferEventsFlag = false;
}
#endif

INCLUDE_ASM("fe/fepopup", _$_10cPopupInfo);
#ifdef SKIP_ASM
cPopupInfo::~cPopupInfo()
{
}
#endif

INCLUDE_ASM("fe/fepopup", setPopupOptionNames__10cPopupInfoiPCc);
#ifdef SKIP_ASM
void cPopupInfo::setPopupOptionNames(int iEntryNum, const char* pustrOptionNames)
{
    mtOptionNames[iEntryNum].Data = reinterpret_cast<int>(pustrOptionNames);
    mtOptionNames[iEntryNum].eType = ePopupStringType_Ascii;
}
#endif

INCLUDE_ASM("fe/fepopup", setPopupOptionNames__10cPopupInfoiPCUs);
#ifdef SKIP_ASM
void cPopupInfo::setPopupOptionNames(int iEntryNum, const unsigned short* pustrOptionNames)
{
    mtOptionNames[iEntryNum].Data = reinterpret_cast<int>(pustrOptionNames);
    mtOptionNames[iEntryNum].eType = ePopupStringType_Unicode;
}
#endif

INCLUDE_ASM("fe/fepopup", setPopupOptionNames__10cPopupInfoiUi);
#ifdef SKIP_ASM
void cPopupInfo::setPopupOptionNames(int index, unsigned int stringID)
{
    mtOptionNames[index].Data = stringID;
    mtOptionNames[index].eType = ePopupStringType_ID;
}
#endif

INCLUDE_ASM("fe/fepopup", setPopupOptionNames__10cPopupInfoiPC13tPopupElement);
#ifdef SKIP_ASM
void cPopupInfo::setPopupOptionNames(int index, const tPopupElement* element)
{
    mtOptionNames[index] = *element;
}
#endif

INCLUDE_ASM("fe/fepopup", getPopupOptionNames__10cPopupInfoi);
#ifdef SKIP_ASM
tPopupElement* cPopupInfo::getPopupOptionNames(int iEntryNum)
{
    return &mtOptionNames[iEntryNum];
}
#endif

INCLUDE_ASM("fe/fepopup", setPopupConfirmation__10cPopupInfoiPCci);
#ifdef SKIP_ASM
void cPopupInfo::setPopupConfirmation(int index, const char* message, int defaultOption)
{
    mtConfirmation[index].Data = reinterpret_cast<int>(message);
    mtConfirmation[index].eType = ePopupStringType_Ascii;
    mtConfirmation[index].iDefaultOption = defaultOption;
}
#endif

INCLUDE_ASM("fe/fepopup", setPopupConfirmation__10cPopupInfoiPCUsi);
#ifdef SKIP_ASM
void cPopupInfo::setPopupConfirmation(int index, const unsigned short* message, int defaultOption)
{
    mtConfirmation[index].Data = reinterpret_cast<int>(message);
    mtConfirmation[index].eType = ePopupStringType_Unicode;
    mtConfirmation[index].iDefaultOption = defaultOption;
}
#endif

INCLUDE_ASM("fe/fepopup", clearPopupConfirmation__10cPopupInfoi);
#ifdef SKIP_ASM
void cPopupInfo::clearPopupConfirmation(int index)
{
    mtConfirmation[index].eType = ePopupStringType_Invalid;
}
#endif

INCLUDE_ASM("fe/fepopup", setPopupConfirmation__10cPopupInfoiUii);
#ifdef SKIP_ASM
void cPopupInfo::setPopupConfirmation(int index, unsigned int stringID, int defaultOption)
{
    mtConfirmation[index].Data = stringID;
    mtConfirmation[index].eType = ePopupStringType_ID;
    mtConfirmation[index].iDefaultOption = defaultOption;
}
#endif

INCLUDE_ASM("fe/fepopup", setPopupConfirmation__10cPopupInfoiPC15tConfirmElement);
#ifdef SKIP_ASM
void cPopupInfo::setPopupConfirmation(int index, const tConfirmElement* element)
{
    mtConfirmation[index] = *element;
}
#endif

INCLUDE_ASM("fe/fepopup", getPopupConfirmation__10cPopupInfoi);
#ifdef SKIP_ASM
tConfirmElement* cPopupInfo::getPopupConfirmation(int iEntryNum)
{
    return &mtConfirmation[iEntryNum];
}
#endif

INCLUDE_ASM("fe/fepopup", __12cScreenPopupP9cUIEngineP8cUIState);
#ifdef SKIP_ASM
cScreenPopup::cScreenPopup(cUIEngine* pEngine, cUIState* pParentState) : cUIState(pEngine, pParentState)
{
    mpKeyboard = 0;
    mbShowing = false;
    mbFirstGainTran = false;
    meType = ePopupType_NoButton;
    mbPassUpdate = false;
    miDefaultOption = -1;
    miLayerOffset = 0;
    for (int i = 0; i < 5; i++) {
        memset(&mtConfirmation[i], 0, sizeof(tConfirmElement));
    }
    mbReceivePrev = true;
    mpBackGroundWhite = 0;
    mpBackGroundRed = 0;
    mpMenu = 0;
    mpButtonGroup = 0;
    mpMessageText = 0;
    mpPostText = 0;
    mpTitleText = 0;
    mpEntryText = 0;
    mpTextBoxPair = 0;
    mpStaticBox = 0;
    mpEnterBoxBackground = 0;
    mpBackGroundGreyFade = 0;
    mpBackGroundLarge = 0;
    mpBackGroundLargeOutline = 0;
    mpBackGroundSmall = 0;
    mpBackGroundSmallOutline = 0;
    mpBackGroundShadow = 0;
    mpBackGroundBlack = 0;
    for (int j = 0; j < 5; j++) {
        mpOptions[j] = 0;
    }
    meBackgroundType = ePopupBackground_Online;
    mvCurrentScale = t3Vector(1.0f, 1.0f, 1.0f);
    mbCenterOptions = false;
    mbCenterText = false;
    mtHighlightedColor = gPopupWhite;
    mtUnhighlightColor = gPopupBlack;
    miMaxCharacters = 0x3F;
}
#endif

INCLUDE_ASM("fe/fepopup", _$_12cScreenPopup);
#ifdef SKIP_ASM
cScreenPopup::~cScreenPopup()
{
}
#endif

INCLUDE_ASM("fe/fepopup", onCreateScreen__12cScreenPopup);
#ifdef SKIP_ASM
void cScreenPopup::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("popup"), 0);
    if (mpScreen) {
        mbShowing = true;
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}
#endif

INCLUDE_ASM("fe/fepopup", onDestroyScreen__12cScreenPopup);
#ifdef SKIP_ASM
void cScreenPopup::onDestroyScreen()
{
    mbShowing = false;
    cUIState::onDestroyScreen();
}
#endif

INCLUDE_ASM("fe/fepopup", onGainFocus__12cScreenPopupP8cUIState);
#ifdef SKIP_ASM
// Shows the text and puts the focus back on the default button.
void cScreenPopup::onGainFocus(cUIState* pPrevState)
{
    if (mpMenu) {
        SetTextObjectsAlpha(1.0f);
        mpMenu->setStatic(false);
        setPrivateDefaultOption(mpMenu, miDefaultOption, meType);
        mpMenu->setFocus(true);
        onWidgetMenu(mpMenu, cUIMenu::kSCROLLCHANGE, 0);
    }
}
#endif

INCLUDE_ASM("fe/fepopup", onGainTransition__12cScreenPopupb);
#ifdef SKIP_ASM
// Runs the opening transition. The first call lays the popup out at a fifth of its size; a blue background then
// grows to mvCurrentScale over miStartFrame frames (the screen's "Start" label, else 25). Returns true when done.
bool cScreenPopup::onGainTransition(bool bFirstTime)
{
    if (bFirstTime) {
        t3Vector start;
        start.Vector.X = 0.2f;
        start.Vector.Y = 0.2f;
        start.Vector.Z = 1.0f;
        mbFirstGainTran = true;
        initScreenPopup(&info);
        scaleBackground(start);
        if (meBackgroundType == ePopupBackground_Blue) {
            SetTextObjectsAlpha(0.0f);
        }
        unsigned short frame = mpScreen->getFrameByLabel(GetHashValue32(D_004A1C48));
        if (frame != 0xFFFF) {
            miStartFrame = frame;
        } else {
            miStartFrame = 25;
        }
        if (miStartFrame == 1) {
            miStartFrame = 2;
        }
        miGainTransistionCount = 1;
        mvAnimateIncrement.Vector.X = (mvCurrentScale.Vector.X - 0.2f) / (float)(miStartFrame - 1);
        mvAnimateIncrement.Vector.Y = (mvCurrentScale.Vector.Y - 0.2f) / (float)(miStartFrame - 1);
    }
    if (meBackgroundType == ePopupBackground_Blue) {
        float step = (float)miGainTransistionCount;
        t3Vector pos;
        mpBackGroundSmall->getPosition(pos);
        t3Vector scale;
        scale.Vector.X = step * mvAnimateIncrement.Vector.X + 0.2f;
        scale.Vector.Y = step * mvAnimateIncrement.Vector.Y + 0.2f;
        scaleBackground(scale);
        if (miGainTransistionCount < miStartFrame) {
            miGainTransistionCount++;
            return false;
        }
    } else {
        scaleBackground(mvCurrentScale);
    }
    return true;
}
#endif

INCLUDE_ASM("fe/fepopup", onLoseTransition__12cScreenPopup);
#ifdef SKIP_ASM
bool cScreenPopup::onLoseTransition()
{
    return true;
}
#endif

INCLUDE_ASM("fe/fepopup", redrawPopup__12cScreenPopup);
#ifdef SKIP_ASM
// Lays the popup out again from its info.
void cScreenPopup::redrawPopup()
{
    if (mbFirstGainTran) {
        restoreElements();
        initScreenPopup(&info);
        scaleBackground(mvCurrentScale);
        onGainFocus(0);
    }
}
#endif

INCLUDE_ASM("fe/fepopup", SetTextObjectsVisibility__12cScreenPopupb);
#ifdef SKIP_ASM
// Shows or hides the button prompts, message, post, title and text box widgets.
void cScreenPopup::SetTextObjectsVisibility(bool visible)
{
    if (mpButtonGroup) {
        mpButtonGroup->setVisible(visible);
    }
    if (mpMessageText) {
        mpMessageText->setVisible(visible);
    }
    if (mpPostText) {
        mpPostText->setVisible(visible);
    }
    if (mpTitleText) {
        mpTitleText->setVisible(visible);
    }
    if (mpTextBoxPair) {
        mpTextBoxPair->setVisible(visible);
    }
}
#endif

INCLUDE_ASM("fe/fepopup", SetTextObjectsAlpha__12cScreenPopupf);
#ifdef SKIP_ASM
// Fades every text, the button prompts and the options.
void cScreenPopup::SetTextObjectsAlpha(float fAlpha)
{
    if (mpButtonGroup) {
        tARGB colour = mpButtonGroup->mColour;
        colour.A = fAlpha;
        mpButtonGroup->setColour(colour);
    }
    if (mpMessageText) {
        tARGB colour = mpMessageText->mColour;
        colour.A = fAlpha;
        mpMessageText->setColour(colour);
    }
    if (mpPostText) {
        tARGB colour = mpPostText->mColour;
        colour.A = fAlpha;
        mpPostText->setColour(colour);
    }
    if (mpTitleText) {
        tARGB colour = mpTitleText->mColour;
        colour.A = fAlpha;
        mpTitleText->setColour(colour);
    }
    if (mpTextBoxPair) {
        tARGB colour = mpTextBoxPair->mColour;
        colour.A = fAlpha;
        mpTextBoxPair->setColour(colour);
    }
    cUIThing* back = mpScreen->getObjectByHashName(GetHashValue32("ngca"));
    if (back) {
        tARGB colour = back->mColour;
        colour.A = fAlpha;
        back->setColour(colour);
    }
    cUIThing* cross = mpScreen->getObjectByHashName(GetHashValue32("xba"));
    if (cross) {
        tARGB colour = cross->mColour;
        colour.A = fAlpha;
        cross->setColour(colour);
    }
    cUIThing* confirm = mpScreen->getObjectByHashName(GetHashValue32("ps2x"));
    if (confirm) {
        tARGB colour = confirm->mColour;
        colour.A = fAlpha;
        confirm->setColour(colour);
    }
    for (int i = 0; i < 5; i++) {
        if (mpOptions[i]) {
            tARGB colour = mpOptions[i]->mColour;
            colour.A = fAlpha;
            mpOptions[i]->setColour(colour);
        }
    }
}
#endif

INCLUDE_ASM("fe/fepopup", FillObjectPointers__12cScreenPopup);
#ifdef SKIP_ASM
void cScreenPopup::FillObjectPointers()
{
    cUIThing* white = mpScreen->getObjectByHashName(GetHashValue32(D_004A1C60));
    if (white) {
        white->getPosition(mvPosBackWhite);
        white->getSize(mvSizeBackWhite);
        mpBackGroundWhite = white;
    }
    cUIThing* red = mpScreen->getObjectByHashName(GetHashValue32(D_004A1C68));
    if (red) {
        red->getPosition(mvPosBackRed);
        mpBackGroundRed = red;
    }
    cUIThing* grey = mpScreen->getObjectByHashName(GetHashValue32("grey background"));
    if (grey) {
        mpBackGroundGreyFade = grey;
    }
    cUIThing* largeOutline = mpScreen->getObjectByHashName(GetHashValue32("Big outline"));
    if (largeOutline) {
        largeOutline->getPosition(mvPosBackLargeOutline);
        mpBackGroundLargeOutline = largeOutline;
    }
    cUIThing* large = mpScreen->getObjectByHashName(GetHashValue32("Big shape"));
    if (large) {
        large->getPosition(mvPosBackLarge);
        mpBackGroundLarge = large;
    }
    cUIThing* smallOutline = mpScreen->getObjectByHashName(GetHashValue32("Small outline"));
    if (smallOutline) {
        smallOutline->getPosition(mvPosBackSmallOutline);
        mpBackGroundSmallOutline = smallOutline;
    }
    cUIThing* smallShape = mpScreen->getObjectByHashName(GetHashValue32("Small shape"));
    if (smallShape) {
        smallShape->getPosition(mvPosBackSmall);
        smallShape->getSize(mvSizeBackSmall);
        mpBackGroundSmall = smallShape;
    }
    cUIThing* shadow = mpScreen->getObjectByHashName(GetHashValue32(D_004A1C70));
    if (shadow) {
        shadow->getPosition(mvPosBackShadow);
        mpBackGroundShadow = shadow;
    }
    cUIThing* black = mpScreen->getObjectByHashName(GetHashValue32("black bg"));
    if (black) {
        mpBackGroundBlack = black;
    }
    cUIThing* menu = mpScreen->getObjectByHashName(GetHashValue32("Menu0000"));
    if (menu) {
        menu->getPosition(mvPosMenu);
        mpMenu = static_cast<cUIMenu*>(menu);
    }
    cUIThing* buttons = mpScreen->getObjectByHashName(GetHashValue32(D_004A1C78));
    if (buttons) {
        buttons->getPosition(mvPosButtons);
        mpButtonGroup = static_cast<cUIGroup*>(buttons);
    }
    cUIThing* title = mpScreen->getObjectByHashName(GetHashValue32("popupText"));
    if (title) {
        title->getPosition(mvPosText);
        mpMessageText = static_cast<cUIText*>(title);
    }
    cUIThing* heading = mpScreen->getObjectByHashName(GetHashValue32("popupTitle"));
    if (heading) {
        heading->getPosition(mvPosTitle);
        mpTitleText = static_cast<cUIText*>(heading);
    }
    cUIThing* post = mpScreen->getObjectByHashName(GetHashValue32("popupPost"));
    if (post) {
        post->getPosition(mvPosPost);
        mpPostText = static_cast<cUIText*>(post);
    }
    cUIThing* entry = mpScreen->getObjectByHashName(GetHashValue32("EnterTextBox"));
    if (entry) {
        entry->getPosition(mvPosEntryText);
        mpEntryText = static_cast<cUIText*>(entry);
    }
    cUIThing* pair = mpScreen->getObjectByHashName(GetHashValue32("TextBoxPair"));
    if (pair) {
        pair->getPosition(mvPosTextBoxPair);
        mpTextBoxPair = pair;
    }
    cUIThing* label = mpScreen->getObjectByHashName(GetHashValue32("StaticTextBoxLabel"));
    if (label) {
        mpStaticBox = label;
    }
    cUIThing* enterBack = mpScreen->getObjectByHashName(GetHashValue32("EnterBackground"));
    if (enterBack) {
        enterBack->getPosition(mvPosBackEnterBox);
        enterBack->getSize(mvSizeBackEnterBox);
        mpEnterBoxBackground = enterBack;
    }
    for (int i = 0; i < 5; i++) {
        char name[32];
        sprintf(name, "Option%d", i);
        cUIThing* option = mpScreen->getObjectByHashName(GetHashValue32(name));
        if (option) {
            mpOptions[i] = static_cast<cUIText*>(option);
        }
    }
}
#endif

INCLUDE_ASM("fe/fepopup", setupBackgroundType__12cScreenPopup16ePopupBackground);
#ifdef SKIP_ASM
// The parameter is unused: the popup draws the art named by meBackgroundType.
void cScreenPopup::setupBackgroundType(ePopupBackground eType)
{
    switch (meBackgroundType) {
    case ePopupBackground_Online:
        showWidgetSafe(mpBackGroundGreyFade);
        showWidgetSafe(mpBackGroundWhite);
        showWidgetSafe(mpBackGroundRed);
        hideWidgetSafe(mpBackGroundLarge);
        hideWidgetSafe(mpBackGroundLargeOutline);
        hideWidgetSafe(mpBackGroundSmall);
        hideWidgetSafe(mpBackGroundSmallOutline);
        hideWidgetSafe(mpBackGroundShadow);
        hideWidgetSafe(mpBackGroundBlack);
        if (mpMessageText) {
            mpMessageText->setColour(gPopupBlack);
        }
        if (mpPostText) {
            mpPostText->setColour(gPopupBlack);
        }
        if (mpTitleText) {
            mpTitleText->setColour(gPopupBlack);
        }
        if (mpEntryText) {
            mpEntryText->setColour(gPopupBlack);
        }
        mtHighlightedColor = gPopupWhite;
        mtUnhighlightColor = gPopupBlack;
        break;
    case ePopupBackground_Blue:
        showWidgetSafe(mpBackGroundGreyFade);
        showWidgetSafe(mpBackGroundLarge);
        showWidgetSafe(mpBackGroundLargeOutline);
        showWidgetSafe(mpBackGroundSmall);
        showWidgetSafe(mpBackGroundSmallOutline);
        showWidgetSafe(mpBackGroundShadow);
        hideWidgetSafe(mpBackGroundWhite);
        hideWidgetSafe(mpBackGroundRed);
        hideWidgetSafe(mpBackGroundBlack);
        if (mpMessageText) {
            mpMessageText->setColour(gPopupBlack);
        }
        if (mpPostText) {
            mpPostText->setColour(gPopupBlack);
        }
        if (mpTitleText) {
            mpTitleText->setColour(gPopupBlack);
        }
        if (mpEntryText) {
            mpEntryText->setColour(gPopupBlack);
        }
        mtHighlightedColor = gPopupWhite;
        mtUnhighlightColor = gPopupBlack;
        break;
    case ePopupBackground_Black:
        hideWidgetSafe(mpBackGroundWhite);
        hideWidgetSafe(mpBackGroundRed);
        hideWidgetSafe(mpBackGroundLarge);
        hideWidgetSafe(mpBackGroundLargeOutline);
        hideWidgetSafe(mpBackGroundSmall);
        hideWidgetSafe(mpBackGroundSmallOutline);
        hideWidgetSafe(mpBackGroundShadow);
        hideWidgetSafe(mpBackGroundGreyFade);
        showWidgetSafe(mpBackGroundBlack);
        if (mpMessageText) {
            mpMessageText->setColour(gPopupWhite);
        }
        if (mpPostText) {
            mpPostText->setColour(gPopupWhite);
        }
        if (mpTitleText) {
            mpTitleText->setColour(gPopupWhite);
        }
        if (mpEntryText) {
            mpEntryText->setColour(gPopupWhite);
        }
        mtHighlightedColor = gPopupBlue;
        mtUnhighlightColor = gPopupWhite;
        break;
    }
}
#endif

INCLUDE_ASM("fe/fepopup", initScreenPopup__12cScreenPopupP10cPopupInfo);
#ifdef SKIP_ASM
// Takes the popup settings from pInfo, then builds and lays out the popup.
void cScreenPopup::initScreenPopup(cPopupInfo* pInfo)
{
    FillObjectPointers();
    miMiscData = pInfo->miMiscData;
    mbPassUpdate = pInfo->mbPassUpdate;
    mbReceivePrev = pInfo->mbReceivePrev;
    meType = static_cast<ePopupType>(pInfo->meType);
    mbCenterOptions = pInfo->mbCenterOptions;
    mbCenterText = pInfo->mbCenterText;
    mfMinSize = pInfo->mfMinSize;
    if (mfMinSize != 0.0f) {
        mvCurSize = t3Vector(mfMinSize, 0.0f, 0.0f);
    } else if (!mbCenterText) {
        mvCurSize = t3Vector(472.0f, 0.0f, 0.0f);
    } else {
        mvCurSize = t3Vector(300.0f, 0.0f, 0.0f);
    }
    for (int i = 0; i < 5; i++) {
        mtConfirmation[i] = *pInfo->getPopupConfirmation(i);
    }
    t3Vector offset = pInfo->mvOffset;
    mvOffset = offset;
    createTitleBar(pInfo);
    setPopupMessage(pInfo);
    FillOptions(pInfo);
    adjustMenuPosition();
    adjustButtonPosition();
    handlePostPending(pInfo);
    miLayerOffset = pInfo->miLayerOffset;
    if (miLayerOffset) {
        adjustLayer(miLayerOffset);
    }
    meBackgroundType = pInfo->meBackgroundType;
    setupBackgroundType(meBackgroundType);
    miDefaultOption = pInfo->miDefaultOption;
    miMaxCharacters = pInfo->miMaxChars;
    centerPopup();
    if (pInfo->meType == ePopupType_EntryBox) {
        FillTextEntryBox();
        checkAndFixTextEntry(mpEntryText, mszInputText);
    }
}
#endif

INCLUDE_ASM("fe/fepopup", handleEntryBox__12cScreenPopupP10cPopupInfo);
#ifdef SKIP_ASM
// Sets up an entry box: the prompt, the text entered so far and their widgets. Returns true and makes it a
// one-button popup for an entry box; otherwise hides the entry widgets.
bool cScreenPopup::handleEntryBox(cPopupInfo* pInfo)
{
    tRect rect;
    if (pInfo->meType == ePopupType_EntryBox) {
        float width = 0.0f;
        t3Vector position = t3Vector::Zero;
        if (mpStaticBox) {
            tPopupElement* title = &pInfo->mtEntryBoxTitle;
            setTextString(static_cast<cUIText*>(mpStaticBox), title);
            getStringSize(static_cast<cUIText*>(mpStaticBox), &rect);
            tRect titleRect;
            getStringSize(static_cast<cUIText*>(mpStaticBox), title, &titleRect);
            width = titleRect.W;
            mpStaticBox->getPosition(position);
            mpStaticBox->setStatic(false);
            mpStaticBox->setVisible(true);
        }
        if (mpEntryText) {
            setTextString(mszInputText, &pInfo->mtEntryBoxInitial);
            t3Vector entryPosition = position;
            entryPosition.Vector.X = entryPosition.Vector.X + width + 10.0f;
            mpEntryText->setPosition(entryPosition);
            increaseBoxSize(mvCurSize, rect);
            mpEntryText->setStatic(false);
            mpEntryText->setVisible(true);
        }
        if (mpTextBoxPair) {
            mpTextBoxPair->setStatic(false);
            mpTextBoxPair->setVisible(true);
        }
        if (mpEnterBoxBackground) {
            mpEnterBoxBackground->setVisible(true);
        }
        pInfo->meType = ePopupType_1Option;
        return true;
    }
    if (mpTextBoxPair) {
        mpTextBoxPair->setStatic(true);
        mpTextBoxPair->setVisible(false);
    }
    if (mpStaticBox) {
        mpStaticBox->setStatic(true);
        mpStaticBox->setVisible(false);
    }
    if (mpEntryText) {
        mpEntryText->setStatic(true);
        mpEntryText->setVisible(false);
    }
    if (mpEnterBoxBackground) {
        mpEnterBoxBackground->setVisible(false);
    }
    getStringSize(mpEntryText, &rect);
    increaseBoxSize(mvCurSize, rect);
    return false;
}
#endif

INCLUDE_ASM("fe/fepopup", handlePostPending__12cScreenPopupP10cPopupInfo);
#ifdef SKIP_ASM
// Puts the post-pending line under the popup, sized and wrapped.
void cScreenPopup::handlePostPending(cPopupInfo* pInfo)
{
    if (mpPostText && pInfo->mtPostPending.eType) {
        t3Vector position = mvPosTitle;
        position.Vector.Y += mvCurSize.Vector.Y;
        mpPostText->setPosition(position);
        getTextBoxWrapSize(&pInfo->mtPostPending, mvCurSize, 10.0f, false);
        if (mbCenterText) {
            changePivot(mpPostText, 0x11, 0.0f);
        }
    }
}
#endif

INCLUDE_ASM("fe/fepopup", setTextObjectSize__12cScreenPopupR8t3Vector);
#ifdef SKIP_ASM
// Gives the popup's texts a new width and height; a 0 keeps the current one. As in retail, only the post text
// gets the merged size: the message and title texts are given size itself.
void cScreenPopup::setTextObjectSize(t3Vector& vSize)
{
    if (mpMessageText != 0) {
        t3Vector objectSize;
        mpMessageText->getSize(objectSize);
        if (vSize.Vector.X != 0.0f) {
            objectSize.Vector.X = vSize.Vector.X;
        }
        if (vSize.Vector.Y != 0.0f) {
            objectSize.Vector.Y = vSize.Vector.Y;
        }
        mpMessageText->setSize(vSize);
    }
    if (mpPostText != 0) {
        t3Vector objectSize;
        mpPostText->getSize(objectSize);
        if (vSize.Vector.X != 0.0f) {
            objectSize.Vector.X = vSize.Vector.X;
        }
        if (vSize.Vector.Y != 0.0f) {
            objectSize.Vector.Y = vSize.Vector.Y;
        }
        mpPostText->setSize(objectSize);
    }
    if (mpTitleText != 0) {
        t3Vector objectSize;
        mpTitleText->getSize(objectSize);
        if (vSize.Vector.X != 0.0f) {
            objectSize.Vector.X = vSize.Vector.X;
        }
        if (vSize.Vector.Y != 0.0f) {
            objectSize.Vector.Y = vSize.Vector.Y;
        }
        mpTitleText->setSize(vSize);
    }
}
#endif

INCLUDE_ASM("fe/fepopup", setPopupMessage__12cScreenPopupP10cPopupInfo);
#ifdef SKIP_ASM
// Places the popup's message and grows the box to hold it, widening the text object first for a centred
// message that is wider than the box.
void cScreenPopup::setPopupMessage(cPopupInfo* pInfo)
{
    if (mpMessageText) {
        t3Vector position = mvPosTitle;
        position.Vector.Y += mvCurSize.Vector.Y;
        mpMessageText->setPosition(position);
        if (mbCenterText) {
            t3Vector size = t3Vector::Zero;
            getMessageLineWrapSize(&pInfo->mtMessage, size);
            if (size.Vector.X > mvCurSize.Vector.X) {
                setTextObjectSize(size);
            }
        }
        getTextBoxWrapSize(&pInfo->mtMessage, mvCurSize, 10.0f, true);
        if (mbCenterText) {
            changePivot(mpMessageText, 0x11, 0.0f);
        }
    }
    mvMenuSize = mvCurSize;
}
#endif

INCLUDE_ASM("fe/fepopup", FillOptions__12cScreenPopupP10cPopupInfo);
#ifdef SKIP_ASM
// Shows one widget per option, sizes the box to hold them and remembers the widest.
void cScreenPopup::FillOptions(cPopupInfo* pInfo)
{
    if (pInfo->meType == ePopupType_NoButton) {
        mpMenu->mDisableDirSound = true;
    } else if (pInfo->meType == ePopupType_1Option) {
        mpMenu->mDisableDirSound = true;
    } else {
        mpMenu->mDisableDirSound = false;
    }
    mvButtonOffset.Vector.X = 0.0f;
    mvLargestOption.Vector.X = 0.0f;
    bool entryBox = handleEntryBox(pInfo);
    if (pInfo->meType == ePopupType_NoButton) {
        mpButtonGroup->setVisible(false);
    } else {
        mpButtonGroup->setVisible(true);
    }
    for (int i = pInfo->meType; i < 5; i++) {
        if (mpOptions[i]) {
            mpOptions[i]->setStatic(true);
            mpOptions[i]->setVisible(false);
        }
    }
    for (int i = 0; i < pInfo->meType; i++) {
        cUIText* text = mpOptions[i];
        if (text) {
            tPopupElement* name = pInfo->getPopupOptionNames(i);
            setTextString(text, name);
            tRect rect;
            getStringSize(text, &rect);
            tRect nameRect;
            getStringSize(text, name, &nameRect);
            if (mvLargestOption.Vector.X < nameRect.W) {
                mvLargestOption.Vector.X = nameRect.W;
            }
            increaseBoxSize(mvCurSize, rect);
            text->setStatic(false);
            text->setVisible(true);
        }
    }
    mvCurSize.Vector.Y += 10.0f;
    if (entryBox) {
        pInfo->meType = ePopupType_EntryBox;
    }
}
#endif

INCLUDE_ASM("fe/fepopup", setPrivateDefaultOption__12cScreenPopupP7cUIMenui10ePopupType);
#ifdef SKIP_ASM
// Selects the button after the given option, kept within the popup's buttons (an entry box has two).
void cScreenPopup::setPrivateDefaultOption(cUIMenu* pMenu, int iDefaultOption, ePopupType eType)
{
    iDefaultOption = iDefaultOption + 1;
    int min;
    int max;
    if (eType == ePopupType_EntryBox) {
        min = 0;
        max = 1;
    } else {
        min = 1;
        max = eType;
    }
    if (iDefaultOption < min) {
        iDefaultOption = min;
    } else if (max < iDefaultOption) {
        iDefaultOption = max;
    }
    pMenu->setSelectedByIndex(iDefaultOption);
}
#endif

INCLUDE_ASM("fe/fepopup", determineAndSetScaling__12cScreenPopupG8t3Vector);
#ifdef SKIP_ASM
void cScreenPopup::determineAndSetScaling(t3Vector vSize)
{
    switch (meBackgroundType) {
    case ePopupBackground_Online:
        mvCurrentScale.Vector.X = (vSize.Vector.X + 15.0f) / mvSizeBackWhite.Vector.X;
        mvCurrentScale.Vector.Y = (vSize.Vector.Y + 10.0f) / mvSizeBackWhite.Vector.Y;
        break;
    case ePopupBackground_Blue:
        mvCurrentScale.Vector.X = (vSize.Vector.X + 20.0f) / mvSizeBackSmall.Vector.X * 1.05;
        mvCurrentScale.Vector.Y = (vSize.Vector.Y + 15.0f) / mvSizeBackSmall.Vector.Y;
        break;
    case ePopupBackground_Black:
        mvCurrentScale.Vector.X = 1.0f;
        mvCurrentScale.Vector.Y = 1.0f;
        break;
    }
}
#endif

INCLUDE_ASM("fe/fepopup", scaleBackground__12cScreenPopupG8t3Vector);
#ifdef SKIP_ASM
// Scales the art of the popup's kind of background.
void cScreenPopup::scaleBackground(t3Vector vScale)
{
    switch (meBackgroundType) {
    case ePopupBackground_Online:
        if (mpBackGroundWhite != 0) {
            mpBackGroundWhite->mScale = vScale;
        }
        if (mpBackGroundRed != 0) {
            mpBackGroundRed->mScale = vScale;
        }
        break;
    case ePopupBackground_Blue:
        if (mpBackGroundSmall != 0) {
            mpBackGroundSmall->mScale = vScale;
        }
        if (mpBackGroundSmallOutline != 0) {
            mpBackGroundSmallOutline->mScale = vScale;
        }
        if (mpBackGroundLarge != 0) {
            mpBackGroundLarge->mScale = vScale;
        }
        if (mpBackGroundLargeOutline != 0) {
            mpBackGroundLargeOutline->mScale = vScale;
        }
        if (mpBackGroundShadow != 0) {
            mpBackGroundShadow->mScale = vScale;
        }
        break;
    case ePopupBackground_Black:
        if (mpBackGroundBlack != 0) {
            mpBackGroundBlack->mScale = vScale;
        }
        break;
    }
}
#endif

INCLUDE_ASM("fe/fepopup", resizeBackground__12cScreenPopupG8t3Vectorff);
#ifdef SKIP_ASM
// Moves the background art so that it sits behind a box of this size.
void cScreenPopup::resizeBackground(t3Vector vSize, float fXOffset, float fYOffset)
{
    float fNewYPos = 0.0f;
    switch (meBackgroundType) {
    case ePopupBackground_Online:
        if (mpBackGroundWhite) {
            t3Vector position = mvPosBackWhite;
            fNewYPos = mvPosTitle.Vector.Y + fYOffset + vSize.Vector.Y * 0.5f - 5.0f;
            position.Vector.X += fXOffset;
            position.Vector.Y = fNewYPos;
            mpBackGroundWhite->setPosition(position);
        }
        if (mpBackGroundRed) {
            t3Vector position = mvPosBackRed;
            position.Vector.Y = fNewYPos;
            position.Vector.X += fXOffset;
            mpBackGroundRed->setPosition(position);
        }
        break;
    case ePopupBackground_Blue:
        if (mpBackGroundSmall) {
            t3Vector position = mvPosBackSmall;
            fNewYPos = mvPosTitle.Vector.Y + fYOffset + vSize.Vector.Y * 0.5f - 7.5;
            position.Vector.X += fXOffset;
            position.Vector.Y = fNewYPos;
            mpBackGroundSmall->setPosition(position);
        }
        if (mpBackGroundSmallOutline) {
            t3Vector position = mvPosBackSmallOutline;
            position.Vector.Y = fNewYPos;
            position.Vector.X += fXOffset;
            mpBackGroundSmallOutline->setPosition(position);
        }
        if (mpBackGroundLarge) {
            t3Vector position = mvPosBackLarge;
            position.Vector.Y = fNewYPos;
            position.Vector.X += fXOffset;
            mpBackGroundLarge->setPosition(position);
        }
        if (mpBackGroundLargeOutline) {
            t3Vector position = mvPosBackLargeOutline;
            position.Vector.Y = fNewYPos;
            position.Vector.X += fXOffset;
            mpBackGroundLargeOutline->setPosition(position);
        }
        if (mpBackGroundShadow) {
            t3Vector position = mvPosBackShadow;
            position.Vector.Y = fNewYPos;
            position.Vector.X += fXOffset;
            mpBackGroundShadow->setPosition(position);
        }
        break;
    case ePopupBackground_Black:
        mvCurrentScale.Vector.X = 1.0f;
        mvCurrentScale.Vector.Y = 1.0f;
        break;
    }
}
#endif

INCLUDE_ASM("fe/fepopup", centerOffset__12cScreenPopup);
#ifdef SKIP_ASM
// How far to move the title so it is centred on the 640-wide screen; none when the text centres itself.
float cScreenPopup::centerOffset()
{
    if (mbCenterText) {
        return 0.0f;
    }
    return (640.0f - mvCurSize.Vector.X) * 0.5f - mvPosTitle.Vector.X;
}
#endif

INCLUDE_ASM("fe/fepopup", centerPopup__12cScreenPopup);
#ifdef SKIP_ASM
// Sizes the background and moves the popup's widgets to their place.
void cScreenPopup::centerPopup()
{
    float xOffset = centerOffset() + mvOffset.Vector.X;
    float yOffset = mvOffset.Vector.Y;
    determineAndSetScaling(mvCurSize);
    resizeBackground(mvCurSize, mvOffset.Vector.X, yOffset);
    if (mpMenu != 0) {
        t3Vector pos;
        mpMenu->getPosition(pos);
        pos.Vector.X += mvOffset.Vector.X;
        pos.Vector.Y += yOffset;
        mpMenu->setPosition(pos);
    }
    if (mpButtonGroup != 0) {
        t3Vector pos;
        mpButtonGroup->getPosition(pos);
        pos.Vector.X += mvOffset.Vector.X;
        pos.Vector.Y += yOffset;
        mpButtonGroup->setPosition(pos);
    }
    if (mpMessageText != 0) {
        t3Vector pos;
        mpMessageText->getPosition(pos);
        if (mbCenterText) {
            pos.Vector.X = xOffset + 320.0f;
        } else {
            pos.Vector.X += xOffset;
        }
        pos.Vector.Y += yOffset;
        mpMessageText->setPosition(pos);
    }
    if (mpTitleText != 0) {
        t3Vector pos;
        mpTitleText->getPosition(pos);
        if (mbCenterText) {
            pos.Vector.X = xOffset + 320.0f;
        } else {
            pos.Vector.X += xOffset;
        }
        pos.Vector.Y += yOffset;
        mpTitleText->setPosition(pos);
    }
    if (mpPostText != 0) {
        t3Vector pos;
        mpPostText->getPosition(pos);
        if (mbCenterText) {
            pos.Vector.X = xOffset + 320.0f;
        } else {
            pos.Vector.X += xOffset;
        }
        pos.Vector.Y += yOffset;
        mpPostText->setPosition(pos);
    }
}
#endif

INCLUDE_ASM("fe/fepopup", FillTextEntryBox__12cScreenPopup);
#ifdef SKIP_ASM
// Widens the entry box to the popup's right edge (less a margin) and fits its background to it.
void cScreenPopup::FillTextEntryBox()
{
    t3Vector entryPos;
    t3Vector staticPos;
    t3Vector menuPos;
    t3Vector size;
    mpEntryText->getPosition(entryPos);
    mpMenu->getPosition(menuPos);
    mpStaticBox->getPosition(staticPos);
    mpEntryText->getSize(size);
    size.Vector.X = mvCurSize.Vector.X - (entryPos.Vector.X - staticPos.Vector.X) - 10.0f;
    mpEntryText->setSize(size);
    t3Vector scale((size.Vector.X + 6.0f) / mvSizeBackEnterBox.Vector.X, 1.0f, 1.0f);
    if (mpEnterBoxBackground) {
        t3Vector backPos(entryPos);
        backPos.Vector.Y = backPos.Vector.Y + mvSizeBackEnterBox.Vector.Y * 0.5f + menuPos.Vector.Y - 3.0f;
        backPos.Vector.X = backPos.Vector.X + (size.Vector.X + 6.0f) * 0.5f;
        mpEnterBoxBackground->setPosition(backPos);
        mpEnterBoxBackground->mScale = scale;
    }
}
#endif

INCLUDE_ASM("fe/fepopup", setTextString__12cScreenPopupP7cUITextPC13tPopupElement);
#ifdef SKIP_ASM
// Puts the element's string in the widget; an invalid element clears it.
void cScreenPopup::setTextString(cUIText* pText, const tPopupElement* ptElement)
{
    switch (ptElement->eType) {
    case ePopupStringType_Unicode:
        pText->setUnicodeString(reinterpret_cast<const unsigned short*>(ptElement->Data));
        break;
    case ePopupStringType_Ascii:
        pText->setAsciiString(reinterpret_cast<const char*>(ptElement->Data));
        break;
    case ePopupStringType_ID:
        pText->setUnicodeStringByID(ptElement->Data);
        break;
    case ePopupStringType_Invalid:
        pText->setAsciiString("");
        break;
    }
}
#endif

INCLUDE_ASM("fe/fepopup", setTextString__12cScreenPopupR9cBXStringPC13tPopupElement);
#ifdef SKIP_ASM
// The element's text as a narrow string; an invalid element gives an empty one.
void cScreenPopup::setTextString(cBXString& bxString, const tPopupElement* ptElement)
{
    switch (ptElement->eType) {
    case ePopupStringType_Unicode: {
        char* buffer = new ("setTextString", 0x100, 0) char[USTR_length(reinterpret_cast<const unsigned short*>(ptElement->Data)) + 1];
        strcpy(buffer, reinterpret_cast<const unsigned short*>(ptElement->Data));
        bxString = buffer;
        if (buffer != 0) {
            delete[] buffer;
        }
        break;
    }
    case ePopupStringType_Ascii:
        bxString = reinterpret_cast<const char*>(ptElement->Data);
        break;
    case ePopupStringType_ID: {
        const unsigned short* unicode = SSXApp->getFELocale()->getStringByHash(ptElement->Data);
        if (unicode != 0) {
            char* buffer = new ("setTextString", 0x100, 0) char[USTR_length(unicode) + 1];
            strcpy(buffer, unicode);
            bxString = buffer;
            if (buffer != 0) {
                delete[] buffer;
            }
        } else {
            char fallback[64];
            sprintf(fallback, "String %08x", ptElement->Data);
            bxString = fallback;
        }
        break;
    }
    case ePopupStringType_Invalid:
        bxString = "";
        break;
    }
}
#endif

INCLUDE_ASM("fe/fepopup", setTextString__12cScreenPopupR9cBXStringP7cUIText);
#ifdef SKIP_ASM
// Reads the widget's text into the string, narrowing a Unicode text.
void cScreenPopup::setTextString(cBXString& bxString, cUIText* pText)
{
    const char* szText = pText->getAsciiString();
    if (szText) {
        bxString = szText;
    } else {
        const unsigned short* unicode = pText->getUnicodeString();
        if (unicode) {
            char* buffer = new ("ScreenPopuponWidgetEvent", 0x100, 0) char[USTR_length(unicode) + 1];
            strcpy(buffer, unicode);
            bxString = buffer;
            delete[] buffer;
        } else {
            bxString = "";
        }
    }
}
#endif

INCLUDE_ASM("fe/fepopup", getStringSize__12cScreenPopupP7cUITextPC13tPopupElementP5tRect);
#ifdef SKIP_ASM
// Measures the element's text in the widget's font and scale; an invalid element has no size.
void cScreenPopup::getStringSize(cUIText* pText, const tPopupElement* ptElement, tRect* pRect)
{
    t3Vector vScale;
    pText->getScale(vScale);
    pText->getFont()->setScale(vScale.Vector.X, vScale.Vector.Y);
    switch (ptElement->eType) {
    case ePopupStringType_Unicode:
        pText->getFont()->textExtent(reinterpret_cast<const unsigned short*>(ptElement->Data), pRect, false);
        break;
    case ePopupStringType_Ascii:
        pText->getFont()->textExtent(reinterpret_cast<const char*>(ptElement->Data), pRect, false);
        break;
    case ePopupStringType_ID: {
        const unsigned short* unicode = SSXApp->getFELocale()->getStringByHash(ptElement->Data);
        if (unicode != 0) {
            pText->getFont()->textExtent(unicode, pRect, false);
        } else {
            char fallback[64];
            sprintf(fallback, "String %08x", ptElement->Data);
            pText->getFont()->textExtent(fallback, pRect, false);
        }
        break;
    }
    case ePopupStringType_Invalid:
        pRect->W = 0;
        pRect->H = 0;
        break;
    }
}
#endif

INCLUDE_ASM("fe/fepopup", getStringSize__12cScreenPopupP7cUITextPCcP5tRect);
#ifdef SKIP_ASM
// Measures string in the widget's font and scale; the height is one line.
void cScreenPopup::getStringSize(cUIText* pText, const char* szString, tRect* pRect)
{
    t3Vector vScale;
    pText->getScale(vScale);
    pText->getFont()->setScale(vScale.Vector.X, vScale.Vector.Y);
    pText->getFont()->textExtent(szString, pRect, false);
    pRect->H = vScale.Vector.Y * pText->getFont()->getMaxCharHeight();
}
#endif

INCLUDE_ASM("fe/fepopup", getStringSize__12cScreenPopupP7cUITextPCUsP5tRect);
#ifdef SKIP_ASM
// Measures string in the widget's font and scale; the height is one line.
void cScreenPopup::getStringSize(cUIText* pText, const unsigned short* ustrString, tRect* pRect)
{
    t3Vector vScale;
    pText->getScale(vScale);
    pText->getFont()->setScale(vScale.Vector.X, vScale.Vector.Y);
    pText->getFont()->textExtent(ustrString, pRect, false);
    pRect->H = vScale.Vector.Y * pText->getFont()->getMaxCharHeight();
}
#endif

INCLUDE_ASM("fe/fepopup", getStringSize__12cScreenPopupP7cUITextP5tRect);
#ifdef SKIP_ASM
// Stores the text widget's width and height in rect.
void cScreenPopup::getStringSize(cUIText* pText, tRect* pRect)
{
    t3Vector vSize;
    pText->getSize(vSize);
    pRect->W = vSize.Vector.X;
    pRect->H = vSize.Vector.Y;
}
#endif

INCLUDE_ASM("fe/fepopup", createTitleBar__12cScreenPopupP10cPopupInfo);
#ifdef SKIP_ASM
// Shows the title and widens the box to fit it, or hides the title text when there is no title.
void cScreenPopup::createTitleBar(cPopupInfo* pInfo)
{
    if (mpTitleText) {
        tPopupElement* title = pInfo->getPopupTitle();
        if (title->eType) {
            setTextString(mpTitleText, title);
            mpTitleText->setVisible(true);
            tRect rect;
            getStringSize(mpTitleText, title, &rect);
            increaseBoxSize(mvCurSize, rect);
            mvCurSize.Vector.Y += 5.0f;
            if (mbCenterText) {
                changePivot(mpTitleText, 0x11, 0.0f);
            }
        } else {
            mpTitleText->setVisible(false);
        }
    }
}
#endif

INCLUDE_ASM("fe/fepopup", adjustMenuPosition__12cScreenPopup);
#ifdef SKIP_ASM
// Centres the menu under the widest option and moves the text box pair to match.
void cScreenPopup::adjustMenuPosition()
{
    if (mpMenu != 0) {
        t3Vector pos;
        mpOptions[0]->getPosition(pos);
        float offset = (640.0f - mvLargestOption.Vector.X) * 0.5f - pos.Vector.X;

        t3Vector menuPos = mvPosMenu;
        menuPos.Vector.Y += mvMenuSize.Vector.Y;
        menuPos.Vector.X += offset;
        mpMenu->setPosition(menuPos);

        t3Vector pairPos;
        mpTextBoxPair->getPosition(pairPos);
        pairPos.Vector.X = pairPos.Vector.X - offset + 5.0f;
        mpTextBoxPair->setPosition(pairPos);

        if (mbCenterOptions) {
            for (int i = 0; i < 5; i++) {
                if (mpOptions[i] != 0) {
                    changePivot(mpOptions[i], 0x12, mvLargestOption.Vector.X * 0.5f);
                }
            }
        }
        mvButtonOffset.Vector.X = offset;
        mvButtonOffset.Vector.Y = mvMenuSize.Vector.Y;
    }
}
#endif

INCLUDE_ASM("fe/fepopup", adjustButtonPosition__12cScreenPopup);
#ifdef SKIP_ASM
void cScreenPopup::adjustButtonPosition()
{
    if (mpButtonGroup)
    {
        t3Vector pos = mvPosButtons;
        pos.Vector.Y += mvButtonOffset.Vector.Y;
        pos.Vector.X += mvButtonOffset.Vector.X;
        mpButtonGroup->setPosition(pos);
    }
}
#endif

INCLUDE_ASM("fe/fepopup", changePivot__12cScreenPopupP7cUITextUcf);
#ifdef SKIP_ASM
// Changes a text's pivot, moving it sideways by offset (half its width when 0) to match.
void cScreenPopup::changePivot(cUIText* pText, unsigned char ucPivot, float fOffset)
{
    if (pText->getPivot() == ucPivot) {
        return;
    }
    t3Vector size;
    t3Vector position;
    pText->getSize(size);
    pText->getPosition(position);
    pText->setPivot(ucPivot);
    if (fOffset == 0.0f) {
        fOffset = size.Vector.X * 0.5f;
    }
    switch (ucPivot) {
    case 17:
    case 18:
        position.Vector.X += fOffset;
        break;
    case 9:
    case 10:
        position.Vector.X -= fOffset;
        break;
    }
    pText->setPosition(position);
}
#endif

INCLUDE_ASM("fe/fepopup", restoreElements__12cScreenPopup);
#ifdef SKIP_ASM
// Puts every part of the popup back where the screen file had it. The title and footer branches re-pivot the
// message text, not their own.
void cScreenPopup::restoreElements()
{
    if (mpBackGroundWhite) {
        mpBackGroundWhite->mScale = t3Vector(1.0f, 1.0f, 1.0f);
        mpBackGroundWhite->setPosition(mvPosBackWhite);
    }
    if (mpBackGroundRed) {
        mpBackGroundRed->mScale = t3Vector(1.0f, 1.0f, 1.0f);
        mpBackGroundRed->setPosition(mvPosBackRed);
    }
    if (mpBackGroundLarge) {
        mpBackGroundLarge->mScale = t3Vector(1.0f, 1.0f, 1.0f);
        mpBackGroundLarge->setPosition(mvPosBackLarge);
    }
    if (mpBackGroundLargeOutline) {
        mpBackGroundLargeOutline->mScale = t3Vector(1.0f, 1.0f, 1.0f);
        mpBackGroundLargeOutline->setPosition(mvPosBackLargeOutline);
    }
    if (mpBackGroundSmall) {
        mpBackGroundSmall->mScale = t3Vector(1.0f, 1.0f, 1.0f);
        mpBackGroundSmall->setPosition(mvPosBackSmall);
    }
    if (mpBackGroundSmallOutline) {
        mpBackGroundSmallOutline->mScale = t3Vector(1.0f, 1.0f, 1.0f);
        mpBackGroundSmallOutline->setPosition(mvPosBackSmallOutline);
    }
    if (mpBackGroundShadow) {
        mpBackGroundShadow->mScale = t3Vector(1.0f, 1.0f, 1.0f);
        mpBackGroundShadow->setPosition(mvPosBackShadow);
    }
    if (mpEnterBoxBackground) {
        mpEnterBoxBackground->mScale = t3Vector(1.0f, 1.0f, 1.0f);
        mpEnterBoxBackground->setPosition(mvPosBackEnterBox);
    }
    if (mpMenu) {
        mpMenu->setPosition(mvPosMenu);
    }
    if (mpButtonGroup) {
        mpButtonGroup->setPosition(mvPosButtons);
    }
    if (mpMessageText) {
        mpMessageText->setPosition(mvPosText);
        changePivot(mpMessageText, 9, 0.0f);
    }
    if (mpTitleText) {
        mpTitleText->setPosition(mvPosTitle);
        changePivot(mpMessageText, 9, 0.0f);
    }
    if (mpPostText) {
        mpPostText->setPosition(mvPosPost);
        changePivot(mpMessageText, 9, 0.0f);
    }
    if (mpEntryText) {
        mpEntryText->setPosition(mvPosEntryText);
    }
    if (mpTextBoxPair) {
        mpTextBoxPair->setPosition(mvPosTextBoxPair);
    }
    for (int i = 0; i < 5; i++) {
        if (mpOptions[i]) {
            changePivot(mpOptions[i], 10, mvLargestOption.Vector.X * 0.5f);
        }
    }
    t3Vector size = t3Vector::Zero;
    size.Vector.X = 472.0f;
    setTextObjectSize(size);
    mvCurrentScale = t3Vector(1.0f, 1.0f, 1.0f);
    adjustLayer(-miLayerOffset);
}
#endif

INCLUDE_ASM("fe/fepopup", getTextBoxSize__12cScreenPopupP13tPopupElementR8t3Vectorfb);
#ifdef SKIP_ASM
// Like getTextBoxWrapSize, but measures without wrapping.
void cScreenPopup::getTextBoxSize(tPopupElement* element, t3Vector& size, float margin, bool flag)
{
    cUIText* text = flag ? mpMessageText : mpPostText;
    if (text) {
        switch (element->eType) {
        case ePopupStringType_Ascii:
            getTextBoxSize(text, reinterpret_cast<const char*>(element->Data), size);
            break;
        case ePopupStringType_Unicode:
            getTextBoxSize(text, reinterpret_cast<const unsigned short*>(element->Data), size);
            break;
        case ePopupStringType_ID: {
            const unsigned short* string = SSXApp->getFELocale()->getStringByHash(element->Data);
            if (string) {
                getTextBoxSize(text, string, size);
            } else {
                char buffer[64];
                sprintf(buffer, "String %08x", element->Data);
                getTextBoxSize(text, buffer, size);
                return; // the placeholder gets no margin
            }
            break;
        }
        case ePopupStringType_Invalid:
            return;
        }
        size.Vector.Y += margin;
    }
}
#endif

INCLUDE_ASM("fe/fepopup", getTextBoxSize__12cScreenPopupP7cUITextPCUsR8t3Vector);
#ifdef SKIP_ASM
// Adds each line's size to the box; lines end at "\\" or a carriage return.
void cScreenPopup::getTextBoxSize(cUIText* pText, const unsigned short* pustrString, t3Vector& vSize)
{
    tRect rect;
    int count = 0;
    int i = 0;
    unsigned short* line = new ("getTextBoxSize", 0x100, 0) unsigned short[USTR_length(pustrString) + 1];
    line[0] = 0;
    int length = USTR_length(pustrString);
    while (i < length) {
        unsigned short c = pustrString[i];
        unsigned short next = pustrString[i + 1];
        if (c == D_004A1C38 && next == c) {
            line[count] = 0;
            getStringSize(pText, line, &rect);
            i += 2;
            count = 0;
            increaseBoxSize(vSize, rect);
            vSize.Vector.Y += 3.0f;
        } else if (c == 0xD) {
            line[count] = 0;
            getStringSize(pText, line, &rect);
            i++;
            count = 0;
            increaseBoxSize(vSize, rect);
            vSize.Vector.Y += 3.0f;
        } else {
            line[count] = c;
            i++;
            count++;
        }
    }
    if (count != 0) {
        line[count] = 0;
        getStringSize(pText, line, &rect);
        increaseBoxSize(vSize, rect);
        vSize.Vector.Y += 3.0f;
    }
    if (line) {
        delete[] line;
    }
}
#endif

INCLUDE_ASM("fe/fepopup", getTextBoxSize__12cScreenPopupP7cUITextPCcR8t3Vector);
#ifdef SKIP_ASM
void cScreenPopup::getTextBoxSize(cUIText* pText, const char* szString, t3Vector& vSize)
{
    tRect rect;
    int count = 0;
    int i = 0;
    char* line = new ("getTextBoxSize", 0x100, 0) char[strlen(szString) + 1];
    line[0] = 0;
    int length = strlen(szString);
    while (i < length) {
        char c = szString[i];
        char next = szString[i + 1];
        if (c == '\\' && next == c) {
            line[count] = 0;
            getStringSize(pText, line, &rect);
            i += 2;
            increaseBoxSize(vSize, rect);
            count = 0;
            vSize.Vector.Y += 3.0f;
        } else if (c == 0xD) {
            line[count] = 0;
            getStringSize(pText, line, &rect);
            i++;
            increaseBoxSize(vSize, rect);
            count = 0;
            vSize.Vector.Y += 3.0f;
        } else {
            line[count] = c;
            i++;
            count++;
        }
    }
    if (count != 0) {
        line[count] = 0;
        getStringSize(pText, line, &rect);
        increaseBoxSize(vSize, rect);
    }
    if (line) {
        delete[] line;
    }
}
#endif

INCLUDE_ASM("fe/fepopup", getMessageLineWrapSize__12cScreenPopupP13tPopupElementR8t3Vector);
#ifdef SKIP_ASM
// A string ID with no string is shown as its number.
void cScreenPopup::getMessageLineWrapSize(tPopupElement* ptElement, t3Vector& vSize)
{
    if (mpMessageText == 0) {
        return;
    }
    switch (ptElement->eType) {
    case ePopupStringType_Invalid:
        break;
    case ePopupStringType_Ascii:
        getMessageLineWrapSize(mpMessageText, reinterpret_cast<const char*>(ptElement->Data), vSize);
        break;
    case ePopupStringType_Unicode:
        getMessageLineWrapSize(mpMessageText, reinterpret_cast<const unsigned short*>(ptElement->Data), vSize);
        break;
    case ePopupStringType_ID: {
        const unsigned short* string = SSXApp->getFELocale()->getStringByHash(ptElement->Data);
        if (string != 0) {
            getMessageLineWrapSize(mpMessageText, string, vSize);
        } else {
            char number[64];
            sprintf(number, "String %08x", ptElement->Data);
            getMessageLineWrapSize(mpMessageText, number, vSize);
        }
        break;
    }
    }
}
#endif

INCLUDE_ASM("fe/fepopup", getMessageLineWrapSize__12cScreenPopupP7cUITextPCUsR8t3Vector);
#ifdef SKIP_ASM
// The break character: two in a row end a line (unnamed small data).

// Sets size.Vector.X to the width of the string's first line: up to the character that passes the widget's width.
void cScreenPopup::getMessageLineWrapSize(cUIText* pText, const unsigned short* pustrString, t3Vector& vSize)
{
    pText->setWrap(true);
    cFont* font = pText->getFont();
    if (font != 0) {
        int i = 0;
        int length = USTR_length(pustrString);
        float width = 0.0f;
        bool wrapped = false;
        unsigned short* copy = new ("UITEXTTEMP", 0x100, 0) unsigned short[length + 1];
        USTR_copy(copy, pustrString);
        t3Vector scale;
        t3Vector textSize;
        pText->getSize(textSize);
        pText->getScale(scale);
        while (i < length) {
            if (copy[i] == D_004A1C38 && copy[i + 1] == copy[i]) {
                width = 0.0f;
                i += 2;
            } else {
                float advance = font->charAdvance(copy[i]) * scale.Vector.X;
                width += advance;
                if (width > textSize.Vector.X) {
                    vSize.Vector.X = width - advance;
                    wrapped = true;
                    break;
                }
                i++;
            }
        }
        if (!wrapped) {
            vSize.Vector.X = width;
        }
        if (copy != 0) {
            delete[] copy;
        }
    }
}
#endif

INCLUDE_ASM("fe/fepopup", getMessageLineWrapSize__12cScreenPopupP7cUITextPCcR8t3Vector);
#ifdef SKIP_ASM
// Sets size.Vector.X to the width of the string's first line: up to the character that passes the widget's width.
// A doubled backslash or a carriage return starts the width again.
void cScreenPopup::getMessageLineWrapSize(cUIText* pText, const char* pString, t3Vector& vSize)
{
    pText->setWrap(true);
    cFont* font = pText->getFont();
    if (font != 0) {
        float width = 0.0f;
        bool wrapped = false;
        char* copy = new ("getMessageLineWrapSize", 0x100, 0) char[strlen(pString) + 1];
        strcpy(copy, pString);
        t3Vector scale;
        t3Vector textSize;
        pText->getSize(textSize);
        pText->getScale(scale);
        int i = 0;
        while (copy[i] != 0) {
            char ch = copy[i];
            char next = copy[i + 1];
            if (ch == '\\' && next == '\\') {
                width = 0.0f;
                i += 2;
            } else if (ch == '\r') {
                width = 0.0f;
                i++;
            } else {
                float advance = font->charAdvance(copy[i]) * scale.Vector.X;
                width += advance;
                if (width > textSize.Vector.X) {
                    vSize.Vector.X = width - advance;
                    wrapped = true;
                    break;
                }
                i++;
            }
        }
        if (!wrapped) {
            vSize.Vector.X = width;
        }
        if (copy != 0) {
            delete[] copy;
        }
    }
}
#endif

INCLUDE_ASM("fe/fepopup", getTextBoxWrapSize__12cScreenPopupP13tPopupElementR8t3Vectorfb);
#ifdef SKIP_ASM
// Sets the message (flag) or post text from the element, adding its wrapped height and the margin to size.
void cScreenPopup::getTextBoxWrapSize(tPopupElement* ptElement, t3Vector& vSize, float fGapDistance, bool bMessage)
{
    cUIText* pText = bMessage ? mpMessageText : mpPostText;
    if (pText) {
        switch (ptElement->eType) {
        case ePopupStringType_Ascii:
            getTextBoxWrapSize(pText, reinterpret_cast<const char*>(ptElement->Data), vSize);
            break;
        case ePopupStringType_Unicode:
            getTextBoxWrapSize(pText, reinterpret_cast<const unsigned short*>(ptElement->Data), vSize);
            break;
        case ePopupStringType_ID: {
            const unsigned short* string = SSXApp->getFELocale()->getStringByHash(ptElement->Data);
            if (string) {
                getTextBoxWrapSize(pText, string, vSize);
            } else {
                char buffer[64];
                sprintf(buffer, "String %08x", ptElement->Data);
                getTextBoxWrapSize(pText, buffer, vSize);
                return; // the placeholder gets no margin
            }
            break;
        }
        case ePopupStringType_Invalid:
            setTextString(pText, ptElement);
            return;
        }
        vSize.Vector.Y += fGapDistance;
    }
}
#endif

INCLUDE_ASM("fe/fepopup", getTextBoxWrapSize__12cScreenPopupP7cUITextPCUsR8t3Vector);
#ifdef SKIP_ASM
// Breaks the string at spaces so that no line is wider than the widget, adds its size and shows it.
void cScreenPopup::getTextBoxWrapSize(cUIText* pText, const unsigned short* pustrString, t3Vector& vSize)
{
    pText->setWrap(true);
    cFont* font = pText->getFont();
    if (font != 0) {
        int length = USTR_length(pustrString);
        int space = -1;
        float width = 0.0f;
        unsigned short* copy = new ("UITEXTTEMP", 0x100, 0) unsigned short[length + 1];
        int i = 0;
        USTR_copy(copy, pustrString);
        t3Vector scale;
        t3Vector textSize;
        pText->getSize(textSize);
        pText->getScale(scale);
        while (i < length) {
            if (copy[i] == D_004A1C38 && copy[i + 1] == copy[i]) {
                space = -1;
                width = 0.0f;
                i += 2;
            } else if (copy[i] == 0xD) {
                width = 0.0f;
                space = -1;
                i++;
            } else {
                width += font->charAdvance(copy[i]) * scale.Vector.X;
                if (copy[i] == 0x20) {
                    space = i;
                }
                if (width > textSize.Vector.X && space >= 0) {
                    copy[space] = 0xD;
                    i = space;
                    width = 0.0f;
                    space = -1;
                }
                i++;
            }
        }
        getTextBoxSize(pText, copy, vSize);
        pText->setUnicodeString(copy);
        if (copy != 0) {
            delete[] copy;
        }
    }
}
#endif

INCLUDE_ASM("fe/fepopup", getTextBoxWrapSize__12cScreenPopupP7cUITextPCcR8t3Vector);
#ifdef SKIP_ASM
// An ASCII string is not wrapped.
void cScreenPopup::getTextBoxWrapSize(cUIText* pText, const char* pString, t3Vector& vSize)
{
    getTextBoxSize(pText, pString, vSize);
    pText->setAsciiString(pString);
}
#endif

INCLUDE_ASM("fe/fepopup", increaseBoxSize__12cScreenPopupR8t3VectorR5tRect);
#ifdef SKIP_ASM
// Grows the box to the widest line and adds the line's height.
void cScreenPopup::increaseBoxSize(t3Vector& vBox, tRect& rectString)
{
    if (vBox.Vector.X < rectString.W)
    {
        vBox.Vector.X = rectString.W;
    }
    vBox.Vector.Y += rectString.H;
}
#endif

INCLUDE_ASM("fe/fepopup", createConfirmationPopup__12cScreenPopupi);
#ifdef SKIP_ASM
// Pushes a yes/no popup that asks the player to confirm the chosen option.
void cScreenPopup::createConfirmationPopup(int iEntryNum)
{
    cScreenPopup* popup = new ("Confirmation Popup", 0x100, 0) cScreenPopup(mpEngine, this);
    mpConfirmPopup = popup;
    popup->info.setPopupType(ePopupType_2Option);
    popup->info.setPopupOptionNames(0, GetHashValue32("kT_CMNYes"));
    popup->info.setPopupOptionNames(1, GetHashValue32("kT_CMNNo"));
    popup->info.mvOffset = t3Vector(30.0f, 40.0f, 0.0f);
    popup->info.setLayerOffset(miLayerOffset + 3);
    popup->info.setDefaultOption(mtConfirmation[iEntryNum].iDefaultOption);
    popup->info.mtMessage = mtConfirmation[iEntryNum];
    miActiveConfirmation = iEntryNum;
    mpScreen->getEngine()->getStateStack()->pushPopup(mpConfirmPopup);
}
#endif

INCLUDE_ASM("fe/fepopup", adjustLayer__12cScreenPopupi);
#ifdef SKIP_ASM
// Raises every element's draw layer by layer. One drawLayer local for all of them, as in the PSP build.
void cScreenPopup::adjustLayer(int iLayerOffset)
{
    unsigned char drawLayer;
    if (mpBackGroundWhite) {
        drawLayer = mpBackGroundWhite->getDrawLayer();
        mpBackGroundWhite->setDrawLayer(drawLayer + iLayerOffset);
    }
    if (mpBackGroundRed) {
        drawLayer = mpBackGroundRed->getDrawLayer();
        mpBackGroundRed->setDrawLayer(drawLayer + iLayerOffset);
    }
    if (mpBackGroundLarge) {
        drawLayer = mpBackGroundLarge->getDrawLayer();
        mpBackGroundLarge->setDrawLayer(drawLayer + iLayerOffset);
    }
    if (mpBackGroundLargeOutline) {
        drawLayer = mpBackGroundLargeOutline->getDrawLayer();
        mpBackGroundLargeOutline->setDrawLayer(drawLayer + iLayerOffset);
    }
    if (mpBackGroundSmall) {
        drawLayer = mpBackGroundSmall->getDrawLayer();
        mpBackGroundSmall->setDrawLayer(drawLayer + iLayerOffset);
    }
    if (mpBackGroundSmallOutline) {
        drawLayer = mpBackGroundSmallOutline->getDrawLayer();
        mpBackGroundSmallOutline->setDrawLayer(drawLayer + iLayerOffset);
    }
    if (mpBackGroundShadow) {
        drawLayer = mpBackGroundShadow->getDrawLayer();
        mpBackGroundShadow->setDrawLayer(drawLayer + iLayerOffset);
    }
    if (mpBackGroundGreyFade) {
        drawLayer = mpBackGroundGreyFade->getDrawLayer();
        mpBackGroundGreyFade->setDrawLayer(drawLayer + iLayerOffset);
    }
    if (mpBackGroundBlack) {
        drawLayer = mpBackGroundBlack->getDrawLayer();
        mpBackGroundBlack->setDrawLayer(drawLayer + iLayerOffset);
    }
    if (mpMessageText) {
        drawLayer = mpMessageText->getDrawLayer();
        mpMessageText->setDrawLayer(drawLayer + iLayerOffset);
    }
    if (mpTitleText) {
        drawLayer = mpTitleText->getDrawLayer();
        mpTitleText->setDrawLayer(drawLayer + iLayerOffset);
    }
    if (mpPostText) {
        drawLayer = mpPostText->getDrawLayer();
        mpPostText->setDrawLayer(drawLayer + iLayerOffset);
    }
    if (mpEntryText) {
        drawLayer = mpEntryText->getDrawLayer();
        mpEntryText->setDrawLayer(drawLayer + iLayerOffset);
    }
    if (mpStaticBox) {
        drawLayer = mpStaticBox->getDrawLayer();
        mpStaticBox->setDrawLayer(drawLayer + iLayerOffset);
    }
    if (mpEnterBoxBackground) {
        drawLayer = mpEnterBoxBackground->getDrawLayer();
        mpEnterBoxBackground->setDrawLayer(drawLayer + iLayerOffset);
    }
    cUIThing* back = mpScreen->getObjectByHashName(GetHashValue32(D_004A1C50));
    if (back) {
        drawLayer = back->getDrawLayer();
        back->setDrawLayer(drawLayer + iLayerOffset);
    }
    cUIThing* cross = mpScreen->getObjectByHashName(GetHashValue32(D_004A1C58));
    if (cross) {
        drawLayer = cross->getDrawLayer();
        cross->setDrawLayer(drawLayer + iLayerOffset);
    }
    cUIThing* confirm = mpScreen->getObjectByHashName(GetHashValue32(D_004A15E0));
    if (confirm) {
        drawLayer = confirm->getDrawLayer();
        confirm->setDrawLayer(drawLayer + iLayerOffset);
    }
    for (int i = 0; i < 5; i++) {
        if (mpOptions[i]) {
            drawLayer = mpOptions[i]->getDrawLayer();
            mpOptions[i]->setDrawLayer(drawLayer + iLayerOffset);
        }
    }
}
#endif

INCLUDE_ASM("fe/fepopup", setStatic__12cScreenPopupib);
#ifdef SKIP_ASM
// Sets whether option text index is static; it then uses its static colour.
void cScreenPopup::setStatic(int index, bool isStatic)
{
    cUIText* option = mpOptions[index];
    if (option) {
        option->setStatic(isStatic);
        option->setUseStaticColour(true);
    }
}
#endif

INCLUDE_ASM("fe/fepopup", getCurrentlySelected__12cScreenPopup);
#ifdef SKIP_ASM
// The selected button, or the default option while there is no menu.
int cScreenPopup::getCurrentlySelected()
{
    if (!mpMenu) {
        return info.miDefaultOption;
    }
    int selected = mpMenu->mScrollItemCurrent;
    if (meType == ePopupType_EntryBox) {
        return selected;
    }
    return selected - 1;
}
#endif

INCLUDE_RODATA("fe/fepopup", D_00465FA8);

INCLUDE_RODATA("fe/fepopup", D_00465FB8);

INCLUDE_RODATA("fe/fepopup", D_00465FC8);

INCLUDE_RODATA("fe/fepopup", D_00465FD8);

INCLUDE_RODATA("fe/fepopup", D_00465FE8);

INCLUDE_RODATA("fe/fepopup", D_00465FF8);

INCLUDE_RODATA("fe/fepopup", D_00466008);

INCLUDE_RODATA("fe/fepopup", D_00466018);

INCLUDE_RODATA("fe/fepopup", D_00466028);

INCLUDE_RODATA("fe/fepopup", D_00466038);

INCLUDE_RODATA("fe/fepopup", D_00466048);

INCLUDE_RODATA("fe/fepopup", D_00466058);

INCLUDE_RODATA("fe/fepopup", D_00466070);

INCLUDE_RODATA("fe/fepopup", D_00466080);

INCLUDE_RODATA("fe/fepopup", D_00466090);

INCLUDE_RODATA("fe/fepopup", D_00466098);

INCLUDE_RODATA("fe/fepopup", D_004660A8);

INCLUDE_RODATA("fe/fepopup", D_004660B8);

INCLUDE_RODATA("fe/fepopup", D_004660D8);

INCLUDE_RODATA("fe/fepopup", D_004660E8);

INCLUDE_RODATA("fe/fepopup", D_004660F8);

INCLUDE_RODATA("fe/fepopup", D_00466110);

INCLUDE_ASM("fe/fepopup", onWidgetMenu__12cScreenPopupP7cUIMenuUiUi);
#ifdef SKIP_ASM
// Event 5 colours the selected option; the pair's static box is coloured in its place.
int cScreenPopup::onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index)
{
    switch (Event)
    {
    case cUIMenu::kSCROLLCHANGE:
    {
        int selected = pMenu->mScrollItemCurrent;
        for (int i = 0; i < pMenu->mScrollItemNum; i++)
        {
            cUIThing* thing = static_cast<cUIThing*>(pMenu->mList.getByIndex(i));
            if (thing == mpTextBoxPair)
            {
                thing = mpStaticBox;
            }
            if (i == selected)
            {
                thing->setColour(mtHighlightedColor);
            }
            else
            {
                thing->setColour(mtUnhighlightColor);
            }
        }
        break;
    }
    case cUIMenu::kONOPTION:
    case cUIMenu::kONMISC:
        return cUIThing::kDONOTHING;
    case cUIMenu::kONPREVIOUS:
        return mbReceivePrev ? cUIThing::kDEFAULTFRAMEJUMP | cUIThing::kDEFAULTSOUND : 0;
    case cUIMenu::kONNEXT:
        return mbNoEntryOnNext ? 0 : cUIThing::kDEFAULTFRAMEJUMP | cUIThing::kDEFAULTSOUND;
    }
    return cUIThing::kDODEFAULT;
}
#endif

INCLUDE_ASM("fe/fepopup", onWidgetEvent__12cScreenPopupP8cUIThingUi);
#ifdef SKIP_ASM
// The options either ask for a confirmation or report to the parent; the text box opens the keyboard.
void cScreenPopup::onWidgetEvent(cUIThing* pWidget, unsigned int Event)
{
    switch (Event) {
    case cUIState::kONNEXT:
        if (meType != ePopupType_NoButton) {
            bool handled = false;
            mbNoEntryOnNext = false;
            for (int i = 0; i < 5; i++) {
                if (pWidget == mpOptions[i]) {
                    if (mtConfirmation[i].eType) {
                        createConfirmationPopup(i);
                    } else {
                        mpParentState->onPopupEvent(this, i + 15);
                    }
                    handled = true;
                    break;
                }
            }
            if (!handled && pWidget == mpTextBoxPair) {
                mpKeyboard = new ("cKeyboardPopup", 0x100, 0) cKeyboardPopup(getEngine(), this, false, 15);
                mpKeyboard->setMaxCharacters(miMaxCharacters);
                mpScreen->getEngine()->getStateStack()->pushPopup(mpKeyboard);
                if (mpStaticBox) {
                    setTextString(mszStaticText, static_cast<cUIText*>(mpStaticBox));
                }
            }
        } else {
            mbNoEntryOnNext = true;
        }
        break;
    case cUIState::kONPREV:
        if (mbReceivePrev) {
            mpParentState->onPopupEvent(this, 0x14);
        }
        break;
    case cUIState::kONOPTION:
    case cUIState::kONMISC:
        break;
    case cUIState::kONKEYBOARDEND:
        mszInputText = mpKeyboard->mszEditString;
        if (mpEntryText && mszInputText.length()) {
            checkAndFixTextEntry(mpEntryText, mszInputText);
        }
        break;
    default:
        mpParentState->onWidgetEvent(pWidget, Event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/fepopup", hideWidgetSafe__12cScreenPopupP8cUIThing);
#ifdef SKIP_ASM
void cScreenPopup::hideWidgetSafe(cUIThing* pWidget)
{
    if (pWidget)
    {
        pWidget->setVisible(false);
    }
}
#endif

INCLUDE_ASM("fe/fepopup", showWidgetSafe__12cScreenPopupP8cUIThing);
#ifdef SKIP_ASM
void cScreenPopup::showWidgetSafe(cUIThing* pWidget)
{
    if (pWidget)
    {
        pWidget->setVisible(true);
    }
}
#endif

INCLUDE_ASM("fe/fepopup", handleEvent__12cScreenPopupiPv);
#ifdef SKIP_ASM
// A popup passes events on to the state under it.
int cScreenPopup::handleEvent(int msg, void* pParam)
{
    return mpParentState->handleEvent(msg, pParam);
}
#endif

INCLUDE_ASM("fe/fepopup", onUpdate__12cScreenPopup);
#ifdef SKIP_ASM
void cScreenPopup::onUpdate()
{
    if (mbPassUpdate) {
        mpParentState->onUpdate();
    }
    cUIState::onUpdate();
}
#endif

INCLUDE_ASM("fe/fepopup", onRender2D__12cScreenPopup);
#ifdef SKIP_ASM
void cScreenPopup::onRender2D()
{
    cUIState::onRender2D();
}
#endif

INCLUDE_ASM("fe/fepopup", onPopupEvent__12cScreenPopupP8cUIStateUi);
#ifdef SKIP_ASM
// The event numbers have no PSP names.
void cScreenPopup::onPopupEvent(cUIState* pPopup, unsigned int Event)
{
    switch (Event) {
    case 0x15:
        if (pPopup == mpKeyboard) {
            static_cast<cKeyboardPopup*>(pPopup)->setInputText(mszInputText);
            mpKeyboard->setStatic(mszStaticText);
        }
        break;
    case 0xF:
        getEngine()->getStateStack()->pop(1);
        miConfimationReturnCode = miActiveConfirmation + 15;
        break;
    case 0x10:
    case 0x14:
        miConfimationReturnCode = -1;
        getEngine()->getStateStack()->pop(1);
        break;
    case 0x11:
    case 0x12:
    case 0x13:
        getEngine()->getStateStack()->pop(1);
        break;
    case 0x16:
        if (pPopup == mpKeyboard) {
            mpKeyboard = 0;
        }
        if (pPopup == mpConfirmPopup) {
            mpConfirmPopup = 0;
            if (miConfimationReturnCode != -1) {
                mpParentState->onPopupEvent(this, miConfimationReturnCode);
            }
        }
        break;
    }
}
#endif

INCLUDE_ASM("fe/fepopup", checkAndFixTextEntry__12cScreenPopupP7cUITextPCc);
#ifdef SKIP_ASM
// Shows the typed string, cut short with "..." if it doesn't fit the widget.
void cScreenPopup::checkAndFixTextEntry(cUIText* pText, const char* szNewString)
{
    t3Vector scale;
    t3Vector textSize;
    pText->getScale(scale);
    pText->getSize(textSize);
    pText->getFont()->setScale(scale.Vector.X, scale.Vector.Y);
    bool trimmed = false;
    char* buffer = new ("checkAndFixTextEntry", 0x100, 0) char[miMaxCharacters + 4];
    int last = strlen(szNewString) - 1;
    strcpy(buffer, szNewString);
    tRect rect;
    tRect ellipsisRect;
    const char* ellipsis = D_004A1BD0;
    pText->getFont()->textExtent(ellipsis, &ellipsisRect, false);
    pText->getFont()->textExtent(buffer, &rect, false);
    while (textSize.Vector.X - ellipsisRect.W - 1.0f < rect.W) {
        trimmed = true;
        buffer[last] = 0;
        last--;
        pText->getFont()->textExtent(buffer, &rect, false);
    }
    if (trimmed) {
        strcat(buffer, ellipsis);
        pText->setAsciiString(buffer);
    } else {
        pText->setAsciiString(szNewString);
    }
    if (buffer) {
        delete[] buffer;
    }
}
#endif

INCLUDE_ASM("fe/fepopup", clear__13cBuyPopupInfo);
#ifdef SKIP_ASM
void cBuyPopupInfo::clear()
{
    MEM_fill(&mItemType, 0, sizeof(mItemType));
    MEM_fill(&mItemName, 0, sizeof(mItemName));
    MEM_fill(&mQuestion, 0, sizeof(mQuestion));
    mCost = 0;
    mMoney = 0;
    mCreditsLeft = 0;
}
#endif

INCLUDE_RODATA("fe/fepopup", D_004661A0);

INCLUDE_ASM("fe/fepopup", initBuySongByCredit__13cBuyPopupInfoPCci);
#ifdef SKIP_ASM
void cBuyPopupInfo::initBuySongByCredit(const char* songName, int creditsLeft)
{
    setItemType(GetHashValue32("kT_OVRSong"));
    setItemName(songName);
    setQuestion(GetHashValue32("kT_OVRCMNBuySongCredit"));
    setCreditsLeft(creditsLeft);
}
#endif

INCLUDE_ASM("fe/fepopup", initBuySong__13cBuyPopupInfoPCcii);
#ifdef SKIP_ASM
void cBuyPopupInfo::initBuySong(const char* songName, int cost, int money)
{
    setItemType(GetHashValue32("kT_OVRSong"));
    setItemName(songName);
    setQuestion(GetHashValue32("kT_16BuyMusicTrack"));
    setCreditsLeft(-1);
    setCost(cost);
    setCash(money);
}
#endif

INCLUDE_RODATA("fe/fepopup", D_004661B8);

INCLUDE_RODATA("fe/fepopup", D_004661C8);

INCLUDE_RODATA("fe/fepopup", D_004661E0);

INCLUDE_RODATA("fe/fepopup", D_004661F8);

INCLUDE_RODATA("fe/fepopup", D_00466210);

INCLUDE_RODATA("fe/fepopup", D_00466228);

INCLUDE_RODATA("fe/fepopup", D_00466240);

INCLUDE_RODATA("fe/fepopup", D_00466258);

INCLUDE_RODATA("fe/fepopup", D_00466270);

INCLUDE_RODATA("fe/fepopup", D_00466288);

INCLUDE_ASM("fe/fepopup", initBuyReward__13cBuyPopupInfoiPCcii);
#ifdef SKIP_ASM
// Offers a reward for sale; the item type names its kind (3 to 8).
void cBuyPopupInfo::initBuyReward(int kind, const char* name, int cost, int cash)
{
    setItemName(name);
    setQuestion(GetHashValue32("kT_OVRCMNBuyItem"));
    setCreditsLeft(-1);
    setCost(cost);
    setCash(cash);
    switch (kind) {
    case 3:
        setItemType(GetHashValue32("kT_OVRCMNPosterColon"));
        break;
    case 4:
        setItemType(GetHashValue32("kT_OVRCMNCardColon"));
        break;
    case 5:
        setItemType(GetHashValue32("kT_OVRCMNArtColon"));
        break;
    case 6:
        setItemType(GetHashValue32("kT_OVRCMNVideoColon"));
        break;
    case 7:
        setItemType(GetHashValue32("kT_OVRCMNToyColon"));
        break;
    case 8:
        setItemType(GetHashValue32("kT_OVRCMNCheatCharColon"));
        break;
    }
}
#endif

INCLUDE_ASM("fe/fepopup", initBuyBolt__13cBuyPopupInfoPCcii);
#ifdef SKIP_ASM
void cBuyPopupInfo::initBuyBolt(const char* name, int cost, int cash)
{
    setItemType(GetHashValue32("kT_CMNItemColon"));
    setItemName(name);
    setQuestion(GetHashValue32("kT_OVRCMNBuyItem"));
    setCreditsLeft(-1);
    setCost(cost);
    setCash(cash);
}
#endif

INCLUDE_ASM("fe/fepopup", __16cUIStateBuyPopupP9cUIEngineP8cUIStatec);
#ifdef SKIP_ASM
cUIStateBuyPopup::cUIStateBuyPopup(cUIEngine* pEngine, cUIState* pParentState, char userNum)
    : cFEState(pEngine, pParentState)
{
    mHashName = 7;
    mUserNum = userNum;
    cFECustom* custom = static_cast<cFECustom*>(getEngine()->getCustomInterface());
    if (custom) {
        mCtrlBits = custom->getPlayerCtrlMask(userNum);
    }
    mInfo.clear();
}
#endif

INCLUDE_ASM("fe/fepopup", onCreateScreen__16cUIStateBuyPopup);
#ifdef SKIP_ASM
void cUIStateBuyPopup::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("139buy_popup"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}
#endif

INCLUDE_ASM("fe/fepopup", onWidgetCreate__16cUIStateBuyPopupP8cUIThing);
#ifdef SKIP_ASM
// Fills the popup's texts from mInfo and hides the cost or cash group, depending on the credits.
void cUIStateBuyPopup::onWidgetCreate(cUIThing* pWidget)
{
    cUIText* text = static_cast<cUIText*>(pWidget);
    unsigned int hashName = pWidget->getHashName();
    if (hashName == GetHashValue32("item type")) {
        if (mInfo.mItemType.eType == ePopupStringType_Ascii) {
            text->setAsciiString(reinterpret_cast<const char*>(mInfo.mItemType.Data));
        } else if (mInfo.mItemType.eType == ePopupStringType_Unicode) {
            text->setUnicodeString(reinterpret_cast<const unsigned short*>(mInfo.mItemType.Data));
        } else if (mInfo.mItemType.eType == ePopupStringType_ID) {
            text->setUnicodeStringByID(mInfo.mItemType.Data);
        }
    } else if (hashName == GetHashValue32("item name")) {
        if (mInfo.mItemName.eType == ePopupStringType_Ascii) {
            text->setAsciiString(reinterpret_cast<const char*>(mInfo.mItemName.Data));
        } else if (mInfo.mItemName.eType == ePopupStringType_Unicode) {
            text->setUnicodeString(reinterpret_cast<const unsigned short*>(mInfo.mItemName.Data));
        } else if (mInfo.mItemName.eType == ePopupStringType_ID) {
            text->setUnicodeStringByID(mInfo.mItemName.Data);
        }
    } else if (hashName == GetHashValue32("question")) {
        if (mInfo.mQuestion.eType == ePopupStringType_Ascii) {
            text->setAsciiString(reinterpret_cast<const char*>(mInfo.mQuestion.Data));
        } else if (mInfo.mQuestion.eType == ePopupStringType_Unicode) {
            text->setUnicodeString(reinterpret_cast<const unsigned short*>(mInfo.mQuestion.Data));
        } else if (mInfo.mQuestion.eType == ePopupStringType_ID) {
            text->setUnicodeStringByID(mInfo.mQuestion.Data);
        }
    } else if (hashName == GetHashValue32("cost_answer")) {
        if (mInfo.mCreditsLeft <= 0) {
            text->setAsciiString(getDollarString(mInfo.mCost));
        }
    } else if (hashName == GetHashValue32("you have_answer")) {
        if (mInfo.mCreditsLeft <= 0) {
            text->setAsciiString(getDollarString(mInfo.mMoney));
        }
    } else if (hashName == GetHashValue32("credits remain")) {
        if (mInfo.mCreditsLeft > 0) {
            char buffer[16];
            sprintf(buffer, "%d", mInfo.mCreditsLeft);
            text->setAsciiString(buffer);
        }
    } else if (hashName == GetHashValue32("group credit")) {
        if (mInfo.mCreditsLeft <= 0) {
            pWidget->setVisible(false);
        }
    } else if (hashName == GetHashValue32("group cash")) {
        if (mInfo.mCreditsLeft > 0) {
            pWidget->setVisible(false);
        }
    }
}
#endif

INCLUDE_ASM("fe/fepopup", onWidgetMenu__16cUIStateBuyPopupP7cUIMenuUiUi);
#ifdef SKIP_ASM
// Menu events 7 to 9 are handled (0x100); everything else is passed on (0x101).
int cUIStateBuyPopup::onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index)
{
    int result = 0x101;
    if (Event < 10) {
        if (Event < 7) {
            result = 0x101;
        } else {
            return cUIThing::kDEFAULTFRAMEJUMP;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("fe/fepopup", onWidgetEvent__16cUIStateBuyPopupP8cUIThingUi);
#ifdef SKIP_ASM
// Event 5 records whether the chosen widget is the "yes" button.
void cUIStateBuyPopup::onWidgetEvent(cUIThing* pWidget, unsigned int Event)
{
    if (pWidget && Event == cUIState::kONNEXT) {
        if (pWidget->getHashName() == GetHashValue32("yes")) {
            mAccept = true;
        } else {
            mAccept = false;
        }
    }
}
#endif

INCLUDE_ASM("fe/fepopup", initBuyTrick__16cUIStateBuyPopupPCcii);
#ifdef SKIP_ASM
void cUIStateBuyPopup::initBuyTrick(const char* name, int cost, int cash)
{
    mInfo.mCost = cost;
    mInfo.mMoney = cash;
    mInfo.mItemName.Data = reinterpret_cast<int>(name);
    mInfo.mItemName.eType = ePopupStringType_Ascii;
    unsigned int type = GetHashValue32("kT_OVRCMNUbertrick");
    mInfo.mItemType.eType = ePopupStringType_ID;
    mInfo.mItemType.Data = type;
    unsigned int question = GetHashValue32("kT_OVRCMNBuyThisUber");
    mInfo.mQuestion.eType = ePopupStringType_ID;
    mInfo.mQuestion.Data = question;
}
#endif

INCLUDE_ASM("fe/fepopup", initBuyAttributes__16cUIStateBuyPopupiii);
#ifdef SKIP_ASM
void cUIStateBuyPopup::initBuyAttributes(int unknown, int cost, int cash)
{
    mInfo.setItemName("");
    mInfo.setCost(cost);
    mInfo.setCash(cash);
    mInfo.mItemType.Data = GetHashValue32("kT_OVRCMNBuyAttributesColon");
    mInfo.setQuestion("");
    mInfo.mItemType.eType = ePopupStringType_ID;
}
#endif

INCLUDE_RODATA("fe/fepopup", D_004662B8);

INCLUDE_RODATA("fe/fepopup", D_004662C8);

INCLUDE_RODATA("fe/fepopup", D_004662D8);

INCLUDE_RODATA("fe/fepopup", D_004662E8);

INCLUDE_RODATA("fe/fepopup", D_004662F8);

INCLUDE_RODATA("fe/fepopup", D_00466308);

INCLUDE_RODATA("fe/fepopup", D_00466318);

INCLUDE_RODATA("fe/fepopup", D_00466328);

INCLUDE_RODATA("fe/fepopup", D_00466338);

INCLUDE_RODATA("fe/fepopup", D_00466350);

INCLUDE_RODATA("fe/fepopup", D_00466368);

