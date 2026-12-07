#include "common.h"
#include "eekernel.h"
#include "dirtysock/rpc-e.h"

// DirtySock's EE side of the IOP rpc link (rpc-e; function names from Burnout 3's DirtySock symbols).

// The IOP's command table, copied over by RpcSync.
typedef struct RpcEntryT {
    int iIndex;
    int iModule;
    int iCommand;
    int iSerial;
} RpcEntryT;

// One queued call (0x20 bytes).
typedef struct RpcQueueT {
    char pad00[0x1C];
    int iTag;
} RpcQueueT;

// The rpc layer's state (D_0051F0C0).
typedef struct RpcStateT {
    char bLoaded;               // 0x0000: set by the IOP once the module is loaded
    char pad0001[0x4D87];
    RpcEntryT* pTable;          // 0x4D88: the command table
    RpcEntryT* pTableEnd;       // 0x4D8C
    int pad4D90;
    RpcQueueT* pSent;           // 0x4D94
    char pad4D98[0x8];
    RpcQueueT* pDone;           // 0x4DA0
    char pad4DA4[0x2C];
    int iHead;                  // 0x4DD0
    int iTail;                  // 0x4DD4
    char pad4DD8[0x10];
    int iThreadId;              // 0x4DE8
    int iAlarmId;               // 0x4DEC
    int iRetryAlarmId;          // 0x4DF0
    int iIntcHandlerId;         // 0x4DF4
    unsigned int uLastCount;    // 0x4DF8: the COP0 count at the last vblank
    unsigned long uElapsed;     // 0x4E00: the cycles counted since start-up
    int iSemaId;                // 0x4E08
} RpcStateT;

extern RpcStateT D_0051F0C0;
extern int D_004A4BB0; // gp+0x1AC0: set once RpcStartEE has run
extern volatile int D_004A5B04; // gp+0x2A14: set while the rpc thread sleeps

int _RpcCall(RpcCallT* pCall, int iFlags, int iArg0, int iArg1, int iArg2, int iArg3, int iArg4, int iArg5, int iArg6,
             int* pResult, int iArg1Copy);
int ReleaseAlarm(int iAlarmId);
int iSetAlarm(unsigned short uTime, void (*pHandler)(int, unsigned short, void*), void* pCommon);

INCLUDE_ASM("dirtysock/rpc-e", _RpcVertical);

INCLUDE_ASM("dirtysock/rpc-e", _RpcAlarm);
#ifdef SKIP_ASM
// The alarm handler: clears whichever alarm fired, wakes the rpc thread when the oldest call is done, and
// re-arms the retry alarm while neither alarm is pending.
void _RpcAlarm(int iAlarmId, unsigned short uTime, void* pCommon)
{
    RpcStateT* pState = (RpcStateT*)pCommon;
    if (iAlarmId == pState->iAlarmId) {
        pState->iAlarmId = -1;
    }
    if (iAlarmId == pState->iRetryAlarmId) {
        pState->iRetryAlarmId = -1;
    }
    if (pState->iTail != pState->iHead) {
        if (pState->pDone[pState->iTail].iTag == pState->pSent[pState->iTail].iTag) {
            iWakeupThread(pState->iThreadId);
        }
        if ((pState->iAlarmId < 0) && (pState->iRetryAlarmId < 0)) {
            pState->iRetryAlarmId = iSetAlarm(16, _RpcAlarm, pState);
        }
    }
}
#endif

INCLUDE_ASM("dirtysock/rpc-e", _RpcThread);
#ifdef SKIP_ASM
void _RpcThread(void* pParam)
{
    for (;;) {
        RpcDone();
        D_004A5B04 = 1;
        SleepThread();
        D_004A5B04 = 0;
    }
}
#endif

INCLUDE_ASM("dirtysock/rpc-e", _RpcCall);

INCLUDE_ASM("dirtysock/rpc-e", RpcDone);

INCLUDE_ASM("dirtysock/rpc-e", RpcCall);
#ifdef SKIP_ASM
// 99.5%: same behaviour, see docs/problematic_functions.md.
int RpcCall(RpcCallT* pCall, int iFlags, int iArg0, int iArg1, int iArg2, int iArg3, int iArg4, int iArg5, int iArg6,
            int* pResult)
{
    return _RpcCall(pCall, iFlags, iArg0, iArg1, iArg2, iArg3, iArg4, iArg5, iArg6, pResult, iArg1);
}
#endif

INCLUDE_ASM("dirtysock/rpc-e", RpcBind);
#ifdef SKIP_ASM
// 91.6%: same behaviour, see docs/problematic_functions.md.
// Binds pCall to the IOP's iModule/iCommand. Returns 0 when it was already bound, 1 when it was bound now and -1
// when the IOP has no such command.
int RpcBind(RpcCallT* pCall, int iModule, int iCommand)
{
    RpcStateT* pState = &D_0051F0C0;
    RpcEntryT* pEntry;

    if ((iModule == pCall->iModule) && (iCommand == pCall->iCommand)) {
        int iIndex = pCall->iIndex;
        if ((iIndex >= 0) && (iIndex <= 0x80) && (pState->pTable[iIndex].iSerial == pCall->iSerial) &&
            (pState->pTable[iIndex].iModule == iModule)) {
            return 0;
        }
    }
    pCall->iCommand = iCommand;
    pCall->iModule = iModule;
    for (pEntry = pState->pTable; pEntry != pState->pTableEnd; pEntry++) {
        if ((pEntry->iModule == iModule) && (pEntry->iCommand == pCall->iCommand)) {
            pCall->iIndex = pEntry->iIndex;
            pCall->iSerial = pEntry->iSerial;
            return 1;
        }
    }
    pCall->iSerial = 0;
    pCall->iIndex = 0;
    return -1;
}
#endif

INCLUDE_ASM("dirtysock/rpc-e", RpcSync);
#ifdef SKIP_ASM
// Fetches the IOP's command table and waits for every queued call to finish.
int RpcSync(void)
{
    RpcStateT* pState = &D_0051F0C0;
    RpcCallT Call;

    Call.iSerial = 1;
    RpcCall(&Call, 1, 0, 0, 0, 0, (int)pState->pTable, (char*)pState->pTableEnd - (char*)pState->pTable, 1, 0);
    while (pState->iHead != pState->iTail) {
        RpcDone();
    }
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/rpc-e", RpcElapsed);

INCLUDE_ASM("dirtysock/rpc-e", RpcBuffer);
#ifdef SKIP_ASM
// Writes a buffer back from the data cache before the IOP reads it.
void RpcBuffer(void* pBuffer, int iLength)
{
    SyncDCache(pBuffer, (char*)pBuffer + iLength);
}
#endif

INCLUDE_ASM("dirtysock/rpc-e", RpcPeek);

INCLUDE_ASM("dirtysock/rpc-e", RpcLoaded);

INCLUDE_ASM("dirtysock/rpc-e", RpcStartEE);

INCLUDE_ASM("dirtysock/rpc-e", RpcStopEE);
#ifdef SKIP_ASM
int RpcStopEE(void)
{
    RpcStateT* pState = &D_0051F0C0;

    if (pState->iAlarmId >= 0) {
        ReleaseAlarm(pState->iAlarmId);
    }
    if (pState->iRetryAlarmId >= 0) {
        ReleaseAlarm(pState->iRetryAlarmId);
    }
    RemoveIntcHandler(2, pState->iIntcHandlerId);
    TerminateThread(pState->iThreadId);
    DeleteThread(pState->iThreadId);
    DeleteSema(pState->iSemaId);
    D_004A4BB0 = 0;
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/rpc-e", RpcAliveEE);
#ifdef SKIP_ASM
int RpcAliveEE(void)
{
    return D_004A4BB0;
}
#endif

