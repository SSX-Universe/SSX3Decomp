#ifndef FE_FESTATEREWARDS_H
#define FE_FESTATEREWARDS_H

#include "common.h"
#include "ui/uistate.h"

class cUIText;

// The peak room screen of the rewards menus. The PSP build derives it from cFEState; only what decompiled
// code uses is declared.
class cFEStatePeakRoom : public cUIState {
public:
    virtual void onCreateScreen();
    // Unnamed (see docs/unnamed_symbols.md).
    void func_001D3EC8(int trophy);

    /* 0x048 */ char Unknown048[0x88];
    /* 0x0D0 */ cUIText* mpHelpText;
    /* 0x0D4 */ char Unknown0D4[0x8];
    /* 0x0DC */ int mCharID;
    /* 0x0E0 */ int mPeakNum;
};

// The mountain room screen (peak passes), derived from cFEState in the PSP build.
class cFEStateMountainRoom : public cUIState {
public:
    virtual void onCreateScreen();
};

// The rewards room screen (class name from the July 17 prototype's sections).
class cFEStateRewardsRoom : public cUIState {
public:
    virtual void onCreateScreen();
};

// The trophy room screen of the rewards menus, derived from cFEState in the PSP build too.
class cFEStateTrophyRoom : public cUIState {
public:
    virtual void onCreateScreen();
};

// The unlockable pictures (PSP layouts). Size 0x10 each.
struct tPosterInfo {
    /* 0x0 */ char* mNameStringID;
    /* 0x4 */ char* mpTextureFileName;
    /* 0x8 */ char* mpIconName;
    /* 0xC */ short mCost;
    /* 0xE */ char mStoreNum;
    /* 0xF */ char _mPad;
};

struct tTradingCardInfo {
    /* 0x0 */ char* mNameStringID;
    /* 0x4 */ char* mpTextureFileName;
    /* 0x8 */ char* mpIconName;
    /* 0xC */ short mCost;
    /* 0xE */ char mStoreNum;
    /* 0xF */ char _mPad;
};

struct tConceptArtInfo {
    /* 0x0 */ char* mNameStringID;
    /* 0x4 */ char* mpTextureFileName;
    /* 0x8 */ char* mpIconName;
    /* 0xC */ short mCost;
    /* 0xE */ char mStoreNum;
    /* 0xF */ char _mPad;
};

struct tToyInfo {
    /* 0x0 */ char* mNameStringID;
    /* 0x4 */ char* mpTextureFileName;
    /* 0x8 */ char* mpIconName;
    /* 0xC */ short mCost;
    /* 0xE */ char mStoreNum;
    /* 0xF */ char _mPad;
};

// The screen that previews one unlocked reward. Only what decompiled code uses is declared.
// The PS2 object is 0x78.
class cFEStatePreviewReward : public cUIState {
public:
    cFEStatePreviewReward(cUIEngine* engine, cUIState* parentState, char userNum);
    virtual void onCreateScreen();
    void setReward(int rewardType, const void* reward);
    // Unnamed (see docs/unnamed_symbols.md).
    void func_001D2150(const char* textureFileName);

    /* 0x48 */ char Unknown048[0x18];
    /* 0x60 */ const void* mpReward;
    /* 0x64 */ int mCharID;
    /* 0x68 */ int mRewardType;
    /* 0x6C */ int mTextureFileIndex;
    /* 0x70 */ char Unknown70[0x8];
};

// The screen that plays one unlocked video. Only what decompiled code uses is declared; the PS2 object is
// 0x280.
class cFEStateVideoPlayer : public cUIState {
public:
    cFEStateVideoPlayer(cUIEngine* engine, cUIState* parentState, char userNum);
    virtual ~cFEStateVideoPlayer();
    void setVideoSourceFiles(const char* videoFileName, const char* audioFileName);

    /* 0x048 */ char mVideoFileName[256];
    /* 0x148 */ char mAudioFileName[256]; // empty when there is no separate audio
    /* 0x248 */ char Unknown248[0x38];
};

// One reward icon (PSP layout). Size 0xC.
struct tIconInfo {
    /* 0x0 */ char mName[5];
    /* 0x8 */ int mID;
};

// The base of the reward gallery screens. Only what decompiled code uses is declared.
class cFEStateRewardGalleryBase : public cUIState {
public:
    virtual void onCreateScreen();
    // Slots 25-30 and 32-34 of the retail vtable (0x00469AC8) are not identified yet.
    virtual void unknownSlot25();
    virtual void unknownSlot26();
    virtual void unknownSlot27();
    virtual void unknownSlot28();
    virtual void unknownSlot29();
    virtual void unknownSlot30();
    virtual void showReward();
    virtual void unknownSlot32();
    virtual void unknownSlot33();
    // The selected reward data (func_001DFF98 here; probably the PSP getReward).
    virtual const void* unknownSlot34();
    // Unnamed; see docs/unnamed_symbols.md.
    void func_001D0180();
    void func_001CFE60();

    /* 0x048 */ int mLoadingState;
    /* 0x04C */ int mRewardType; // 3-5 and 7 are pictures, 6 is a video
    /* 0x050 */ char Unknown050[0x28];
    /* 0x078 */ int mNumIcons;
    /* 0x07C */ tIconInfo mIcons[180];
};

#endif /* FE_FESTATEREWARDS_H */
