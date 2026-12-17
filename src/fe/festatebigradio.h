#ifndef FE_FESTATEBIGRADIO_H
#define FE_FESTATEBIGRADIO_H

// Inline methods have out-of-line copies in src/inline units (#pragma implementation).
#pragma interface

#include "common.h"
#include "fe/festate.h"


class cUIMenu;
class cUIState;
class cUIText;
class cUIThing;
class cUIIcon;
class cTextureElement;

// The audio options screen. Only what decompiled code uses is declared.
// Where the in-game music comes from (PSP names; the four mode boxes of cFEStateAudioOptions, and the world
// painter ambience is only needed for the mountain mode).
enum eRadioModeID {
    kRADIOMODE_RADIO = 0,
    kRADIOMODE_REQUESTLINE = 1,
    kRADIOMODE_MOUNTAIN = 2,
    kRADIOMODE_PLAYLIST = 3,
    kRADIOMODE_NUM = 4,
};

class cFEStateAudioOptions : public cFEState {
public:
    cFEStateAudioOptions() {} // never called; only #pragma implementation emits it
    cFEStateAudioOptions(cUIEngine* pEngine, char userNum, bool inStore);
    virtual ~cFEStateAudioOptions();
    virtual void onCreateScreen();
    virtual void onDestroyScreen();
    virtual int onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index);
    void onWidgetCreate(cUIThing* pWidget);
    void onWidgetEvent(cUIThing* pWidget, unsigned int Event);
    void onGainFocus(cUIState* pPrevState);
    bool onGainTransition(bool bFirstTime);
    bool isInStore() const { return mInStore; }

    /* 0x48 */ cUIText* mpHelpText;
    /* 0x4C */ cUIThing* mpChecks[4]; // cUIIcon in the PSP build
    /* 0x5C */ cTextureElement* mpCheckBox;
    /* 0x60 */ cTextureElement* mpEmptyBox;
    /* 0x64 */ cUIThing* mpEditRequestOption; // a cUIText in the PSP build
    /* 0x68 */ cUIThing* mpRequestLineOption;
    /* 0x6C */ cUIThing* mpPlaylistOption;
    /* 0x70 */ int mCharID;
    /* 0x74 */ bool mInStore;
    /* 0x78 */ int mRadioMode; // eRadioModeID in the PSP build
    /* 0x7C */ bool mCreatedRequestList;
};

// The radio song-request screen. Members from the PSP build (mCharID at 0x48, mSongOrder[64], mNumSongs).
class cFEStateRequestLine : public cFEState {
public:
    cFEStateRequestLine() {} // never called; only #pragma implementation emits it
    cFEStateRequestLine(cUIEngine* pEngine, char userNum, bool inStore);
    virtual ~cFEStateRequestLine();
    virtual void onCreateScreen();
    virtual void onDestroyScreen();
    void onGainFocus(cUIState* pPrevState);
    void updatePlayList();
    void updateCurrentlyPlaying();
    int getSongCost(int songIndex);
    bool onGainTransition(bool bFirstTime);
    void onWidgetCreate(cUIThing* pWidget);
    void onWidgetEvent(cUIThing* pWidget, unsigned int Event);
    void updatePlayListSongTitles();
    const char* getSongTitle(int songIndex);
    const char* getSongArtist(int songIndex);
    cUIIcon* getCheckMark(int row) const { return mpCheckMarks[row]; } // descriptive name
    void updatePlayListCheckMarks();
    void updatePlayListArrows();
    void updatePlayListCounter();
    virtual int onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index);
    virtual void onPopupEvent(cUIState* pPopup, unsigned int Event);
    void updateHilightedSongInfo(int songIndex);
    void updateButtonsText(int);
    void updateHelpText(int);
    void updateCash();
    void unselectSong(int index);
    bool isEmptyPlaylist() { return mPlaylist == 0; }
    bool isInStore() { return mInStore; } // PSP name
    void updateFreeSongMarkers();
    void buySong(int songIndex);
    // Asks the player to buy the song: with a free credit while fewer than six songs are owned.
    void showBuyPopup(int songIndex);
    int getNumSongsInPlaylist()
    {
        int num = 0;
        for (int i = 0; i < 64; i++) {
            num += (mPlaylist >> i) & 1;
        }
        return num;
    }
    int countBits(unsigned long flag);
    void generatePlayList();
    int isOnlySongInPlaylist(int index) { return (mPlaylist & ~(1UL << index)) == 0; }
    bool isSongSelected(int index) { return (mPlaylist & (1UL << index)) != 0; }
    bool isSongOwned(int index) { return (mOwnedSong & (1UL << index)) != 0; }
    void ownSong(int index) { mOwnedSong |= 1UL << index; }
    void selectSong(int index) { mPlaylist |= 1UL << index; }
    int getNumOwnedSongs()
    {
        // The PSP build calls countBits(mOwnedSong); the copy stands for its by-value argument.
        unsigned long bits = mOwnedSong;
        int num = 0;
        for (int i = 0; i < 64; i++) {
            num += (bits >> i) & 1;
        }
        return num;
    }

    /* 0x048 */ int mCharID;
    /* 0x04C */ int mSongOrder[64];
    /* 0x14C */ int mNumSongs;
    /* 0x150 */ int mFirstVisibleSong;
    /* 0x154 */ int mNumSongsInPlayList;
    /* 0x158 */ unsigned long mPlaylist;  // one bit per song (64-bit)
    /* 0x160 */ unsigned long mOwnedSong; // one bit per song (64-bit)
    /* 0x168 */ int mMoney;
    /* 0x16C */ bool mInStore;
    /* 0x170 */ cUIMenu* mpRadioMenu;
    /* 0x174 */ cUIText* mpSongTitles[8];
    /* 0x194 */ cUIIcon* mpCheckMarks[8];
    /* 0x1B4 */ cUIText* mpCurSongTitle;
    /* 0x1B8 */ cUIText* mpCurSongArtist;
    /* 0x1BC */ cUIThing* mpFreeSongMarker[6]; // cUIIcon in the PSP build
    /* 0x1D4 */ cUIText* mpArtist;
    /* 0x1D8 */ cUIText* mpCost;
    /* 0x1DC */ cUIText* mpCostText;
    /* 0x1E0 */ cUIText* mpCash;
    /* 0x1E4 */ cUIText* mpNumSongs;
    /* 0x1E8 */ cUIText* mpHelpText;
    /* 0x1EC */ cUIThing* mpArrowUp; // a cUIIcon in the PSP build
    /* 0x1F0 */ cUIThing* mpArrowDown;
    /* 0x1F4 */ cUIText* mpSelectButtonText;
    /* 0x1F8 */ cUIThing* mpSelectButtonIcon; // cUIIcon in the PSP build
    /* 0x1FC */ cUIText* mpPreviewButtonText;
    /* 0x200 */ cUIThing* mpPreviewButtonIcon; // cUIIcon in the PSP build
    /* 0x204 */ cTextureElement* mpCheckBox;
    /* 0x208 */ cTextureElement* mpEmptyBox;
    /* 0x20C */ cTextureElement* mpDollarSign;
};

// Out-of-line copies in inline/festatebigradio_1E0510 (#pragma implementation).

inline cFEStateAudioOptions::~cFEStateAudioOptions()
{
}


inline cFEStateRequestLine::~cFEStateRequestLine()
{
}

inline int cFEStateRequestLine::countBits(unsigned long flag)
{
    int count = 0;

    for (int i = 0; i < 64; i++) {
        count += (flag >> i) & 1;
    }
    return count;
}

inline void cFEStateRequestLine::unselectSong(int index)
{
    mPlaylist &= ~(1UL << index);
}

#endif
