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
luno::cLunoVar RiderDistanceFunc(int numArgs, luno::cLunoCArg* params);
luno::cLunoVar RiderSpeedFunc(int numArgs, luno::cLunoCArg* params);
luno::cLunoVar CurrentInstanceFunc(int numArgs, luno::cLunoCArg* params);
luno::cLunoVar CurrentTaskFunc(int numArgs, luno::cLunoCArg* params);
luno::cLunoVar CurrentRailFunc(int numArgs, luno::cLunoCArg* params);
luno::cLunoVar SetupMissionRiderFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar RiderInVolumeFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar SetGamePathFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar SetGameModeFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar SectionFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar RemoveModifierFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar MakeSpringRailFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar MakeDeadFadeFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar RiderIsHumanFunc(int numArgs, luno::cLunoCArg* params);
luno::cLunoVar DetachAudioFunc(int numArgs, luno::cLunoCArg* args);
luno::cLunoVar RiderInTunnelFunc(int numArgs, luno::cLunoCArg* params);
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

typedef luno::cLunoVar (*tLunoCFunc)(int numArgs, luno::cLunoCArg* args);
tLunoCFunc gLunoCFuncHooks[114] = {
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
void luno::cLunoVM::run(const cLunoFunc& func, const cLunoTable& global, cLunoVar& retVar)
{
    const tChunkHeader* chunk = func.getChunk();
    const tFunctionRecord* functions = reinterpret_cast<const tFunctionRecord*>(
        reinterpret_cast<const char*>(chunk) + chunk->FunctionOffset);
    Registers = new ("LunoVMRegister", 0x20000000, 0) cLunoVar[functions->NumRegisters];
    Registers[0] = global;
    Registers[1] = gLunoNil;
    execute(func, retVar);
}
#endif

INCLUDE_ASM("luno/lunovm", run__Q24luno7cLunoVMRCQ24luno9cLunoFuncRCQ24luno10cLunoTableRCQ24luno8cLunoVarRQ24luno8cLunoVar);
#ifdef SKIP_ASM
// Runs func with the table in register 0 and arg in register 1.
void luno::cLunoVM::run(const cLunoFunc& func, const cLunoTable& global, const cLunoVar& args, cLunoVar& retVar)
{
    const tChunkHeader* chunk = func.getChunk();
    const tFunctionRecord* functions = reinterpret_cast<const tFunctionRecord*>(
        reinterpret_cast<const char*>(chunk) + chunk->FunctionOffset);
    Registers = new ("LunoVMRegister", 0x20000000, 0) cLunoVar[functions->NumRegisters];
    Registers[0] = global;
    Registers[1] = args;
    execute(func, retVar);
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
    return luno::gLunoNil;
}

// The remainder of two ints; nil for any other types. No PSP counterpart (the PSP's cLunoVar has no operator%).
static inline luno::cLunoVar modulo(const luno::cLunoVar& a, const luno::cLunoVar& b)
{
    if (b.Type == a.Type) {
        if (a.Type == luno::kLunoVarInt) {
            return luno::cLunoVar(a.Type, a.Int % b.Int);
        }
        return luno::gLunoNil;
    }
    return luno::gLunoNil;
}
// The table of C functions a script calls (in the wscript units).
extern tLunoCFunc gLunoCFuncHooks[114];

// One instruction or literal in a compiled chunk (PSP names and layouts). Each instruction keeps its op code in
// the low byte (Cmd) and up to three operands after it; a branch's target is the upper half.
struct tOP_Base { unsigned char Cmd, Pad1, Pad2, Pad3; };
struct tOP_Load { unsigned char Cmd, Dest, Pad1, Pad2; };
struct tOP_Branch { unsigned char Cmd, Operand; unsigned short Address; };
struct tOP_Unary { unsigned char Cmd, Dest, Operand, Pad; };
struct tOP_Binary { unsigned char Cmd, Dest, Operand0, Operand1; };
struct tOP_Assign { unsigned char Cmd, Table, Index, Value; };
struct tOP_Get { unsigned char Cmd, Dest, Table, Index; };
struct tOP_Call { unsigned char Cmd, Dest, Function, Arguement; };
struct tOP_Return { unsigned char Cmd, Result, Pad1, Pad2; };
struct tOP_CPushCArg { unsigned char Cmd, CArg, Value, Pad; };
struct tOP_CPushCArgConst { unsigned char Cmd, CArg, Pad1, Pad2; };
struct tOP_CPushCArgSConst { unsigned char Cmd, CArg, SValue, Pad2; };
struct tOP_CCall { unsigned char Cmd, Dest, CFunc, NumArgs; };
struct tOP_For { unsigned char Cmd, Operand0, Operand1, Operand2; };

union tOpCode {
    tOP_Base Base;
    tOP_Load Load;
    tOP_Branch Branch;
    tOP_Unary Unary;
    tOP_Binary Binary;
    tOP_Assign Assign;
    tOP_Get Get;
    tOP_Call Call;
    tOP_Return Return;
    tOP_CPushCArg CPushCArg;
    tOP_CPushCArgConst CPushCArgConst;
    tOP_CPushCArgSConst CPushCArgSConst;
    tOP_CCall CCall;
    tOP_For For;
    unsigned int Ident;
    int IntVal;
    float FloatVal;
};

// Runs func from its first instruction until a return or the end of the code. Each instruction word holds the op
// code in its low byte and operands A, B and C in the next three (a jump's target is the high half). The C-call
// arguments are pushed on a stack of the function's NumCallParams entries. Frees that stack and the registers at the end.
void luno::cLunoVM::execute(const cLunoFunc& func, cLunoVar& retVar)
{
    const char* chunk = reinterpret_cast<const char*>(func.getChunk());
    const tFunctionRecord* entry = reinterpret_cast<const tFunctionRecord*>(
        chunk + func.getChunk()->FunctionOffset);
    entry += func.FuncNum;
    const unsigned int* code = reinterpret_cast<const unsigned int*>(chunk + sizeof(tChunkHeader));
    int numOps = (func.getChunk()->FunctionOffset - sizeof(tChunkHeader)) / sizeof(int);
    cLunoCArg* args = 0;
    int numArgs = 0;
    int maxArgs = entry->NumCallParams;
    if (maxArgs > 0) {
        args = new ("LunoVMCallParam", 0xA0000000, 0) cLunoCArg[maxArgs];
    }
    int pc = entry->StartAddress;
    while (pc < numOps) {
        tOpCode op;
        op.Ident = code[pc++];
        switch (op.Base.Cmd) {
        case 32:
            args[numArgs].Index = op.CPushCArg.CArg;
            args[numArgs].Arg = Registers[op.CPushCArg.Value];
            numArgs++;
            break;
        case 23: {
            tOpCode value;
            value.Ident = code[pc++];
            Registers[op.Load.Dest] = value.FloatVal;
            break;
        }
        case 22: {
            tOpCode value;
            value.Ident = code[pc++];
            Registers[op.Load.Dest] = value.IntVal;
            break;
        }
        case 1:
            if (Registers[op.Branch.Operand].isTrue()) {
                pc = op.Branch.Address;
            }
            break;
        case 2:
            if (Registers[op.Branch.Operand].isFalse()) {
                pc = op.Branch.Address;
            }
            break;
        case 0:
            pc = op.Branch.Address;
            break;
        case 34:
            Registers[op.Unary.Dest] = !Registers[op.Unary.Operand];
            break;
        case 35:
            Registers[op.Unary.Dest] = -Registers[op.Unary.Operand];
            break;
        case 3:
            Registers[op.Binary.Dest] = Registers[op.Binary.Operand0] == Registers[op.Binary.Operand1];
            break;
        case 4:
            Registers[op.Binary.Dest] = Registers[op.Binary.Operand0] != Registers[op.Binary.Operand1];
            break;
        case 5:
            Registers[op.Binary.Dest] = Registers[op.Binary.Operand0] >= Registers[op.Binary.Operand1];
            break;
        case 6:
            Registers[op.Binary.Dest] = Registers[op.Binary.Operand0] > Registers[op.Binary.Operand1];
            break;
        case 7:
            Registers[op.Binary.Dest] = Registers[op.Binary.Operand0] <= Registers[op.Binary.Operand1];
            break;
        case 8:
            Registers[op.Binary.Dest] = Registers[op.Binary.Operand0] < Registers[op.Binary.Operand1];
            break;
        case 9:
            Registers[op.Binary.Dest] = Registers[op.Binary.Operand0] || Registers[op.Binary.Operand1];
            break;
        case 10:
            Registers[op.Binary.Dest] = Registers[op.Binary.Operand0] && Registers[op.Binary.Operand1];
            break;
        case 11:
            Registers[op.Binary.Dest] = Registers[op.Binary.Operand0];
            break;
        case 12:
            Registers[op.Binary.Dest] = addInline(Registers[op.Binary.Operand0], Registers[op.Binary.Operand1]);
            break;
        case 13:
            Registers[op.Binary.Dest] = Registers[op.Binary.Operand0] - Registers[op.Binary.Operand1];
            break;
        case 14:
            Registers[op.Binary.Dest] = Registers[op.Binary.Operand0] * Registers[op.Binary.Operand1];
            break;
        case 15:
            Registers[op.Binary.Dest] = Registers[op.Binary.Operand0] / Registers[op.Binary.Operand1];
            break;
        case 17:
            Registers[op.Binary.Dest] = modulo(Registers[op.Binary.Operand0], Registers[op.Binary.Operand1]);
            break;
        case 16:
            Registers[op.Binary.Dest] = Registers[op.Binary.Operand0] ^ Registers[op.Binary.Operand1];
            break;
        case 27:
            if (!Registers[op.Call.Function].isNil()) {
                const cLunoVar& arg = Registers[op.Call.Arguement];
                cLunoVM vm;
                vm.run(Registers[op.Call.Function].asFunc(), *Registers[0].castTable(), arg,
                       Registers[op.Call.Dest]);
            } else {
                func_002224A0();
            }
            break;
        case 33: {
            Registers[op.CCall.Dest] =
                gLunoCFuncHooks[op.CCall.CFunc](op.CCall.NumArgs, &args[numArgs - op.CCall.NumArgs]);
            numArgs -= op.CCall.NumArgs;
            break;
        }
        case 18:
            Registers[op.Assign.Table].castTable()->set(Registers[op.Assign.Index], Registers[op.Assign.Value]);
            break;
        case 28:
            Registers[op.Assign.Table].castTable()->set(Registers[op.Assign.Index], Registers[op.Assign.Value]);
            Registers[op.Assign.Index].Index++;
            break;
        case 19:
            Registers[op.Unary.Dest] = Registers[op.Unary.Operand];
            break;
        case 20: {
            unsigned int value = code[pc++];
            Registers[op.Load.Dest] = value;
            break;
        }
        case 21: {
            tOpCode value;
            value.Ident = code[pc++];
            Registers[op.Load.Dest] = value.IntVal;
            break;
        }
        case 29: {
            int funcNum = code[pc++];
            cLunoFunc newFunc(chunk, funcNum);
            Registers[op.Load.Dest] = newFunc;
            break;
        }
        case 36: {
            int target = code[pc++];
            if (Registers[op.For.Operand2] < cLunoVar(0.0f)) {
                if (Registers[op.For.Operand0] >= Registers[op.For.Operand1]) {
                    Registers[op.For.Operand0] += Registers[op.For.Operand2];
                    pc = target;
                }
            } else {
                if (Registers[op.For.Operand0] <= Registers[op.For.Operand1]) {
                    Registers[op.For.Operand0] += Registers[op.For.Operand2];
                    pc = target;
                }
            }
            break;
        }
        case 24:
            Registers[op.Get.Dest] = Registers[op.Get.Table].castTable()->get(Registers[op.Get.Index]);
            break;
        case 25:
            Registers[op.Load.Dest] = *new ("cLunoTable", 0x20000000, 0) cLunoTable(0x20);
            break;
        case 30:
            Registers[op.Load.Dest] = gLunoNil;
            break;
        case 31:
            retVar = Registers[op.Return.Result];
            pc = numOps;
            break;
        case 37: {
            tOpCode value;
            value.Ident = code[pc++];
            args[numArgs].Index = op.CPushCArgConst.CArg;
            args[numArgs].Arg = value.IntVal;
            numArgs++;
            break;
        }
        case 38: {
            tOpCode value;
            value.Ident = code[pc++];
            args[numArgs].Index = op.CPushCArgConst.CArg;
            args[numArgs].Arg = value.FloatVal;
            numArgs++;
            break;
        }
        case 39: {
            tOpCode value;
            value.Ident = code[pc++];
            args[numArgs].Index = op.CPushCArgConst.CArg;
            args[numArgs].Arg = value.IntVal;
            numArgs++;
            break;
        }
        case 40:
            args[numArgs].Index = op.CPushCArgSConst.CArg;
            args[numArgs].Arg = op.CPushCArgSConst.SValue;
            numArgs++;
            break;
        case 41:
            args[numArgs].Index = op.CPushCArgSConst.CArg;
            args[numArgs].Arg = static_cast<float>(op.CPushCArgSConst.SValue);
            numArgs++;
            break;
        case 42:
            retVar = gLunoNil;
            pc = numOps;
            break;
        }
    }
    delete[] args;
    delete[] Registers;
}
#endif

