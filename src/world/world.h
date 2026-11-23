#ifndef WORLD_WORLD_H
#define WORLD_WORLD_H

#include "common.h"

class cWorldCache;
class cWScriptCache;

// The loaded world. Only the members used by decompiled code are declared.
class cWorld {
public:
    void init();
    void update();
    void resetMap();
    int getNumProcessScripts(unsigned int section) const;
    void* getProcessScripts(unsigned int section) const;

    /* 0x0 */ cWorldCache* m_pWorldCache;
    /* 0x4 */ cWScriptCache* m_pWScriptCache;
};

#endif /* WORLD_WORLD_H */
