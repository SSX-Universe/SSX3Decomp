#ifndef MAIN_BXLOADINDICATOR_H
#define MAIN_BXLOADINDICATOR_H

#include "common.h"

// The loading indicator. Only what decompiled code uses is declared.
class cBXLoadIndicator {
public:
    void Init(); // PSP name, from the call order in cGame::gainFocus
    void DeInit();
};

#endif /* MAIN_BXLOADINDICATOR_H */
