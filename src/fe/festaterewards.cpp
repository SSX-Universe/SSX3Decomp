#include "common.h"
#include "ui/uiinput.h"
#include "ustr.h"
#include "main/ssxapp.h"
#include "be/beintoption.h"
#include "fe/felocale.h"
#include "fe/fefullkeyboard.h"
#include <string.h>
#include "bx/hashname.h"
#include "bx/memman.h"
#include "be/bedbreward.h"
#include "ui/uistatestack.h"
#include "fe/festaterewards.h"
#include "be/beintreward.h"
#include "be/be.h"
#include "ui/uitext.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uimenu.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"
#include "fe/fecustom.h"
#include "be/beintplayer.h"
#include "util/bxustr.h"
#include "movie/movieplayer.h"
#include "ui/uiinput.h"

INCLUDE_ASM("fe/festaterewards", handleQuickKeyPress__14cKeyboardPopupi);
#ifdef SKIP_ASM
void cKeyboardPopup::handleQuickKeyPress(int key)
{
    int room = miMaxCharacters - strlen(mszEditString);
    cBEOptionInterface* option = static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option));
    char buffer[64];
    char* message = option->getQuickKeyMessage(key);
    if (message == 0) {
        unsigned short* text =
            SSXApp->getFELocale()->getStringByHash(option->getDefaultQuickKeyMessageHashValue(key));
        if (text) {
            USTR_strcpyW(buffer, text);
        } else {
            buffer[0] = 0;
        }
    } else {
        strcpy(buffer, message);
    }
    buffer[room] = 0;
    strcat(mszEditString, buffer);
    int length = strlen(mszEditString);
    miCursorPos = length - 1;
    if (length - 1 < miMaxCharacters - 1) {
        miCursorPos = length;
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", func_001CE6F0);

INCLUDE_ASM("fe/festaterewards", setChallengeName);

INCLUDE_ASM("fe/festaterewards", setChallengeStats);

INCLUDE_ASM("fe/festaterewards", func_001CED90);

INCLUDE_RODATA("fe/festaterewards", D_00466BB8);

INCLUDE_RODATA("fe/festaterewards", D_00466BD0);

INCLUDE_RODATA("fe/festaterewards", D_00466BE8);

INCLUDE_RODATA("fe/festaterewards", D_00466C00);

INCLUDE_RODATA("fe/festaterewards", D_00466C10);

INCLUDE_RODATA("fe/festaterewards", D_00466C20);

INCLUDE_RODATA("fe/festaterewards", D_00466C30);

INCLUDE_RODATA("fe/festaterewards", D_00466C40);

INCLUDE_RODATA("fe/festaterewards", D_00466C50);

INCLUDE_RODATA("fe/festaterewards", D_00466C60);

INCLUDE_RODATA("fe/festaterewards", D_00466C70);

INCLUDE_RODATA("fe/festaterewards", D_00466C80);

INCLUDE_RODATA("fe/festaterewards", D_00466C90);

INCLUDE_RODATA("fe/festaterewards", D_00466CA8);

INCLUDE_RODATA("fe/festaterewards", D_00466CB8);

INCLUDE_RODATA("fe/festaterewards", D_00466CC8);

INCLUDE_RODATA("fe/festaterewards", D_00466CE0);

INCLUDE_RODATA("fe/festaterewards", D_00466CF8);

INCLUDE_RODATA("fe/festaterewards", D_00466D10);

INCLUDE_RODATA("fe/festaterewards", D_00466D28);

INCLUDE_RODATA("fe/festaterewards", D_00466D38);

INCLUDE_RODATA("fe/festaterewards", D_00466D50);

INCLUDE_ASM("fe/festaterewards", func_001CEEA0);

INCLUDE_ASM("fe/festaterewards", onCreateScreen__25cFEStateRewardGalleryBase);
#ifdef SKIP_ASM
void cFEStateRewardGalleryBase::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("129 rewardgallery"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    for (int i = 0; i < 180; i++) {
        mIcons[i].mName[0] = 0;
        mIcons[i].mID = -1;
    }
    mNumIcons = 0;
    func_001D0180();
    if (((mLoadingState >> 3) & 1) == 0) {
        func_001CFE60();
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", func_001CF168);

INCLUDE_ASM("fe/festaterewards", func_001CF238);

INCLUDE_ASM("fe/festaterewards", func_001CF270);

INCLUDE_RODATA("fe/festaterewards", D_00466D88);

INCLUDE_RODATA("fe/festaterewards", D_00466DA0);

INCLUDE_RODATA("fe/festaterewards", D_00466DB0);

INCLUDE_RODATA("fe/festaterewards", D_00466DC0);

INCLUDE_RODATA("fe/festaterewards", D_00466DD8);

INCLUDE_RODATA("fe/festaterewards", D_00466DE8);

INCLUDE_RODATA("fe/festaterewards", D_00466DF8);

INCLUDE_RODATA("fe/festaterewards", D_00466E08);

INCLUDE_RODATA("fe/festaterewards", D_00466E18);

INCLUDE_RODATA("fe/festaterewards", D_00466E30);

INCLUDE_RODATA("fe/festaterewards", D_00466E40);

INCLUDE_RODATA("fe/festaterewards", D_00466E50);

INCLUDE_RODATA("fe/festaterewards", D_00466E60);

INCLUDE_RODATA("fe/festaterewards", D_00466E70);

INCLUDE_RODATA("fe/festaterewards", D_00466E88);

INCLUDE_RODATA("fe/festaterewards", D_00466EA0);

INCLUDE_RODATA("fe/festaterewards", D_00466EB0);

INCLUDE_RODATA("fe/festaterewards", D_00466EC0);

INCLUDE_RODATA("fe/festaterewards", D_00466ED0);

INCLUDE_RODATA("fe/festaterewards", D_00466EE8);

INCLUDE_RODATA("fe/festaterewards", D_00466EF8);

INCLUDE_RODATA("fe/festaterewards", D_00466F10);

INCLUDE_RODATA("fe/festaterewards", D_00466F20);

INCLUDE_RODATA("fe/festaterewards", D_00466F30);

INCLUDE_ASM("fe/festaterewards", cFEStateRewardGalleryBase_onWidgetCreate);

INCLUDE_ASM("fe/festaterewards", func_001CFD18);

INCLUDE_ASM("fe/festaterewards", func_001CFDD0);

INCLUDE_ASM("fe/festaterewards", func_001CFE60__25cFEStateRewardGalleryBase);

INCLUDE_ASM("fe/festaterewards", func_001CFF10);

INCLUDE_ASM("fe/festaterewards", func_001CFFF8);

INCLUDE_ASM("fe/festaterewards", func_001D00C0);

INCLUDE_ASM("fe/festaterewards", func_001D0180__25cFEStateRewardGalleryBase);

INCLUDE_ASM("fe/festaterewards", func_001D0238);

INCLUDE_ASM("fe/festaterewards", func_001D0320);

INCLUDE_ASM("fe/festaterewards", showReward__25cFEStateRewardGalleryBase);
#ifdef SKIP_ASM
// Opens the selected reward in a popup: a picture preview, or a player for a video.
void cFEStateRewardGalleryBase::showReward()
{
    cUIState* popup = 0;
    const void* reward = unknownSlot34();
    switch (mRewardType) {
    case 3:
    case 4:
    case 5:
    case 7: {
        cFEStatePreviewReward* preview =
            new ("cFEStatePreviewReward", 0, 0) cFEStatePreviewReward(getEngine(), this, mUserNum);
        popup = preview;
        preview->setReward(mRewardType, reward);
        break;
    }
    case 6: {
        cFEStateVideoPlayer* player =
            new ("cFEStateVideoPlayer", 0, 0) cFEStateVideoPlayer(getEngine(), this, mUserNum);
        popup = player;
        player->setVideoSourceFiles(static_cast<const tVideoInfo*>(reward)->mpVideoFileName, 0);
        break;
    }
    }
    if (popup) {
        getEngine()->getStateStack()->pushPopup(popup);
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", func_001D0510);

INCLUDE_ASM("fe/festaterewards", func_001D05F0);

INCLUDE_ASM("fe/festaterewards", cFEStateRewardGalleryBase_updateHelpText);

INCLUDE_ASM("fe/festaterewards", cFEStateRewardGalleryBase_updateRow);

INCLUDE_ASM("fe/festaterewards", func_001D0B00);

INCLUDE_ASM("fe/festaterewards", func_001D0BC8__25cFEStateRewardGalleryBase);
#ifdef SKIP_ASM
// Writes the "page x of y" line (blank without the localised format) and shows the shoulder button prompts
// when there is more than one page.
void cFEStateRewardGalleryBase::func_001D0BC8()
{
    if (mpPageNumberText) {
        cUILocaleInterface* locale = mpScreen->getEngine()->getLocaleInterface();
        if (locale) {
            unsigned short* format = locale->getStringByHash(GetHashValue32("kT_OVRCMNPageOf"));
            if (format) {
                unsigned short text[104];
                int numPages = (mNumRows + mMaxRewardRows - 1) / mMaxRewardRows;
                int page = (mFirstVisibleRow + mMaxRewardRows - 1) / mMaxRewardRows + 1;
                sprintf(text, format, page, numPages);
                mpPageNumberText->setUnicodeString(text);
                cUIThing* prompt = mpScreen->getObjectByHashName(GetHashValue32("R1_ps2"));
                if (prompt) {
                    prompt->setVisible(numPages >= 2);
                }
                prompt = mpScreen->getObjectByHashName(GetHashValue32("L1_ps2"));
                if (prompt) {
                    prompt->setVisible(numPages >= 2);
                }
                return;
            }
        }
        mpPageNumberText->setAsciiString("");
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", func_001D0D30);

INCLUDE_ASM("fe/festaterewards", func_001D0E78);

INCLUDE_ASM("fe/festaterewards", func_001D0EB8);

INCLUDE_ASM("fe/festaterewards", func_001D0F30);

INCLUDE_ASM("fe/festaterewards", func_001D10A8);

INCLUDE_ASM("fe/festaterewards", func_001D1128);

INCLUDE_ASM("fe/festaterewards", func_001D1198);

INCLUDE_ASM("fe/festaterewards", func_001D11A8);

INCLUDE_ASM("fe/festaterewards", func_001D11F8);

INCLUDE_ASM("fe/festaterewards", func_001D1290);

INCLUDE_ASM("fe/festaterewards", func_001D12C8);

INCLUDE_ASM("fe/festaterewards", func_001D1330);

INCLUDE_ASM("fe/festaterewards", func_001D1340);

INCLUDE_ASM("fe/festaterewards", func_001D1390);

INCLUDE_ASM("fe/festaterewards", func_001D1428);

INCLUDE_ASM("fe/festaterewards", func_001D1460);

INCLUDE_ASM("fe/festaterewards", func_001D14C8);

INCLUDE_ASM("fe/festaterewards", func_001D14D8);

INCLUDE_ASM("fe/festaterewards", func_001D1528);

INCLUDE_ASM("fe/festaterewards", func_001D15C0);

INCLUDE_ASM("fe/festaterewards", func_001D15F8);

INCLUDE_ASM("fe/festaterewards", func_001D1660);

INCLUDE_ASM("fe/festaterewards", func_001D1670);

INCLUDE_ASM("fe/festaterewards", func_001D16C0);

INCLUDE_ASM("fe/festaterewards", func_001D1758);

INCLUDE_ASM("fe/festaterewards", func_001D1790);

INCLUDE_ASM("fe/festaterewards", func_001D17F8);

INCLUDE_ASM("fe/festaterewards", func_001D1808);

INCLUDE_ASM("fe/festaterewards", func_001D1858);

INCLUDE_ASM("fe/festaterewards", func_001D18F0);

INCLUDE_ASM("fe/festaterewards", func_001D1928);

INCLUDE_ASM("fe/festaterewards", func_001D1990);

INCLUDE_ASM("fe/festaterewards", func_001D1A28);

INCLUDE_ASM("fe/festaterewards", func_001D1A60);

INCLUDE_ASM("fe/festaterewards", __21cFEStatePreviewRewardP9cUIEngineP8cUIStatec);
#ifdef SKIP_ASM
cFEStatePreviewReward::cFEStatePreviewReward(cUIEngine* engine, cUIState* parentState, char userNum)
    : cUIState(engine, parentState)
{
    mHashName = 48;
    mUserNum = userNum;
    mCtrlBits = static_cast<cFECustom*>(getEngine()->getCustomInterface())->getPlayerCtrlMask(userNum);
    for (int i = 0; i < 3; i++) {
        mpIcon[i] = 0;
        mpGroup[i] = 0;
    }
    mpReward = 0;
    mCharID = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))
                  ->getPlayerCharID(mUserNum);
    mRewardType = -1;
    mTextureFileIndex = -1;
    mTextureID = -1;
    mOrientation = -1;
}
#endif

INCLUDE_ASM("fe/festaterewards", func_001D1B68);

INCLUDE_ASM("fe/festaterewards", onCreateScreen__21cFEStatePreviewReward);
#ifdef SKIP_ASM
// The menu on this screen has its direction sound turned off.
void cFEStatePreviewReward::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("130rewardposter"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("Menu")));
    if (menu) {
        menu->mDisableDirSound = true;
    }
}
#endif

INCLUDE_RODATA("fe/festaterewards", D_00466F78);

INCLUDE_RODATA("fe/festaterewards", D_00466F90);

INCLUDE_RODATA("fe/festaterewards", D_00466FB0);

INCLUDE_RODATA("fe/festaterewards", D_00466FC8);

INCLUDE_RODATA("fe/festaterewards", D_00466FE0);

INCLUDE_RODATA("fe/festaterewards", D_00466FF8);

INCLUDE_RODATA("fe/festaterewards", D_00467010);

INCLUDE_RODATA("fe/festaterewards", D_00467028);

INCLUDE_RODATA("fe/festaterewards", D_00467040);

INCLUDE_RODATA("fe/festaterewards", D_00467050);

INCLUDE_RODATA("fe/festaterewards", D_00467060);

INCLUDE_RODATA("fe/festaterewards", D_00467070);

INCLUDE_RODATA("fe/festaterewards", D_00467098);

INCLUDE_RODATA("fe/festaterewards", D_004670C8);

INCLUDE_RODATA("fe/festaterewards", D_004670F0);

INCLUDE_RODATA("fe/festaterewards", D_00467118);

INCLUDE_RODATA("fe/festaterewards", D_00467140);

INCLUDE_RODATA("fe/festaterewards", D_00467150);

INCLUDE_RODATA("fe/festaterewards", D_00467160);

INCLUDE_RODATA("fe/festaterewards", D_00467170);

INCLUDE_RODATA("fe/festaterewards", D_00467188);

INCLUDE_RODATA("fe/festaterewards", D_00467198);

INCLUDE_RODATA("fe/festaterewards", D_004671A8);

INCLUDE_RODATA("fe/festaterewards", D_004671C0);

INCLUDE_ASM("fe/festaterewards", cFEStatePreviewReward_onWidgetCreate);

INCLUDE_ASM("fe/festaterewards", func_001D1F78);

INCLUDE_ASM("fe/festaterewards", func_001D1FB0);

INCLUDE_ASM("fe/festaterewards", func_001D1FF0);

INCLUDE_ASM("fe/festaterewards", setReward__21cFEStatePreviewRewardiPCv);
#ifdef SKIP_ASM
// Reward types 3, 4, 5 and 7 are pictures. Which picture struct goes with which type value is inferred from their
// order (no PSP evidence); all four share one layout, so the code is the same either way.
void cFEStatePreviewReward::setReward(int rewardType, const void* reward)
{
    mRewardType = rewardType;
    mpReward = reward;
    switch (rewardType) {
    case 3:
        func_001D2150(static_cast<const tPosterInfo*>(reward)->mpTextureFileName);
        break;
    case 4:
        func_001D2150(static_cast<const tTradingCardInfo*>(reward)->mpTextureFileName);
        break;
    case 5:
        func_001D2150(static_cast<const tConceptArtInfo*>(reward)->mpTextureFileName);
        break;
    case 7:
        func_001D2150(static_cast<const tToyInfo*>(reward)->mpTextureFileName);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", func_001D2150__21cFEStatePreviewRewardPCc);

INCLUDE_ASM("fe/festaterewards", func_001D2198);

INCLUDE_ASM("fe/festaterewards", __19cFEStateVideoPlayerP9cUIEngineP8cUIStatec);
#ifdef SKIP_ASM
cFEStateVideoPlayer::cFEStateVideoPlayer(cUIEngine* engine, cUIState* parentState, char userNum)
    : cUIState(engine, parentState)
{
    mUserNum = userNum;
    mVideoFileName[0] = 0;
    mAudioFileName[0] = 0;
    mUpdatedOnce = false;
    mRenderOnce = false;
    mStopPending = false;
    mpMoviePlayer = 0;
    setHashName(6); // retail stores the number 6, not a hash
    mInterruptible = true;
    // Retail forms both buffer addresses before the call.
    const char* videoFileName = mVideoFileName;
    const char* audioFileName = mAudioFileName;
    mOptions.SetDefaults();
    mOptions.sVideoFileName = videoFileName;
    mOptions.sAudioFileName = audioFileName;
}
#endif

INCLUDE_ASM("fe/festaterewards", _$_19cFEStateVideoPlayer);

INCLUDE_ASM("fe/festaterewards", onCreateScreen__19cFEStateVideoPlayer);
#ifdef SKIP_ASM
void cFEStateVideoPlayer::onCreateScreen()
{
    mpMoviePlayer = new ("MoviePlayer", 0, 0) cMoviePlayer;
    func_001D25E8();
}
#endif

INCLUDE_ASM("fe/festaterewards", onDestroyScreen__19cFEStateVideoPlayer);
#ifdef SKIP_ASM
void cFEStateVideoPlayer::onDestroyScreen()
{
    if (mpMoviePlayer != 0) {
        delete mpMoviePlayer;
    }
    mpMoviePlayer = 0;
}
#endif

INCLUDE_ASM("fe/festaterewards", onRender2D__19cFEStateVideoPlayer);
#ifdef SKIP_ASM
void cFEStateVideoPlayer::onRender2D()
{
    if (mpMoviePlayer != 0) {
        mRenderOnce = true;
        mpMoviePlayer->asyncRender(false);
    }
    cUIState::onRender2D();
}
#endif

INCLUDE_ASM("fe/festaterewards", onUpdate__19cFEStateVideoPlayer);
#ifdef SKIP_ASM
void cFEStateVideoPlayer::onUpdate()
{
    if (mpMoviePlayer != 0) {
        mUpdatedOnce = true;
        mpMoviePlayer->asyncUpdate();
        if ((mStopPending && mRenderOnce) || mpMoviePlayer->mbMovieFinished) {
            func_001D2638();
        }
    }
    cUIState::onUpdate();
}
#endif

INCLUDE_ASM("fe/festaterewards", onInputBegin__19cFEStateVideoPlayerP8cUIInput);
#ifdef SKIP_ASM
bool cFEStateVideoPlayer::onInputBegin(cUIInput* input)
{
    if (mInterruptible) {
        if (input->isNext() || input->isPrevious()) {
            mStopPending = true;
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("fe/festaterewards", setVideoSourceFiles__19cFEStateVideoPlayerPCcT1);
#ifdef SKIP_ASM
void cFEStateVideoPlayer::setVideoSourceFiles(const char* videoFileName, const char* audioFileName)
{
    strcpy(mVideoFileName, videoFileName);
    if (audioFileName) {
        strcpy(mAudioFileName, audioFileName);
    } else {
        mAudioFileName[0] = 0;
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", func_001D25E8__19cFEStateVideoPlayer);

INCLUDE_ASM("fe/festaterewards", func_001D2638__19cFEStateVideoPlayer);

INCLUDE_ASM("fe/festaterewards", cFEStateMountainRoom_cFEStateMountainRoom);

INCLUDE_ASM("fe/festaterewards", func_001D28F8);

INCLUDE_ASM("fe/festaterewards", onCreateScreen__20cFEStateMountainRoom);
#ifdef SKIP_ASM
// Numbers the three peaks. func_0028F140(7) changes the music state.
void cFEStateMountainRoom::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("125mountainroom"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cUIText* number1 = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("Numb 1")));
    if (number1) {
        number1->setAsciiString("1");
    }
    cUIText* number2 = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("Numb 2")));
    if (number2) {
        number2->setAsciiString("2");
    }
    cUIText* number3 = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("Numb 3")));
    if (number3) {
        number3->setAsciiString("3");
    }
    cAudioInterface::bxAudio()->func_0028F140(7);
}
#endif

INCLUDE_ASM("fe/festaterewards", func_001D2A90);

INCLUDE_ASM("fe/festaterewards", cFEStateMountainRoom_onWidgetCreate);

INCLUDE_ASM("fe/festaterewards", func_001D2EA0);

INCLUDE_ASM("fe/festaterewards", func_001D2F40);

INCLUDE_ASM("fe/festaterewards", onWidgetEvent__20cFEStateMountainRoomP8cUIThingUi);
#ifdef SKIP_ASM
// Accept moves to the state for the chosen item (item 0 is handled by func_001D32E0), back returns, and
// event 1 shows the item's help line.
void cFEStateMountainRoom::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget == 0) {
        return;
    }
    switch (event) {
    case 5:
        if (widget->getMiscData() == 0) {
            func_001D32E0();
        } else {
            cUIState* next = getEngine()->getCustomInterface()->getNextState(this, widget->getMiscData() - 1);
            getEngine()->getStateStack()->push(next);
        }
        break;
    case 6: {
        cUIState* prev = getEngine()->getCustomInterface()->getPrevState(this, widget->getMiscData());
        if (prev != 0) {
            getEngine()->getStateStack()->push(prev);
        }
        break;
    }
    case 1:
        if (mpHelpText != 0) {
            unsigned int hash = 0;
            switch (widget->getMiscData()) {
            case 0:
                hash = GetHashValue32("kT_HELPViewPass");
                break;
            case 1:
                hash = GetHashValue32("kT_HELPViewTrophies");
                break;
            case 2:
                if (mPeakNum > 0) {
                    hash = GetHashValue32("kT_HELPViewTrophies");
                } else {
                    hash = GetHashValue32("kT_MAPHELPLockedPeak2");
                }
                break;
            case 3:
                if (mPeakNum > 1) {
                    hash = GetHashValue32("kT_HELPViewTrophies");
                } else {
                    hash = GetHashValue32("kT_MAPHELPLockedPeak3");
                }
                break;
            }
            mpHelpText->setVisible(true);
            mpHelpText->setUnicodeStringByID(hash);
        }
        break;
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", func_001D3120);

INCLUDE_ASM("fe/festaterewards", func_001D3160);

INCLUDE_ASM("fe/festaterewards", func_001D31C0);

INCLUDE_ASM("fe/festaterewards", func_001D32E0__20cFEStateMountainRoom);

INCLUDE_ASM("fe/festaterewards", func_001D3340);

INCLUDE_ASM("fe/festaterewards", func_001D3780);

INCLUDE_ASM("fe/festaterewards", onCreateScreen__16cFEStatePeakRoom);
#ifdef SKIP_ASM
void cFEStatePeakRoom::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("126peakroom"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", cFEStatePeakRoom_onWidgetCreate);

INCLUDE_ASM("fe/festaterewards", func_001D3C60);

INCLUDE_ASM("fe/festaterewards", func_001D3C80);

INCLUDE_ASM("fe/festaterewards", func_001D3E08);

INCLUDE_ASM("fe/festaterewards", func_001D3EC8__16cFEStatePeakRoomi);
#ifdef SKIP_ASM
void cFEStatePeakRoom::func_001D3EC8(int trophy)
{
    if (mpHelpText != 0) {
        cBERewardInterface* reward = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
        if (reward->isTrophyOwned(mUserNum, mCharID, mPeakNum, trophy)) {
            mpHelpText->setUnicodeStringByID(GetHashValue32("kT_HELPSelectGoal"));
        } else {
            mpHelpText->setUnicodeStringByID(GetHashValue32("kT_HELP_LockedGoal"));
        }
        mpHelpText->setVisible(true);
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", func_001D3F80);

INCLUDE_ASM("fe/festaterewards", func_001D4268);

INCLUDE_ASM("fe/festaterewards", onCreateScreen__18cFEStateTrophyRoom);
#ifdef SKIP_ASM
void cFEStateTrophyRoom::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("127trophyroom"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", func_001D43D0);

INCLUDE_ASM("fe/festaterewards", cFEStateTrophyRoom_onWidgetCreate);

INCLUDE_ASM("fe/festaterewards", func_001D4660);

INCLUDE_ASM("fe/festaterewards", func_001D4698);

INCLUDE_ASM("fe/festaterewards", func_001D4760);

INCLUDE_ASM("fe/festaterewards", func_001D47A0);

INCLUDE_ASM("fe/festaterewards", func_001D4890);

INCLUDE_ASM("fe/festaterewards", func_001D4918);

INCLUDE_ASM("fe/festaterewards", func_001D4A20);

INCLUDE_ASM("fe/festaterewards", func_001D4B20);

INCLUDE_RODATA("fe/festaterewards", D_00467208);

INCLUDE_RODATA("fe/festaterewards", D_00467218);

INCLUDE_RODATA("fe/festaterewards", D_00467228);

INCLUDE_RODATA("fe/festaterewards", D_00467238);

INCLUDE_RODATA("fe/festaterewards", D_00467250);

INCLUDE_RODATA("fe/festaterewards", D_00467260);

INCLUDE_RODATA("fe/festaterewards", D_00467270);

INCLUDE_RODATA("fe/festaterewards", D_00467280);

INCLUDE_RODATA("fe/festaterewards", D_00467298);

INCLUDE_RODATA("fe/festaterewards", D_004672A0);

INCLUDE_RODATA("fe/festaterewards", D_004672B0);

INCLUDE_RODATA("fe/festaterewards", D_004672C0);

INCLUDE_RODATA("fe/festaterewards", D_004672D0);

INCLUDE_RODATA("fe/festaterewards", D_004672E0);

INCLUDE_RODATA("fe/festaterewards", D_004672F0);

INCLUDE_RODATA("fe/festaterewards", D_00467308);

INCLUDE_RODATA("fe/festaterewards", D_00467320);

INCLUDE_RODATA("fe/festaterewards", D_00467338);

INCLUDE_RODATA("fe/festaterewards", D_00467348);

INCLUDE_RODATA("fe/festaterewards", D_00467358);

INCLUDE_RODATA("fe/festaterewards", D_00467368);

INCLUDE_RODATA("fe/festaterewards", D_00467380);

INCLUDE_RODATA("fe/festaterewards", D_00467398);

INCLUDE_RODATA("fe/festaterewards", D_004673B0);

INCLUDE_RODATA("fe/festaterewards", D_004673D0);

INCLUDE_RODATA("fe/festaterewards", D_004673F0);

INCLUDE_RODATA("fe/festaterewards", D_00467410);

INCLUDE_RODATA("fe/festaterewards", D_00467420);

INCLUDE_RODATA("fe/festaterewards", D_00467430);

INCLUDE_RODATA("fe/festaterewards", D_00467440);

INCLUDE_RODATA("fe/festaterewards", D_00467450);

INCLUDE_RODATA("fe/festaterewards", D_00467460);

INCLUDE_RODATA("fe/festaterewards", D_00467478);

INCLUDE_RODATA("fe/festaterewards", D_00467490);

INCLUDE_RODATA("fe/festaterewards", D_004674A8);

INCLUDE_RODATA("fe/festaterewards", D_004674B8);

INCLUDE_RODATA("fe/festaterewards", D_004674C8);

INCLUDE_RODATA("fe/festaterewards", D_004674D8);

INCLUDE_RODATA("fe/festaterewards", D_004674E8);

INCLUDE_RODATA("fe/festaterewards", D_004674F8);

INCLUDE_RODATA("fe/festaterewards", D_00467508);

INCLUDE_RODATA("fe/festaterewards", D_00467518);

INCLUDE_RODATA("fe/festaterewards", D_00467528);

INCLUDE_RODATA("fe/festaterewards", D_00467538);

INCLUDE_RODATA("fe/festaterewards", D_00467548);

INCLUDE_RODATA("fe/festaterewards", D_00467558);

INCLUDE_RODATA("fe/festaterewards", D_00467568);

INCLUDE_RODATA("fe/festaterewards", D_00467578);

INCLUDE_RODATA("fe/festaterewards", D_00467588);

INCLUDE_RODATA("fe/festaterewards", D_00467598);

INCLUDE_RODATA("fe/festaterewards", D_004675A8);

INCLUDE_RODATA("fe/festaterewards", D_004675B8);

INCLUDE_RODATA("fe/festaterewards", D_004675C8);

INCLUDE_RODATA("fe/festaterewards", D_004675D8);

INCLUDE_RODATA("fe/festaterewards", D_004675E8);

INCLUDE_RODATA("fe/festaterewards", D_004675F8);

INCLUDE_RODATA("fe/festaterewards", D_00467608);

INCLUDE_RODATA("fe/festaterewards", D_00467618);

INCLUDE_RODATA("fe/festaterewards", D_00467628);

INCLUDE_RODATA("fe/festaterewards", D_00467638);

INCLUDE_RODATA("fe/festaterewards", D_00467648);

INCLUDE_RODATA("fe/festaterewards", D_00467658);

INCLUDE_RODATA("fe/festaterewards", D_00467668);

INCLUDE_RODATA("fe/festaterewards", D_00467678);

INCLUDE_RODATA("fe/festaterewards", D_00467688);

INCLUDE_RODATA("fe/festaterewards", D_004676A0);

INCLUDE_RODATA("fe/festaterewards", D_004676B8);

INCLUDE_RODATA("fe/festaterewards", D_004676C8);

INCLUDE_RODATA("fe/festaterewards", D_004676D8);

INCLUDE_RODATA("fe/festaterewards", D_004676F0);

INCLUDE_RODATA("fe/festaterewards", D_00467708);

INCLUDE_RODATA("fe/festaterewards", D_00467720);

INCLUDE_ASM("fe/festaterewards", func_001D4BC8);

INCLUDE_ASM("fe/festaterewards", onCreateScreen__19cFEStateRewardsRoom);
#ifdef SKIP_ASM
void cFEStateRewardsRoom::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("128rewardsroom"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cAudioInterface::bxAudio()->func_0028F140(6);
}
#endif

INCLUDE_ASM("fe/festaterewards", onWidgetCreate__19cFEStateRewardsRoomP8cUIThing);
#ifdef SKIP_ASM
// Tags each reward category entry with its reward type, and fills the six category models.
void cFEStateRewardsRoom::onWidgetCreate(cUIThing* widget)
{
    unsigned int hashName = widget->getHashName();
    if (hashName == GetHashValue32("art")) {
        widget->setMiscData(5);
    } else if (hashName == GetHashValue32("video")) {
        widget->setMiscData(6);
    } else if (hashName == GetHashValue32("poster")) {
        widget->setMiscData(3);
    } else if (hashName == GetHashValue32("toys")) {
        widget->setMiscData(7);
    } else if (hashName == GetHashValue32("trading cards")) {
        widget->setMiscData(4);
    } else if (hashName == GetHashValue32("cheat character")) {
        widget->setMiscData(8);
    } else if (hashName == GetHashValue32("txtmdl_0")) {
        func_001D4F90(5, widget);
    } else if (hashName == GetHashValue32("txtmdl_1")) {
        func_001D4F90(3, widget);
    } else if (hashName == GetHashValue32("txtmdl_2")) {
        func_001D4F90(7, widget);
    } else if (hashName == GetHashValue32("txtmdl_3")) {
        func_001D4F90(4, widget);
    } else if (hashName == GetHashValue32("txtmdl_4")) {
        func_001D4F90(8, widget);
    } else if (hashName == GetHashValue32("txtmdl_5")) {
        func_001D4F90(6, widget);
    }
}
#endif

INCLUDE_ASM("fe/festaterewards", func_001D4EA8);

INCLUDE_ASM("fe/festaterewards", func_001D4F68);

INCLUDE_ASM("fe/festaterewards", func_001D4F90__19cFEStateRewardsRoomiP8cUIThing);

