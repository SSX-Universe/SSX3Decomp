#ifndef WSCRIPT_WSCRIPTMAN_H
#define WSCRIPT_WSCRIPTMAN_H

#include "common.h"

class cWScriptProcess;

// An instance reference: section in the low byte, index above it; -1 when invalid.
struct tResourceID {
    static tResourceID Invalid()
    {
        tResourceID id;
        id.m_ID = 0xFFFFFFFF;
        return id;
    }

    union {
        unsigned int m_ID;
        struct {
            unsigned int m_Section : 8;
            unsigned int m_Index : 24;
        };
    };
};

// A pool of collectibles (instance IDs). Size 0x10C.
class cReplayFramePtr;

class cCollectPool {
public:
    void init();
    void writeToReplayFrame(cReplayFramePtr* frame);

    /* 0x000 */ unsigned int PoolId;
    /* 0x004 */ int Size;
    /* 0x008 */ int NumInstIds;
    /* 0x00C */ tResourceID InstIds[64];
};
class cWScriptMission;
struct tTrickNameDef;

// Singly linked list of script processes, chained through cWScriptProcess::Next. Size 0x4.
class cProcessList {
public:
    cProcessList();
    ~cProcessList();

    void deleteAll();
    void unloadSection(unsigned int sectionId);
    void addProcess(cWScriptProcess* process);
    void appendProcess(cWScriptProcess* process);
    void addProcess(cWScriptMission* mission);
    bool removeProcess(cWScriptProcess* process);
    cWScriptProcess* removeHead();
    int getCount() const;
    cWScriptProcess* findProcess(unsigned int processId) const;
    cWScriptProcess* findProcess(const char* name) const;
    cWScriptMission* findMission(unsigned int processId) const;
    cWScriptMission* findMission(const char* name) const;
    bool findProcess(cWScriptProcess* process) const;

    cWScriptProcess* getHead() const { return List; }

    /* 0x0 */ cWScriptProcess* List;
};

struct tMissionMenuQueueEntry {
    /* 0x0 */ unsigned int MissionId;
    /* 0x4 */ int Cmd;
    /* 0x8 */ int Being;
};

// Mission commands from the front end, waiting to be run. Size 0xC8.
struct tMissionMenuQueue {
    tMissionMenuQueue();
    void init();

    /* 0x00 */ int Current;
    /* 0x04 */ int Next;
    /* 0x08 */ tMissionMenuQueueEntry Queue[16];
};

class cWorld;
struct tWScriptProcessData;
namespace luno {
class cLunoTable;
}

// The world-script manager. The PS2 base class (cWScriptManState) is 0x84 bytes smaller than the PSP
// build's, and there is one word less between World and IdleList. Only the members used by decompiled code
// are declared.
struct tInstanceRecord;

class cWScriptMan {
public:
    void eventTrick(const tTrickNameDef* trick);

    static cWScriptMan* TheWScriptMan;

    bool hasOnExpireScript(tInstanceRecord* instance) const;
    void doOnExpireScript(tInstanceRecord* instance);
    void updateMissionPoints(int points, int goal);
    int getBeing() const { return Being; }
    void purgeGlobalTables();
    void unloadSection(unsigned int sectionId);
    void activeSection(unsigned int sectionId);
    void purgeMissions();
    void runScriptCode(cWScriptProcess* process, const char* code);
    void updateMissionCount(int count, int max);
    void updateMissionTicks(int ticks, int direction);
    void updateMissionHeight(int height, tInstanceRecord* instance);
    cWScriptProcess* addProcess(unsigned int sectionId, const tWScriptProcessData* data, bool start);
    const char* getScriptCode(tResourceID scriptId) const;
    void purgeSection(unsigned int sectionId);

    /* 0x000 */ int Being;
    /* 0x004 */ bool MissionPointsEnable;
    /* 0x008 */ int MissionPoints;
    /* 0x00C */ int MissionPointsGoal;
    /* 0x010 */ bool MissionCountEnable;
    /* 0x014 */ int MissionCount;
    /* 0x018 */ int MissionCountMax;
    /* 0x01C */ bool MissionTicksEnable;
    /* 0x020 */ int MissionTicks;
    /* 0x024 */ int MissionTicksDir;
    /* 0x028 */ bool MissionHeightEnable;
    /* 0x02C */ tResourceID MissionHeightInstId;
    /* 0x030 */ int MissionHeight;
    /* 0x034 */ char Unknown034[0x258];
    /* 0x28C */ cWorld* World;
    /* 0x290 */ char Unknown290[0x24];
    /* 0x2B4 */ cProcessList IdleList;
    /* 0x2B8 */ cProcessList ActiveList;
    /* 0x2BC */ cProcessList AddList;
    /* 0x2C0 */ cCollectPool CollectPools[1];
    /* 0x3CC */ luno::cLunoTable* GlobalTables[50];
};

#endif /* WSCRIPT_WSCRIPTMAN_H */
