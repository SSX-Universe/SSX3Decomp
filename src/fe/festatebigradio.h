#ifndef FE_FESTATEBIGRADIO_H
#define FE_FESTATEBIGRADIO_H

#include "common.h"


// The radio song-request screen. The PSP DWARF has members from 0x48 on (mCharID, mSongOrder[64], ...),
// not yet checked against PS2 code, so none are declared.
class cFEStateRequestLine {
public:
    int getSongCost(int songIndex);
    bool onGainTransition(bool bFirstTime);
    void updatePlayListArrows();
    void updateButtonsText(int);
    void updateHelpText(int);
};
#endif
