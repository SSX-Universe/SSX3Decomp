#ifndef WORLD_WSCRIPTCACHE_H
#define WORLD_WSCRIPTCACHE_H

#include "common.h"
#include "object/instancenode.h"
#include "wscript/wscriptman.h"
#include "bx/bxstring.h"

class cWorld;
struct tWScriptMissionData;
// An instance's script header: the ids of its scripts by kind. Size 0x18.
struct tWScriptHeader {
    /* 0x00 */ tResourceID Ids[6];
};
struct tWScriptGlobalData; // a global script's entry in the world data; not declared yet
// A world script file's header (PSP name and size 0x5C). The PSP names the counts; the members
// after each count are unnamed there and are named here after their counts (descriptive names). Only the
// members used by decompiled code are declared.
struct tScriptFileHeader {
    /* 0x00 */ char Cookie[4];
    /* 0x04 */ char Coldfusion[4];
    /* 0x08 */ char ScriptCookie[4];
    /* 0x0C */ int WorldCheckSum;
    /* 0x10 */ int NumGlobalScriptData;
    /* 0x14 */ const tWScriptGlobalData* GlobalScriptData; // the global script data (getGlobalScripts)
    /* 0x18 */ int NumInstanceScriptData;
    /* 0x1C */ const struct tWScriptHeader* InstanceScriptData; // the instance script headers (getWScriptHeaderId)
    /* 0x20 */ int NumMissionScriptData; // PSP name (tScriptFileHeader)
    /* 0x24 */ const tWScriptMissionData* MissionScriptData; // the mission script data (getMissionScripts)
    /* 0x28 */ int NumProcessScriptData; // PSP name (tScriptFileHeader)
    /* 0x2C */ const struct tWScriptProcessData* ProcessScriptData; // the process script data (getProcessScripts)
    /* 0x30 */ int NumTaskScriptData; // PSP name
    /* 0x34 */ const struct tWScriptTaskData* TaskScriptData; // the task script data
    /* 0x38 */ unsigned int NumWScriptScriptHeaders;
    /* 0x3C */ const char** WScriptScriptHeaders; // the script table getWScriptScript indexes
    /* 0x40 */ char* CollideRecords; // PSP name (in an anonymous union there): the block the collide records lie in
    /* 0x44 */ int NumCollideHandleTable; // PSP name: one per instance of the section
    /* 0x48 */ unsigned short* CollideHandleTable; // each instance's index into the collide records
    /* 0x4C */ int NumCollideRecords; // PSP name
    /* 0x50 */ tCollideRecord** CollideRecordEntryTable; // PSP name: the collide records
    /* 0x54 */ int NumSplineData; // PSP name
    /* 0x58 */ struct tWScriptSplineData* SplineData; // one per spline of the section
};

// A spline's script settings (no PSP name; the PSP reads the two shorts as tmp[0] and tmp[1]). Size 0x4.
struct tWScriptSplineData {
    /* 0x0 */ short Flags; // the high half of the spline's m_iFlags
    /* 0x2 */ short SurfaceType;
};
struct tWScriptProcessData;

// The world scripts of one section. Size 0xC. Only the members used by decompiled code are declared.
class cWScriptCacheEntry {
public:
    cWScriptCacheEntry();
    ~cWScriptCacheEntry();
    // Finishes an asynchronous load: unpacks the file and keeps the data.
    void update();
    // Starts loading a script file by name.
    void load(const cBXString& name);
    // Takes script data that is already in memory (streamed with its section) and resolves it.
    void load(unsigned int sectionId, tScriptFileHeader* pData);
    const char* getWScriptScript(unsigned int scriptIndex) const;
    int getNumProcessScripts() const;
    int getNumGlobalScripts() const;
    int getNumMissionScripts() const;
    const tWScriptGlobalData* getGlobalScripts() const;
    tResourceID getWScriptHeaderId(const tInstanceRecord* inst, int entry) const;
    const tWScriptProcessData* getProcessScripts() const;
    const tWScriptMissionData* getMissionScripts() const;
    void unload();
    void resolve(cWorld* world, unsigned int sectionId);
    bool hasScriptData() const { return mState > 1 && mpScriptHeader != 0; }
    const tScriptFileHeader* getScriptHeader() const { return mpScriptHeader; }

    /* 0x0 */ short mState;
    /* 0x2 */ short mStreamed;
    /* 0x4 */ int mAsyncHandle;
    /* 0x8 */ tScriptFileHeader* mpScriptHeader;
};

// The world scripts of the loaded sections. Size 0x10.
class cWScriptCache {
public:
    cWScriptCache(cWorld* world);
    ~cWScriptCache();
    void init(int numSections);
    void update();
    void load(unsigned int sectionId, const cBXString& fileName);
    void load(unsigned int sectionId, tScriptFileHeader* pData);
    void unload(unsigned int sectionId) { mpCache[sectionId].unload(); }
    bool hasScriptData(unsigned int sectionId) const { return mpCache[sectionId].hasScriptData(); }
    const tScriptFileHeader* getScriptBase(unsigned int sectionId) const;
    bool isResolved(unsigned int sectionId) const { return mpCache[sectionId].mState == 3; }
    tResourceID getWScriptHeaderId(const tInstanceRecord* inst, int entry) const
    {
        return mpCache[inst->m_RID.m_bfRID.m_uiSectionID].getWScriptHeaderId(inst, entry);
    }

    /* 0x0 */ cWorld* mpWorld;
    /* 0x4 */ cWScriptCacheEntry* mpCache;
    /* 0x8 */ unsigned int mNumSections;
    /* 0xC */ int mNumLoading;

    static cWScriptCache* mpWScriptCache; // small data
};

#endif /* WORLD_WSCRIPTCACHE_H */
