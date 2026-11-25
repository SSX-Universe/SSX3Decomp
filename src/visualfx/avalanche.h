#ifndef VISUALFX_AVALANCHE_H
#define VISUALFX_AVALANCHE_H

#include "common.h"

// The avalanche effect. Only what decompiled code uses is declared.
class cAvalanche {
public:
    void init();
    static void SaveData();
    static void SaveData(bool, const char*);
};

#endif /* VISUALFX_AVALANCHE_H */
