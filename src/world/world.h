#ifndef WORLD_WORLD_H
#define WORLD_WORLD_H

#include "common.h"

class cWorldCache;
struct tInstanceRecord;
struct tPolyModelList;
class cWScriptCache;
class cWorldPainterMan;
namespace nash {
class Nash;
}
#include "wscript/wscriptman.h"

struct tModelRecord;
struct tSplineRecord;
struct tWScriptMissionData;
struct tWScriptProcessData;
struct tWScriptGlobalData;

// The loaded world. Only the members used by decompiled code are declared.
class cWorld {
public:
    static cWorld* getTheWorld() { return m_pTheWorld; }
    static cWorld* m_pTheWorld;
    ~cWorld();
    void init();
    void load(const char* name, nash::Nash* nash);
    tModelRecord* getModelResource(tResourceID id); // inline in world/worldcache.h
    tSplineRecord* getSplineResource(tResourceID id); // inline in world/worldcache.h
    tPolyModelList* getPolyModelInfo(const tInstanceRecord* instance);
    void update();
    tResourceID getWScriptHeaderId(const tInstanceRecord* instance, int index) const;
    void resetMap();
    int getNumGlobalScripts(unsigned int section) const;
    int getNumMissionScripts(unsigned int section) const;
    const tWScriptGlobalData* getGlobalScripts(unsigned int section) const;
    int getNumProcessScripts(unsigned int section) const;
    const tWScriptProcessData* getProcessScripts(unsigned int section) const;
    const tWScriptMissionData* getMissionScripts(unsigned int section) const;
    const char* getWScriptScript(const tResourceID& scriptId);
    cWScriptCache* getWScriptCache() const { return m_pWScriptCache; }

    /* 0x0 */ cWorldCache* m_pWorldCache;
    /* 0x4 */ cWScriptCache* m_pWScriptCache;
    /* 0x8 */ cWorldPainterMan* m_pWorldPainterMan;
};

#endif /* WORLD_WORLD_H */
