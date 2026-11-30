#include "common.h"
#include <stdio.h>
#include <string.h>
#include "fe/festatecharequip.h"
#include "apt/aptfe.h"
#include "main/ssxapp.h"
#include "ui/uitext.h"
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
#include "be/belibrary.h"
#include "render/graphicsman.h"
#include "ui/uiicon.h"
#include "shape.h"

// getDollarString's result (see docs/unnamed_symbols.md).
extern char D_004C6310[];
// The "%d" format string, in retail small data (shared, so not a literal here).
extern const char D_004A12C0[];

INCLUDE_RODATA("fe/festatecharequip", D_004607A8);

INCLUDE_RODATA("fe/festatecharequip", D_004607B8);

INCLUDE_ASM("fe/festatecharequip", getDollarString__Fi);
#ifdef SKIP_ASM
// The amount with the currency sign and thousands separator of the chosen language: "$ 1,234", "$ 1.234"
// or "1 234 $". The next call overwrites the string.
const char* getDollarString(int amount)
{
    bool prefix = true;
    char separator = ' ';
    switch (static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(static_cast<eBE_Interface>(4)))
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
        D_004C6310[0] = '$';
        D_004C6310[1] = ' ';
        n = 2;
    }
    if (amount < 0) {
        D_004C6310[n++] = '-';
        amount = -amount;
    }
    char value[32];
    sprintf(value, D_004A12C0, amount);
    char length = strlen(value);
    for (char i = 0; i != length; i++) {
        D_004C6310[n++] = value[i];
        char left = length - i - 1;
        if (left != 0 && left % 3 == 0) {
            D_004C6310[n++] = separator;
        }
    }
    if (!prefix) {
        D_004C6310[n++] = ' ';
        D_004C6310[n++] = '$';
    }
    D_004C6310[n] = 0;
    return D_004C6310;
}
#endif

INCLUDE_ASM("fe/festatecharequip", func_00198DA0__17cFEStateCharEquipPCvT1);
#ifdef SKIP_ASM
int cFEStateCharEquip::func_00198DA0(const void* first, const void* second)
{
    return (*static_cast<tUnknownEquipItem* const*>(first))->mSortKey -
           (*static_cast<tUnknownEquipItem* const*>(second))->mSortKey;
}
#endif

INCLUDE_ASM("fe/festatecharequip", cFEStateCharEquip_cFEStateCharEquip);

INCLUDE_ASM("fe/festatecharequip", _$_17cFEStateCharEquip);
#ifdef SKIP_ASM
cFEStateCharEquip::~cFEStateCharEquip()
{
    if (mFileSlot >= 0) {
        SSXApp->m_pAptFE->mBoltFiles.func_0019DC20(mCategory, mFileSlot);
        mFileSlot = -1;
    }
    if (mIconTexture >= 0)
        cGraphicsMan::TheGraphicsMan->RemoveTexture(mIconTexture);
    mIconTexture = -1;
    func_0019A498();
    if (mPreviewTexture >= 0)
        cGraphicsMan::TheGraphicsMan->RemoveTexture(mPreviewTexture);
    if (mOldPreviewTexture >= 0)
        cGraphicsMan::TheGraphicsMan->RemoveTexture(mOldPreviewTexture);
    mOldPreviewTexture = mPreviewTexture = -1;
}
#endif

INCLUDE_ASM("fe/festatecharequip", onCreateScreen__17cFEStateCharEquip);
#ifdef SKIP_ASM
void cFEStateCharEquip::onCreateScreen()
{
    cUIEngine* engine = mpEngine;
    cUIScreen* screen = engine->addScreenByHashName(this, GetHashValue32("12equ_char"), 0);
    if (screen)
        screen->playFrame(0, static_cast<cUIThread::tType>(0));
    cFERider* rider = SSXApp->m_pAptFE->mRiders.func_001A0548(mUserNum);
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
    UnknownAA4 = 0;
    UnknownAAC = 0;
    UnknownAA8 = -1.0f;
    func_0019BFE8();
    cAudioInterface::bxAudio()->func_0028F140(2);
}
#endif

INCLUDE_ASM("fe/festatecharequip", onDestroyScreen__17cFEStateCharEquip);
#ifdef SKIP_ASM
void cFEStateCharEquip::onDestroyScreen()
{
    if (SSXApp->m_pAptFE)
        SSXApp->m_pAptFE->mRiders.func_001A0548(mUserNum)->mDrawLayer = -1;
    cUIState::onDestroyScreen();
}
#endif

INCLUDE_ASM("fe/festatecharequip", onGainFocus__17cFEStateCharEquipP8cUIState);
#ifdef SKIP_ASM
void cFEStateCharEquip::onGainFocus(cUIState* previous)
{
    bool equipping = mMode == 1;
    if (equipping)
        func_0019A308();
    else
        func_0019A238();
    func_0019BC90();
    func_0019BD48(0);
    func_0019B618(1, 1);
    cFEState::onGainFocus(previous);
}
#endif

INCLUDE_ASM("fe/festatecharequip", onLoseFocus__17cFEStateCharEquipP8cUIState);
#ifdef SKIP_ASM
void cFEStateCharEquip::onLoseFocus(cUIState* next)
{
    SSXApp->m_pAptFE->mRiders.func_001A0548(mUserNum)->setVisible(false);
}
#endif

INCLUDE_ASM("fe/festatecharequip", cFEStateCharEquip_onWidgetCreate);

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
            func_0019BE80();
            func_0019BBA0();
            if (func_0019B458(static_cast<unsigned char>(mpMenu->getSelectedIndex())))
                func_0019B618(0, 1);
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
    if (!mLoaded && SSXApp->m_pAptFE->mBoltFiles.func_0019E238(mCategory, mFileSlot)) {
        mLoaded = 1;
        func_0019A9B8();
    }
    cUIScreen* screen = static_cast<cUIScreen*>(mScreens.first());
    cUIThing* loadingText = screen->getObjectByHashName(GetHashValue32("loading text"));
    if (loadingText) {
        cFERider* rider = SSXApp->m_pAptFE->mRiders.func_001A0548(mUserNum);
        bool show = false;
        bool equipping = mMode == 1;
        if (equipping) {
            if (mPreviewSlot >= 0 || Unknown95C > 0)
                show = true;
        } else {
            show = rider->mVisible;
            show = !show;
        }
        loadingText->setVisible(show);
    }
    func_0019A638();
    func_0019BFE8();
}
#endif

INCLUDE_ASM("fe/festatecharequip", func_00199A38);

INCLUDE_ASM("fe/festatecharequip", func_00199C28);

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

INCLUDE_ASM("fe/festatecharequip", func_00199F20);

INCLUDE_ASM("fe/festatecharequip", func_0019A098__17cFEStateCharEquipPCc);
#ifdef SKIP_ASM
int cFEStateCharEquip::func_0019A098(const char* name)
{
    if (mLoaded) {
        void* file = SSXApp->m_pAptFE->mBoltFiles.func_0019E2B0(mCategory, mFileSlot);
        if (file) {
            int count = INLINESHAPE_count(file);
            for (int i = 0; i < count; i++) {
                char shapeName[8];
                func_003B3D00(file, i, shapeName);
                shapeName[4] = 0;
                if (strcmp(shapeName, name) == 0) {
                    SHAPE* shape = static_cast<SHAPE*>(INLINESHAPE_pointer(file, i));
                    if (mIconTexture == -1)
                        mIconTexture = cGraphicsMan::TheGraphicsMan->AddTexture(shape, "icon",
                            static_cast<eGMTexLockType>(0), true, -1);
                    else
                        cGraphicsMan::TheGraphicsMan->SetNewTextureData(mIconTexture, shape, true);
                    return mIconTexture;
                }
            }
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/festatecharequip", func_0019A1E0__17cFEStateCharEquip);
#ifdef SKIP_ASM
void cFEStateCharEquip::func_0019A1E0()
{
    if (!mLoaded && SSXApp->m_pAptFE->mBoltFiles.func_0019E238(mCategory, mFileSlot)) {
        mLoaded = 1;
        func_0019A9B8();
    }
}
#endif

INCLUDE_ASM("fe/festatecharequip", func_0019A238__17cFEStateCharEquip);
#ifdef SKIP_ASM
void cFEStateCharEquip::func_0019A238()
{
    if (mpTitleText)
        mpTitleText->setUnicodeStringByID(GetHashValue32("kT_CMNEquipGear"));
    if (Unknown060)
        Unknown060->setVisible(false);
    if (mpPreviewIcon)
        mpPreviewIcon->setVisible(false);
    if (Unknown080)
        Unknown080->setVisible(true);
    SSXApp->m_pAptFE->mRiders.func_001A0548(mUserNum)->setVisible(true);
    UnknownAE0 = 1;
}
#endif

INCLUDE_ASM("fe/festatecharequip", func_0019A308__17cFEStateCharEquip);
#ifdef SKIP_ASM
void cFEStateCharEquip::func_0019A308()
{
    if (mpTitleText)
        mpTitleText->setUnicodeStringByID(GetHashValue32("kT_CMNBuyGear"));
    if (Unknown080)
        Unknown080->setVisible(false);
    if (Unknown06C)
        Unknown06C->setVisible(false);
    SSXApp->m_pAptFE->mRiders.func_001A0548(mUserNum)->setVisible(false);
    if (Unknown060)
        Unknown060->setVisible(true);
}
#endif

INCLUDE_ASM("fe/festatecharequip", func_0019A3D0__17cFEStateCharEquip);
#ifdef SKIP_ASM
void cFEStateCharEquip::func_0019A3D0()
{
    bool equipping = mMode == 1;
    if (equipping) {
        mMode = 0;
        func_0019A238();
        if (mpBuyText)
            mpBuyText->setUnicodeStringByID(GetHashValue32("kT_CMNBuyGear"));
    } else {
        mMode = 1;
        func_0019A308();
        if (mpBuyText)
            mpBuyText->setUnicodeStringByID(GetHashValue32("kT_CMNEquipGear"));
    }
    Unknown120 = 0;
    MEM_fill(Unknown0D0, D_004A11D0, sizeof(Unknown0D0));
    updateHeading(D_004A11D0);
    func_0019B180(D_004A11D0);
    func_0019B618(1, 1);
}
#endif

INCLUDE_ASM("fe/festatecharequip", func_0019A498__17cFEStateCharEquip);
#ifdef SKIP_ASM
void cFEStateCharEquip::func_0019A498()
{
    if (mPreviewSlot >= 0)
        SSXApp->m_pAptFE->mBoltFiles.func_0019DC20(mCategory, mPreviewSlot);
    Unknown960[0] = 0;
    mPreviewSlot = -1;
    Unknown95C = -1;
}
#endif

INCLUDE_ASM("fe/festatecharequip", func_0019A4E8__17cFEStateCharEquipb);
#ifdef SKIP_ASM
void cFEStateCharEquip::func_0019A4E8(bool delay)
{
    if (mpMenu) {
        func_0019A498();
        if (mOldPreviewTexture >= 0)
            cGraphicsMan::TheGraphicsMan->RemoveTexture(mOldPreviewTexture);
        mOldPreviewTexture = mPreviewTexture;
        mPreviewTexture = -1;
        int index = static_cast<unsigned char>(mpMenu->getSelectedIndex());
        if (index >= 0 && index < mNumItems) {
            const char* name = mItems[index]->mpPreviewName;
            if (name) {
                if (delay)
                    Unknown95C = 0x14;
                else
                    Unknown95C = 1;
                char* buffer = Unknown960;
                const char* file = static_cast<cBEBoltInterface*>(cBE::getBE()->getInterface(kInt_Unknown9))
                                       ->func_0014B700(mCategory);
                char* extension = strrchr(file, '.');
                int length = extension - file - 1;
                strncpy(buffer, file, length);
                buffer[length] = 0;
                for (; *name; name++) {
                    if (static_cast<unsigned char>(*name) - '0' < 10u) {
                        sprintf(buffer, "%s_%s%s", buffer, name, extension);
                        break;
                    }
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatecharequip", func_0019A638__17cFEStateCharEquip);
#ifdef SKIP_ASM
void cFEStateCharEquip::func_0019A638()
{
    bool equipping = mMode == 1;
    if (equipping) {
        if (Unknown95C > 0) {
            if (--Unknown95C == 0) {
                mPreviewSlot = SSXApp->m_pAptFE->mBoltFiles.func_0019DA10(mCategory, Unknown960, 9, 1, 0);
                Unknown95C = -1;
            }
        } else if (mPreviewSlot >= 0) {
            tUnknownBoltFileManager* files = &SSXApp->m_pAptFE->mBoltFiles;
            if (files->func_0019E238(mCategory, mPreviewSlot)) {
                void* file = files->func_0019E2B0(mCategory, mPreviewSlot);
                if (file)
                    mPreviewTexture = cGraphicsMan::TheGraphicsMan->AddTexture(
                        static_cast<SHAPE*>(INLINESHAPE_pointer(file, 0)), "preview",
                        static_cast<eGMTexLockType>(0), true, -1);
                else
                    mPreviewTexture = -1;
                files->func_0019DC20(mCategory, mPreviewSlot);
                mPreviewSlot = -1;
                func_0019A9B8();
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatecharequip", func_0019A758__17cFEStateCharEquip);
#ifdef SKIP_ASM
void cFEStateCharEquip::func_0019A758()
{
    if (SSXApp->m_pAptFE)
        SSXApp->m_pAptFE->mRiders.func_001A0548(mUserNum)->func_0019FA78(0);
}
#endif

INCLUDE_ASM("fe/festatecharequip", func_0019A798__17cFEStateCharEquip);
#ifdef SKIP_ASM
void cFEStateCharEquip::func_0019A798()
{
    if (mpHelpText) {
        mpHelpText->setVisible(false);
        int index = static_cast<unsigned char>(mpMenu->getSelectedIndex());
        if (index < 0 || index >= mNumItems) {
            mpHelpText->setVisible(true);
            bool equipping = mMode == 1;
            const char* help;
            if (!equipping) {
                if (UnknownAE4)
                    help = "kT_HELPNoItemsCTM";
                else
                    help = "kT_HELPBuyItemInCTM";
            } else {
                help = "kT_HELPBoughtMaxItems";
            }
            mpHelpText->setUnicodeStringByID(GetHashValue32(help));
        } else {
            tUnknownEquipItem* item = mItems[index];
            if (item->mFlags & 0x20) {
                mpHelpText->setUnicodeStringByID(GetHashValue32("kT_FEHELPChooseCatContinue"));
            } else {
                bool equipping = mMode == 1;
                if (equipping) {
                    int cost = item->mCost;
                    if (cost > 0)
                        cost *= 10;
                    if (mPrice >= cost)
                        mpHelpText->setUnicodeStringByID(GetHashValue32("kT_FEHELPItemAvailBuy"));
                    else
                        mpHelpText->setUnicodeStringByID(GetHashValue32("kT_129HELPSaveCashItem"));
                } else {
                    cBEProfileLib* career =
                        reinterpret_cast<tUnknownBEInterface9*>(cBE::getBE()->getInterface(kInt_Unknown9))
                            ->func_0014AD28(mUserNum, mCategory);
                    int slot = career->Unknown288[item->mId];
                    tBEProfileSlot* entry = slot >= 0 ? &career->Unknown290[slot] : 0;
                    if (!(mScrollValue + mRowWidth[index - mpMenu->mScrollItemOffset] > D_004A18D8)) {
                        // Both sides use the same string; retail still tests the flag.
                        if (entry->Unknown2 & 4)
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

INCLUDE_ASM("fe/festatecharequip", func_0019A9B8__17cFEStateCharEquip);
#ifdef SKIP_ASM
void cFEStateCharEquip::func_0019A9B8()
{
    bool equipping = mMode == 1;
    if (equipping)
        func_0019AB78();
    else
        func_0019AA08();
    func_0019A798();
}
#endif

INCLUDE_ASM("fe/festatecharequip", func_0019AA08__17cFEStateCharEquip);
#ifdef SKIP_ASM
void cFEStateCharEquip::func_0019AA08()
{
    if (mpMenu) {
        if (Unknown06C)
            Unknown06C->setVisible(false);
        if (mpIcon)
            mpIcon->setVisible(false);
        if (Unknown07C)
            Unknown07C->setVisible(false);
        int index = static_cast<unsigned char>(mpMenu->getSelectedIndex());
        int width = 0;
        if (index < mNumItems) {
            tUnknownEquipItem* item = mItems[index];
            if (item->mFlags & 4) {
                if (!(item->mFlags & 0x20)) {
                    Unknown06C->setVisible(true);
                    width = mRowWidth[index - mpMenu->mScrollItemOffset];
                    if (mpIcon && item->mpPreviewName && mLoaded) {
                        mpIcon->setVisible(true);
                        mpIcon->setTexture(func_0019A098(item->mpPreviewName));
                    }
                }
            }
        }
        func_0019BD48(width);
    }
}
#endif

INCLUDE_ASM("fe/festatecharequip", func_0019AB78__17cFEStateCharEquip);
#ifdef SKIP_ASM
void cFEStateCharEquip::func_0019AB78()
{
    if (mpMenu) {
        tUnknownEquipItem* item = 0;
        int index = static_cast<unsigned char>(mpMenu->getSelectedIndex());
        if (index >= 0 && index < mNumItems)
            item = mItems[index];
        if (mpPreviewIcon) {
            mpPreviewIcon->setVisible(false);
            if (item && mPreviewTexture >= 0) {
                mpPreviewIcon->setTexture(mPreviewTexture);
                mpPreviewIcon->setVisible(true);
            }
        }
        if (mpItemCostText) {
            mpItemCostText->setVisible(false);
            if (item && !(item->mFlags & 0x20)) {
                int cost = item->mCost;
                if (cost > 0)
                    cost *= 10;
                mpItemCostText->setAsciiString(getDollarString(cost));
                mpItemCostText->setVisible(true);
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatecharequip", func_0019ACA0__17cFEStateCharEquip);
#ifdef SKIP_ASM
void cFEStateCharEquip::func_0019ACA0()
{
    cFERider* rider = SSXApp->m_pAptFE->mRiders.func_001A0548(mUserNum);
    cBEProfileLib* career = reinterpret_cast<tUnknownBEInterface9*>(cBE::getBE()->getInterface(kInt_Unknown9))
                                ->func_0014AD28(mUserNum, mCategory);
    rider->func_0019FBE0(career, 0, 1);
}
#endif

INCLUDE_ASM("fe/festatecharequip", func_0019AD18);

INCLUDE_ASM("fe/festatecharequip", func_0019AFD0__17cFEStateCharEquipP14cUnknownBoltDBP13cBEProfileLibi);
#ifdef SKIP_ASM
int cFEStateCharEquip::func_0019AFD0(cUnknownBoltDB* db, cBEProfileLib* profile, int folder)
{
    tUnknownCharBolt* list[525];
    int count = db->func_0014D7E8(mCategory, folder, list, -1, 1);
    for (int i = 0; i < count; i++) {
        tUnknownCharBolt* bolt = list[i];
        if (bolt->Unknown34 & 4) {
            int slot = profile->Unknown288[bolt->BoltID];
            tBEProfileSlot* entry = slot >= 0 ? &profile->Unknown290[slot] : 0;
            if ((entry->Unknown2 & 2) && !(bolt->Unknown34 & 0x20))
                return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/festatecharequip", func_0019B098__17cFEStateCharEquipP14cUnknownBoltDBP13cBEProfileLibi);
#ifdef SKIP_ASM
int cFEStateCharEquip::func_0019B098(cUnknownBoltDB* db, cBEProfileLib* profile, int folder)
{
    tUnknownCharBolt* list[525];
    int count = db->func_0014D7E8(mCategory, folder, list, -1, 1);
    for (int i = 0; i < count; i++) {
        tUnknownCharBolt* bolt = list[i];
        if (bolt->Unknown34 & 4) {
            int slot = profile->Unknown288[bolt->BoltID];
            tBEProfileSlot* entry = slot >= 0 ? &profile->Unknown290[slot] : 0;
            if (!(entry->Unknown2 & 2) && bolt->Unknown02[0] == Unknown0CC && !(bolt->Unknown34 & 0x20))
                return 0;
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("fe/festatecharequip", func_0019B180__17cFEStateCharEquipi);

INCLUDE_ASM("fe/festatecharequip", func_0019B458__17cFEStateCharEquipi);
#ifdef SKIP_ASM
int cFEStateCharEquip::func_0019B458(int index)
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

INCLUDE_ASM("fe/festatecharequip", func_0019B518__17cFEStateCharEquip);
#ifdef SKIP_ASM
int cFEStateCharEquip::func_0019B518()
{
    int rows = 0;
    for (int i = mpMenu->mScrollItemOffset; rows < 6 && i < mNumItems; i++, rows++)
        func_0019B7E0(rows);
    return rows;
}
#endif

INCLUDE_ASM("fe/festatecharequip", func_0019B598__17cFEStateCharEquip);
#ifdef SKIP_ASM
int cFEStateCharEquip::func_0019B598()
{
    int rows = 0;
    for (int i = mpMenu->mScrollItemOffset; rows < 6 && i < mNumItems; i++, rows++)
        func_0019BA60(rows);
    return rows;
}
#endif

INCLUDE_ASM("fe/festatecharequip", func_0019B618__17cFEStateCharEquipii);
#ifdef SKIP_ASM
void cFEStateCharEquip::func_0019B618(int reset, int select)
{
    if (mpMenu) {
        for (int i = 0; i < 6; i++) {
            mpRowText[i]->setVisible(false);
            mpRowIcon[i]->setVisible(false);
        }
        if (reset) {
            if (mNumItems == 0)
                mpMenu->setScrollableMenu(1);
            else
                mpMenu->setScrollableMenu(mNumItems);
        }
        bool equipping = mMode == 1;
        int rows;
        if (equipping)
            rows = func_0019B598();
        else
            rows = func_0019B518();
        int row;
        if (rows == 0) {
            mpRowText[0]->setVisible(true);
            mpRowText[0]->setColour(D_004C6708);
            mpRowText[0]->setUnicodeStringByID(GetHashValue32("kT_FEEmpty"));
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

INCLUDE_ASM("fe/festatecharequip", func_0019B7E0__17cFEStateCharEquipi);

INCLUDE_ASM("fe/festatecharequip", func_0019BA60__17cFEStateCharEquipi);
#ifdef SKIP_ASM
void cFEStateCharEquip::func_0019BA60(int row)
{
    int offset = mpMenu ? mpMenu->mScrollItemOffset : 0;
    cUIText* text = mpRowText[row];
    tUnknownEquipItem* item = mItems[offset + row];
    cUIIcon* icon = mpRowIcon[row];
    const cTextureElement* element;
    if (item->mFlags & 0x20) {
        element = mpFolderElement;
    } else {
        int cost = item->mCost;
        if (cost > 0)
            cost *= 10;
        if (mPrice < cost)
            element = mpTooDearElement;
        else
            element = mpAffordElement;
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

INCLUDE_ASM("fe/festatecharequip", func_0019BBA0__17cFEStateCharEquip);
#ifdef SKIP_ASM
void cFEStateCharEquip::func_0019BBA0()
{
    if (mpPriceText)
        mpPriceText->setAsciiString(getDollarString(mPrice));
}
#endif

INCLUDE_ASM("fe/festatecharequip", updateHeading__17cFEStateCharEquipi);
#ifdef SKIP_ASM
void cFEStateCharEquip::updateHeading(int folder)
{
    if (mpHeadingText) {
        if (folder == D_004A11D0) {
            mpHeadingText->setUnicodeStringByID(GetHashValue32("kT_FECategories"));
        } else {
            cUnknownBoltDB* db = cBEBoltInterface::func_0014BDB8();
            mpHeadingText->setUnicodeStringByID(GetHashValue32(db->getBolt(mCategory, folder)->mName));
        }
    }
}
#endif

INCLUDE_ASM("fe/festatecharequip", func_0019BC90__17cFEStateCharEquip);
#ifdef SKIP_ASM
void cFEStateCharEquip::func_0019BC90()
{
    if (mpScrollThumb) {
        float position = static_cast<float>(mScrollValue - 1500) / static_cast<float>(D_004A18D8 - 1500);
        if (position < 0.0f)
            position = 0.0f;
        mpScrollThumb->setVisible(true);
        mpScrollThumb->mScale = t3Vector(1.0f, -position, 1.0f);
    }
}
#endif

INCLUDE_ASM("fe/festatecharequip", func_0019BD48__17cFEStateCharEquipi);
#ifdef SKIP_ASM
void cFEStateCharEquip::func_0019BD48(int width)
{
    if (mpOutfitBar) {
        float fraction = static_cast<float>(mScrollValue + width - 1500) / static_cast<float>(D_004A18D8 - 1500);
        if (fraction > 1.0f)
            fraction = 1.0f;
        else if (fraction < 0.0f)
            fraction = 0.0f;
        if (mScrollValue + width > D_004A18D8)
            mpOutfitBar->setColour(D_004C66E8);
        else
            mpOutfitBar->setColour(D_004C66F8);
        mpOutfitBar->setVisible(true);
        mpOutfitBar->mScale = t3Vector(1.0f, -fraction, 1.0f);
    }
}
#endif

INCLUDE_ASM("fe/festatecharequip", func_0019BE80__17cFEStateCharEquip);
#ifdef SKIP_ASM
void cFEStateCharEquip::func_0019BE80()
{
    tUnknownEquipItem* item = mItems[mpMenu->mScrollItemCurrent];
    mPrice = reinterpret_cast<tUnknownBEInterface9*>(cBE::getBE()->getInterface(kInt_Unknown9))
                 ->func_0014B560(mUserNum, mCategory, item->mId, 1);
}
#endif

INCLUDE_ASM("fe/festatecharequip", func_0019BEE8__17cFEStateCharEquip);
#ifdef SKIP_ASM
bool cFEStateCharEquip::func_0019BEE8()
{
    if (mNumItems <= 0)
        return 0;
    tUnknownEquipItem* item = mItems[static_cast<unsigned char>(mpMenu->getSelectedIndex())];
    if (!(item->mFlags & 4))
        return 0;
    tUnknownBEInterface9* bolts =
        reinterpret_cast<tUnknownBEInterface9*>(cBE::getBE()->getInterface(kInt_Unknown9));
    cBEProfileLib* career = bolts->func_0014AD28(mUserNum, mCategory);
    int slot = career->Unknown288[item->mId];
    tBEProfileSlot* entry = slot >= 0 ? &career->Unknown290[slot] : 0;
    int flags = entry->Unknown2 & 4;
    if (bolts->func_0014AFB0(mUserNum, mCategory, item->mId, flags == 0)) {
        bolts->func_0014AEA8(mUserNum, mCategory);
        return 1;
    } else {
        return 0;
    }
}
#endif

INCLUDE_ASM("fe/festatecharequip", func_0019BFE0__Fv);
#ifdef SKIP_ASM
void func_0019BFE0() {}
#endif

INCLUDE_ASM("fe/festatecharequip", func_0019BFE8__17cFEStateCharEquip);

INCLUDE_ASM("fe/festatecharequip", func_0019C7E8__17cFEStateCharEquipP17tUnknownEquipItem);
#ifdef SKIP_ASM
void cFEStateCharEquip::func_0019C7E8(tUnknownEquipItem* item)
{
    cUIStateBuyPopup* popup = new ("cUIStateBuyPopup", 0, 0) cUIStateBuyPopup(mpEngine, this, mUserNum);
    const char* name = item->mName;
    int cost = item->mCost;
    if (cost > 0)
        cost *= 10;
    popup->mInfo.func_001CAB10(name, cost, mPrice);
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

