#ifndef FE_FESTATEREWARDS_H
#define FE_FESTATEREWARDS_H

#include "common.h"
#include "ui/uistate.h"
#include "fe/festate.h"
#include "be/bedbreward.h"
#include "movie/movieplayer.h"

class cUIText;
class cUIInput;
class cUIIcon;
class cUIThing;
class cUIMenu;
class cTextureElement;

// The peak room screen of the rewards menus. The PSP build derives it from cFEState; only what decompiled
// code uses is declared.
class cFEStatePeakRoom : public cUIState {
public:
    virtual void onCreateScreen();
    virtual void onGainFocus(cUIState* state);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int arg);
    // Unnamed (see docs/unnamed_symbols.md).
    void func_001D3EC8(int trophy);

    /* 0x048 */ char Unknown048[0x88];
    /* 0x0D0 */ cUIText* mpHelpText;
    /* 0x0D4 */ char Unknown0D4[0x8];
    /* 0x0DC */ int mCharID;
    /* 0x0E0 */ int mPeakNum;
};

// The mountain room screen (peak passes), derived from cFEState in the PSP build.
class cFEStateMountainRoom : public cFEState {
public:
    virtual void onCreateScreen();
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual void onGainFocus(cUIState* state);
    virtual void onUpdate();
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int arg);
    virtual bool onInputBegin(cUIInput* input);
    // Unnamed (see docs/unnamed_symbols.md).
    void func_001D31C0();
    void func_001D32E0(); // shows Unknown048, and Unknown04C when Unknown0C4 isn't negative
    void func_001D3340();

    /* 0x048 */ cUIThing* Unknown048;
    /* 0x04C */ cUIThing* Unknown04C;
    /* 0x050 */ char Unknown050[0x4];
    /* 0x054 */ cUIText* mpHelpText;
    /* 0x058 */ char Unknown058[0x5C];
    /* 0x0B4 */ int mPeakNum;
    /* 0x0B8 */ char Unknown0B8[0x4];
    /* 0x0BC */ int Unknown0BC; // -1 when nothing is loading
    /* 0x0C0 */ char Unknown0C0[0x4];
    /* 0x0C4 */ int Unknown0C4;
};

// The rewards room screen (class name from the July 17 prototype's sections).
class cFEStateRewardsRoom : public cFEState {
public:
    cFEStateRewardsRoom(cUIEngine* engine, char userNum, int arg);
    virtual void onCreateScreen();
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual void onWidgetCreate(cUIThing* widget);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int arg);
    // Unnamed (see docs/unnamed_symbols.md).
    void func_001D4F90(int rewardType, cUIThing* widget);

    /* 0x048 */ int mCharID;
    /* 0x04C */ int Unknown04C;
};

// The trophy room screen of the rewards menus, derived from cFEState in the PSP build too.
class cFEStateTrophyRoom : public cUIState {
public:
    virtual void onCreateScreen();
    virtual void onGainFocus(cUIState* state);
    virtual void onUpdate();
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int arg);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    // Unnamed (see docs/unnamed_symbols.md).
    void func_001D4A20();
    void func_001D47A0(int trophy);
    void func_001D4890(int trophy);

    /* 0x048 */ cUIThing* Unknown048;
    /* 0x04C */ char Unknown04C[0x8];
    /* 0x054 */ int Unknown054;
    /* 0x058 */ char Unknown058[0x4];
    /* 0x05C */ int Unknown05C;
    /* 0x060 */ char Unknown060[0x3C];
    /* 0x09C */ int Unknown09C;
};

// The screen that previews one unlocked reward. Only what decompiled code uses is declared.
// The PS2 object is 0x78.
class cFEStatePreviewReward : public cUIState {
public:
    cFEStatePreviewReward(cUIEngine* engine, cUIState* parentState, char userNum);
    virtual void onCreateScreen();
    void setReward(int rewardType, const void* reward);
    virtual void onUpdate();
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int arg);
    // Unnamed (see docs/unnamed_symbols.md).
    void func_001D2150(const char* textureFileName);
    void func_001D2198();

    /* 0x48 */ cUIIcon* mpIcon[3];
    /* 0x54 */ cUIThing* mpGroup[3];
    /* 0x60 */ const void* mpReward;
    /* 0x64 */ int mCharID;
    /* 0x68 */ int mRewardType;
    /* 0x6C */ int mTextureFileIndex;
    /* 0x70 */ int mTextureID;
    /* 0x74 */ int mOrientation;
};

// The screen that plays one unlocked video. Only what decompiled code uses is declared; the PS2 object is
// 0x280.
class cFEStateVideoPlayer : public cFEState {
public:
    cFEStateVideoPlayer(cUIEngine* engine, cUIState* parentState, char userNum);
    virtual ~cFEStateVideoPlayer();
    void setVideoSourceFiles(const char* videoFileName, const char* audioFileName);
    virtual void onCreateScreen();
    void func_001D25E8(); // unnamed; see docs/unnamed_symbols.md
    virtual void onDestroyScreen();
    virtual bool onLoseTransition();
    virtual void onRender2D();
    virtual bool onGainTransition(bool gained);
    virtual void onUpdate();
    virtual bool onInputBegin(cUIInput* input);
    void func_001D2638(); // unnamed; called once the movie is to be closed

    /* 0x048 */ char mVideoFileName[256];
    /* 0x148 */ char mAudioFileName[256]; // empty when there is no separate audio
    /* 0x248 */ cMoviePlayer* mpMoviePlayer;
    /* 0x24C */ tMoviePlayOptions mOptions;
    /* 0x270 */ bool mInterruptible;
    /* 0x274 */ bool mUpdatedOnce;
    /* 0x278 */ bool mRenderOnce;
    /* 0x27C */ bool mStopPending;
};

// One reward icon (PSP layout). Size 0xC.
struct tIconInfo {
    /* 0x0 */ char mName[5];
    /* 0x8 */ int mID;
};

// The base of the reward gallery screens (member names from the PSP build, whose class has the same size,
// 0xA24). Only what decompiled code uses is declared.
class cFEStateRewardGalleryBase : public cUIState {
public:
    cFEStateRewardGalleryBase(cUIEngine* engine, char userNum, bool inStore, int rewardType);
    virtual void onCreateScreen();
    virtual void onUpdate();
    // Slots 25-46 of the retail vtables (0x00469AC8 and the five after it). The names are the PSP build's, in
    // its method order, for the slots whose bodies agree; the others are not identified yet.
    virtual const char* getIconsFileName();
    virtual int getIconID(int index);
    virtual const cTextureElement* getTextureElement(int index);
    virtual void allocRewards();
    virtual void purgeRewards();
    virtual void unknownSlot30();
    virtual void showReward();
    virtual void unknownSlot32();
    virtual void unknownSlot33();
    // The selected reward data (func_001DFF98 here; probably the PSP getReward).
    virtual const void* unknownSlot34();
    virtual void unknownSlot35();
    virtual void unknownSlot36();
    virtual void unknownSlot37();
    virtual bool isRewardOwned(int index);
    virtual void unknownSlot39(int row);
    virtual void unknownSlot40();
    virtual void unknownSlot41(); // func_001D0BC8 (below)
    virtual void unknownSlot42();
    virtual void updateAvailableCash();
    virtual void updateCounter();
    virtual void unknownSlot45();
    virtual void updateArrows();
    // The ID of the icon with this name, or -1.
    int getIconID(const char* name);
    // Unnamed; see docs/unnamed_symbols.md.
    void func_001D0180();
    void func_001D0238();
    void func_001CFE60();
    void func_001CFF10();
    void func_001D0BC8(); // writes the "page x of y" line

    /* 0x048 */ int mLoadingState;
    /* 0x04C */ int mRewardType; // 3-5 and 7 are pictures, 6 is a video
    /* 0x050 */ int mCharID;
    /* 0x054 */ int mMoney;
    /* 0x058 */ int mMaxRewardRows;   // rows shown on one page (PSP names from here on)
    /* 0x05C */ int mMaxRewardColumns;
    /* 0x060 */ int mNumRows;
    /* 0x064 */ int mFirstVisibleRow;
    /* 0x068 */ int mNumTotalRewards;
    /* 0x06C */ int mNumUnlockedRewards;
    /* 0x070 */ char Unknown070[0x8];
    /* 0x078 */ int mNumIcons;
    /* 0x07C */ tIconInfo mIcons[180];
    /* 0x8EC */ char Unknown8EC[0x14];
    /* 0x900 */ cUIText* mpHelpText;
    /* 0x904 */ cUIText* mpPageNumberText;
    /* 0x908 */ char Unknown908[0x8];
    /* 0x910 */ cUIText* mpAvailableCashText;
    /* 0x914 */ cUIText* mpNumRewards;
    /* 0x918 */ cUIText* mpTotalRewards;
    /* 0x91C */ cUIThing* mpArrowUp;
    /* 0x920 */ cUIThing* mpArrowDown;
    /* 0x924 */ char Unknown924[0x100];
};

// PSP layout. Size 0xAD4.
class cFEStateRewardGalleryPosters : public cFEStateRewardGalleryBase {
public:
    cFEStateRewardGalleryPosters(cUIEngine* engine, char userNum, bool inStore);
    virtual ~cFEStateRewardGalleryPosters();
    virtual const char* getIconsFileName();
    virtual int getIconID(int index);
    virtual void allocRewards();
    virtual void purgeRewards();

    /* 0xA24 */ const tPosterInfo* mpDBPosters;
    /* 0xA28 */ const tPosterInfo* mpPosters[43];
};

// PSP layout. Size 0xBF8.
class cFEStateRewardGalleryTradingCards : public cFEStateRewardGalleryBase {
public:
    cFEStateRewardGalleryTradingCards(cUIEngine* engine, char userNum, bool inStore);
    virtual ~cFEStateRewardGalleryTradingCards();
    virtual const char* getIconsFileName();
    virtual int getIconID(int index);
    virtual void allocRewards();
    virtual void purgeRewards();

    /* 0xA24 */ const tTradingCardInfo* mpDBTradingCards;
    /* 0xA28 */ const tTradingCardInfo* mpTradingCards[116];
};

// PSP layout. Size 0xBB8.
class cFEStateRewardGalleryConceptArts : public cFEStateRewardGalleryBase {
public:
    cFEStateRewardGalleryConceptArts(cUIEngine* engine, char userNum, bool inStore);
    virtual ~cFEStateRewardGalleryConceptArts();
    virtual const char* getIconsFileName();
    virtual int getIconID(int index);
    virtual void allocRewards();
    virtual void purgeRewards();

    /* 0xA24 */ const tConceptArtInfo* mpDBConceptArts;
    /* 0xA28 */ const tConceptArtInfo* mpConceptArts[100];
};

// PSP layout. Size 0xA30.
class cFEStateRewardGalleryVideos : public cFEStateRewardGalleryBase {
public:
    cFEStateRewardGalleryVideos(cUIEngine* engine, char userNum, bool inStore);
    virtual ~cFEStateRewardGalleryVideos();
    virtual const char* getIconsFileName();
    virtual int getIconID(int index);
    virtual void allocRewards();
    virtual void purgeRewards();

    /* 0xA24 */ const tVideoInfo* mpDBVideos;
    /* 0xA28 */ const tVideoInfo* mpVideos[2];
};

// PSP layout. Size 0xA98.
class cFEStateRewardGalleryToys : public cFEStateRewardGalleryBase {
public:
    cFEStateRewardGalleryToys(cUIEngine* engine, char userNum, bool inStore);
    virtual ~cFEStateRewardGalleryToys();
    virtual const char* getIconsFileName();
    virtual int getIconID(int index);
    virtual void allocRewards();
    virtual void purgeRewards();

    /* 0xA24 */ const tToyInfo* mpDBToys;
    /* 0xA28 */ const tToyInfo* mpToys[28];
};

// PSP layout. Size 0xA98.
class cFEStateRewardGalleryCheatChars : public cFEStateRewardGalleryBase {
public:
    cFEStateRewardGalleryCheatChars(cUIEngine* engine, char userNum, bool inStore);
    virtual ~cFEStateRewardGalleryCheatChars();
    virtual const cTextureElement* getTextureElement(int index);
    virtual void allocRewards();
    virtual void purgeRewards();

    /* 0xA24 */ const tCheatCharInfo* mpDBCheatChars;
    /* 0xA28 */ const tCheatCharInfo* mpCheatChars[28];
};

// Counts the entries of D_0045AAD8[a][b] before the first negative one (at most 5, at least 1); unnamed.
int func_001CE6F0(int a, int b);

#endif /* FE_FESTATEREWARDS_H */
