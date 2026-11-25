#ifndef FE_FESTATEBIGRADIO_H
#define FE_FESTATEBIGRADIO_H

#include "common.h"


class cUIState;
class cUIText;

// A front-end screen. Only what decompiled code uses is declared.
class cFEState {
public:
    void onGainFocus(cUIState* state);

    /* 0x00 */ char Unknown00[0x48];
};

// The radio song-request screen. Members from the PSP build (mCharID at 0x48, mSongOrder[64], mNumSongs).
class cFEStateRequestLine : public cFEState {
public:
    void onGainFocus(cUIState* state);
    void updatePlayList();
    void updateCurrentlyPlaying();
    int getSongCost(int songIndex);
    bool onGainTransition(bool bFirstTime);
    void updatePlayListSongTitles();
    void updatePlayListCheckMarks();
    void updatePlayListArrows();
    void updatePlayListCounter();
    void updateButtonsText(int);
    void updateHelpText(int);
    void updateCash();

    /* 0x048 */ int mCharID;
    /* 0x04C */ int mSongOrder[64];
    /* 0x14C */ int mNumSongs;
    /* 0x150 */ int mFirstVisibleSong;
    /* 0x154 */ char Unknown154[0x14];
    /* 0x168 */ int mMoney;
    /* 0x16C */ char Unknown16C[0x74];
    /* 0x1E0 */ cUIText* mpCash;
};
#endif
