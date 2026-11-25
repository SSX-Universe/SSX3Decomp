#ifndef WORLD_WSCRIPTCACHE_H
#define WORLD_WSCRIPTCACHE_H

#include "common.h"

class cWorld;
struct tWScriptHeader;
struct tWScriptProcessData;

// The world scripts of one section. Size 0xC. Only the members used by decompiled code are declared.
class cWScriptCacheEntry {
public:
    const char* getWScriptScript(unsigned int index) const;
    int getNumProcessScripts() const;
    const tWScriptProcessData* getProcessScripts() const;
    void unload();
    const tWScriptHeader* getScriptHeader() const { return mpScriptHeader; }

    /* 0x0 */ char Unknown0[0x8];
    /* 0x8 */ tWScriptHeader* mpScriptHeader;
};

// The world scripts of the loaded sections. Size 0x10.
class cWScriptCache {
public:
    void unload(unsigned int section) { mpCache[section].unload(); }
    const tWScriptHeader* getScriptBase(unsigned int section) const;

    /* 0x0 */ cWorld* mpWorld;
    /* 0x4 */ cWScriptCacheEntry* mpCache;
    /* 0x8 */ unsigned int mNumSections;
    /* 0xC */ int mNumLoading;
};

#endif /* WORLD_WSCRIPTCACHE_H */
