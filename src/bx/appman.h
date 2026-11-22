#ifndef BX_APPMAN_H
#define BX_APPMAN_H

#include "common.h"

class cAppModule;

// Runs the game's modules and switches between them. Size 0x60; only the members used so far are declared.
class cAppMan {
public:
    void setNextModule(cAppModule* module);

    /* 0x000 */ cAppModule* ActiveModule;
    /* 0x004 */ cAppModule* LoadingModule;
};

#endif /* BX_APPMAN_H */
