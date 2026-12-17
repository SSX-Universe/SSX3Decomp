#include "common.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "fe/festatecharequip.h"
#include "fe/fereal.h"
#include "main/ssxapp.h"
#include "ui/uitext.h"
#include "ui/uiinput.h"
#include "ui/uiscreen.h"
#include "ui/uiengine.h"
#include "fe/fepopup.h"
#include "bx/hashname.h"
#include "bx/memman.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"
#include "realmem.h"
#include "be/be.h"
#include "be/beintoption.h"
#include "be/beintbolt.h"
#include "be/beintplayer.h"
#include "be/beintecon.h"
#include "fe/fecustom.h"
#include "fe/fe.h"
#include "be/belibrary.h"
#include "render/graphicsman.h"
#include "ui/uiicon.h"
#include "shape.h"
#include "eamath.h"
#include "confman/cmfe.h"

// getDollarString's result (PSP name: a static of getDollarString there).
extern char FinalString[];
// The "%d" format string, in retail small data (shared, so not a literal here).
extern const char D_004A12C0[];

INCLUDE_RODATA("fe/festatecharequip", D_00460790);

INCLUDE_RODATA("fe/festatecharequip", D_004607A8);

INCLUDE_RODATA("fe/festatecharequip", D_004607B8);

// This unit's .data: the widget names of the six equipment slots and their check marks. The strings are
// .sdata literals of fe/festateoptions ("1" to "6") and of the unplaced piece after fe/festatebigradio's.
extern char D_004A14F8[], D_004A1500[], D_004A1508[], D_004A1510[], D_004A1518[], D_004A1520[];
extern char D_004A18E0[], D_004A18E8[], D_004A18F0[], D_004A18F8[], D_004A1900[], D_004A1908[];
const char* kEquipCheckWidgetNames[6] = { D_004A14F8, D_004A1500, D_004A1508, D_004A1510, D_004A1518, D_004A1520 };
const char* kEquipCheckIconNames[6] = { D_004A18E0, D_004A18E8, D_004A18F0, D_004A18F8, D_004A1900, D_004A1908 };

// The widest scroll position of a row (small data; real name unknown).
int gMaxRowWidth = 3392;

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A18E0[] = "check1";
char D_004A18E8[] = "check2";
char D_004A18F0[] = "check3";
char D_004A18F8[] = "check4";
char D_004A1900[] = "check5";
char D_004A1908[] = "check6";
char D_004A1910[] = "xby";
char D_004A1918[] = "ngcy";
char D_004A1920[] = "heading";
char D_004A1928[] = "1right";
char D_004A1930[] = "2right";
char D_004A1938[] = "bolt01";
char D_004A1940[] = "overbar";
char D_004A1948[] = "points";
char D_004A1950[] = "icon";
char D_004A1958[] = "%s_%s%s";
char D_004A1960[] = "preview";
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
#endif

INCLUDE_ASM("fe/festatecharequip", getDollarString__Fi);
#ifdef SKIP_ASM
// The amount with the currency sign and thousands separator of the chosen language: "$ 1,234", "$ 1.234"
// or "1 234 $". The next call overwrites the string.
const char* getDollarString(int amount)
{
    bool prefix = true;
    char separator = ' ';
    switch (static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option))
                ->getOptions().iLanguage) {
    case 0:
        separator = ',';
        break;
    case 1:
        prefix = false;
        break;
    case 2:
        separator = '.';
        break;
    case 3:
        prefix = false;
        break;
    }
    char n = 0;
    if (prefix) {
        FinalString[0] = '$';
        FinalString[1] = ' ';
        n = 2;
    }
    if (amount < 0) {
        FinalString[n++] = '-';
        amount = -amount;
    }
    char value[32];
    sprintf(value, D_004A12C0, amount);
    char length = strlen(value);
    for (char i = 0; i != length; i++) {
        FinalString[n++] = value[i];
        char left = length - i - 1;
        if (left != 0 && left % 3 == 0) {
            FinalString[n++] = separator;
        }
    }
    if (!prefix) {
        FinalString[n++] = ' ';
        FinalString[n++] = '$';
    }
    FinalString[n] = 0;
    return FinalString;
}
#endif

INCLUDE_ASM("fe/festatecharequip", compareItems__17cFEStateCharEquipPCvT1);
#ifdef SKIP_ASM
int cFEStateCharEquip::compareItems(const void* first, const void* second)
{
    return (*static_cast<tEquipItem* const*>(first))->mSortKey -
           (*static_cast<tEquipItem* const*>(second))->mSortKey;
}
#endif

INCLUDE_ASM("fe/festatecharequip", __17cFEStateCharEquipP9cUIEnginecbT3);
#ifdef SKIP_ASM
cFEStateCharEquip::cFEStateCharEquip(cUIEngine* pEngine, char userNum, bool inStore, bool canSwitchMode)
    : cFEState(pEngine)
{
    mCharPos.Vector.X = -105.0f;
    mCharPos.Vector.Y = -100.0f;
    mCharPos.Vector.Z = -80.0f;
    mBoardPos.Vector.X = cfm_sav::FE_EquipScreen_kBoardFarPosition_X;
    mBoardPos.Vector.Y = cfm_sav::FE_EquipScreen_kBoardFarPosition_Y;
    mBoardPos.Vector.Z = -232.0f;
    mCharPos.Vector.W = 1.0f;
    mBoardPos.Vector.W = 1.0f;
    setHashName(0xE);
    mUserNum = userNum;
    mCtrlBits = static_cast<cFECustom*>(getEngine()->getCustomInterface())->getPlayerCtrlMask(userNum);
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    mCharID = players->getPlayerCharID(mUserNum);
    if (inStore)
        mEquipMode = kEQUIP_STORE;
    else
        mEquipMode = kEQUIP_INVENTORY;
    mNumItems = 0;
    mLargePreviewFileName[0] = 0;
    mIconsLoaded = 0;
    mpTitleText = 0;
    mpHelpText = 0;
    mpButtonHelpText = 0;
    mpButtonHelpIcon = 0;
    mpHeading = 0;
    mpMenu = 0;
    mpMoneyGroup = 0;
    mpBank = 0;
    mpCost = 0;
    mpPointsGroup = 0;
    mpPointsBar = 0;
    mpPointsBarValue = 0;
    mpPointsCost = 0;
    mBoardRotation = 0;
    mLargePreviewDelay = -1;
    mIconsFileIndex = -1;
    mIconTextureID = -1;
    mPreviewTextureFileIndex = -1;
    mPreviewTextureID = -1;
    mOldPreviewTextureID = -1;
    mCameraState = 1;
    MEM_fill(mFolderStack, gRootBoltFolder, sizeof(mFolderStack));
    mCurrentStackPos = 0;
    for (int i = 0; i < 6; i++) {
        mpBoltNameWidgets[i] = 0;
        mpBoltCheckWidgets[i] = 0;
        mRowWidth[i] = 0xFFFE7961;
    }
    mpSmallIconPreviewGroup = 0;
    mpSmallBoltIcon = 0;
    mpLargePreview = 0;
    mpGreenDollarSignElem = getEngine()->getElement(GetHashValue32("dollargreen"));
    mpRedDollarSignElem = getEngine()->getElement(GetHashValue32("dollarred"));
    mpCheckMarkElem = getEngine()->getElement(GetHashValue32("checkbox"));
    mpEmptyBoxElem = getEngine()->getElement(GetHashValue32("empty box"));
    mpPlusElem = 0;
    SSXApp->m_pAptFE->mRiders.setHumanCharacter(mUserNum, mCharID, 1);
    mMoneyAvailable = static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy))
                 ->getMoney(mUserNum, static_cast<eBECharacters>(mCharID));
    cBEBoltInterface* bolts = static_cast<cBEBoltInterface*>(cBE::getBE()->getInterface(kInt_Unknown9));
    bolts->markEquippedSlots(mUserNum, mCharID);
    mCurrentPolyCount = bolts->getEquippedBoltTotal(mUserNum, mCharID);
    mCanSwitchMode = canSwitchMode;
    if (inStore || canSwitchMode) {
        switch (players->getLastHub(cBELibrary::getRiderIndex(mUserNum))) {
        case 0x11:
            mStoreNum = 1;
            break;
        case 0x12:
            mStoreNum = 1;
            break;
        case 0x13:
            mStoreNum = 2;
            break;
        case 0x14:
            mStoreNum = 2;
            break;
        case 0x15:
            mStoreNum = 3;
            break;
        default:
            mStoreNum = 1;
            break;
        }
    } else {
        mStoreNum = -1;
    }
    buildItemList(gRootBoltFolder);
    const char* iconFile = bolts->getIconFile(mCharID);
    mIconsFileIndex = SSXApp->m_pAptFE->mBoltFiles.requestFile(mCharID, iconFile, 9, 1, 0);
}
#endif

INCLUDE_ASM("fe/festatecharequip", _$_17cFEStateCharEquip);
#ifdef SKIP_ASM
cFEStateCharEquip::~cFEStateCharEquip()
{
    if (mIconsFileIndex >= 0) {
        SSXApp->m_pAptFE->mBoltFiles.releaseFile(mCharID, mIconsFileIndex);
        mIconsFileIndex = -1;
    }
    if (mIconTextureID >= 0)
        cGraphicsMan::TheGraphicsMan->RemoveTexture(mIconTextureID);
    mIconTextureID = -1;
    cancelLargePreviewLoad();
    if (mPreviewTextureID >= 0)
        cGraphicsMan::TheGraphicsMan->RemoveTexture(mPreviewTextureID);
    if (mOldPreviewTextureID >= 0)
        cGraphicsMan::TheGraphicsMan->RemoveTexture(mOldPreviewTextureID);
    mOldPreviewTextureID = mPreviewTextureID = -1;
}
#endif

INCLUDE_ASM("fe/festatecharequip", onCreateScreen__17cFEStateCharEquip);
#ifdef SKIP_ASM
void cFEStateCharEquip::onCreateScreen()
{
    cUIEngine* engine = mpEngine;
    cUIScreen* screen = engine->addScreenByHashName(this, GetHashValue32("12equ_char"), 0);
    if (screen)
        screen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    cFERider* rider = SSXApp->m_pAptFE->mRiders.getHuman(mUserNum);
    rider->mDrawLayer = 0x11;
    rider->mAnimateBoard = 0;
    bool loaded = false;
    if (static_cast<unsigned int>(rider->mCharID) < 10 && rider->mDoneLoadingTextures)
        loaded = rider->mCompiledModel != 0;
    if (loaded) {
        cRiderAnim* anim = rider->mpRiderAnim;
        if (anim) {
            anim->reset();
            anim->play(static_cast<tAIAnimID>(0x1B2), false, -1.0f);
        }
    }
    mZoom = 0;
    mPlayerRotation = 0;
    mPan = -1.0f;
    update3DPositions();
    cAudioInterface::bxAudio()->SetFrontEndMusicState(2);
}
#endif

INCLUDE_ASM("fe/festatecharequip", onDestroyScreen__17cFEStateCharEquip);
#ifdef SKIP_ASM
void cFEStateCharEquip::onDestroyScreen()
{
    if (SSXApp->m_pAptFE)
        SSXApp->m_pAptFE->mRiders.getHuman(mUserNum)->mDrawLayer = -1;
    cUIState::onDestroyScreen();
}
#endif

INCLUDE_ASM("fe/festatecharequip", onGainFocus__17cFEStateCharEquipP8cUIState);
#ifdef SKIP_ASM
void cFEStateCharEquip::onGainFocus(cUIState* previous)
{
    bool inStore = mEquipMode == kEQUIP_STORE;
    if (inStore)
        initStorePreview();
    else
        initInventoryPreview();
    updatePolyBar();
    updatePolyEquipPreviewBar(0);
    refreshMenu(1, 1);
    cFEState::onGainFocus(previous);
}
#endif

INCLUDE_ASM("fe/festatecharequip", onLoseFocus__17cFEStateCharEquipP8cUIState);
#ifdef SKIP_ASM
void cFEStateCharEquip::onLoseFocus(cUIState* next)
{
    SSXApp->m_pAptFE->mRiders.getHuman(mUserNum)->setVisible(false);
}
#endif

INCLUDE_ASM("fe/festatecharequip", onWidgetCreate__17cFEStateCharEquipP8cUIThing);
#ifdef SKIP_ASM
void cFEStateCharEquip::onWidgetCreate(cUIThing* widget)
{
    unsigned int hashName = widget->getHashName();
    if (hashName == GetHashValue32("title equip character")) {
        mpTitleText = static_cast<cUIText*>(widget);
        bool inStore = mEquipMode == kEQUIP_STORE;
        if (inStore)
            mpTitleText->setUnicodeStringByID(GetHashValue32("kT_CMNBuyGear"));
        else
            mpTitleText->setUnicodeStringByID(GetHashValue32("kT_CMNEquipGear"));
    } else if (hashName == GetHashValue32("helptext")) {
        mpHelpText = static_cast<cUIText*>(widget);
        widget->setVisible(false);
    } else if (hashName == GetHashValue32("btext5")) {
        mpButtonHelpText = static_cast<cUIText*>(widget);
        if (mCanSwitchMode) {
            bool inStore = mEquipMode == kEQUIP_STORE;
            if (inStore)
                mpButtonHelpText->setUnicodeStringByID(GetHashValue32("kT_CMNEquipGear"));
            else
                mpButtonHelpText->setUnicodeStringByID(GetHashValue32("kT_CMNBuyGear"));
        } else {
            widget->setVisible(false);
        }
    } else if (hashName == GetHashValue32("ps2sq") || hashName == GetHashValue32("xby")
               || hashName == GetHashValue32("ngcy")) {
        mpButtonHelpIcon = widget;
        if (!mCanSwitchMode)
            widget->setVisible(false);
    } else if (hashName == GetHashValue32("heading")) {
        mpHeading = static_cast<cUIText*>(widget);
        updateHeading(gRootBoltFolder);
    } else if (hashName == GetHashValue32("MnuGroups")) {
        mpMenu = static_cast<cUIMenu*>(widget);
        mpMenu->setScrollableMenu(mNumItems);
    } else if (hashName == GetHashValue32("buytotals")) {
        mpMoneyGroup = widget;
        bool inStore = mEquipMode == kEQUIP_STORE;
        if (!inStore)
            widget->setVisible(false);
    } else if (hashName == GetHashValue32("1right")) {
        mpBank = static_cast<cUIText*>(widget);
        updateBankWidget();
    } else if (hashName == GetHashValue32("2right")) {
        mpCost = static_cast<cUIText*>(widget);
        mpCost->setAsciiString("");
    } else if (hashName == GetHashValue32("bolt01")) {
        mpSmallBoltIcon = static_cast<cUIIcon*>(widget);
    } else if (hashName == GetHashValue32("barandpoints")) {
        mpPointsGroup = widget;
        widget->setVisible(false);
    } else if (hashName == GetHashValue32("overbar")) {
        mpPointsBar = widget;
        widget->setVisible(false);
    } else if (hashName == GetHashValue32("overbar2")) {
        mpPointsEquipBar = widget;
        widget->setVisible(false);
    } else if (hashName == GetHashValue32("equip points")) {
        mpPointsBarValue = widget;
    } else if (hashName == GetHashValue32("equip btm left")) {
        mpSmallIconPreviewGroup = widget;
        widget->setVisible(false);
    } else if (hashName == GetHashValue32("points")) {
        mpPointsCost = widget;
        static_cast<cUIText*>(widget)->setAsciiString("");
    } else if (hashName == GetHashValue32("largeshape")) {
        mpLargePreview = static_cast<cUIIcon*>(widget);
        widget->setVisible(false);
    } else {
        for (int i = 0; i < 6; i++) {
            if (hashName == GetHashValue32(kEquipCheckWidgetNames[i])) {
                mpBoltNameWidgets[i] = static_cast<cUIText*>(widget);
                widget->setMiscData(i);
                if (i < mNumItems) {
                    bool inStore = mEquipMode == kEQUIP_STORE;
                    if (inStore)
                        drawBuyRow(i);
                    else
                        drawEquipRow(i);
                } else {
                    mpBoltNameWidgets[i]->setVisible(false);
                }
                return;
            }
            if (hashName == GetHashValue32(kEquipCheckIconNames[i])) {
                mpBoltCheckWidgets[i] = static_cast<cUIIcon*>(widget);
                if (i < mNumItems) {
                    bool inStore = mEquipMode == kEQUIP_STORE;
                    if (inStore)
                        drawBuyRow(i);
                    else
                        drawEquipRow(i);
                } else {
                    widget->setVisible(false);
                }
                return;
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatecharequip", onPopupEvent__17cFEStateCharEquipP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateCharEquip::onPopupEvent(cUIState* popup, unsigned int event)
{
    switch (event) {
    case 0x15:
        if (popup->getHashName() != 7)
            setVisible(false);
        break;
    case 0x16:
        if (!isVisible())
            setVisible(true);
        if (popup->getHashName() == 7 && static_cast<cUIStateBuyPopup*>(popup)->mAccept) {
            updatePrice();
            updateBankWidget();
            if (removeItem(static_cast<unsigned char>(mpMenu->getSelectedIndex())))
                refreshMenu(0, 1);
        }
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatecharequip", onUpdate__17cFEStateCharEquip);
#ifdef SKIP_ASM
void cFEStateCharEquip::onUpdate()
{
    cUIState::onUpdate();
    if (!mIconsLoaded && SSXApp->m_pAptFE->mBoltFiles.isLoaded(mCharID, mIconsFileIndex)) {
        mIconsLoaded = 1;
        updateItemInfo();
    }
    cUIScreen* screen = static_cast<cUIScreen*>(mScreens.first());
    cUIThing* loadingText = screen->getObjectByHashName(GetHashValue32("loading text"));
    if (loadingText) {
        cFERider* rider = SSXApp->m_pAptFE->mRiders.getHuman(mUserNum);
        bool show = false;
        bool inStore = mEquipMode == kEQUIP_STORE;
        if (inStore) {
            if (mPreviewTextureFileIndex >= 0 || mLargePreviewDelay > 0)
                show = true;
        } else {
            show = rider->mVisible;
            show = !show;
        }
        loadingText->setVisible(show);
    }
    updatePreviewLoad();
    update3DPositions();
}
#endif

INCLUDE_ASM("fe/festatecharequip", onInputBegin__17cFEStateCharEquipP8cUIInput);
#ifdef SKIP_ASM
bool cFEStateCharEquip::onInputBegin(cUIInput* input)
{
    bool handled = false;
    bool inStore = mEquipMode == kEQUIP_STORE;
    if (!inStore && (mCameraState == 1 || mCameraState == 4)) {
        if (input->isCamRotate()) {
            mPlayerRotation += input->getCamRotate() * 3.0f;
            while (mPlayerRotation >= 360.0f)
                mPlayerRotation -= 360.0f;
            while (mPlayerRotation < 0.0f)
                mPlayerRotation += 360.0f;
            handled = true;
        }
        if (input->isCamZoom()) {
            mZoom = bracket(0.0f, mZoom + input->getCamZoom() * -0.1f, 1.0f);
            handled = true;
        }
        if (input->isCamPan()) {
            mPan = bracket(-1.0f, mPan + input->getCamPan() * -0.1f, 1.0f);
            handled = true;
        }
    }
    return handled;
}
#endif

INCLUDE_ASM("fe/festatecharequip", onWidgetEvent__17cFEStateCharEquipP8cUIThingUi);
#ifdef SKIP_ASM
// Next opens a folder or buys/equips the item under the cursor, previous goes up a folder or leaves the
// screen, and gaining focus refreshes the preview. Ported from DevvyDont's matching body.
void cFEStateCharEquip::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (!widget)
        return;
    switch (event) {
    case cUIState::kONNEXT: {
        if (!mpMenu)
            return;
        int index = mpMenu->mScrollItemOffset + widget->getMiscData();
        if (index >= mNumItems)
            return;
        tEquipItem* item = mItems[index];
        int folder = item->mId;
        if (item->mFlags & 0x20) {
            mCurrentStackPos++;
            updateHeading(folder);
            mFolderStack[mCurrentStackPos] = folder;
            buildItemList(folder);
            refreshMenu(1, 1);
            if (folder == gEquipCameraFolder)
                mCameraState = 3;
            return;
        }
        if (!(item->mFlags & 4))
            return;
        bool inStore = mEquipMode == kEQUIP_STORE;
        if (inStore) {
            int cost = item->mCost;
            if (cost > 0)
                cost *= 10;
            if (mMoneyAvailable < cost)
                return;
            openBuyPopup(item);
            return;
        }
        cBEBoltInterface* bolts = static_cast<cBEBoltInterface*>(cBE::getBE()->getInterface(kInt_Unknown9));
        if (gMaxRowWidth < mRowWidth[widget->getMiscData()] + mCurrentPolyCount)
            return;
        if (!equipSelectedItem())
            return;
        mCurrentPolyCount = bolts->getEquippedBoltTotal(mUserNum, mCharID);
        refreshMenu(0, 1);
        updatePolyBar();
        updatePolyEquipPreviewBar(mRowWidth[widget->getMiscData()]);
        updateCharacterModel();
        return;
    }
    case cUIState::kONPREV:
        if (mCurrentStackPos > 0) {
            if (mFolderStack[mCurrentStackPos] == gEquipCameraFolder)
                mCameraState = 4;
            updateHeading(mFolderStack[mCurrentStackPos - 1]);
            buildItemList(mFolderStack[mCurrentStackPos - 1]);
            refreshMenu(1, 1);
        } else {
            cFERider* rider = SSXApp->m_pAptFE->mRiders.getHuman(mUserNum);
            rider->mSelected = false;
            rider->mCustomized = true;
            cUIState* previous = getEngine()->getCustomInterface()->getPrevState(this, 0);
            if (previous)
                getEngine()->getStateStack()->push(previous);
        }
        break;
    case cUIState::kONGAINFOCUS: {
        bool inStore = mEquipMode == kEQUIP_STORE;
        if (inStore)
            startLargePreviewLoad(true);
        updateItemInfo();
        break;
    }
    }
}
#endif

INCLUDE_RODATA("fe/festatecharequip", D_004607E8);

INCLUDE_RODATA("fe/festatecharequip", D_004607F8);

INCLUDE_RODATA("fe/festatecharequip", D_00460810);

INCLUDE_RODATA("fe/festatecharequip", D_00460820);

INCLUDE_RODATA("fe/festatecharequip", D_00460830);

INCLUDE_RODATA("fe/festatecharequip", D_00460840);

INCLUDE_RODATA("fe/festatecharequip", D_00460850);

INCLUDE_RODATA("fe/festatecharequip", D_00460860);

INCLUDE_RODATA("fe/festatecharequip", D_00460870);

INCLUDE_RODATA("fe/festatecharequip", D_00460880);

INCLUDE_RODATA("fe/festatecharequip", D_00460890);

INCLUDE_RODATA("fe/festatecharequip", D_004608A0);

INCLUDE_ASM("fe/festatecharequip", onWidgetMenu__17cFEStateCharEquipP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateCharEquip::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item)
{
    int index = item;
    switch (event) {
    case cUIMenu::kSCROLLUP:
    case cUIMenu::kSCROLLDOWN:
        refreshMenu(0, 0);
        return cUIThing::kDEFAULTSOUND;
    case cUIMenu::kISSELECTABLE:
        if (index < mNumItems)
        {
            int flag = mItems[index]->mFlags & 4;
            return flag != 0;
        }
        return cUIThing::kDONOTHING;
    case cUIMenu::kISHIGHLIGHTABLE:
        if (index == 0 || mNumItems == 0 || index < mNumItems)
            return cUIThing::kDEFAULTSOUND;
        return cUIThing::kDONOTHING;
    case cUIMenu::kONNEXT: {
        int selected = static_cast<unsigned char>(mpMenu->getSelectedIndex());
        if (selected < 0)
            return 0x110;
        if (selected < mNumItems) {
            tEquipItem* entry = mItems[selected];
            if (entry->mFlags & 0x20)
                return cUIThing::kDODEFAULT;
            bool inStore = mEquipMode == kEQUIP_STORE;
            if (inStore) {
                int cost = entry->mCost;
                if (cost > 0)
                    cost *= 10;
                // Both outcomes are accepted; retail still compares the price.
                if (cost < mMoneyAvailable)
                    return cUIThing::kDODEFAULT;
                break;
            }
            if (mRowWidth[selected - mpMenu->mScrollItemOffset] + mCurrentPolyCount <= gMaxRowWidth)
                break;
        }
        return 0x110;
    }
    case cUIMenu::kONPREVIOUS:
        if (mCurrentStackPos > 0) {
            mCurrentStackPos--;
            return cUIThing::kDEFAULTSOUND;
        }
        break;
    case cUIMenu::kONOPTION:
        if (mCanSwitchMode) {
            switchEquipMode();
            return cUIThing::kDODEFAULT;
        }
        return cUIThing::kDEFAULTFRAMEJUMP;
    case cUIMenu::kONMISC:
        return cUIThing::kDEFAULTFRAMEJUMP;
    }
    return cUIThing::kDODEFAULT;
}
#endif

INCLUDE_ASM("fe/festatecharequip", getIconID__17cFEStateCharEquipPCc);
#ifdef SKIP_ASM
int cFEStateCharEquip::getIconID(const char* name)
{
    if (mIconsLoaded) {
        void* file = SSXApp->m_pAptFE->mBoltFiles.getData(mCharID, mIconsFileIndex);
        if (file) {
            int count = INLINESHAPE_count(file);
            for (int i = 0; i < count; i++) {
                char shapeName[8];
                SHAPE_name(file, i, shapeName);
                shapeName[4] = 0;
                if (strcmp(shapeName, name) == 0) {
                    SHAPE* shape = static_cast<SHAPE*>(INLINESHAPE_pointer(file, i));
                    if (mIconTextureID == -1)
                        mIconTextureID = cGraphicsMan::TheGraphicsMan->AddTexture(shape, "icon",
                            GM_TEXTYPE_DYNAMIC, true, -1);
                    else
                        cGraphicsMan::TheGraphicsMan->SetNewTextureData(mIconTextureID, shape, true);
                    return mIconTextureID;
                }
            }
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/festatecharequip", updateIconTexturesLoad__17cFEStateCharEquip);
#ifdef SKIP_ASM
void cFEStateCharEquip::updateIconTexturesLoad()
{
    if (!mIconsLoaded && SSXApp->m_pAptFE->mBoltFiles.isLoaded(mCharID, mIconsFileIndex)) {
        mIconsLoaded = 1;
        updateItemInfo();
    }
}
#endif

INCLUDE_ASM("fe/festatecharequip", initInventoryPreview__17cFEStateCharEquip);
#ifdef SKIP_ASM
void cFEStateCharEquip::initInventoryPreview()
{
    if (mpTitleText)
        mpTitleText->setUnicodeStringByID(GetHashValue32("kT_CMNEquipGear"));
    if (mpMoneyGroup)
        mpMoneyGroup->setVisible(false);
    if (mpLargePreview)
        mpLargePreview->setVisible(false);
    if (mpSmallIconPreviewGroup)
        mpSmallIconPreviewGroup->setVisible(true);
    SSXApp->m_pAptFE->mRiders.getHuman(mUserNum)->setVisible(true);
    mCameraState = 1;
}
#endif

INCLUDE_ASM("fe/festatecharequip", initStorePreview__17cFEStateCharEquip);
#ifdef SKIP_ASM
void cFEStateCharEquip::initStorePreview()
{
    if (mpTitleText)
        mpTitleText->setUnicodeStringByID(GetHashValue32("kT_CMNBuyGear"));
    if (mpSmallIconPreviewGroup)
        mpSmallIconPreviewGroup->setVisible(false);
    if (mpPointsGroup)
        mpPointsGroup->setVisible(false);
    SSXApp->m_pAptFE->mRiders.getHuman(mUserNum)->setVisible(false);
    if (mpMoneyGroup)
        mpMoneyGroup->setVisible(true);
}
#endif

INCLUDE_ASM("fe/festatecharequip", switchEquipMode__17cFEStateCharEquip);
#ifdef SKIP_ASM
void cFEStateCharEquip::switchEquipMode()
{
    bool inStore = mEquipMode == kEQUIP_STORE;
    if (inStore) {
        mEquipMode = kEQUIP_INVENTORY;
        initInventoryPreview();
        if (mpButtonHelpText)
            mpButtonHelpText->setUnicodeStringByID(GetHashValue32("kT_CMNBuyGear"));
    } else {
        mEquipMode = kEQUIP_STORE;
        initStorePreview();
        if (mpButtonHelpText)
            mpButtonHelpText->setUnicodeStringByID(GetHashValue32("kT_CMNEquipGear"));
    }
    mCurrentStackPos = 0;
    MEM_fill(mFolderStack, gRootBoltFolder, sizeof(mFolderStack));
    updateHeading(gRootBoltFolder);
    buildItemList(gRootBoltFolder);
    refreshMenu(1, 1);
}
#endif

INCLUDE_ASM("fe/festatecharequip", cancelLargePreviewLoad__17cFEStateCharEquip);
#ifdef SKIP_ASM
void cFEStateCharEquip::cancelLargePreviewLoad()
{
    if (mPreviewTextureFileIndex >= 0)
        SSXApp->m_pAptFE->mBoltFiles.releaseFile(mCharID, mPreviewTextureFileIndex);
    mLargePreviewFileName[0] = 0;
    mPreviewTextureFileIndex = -1;
    mLargePreviewDelay = -1;
}
#endif

INCLUDE_ASM("fe/festatecharequip", startLargePreviewLoad__17cFEStateCharEquipb);
#ifdef SKIP_ASM
void cFEStateCharEquip::startLargePreviewLoad(bool delay)
{
    if (mpMenu) {
        cancelLargePreviewLoad();
        if (mOldPreviewTextureID >= 0)
            cGraphicsMan::TheGraphicsMan->RemoveTexture(mOldPreviewTextureID);
        mOldPreviewTextureID = mPreviewTextureID;
        mPreviewTextureID = -1;
        int index = static_cast<unsigned char>(mpMenu->getSelectedIndex());
        if (index >= 0 && index < mNumItems) {
            const char* name = mItems[index]->mpPreviewName;
            if (name) {
                if (delay)
                    mLargePreviewDelay = 0x14;
                else
                    mLargePreviewDelay = 1;
                const char* file = static_cast<cBEBoltInterface*>(cBE::getBE()->getInterface(kInt_Unknown9))
                                       ->getIconFile(mCharID);
                char* extension = strrchr(file, '.');
                int length = extension - file - 1;
                strncpy(mLargePreviewFileName, file, length);
                mLargePreviewFileName[length] = 0;
                while (*name) {
                    if (*name >= '0' && *name <= '9')
                        break;
                    name++;
                }
                sprintf(mLargePreviewFileName, "%s_%s%s", mLargePreviewFileName, name, extension);
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatecharequip", updatePreviewLoad__17cFEStateCharEquip);
#ifdef SKIP_ASM
void cFEStateCharEquip::updatePreviewLoad()
{
    bool inStore = mEquipMode == kEQUIP_STORE;
    if (inStore) {
        if (mLargePreviewDelay > 0) {
            if (--mLargePreviewDelay == 0) {
                mPreviewTextureFileIndex = SSXApp->m_pAptFE->mBoltFiles.requestFile(mCharID, mLargePreviewFileName, 9, 1, 0);
                mLargePreviewDelay = -1;
            }
        } else if (mPreviewTextureFileIndex >= 0) {
            cFEBoltFileManager* files = &SSXApp->m_pAptFE->mBoltFiles;
            if (files->isLoaded(mCharID, mPreviewTextureFileIndex)) {
                void* file = files->getData(mCharID, mPreviewTextureFileIndex);
                if (file)
                    mPreviewTextureID = cGraphicsMan::TheGraphicsMan->AddTexture(
                        static_cast<SHAPE*>(INLINESHAPE_pointer(file, 0)), "preview",
                        GM_TEXTYPE_DYNAMIC, true, -1);
                else
                    mPreviewTextureID = -1;
                files->releaseFile(mCharID, mPreviewTextureFileIndex);
                mPreviewTextureFileIndex = -1;
                updateItemInfo();
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatecharequip", cancelPreviewLoad__17cFEStateCharEquip);
#ifdef SKIP_ASM
void cFEStateCharEquip::cancelPreviewLoad()
{
    if (SSXApp->m_pAptFE)
        SSXApp->m_pAptFE->mRiders.getHuman(mUserNum)->releaseTextures(0);
}
#endif

INCLUDE_ASM("fe/festatecharequip", updateHelpText__17cFEStateCharEquip);
#ifdef SKIP_ASM
void cFEStateCharEquip::updateHelpText()
{
    if (mpHelpText) {
        mpHelpText->setVisible(false);
        int index = static_cast<unsigned char>(mpMenu->getSelectedIndex());
        if (index < 0 || index >= mNumItems) {
            mpHelpText->setVisible(true);
            bool inStore = mEquipMode == kEQUIP_STORE;
            if (!inStore) {
                if (mCanSwitchMode)
                    mpHelpText->setUnicodeStringByID(GetHashValue32("kT_HELPNoItemsCTM"));
                else
                    mpHelpText->setUnicodeStringByID(GetHashValue32("kT_HELPBuyItemInCTM"));
            } else {
                mpHelpText->setUnicodeStringByID(GetHashValue32("kT_HELPBoughtMaxItems"));
            }
        } else {
            tEquipItem* item = mItems[index];
            if (item->mFlags & 0x20) {
                mpHelpText->setUnicodeStringByID(GetHashValue32("kT_FEHELPChooseCatContinue"));
            } else {
                bool inStore = mEquipMode == kEQUIP_STORE;
                if (inStore) {
                    int cost = item->mCost;
                    if (cost > 0)
                        cost *= 10;
                    if (mMoneyAvailable >= cost)
                        mpHelpText->setUnicodeStringByID(GetHashValue32("kT_FEHELPItemAvailBuy"));
                    else
                        mpHelpText->setUnicodeStringByID(GetHashValue32("kT_129HELPSaveCashItem"));
                } else {
                    cBEProfileLib* career =
                        static_cast<cBEBoltInterface*>(cBE::getBE()->getInterface(kInt_Unknown9))
                            ->getCareer(mUserNum, mCharID);
                    int slot = career->mpBoltsMap[item->mId];
                    tBEProfileSlot* entry = slot >= 0 ? &career->mSlots[slot] : 0;
                    if (!(mCurrentPolyCount + mRowWidth[index - mpMenu->mScrollItemOffset] > gMaxRowWidth)) {
                        // Both sides use the same string; retail still tests the flag.
                        if (entry->Flags & 4)
                            mpHelpText->setUnicodeStringByID(GetHashValue32("kT_FEYourCurrentOutfit"));
                        else
                            mpHelpText->setUnicodeStringByID(GetHashValue32("kT_FEYourCurrentOutfit"));
                    } else {
                        mpHelpText->setUnicodeStringByID(GetHashValue32("kT_FEHELPRemoveItems"));
                    }
                }
            }
            mpHelpText->setVisible(true);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatecharequip", updateItemInfo__17cFEStateCharEquip);
#ifdef SKIP_ASM
void cFEStateCharEquip::updateItemInfo()
{
    bool inStore = mEquipMode == kEQUIP_STORE;
    if (inStore)
        updateBuyInfo();
    else
        updateEquipInfo();
    updateHelpText();
}
#endif

INCLUDE_ASM("fe/festatecharequip", updateEquipInfo__17cFEStateCharEquip);
#ifdef SKIP_ASM
void cFEStateCharEquip::updateEquipInfo()
{
    if (mpMenu) {
        if (mpPointsGroup)
            mpPointsGroup->setVisible(false);
        if (mpSmallBoltIcon)
            mpSmallBoltIcon->setVisible(false);
        if (mpPointsCost)
            mpPointsCost->setVisible(false);
        int index = static_cast<unsigned char>(mpMenu->getSelectedIndex());
        int width = 0;
        if (index < mNumItems) {
            tEquipItem* item = mItems[index];
            if (item->mFlags & 4) {
                if (!(item->mFlags & 0x20)) {
                    mpPointsGroup->setVisible(true);
                    width = mRowWidth[index - mpMenu->mScrollItemOffset];
                    if (mpSmallBoltIcon && item->mpPreviewName && mIconsLoaded) {
                        mpSmallBoltIcon->setVisible(true);
                        mpSmallBoltIcon->setTexture(getIconID(item->mpPreviewName));
                    }
                }
            }
        }
        updatePolyEquipPreviewBar(width);
    }
}
#endif

INCLUDE_ASM("fe/festatecharequip", updateBuyInfo__17cFEStateCharEquip);
#ifdef SKIP_ASM
void cFEStateCharEquip::updateBuyInfo()
{
    if (mpMenu) {
        tEquipItem* item = 0;
        int index = static_cast<unsigned char>(mpMenu->getSelectedIndex());
        if (index >= 0 && index < mNumItems)
            item = mItems[index];
        if (mpLargePreview) {
            mpLargePreview->setVisible(false);
            if (item && mPreviewTextureID >= 0) {
                mpLargePreview->setTexture(mPreviewTextureID);
                mpLargePreview->setVisible(true);
            }
        }
        if (mpCost) {
            mpCost->setVisible(false);
            if (item && !(item->mFlags & 0x20)) {
                int cost = item->mCost;
                if (cost > 0)
                    cost *= 10;
                mpCost->setAsciiString(getDollarString(cost));
                mpCost->setVisible(true);
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatecharequip", updateCharacterModel__17cFEStateCharEquip);
#ifdef SKIP_ASM
void cFEStateCharEquip::updateCharacterModel()
{
    cFERider* rider = SSXApp->m_pAptFE->mRiders.getHuman(mUserNum);
    cBEProfileLib* career = static_cast<cBEBoltInterface*>(cBE::getBE()->getInterface(kInt_Unknown9))
                                ->getCareer(mUserNum, mCharID);
    rider->loadTextures(career, 0, 1);
}
#endif

INCLUDE_ASM("fe/festatecharequip", scrollMenu__17cFEStateCharEquipi);
#ifdef SKIP_ASM
void cFEStateCharEquip::scrollMenu(int delta)
{
    if (!mpMenu)
        return;
    if (delta < -6 || delta > 6) {
        bool inStore = mEquipMode == kEQUIP_STORE;
        if (inStore)
            drawBuyRows();
        else
            drawEquipRows();
        return;
    }
    if (delta < 0) {
        for (int i = 5; i >= -delta; i--) {
            mpBoltNameWidgets[i]->setColour(mpBoltNameWidgets[i + delta]->mColour);
            mpBoltNameWidgets[i]->setUnicodeString(mpBoltNameWidgets[i + delta]->getUnicodeString());
            mpBoltCheckWidgets[i]->setVisible(mpBoltCheckWidgets[i + delta]->isVisible());
        }
        bool inStore = mEquipMode == kEQUIP_STORE;
        if (inStore) {
            for (int i = 0; i < -delta; i++)
                drawBuyRow(i);
        } else {
            for (int i = 0; i < -delta; i++)
                drawEquipRow(i);
        }
    } else if (delta > 0) {
        for (int i = delta; i < 6; i++) {
            mpBoltNameWidgets[i - delta]->setColour(mpBoltNameWidgets[i]->mColour);
            mpBoltNameWidgets[i - delta]->setUnicodeString(mpBoltNameWidgets[i]->getUnicodeString());
            mpBoltCheckWidgets[i - delta]->setVisible(mpBoltCheckWidgets[i]->isVisible());
        }
        bool inStore = mEquipMode == kEQUIP_STORE;
        if (inStore) {
            for (int i = 6 - delta; i < 6; i++)
                drawBuyRow(i);
        } else {
            for (int i = 6 - delta; i < 6; i++)
                drawEquipRow(i);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatecharequip", hasOwnedItems__17cFEStateCharEquipP9cBEBoltDBP13cBEProfileLibi);
#ifdef SKIP_ASM
int cFEStateCharEquip::hasOwnedItems(cBEBoltDB* db, cBEProfileLib* profile, int folder)
{
    tCharBolt* list[525];
    int count = db->listGroupBolts(mCharID, folder, list, -1, 1);
    for (int i = 0; i < count; i++) {
        tCharBolt* bolt = list[i];
        if (bolt->Flags & 4) {
            int slot = profile->mpBoltsMap[bolt->BoltID];
            tBEProfileSlot* entry = slot >= 0 ? &profile->mSlots[slot] : 0;
            if ((entry->Flags & 2) && !(bolt->Flags & 0x20))
                return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/festatecharequip", isFolderSoldOut__17cFEStateCharEquipP9cBEBoltDBP13cBEProfileLibi);
#ifdef SKIP_ASM
int cFEStateCharEquip::isFolderSoldOut(cBEBoltDB* db, cBEProfileLib* profile, int folder)
{
    tCharBolt* list[525];
    int count = db->listGroupBolts(mCharID, folder, list, -1, 1);
    for (int i = 0; i < count; i++) {
        tCharBolt* bolt = list[i];
        if (bolt->Flags & 4) {
            int slot = profile->mpBoltsMap[bolt->BoltID];
            tBEProfileSlot* entry = slot >= 0 ? &profile->mSlots[slot] : 0;
            if (!(entry->Flags & 2) && bolt->StoreID == mStoreNum && !(bolt->Flags & 0x20))
                return 0;
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("fe/festatecharequip", buildItemList__17cFEStateCharEquipi);
#ifdef SKIP_ASM
int cFEStateCharEquip::buildItemList(int folder)
{
    tCharBolt* list[525];
    cBEBoltInterface* bolts = static_cast<cBEBoltInterface*>(cBE::getBE()->getInterface(kInt_Unknown9));
    cBEBoltDB* db = cBEBoltInterface::getBoltDB();
    cBEProfileLib* profile = bolts->getCareer(mUserNum, mCharID);
    int count = db->listGroupBolts(mCharID, folder, list, -1, 0);
    mNumItems = 0;
    MEM_fill(mItems, 0, sizeof(mItems));
    bool inStore = mEquipMode == kEQUIP_STORE;
    if (inStore) {
        for (int i = 0; i < count; i++) {
            tCharBolt* bolt = list[i];
            if (!bolt->mName)
                continue;
            if (!(bolt->Flags & 4)) {
                if (!(bolt->Flags & 0x20))
                    continue;
            }
            tBEProfileSlot* entry = profile->findSlot(bolt->BoltID);
            if (((bolt->Flags & 0x20) && !isFolderSoldOut(db, profile, bolt->BoltID))
                || (!(bolt->Flags & 0x20) && !entry->isOwned()
                    && (mStoreNum == -1 || mStoreNum == bolt->StoreID))) {
                mItems[mNumItems] = reinterpret_cast<tEquipItem*>(bolt);
                mNumItems++;
            }
        }
    } else {
        for (int i = 0; i < count; i++) {
            tCharBolt* bolt = list[i];
            if (!bolt->mName)
                continue;
            if (!(bolt->Flags & 4)) {
                if (!(bolt->Flags & 0x20))
                    continue;
            }
            tBEProfileSlot* entry = profile->findSlot(bolt->BoltID);
            if (!(bolt->Flags & 0x20) ? entry->isOwned() : hasOwnedItems(db, profile, bolt->BoltID)) {
                mItems[mNumItems] = reinterpret_cast<tEquipItem*>(bolt);
                mNumItems++;
            }
        }
    }
    qsort(mItems, mNumItems, sizeof(mItems[0]), compareItems);
    return mNumItems;
}
#endif

INCLUDE_ASM("fe/festatecharequip", removeItem__17cFEStateCharEquipi);
#ifdef SKIP_ASM
int cFEStateCharEquip::removeItem(int index)
{
    if (index >= mNumItems)
        return 0;
    for (int i = index; i < mNumItems - 1; i++)
        mItems[i] = mItems[i + 1];
    mNumItems--;
    mItems[mNumItems] = 0;
    int offset = mpMenu->mScrollItemOffset;
    int selected = mpMenu->mScrollItemCurrent;
    if (mNumItems < offset + 6)
        offset = mNumItems - 6;
    if (!(selected < mNumItems))
        selected = mNumItems - 1;
    if (!(offset > -1))
        offset = 0;
    if (!(selected > -1))
        selected = 0;
    mpMenu->mScrollItemOffset = offset;
    mpMenu->mScrollItemCurrent = selected;
    return 1;
}
#endif

INCLUDE_ASM("fe/festatecharequip", drawEquipRows__17cFEStateCharEquip);
#ifdef SKIP_ASM
int cFEStateCharEquip::drawEquipRows()
{
    int rows = 0;
    for (int i = mpMenu->mScrollItemOffset; rows < 6 && i < mNumItems; i++, rows++)
        drawEquipRow(rows);
    return rows;
}
#endif

INCLUDE_ASM("fe/festatecharequip", drawBuyRows__17cFEStateCharEquip);
#ifdef SKIP_ASM
int cFEStateCharEquip::drawBuyRows()
{
    int rows = 0;
    for (int i = mpMenu->mScrollItemOffset; rows < 6 && i < mNumItems; i++, rows++)
        drawBuyRow(rows);
    return rows;
}
#endif

INCLUDE_ASM("fe/festatecharequip", refreshMenu__17cFEStateCharEquipii);
#ifdef SKIP_ASM
void cFEStateCharEquip::refreshMenu(int reset, int select)
{
    if (mpMenu) {
        for (int i = 0; i < 6; i++) {
            mpBoltNameWidgets[i]->setVisible(false);
            mpBoltCheckWidgets[i]->setVisible(false);
        }
        if (reset) {
            if (mNumItems == 0)
                mpMenu->setScrollableMenu(1);
            else
                mpMenu->setScrollableMenu(mNumItems);
        }
        bool inStore = mEquipMode == kEQUIP_STORE;
        int rows;
        if (inStore)
            rows = drawBuyRows();
        else
            rows = drawEquipRows();
        int row;
        if (rows == 0) {
            mpBoltNameWidgets[0]->setVisible(true);
            mpBoltNameWidgets[0]->setColour(kColourEnabled);
            mpBoltNameWidgets[0]->setUnicodeStringByID(GetHashValue32("kT_FEEmpty"));
            mpMenu->mScrollItemNum = 1;
            mpMenu->mScrollItemOffset = 0;
            row = 0;
            rows = 1;
        } else {
            row = mpMenu->mScrollItemCurrent - mpMenu->mScrollItemOffset;
        }
        if (!(row < rows))
            row = rows - 1;
        if (!(row > -1))
            row = 0;
        if (reset)
            row = 0;
        if (select)
            mpMenu->setSelectedByIndex(mpMenu->mScrollItemOffset + row);
    }
}
#endif

INCLUDE_ASM("fe/festatecharequip", drawEquipRow__17cFEStateCharEquipi);
#ifdef SKIP_ASM
// A slot table copy that starts out empty (retail runs a per-element constructor loop here).
struct tEmptySlot : tBEProfileSlot {
    tEmptySlot()
    {
        BoltID = -1;
        Flags = 0;
    }
};

void cFEStateCharEquip::drawEquipRow(int row)
{
    int offset = mpMenu ? mpMenu->mScrollItemOffset : 0;
    tEquipItem* item = mItems[offset + row];
    cUIText* text = mpBoltNameWidgets[row];
    cUIIcon* icon = mpBoltCheckWidgets[row];
    mRowWidth[row] = 0xFFFE7961;
    const cTextureElement* element = 0;
    if (item->mFlags & 0x20) {
        element = mpPlusElem;
    } else {
        cBEBoltInterface* bolts =
            static_cast<cBEBoltInterface*>(cBE::getBE()->getInterface(kInt_Unknown9));
        cBEProfileLib* career = bolts->getCareer(mUserNum, mCharID);
        int slot = career->mpBoltsMap[item->mId];
        tBEProfileSlot* entry = slot >= 0 ? &career->mSlots[slot] : 0;
        tEmptySlot saved[525];
        MEM_copy(saved, career->mSlots, sizeof(saved));
        int before = bolts->getEquippedBoltTotal(mUserNum, mCharID);
        int owned = entry->Flags & 4;
        if (bolts->setEquipped(mUserNum, mCharID, item->mId, owned == 0)) {
            mRowWidth[row] = bolts->getEquippedBoltTotal(mUserNum, mCharID) - before;
            if (entry->Flags & 4)
                element = mpCheckMarkElem;
            else
                element = mpEmptyBoxElem;
        }
        bolts->setSlots(mUserNum, mCharID, saved);
    }
    if (text) {
        if (item->mFlags & 0x20)
            text->setUnicodeStringByID(GetHashValue32(item->mName));
        else
            text->setAsciiString(item->mName);
        text->setVisible(true);
    }
    if (icon) {
        if (element) {
            icon->setVisible(true);
            icon->setElement(element);
        } else {
            icon->setVisible(false);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatecharequip", drawBuyRow__17cFEStateCharEquipi);
#ifdef SKIP_ASM
void cFEStateCharEquip::drawBuyRow(int row)
{
    int offset = mpMenu ? mpMenu->mScrollItemOffset : 0;
    cUIText* text = mpBoltNameWidgets[row];
    tEquipItem* item = mItems[offset + row];
    cUIIcon* icon = mpBoltCheckWidgets[row];
    const cTextureElement* element;
    if (item->mFlags & 0x20) {
        element = mpPlusElem;
    } else {
        int cost = item->mCost;
        if (cost > 0)
            cost *= 10;
        if (mMoneyAvailable < cost)
            element = mpRedDollarSignElem;
        else
            element = mpGreenDollarSignElem;
    }
    if (text) {
        if (item->mFlags & 0x20)
            text->setUnicodeStringByID(GetHashValue32(item->mName));
        else
            text->setAsciiString(item->mName);
        text->setVisible(true);
    }
    if (icon) {
        if (element) {
            icon->setVisible(true);
            icon->setElement(element);
        } else {
            icon->setVisible(false);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatecharequip", updateBankWidget__17cFEStateCharEquip);
#ifdef SKIP_ASM
void cFEStateCharEquip::updateBankWidget()
{
    if (mpBank)
        mpBank->setAsciiString(getDollarString(mMoneyAvailable));
}
#endif

INCLUDE_ASM("fe/festatecharequip", updateHeading__17cFEStateCharEquipi);
#ifdef SKIP_ASM
void cFEStateCharEquip::updateHeading(int folder)
{
    if (mpHeading) {
        if (folder == gRootBoltFolder) {
            mpHeading->setUnicodeStringByID(GetHashValue32("kT_FECategories"));
        } else {
            tCharBolt* bolt = cBEBoltInterface::getBoltDB()->getBolt(mCharID, folder);
            mpHeading->setUnicodeStringByID(GetHashValue32(bolt->mName));
        }
    }
}
#endif

INCLUDE_ASM("fe/festatecharequip", updatePolyBar__17cFEStateCharEquip);
#ifdef SKIP_ASM
void cFEStateCharEquip::updatePolyBar()
{
    if (mpPointsBar) {
        float position = static_cast<float>(mCurrentPolyCount - 1500) / static_cast<float>(gMaxRowWidth - 1500);
        if (position < 0.0f)
            position = 0.0f;
        mpPointsBar->setVisible(true);
        mpPointsBar->mScale = t3Vector(1.0f, -position, 1.0f);
    }
}
#endif

INCLUDE_ASM("fe/festatecharequip", updatePolyEquipPreviewBar__17cFEStateCharEquipi);
#ifdef SKIP_ASM
void cFEStateCharEquip::updatePolyEquipPreviewBar(int width)
{
    if (mpPointsEquipBar) {
        float fraction = static_cast<float>(mCurrentPolyCount + width - 1500) / static_cast<float>(gMaxRowWidth - 1500);
        if (fraction > 1.0f)
            fraction = 1.0f;
        else if (fraction < 0.0f)
            fraction = 0.0f;
        if (mCurrentPolyCount + width > gMaxRowWidth)
            mpPointsEquipBar->setColour(kInvalidColour);
        else
            mpPointsEquipBar->setColour(kOriginalColour);
        mpPointsEquipBar->setVisible(true);
        mpPointsEquipBar->mScale = t3Vector(1.0f, -fraction, 1.0f);
    }
}
#endif

INCLUDE_ASM("fe/festatecharequip", updatePrice__17cFEStateCharEquip);
#ifdef SKIP_ASM
void cFEStateCharEquip::updatePrice()
{
    tEquipItem* item = mItems[mpMenu->mScrollItemCurrent];
    mMoneyAvailable = static_cast<cBEBoltInterface*>(cBE::getBE()->getInterface(kInt_Unknown9))
                 ->buyBolt(mUserNum, mCharID, item->mId, 1);
}
#endif

INCLUDE_ASM("fe/festatecharequip", equipSelectedItem__17cFEStateCharEquip);
#ifdef SKIP_ASM
bool cFEStateCharEquip::equipSelectedItem()
{
    if (mNumItems <= 0)
        return 0;
    tEquipItem* item = mItems[static_cast<unsigned char>(mpMenu->getSelectedIndex())];
    if (!(item->mFlags & 4))
        return 0;
    cBEBoltInterface* bolts =
        static_cast<cBEBoltInterface*>(cBE::getBE()->getInterface(kInt_Unknown9));
    cBEProfileLib* career = bolts->getCareer(mUserNum, mCharID);
    int slot = career->mpBoltsMap[item->mId];
    tBEProfileSlot* entry = slot >= 0 ? &career->mSlots[slot] : 0;
    int flags = entry->Flags & 4;
    if (bolts->setEquipped(mUserNum, mCharID, item->mId, flags == 0)) {
        bolts->markEquippedSlots(mUserNum, mCharID);
        return 1;
    } else {
        return 0;
    }
}
#endif

INCLUDE_ASM("fe/festatecharequip", printProfile__17cFEStateCharEquipPCc);
#ifdef SKIP_ASM
// Empty in retail (PSP name; it sits at the same place in the PSP build's DWARF order).
void cFEStateCharEquip::printProfile(const char* title) {}
#endif

INCLUDE_ASM("fe/festatecharequip", update3DPositions__17cFEStateCharEquip);
#ifdef SKIP_ASM
// Poses the user's rider and board for the camera state, then points the front-end camera at them. State 1 is the
// close-up (zoom and pan move the rider), 2 the far view, and 3 and 4 ease a fifth of the way toward 2 and 1 each call
// and switch when close. The board spins a degree a call.
void cFEStateCharEquip::update3DPositions()
{
    cFERider* rider = SSXApp->m_pAptFE->mRiders.getHuman(mUserNum);
    if (rider->isLoaded()) {
        tPose pose;
        float zoom = mZoom;
        float pan = mPan * zoom * 65.0f;
        float height = zoom * 320.0f;
        float angle = mPlayerRotation;
        int state = mCameraState;
        if (state == 1) {
            mCharPos = t4Vector(-105.0f, height + -100.0f, pan + -80.0f, 1.0f);
            mBoardPos = t4Vector(cfm_sav::FE_EquipScreen_kBoardFarPosition_X, cfm_sav::FE_EquipScreen_kBoardFarPosition_Y, -232.0f, 1.0f);
        } else if (state == 2) {
            mCharPos = t4Vector(-250.0f, -650.0f, -215.0f, 1.0f);
            mBoardPos = t4Vector(-100.0f, 45.0f, 15.0f, 1.0f);
        } else if (state == 3) {
            t4Vector charTarget(-250.0f, -650.0f, -215.0f, 1.0f);
            t4Vector boardTarget(-100.0f, 45.0f, 15.0f, 1.0f);
            t4Vector charStep = charTarget - mCharPos;
            t4Vector boardStep = boardTarget - mBoardPos;
            mCharPos += charStep * 0.2f;
            mBoardPos += boardStep * 0.2f;
            if (boardStep * boardStep < 0.2f) {
                mCameraState = 2;
            }
        } else if (state == 4) {
            t4Vector charTarget(-105.0f, height + -100.0f, pan + -80.0f, 1.0f);
            t4Vector boardTarget(cfm_sav::FE_EquipScreen_kBoardFarPosition_X, cfm_sav::FE_EquipScreen_kBoardFarPosition_Y, -232.0f, 1.0f);
            t4Vector charStep = charTarget - mCharPos;
            t4Vector boardStep = boardTarget - mBoardPos;
            mCharPos += charStep * 0.2f;
            mBoardPos += boardStep * 0.2f;
            if (charStep * charStep < 0.2f) {
                mCameraState = 1;
            }
        }
        const t4Vector& xAxis = t4Vector::XAxis;
        const t4Vector& yAxis = t4Vector::YAxis;
        const t4Vector& zAxis = t4Vector::ZAxis;
        tquat& rotation = static_cast<tquat&>(pose.Q);
        rotation.Vector.X = 0.0f;
        rotation.Vector.W = 1.0f;
        rotation.Vector.Y = 0.0f;
        rotation.Vector.Z = 0.0f;
        pose.P = mCharPos;
        float zero = 0.0f;
        rotation.rotate(xAxis, zero);
        rotation.rotate(yAxis, zero);
        rotation.rotate(zAxis, deg2rad(angle + 80.0f));
        rider->setPose(pose);
        pose.P = mBoardPos;
        rotation.Vector.W = 1.0f;
        rotation.Vector.X = zero;
        rotation.Vector.Y = zero;
        rotation.Vector.Z = zero;
        mBoardRotation += 1.0f;
        if (mBoardRotation >= 360.0f) {
            mBoardRotation -= 360.0f;
        }
        rotation.rotate(zAxis, deg2rad(245.0f));
        rotation.rotate(yAxis, deg2rad(320.0f));
        rotation.rotate(xAxis, deg2rad(mBoardRotation + 90.0f));
        rider->setBoardPose(pose);
    }
    cFECamera* camera = SSXApp->m_pAptFE->getCamera();
    camera->lookAt(t4Vector(-110.0f, 394.0f, 0.0f, 1.0f), t4Vector(-35.0f, 0.0f, 0.0f, 1.0f));
    camera->View = deg2rad(25.0f);
}
#endif

INCLUDE_ASM("fe/festatecharequip", openBuyPopup__17cFEStateCharEquipP10tEquipItem);
#ifdef SKIP_ASM
void cFEStateCharEquip::openBuyPopup(tEquipItem* item)
{
    cUIStateBuyPopup* popup = new ("cUIStateBuyPopup", 0, 0) cUIStateBuyPopup(mpEngine, this, mUserNum);
    const char* name = item->mName;
    int cost = item->mCost;
    if (cost > 0)
        cost *= 10;
    popup->mInfo.initBuyBolt(name, cost, mMoneyAvailable);
    mpEngine->getStateStack()->pushPopup(popup);
}
#endif

INCLUDE_RODATA("fe/festatecharequip", D_004608D8);

INCLUDE_RODATA("fe/festatecharequip", D_004608F0);

INCLUDE_RODATA("fe/festatecharequip", D_00460908);

INCLUDE_RODATA("fe/festatecharequip", D_00460920);

INCLUDE_RODATA("fe/festatecharequip", D_00460940);

INCLUDE_RODATA("fe/festatecharequip", D_00460958);

INCLUDE_RODATA("fe/festatecharequip", D_00460970);

INCLUDE_RODATA("fe/festatecharequip", D_00460988);

INCLUDE_RODATA("fe/festatecharequip", D_004609A0);

INCLUDE_RODATA("fe/festatecharequip", D_004609B0);


#ifdef SKIP_ASM
// const, and defined after its uses, so they read it from memory as unchanging: the constructor's load of it is
// scheduled ahead of the mLargePreviewFileName byte store, which a non-const read would have to follow.
const int gRootBoltFolder = -1;
int gEquipCameraFolder = 3;
#endif
