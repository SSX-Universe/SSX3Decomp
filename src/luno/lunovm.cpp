#include "common.h"
#include "luno/lunovm.h"
#include "luno/lunofunc.h"
#include "luno/lunotable.h"
#include "bx/memman.h"

namespace luno {
struct cLunoCArg;
}

// The script functions execute calls (defined in the wscript units).
luno::cLunoVar MakeObjectFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar MakeDebounceFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar MakeDeadFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar MakeAnimObjectFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar MakeAnimDeltaFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar MakeAnimComboFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar MakeAnimTeeterFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar MakeBoostFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar MakeConveyorFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar MakeCounterFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar MakeFenceFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar MakeFlexBridgeFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar MakeFlagFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar MakeMeshAnimFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar MakeFloatingFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar AddRollerFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar MakeParticleFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar AddParentFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar AddChildFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar AddSplineFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar AddMultiSplineFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar AddUVScrollFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar AddTexFlipFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar AddRiderPositionFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar AddBoostFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar AddParticleFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar func_002FEE98(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar AIEventFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar SignalFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar HideInstanceFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar PlayAudioFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar AttachAudioFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar ExpireFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar LoseFocusFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar TransportFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar RailFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar NISFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar CollectPoolFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar CollectInstFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar CollectFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar MissionFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar MovieFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar IsGamePathFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar IsGameModeFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar SetCurrentInstanceFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar ProcessFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar EndProcessFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar EndTaskFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar AddRailFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar MakeFloatRailFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar RiderActionFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar EndMissionFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar HasActiveObjectFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar CollectCountFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar AnimFrameFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar FrameUpdateEventFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar GotoTaskFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar AdvanceToTaskFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar ShowInstanceFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar RiderDistanceFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar RiderSpeedFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar CurrentInstanceFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar CurrentTaskFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar func_003034F8(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar SetupMissionRiderFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar RiderInVolumeFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar SetGamePathFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar SetGameModeFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar SectionFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar RemoveModifierFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar MakeSpringRailFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar MakeDeadFadeFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar RiderIsHumanFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar DetachAudioFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar RiderInTunnelFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar UpdateDisplayCountFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar UpdateDisplayTicksFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar AIRandomFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar CurrentTrickFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar RiderMetricFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar Crowd3dFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar UpdateDisplayHeightFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar PassthroughGateFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar UpdateDisplayTrickFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar AddFadeFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar ReplayFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar RiderHeightFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar AddDebounceFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar Crowd2dFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar CameraFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar AddMagnetFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar CameraShakeFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar LightningFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar MiniAvalancheFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar TriggerMiniAvalancheFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar AddAvaSplineFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar SetAvalancheEmitterDataFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar AddHaloFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar UpdateDisplayPointsFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar IsIconEnabledFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar MessageCenterFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar DangerStartFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar DangerEndFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar EnableDangerZoneFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar DisableDangerZoneFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar MultiParticleFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar MultiParticleInstFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar IsGameEventFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar AnimDirFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar func_00306E68(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar func_00307020(int numArgs, luno::cLunoCArg* args);

typedef luno::cLunoVar (*tUnknownLunoCFunc)(int numArgs, luno::cLunoCArg* args);
tUnknownLunoCFunc gLunoCFuncHooks[114] = {
    MakeObjectFunc,
    MakeDebounceFunc,
    MakeDeadFunc,
    MakeAnimObjectFunc,
    MakeAnimDeltaFunc,
    MakeAnimComboFunc,
    MakeAnimTeeterFunc,
    MakeBoostFunc,
    MakeConveyorFunc,
    MakeCounterFunc,
    MakeFenceFunc,
    MakeFlexBridgeFunc,
    MakeFlagFunc,
    MakeMeshAnimFunc,
    MakeFloatingFunc,
    AddRollerFunc,
    MakeParticleFunc,
    AddParentFunc,
    AddChildFunc,
    AddSplineFunc,
    AddMultiSplineFunc,
    AddUVScrollFunc,
    AddTexFlipFunc,
    AddRiderPositionFunc,
    AddBoostFunc,
    AddParticleFunc,
    func_002FEE98,
    AIEventFunc,
    SignalFunc,
    HideInstanceFunc,
    PlayAudioFunc,
    AttachAudioFunc,
    ExpireFunc,
    LoseFocusFunc,
    TransportFunc,
    RailFunc,
    NISFunc,
    CollectPoolFunc,
    CollectInstFunc,
    CollectFunc,
    MissionFunc,
    MovieFunc,
    IsGamePathFunc,
    IsGameModeFunc,
    SetCurrentInstanceFunc,
    ProcessFunc,
    EndProcessFunc,
    EndTaskFunc,
    AddRailFunc,
    MakeFloatRailFunc,
    RiderActionFunc,
    EndMissionFunc,
    HasActiveObjectFunc,
    CollectCountFunc,
    AnimFrameFunc,
    FrameUpdateEventFunc,
    GotoTaskFunc,
    AdvanceToTaskFunc,
    ShowInstanceFunc,
    RiderDistanceFunc,
    RiderSpeedFunc,
    CurrentInstanceFunc,
    CurrentTaskFunc,
    func_003034F8,
    SetupMissionRiderFunc,
    RiderInVolumeFunc,
    SetGamePathFunc,
    SetGameModeFunc,
    SectionFunc,
    RemoveModifierFunc,
    MakeSpringRailFunc,
    MakeDeadFadeFunc,
    RiderIsHumanFunc,
    DetachAudioFunc,
    RiderInTunnelFunc,
    UpdateDisplayCountFunc,
    UpdateDisplayTicksFunc,
    AIRandomFunc,
    CurrentTrickFunc,
    RiderMetricFunc,
    Crowd3dFunc,
    UpdateDisplayHeightFunc,
    PassthroughGateFunc,
    UpdateDisplayTrickFunc,
    AddFadeFunc,
    ReplayFunc,
    RiderHeightFunc,
    AddDebounceFunc,
    Crowd2dFunc,
    CameraFunc,
    AddMagnetFunc,
    CameraShakeFunc,
    LightningFunc,
    MiniAvalancheFunc,
    TriggerMiniAvalancheFunc,
    AddAvaSplineFunc,
    SetAvalancheEmitterDataFunc,
    AddHaloFunc,
    UpdateDisplayPointsFunc,
    IsIconEnabledFunc,
    MessageCenterFunc,
    DangerStartFunc,
    DangerEndFunc,
    EnableDangerZoneFunc,
    DisableDangerZoneFunc,
    MultiParticleFunc,
    MultiParticleInstFunc,
    func_00306E68,
    IsGameEventFunc,
    AnimDirFunc,
    func_00307020,
    0,
    0,
    0,
};

INCLUDE_ASM("luno/lunovm", func_002224A0);
#ifdef SKIP_ASM
extern "C" int func_002224A0()
{
    return 0;
}
#endif

INCLUDE_ASM("luno/lunovm", __Q24luno7cLunoVM);
#ifdef SKIP_ASM
// Registers is left unset here.
luno::cLunoVM::cLunoVM()
{
}
#endif

INCLUDE_ASM("luno/lunovm", func_002224B0__Fv);
#ifdef SKIP_ASM
void func_002224B0() {}
#endif

INCLUDE_ASM("luno/lunovm", run__Q24luno7cLunoVMRCQ24luno9cLunoFuncRCQ24luno10cLunoTableRQ24luno8cLunoVar);
#ifdef SKIP_ASM
// Runs func with the table in register 0 and nil in register 1.
void luno::cLunoVM::run(const cLunoFunc& func, const cLunoTable& table, cLunoVar& result)
{
    const tChunkHeader* chunk = func.getChunk();
    const tUnknownLunoFunctionArea* functions = reinterpret_cast<const tUnknownLunoFunctionArea*>(
        reinterpret_cast<const char*>(chunk) + chunk->FunctionOffset);
    Registers = new ("LunoVMRegister", 0x20000000, 0) cLunoVar[functions->NumRegisters];
    Registers[0] = table;
    Registers[1] = D_004C9098;
    execute(func, result);
}
#endif

INCLUDE_ASM("luno/lunovm", run__Q24luno7cLunoVMRCQ24luno9cLunoFuncRCQ24luno10cLunoTableRCQ24luno8cLunoVarRQ24luno8cLunoVar);
#ifdef SKIP_ASM
// Runs func with the table in register 0 and arg in register 1.
void luno::cLunoVM::run(const cLunoFunc& func, const cLunoTable& table, const cLunoVar& arg, cLunoVar& result)
{
    const tChunkHeader* chunk = func.getChunk();
    const tUnknownLunoFunctionArea* functions = reinterpret_cast<const tUnknownLunoFunctionArea*>(
        reinterpret_cast<const char*>(chunk) + chunk->FunctionOffset);
    Registers = new ("LunoVMRegister", 0x20000000, 0) cLunoVar[functions->NumRegisters];
    Registers[0] = table;
    Registers[1] = arg;
    execute(func, result);
}
#endif

INCLUDE_RODATA("luno/lunovm", D_00479780);

INCLUDE_RODATA("luno/lunovm", D_00479790);

INCLUDE_RODATA("luno/lunovm", D_004797A0);

INCLUDE_ASM("luno/lunovm", execute__Q24luno7cLunoVMRCQ24luno9cLunoFuncRQ24luno8cLunoVar);

