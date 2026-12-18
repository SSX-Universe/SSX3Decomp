#ifndef FE_FESTATEREWARDS_H
#define FE_FESTATEREWARDS_H
#pragma interface

#include "common.h"
#include "ui/uistate.h"
#include "fe/festate.h"
#include "be/bedbreward.h"
#include "movie/movieplayer.h"
#include "ui/uithing.h"

class cUIText;
class cUIInput;
class cUIIcon;
class cUIThing;
class cUIMenu;
class cTextureElement;
struct tShapeFile;

// The peak room screen of the rewards menus. The PSP build derives it from cFEState; only what decompiled
// code uses is declared.
class cFEStatePeakRoom : public cFEState {
public:
    cFEStatePeakRoom() {} // never called; only #pragma implementation emits it
    cFEStatePeakRoom(cUIEngine* engine, char userNum, int peakNum);
    virtual ~cFEStatePeakRoom() {}
    virtual void onCreateScreen();
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onGainFocus(cUIState* state);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int arg);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    // PSP names; each body does what its name says.
    void updateHelpText(int trophy);
    void updateMedalsList(int trophy);

    // PSP names.
    /* 0x048 */ cUIIcon* mpTrophyIcons[4];
    /* 0x058 */ cUIIcon* mpMedals[5];
    /* 0x06C */ cUIIcon* mpMedalsBackground[5];
    /* 0x080 */ cUIText* mpMedalsText[5];
    /* 0x094 */ cUIThing* mpMedalsTextBackground[5];
    /* 0x0A8 */ cUIIcon* mpMedalsCheckMark[5];
    /* 0x0BC */ cUIIcon* mpMedalsCrossMark[5];
    /* 0x0D0 */ cUIText* mpHelpText;
    /* 0x0D4 */ const cTextureElement* mpCheckElem;
    /* 0x0D8 */ const cTextureElement* mpNoCheckElem;
    /* 0x0DC */ int mCharID;
    /* 0x0E0 */ int mPeakNum;
};

// The mountain room screen (peak passes), derived from cFEState in the PSP build.
class cFEStateMountainRoom : public cFEState {
public:
    cFEStateMountainRoom() {} // never called; only #pragma implementation emits it
    cFEStateMountainRoom(cUIEngine* engine, char userNum);
    virtual void onCreateScreen();
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual void onGainFocus(cUIState* state);
    virtual void onUpdate();
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int arg);
    virtual bool onInputBegin(cUIInput* input);
    virtual ~cFEStateMountainRoom();
    // PSP names (the two inlines are the July 17 prototype's too).
    void loadPeakPass();
    void updateTextureLoad();
    void showPassFront(); // shows the pass, and its front when that texture is loaded
    bool isPassVisible() { return mpPassGroup && mpPassGroup->isVisible(); }
    bool isPassFrontVisible() { return isPassVisible() && mpPassFrontGroup && mpPassFrontGroup->isVisible(); }
    // July 17 names.
    void hidePass() { mpPassGroup->setVisible(false); }
    bool isPeakPassLoaded() { return mTextureFileIndex == -1; }
    void updateMarkers();

    /* 0x048 */ cUIThing* mpPassGroup;
    /* 0x04C */ cUIThing* mpPassFrontGroup;
    /* 0x050 */ cUIIcon* mpPassIcon;
    /* 0x054 */ cUIText* mpHelpText;
    // PSP names.
    /* 0x058 */ cUIIcon* mpRaceMarkers[5];
    /* 0x06C */ cUIIcon* mpSlopeStyleMarkers[3];
    /* 0x078 */ cUIIcon* mpRaceBackCountryMarkers[3];
    /* 0x084 */ cUIIcon* mpFreestyleBackCountryMarkers[3];
    /* 0x090 */ cUIIcon* mpSuperPipeMarkers[3];
    /* 0x09C */ cUIIcon* mpBigAirMarkers[3];
    /* 0x0A8 */ const cTextureElement* mpDoneElem;
    /* 0x0AC */ const cTextureElement* mpNotDoneElem;
    /* 0x0B0 */ int mCharID;
    /* 0x0B4 */ int mPeakNum;
    /* 0x0B8 */ int mLevel;
    /* 0x0BC */ int mTextureFileIndex; // -1 when nothing is loading
    /* 0x0C0 */ const tPeakPassInfo* mpPeakPassInfo;
    /* 0x0C4 */ int mFrontTextureID;
};

// The rewards room screen (class name from the July 17 prototype's sections).
class cFEStateRewardsRoom : public cFEState {
public:
    cFEStateRewardsRoom() {} // never called; only #pragma implementation emits it
    cFEStateRewardsRoom(cUIEngine* engine, char userNum, int arg);
    virtual ~cFEStateRewardsRoom() {}
    virtual void onCreateScreen();
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual void onWidgetCreate(cUIThing* widget);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int arg);
    // Unnamed (see docs/unnamed_symbols.md).
    void setRewardsWidgetText(int rewardType, cUIThing* widget);

    /* 0x048 */ int mCharID;
    /* 0x04C */ int mInStore;
};

// The trophy room screen of the rewards menus, derived from cFEState in the PSP build too.
class cFEStateTrophyRoom : public cFEState {
public:
    cFEStateTrophyRoom() {} // never called; only #pragma implementation emits it
    cFEStateTrophyRoom(cUIEngine* engine, char userNum, int peakNum, int trophyType);
    virtual ~cFEStateTrophyRoom() { purgeTextures(); }
    virtual void onCreateScreen();
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onGainFocus(cUIState* state);
    virtual void onUpdate();
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int arg);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    // PSP names; each body does what its name says.
    void updateBigArt(int trophy);
    void updateStats(int trophy);
    void loadTextures();
    void updateTexturesLoad();
    void purgeTextures();

    // PSP names; the PS2 has five textures where the PSP has four.
    /* 0x048 */ cUIIcon* mpBigIcon;
    /* 0x04C */ cUIText* mpStats;
    /* 0x050 */ int mCharID;
    /* 0x054 */ int mPeakNum;
    /* 0x058 */ int mTrophyType;
    /* 0x05C */ int mNumLoadingFiles;
    /* 0x060 */ int mTextureIDs[5];
    /* 0x074 */ int mTextureFileIndex[5];
    /* 0x088 */ const char* mpMedalStats[5];
    /* 0x09C */ int mCurSelection;
};

// The screen that previews one unlocked reward. Only what decompiled code uses is declared.
// The PS2 object is 0x78.
class cFEStatePreviewReward : public cFEState {
public:
    cFEStatePreviewReward() {} // never called; only #pragma implementation emits it
    cFEStatePreviewReward(cUIEngine* engine, cUIState* parentState, char userNum);
    virtual void onCreateScreen();
    virtual void onWidgetCreate(cUIThing* widget);
    void setReward(int rewardType, const void* reward);
    virtual void onUpdate();
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int arg);
    virtual ~cFEStatePreviewReward();
    virtual bool onInputBegin(cUIInput* input);
    // PSP names.
    void loadTexture(const char* textureFileName);
    // July 17 names.
    bool isRewardSquare() { return true; }
    bool isRewardVertical() { return false; }
    bool isRewardHorizontal() { return false; }
    void updateTextureLoad();

    /* 0x48 */ cUIIcon* mpIcon[3]; // by orientation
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
    void Start(); // unnamed; see docs/unnamed_symbols.md
    virtual void onDestroyScreen();
    virtual bool onLoseTransition() { return true; }
    virtual void onRender2D();
    virtual bool onGainTransition(bool gained) { return true; }
    virtual void onUpdate();
    virtual bool onInputBegin(cUIInput* input);
    void Stop(); // unnamed; called once the movie is to be closed
    // July 17 names.
    void setOptions(tMoviePlayOptions* options) { mOptions = *options; }
    void setSound(bool sound) { mOptions.bSoundOn = sound; }
    void setFullScreen(bool fullScreen) { mOptions.bFullScreen = fullScreen; }
    void setInterruptible(bool interruptible) { mInterruptible = interruptible; }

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
class cFEStateRewardGalleryBase : public cFEState {
public:
    cFEStateRewardGalleryBase(cUIEngine* pEngine, char userNum, bool inStore, int rewardType);
    cFEStateRewardGalleryBase() {} // never called; only #pragma implementation emits it
    // PSP name. Inline: every gallery destructor has it inlined, with purgeRewards called directly.
    virtual ~cFEStateRewardGalleryBase()
    {
        purgeRewards();
        purgeIcons();
    }
    virtual void onCreateScreen();
    virtual void onWidgetCreate(cUIThing* pWidget);
    virtual void onGainFocus(cUIState* pPrevState);
    virtual void onUpdate();
    virtual bool onInputBegin(cUIInput* pInput);
    virtual void onPopupEvent(cUIState* pPopup, unsigned int Event);
    // Slots 25-46 of the retail vtables (0x00469AC8 and the five after it). The names are the PSP build's, in
    // its method order, for the slots whose bodies agree; the others are not identified yet.
    virtual const char* getIconsFileName();
    virtual int getIconID(int index);
    virtual const cTextureElement* getTextureElement(int index);
    virtual void allocRewards();
    virtual void purgeRewards();
    // PSP names (this one, updateList and updatePageNumber; the bodies agree).
    virtual void buyReward(int rIndex);
    virtual void showReward(int rIndex);
    // PSP names from the PSP method order; each override agrees.
    virtual void showBuyPopup(int rIndex);
    virtual void updateHelpText(int rIndex);
    virtual const void* getReward(int index);
    virtual int getRewardCost(const void* pReward);
    virtual int getRewardStoreNum(const void* pReward);
    virtual const char* getRewardName(const void* pReward);
    virtual bool isRewardOwned(int rIndex);
    virtual void updateRow(int rowNum);
    virtual void updateList();
    virtual void updatePageNumber();
    virtual void updateRewardInfo();
    virtual void updateAvailableCash();
    virtual void updateCounter();
    virtual void updateHighlither(); // PSP spelling
    virtual void updateArrows();
    // PSP names (out-of-line copies next to the gallery destructors).
    int getStoreNum();
    bool isInStore();
    bool isIconsLoaded();
    bool isRewardsLoaded();
    // The ID of the icon with this name, or -1.
    int getIconID(const char* name);
    // PSP names; each body does what its name says.
    void loadRewards();
    void updateRewardsLoad();
    void loadIcons();
    void updateIconsLoad();
    void allocIcons(tShapeFile* file); // names each icon after its image and makes its texture
    void purgeIcons();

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
    /* 0x070 */ float mHorizHilighterOffset;
    /* 0x074 */ float mVertHilighterOffset;
    /* 0x078 */ int mNumIcons;
    /* 0x07C */ tIconInfo mIcons[180];
    /* 0x8EC */ int mIconsFileIndex;
    /* 0x8F0 */ int mStoreNum;
    /* 0x8F4 */ cUIThing* mpMenu;
    /* 0x8F8 */ cUIThing* mpHilighter;
    /* 0x8FC */ cUIIcon* mpSelected;
    /* 0x900 */ cUIText* mpHelpText;
    /* 0x904 */ cUIText* mpPageNumberText;
    /* 0x908 */ cUIText* mpRewardNameText;
    /* 0x90C */ cUIText* mpRewardCostText;
    /* 0x910 */ cUIText* mpAvailableCashText;
    /* 0x914 */ cUIText* mpNumRewards;
    /* 0x918 */ cUIText* mpTotalRewards;
    /* 0x91C */ cUIThing* mpArrowUp;
    /* 0x920 */ cUIThing* mpArrowDown;
    // The PSP's two arrays are [8][4]; the PS2 rows are 8 wide.
    /* 0x924 */ cUIIcon* mpIcons[4][8];
    /* 0x9A4 */ cUIThing* mpIconBacks[4][8];
};

// PSP layout. Size 0xAD4.
class cFEStateRewardGalleryPosters : public cFEStateRewardGalleryBase {
public:
    cFEStateRewardGalleryPosters(cUIEngine* engine, char userNum, bool inStore);
    cFEStateRewardGalleryPosters() {} // never called; only #pragma implementation emits it
    virtual ~cFEStateRewardGalleryPosters();
    // PSP names (overrides of the base's slots).
    virtual const void* getReward(int index);
    virtual int getRewardCost(const void* reward);
    virtual int getRewardStoreNum(const void* reward);
    virtual const char* getRewardName(const void* reward);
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
    cFEStateRewardGalleryTradingCards() {} // never called; only #pragma implementation emits it
    virtual ~cFEStateRewardGalleryTradingCards();
    // PSP names (overrides of the base's slots).
    virtual const void* getReward(int index);
    virtual int getRewardCost(const void* reward);
    virtual int getRewardStoreNum(const void* reward);
    virtual const char* getRewardName(const void* reward);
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
    cFEStateRewardGalleryConceptArts() {} // never called; only #pragma implementation emits it
    virtual ~cFEStateRewardGalleryConceptArts();
    // PSP names (overrides of the base's slots).
    virtual const void* getReward(int index);
    virtual int getRewardCost(const void* reward);
    virtual int getRewardStoreNum(const void* reward);
    virtual const char* getRewardName(const void* reward);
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
    cFEStateRewardGalleryVideos() {} // never called; only #pragma implementation emits it
    virtual ~cFEStateRewardGalleryVideos();
    // PSP names (overrides of the base's slots).
    virtual const void* getReward(int index);
    virtual int getRewardCost(const void* reward);
    virtual int getRewardStoreNum(const void* reward);
    virtual const char* getRewardName(const void* reward);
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
    cFEStateRewardGalleryToys() {} // never called; only #pragma implementation emits it
    virtual ~cFEStateRewardGalleryToys();
    // PSP names (overrides of the base's slots).
    virtual const void* getReward(int index);
    virtual int getRewardCost(const void* reward);
    virtual int getRewardStoreNum(const void* reward);
    virtual const char* getRewardName(const void* reward);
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
    cFEStateRewardGalleryCheatChars() {} // never called; only #pragma implementation emits it
    virtual ~cFEStateRewardGalleryCheatChars();
    // PSP names (overrides of the base's slots).
    virtual const void* getReward(int index);
    virtual int getRewardCost(const void* reward);
    virtual int getRewardStoreNum(const void* reward);
    virtual const char* getRewardName(const void* reward);
    virtual const cTextureElement* getTextureElement(int index);
    virtual void allocRewards();
    virtual void purgeRewards();

    /* 0xA24 */ const tCheatCharInfo* mpDBCheatChars;
    /* 0xA28 */ const tCheatCharInfo* mpCheatChars[28];
};

// Writes one trophy medal's challenge name into the text.
void setChallengeName(cUIText* text, int peak, int trophy, int medal);
// Formats one trophy medal's statistics into the text.
void setChallengeStats(cUIText* text, int userNum, int character, int peak, int trophy, int medal);
// The best medal level of one trophy event (see docs/unnamed_symbols.md).
int getChallengeMedal(int userNum, int character, int peak, int trophy, int medal);

// Counts the entries of gMedalsInfo[a][b] before the first negative one (at most 5, at least 1); unnamed.
int getNumMedals(int a, int b);


// Out-of-line copies in inline/festaterewards_1DF9D8 (#pragma implementation).

inline int cFEStateRewardGalleryBase::getStoreNum()
{
    return mStoreNum;
}

inline bool cFEStateRewardGalleryBase::isInStore()
{
    return mStoreNum >= 0;
}

inline const char* cFEStateRewardGalleryBase::getIconsFileName()
{
    return 0;
}

inline bool cFEStateRewardGalleryBase::isIconsLoaded()
{
    return (mLoadingState >> 3) & 1;
}

// The default: no icon. Retail's copy (0x001DFAA0) sits among the base's copies and both the base's and the cheat
// characters' vtables point at it (the cheat characters don't override it).
inline int cFEStateRewardGalleryBase::getIconID(int index)
{
    return -1;
}

// The default: no texture (retail's concept art, poster, trading card, toy and video pages all use it).
inline const cTextureElement* cFEStateRewardGalleryBase::getTextureElement(int index)
{
    return 0;
}

inline bool cFEStateRewardGalleryBase::isRewardsLoaded()
{
    return (mLoadingState >> 1) & 1;
}

// Empty in the base; each gallery overrides it.
inline void cFEStateRewardGalleryBase::allocRewards() {}

// Empty in the base; each gallery overrides it.
inline void cFEStateRewardGalleryBase::purgeRewards() {}

// The base has no rewards; each gallery overrides these four.
inline const void* cFEStateRewardGalleryBase::getReward(int index)
{
    return 0;
}

inline int cFEStateRewardGalleryBase::getRewardCost(const void* reward)
{
    return 0;
}

inline int cFEStateRewardGalleryBase::getRewardStoreNum(const void* reward)
{
    return 0;
}

inline const char* cFEStateRewardGalleryBase::getRewardName(const void* reward)
{
    return 0;
}

inline cFEStateRewardGalleryPosters::~cFEStateRewardGalleryPosters()
{
}

inline const void* cFEStateRewardGalleryPosters::getReward(int index)
{
    return mpPosters[index];
}

inline int cFEStateRewardGalleryPosters::getRewardCost(const void* reward)
{
    return static_cast<const tPosterInfo*>(reward)->getCost();
}

inline int cFEStateRewardGalleryPosters::getRewardStoreNum(const void* reward)
{
    return static_cast<const tPosterInfo*>(reward)->mStoreNum;
}

inline const char* cFEStateRewardGalleryPosters::getRewardName(const void* reward)
{
    return static_cast<const tPosterInfo*>(reward)->mNameStringID;
}

inline cFEStateRewardGalleryTradingCards::~cFEStateRewardGalleryTradingCards()
{
}

inline const void* cFEStateRewardGalleryTradingCards::getReward(int index)
{
    return mpTradingCards[index];
}

inline int cFEStateRewardGalleryTradingCards::getRewardCost(const void* reward)
{
    return static_cast<const tTradingCardInfo*>(reward)->getCost();
}

inline int cFEStateRewardGalleryTradingCards::getRewardStoreNum(const void* reward)
{
    return static_cast<const tTradingCardInfo*>(reward)->mStoreNum;
}

inline const char* cFEStateRewardGalleryTradingCards::getRewardName(const void* reward)
{
    return static_cast<const tTradingCardInfo*>(reward)->mNameStringID;
}

inline cFEStateRewardGalleryConceptArts::~cFEStateRewardGalleryConceptArts()
{
}

inline const void* cFEStateRewardGalleryConceptArts::getReward(int index)
{
    return mpConceptArts[index];
}

inline int cFEStateRewardGalleryConceptArts::getRewardCost(const void* reward)
{
    return static_cast<const tConceptArtInfo*>(reward)->getCost();
}

inline int cFEStateRewardGalleryConceptArts::getRewardStoreNum(const void* reward)
{
    return static_cast<const tConceptArtInfo*>(reward)->mStoreNum;
}

inline const char* cFEStateRewardGalleryConceptArts::getRewardName(const void* reward)
{
    return static_cast<const tConceptArtInfo*>(reward)->mNameStringID;
}

inline cFEStateRewardGalleryVideos::~cFEStateRewardGalleryVideos()
{
}

inline const void* cFEStateRewardGalleryVideos::getReward(int index)
{
    return mpVideos[index];
}

inline int cFEStateRewardGalleryVideos::getRewardCost(const void* reward)
{
    return static_cast<const tVideoInfo*>(reward)->getCost();
}

inline int cFEStateRewardGalleryVideos::getRewardStoreNum(const void* reward)
{
    return static_cast<const tVideoInfo*>(reward)->mStoreNum;
}

inline const char* cFEStateRewardGalleryVideos::getRewardName(const void* reward)
{
    return static_cast<const tVideoInfo*>(reward)->mNameStringID;
}

inline cFEStateRewardGalleryToys::~cFEStateRewardGalleryToys()
{
}

inline const void* cFEStateRewardGalleryToys::getReward(int index)
{
    return mpToys[index];
}

inline int cFEStateRewardGalleryToys::getRewardCost(const void* reward)
{
    return static_cast<const tToyInfo*>(reward)->getCost();
}

inline int cFEStateRewardGalleryToys::getRewardStoreNum(const void* reward)
{
    return static_cast<const tToyInfo*>(reward)->mStoreNum;
}

inline const char* cFEStateRewardGalleryToys::getRewardName(const void* reward)
{
    return static_cast<const tToyInfo*>(reward)->mNameStringID;
}

inline cFEStateRewardGalleryCheatChars::~cFEStateRewardGalleryCheatChars()
{
}

inline const void* cFEStateRewardGalleryCheatChars::getReward(int index)
{
    return mpCheatChars[index];
}

inline int cFEStateRewardGalleryCheatChars::getRewardCost(const void* reward)
{
    return static_cast<const tCheatCharInfo*>(reward)->getCost();
}

inline int cFEStateRewardGalleryCheatChars::getRewardStoreNum(const void* reward)
{
    return static_cast<const tCheatCharInfo*>(reward)->mStoreNum;
}

inline const char* cFEStateRewardGalleryCheatChars::getRewardName(const void* reward)
{
    return static_cast<const tCheatCharInfo*>(reward)->mNameStringID;
}

#endif /* FE_FESTATEREWARDS_H */
