#ifndef WSCRIPT_WSCRIPTMISSION_H
#define WSCRIPT_WSCRIPTMISSION_H

#include "common.h"
#include "be/be.h"
#include "wscript/wscriptprocess.h"

struct tWScriptMissionData;

// A script process that is a mission: it can be passed or failed and awards a medal. Size 0x7C.
class cWScriptMission : public cWScriptProcess {
public:
    cWScriptMission(cWScriptMan* manager, unsigned int processId, const tWScriptMissionData* data, int scope);
    ~cWScriptMission();
    void processStart();
    void processComplete();
    bool isMission() const { return true; }
    bool isScopeLocal() const { return Scope == 2; }

    void processComplete(eBEMedalID medal);
    void missionRestart();
    void missionPass();
    void missionFail();
    void missionUpdateWorld();
    void addLeaderBoardPoints(eBEMedalID medal);

    /* 0x60 */ int Scope;
    /* 0x64 */ int SortKey;
    /* 0x68 */ const char* MissionScriptCode[4];
    /* 0x78 */ eBEMedalID MedalLevel;
};

#endif /* WSCRIPT_WSCRIPTMISSION_H */
