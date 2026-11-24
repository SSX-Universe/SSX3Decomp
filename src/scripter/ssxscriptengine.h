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
class cBXScriptEngine {
public:
    /* 0x000 */ char Unknown000[0x500];
};

// Video playback for scripted sequences (a base of cSSXScriptEngine at 0x500).
class cVidEngine {
public:
    void RenderVideo();

    /* 0x00 */ char Unknown00[0x10];
};

struct tSSXScriptSetupInfo {
    /* 0x00 */ char Unknown00[0x10];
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
    tSSXScriptSetupInfo* AllocScriptSetupInfo();

    /* 0x510 */ char Unknown510[0x38];
    /* 0x548 */ tSSXScriptSetupInfoLinked* mpSetupInfoUnused; // PSP 0x53C
};

#endif /* SCRIPTER_SSXSCRIPTENGINE_H */
