#ifndef MAIN_BXLOADINDICATOR_H
#define MAIN_BXLOADINDICATOR_H

#include "common.h"

// The loading indicator. Only what decompiled code uses is declared.
class cBXLoadIndicator {
public:
    cBXLoadIndicator();
    void Init(); // PSP name, from the call order in cGame::gainFocus
    void DeInit();

    // PSP layout. Size 0x10.
    /* 0x0 */ unsigned short* mpLoadText;
    /* 0x4 */ unsigned int mLoadIndicators;
    /* 0x8 */ float mAnimFrame;
    /* 0xC */ class cFont* mpFont;
};

#endif /* MAIN_BXLOADINDICATOR_H */
