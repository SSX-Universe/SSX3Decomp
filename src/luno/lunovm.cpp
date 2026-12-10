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
luno::cLunoVar AddDynamicParticleFunc(int numArgs, luno::cLunoCArg* args);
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
luno::cLunoVar CurrentRailFunc(int numArgs, luno::cLunoCArg* args);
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
luno::cLunoVar CheckGateFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar ShowMessageIconFunc(int numArgs, luno::cLunoCArg* args);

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
    AddDynamicParticleFunc,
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
    CurrentRailFunc,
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
    CheckGateFunc,
    IsGameEventFunc,
    AnimDirFunc,
    ShowMessageIconFunc,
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
#ifdef SKIP_ASM
// cLunoVar::operator+ as execute has it inline (the same code as the out-of-line copy in luno/lunovar). No PSP
// counterpart under this name.
static inline luno::cLunoVar addInline(const luno::cLunoVar& a, const luno::cLunoVar& b)
{
    if (b.Type == a.Type) {
        if (a.Type == luno::kLunoVarFloat) {
            return luno::cLunoVar(a.Float + b.Float);
        } else if (a.Type == luno::kLunoVarInt) {
            return luno::cLunoVar(a.Int + b.Int);
        } else if (a.Type == luno::kLunoVarIndex) {
            return luno::cLunoVar(static_cast<unsigned int>(a.Int + b.Int));
        }
    } else if (a.Type == luno::kLunoVarFloat && b.Type == luno::kLunoVarInt) {
        return luno::cLunoVar(a.Float + static_cast<float>(b.Int));
    } else if (a.Type == luno::kLunoVarInt && b.Type == luno::kLunoVarFloat) {
        return luno::cLunoVar(a.Int + static_cast<int>(b.Float));
    }
    return D_004C9098;
}

// The remainder of two ints; nil for any other types. No PSP counterpart (the PSP's cLunoVar has no operator%).
static inline luno::cLunoVar modulo(const luno::cLunoVar& a, const luno::cLunoVar& b)
{
    if (b.Type == a.Type) {
        if (a.Type == luno::kLunoVarInt) {
            return luno::cLunoVar(a.Type, a.Int % b.Int);
        }
        return D_004C9098;
    }
    return D_004C9098;
}
// The table of C functions a script calls (in the wscript units).
extern tUnknownLunoCFunc gLunoCFuncHooks[114];

// 85.74%: retail keeps each int or float value it assigns (comparison results, loaded words) in its own stack slot
// (0x30 to 0x6C) and spills code, numOps, args and numArgs, so every case keeps its own remove() before a shared
// store; ours holds those values in registers, the cases share one tail and the frame is 0xF0, not 0x140.
// Runs func from its first instruction until a return or the end of the code. Each instruction word holds the op
// code in its low byte and operands A, B and C in the next three (a jump's target is the high half). The C-call
// arguments are pushed on a stack of the function's NumArgs entries. Frees that stack and the registers at the end.
void luno::cLunoVM::execute(const cLunoFunc& func, cLunoVar& result)
{
    const char* chunk = reinterpret_cast<const char*>(func.getChunk());
    const unsigned int* code = reinterpret_cast<const unsigned int*>(chunk + sizeof(tChunkHeader));
    int numOps = (func.getChunk()->FunctionOffset - sizeof(tChunkHeader)) / sizeof(int);
    cLunoCArg* args = 0;
    int numArgs = 0;
    const tUnknownLunoFunctionArea* entry = reinterpret_cast<const tUnknownLunoFunctionArea*>(
        chunk + func.getChunk()->FunctionOffset) + func.FuncNum;
    int maxArgs = entry->NumArgs;
    if (maxArgs > 0) {
        args = new ("LunoVMCallParam", 0xA0000000, 0) cLunoCArg[maxArgs];
    }
    int pc = entry->Start;
    while (pc < numOps) {
        unsigned int op = code[pc++];
        switch (op & 0xFF) {
        case 32:
            args[numArgs].Index = (op >> 8) & 0xFF;
            args[numArgs].Arg = Registers[(op >> 16) & 0xFF];
            numArgs++;
            break;
        case 23: {
            int value = code[pc++];
            Registers[(op >> 8) & 0xFF] = *reinterpret_cast<float*>(&value);
            break;
        }
        case 22: {
            int value = code[pc++];
            Registers[(op >> 8) & 0xFF] = value;
            break;
        }
        case 1:
            if (Registers[(op >> 8) & 0xFF].isTrue()) {
                pc = op >> 16;
            }
            break;
        case 2:
            if (Registers[(op >> 8) & 0xFF].isFalse()) {
                pc = op >> 16;
            }
            break;
        case 0:
            pc = op >> 16;
            break;
        case 34:
            Registers[(op >> 8) & 0xFF] = !Registers[(op >> 16) & 0xFF];
            break;
        case 35:
            Registers[(op >> 8) & 0xFF] = -Registers[(op >> 16) & 0xFF];
            break;
        case 3:
            Registers[(op >> 8) & 0xFF] = Registers[(op >> 16) & 0xFF] == Registers[op >> 24];
            break;
        case 4:
            Registers[(op >> 8) & 0xFF] = Registers[(op >> 16) & 0xFF] != Registers[op >> 24];
            break;
        case 5:
            Registers[(op >> 8) & 0xFF] = Registers[(op >> 16) & 0xFF] >= Registers[op >> 24];
            break;
        case 6:
            Registers[(op >> 8) & 0xFF] = Registers[(op >> 16) & 0xFF] > Registers[op >> 24];
            break;
        case 7:
            Registers[(op >> 8) & 0xFF] = Registers[(op >> 16) & 0xFF] <= Registers[op >> 24];
            break;
        case 8:
            Registers[(op >> 8) & 0xFF] = Registers[(op >> 16) & 0xFF] < Registers[op >> 24];
            break;
        case 9:
            Registers[(op >> 8) & 0xFF] = Registers[(op >> 16) & 0xFF] || Registers[op >> 24];
            break;
        case 10:
            Registers[(op >> 8) & 0xFF] = Registers[(op >> 16) & 0xFF] && Registers[op >> 24];
            break;
        case 11:
            Registers[(op >> 8) & 0xFF] = Registers[(op >> 16) & 0xFF];
            break;
        case 12:
            Registers[(op >> 8) & 0xFF] = addInline(Registers[(op >> 16) & 0xFF], Registers[op >> 24]);
            break;
        case 13:
            Registers[(op >> 8) & 0xFF] = Registers[(op >> 16) & 0xFF] - Registers[op >> 24];
            break;
        case 14:
            Registers[(op >> 8) & 0xFF] = Registers[(op >> 16) & 0xFF] * Registers[op >> 24];
            break;
        case 15:
            Registers[(op >> 8) & 0xFF] = Registers[(op >> 16) & 0xFF] / Registers[op >> 24];
            break;
        case 17:
            Registers[(op >> 8) & 0xFF] = modulo(Registers[(op >> 16) & 0xFF], Registers[op >> 24]);
            break;
        case 16:
            Registers[(op >> 8) & 0xFF] = Registers[(op >> 16) & 0xFF] ^ Registers[op >> 24];
            break;
        case 27:
            if (Registers[(op >> 16) & 0xFF].Type != kLunoVarNil) {
                const cLunoVar& arg = Registers[op >> 24];
                cLunoVM vm;
                vm.run(Registers[(op >> 16) & 0xFF].asFunc(), *Registers[0].castTable(), arg,
                       Registers[(op >> 8) & 0xFF]);
            } else {
                func_002224A0();
            }
            break;
        case 33: {
            int count = op >> 24;
            Registers[(op >> 8) & 0xFF] = gLunoCFuncHooks[(op >> 16) & 0xFF](count, &args[numArgs - count]);
            numArgs -= count;
            break;
        }
        case 18:
            Registers[(op >> 8) & 0xFF].castTable()->set(Registers[(op >> 16) & 0xFF], Registers[op >> 24]);
            break;
        case 28:
            Registers[(op >> 8) & 0xFF].castTable()->set(Registers[(op >> 16) & 0xFF], Registers[op >> 24]);
            Registers[(op >> 16) & 0xFF].Index++;
            break;
        case 19:
            Registers[(op >> 8) & 0xFF] = Registers[(op >> 16) & 0xFF];
            break;
        case 20: {
            unsigned int value = code[pc++];
            Registers[(op >> 8) & 0xFF] = value;
            break;
        }
        case 21: {
            int value = code[pc++];
            Registers[(op >> 8) & 0xFF] = value;
            break;
        }
        case 29: {
            cLunoFunc newFunc;
            newFunc.init(chunk, code[pc++]);
            Registers[(op >> 8) & 0xFF] = newFunc;
            break;
        }
        case 36: {
            int target = code[pc++];
            if (Registers[op >> 24] < cLunoVar(0.0f)) {
                if (Registers[(op >> 8) & 0xFF] >= Registers[(op >> 16) & 0xFF]) {
                    Registers[(op >> 8) & 0xFF] += Registers[op >> 24];
                    pc = target;
                }
            } else {
                if (Registers[(op >> 8) & 0xFF] <= Registers[(op >> 16) & 0xFF]) {
                    Registers[(op >> 8) & 0xFF] += Registers[op >> 24];
                    pc = target;
                }
            }
            break;
        }
        case 24:
            Registers[(op >> 8) & 0xFF] = Registers[(op >> 16) & 0xFF].castTable()->get(Registers[op >> 24]);
            break;
        case 25:
            Registers[(op >> 8) & 0xFF] = *new ("cLunoTable", 0x20000000, 0) cLunoTable(0x20);
            break;
        case 30:
            Registers[(op >> 8) & 0xFF] = D_004C9098;
            break;
        case 31:
            result = Registers[(op >> 8) & 0xFF];
            pc = numOps;
            break;
        case 37: {
            int value = code[pc++];
            args[numArgs].Index = (op >> 8) & 0xFF;
            args[numArgs].Arg = value;
            numArgs++;
            break;
        }
        case 38: {
            int value = code[pc++];
            args[numArgs].Index = (op >> 8) & 0xFF;
            args[numArgs].Arg = *reinterpret_cast<float*>(&value);
            numArgs++;
            break;
        }
        case 39: {
            int value = code[pc++];
            args[numArgs].Index = (op >> 8) & 0xFF;
            args[numArgs].Arg = value;
            numArgs++;
            break;
        }
        case 40:
            args[numArgs].Index = (op >> 8) & 0xFF;
            args[numArgs].Arg = static_cast<int>((op >> 16) & 0xFF);
            numArgs++;
            break;
        case 41:
            args[numArgs].Index = (op >> 8) & 0xFF;
            args[numArgs].Arg = static_cast<float>((op >> 16) & 0xFF);
            numArgs++;
            break;
        case 42:
            result = D_004C9098;
            pc = numOps;
            break;
        }
    }
    delete[] args;
    delete[] Registers;
}
#endif

