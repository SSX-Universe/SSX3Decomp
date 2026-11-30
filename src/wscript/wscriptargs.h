#ifndef WSCRIPT_WSCRIPTARGS_H
#define WSCRIPT_WSCRIPTARGS_H

#include "common.h"
#include "realmem.h"
#include "luno/lunotable.h"
#include "wscript/wscriptman.h"

// The argument structs of the script functions (wscript/wscriptfunc): each function keeps a static copy of its
// defaults, copies it into a local and then overwrites the members the script passed.

// The unused last member of an argument struct (PSP name).
struct WScriptNullType {
};

// Copies the defaults over data and then stores each passed argument in the member its index picks; types gives
// the type of each member. A macro: an inline function loads types before the copy, and retail loads it after.
#define GET_SCRIPT_ARGS(data, defaults, types, numArgs, scriptArgs) \
    char* buffer = reinterpret_cast<char*>(data);                   \
    MEM_copy(buffer, defaults, sizeof(*(data)));                    \
    const luno::cLunoCArg* arg = (scriptArgs);                      \
    for (int i = 0; i < (numArgs); i++, arg++) {                    \
        int index = arg->Index;                                     \
        arg->getData(buffer + index * 4, (types)[index]);           \
    }

// RailFunc's arguments (PSP layout). Size 0xC.
struct tRailData {
    tRailData()
    {
        SplineId.m_ID = 0xFFFFFFFF;
    }
    tRailData(const WScriptNullType& null)
    {
        SplineId.m_ID = 0xFFFFFFFF;
        Cmd = 1;
        Null = null;
    }

    /* 0x0 */ tResourceID SplineId;
    /* 0x4 */ int Cmd;
    /* 0x8 */ WScriptNullType Null;
};

// MovieFunc's arguments (PSP layout). Size 0xC.
struct tMovieData {
    tMovieData()
    {
        InstId.m_ID = 0xFFFFFFFF;
    }
    tMovieData(const WScriptNullType& null)
    {
        InstId.m_ID = 0xFFFFFFFF;
        Cmd = 1;
        Null = null;
    }

    /* 0x0 */ tResourceID InstId;
    /* 0x4 */ int Cmd;
    /* 0x8 */ WScriptNullType Null;
};

// RemoveModifierFunc's arguments (PSP layout). Size 0xC.
struct tRemoveModifierData {
    tRemoveModifierData()
    {
        InstId.m_ID = 0xFFFFFFFF;
    }
    tRemoveModifierData(const WScriptNullType& null)
    {
        InstId.m_ID = 0xFFFFFFFF;
        Type = -1;
        Null = null;
    }

    /* 0x0 */ tResourceID InstId;
    /* 0x4 */ int Type;
    /* 0x8 */ WScriptNullType Null;
};

// NISFunc's arguments (PSP layout). Size 0xC.
struct tNISData {
    tNISData() {}
    tNISData(const WScriptNullType& null)
    {
        ScriptId = 0xFFFFFFFF;
        Cmd = 0;
        Null = null;
    }

    /* 0x0 */ unsigned int ScriptId;
    /* 0x4 */ int Cmd;
    /* 0x8 */ WScriptNullType Null;
};

// CollectPoolFunc's arguments (PSP layout). Size 0xC.
struct tCollectPoolData {
    tCollectPoolData() {}
    tCollectPoolData(const WScriptNullType& null)
    {
        PoolId = 0xFFFFFFFF;
        PoolSize = 1;
        Null = null;
    }

    /* 0x0 */ unsigned int PoolId;
    /* 0x4 */ int PoolSize;
    /* 0x8 */ WScriptNullType Null;
};

// CollectInstFunc's arguments (PSP layout). Size 0x58.
struct tCollectInstData {
    tCollectInstData()
    {
        InstId1.m_ID = 0xFFFFFFFF;
        InstId2.m_ID = 0xFFFFFFFF;
        InstId3.m_ID = 0xFFFFFFFF;
        InstId4.m_ID = 0xFFFFFFFF;
        InstId5.m_ID = 0xFFFFFFFF;
        InstId6.m_ID = 0xFFFFFFFF;
        InstId7.m_ID = 0xFFFFFFFF;
        InstId8.m_ID = 0xFFFFFFFF;
        InstId9.m_ID = 0xFFFFFFFF;
        InstId10.m_ID = 0xFFFFFFFF;
        InstId11.m_ID = 0xFFFFFFFF;
        InstId12.m_ID = 0xFFFFFFFF;
        InstId13.m_ID = 0xFFFFFFFF;
        InstId14.m_ID = 0xFFFFFFFF;
        InstId15.m_ID = 0xFFFFFFFF;
        InstId16.m_ID = 0xFFFFFFFF;
        InstId17.m_ID = 0xFFFFFFFF;
        InstId18.m_ID = 0xFFFFFFFF;
        InstId19.m_ID = 0xFFFFFFFF;
        InstId20.m_ID = 0xFFFFFFFF;
    }
    tCollectInstData(const WScriptNullType& null)
    {
        PoolId = 0xFFFFFFFF;
        InstId1.m_ID = 0xFFFFFFFF;
        InstId2.m_ID = 0xFFFFFFFF;
        InstId3.m_ID = 0xFFFFFFFF;
        InstId4.m_ID = 0xFFFFFFFF;
        InstId5.m_ID = 0xFFFFFFFF;
        InstId6.m_ID = 0xFFFFFFFF;
        InstId7.m_ID = 0xFFFFFFFF;
        InstId8.m_ID = 0xFFFFFFFF;
        InstId9.m_ID = 0xFFFFFFFF;
        InstId10.m_ID = 0xFFFFFFFF;
        InstId11.m_ID = 0xFFFFFFFF;
        InstId12.m_ID = 0xFFFFFFFF;
        InstId13.m_ID = 0xFFFFFFFF;
        InstId14.m_ID = 0xFFFFFFFF;
        InstId15.m_ID = 0xFFFFFFFF;
        InstId16.m_ID = 0xFFFFFFFF;
        InstId17.m_ID = 0xFFFFFFFF;
        InstId18.m_ID = 0xFFFFFFFF;
        InstId19.m_ID = 0xFFFFFFFF;
        InstId20.m_ID = 0xFFFFFFFF;
        Null = null;
    }

    /* 0x0 */ unsigned int PoolId;
    /* 0x4 */ tResourceID InstId1;
    /* 0x8 */ tResourceID InstId2;
    /* 0xC */ tResourceID InstId3;
    /* 0x10 */ tResourceID InstId4;
    /* 0x14 */ tResourceID InstId5;
    /* 0x18 */ tResourceID InstId6;
    /* 0x1C */ tResourceID InstId7;
    /* 0x20 */ tResourceID InstId8;
    /* 0x24 */ tResourceID InstId9;
    /* 0x28 */ tResourceID InstId10;
    /* 0x2C */ tResourceID InstId11;
    /* 0x30 */ tResourceID InstId12;
    /* 0x34 */ tResourceID InstId13;
    /* 0x38 */ tResourceID InstId14;
    /* 0x3C */ tResourceID InstId15;
    /* 0x40 */ tResourceID InstId16;
    /* 0x44 */ tResourceID InstId17;
    /* 0x48 */ tResourceID InstId18;
    /* 0x4C */ tResourceID InstId19;
    /* 0x50 */ tResourceID InstId20;
    /* 0x54 */ WScriptNullType Null;
};

// CollectFunc's arguments (PSP layout). Size 0xC.
struct tCollectData {
    tCollectData()
    {
        InstId.m_ID = 0xFFFFFFFF;
    }
    tCollectData(const WScriptNullType& null)
    {
        PoolId = 0xFFFFFFFF;
        InstId.m_ID = 0xFFFFFFFF;
        Null = null;
    }

    /* 0x0 */ unsigned int PoolId;
    /* 0x4 */ tResourceID InstId;
    /* 0x8 */ WScriptNullType Null;
};

// MissionFunc's arguments (PSP layout). Size 0xC.
struct tMissionData {
    tMissionData() {}
    tMissionData(const WScriptNullType& null)
    {
        MissionId = 0xFFFFFFFF;
        Cmd = -1;
        Null = null;
    }

    /* 0x0 */ unsigned int MissionId;
    /* 0x4 */ int Cmd;
    /* 0x8 */ WScriptNullType Null;
};

// CollectCountFunc's arguments (PSP layout). Size 0x8.
struct tCollectCountData {
    tCollectCountData() {}
    tCollectCountData(const WScriptNullType& null)
    {
        PoolId = 0xFFFFFFFF;
        Null = null;
    }

    /* 0x0 */ unsigned int PoolId;
    /* 0x4 */ WScriptNullType Null;
};

// AnimFrameFunc's arguments (PSP layout). Size 0x8.
struct tAnimFrameData {
    tAnimFrameData()
    {
        InstId.m_ID = 0xFFFFFFFF;
    }
    tAnimFrameData(const WScriptNullType& null)
    {
        InstId.m_ID = 0xFFFFFFFF;
        Null = null;
    }

    /* 0x0 */ tResourceID InstId;
    /* 0x4 */ WScriptNullType Null;
};

// AnimDirFunc's arguments (PSP layout). Size 0x8.
struct tAnimDirData {
    tAnimDirData()
    {
        InstId.m_ID = 0xFFFFFFFF;
    }
    tAnimDirData(const WScriptNullType& null)
    {
        InstId.m_ID = 0xFFFFFFFF;
        Null = null;
    }

    /* 0x0 */ tResourceID InstId;
    /* 0x4 */ WScriptNullType Null;
};

// FrameUpdateEventFunc's arguments (PSP layout). Size 0xC.
struct tFrameUpdateEventData {
    tFrameUpdateEventData()
    {
        InstId.m_ID = 0xFFFFFFFF;
    }
    tFrameUpdateEventData(const WScriptNullType& null)
    {
        InstId.m_ID = 0xFFFFFFFF;
        Frame = -1.0f;
        Null = null;
    }

    /* 0x0 */ tResourceID InstId;
    /* 0x4 */ float Frame;
    /* 0x8 */ WScriptNullType Null;
};

// GotoTaskFunc's arguments (PSP layout). Size 0x8.
struct tGotoTaskData {
    tGotoTaskData() {}
    tGotoTaskData(const WScriptNullType& null)
    {
        TaskId = 0xFFFFFFFF;
        Null = null;
    }

    /* 0x0 */ unsigned int TaskId;
    /* 0x4 */ WScriptNullType Null;
};

// AdvanceToTaskFunc's arguments (PSP layout). Size 0x8.
struct tAdvanceToTaskData {
    tAdvanceToTaskData() {}
    tAdvanceToTaskData(const WScriptNullType& null)
    {
        TaskId = 0xFFFFFFFF;
        Null = null;
    }

    /* 0x0 */ unsigned int TaskId;
    /* 0x4 */ WScriptNullType Null;
};

// RiderInVolumeFunc's arguments (PSP layout). Size 0x8.
struct tRiderInVolumeData {
    tRiderInVolumeData()
    {
        InstId.m_ID = 0xFFFFFFFF;
    }
    tRiderInVolumeData(const WScriptNullType& null)
    {
        InstId.m_ID = 0xFFFFFFFF;
        Null = null;
    }

    /* 0x0 */ tResourceID InstId;
    /* 0x4 */ WScriptNullType Null;
};

// SetGamePathFunc's arguments (PSP layout). Size 0x8.
struct tSetGamePathData {
    tSetGamePathData() {}
    tSetGamePathData(const WScriptNullType& null)
    {
        Path = -1;
        Null = null;
    }

    /* 0x0 */ int Path;
    /* 0x4 */ WScriptNullType Null;
};

// SetGameModeFunc's arguments (PSP layout). Size 0xC.
struct tSetGameModeData {
    tSetGameModeData() {}
    tSetGameModeData(const WScriptNullType& null)
    {
        Mode = -1;
        Cmd = -1;
        Null = null;
    }

    /* 0x0 */ int Mode;
    /* 0x4 */ int Cmd;
    /* 0x8 */ WScriptNullType Null;
};

// IsGamePathFunc's arguments (PSP layout). Size 0x8.
struct tIsGamePathData {
    tIsGamePathData() {}
    tIsGamePathData(const WScriptNullType& null)
    {
        Path = -1;
        Null = null;
    }

    /* 0x0 */ int Path;
    /* 0x4 */ WScriptNullType Null;
};

// IsGameModeFunc's arguments (PSP layout). Size 0x8.
struct tIsGameModeData {
    tIsGameModeData() {}
    tIsGameModeData(const WScriptNullType& null)
    {
        Mode = -1;
        Null = null;
    }

    /* 0x0 */ int Mode;
    /* 0x4 */ WScriptNullType Null;
};

// IsGameEventFunc's arguments (PSP layout). Size 0x8.
struct tIsGameEventData {
    tIsGameEventData() {}
    tIsGameEventData(const WScriptNullType& null)
    {
        Event = -1;
        Null = null;
    }

    /* 0x0 */ int Event;
    /* 0x4 */ WScriptNullType Null;
};

// SetCurrentInstanceFunc's arguments (PSP layout). Size 0x8.
struct tSetCurrentInstanceData {
    tSetCurrentInstanceData()
    {
        InstId.m_ID = 0xFFFFFFFF;
    }
    tSetCurrentInstanceData(const WScriptNullType& null)
    {
        InstId.m_ID = 0xFFFFFFFF;
        Null = null;
    }

    /* 0x0 */ tResourceID InstId;
    /* 0x4 */ WScriptNullType Null;
};

// ProcessFunc's arguments (PSP layout). Size 0xC.
struct tProcessData {
    tProcessData() {}
    tProcessData(const WScriptNullType& null)
    {
        ProcessId = 0xFFFFFFFF;
        Cmd = 0;
        Null = null;
    }

    /* 0x0 */ unsigned int ProcessId;
    /* 0x4 */ int Cmd;
    /* 0x8 */ WScriptNullType Null;
};

// EndMissionFunc's arguments (PSP layout). Size 0x8.
struct tEndMissionData {
    tEndMissionData() {}
    tEndMissionData(const WScriptNullType& null)
    {
        MissionId = 0xFFFFFFFF;
        Null = null;
    }

    /* 0x0 */ unsigned int MissionId;
    /* 0x4 */ WScriptNullType Null;
};

// EndProcessFunc's arguments (PSP layout). Size 0x8.
struct tEndProcessData {
    tEndProcessData() {}
    tEndProcessData(const WScriptNullType& null)
    {
        ProcessId = 0xFFFFFFFF;
        Null = null;
    }

    /* 0x0 */ unsigned int ProcessId;
    /* 0x4 */ WScriptNullType Null;
};

// EndTaskFunc's arguments (PSP layout). Size 0x8.
struct tEndTaskData {
    tEndTaskData() {}
    tEndTaskData(const WScriptNullType& null)
    {
        ProcessId = 0xFFFFFFFF;
        Null = null;
    }

    /* 0x0 */ unsigned int ProcessId;
    /* 0x4 */ WScriptNullType Null;
};

// AIRandomFunc's arguments (PSP layout). Size 0xC.
struct tAIRandomData {
    tAIRandomData() {}
    tAIRandomData(const WScriptNullType& null)
    {
        Lo = 0.0f;
        Hi = 1.0f;
        Null = null;
    }

    /* 0x0 */ float Lo;
    /* 0x4 */ float Hi;
    /* 0x8 */ WScriptNullType Null;
};

// CurrentTrickFunc's arguments (PSP layout). Size 0x8.
struct tCurrentTrickData {
    tCurrentTrickData() {}
    tCurrentTrickData(const WScriptNullType& null)
    {
        Cmd = -1;
        Null = null;
    }

    /* 0x0 */ int Cmd;
    /* 0x4 */ WScriptNullType Null;
};

// UpdateDisplayPointsFunc's arguments (PSP layout). Size 0xC.
struct tUpdateDisplayPointsData {
    tUpdateDisplayPointsData() {}
    tUpdateDisplayPointsData(const WScriptNullType& null)
    {
        Points = 0;
        Goal = -1;
        Null = null;
    }

    /* 0x0 */ int Points;
    /* 0x4 */ int Goal;
    /* 0x8 */ WScriptNullType Null;
};

// UpdateDisplayCountFunc's arguments (PSP layout). Size 0xC.
struct tUpdateDisplayCountData {
    tUpdateDisplayCountData() {}
    tUpdateDisplayCountData(const WScriptNullType& null)
    {
        Count = 0;
        Max = 0;
        Null = null;
    }

    /* 0x0 */ int Count;
    /* 0x4 */ int Max;
    /* 0x8 */ WScriptNullType Null;
};

// UpdateDisplayTicksFunc's arguments (PSP layout). Size 0xC.
struct tUpdateDisplayTicksData {
    tUpdateDisplayTicksData() {}
    tUpdateDisplayTicksData(const WScriptNullType& null)
    {
        Ticks = 0;
        Dir = -1;
        Null = null;
    }

    /* 0x0 */ int Ticks;
    /* 0x4 */ int Dir;
    /* 0x8 */ WScriptNullType Null;
};

// PassthroughGateFunc's arguments (PSP layout). Size 0x8.
struct tPassthroughGateData {
    tPassthroughGateData() {}
    tPassthroughGateData(const WScriptNullType& null)
    {
        GateId = -1;
        Null = null;
    }

    /* 0x0 */ int GateId;
    /* 0x4 */ WScriptNullType Null;
};

// ReplayFunc's arguments (PSP layout). Size 0x8.
struct tReplayData {
    tReplayData() {}
    tReplayData(const WScriptNullType& null)
    {
        Cmd = -1;
        Null = null;
    }

    /* 0x0 */ int Cmd;
    /* 0x4 */ WScriptNullType Null;
};

// CameraFunc's arguments (PSP layout). Size 0xC.
struct tCameraData {
    tCameraData() {}
    tCameraData(const WScriptNullType& null)
    {
        Cmd = 0;
        Type = 0;
        Null = null;
    }

    /* 0x0 */ int Cmd;
    /* 0x4 */ int Type;
    /* 0x8 */ WScriptNullType Null;
};

#endif /* WSCRIPT_WSCRIPTARGS_H */
