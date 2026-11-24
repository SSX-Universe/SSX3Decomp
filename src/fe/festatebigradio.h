#ifndef FE_FESTATEBIGRADIO_H
#define FE_FESTATEBIGRADIO_H

#include "common.h"

// Forward declarations for UI types
class cUIMenu;
class cUIText;
class cUIIcon;
class cTextureElement;

class cFEStateRequestLine {
public:
    /* 0x048 */ int mCharID;
    /* 0x04c */ int mSongOrder[64];
    /* 0x14c */ int mNumSongs;
    /* 0x150 */ int mFirstVisibleSong;
    /* 0x154 */ int mNumSongsInPlayList;
    /* 0x158 */ unsigned long long mPlaylist;
    /* 0x160 */ unsigned long long mOwnedSong;
    /* 0x168 */ int mMoney;
    /* 0x16c */ bool mInStore;
    /* 0x170 */ cUIMenu* mpRadioMenu;
    /* 0x174 */ cUIText* mpSongTitles[8];
    /* 0x194 */ cUIIcon* mpCheckMarks[8];
    /* 0x1b4 */ cUIText* mpCurSongTitle;
    /* 0x1b8 */ cUIText* mpCurSongArtist;
    /* 0x1bc */ cUIIcon* mpFreeSongMarker[6];
    /* 0x1d4 */ cUIText* mpArtist;
    /* 0x1d8 */ cUIText* mpCost;
    /* 0x1dc */ cUIText* mpCostText;
    /* 0x1e0 */ cUIText* mpCash;
    /* 0x1e4 */ cUIText* mpNumSongs;
    /* 0x1e8 */ cUIText* mpHelpText;
    /* 0x1ec */ cUIIcon* mpArrowUp;
    /* 0x1f0 */ cUIIcon* mpArrowDown;
    /* 0x1f4 */ cUIText* mpSelectButtonText;
    /* 0x1f8 */ cUIIcon* mpSelectButtonIcon;
    /* 0x1fc */ cUIText* mpPreviewButtonText;
    /* 0x200 */ cUIIcon* mpPreviewButtonIcon;
    /* 0x204 */ cTextureElement* mpCheckBox;
    /* 0x208 */ cTextureElement* mpEmptyBox;
    /* 0x20c */ cTextureElement* mpDollarSign;
    
    // Methods
    int getSongCost(int param);
};
#endif
