#ifndef SCRIPTER_SSXSCRIPTENGINE_H
#define SCRIPTER_SSXSCRIPTENGINE_H

#include "common.h"

// A loaded script data bank. Size 0x54.
struct tSSXScriptBankInfo {
    void Clear();

    /* 0x00 */ void* dataBankHandle;
    /* 0x04 */ int dataIdentifier;  // -1 when unused
    /* 0x08 */ int asyncHandle;
    /* 0x0C */ bool dynamicMem;
    /* 0x10 */ int bankMemSize;
    /* 0x14 */ char debugFileName[64];
};

// The base script engine. Only its size is known so far.
// One attached script (On Tour's tBXScriptState). 8 bytes.
struct tBXScriptState {
    /* 0x0 */ const char* pScriptData;
    /* 0x4 */ unsigned short numLocks;
};

class cBXScriptEngine {
public:
    void StopScriptAll();
    bool AttachScript(void* scriptData, int index);

    /* 0x000 */ char Unknown000[0x2B0];
    /* 0x2B0 */ tBXScriptState* mpScriptDatabase;
    /* 0x2B4 */ int mScriptDatabaseSize;
    /* 0x2B8 */ char Unknown2B8[0x248];
};

// Video playback for scripted sequences (a base of cSSXScriptEngine at 0x500).
class cVidEngine {
public:
    void RenderVideo();

    /* 0x00 */ char Unknown00[0x10];
};

struct tSSXScriptSetupInfo {
    /* 0x00 */ int mainCharAIIndex;
    /* 0x04 */ int supportChar0AIIndex;
    /* 0x08 */ int supportChar1AIIndex;
    /* 0x0C */ int viewIndex;
};

// A queue of scripted sequences (NIS). Size 0xCC.
struct tNISList {
    bool IsPauseMenuAllowed();

    /* 0x00 */ char Unknown00[0xCC];
};

struct tSSXScriptSetupInfoLinked : public tSSXScriptSetupInfo {
    /* 0x10 */ tSSXScriptSetupInfoLinked* pNext;
};

// SSX's script engine. Bases as in the PSP build: cBXScriptEngine at 0x0, cVidEngine at 0x500 (cDataManager
// follows at 0x510, not declared yet). PS2 members sit 0xC later than the PSP ones. Only the members used by
// decompiled code are declared.
class cSSXScriptEngine : public cBXScriptEngine, public cVidEngine {
public:
    void Render();
    void Restart();
    void ForceEndScriptsAll();
    void ResetNISListAll();
    void ResetIdleListAll();
    bool IsPauseMenuAllowed();
    void OnScriptDataReleased(int dataIdentifier);
    int GetBankNumberByDataIdentifier(int dataIdentifier, int type);
    void PurgeScriptBank(int bank);
    tSSXScriptSetupInfo* AllocScriptSetupInfo();
    void ReleaseScriptSetupInfo(tSSXScriptSetupInfo* info);
    void DeInit();

    /* 0x510 */ char Unknown510[0x38];
    /* 0x548 */ tSSXScriptSetupInfoLinked* mpSetupInfoUnused; // PSP 0x53C
    /* 0x54C */ tNISList* mpNISLists;
    /* 0x550 */ int mPlayingNISList; // eNISList
    /* 0x554 */ int mNumFramesNoSkip;
};

#endif /* SCRIPTER_SSXSCRIPTENGINE_H */
