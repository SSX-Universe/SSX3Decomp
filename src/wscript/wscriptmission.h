#ifndef WSCRIPT_WSCRIPTMISSION_H
#define WSCRIPT_WSCRIPTMISSION_H

// Keeps cWScriptMission's vtable out of the objects that include this header: retail's copy is the
// INCLUDE_RODATA in wscript/wscriptmission, and a compiled one would not diff clean against it.
#pragma interface

#include "common.h"
#include "be/be.h"
#include "wscript/wscriptprocess.h"

// A mission entry in the world data (PSP layout). Size 0x54.
struct tWScriptMissionData : public tWScriptProcessData {
    /* 0x40 */ tResourceID MissionScriptId[4];
    /* 0x50 */ int MissionScope;
};

// A script process that is a mission: it can be passed or failed and awards a medal. Size 0x78 (the PS2
// allocates that much, so the PSP build's MedalLevel at 0x78 isn't here).
class cWScriptMission : public cWScriptProcess {
public:
    cWScriptMission(cWScriptMan* manager, unsigned int processId, const tWScriptMissionData* data, int sortKey);
    ~cWScriptMission();
    void processStart();
    void processComplete();
    bool isMission() const { return true; }
    bool isScopeLocal() const { return Scope == 2; }

    void processComplete(eBEMedalID medal);
    // Virtual order from the PS2 vtable (0x00489A30): missionRestart, then three slots not matched to names yet.
    virtual void missionRestart();
    virtual void func_00307308();
    virtual void func_003074C0();
    virtual void func_00307568();
    void missionPass();
    void missionFail();
    void missionUpdateWorld();
    void addLeaderBoardPoints(eBEMedalID medal);

    /* 0x60 */ int Scope;
    /* 0x64 */ int SortKey;
    /* 0x68 */ const char* MissionScriptCode[4];
};

#endif /* WSCRIPT_WSCRIPTMISSION_H */
