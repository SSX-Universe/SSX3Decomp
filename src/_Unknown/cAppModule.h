#ifndef CAPPMODULE_H
#define CAPPMODULE_H

#include "common.h"

// The base of every module cAppManager runs (front end, game, debug FE). Retail vtable D_0046D970.
class cAppModule {
public:
    virtual ~cAppModule() {}
    virtual void load();
    void gainFocus();
    void purge();
};

#endif /* CAPPMODULE_H */
