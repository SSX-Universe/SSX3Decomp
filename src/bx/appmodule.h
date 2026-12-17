#ifndef BX_APPMODULE_H
#define BX_APPMODULE_H

#pragma interface

#include "common.h"

// The base of every module cAppManager runs (front end, game, debug FE). Retail vtable _vt$10cAppModule.
class cAppModule {
public:
    virtual ~cAppModule() {}
    // PSP names and types. Retail's vtable has __pure_virtual in the load, loseFocus, update and render slots;
    // cAppMan::mainLoop calls them through these slots.
    virtual void load() = 0;
    virtual void purge();
    virtual bool loseFocus() = 0;
    virtual void gainFocus();
    virtual void update() = 0;
    virtual bool render() = 0;
};


// Out-of-line copies in inline/debugfe_1DC900 (#pragma implementation).

inline void cAppModule::purge() {}

inline void cAppModule::gainFocus() {}

#endif /* BX_APPMODULE_H */
