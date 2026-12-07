#ifndef MAIN_BXLOADINDICATOR_H
#define MAIN_BXLOADINDICATOR_H

#include "common.h"

// The loading indicator. Only what decompiled code uses is declared.
class cBXLoadIndicator {
public:
    cBXLoadIndicator();
    void Init(); // PSP name, from the call order in cGame::gainFocus
    void DeInit();
    void Update(); // PSP name (end of cGame::update)
    void Render(); // PSP name (cGame::render)
    // What is loading; each kind sets its own bit of mLoadIndicators (PSP names).
    enum eLoadIndicator {
        keLoadIndicator_Section = 0,
        keLoadIndicator_NIS = 1,
        keLoadIndicator_Event = 2,
        keLoadIndicator_NextHeat = 3,
        keLoadIndicator_FinishLine = 4,
    };
    void Show(eLoadIndicator indicator);
    void Hide(eLoadIndicator indicator);

    // PSP layout. Size 0x10.
    /* 0x0 */ unsigned short* mpLoadText;
    /* 0x4 */ unsigned int mLoadIndicators;
    /* 0x8 */ float mAnimFrame;
    /* 0xC */ class cFont* mpFont;
};

#endif /* MAIN_BXLOADINDICATOR_H */
