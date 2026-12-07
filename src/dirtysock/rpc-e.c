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

// One queued call, as sent to the IOP (0x20 bytes).
typedef struct RpcQueueT {
    unsigned int uData; // 0x00: the call's data block, as an IOP address
    int iLength;        // 0x04: its length
    char pad08[0x14];
    int iTag;           // 0x1C: the call's tag; the reply carries the same one when it is done
} RpcQueueT;

// The IOP's reply to a queued call (0x20 bytes).
typedef struct RpcReplyT {
    char pad00[0x8];
    int aResult[4];     // 0x08: the values passed on to the callback; aResult[3] is a synchronous call's result
    char pad18[0x4];
    int iTag;           // 0x1C
} RpcReplyT;

// What to do with a queued call's reply (0x10 bytes).
typedef struct RpcWaitT {
    int iMode;          // 0x00: 0 to drop the reply, 1 to store its result, else the callback to pass it to
    int* pResult;       // 0x04: where a synchronous result goes, or the callback's last argument
    int iCallbackArg;   // 0x08: the callback's second argument
    int iThreadId;      // 0x0C: the thread to wake once a synchronous call is done
} RpcWaitT;

typedef void (*RpcCallbackT)(int iTag, int iArg, int iResult2, int iResult3, char* pData, int iLength, int iResult0,
                             int iResult1, int* pResult);

// The rpc layer's state (D_0051F0C0).
typedef struct RpcStateT {
    char bLoaded;               // 0x0000: set by the IOP once the module is loaded
    char pad0001[0x4D87];
    RpcEntryT* pTable;          // 0x4D88: the command table
    RpcEntryT* pTableEnd;       // 0x4D8C
    int pad4D90;
    RpcQueueT* pSent;           // 0x4D94
    char pad4D98[0x8];
    RpcReplyT* pDone;           // 0x4DA0
    char pad4DA4[0x8];
    char* pEEData;              // 0x4DAC: the call data area, EE side
    int pad4DB0;
    unsigned int uIOPData;      // 0x4DB4: the same area as the IOP addresses it
    char pad4DB8[0xC];
    RpcWaitT* pWait;            // 0x4DC4
    char pad4DC8[0x8];
    int iHead;                  // 0x4DD0
    int iTail;                  // 0x4DD4
    int iSize;                  // 0x4DD8: the queue's length
    int pad4DDC;
    int iDataNext;              // 0x4DE0: where the next call's data goes, as an offset into the data area
    int pad4DE4;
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
extern volatile int D_004A5B00;          // gp+0x2A10: set while RpcDone waits for the queue's semaphore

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
#ifdef SKIP_ASM
// 99.2%: same behaviour, see docs/problematic_functions.md.
// Handles every call at the tail of the queue the IOP has replied to; returns how many.
int RpcDone(void)
{
    RpcStateT* pState = &D_0051F0C0;
    int iCount = 0;

    while ((pState->iTail != pState->iHead) &&
           (pState->pDone[pState->iTail].iTag == pState->pSent[pState->iTail].iTag)) {
        RpcReplyT* pReply;
        RpcQueueT* pSent;
        RpcWaitT* pWait;
        char* pData;
        int iLength;
        int iThreadId;
        int iTag, iMode, iArg, iResult0, iResult1, iResult2, iResult3;

        D_004A5B00 = 1;
        WaitSema(pState->iSemaId);
        pReply = &pState->pDone[pState->iTail];
        pSent = &pState->pSent[pState->iTail];
        D_004A5B00 = 0;
        iTag = pReply->iTag;
        if (iTag != pSent->iTag) {
            SignalSema(pState->iSemaId);
            return iCount;
        }
        pWait = &pState->pWait[pState->iTail];
        iThreadId = 0;
        pData = pState->pEEData + (pSent->uData - pState->uIOPData);
        iResult3 = pReply->aResult[3];
        iResult0 = pReply->aResult[0];
        iResult1 = pReply->aResult[1];
        iMode = pWait->iMode;
        iArg = pWait->iCallbackArg;
        iLength = pSent->iLength;
        iResult2 = pReply->aResult[2];
        if (iMode != 0) {
            if (iMode == 1) {
                if (pWait->pResult != 0) {
                    *pWait->pResult = iResult3;
                }
                iThreadId = pState->pWait[pState->iTail].iThreadId;
            } else {
                ((RpcCallbackT)pWait->iMode)(iTag, iArg, iResult2, iResult3, pData, iLength, iResult0, iResult1,
                                             pWait->pResult);
                __asm__ volatile("sync");
            }
        }
        if (pState->pSent[pState->iTail].iLength > 0) {
            pState->iDataNext = pState->pSent[pState->iTail].uData - pState->uIOPData;
            pState->iDataNext += (pState->pSent[pState->iTail].iLength + 63) & ~63;
        }
        pState->iTail = (pState->iTail + 1) % pState->iSize;
        SignalSema(pState->iSemaId);
        if (iThreadId != 0) {
            WakeupThread(iThreadId);
        }
        iCount++;
    }
    return iCount;
}
#endif

INCLUDE_ASM("dirtysock/rpc-e", RpcCall);
#ifdef SKIP_ASM
int RpcCall(RpcCallT* pCall, int iFlags, int iArg0, int iArg1, int iArg2, int iArg3, int iArg4, int iArg5, int iArg6,
            int* pResult)
{
    // Unused, but retail's frame has room for it (0x30 bytes).
    int aUnused[12];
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
#ifdef SKIP_ASM
// Checks a data block the IOP wrote to uAddress (read uncached): returns its tag and stores its length, or -1 for
// an empty or bad block, -2 when its link is broken and -3 when the tags at its two ends differ.
int RpcPeek(unsigned int uAddress, int* pLength)
{
    unsigned int* pBlock = (unsigned int*)((uAddress & 0x0FFFFFFF) | 0x20000000);
    unsigned int* pNext;
    int iLength;
    int iTag;

    if (pBlock[0] == 0) {
        return -1;
    }
    iLength = pBlock[3];
    if (iLength < 0) {
        return -1;
    }
    if (iLength > 0x8000) {
        return -1;
    }
    pNext = (unsigned int*)((pBlock[0] & 0x0FFFFFFF) | 0x20000000);
    iTag = pBlock[2];
    if ((pNext != (unsigned int*)((char*)pBlock + (((iLength + 15) & 0x7FFFFFF0) + 16))) ||
        ((unsigned int*)((pNext[0] & 0x0FFFFFFF) | 0x20000000) != pBlock)) {
        return -2;
    }
    if (iTag != pNext[2]) {
        return -3;
    }
    if (pLength != 0) {
        *pLength = iLength;
    }
    return iTag;
}
#endif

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

