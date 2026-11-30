#include "common.h"
#ifdef SKIP_ASM
#include "realmem.h"
#include "luno/lunotable.h"
#include "wscript/wscriptman.h"
#include "wscript/wscriptprocess.h"
#include "wscript/wscriptargs.h"
#include "object/railmannode.h"
#include "object/instancenode.h"
#include "world/world.h"
#include "world/worldcache.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "main/gamemodeman.h"
#include "replay/replay.h"
#include "ai/ai.h"
#include "ai/rider.h"
#include "bx/bxutil.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include "scripter/ssxscriptengine.h"
#include "main/sectionman.h"
#include "object/movenode.h"
#include "object/modifierblock.h"

void func_00303D88(int path);
bool func_00303D90(unsigned int path);
bool func_00303DF8(unsigned int mode);
bool func_00303E60(unsigned int gameEvent);

// The rider that the running script is for.
static inline cRider* GetRider(int being)
{
    cBeing* rider = SSXApp->getGame()->AI->getRider(being);
    return static_cast<cRider*>(rider);
}

static inline cRider* GetScriptRider() { return GetRider(cWScriptMan::TheWScriptMan->Being); }

static inline bool IsRiderHumanPlayer(int being)
{
    if (being != -1) {
        return !GetRider(being)->isComputer();
    }
    return false;
}

// Whether the running script is for a human player's rider.
static inline bool IsScriptRiderHuman() { return IsRiderHumanPlayer(cWScriptMan::TheWScriptMan->Being); }

// The instance a script argument names, or the script's own instance.
static inline tInstanceRecord* GetScriptInstance(const tResourceID& instId)
{
    return instId == tResourceID::Invalid() ? cWScriptMan::TheWScriptMan->Inst
                                            : cWorld::getTheWorld()->getInstanceResource(instId);
}

// The section mode a script's mode number stands for.
static inline eSectionManMode GetScriptSectionMode(unsigned int mode)
{
    eSectionManMode result = kSMMode_None;
    if (mode < 8) {
        static const eSectionManMode sModes[] = {kSMMode_None, kSMMode_Freeride, kSMMode_Race, kSMMode_SlopeStype,
                                                 kSMMode_BigAir, kSMMode_HalfPipe, kSMMode_TimeChallenge,
                                                 kSMMode_Default};
        result = sModes[mode];
    }
    return result;
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", func_002FEE98);

INCLUDE_ASM("wscript/wscriptfunc", func_002FF1C8);

INCLUDE_ASM("wscript/wscriptfunc", func_002FF390);

INCLUDE_ASM("wscript/wscriptfunc", func_002FF5E8);

INCLUDE_ASM("wscript/wscriptfunc", func_002FF850);

INCLUDE_ASM("wscript/wscriptfunc", func_002FF9A8);

INCLUDE_ASM("wscript/wscriptfunc", func_002FFB50);

INCLUDE_ASM("wscript/wscriptfunc", func_002FFD58);

INCLUDE_ASM("wscript/wscriptfunc", func_002FFF00);

INCLUDE_ASM("wscript/wscriptfunc", func_003000A8);

INCLUDE_ASM("wscript/wscriptfunc", func_00300260);

INCLUDE_ASM("wscript/wscriptfunc", func_00300418);

INCLUDE_ASM("wscript/wscriptfunc", func_003005E8);

INCLUDE_ASM("wscript/wscriptfunc", func_00300770);

INCLUDE_ASM("wscript/wscriptfunc", func_00300948);

INCLUDE_ASM("wscript/wscriptfunc", RailFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Turns a rail spline on or off.
luno::cLunoVar RailFunc(int numArgs, luno::cLunoCArg* args)
{
    static tRailData sDefaults = tRailData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarInt, luno::kLunoVarInt};
    tRailData data;
    tRailData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    if (params->SplineId != tResourceID::Invalid()) {
        if (params->Cmd == 1) {
            cRailManNode::addRail(params->SplineId, 1);
        } else if (params->Cmd == 0) {
            cRailManNode::addRail(params->SplineId, 0);
        }
    }
    return D_004C9098;
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", NISFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Queues a NIS by script ID or category, or plays the queued list.
luno::cLunoVar NISFunc(int numArgs, luno::cLunoCArg* args)
{
    static tNISData sDefaults = tNISData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarIndex, luno::kLunoVarInt};
    tNISData data;
    tNISData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    unsigned int scriptId = params->ScriptId;
    switch (params->Cmd) {
    case 0:
        ScriptEngine->AddToNISListByScriptHashID(static_cast<eNISList>(0), scriptId, 3, -1, -1, -1);
        ScriptEngine->ReadyNISList(static_cast<eNISList>(0));
        break;
    case 1:
        ScriptEngine->AddToNISListByScriptCategory(static_cast<eNISList>(0),
                                                   static_cast<eSSXScriptCategory>(scriptId), 3, false, -1, -1,
                                                   -1);
        ScriptEngine->ReadyNISList(static_cast<eNISList>(0));
        break;
    case 2:
        ScriptEngine->PlayNISList(static_cast<eNISList>(0), true, false);
        break;
    }
    return D_004C9098;
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", CollectPoolFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Creates a collectible pool.
luno::cLunoVar CollectPoolFunc(int numArgs, luno::cLunoCArg* args)
{
    static tCollectPoolData sDefaults = tCollectPoolData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarIndex, luno::kLunoVarInt};
    tCollectPoolData data;
    tCollectPoolData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    if (params->PoolId != 0xFFFFFFFF) {
        cWScriptMan::TheWScriptMan->collectPool(params->PoolId, params->PoolSize);
    }
    return D_004C9098;
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", CollectInstFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Adds up to 20 instances to a collectible pool.
luno::cLunoVar CollectInstFunc(int numArgs, luno::cLunoCArg* args)
{
    static tCollectInstData sDefaults = tCollectInstData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarIndex, luno::kLunoVarIndex, luno::kLunoVarIndex, luno::kLunoVarIndex, luno::kLunoVarIndex, luno::kLunoVarIndex, luno::kLunoVarIndex, luno::kLunoVarIndex, luno::kLunoVarIndex, luno::kLunoVarIndex, luno::kLunoVarIndex, luno::kLunoVarIndex, luno::kLunoVarIndex, luno::kLunoVarIndex, luno::kLunoVarIndex, luno::kLunoVarIndex, luno::kLunoVarIndex, luno::kLunoVarIndex, luno::kLunoVarIndex, luno::kLunoVarIndex, luno::kLunoVarIndex};
    tCollectInstData data;
    tCollectInstData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    if (params->PoolId != 0xFFFFFFFF) {
        cWScriptMan::TheWScriptMan->collectInst(params->PoolId, &params->InstId1, 20);
    }
    return D_004C9098;
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", CollectFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Collects an instance into the script rider's pool (the current instance by default).
luno::cLunoVar CollectFunc(int numArgs, luno::cLunoCArg* args)
{
    int being = cWScriptMan::TheWScriptMan->Being;
    if (IsRiderHumanPlayer(being)) {
        static tCollectData sDefaults = tCollectData(WScriptNullType());
        static const luno::eLunoVarType sTypes[] = {luno::kLunoVarIndex, luno::kLunoVarInt};
        tCollectData data;
        tCollectData* params = &data;
        GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

        if (params->PoolId != 0xFFFFFFFF) {
            if (params->InstId == tResourceID::Invalid()) {
                params->InstId = cWScriptMan::TheWScriptMan->Inst->m_RID;
            }
            cWScriptMan::TheWScriptMan->collect(being, params->PoolId, params->InstId);
            return luno::cLunoVar(1);
        }
    }
    return luno::cLunoVar(0);
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", MissionFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Runs a mission command and returns its result.
luno::cLunoVar MissionFunc(int numArgs, luno::cLunoCArg* args)
{
    static tMissionData sDefaults = tMissionData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarIndex, luno::kLunoVarInt};
    tMissionData data;
    tMissionData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    if (params->MissionId != 0xFFFFFFFF) {
        return luno::cLunoVar(cWScriptMan::TheWScriptMan->doMissionCmd(params->MissionId, params->Cmd, -1));
    }
    return D_004C9098;
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", MovieFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Movies are not played from scripts on PS2.
luno::cLunoVar MovieFunc(int numArgs, luno::cLunoCArg* args)
{
    static tMovieData sDefaults = tMovieData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarInt, luno::kLunoVarInt};
    tMovieData data;
    tMovieData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    if (params->InstId != tResourceID::Invalid()) {
    }
    return D_004C9098;
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", CollectCountFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Returns a pool's collected count.
luno::cLunoVar CollectCountFunc(int numArgs, luno::cLunoCArg* args)
{
    static tCollectCountData sDefaults = tCollectCountData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarIndex};
    tCollectCountData data;
    tCollectCountData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    if (params->PoolId != 0xFFFFFFFF) {
        return luno::cLunoVar(cWScriptMan::TheWScriptMan->collectCount(params->PoolId));
    }
    return luno::cLunoVar(0);
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", AnimFrameFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Returns an instance's animation frame, or -1.
luno::cLunoVar AnimFrameFunc(int numArgs, luno::cLunoCArg* args)
{
    static tAnimFrameData sDefaults = tAnimFrameData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarIndex};
    tAnimFrameData data;
    tAnimFrameData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    tInstanceRecord* inst = GetScriptInstance(params->InstId);
    if (inst != 0) {
        cInstanceNode* node = inst->m_pActiveNode;
        return luno::cLunoVar(node != 0 ? node->getAnimFrame() : -1.0f);
    }
    return luno::cLunoVar(-1.0f);
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", AnimDirFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Returns an instance's animation direction, or 0.
luno::cLunoVar AnimDirFunc(int numArgs, luno::cLunoCArg* args)
{
    static tAnimDirData sDefaults = tAnimDirData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarIndex};
    tAnimDirData data;
    tAnimDirData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    tInstanceRecord* inst = GetScriptInstance(params->InstId);
    if (inst != 0) {
        cInstanceNode* node = inst->m_pActiveNode;
        int dir = 0;
        if (node != 0) {
            dir = node->getAnimDir();
        }
        return luno::cLunoVar(dir);
    }
    return luno::cLunoVar(0);
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", FrameUpdateEventFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
luno::cLunoVar FrameUpdateEventFunc(int numArgs, luno::cLunoCArg* args)
{
    static tFrameUpdateEventData sDefaults = tFrameUpdateEventData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarInt, luno::kLunoVarFloat};
    tFrameUpdateEventData data;
    tFrameUpdateEventData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    tInstanceRecord* inst = GetScriptInstance(params->InstId);
    if (inst != 0) {
        cInstanceNode* node = inst->m_pActiveNode;
        return luno::cLunoVar(node != 0 ? node->frameUpdateEvent(params->Frame * (1.0f / 30.0f)) : 0);
    }
    return luno::cLunoVar(0);
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", GotoTaskFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
luno::cLunoVar GotoTaskFunc(int numArgs, luno::cLunoCArg* args)
{
    static tGotoTaskData sDefaults = tGotoTaskData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarIndex};
    tGotoTaskData data;
    tGotoTaskData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    cWScriptMan::TheWScriptMan->gotoTask(params->TaskId);
    return luno::cLunoVar(0);
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", AdvanceToTaskFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
luno::cLunoVar AdvanceToTaskFunc(int numArgs, luno::cLunoCArg* args)
{
    static tAdvanceToTaskData sDefaults = tAdvanceToTaskData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarIndex};
    tAdvanceToTaskData data;
    tAdvanceToTaskData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    cWScriptMan::TheWScriptMan->advanceToTask(params->TaskId);
    return luno::cLunoVar(0);
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", RiderInVolumeFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
luno::cLunoVar RiderInVolumeFunc(int numArgs, luno::cLunoCArg* args)
{
    static tRiderInVolumeData sDefaults = tRiderInVolumeData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarIndex};
    tRiderInVolumeData data;
    tRiderInVolumeData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    tInstanceRecord* inst = GetScriptInstance(params->InstId);
    if (inst != 0) {
        int inside = 1;
        if (GetScriptRider()->isIntersecting()) {
            return luno::cLunoVar(inside);
        }
    }
    return luno::cLunoVar(0);
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", SetGamePathFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
luno::cLunoVar SetGamePathFunc(int numArgs, luno::cLunoCArg* args)
{
    static tSetGamePathData sDefaults = tSetGamePathData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarInt};
    tSetGamePathData data;
    tSetGamePathData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    func_00303D88(params->Path);
    return D_004C9098;
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", SetGameModeFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
luno::cLunoVar SetGameModeFunc(int numArgs, luno::cLunoCArg* args)
{
    static tSetGameModeData sDefaults = tSetGameModeData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarInt, luno::kLunoVarInt};
    tSetGameModeData data;
    tSetGameModeData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    if (IsScriptRiderHuman()) {
        int modeNum = params->Mode;
        int cmd = params->Cmd;
        cSectionMan* sectionMan = SSXApp->getGame()->SectionMan;
        eSectionManMode mode = GetScriptSectionMode(modeNum);
        if (cmd == 0) {
            if (mode != kSMMode_Freeride) {
                cWScriptMan::TheWScriptMan->failActiveLocalMission();
            }
            sectionMan->eventbegin(mode);
        }
    }
    return D_004C9098;
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", sectionCommand__Fiii);

INCLUDE_ASM("wscript/wscriptfunc", RemoveModifierFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
luno::cLunoVar RemoveModifierFunc(int numArgs, luno::cLunoCArg* args)
{
    static tRemoveModifierData sDefaults = tRemoveModifierData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarInt, luno::kLunoVarInt};
    tRemoveModifierData data;
    tRemoveModifierData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    tInstanceRecord* inst = GetScriptInstance(params->InstId);
    if (inst != 0) {
        cInstanceNode* node = inst->m_pActiveNode;
        int type = params->Type;
        if (node != 0) {
            if (node->isMoveNode()) {
                cMoveNode* move = static_cast<cMoveNode*>(inst->m_pActiveNode);
                switch (type) {
                case 0:
                    if (move->ModifierBlock != 0) {
                        move->ModifierBlock->fadeEffectModifier();
                    }
                    break;
                case 1:
                    if (move->ModifierBlock != 0) {
                        move->ModifierBlock->remHaloModifier();
                    }
                    break;
                }
            }
        }
    }
    return D_004C9098;
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", IsGamePathFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
luno::cLunoVar IsGamePathFunc(int numArgs, luno::cLunoCArg* args)
{
    static tIsGamePathData sDefaults = tIsGamePathData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarInt};
    tIsGamePathData data;
    tIsGamePathData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    int result = func_00303D90(params->Path);
    return luno::cLunoVar(result);
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", IsGameModeFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
luno::cLunoVar IsGameModeFunc(int numArgs, luno::cLunoCArg* args)
{
    static tIsGameModeData sDefaults = tIsGameModeData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarInt};
    tIsGameModeData data;
    tIsGameModeData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    int result = func_00303DF8(params->Mode);
    return luno::cLunoVar(result);
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", IsGameEventFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
luno::cLunoVar IsGameEventFunc(int numArgs, luno::cLunoCArg* args)
{
    static tIsGameEventData sDefaults = tIsGameEventData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarInt};
    tIsGameEventData data;
    tIsGameEventData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    int result = func_00303E60(params->Event);
    return luno::cLunoVar(result);
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", SetCurrentInstanceFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
luno::cLunoVar SetCurrentInstanceFunc(int numArgs, luno::cLunoCArg* args)
{
    static tSetCurrentInstanceData sDefaults = tSetCurrentInstanceData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarInt};
    tSetCurrentInstanceData data;
    tSetCurrentInstanceData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    cWScriptMan* man = cWScriptMan::TheWScriptMan;
    man->Inst = cWorld::getTheWorld()->getInstanceResource(params->InstId);
    return D_004C9098;
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", ProcessFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
luno::cLunoVar ProcessFunc(int numArgs, luno::cLunoCArg* args)
{
    static tProcessData sDefaults = tProcessData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarIndex, luno::kLunoVarInt};
    tProcessData data;
    tProcessData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    cWScriptMan::TheWScriptMan->doProcessCmd(params->ProcessId, params->Cmd);
    return D_004C9098;
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", EndMissionFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
luno::cLunoVar EndMissionFunc(int numArgs, luno::cLunoCArg* args)
{
    static tEndMissionData sDefaults = tEndMissionData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarIndex};
    tEndMissionData data;
    tEndMissionData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    cWScriptMan::TheWScriptMan->doMissionCmd(params->MissionId, 0, -1);
    return D_004C9098;
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", EndProcessFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
luno::cLunoVar EndProcessFunc(int numArgs, luno::cLunoCArg* args)
{
    static tEndProcessData sDefaults = tEndProcessData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarIndex};
    tEndProcessData data;
    tEndProcessData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    cWScriptMan::TheWScriptMan->doProcessCmd(params->ProcessId, 0);
    return D_004C9098;
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", EndTaskFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
luno::cLunoVar EndTaskFunc(int numArgs, luno::cLunoCArg* args)
{
    static tEndTaskData sDefaults = tEndTaskData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarIndex};
    tEndTaskData data;
    tEndTaskData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    cWScriptMan::TheWScriptMan->doProcessCmd(params->ProcessId, 2);
    return D_004C9098;
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", func_00302EF8);

INCLUDE_ASM("wscript/wscriptfunc", func_00303130);

INCLUDE_ASM("wscript/wscriptfunc", RiderDistanceFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// The distance the script's rider covers in one timer tick.
luno::cLunoVar RiderDistanceFunc(int numArgs, luno::cLunoCArg* args)
{
    cRider* rider = GetScriptRider();
    return luno::cLunoVar(~rider->getVelocity() * SSXApp->TimerPeriod);
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", RiderSpeedFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
luno::cLunoVar RiderSpeedFunc(int numArgs, luno::cLunoCArg* args)
{
    cRider* rider = GetScriptRider();
    return luno::cLunoVar(~rider->getVelocity());
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", CurrentInstanceFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
luno::cLunoVar CurrentInstanceFunc(int numArgs, luno::cLunoCArg* args)
{
    tResourceID instId;
    if (cWScriptMan::TheWScriptMan->Inst != 0) {
        instId = cWScriptMan::TheWScriptMan->Inst->m_RID;
    } else {
        instId.m_ID = 0xFFFFFFFF;
    }
    return luno::cLunoVar(static_cast<int>(instId.m_ID));
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", CurrentTaskFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
luno::cLunoVar CurrentTaskFunc(int numArgs, luno::cLunoCArg* args)
{
    unsigned int taskId;
    if (cWScriptMan::TheWScriptMan->CurrentProcess != 0) {
        taskId = cWScriptMan::TheWScriptMan->CurrentProcess->getRunningTaskId();
    } else {
        taskId = 0xFFFFFFFF;
    }
    return luno::cLunoVar(taskId);
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", func_003034F8);

INCLUDE_ASM("wscript/wscriptfunc", AIRandomFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
luno::cLunoVar AIRandomFunc(int numArgs, luno::cLunoCArg* args)
{
    static tAIRandomData sDefaults = tAIRandomData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarFloat, luno::kLunoVarFloat};
    tAIRandomData data;
    tAIRandomData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    return luno::cLunoVar(AIfrand(params->Lo, params->Hi));
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", CurrentTrickFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
luno::cLunoVar CurrentTrickFunc(int numArgs, luno::cLunoCArg* args)
{
    static tCurrentTrickData sDefaults = tCurrentTrickData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarInt};
    tCurrentTrickData data;
    tCurrentTrickData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    return luno::cLunoVar(cWScriptMan::TheWScriptMan->getCurrentTrick(cWScriptMan::TheWScriptMan->Being, params->Cmd));
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", func_003037B0);

INCLUDE_ASM("wscript/wscriptfunc", func_003039F0);

INCLUDE_ASM("wscript/wscriptfunc", func_00303BA0);

INCLUDE_ASM("wscript/wscriptfunc", func_00303D88__Fi);
#ifdef SKIP_ASM
void func_00303D88(int path) {}
#endif

INCLUDE_ASM("wscript/wscriptfunc", func_00303D90__FUi);
#ifdef SKIP_ASM
// Whether the current race's game path is the one the script's number stands for.
bool func_00303D90(unsigned int path)
{
    if (path < 4) {
        static const int sPaths[] = {0, 1, 2, 0};
        return sPaths[path] == static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace))->getGamePath();
    }
    return false;
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", func_00303DF8__FUi);
#ifdef SKIP_ASM
// Whether the current race's game mode is the one the script's number stands for.
bool func_00303DF8(unsigned int mode)
{
    if (mode < 8) {
        static const int sModes[] = {0, 1, 2, 3, 4, 5, 6, 0};
        return sModes[mode] == static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace))->getGameMode();
    }
    return false;
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", func_00303E60__FUi);
#ifdef SKIP_ASM
// Whether the current race's game event is the one the script's number stands for.
bool func_00303E60(unsigned int gameEvent)
{
    if (gameEvent < 15) {
        static const int sEvents[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 1};
        return sEvents[gameEvent] == static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace))->getGameEvent();
    }
    return false;
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", RiderIsHumanFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
luno::cLunoVar RiderIsHumanFunc(int numArgs, luno::cLunoCArg* args)
{
    if (IsScriptRiderHuman()) {
        return luno::cLunoVar(1);
    }
    return luno::cLunoVar(0);
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", RiderInTunnelFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Marks the script's rider as in a tunnel.
luno::cLunoVar RiderInTunnelFunc(int numArgs, luno::cLunoCArg* args)
{
    int being = cWScriptMan::TheWScriptMan->Being;
    if (being != -1) {
        GetRider(being)->InTunnel = true;
    }
    return D_004C9098;
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", UpdateDisplayPointsFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
luno::cLunoVar UpdateDisplayPointsFunc(int numArgs, luno::cLunoCArg* args)
{
    static tUpdateDisplayPointsData sDefaults = tUpdateDisplayPointsData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarInt, luno::kLunoVarInt};
    tUpdateDisplayPointsData data;
    tUpdateDisplayPointsData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    cWScriptMan::TheWScriptMan->updateMissionPoints(params->Points, params->Goal);
    return D_004C9098;
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", UpdateDisplayCountFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
luno::cLunoVar UpdateDisplayCountFunc(int numArgs, luno::cLunoCArg* args)
{
    static tUpdateDisplayCountData sDefaults = tUpdateDisplayCountData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarInt, luno::kLunoVarInt};
    tUpdateDisplayCountData data;
    tUpdateDisplayCountData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    cWScriptMan::TheWScriptMan->updateMissionCount(params->Count, params->Max);
    return D_004C9098;
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", UpdateDisplayTicksFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
luno::cLunoVar UpdateDisplayTicksFunc(int numArgs, luno::cLunoCArg* args)
{
    static tUpdateDisplayTicksData sDefaults = tUpdateDisplayTicksData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarInt, luno::kLunoVarInt};
    tUpdateDisplayTicksData data;
    tUpdateDisplayTicksData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    cWScriptMan::TheWScriptMan->updateMissionTicks(params->Ticks, params->Dir);
    return D_004C9098;
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", func_00304320);

INCLUDE_ASM("wscript/wscriptfunc", PassthroughGateFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
luno::cLunoVar PassthroughGateFunc(int numArgs, luno::cLunoCArg* args)
{
    static tPassthroughGateData sDefaults = tPassthroughGateData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarInt};
    tPassthroughGateData data;
    tPassthroughGateData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    int being = cWScriptMan::TheWScriptMan->Being;
    SSXApp->getGameManager()->riderGateHit(being, params->GateId);
    return D_004C9098;
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", func_003045B8);

INCLUDE_ASM("wscript/wscriptfunc", func_00304980);

INCLUDE_ASM("wscript/wscriptfunc", ReplayFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
luno::cLunoVar ReplayFunc(int numArgs, luno::cLunoCArg* args)
{
    static tReplayData sDefaults = tReplayData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarInt};
    tReplayData data;
    tReplayData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    SSXApp->getGame()->Replay->eventWScript(cWScriptMan::TheWScriptMan->Being, params->Cmd);
    return D_004C9098;
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", func_00304C50);

INCLUDE_ASM("wscript/wscriptfunc", func_00304E38);

INCLUDE_ASM("wscript/wscriptfunc", CameraFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Does nothing with its arguments on PS2.
luno::cLunoVar CameraFunc(int numArgs, luno::cLunoCArg* args)
{
    static tCameraData sDefaults = tCameraData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarInt, luno::kLunoVarInt};
    tCameraData data;
    tCameraData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    return D_004C9098;
}
#endif

INCLUDE_ASM("wscript/wscriptfunc", cameraShake__FiiP15tInstanceRecordf);

INCLUDE_ASM("wscript/wscriptfunc", func_00305478);

INCLUDE_ASM("wscript/wscriptfunc", func_00305660);

INCLUDE_ASM("wscript/wscriptfunc", func_003057C0);

INCLUDE_ASM("wscript/wscriptfunc", func_003059A0);

INCLUDE_ASM("wscript/wscriptfunc", func_00305C88);

INCLUDE_ASM("wscript/wscriptfunc", func_00305D90);

INCLUDE_ASM("wscript/wscriptfunc", func_00305F40);

INCLUDE_ASM("wscript/wscriptfunc", func_003061B0);

INCLUDE_ASM("wscript/wscriptfunc", func_00306300);

INCLUDE_ASM("wscript/wscriptfunc", func_00306438);

INCLUDE_ASM("wscript/wscriptfunc", func_003065E8);

INCLUDE_ASM("wscript/wscriptfunc", func_00306770);

INCLUDE_ASM("wscript/wscriptfunc", func_00306908);

INCLUDE_ASM("wscript/wscriptfunc", MultiParticleFunc__FiPQ24luno9cLunoCArg);

