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
    char pad0001[0x7FF];
    char aSent[0x200];          // 0x0800: the areas behind the pointers below start here
    char aDone[0x200];          // 0x0A00
    char aData[0x4000];         // 0x0C00
    int aTag[0x10];             // 0x4C00
    RpcWaitT aWait[0x10];       // 0x4C40
    char pad4D40[0x40];
    int iVersion;               // 0x4D80: 16, sent to the IOP first
    int iLimit;                 // 0x4D84: 0x7FFFFFFF, sent with it
    RpcEntryT* pTable;          // 0x4D88: the command table
    RpcEntryT* pTableEnd;       // 0x4D8C
    unsigned int uIOPTable;     // 0x4D90
    RpcQueueT* pSent;           // 0x4D94
    RpcQueueT* pSentEnd;        // 0x4D98
    unsigned int uIOPSent;      // 0x4D9C
    RpcReplyT* pDone;           // 0x4DA0
    RpcReplyT* pDoneEnd;        // 0x4DA4
    unsigned int uIOPDone;      // 0x4DA8
    char* pEEData;              // 0x4DAC: the call data area, EE side
    char* pEEDataEnd;           // 0x4DB0
    unsigned int uIOPData;      // 0x4DB4: the same area as the IOP addresses it
    int* pTag;                  // 0x4DB8
    int* pTagEnd;               // 0x4DBC
    unsigned int uIOPBase;      // 0x4DC0: the IOP heap block holding its copies
    RpcWaitT* pWait;            // 0x4DC4
    RpcWaitT* pWaitEnd;         // 0x4DC8
    int iNext;                  // 0x4DCC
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
    char pad4E0C[0x34];
} RpcStateT;

// The command packet sent to the IOP module: a SIF command header (the layout in ps2sdk's sifcmd-common.h).
typedef struct RpcPacketT {
    unsigned char uSize;    // 0x00: the packet's size
    unsigned char pad01[0x3];
    unsigned int uDest;     // 0x04
    unsigned int uCommand;  // 0x08
    unsigned int uOption;   // 0x0C: the address the module answers to
} RpcPacketT;

// One area's place on each side, as the IOP is told it.
typedef struct RpcAreaT {
    unsigned int uIOP;      // its start in the IOP's block
    unsigned int uIOPEnd;
    void* pEE;              // its start in EE memory
} RpcAreaT;

// What the IOP module is given at start-up (0x40 bytes).
typedef struct RpcSetupT {
    int iVersion;
    int iLimit;
    RpcAreaT Table;
    RpcAreaT Sent;
    RpcAreaT Done;
    RpcAreaT Data;
    unsigned int uIOPTag;
    unsigned int uIOPTagEnd;
} RpcSetupT;

// One transfer for sceSifSetDma (the layout in ps2sdk's sifdma).
typedef struct RpcDmaT {
    const void* pSrc;
    unsigned int uDest;
    int iSize;
    int iAttr;
} RpcDmaT;

extern RpcStateT D_0051F0C0;
extern char D_00523F00[0x2000]; // the rpc thread's stack
void* sceSifAllocIopHeap(int iSize);
unsigned int sceSifSetDma(RpcDmaT* pDma, int iCount);
int sceSifDmaStat(unsigned int uId);
void sceSifInitCmd(void);
void* memset(void* pDest, int iValue, unsigned int uSize);
int _RpcVertical(int iCause, void* pArg, void* pAddr);
void _RpcThread(void* pParam);
int RpcLoaded(void);
extern RpcPacketT D_00451340;
unsigned int sceSifSendCmd(unsigned int uCommand, void* pPacket, int iSize, void* pSrc, void* pDest, int iLength);
extern int D_004A4BB0; // gp+0x1AC0: set once RpcStartEE has run
extern volatile int D_004A5B04; // gp+0x2A14: set while the rpc thread sleeps
extern volatile int D_004A5B00;          // gp+0x2A10: set while RpcDone waits for the queue's semaphore

int _RpcCall(RpcCallT* pCall, int iFlags, int iArg0, int iArg1, int iArg2, int iArg3, int iArg4, int iArg5, int iArg6,
             int* pResult, int iArg1Copy);
int ReleaseAlarm(int iAlarmId);
int iSetAlarm(unsigned short uTime, void (*pHandler)(int, unsigned short, void*), void* pCommon);

INCLUDE_ASM("dirtysock/rpc-e", _RpcVertical);
#ifdef SKIP_ASM
// The vertical blank handler: adds the COP0 cycles since the last one to uElapsed.
int _RpcVertical(int iCause, void* pArg, void* pAddr)
{
    volatile RpcStateT* pState = (RpcStateT*)pArg;
    unsigned int uLast = pState->uLastCount;
    unsigned int uCount;

    __asm__("mfc0 %0, $9" : "=r"(uCount));
    pState->uElapsed += uCount - uLast;
    pState->uLastCount = uCount;
    __asm__ volatile("sync\n"
                     "ei");
    return 0;
}
#endif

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
// Binds pCall to the IOP's iModule/iCommand. Returns 0 when it was already bound, 1 when it was bound now and -1
// when the IOP has no such command.
int RpcBind(RpcCallT* pCall, int iModule, int iCommand)
{
    RpcStateT* pState = &D_0051F0C0;
    RpcEntryT* pEntry;

    if ((iModule == pCall->iModule) && (iCommand == pCall->iCommand)) {
        int iIndex = pCall->iIndex;
        if (iIndex >= 0) {
            if ((iIndex <= 0x80) && (pState->pTable[iIndex].iSerial == pCall->iSerial) &&
                (pState->pTable[iIndex].iModule == iModule)) {
                return 0;
            }
        }
    }
    pCall->iCommand = iCommand;
    pCall->iModule = iModule;
    for (pEntry = pState->pTable; pEntry != pState->pTableEnd; pEntry++) {
        if ((pEntry->iModule == pCall->iModule) && (pEntry->iCommand == pCall->iCommand)) {
            pCall->iIndex = pEntry->iIndex;
            pCall->iSerial = pEntry->iSerial;
            return 1;
        }
    }
    pCall->iIndex = 0;
    pCall->iSerial = 0;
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
#ifdef SKIP_ASM
// The milliseconds since start-up: the cycles counted so far, read again if a vertical blank changed them.
// 97.2%: one register differs, see docs/problematic_functions.md.
int RpcElapsed(void)
{
    volatile RpcStateT* pState = &D_0051F0C0;
    volatile unsigned int uCount;
    volatile unsigned int uLast;
    volatile unsigned long uElapsed;
    volatile unsigned long uTotal;
    unsigned int uNow;

    do {
        uLast = pState->uLastCount;
        uElapsed = pState->uElapsed;
        __asm__ volatile("mfc0 %0, $9" : "=r"(uNow));
        uCount = uNow;
        uNow = uCount; // retail reads the count back before the check
    } while ((uLast != pState->uLastCount) || (uElapsed != pState->uElapsed));
    uTotal = uElapsed + (uCount - uLast);
    return uTotal / 294912;
}
#endif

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
#ifdef SKIP_ASM
// Asks the IOP module to set bLoaded and waits up to 50,000,000 cycles for it; returns 0 on a time-out.
int RpcLoaded(void)
{
    RpcStateT* pState = &D_0051F0C0;
    unsigned int uTimeout = 50000000;
    int iResult;
    unsigned int uStart;
    unsigned int uNow;

    pState->bLoaded = 0;
    D_00451340.uOption = (unsigned int)&pState->bLoaded + 1;
    FlushCache(0);
    sceSifSendCmd(1, &D_00451340, D_00451340.uSize, 0, 0, 0);
    iResult = 1;
    __asm__ volatile("mfc0 %0, $9" : "=r"(uStart));
    while (pState->bLoaded == 0) {
        __asm__ volatile("mfc0 %0, $9" : "=r"(uNow));
        if (uNow - uStart > uTimeout) {
            iResult = 0;
            break;
        }
        FlushCache(0);
    }
    return iResult;
}
#endif

INCLUDE_ASM("dirtysock/rpc-e", RpcStartEE);
#ifdef SKIP_ASM
// Starts the EE side: lays out the areas in the state block (uncached where the IOP writes), mirrors them in an
// IOP heap block, tells the module, then makes the semaphore, thread and vertical blank handler. Returns 0, or
// -1 to -5 for the step that failed.
// 94.9%: register choice and store order, see docs/problematic_functions.md.
int RpcStartEE(void)
{
    RpcStateT* pState = &D_0051F0C0;
    RpcSetupT Setup;
    RpcDmaT Dma;
    struct SemaParam Sema;
    struct ThreadParam Thread;
    unsigned int uId;
    unsigned int uBase;

    if (!RpcLoaded()) {
        return -1;
    }
    memset(pState, 0, sizeof(*pState));
    pState->iVersion = 16;
    pState->iLimit = 0x7FFFFFFF;
    pState->pTable = (RpcEntryT*)(((unsigned int)pState & 0x0FFFFFFF) | 0x20000000);
    pState->pTableEnd = (RpcEntryT*)(((unsigned int)pState->aSent & 0x0FFFFFFF) | 0x20000000);
    pState->pSent = (RpcQueueT*)pState->pTableEnd;
    pState->pSentEnd = (RpcQueueT*)(((unsigned int)pState->aDone & 0x0FFFFFFF) | 0x20000000);
    pState->pDone = (RpcReplyT*)pState->pSentEnd;
    pState->pDoneEnd = (RpcReplyT*)(((unsigned int)pState->aData & 0x0FFFFFFF) | 0x20000000);
    pState->pEEData = (char*)pState->pDoneEnd;
    pState->pEEDataEnd = (char*)(((unsigned int)pState->aTag & 0x0FFFFFFF) | 0x20000000);
    pState->pTag = pState->aTag;
    pState->pTagEnd = (int*)pState->aWait;
    pState->pWait = pState->aWait;
    pState->pWaitEnd = (RpcWaitT*)pState->pad4D40;
    pState->uIOPBase = (unsigned int)sceSifAllocIopHeap(
        (pState->pTableEnd - pState->pTable) * sizeof(RpcEntryT) + 0x40 +
        (pState->pSentEnd - pState->pSent) * sizeof(RpcQueueT) +
        (pState->pDoneEnd - pState->pDone) * sizeof(RpcReplyT) + (pState->pEEDataEnd - pState->pEEData) +
        (pState->pTagEnd - pState->pTag) * sizeof(int));
    if (pState->uIOPBase == 0) {
        return -2;
    }

    uBase = (pState->uIOPBase & 0x0FFFFFFF) | 0xA0000000;
    pState->uIOPTable = uBase + 0x40;
    pState->uIOPSent = pState->uIOPTable + (pState->pTableEnd - pState->pTable) * sizeof(RpcEntryT);
    pState->uIOPDone = pState->uIOPSent + (pState->pSentEnd - pState->pSent) * sizeof(RpcQueueT);
    pState->uIOPData = pState->uIOPDone + (pState->pDoneEnd - pState->pDone) * sizeof(RpcReplyT);
    pState->uIOPBase = uBase;

    Setup.iVersion = pState->iVersion;
    Setup.iLimit = pState->iLimit;
    Setup.Table.uIOP = pState->uIOPTable;
    Setup.Table.uIOPEnd = pState->uIOPSent;
    Setup.Table.pEE = pState->pTable;
    Setup.Sent.uIOP = pState->uIOPSent;
    Setup.Sent.uIOPEnd = pState->uIOPDone;
    Setup.Sent.pEE = pState->pSent;
    Setup.Done.uIOP = pState->uIOPDone;
    Setup.Done.uIOPEnd = pState->uIOPData;
    Setup.Done.pEE = pState->pDone;
    Setup.Data.uIOP = pState->uIOPData;
    Setup.Data.uIOPEnd = pState->uIOPData + (pState->pEEDataEnd - pState->pEEData);
    Setup.Data.pEE = pState->pEEData;
    Setup.uIOPTag = Setup.Data.uIOPEnd;
    Setup.uIOPTagEnd = Setup.uIOPTag + (pState->pTagEnd - pState->pTag) * sizeof(int);

    FlushCache(0);
    Dma.pSrc = &Setup;
    Dma.uDest = pState->uIOPBase;
    Dma.iSize = sizeof(Setup);
    Dma.iAttr = 0;
    uId = sceSifSetDma(&Dma, 1);
    if (uId == 0) {
        return -3;
    }
    while (sceSifDmaStat(uId) >= 0) {
    }
    Dma.pSrc = pState->pSent;
    Dma.uDest = pState->uIOPSent;
    Dma.iSize = 0x200;
    Dma.iAttr = 0;
    uId = sceSifSetDma(&Dma, 1);
    if (uId == 0) {
        return -4;
    }
    while (sceSifDmaStat(uId) >= 0) {
    }

    sceSifInitCmd();
    D_00451340.uOption = pState->uIOPBase;
    FlushCache(0);
    sceSifSendCmd(1, &D_00451340, D_00451340.uSize, 0, 0, 0);
    pState->iNext = 1;
    pState->iSize = pState->pSentEnd - pState->pSent;
    pState->pad4DE4 = pState->pEEDataEnd - pState->pEEData;
    pState->iTail = 1;
    pState->iHead = 1;

    memset(&Sema, 0, sizeof(Sema));
    Sema.initCount = 1;
    Sema.maxCount = 1;
    Sema.option = 0;
    pState->iSemaId = CreateSema(&Sema);
    pState->iRetryAlarmId = pState->iAlarmId = -1;
    Thread.entry = _RpcThread;
    Thread.initPriority = 10;
    Thread.stack = D_00523F00;
    Thread.stackSize = sizeof(D_00523F00);
    Thread.gpReg = &_gp;
    Thread.option = 0;
    pState->iThreadId = CreateThread(&Thread);
    if (pState->iThreadId <= 0) {
        return -5;
    }
    pState->iIntcHandlerId = AddIntcHandler2(2, _RpcVertical, -1, pState);
    EnableIntc(2);
    StartThread(pState->iThreadId, pState);
    D_004A4BB0 = 1;
    return 0;
}
#endif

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

