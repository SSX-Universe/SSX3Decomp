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
    void* pBuffer;      // 0x08: where the IOP writes its answer (16-byte aligned)
    int iBufferSize;    // 0x0C
    int iArg0;          // 0x10
    int iArg1;          // 0x14
    int iProcedure;     // 0x18: the bound call's serial number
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

// The rpc layer's state (_Rpc_State).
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
    int iDataHead;              // 0x4DDC: where the next call's data goes, as an offset into the data area
    int iDataNext;              // 0x4DE0: the end of the data of the calls handled so far
    int iDataSize;              // 0x4DE4: the data area's length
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

// One piece of a scattered call's data; a length of 0 or less ends the list.
typedef struct RpcListT {
    int iLength;
    const void* pData;
} RpcListT;

#ifdef SKIP_ASM
static RpcStateT _Rpc_State;
#endif
// The command that tells the module a call is queued, and the one that loads it: this unit's .data, each packet on
// its own 64-byte boundary (the cache line the SIF DMA reads).
RpcPacketT _Rpc_QueuedPacket __attribute__((aligned(64))) = { 0x10, { 0 }, 0, 0, 0xFFFFFFFF };
RpcPacketT _Rpc_LoadPacket __attribute__((aligned(64))) = { 0x10, { 0 }, 0, 0, 0 };
#ifdef SKIP_ASM
volatile int _Rpc_bCallSleep;          // gp+0x2A18: set while a synchronous call sleeps (a common, like the next two)
#endif
unsigned int strlen(const char* pString);
void* memcpy(void* pDest, const void* pSrc, unsigned int uSize);
#ifdef SKIP_ASM
static char _Rpc_aThreadStack[0x2000]; // descriptive name: the rpc thread's stack
#endif
void* sceSifAllocIopHeap(int iSize);
unsigned int sceSifSetDma(RpcDmaT* pDma, int iCount);
int sceSifDmaStat(unsigned int uId);
void sceSifInitCmd(void);
void* memset(void* pDest, int iValue, unsigned int uSize);
int _RpcVertical(int iCause, void* pArg, void* pAddr);
void _RpcThread(void* pParam);
int RpcLoaded(void);
unsigned int sceSifSendCmd(unsigned int uCommand, void* pPacket, int iSize, void* pSrc, void* pDest, int iLength);
extern int _Rpc_bStarted; // gp+0x1AC0: set once RpcStartEE has run
#ifdef SKIP_ASM
volatile int _Rpc_bThreadSleep; // gp+0x2A14: set while the rpc thread sleeps
volatile int _Rpc_bDoneWait;         // gp+0x2A10: set while RpcDone waits for the queue's semaphore
#endif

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
        _Rpc_bThreadSleep = 1;
        SleepThread();
        _Rpc_bThreadSleep = 0;
    }
}
#endif

INCLUDE_ASM("dirtysock/rpc-e", _RpcCall);
#ifdef SKIP_ASM
// Queues a call: copies its data into the shared area, sends the queue entry to the IOP and, for a synchronous
// call, sleeps until the reply. Returns the call's tag, or -1.
int _RpcCall(RpcCallT* pCall, int iFlags, int iArg0, int iArg1, int iArg2, int iArg3, int iArg4, int iArg5, int iArg6,
             int* pResult, int iArg1Copy)
{
    RpcStateT* pState = &_Rpc_State;
    RpcDmaT aDma[2];
    RpcListT* pList;
    int i;
    int iDataHead;
    int iOffset;
    int iRoom;
    int iTag;

    if ((pCall == 0) || (pCall->iSerial == 0)) {
        return -1;
    }
    iArg5 &= 0xFFFFFFF0;
    if (iArg4 & 15) {
        return -1;
    }
    if (iArg3 < 0) {
        iArg3 = strlen((const char*)iArg2) + 1;
    }
    pList = (iFlags & 2) ? (RpcListT*)iArg2 : 0;
    if (pList != 0) {
        iArg3 = 0;
        for (i = 0; pList[i].iLength > 0; i++) {
            iArg3 += pList[i].iLength;
        }
    }

    _Rpc_bDoneWait = 2;
    WaitSema(pState->iSemaId);
    _Rpc_bDoneWait = 0;
    if ((pState->iHead + 1) % pState->iSize == pState->iTail) {
        while ((pState->iHead + 1) % pState->iSize == pState->iTail) {
            SignalSema(pState->iSemaId);
            RpcDone();
            WaitSema(pState->iSemaId);
        }
    }

    iDataHead = pState->iDataHead;
    if (iDataHead < pState->iDataNext) {
        iOffset = iDataHead;
        iRoom = pState->iDataNext - iOffset - 64;
    } else if (pState->iDataSize - iDataHead - 64 >= iArg3) {
        iOffset = iDataHead;
        iRoom = pState->iDataSize - iDataHead;
    } else {
        iOffset = 0;
        iRoom = pState->iDataNext - 64;
    }
    if (iRoom < iArg3) {
        SignalSema(pState->iSemaId);
        return -1;
    }

    pState->pWait[pState->iHead].iMode = iArg6;
    pState->pWait[pState->iHead].pResult = pResult;
    pState->pWait[pState->iHead].iCallbackArg = iFlags;
    pState->pWait[pState->iHead].iThreadId = GetThreadId();

    if (iArg3 > 0) {
        if (pList != 0) {
            char* pData = pState->pEEData + iOffset;
            for (i = 0; pList[i].iLength > 0; i++) {
                memcpy(pData, pList[i].pData, pList[i].iLength);
                pData += pList[i].iLength;
            }
        } else {
            memcpy(pState->pEEData + iOffset, (const void*)iArg2, iArg3);
        }
    }

    pState->pSent[pState->iHead].uData = pState->uIOPData + iOffset;
    pState->pSent[pState->iHead].iLength = iArg3;
    pState->pSent[pState->iHead].pBuffer = (void*)iArg4;
    pState->pSent[pState->iHead].iBufferSize = iArg5;
    pState->pSent[pState->iHead].iArg0 = iArg0;
    pState->pSent[pState->iHead].iArg1 = iArg1;
    pState->pSent[pState->iHead].iProcedure = pCall->iSerial;
    pState->pSent[pState->iHead].iTag = pState->iNext;

    if (iFlags & 4) {
        SyncDCache((void*)iArg4, (char*)iArg4 + (iArg5 + 0x80));
    }

    aDma[0].pSrc = pState->pEEData + iOffset;
    aDma[0].uDest = pState->uIOPData + iOffset;
    aDma[0].iSize = (iArg3 + 63) & ~63;
    aDma[0].iAttr = 0;
    aDma[1].pSrc = &pState->pSent[pState->iHead];
    aDma[1].uDest = pState->uIOPSent + pState->iHead * sizeof(RpcQueueT);
    aDma[1].iSize = sizeof(RpcQueueT);
    aDma[1].iAttr = 0;

    pState->pTag[pState->iHead] = aDma[0].iSize != 0 ? sceSifSetDma(&aDma[0], 2) : sceSifSetDma(&aDma[1], 1);
    while (pState->pTag[pState->iHead] == 0) {
        int iTime = RpcElapsed();
        while (iTime == RpcElapsed()) {
        }
        pState->pTag[pState->iHead] = aDma[0].iSize != 0 ? sceSifSetDma(&aDma[0], 2) : sceSifSetDma(&aDma[1], 1);
    }
    if (iFlags & 1) {
        sceSifSendCmd(1, &_Rpc_QueuedPacket, _Rpc_QueuedPacket.uSize, 0, 0, 0);
    }

    iTag = pState->iNext;
    if (iArg3 > 0) {
        pState->iDataHead = iOffset + ((iArg3 + 63) & ~63);
    }
    pState->iNext = (pState->iNext + 1) % pState->iLimit;
    pState->iHead = (pState->iHead + 1) % pState->iSize;
    SignalSema(pState->iSemaId);

    if ((pState->iAlarmId < 0) && (iArg6 == 1)) {
        pState->iAlarmId = SetAlarm(8, _RpcAlarm, pState);
    }
    if (iArg6 == 1) {
        _Rpc_bCallSleep = 2;
        SleepThread();
        _Rpc_bCallSleep = 0;
    }
    return iTag;
}
#endif

INCLUDE_ASM("dirtysock/rpc-e", RpcDone);
#ifdef SKIP_ASM
// Handles every call at the tail of the queue the IOP has replied to; returns how many.
int RpcDone(void)
{
    RpcStateT* pState = &_Rpc_State;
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

        _Rpc_bDoneWait = 1;
        WaitSema(pState->iSemaId);
        // Retail adds the scaled index to the table, so these are integer sums rather than &table[tail].
        pReply = (RpcReplyT*)(pState->iTail * sizeof(RpcReplyT) + (int)pState->pDone);
        pSent = (RpcQueueT*)(pState->iTail * sizeof(RpcQueueT) + (int)pState->pSent);
        _Rpc_bDoneWait = 0;
        iTag = pReply->iTag;
        if (iTag != pSent->iTag) {
            SignalSema(pState->iSemaId);
            return iCount;
        }
        pWait = (RpcWaitT*)(pState->iTail * sizeof(RpcWaitT) + (int)pState->pWait);
        iThreadId = 0;
        iMode = pWait->iMode;
        iResult0 = pReply->aResult[0];
        iArg = pWait->iCallbackArg;
        iLength = pSent->iLength;
        iResult1 = pReply->aResult[1];
        iResult2 = pReply->aResult[2];
        iResult3 = pReply->aResult[3];
        pData = pState->pEEData + (pSent->uData - pState->uIOPData);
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
    RpcStateT* pState = &_Rpc_State;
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
    RpcStateT* pState = &_Rpc_State;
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
// The dead read of uCount into uNow followed by uLast reproduces retail's two loads (DevvyDont's form).
int RpcElapsed(void)
{
    volatile RpcStateT* pState = &_Rpc_State;
    volatile unsigned int uCount;
    volatile unsigned int uLast;
    volatile unsigned long uElapsed;
    volatile unsigned long uTotal;
    unsigned int uNow;
    unsigned int uSeen;

    do {
        uLast = pState->uLastCount;
        uElapsed = pState->uElapsed;
        __asm__ volatile("mfc0 %0, $9" : "=r"(uNow));
        uCount = uNow;
        uSeen = uCount; // retail reads the count back, then the saved last count, before the check
        uSeen = uLast;
    } while ((uSeen != pState->uLastCount) || (uElapsed != pState->uElapsed));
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
    RpcStateT* pState = &_Rpc_State;
    unsigned int uTimeout = 50000000;
    int iResult;
    unsigned int uStart;
    unsigned int uNow;

    pState->bLoaded = 0;
    _Rpc_LoadPacket.uOption = (unsigned int)&pState->bLoaded + 1;
    FlushCache(0);
    sceSifSendCmd(1, &_Rpc_LoadPacket, _Rpc_LoadPacket.uSize, 0, 0, 0);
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
int RpcStartEE(void)
{
    RpcStateT* pState = &_Rpc_State;
    RpcSetupT Setup;
    RpcDmaT Dma;
    struct SemaParam Sema;
    struct ThreadParam Thread;
    unsigned int uId;
    unsigned int uBase;
    int iSize;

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
    iSize = 0x40;
    iSize += (pState->pTableEnd - pState->pTable) * sizeof(RpcEntryT);
    iSize += (pState->pSentEnd - pState->pSent) * sizeof(RpcQueueT);
    iSize += (pState->pDoneEnd - pState->pDone) * sizeof(RpcReplyT);
    iSize += pState->pEEDataEnd - pState->pEEData;
    iSize += (pState->pTagEnd - pState->pTag) * sizeof(int);
    pState->uIOPBase = (unsigned int)sceSifAllocIopHeap(iSize);
    if (pState->uIOPBase == 0) {
        return -2;
    }

    uBase = (pState->uIOPBase & 0x0FFFFFFF) | 0xA0000000;
    pState->uIOPBase = uBase;
    Setup.iVersion = pState->iVersion;
    Setup.iLimit = pState->iLimit;
    Setup.Table.uIOP = uBase + 0x40;
    Setup.Table.uIOPEnd = Setup.Table.uIOP + (pState->pTableEnd - pState->pTable) * sizeof(RpcEntryT);
    Setup.Table.pEE = pState->pTable;
    Setup.Sent.uIOP = Setup.Table.uIOPEnd;
    Setup.Sent.uIOPEnd = Setup.Sent.uIOP + (pState->pSentEnd - pState->pSent) * sizeof(RpcQueueT);
    Setup.Sent.pEE = pState->pSent;
    Setup.Done.uIOP = Setup.Sent.uIOPEnd;
    Setup.Done.uIOPEnd = Setup.Done.uIOP + (pState->pDoneEnd - pState->pDone) * sizeof(RpcReplyT);
    Setup.Done.pEE = pState->pDone;
    Setup.Data.uIOP = Setup.Done.uIOPEnd;
    Setup.Data.uIOPEnd = Setup.Data.uIOP + (pState->pEEDataEnd - pState->pEEData);
    Setup.Data.pEE = pState->pEEData;
    Setup.uIOPTag = Setup.Data.uIOPEnd;
    Setup.uIOPTagEnd = Setup.uIOPTag + (pState->pTagEnd - pState->pTag) * sizeof(int);
    pState->uIOPTable = Setup.Table.uIOP;
    pState->uIOPSent = Setup.Sent.uIOP;
    pState->uIOPDone = Setup.Done.uIOP;
    pState->uIOPData = Setup.Data.uIOP;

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
    _Rpc_LoadPacket.uOption = pState->uIOPBase;
    FlushCache(0);
    sceSifSendCmd(1, &_Rpc_LoadPacket, _Rpc_LoadPacket.uSize, 0, 0, 0);
    pState->iNext = 1;
    pState->iSize = pState->pSentEnd - pState->pSent;
    pState->iDataSize = pState->pEEDataEnd - pState->pEEData;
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
    Thread.stack = _Rpc_aThreadStack;
    Thread.stackSize = sizeof(_Rpc_aThreadStack);
    Thread.gpReg = &_gp;
    Thread.option = 0;
    pState->iThreadId = CreateThread(&Thread);
    if (pState->iThreadId <= 0) {
        return -5;
    }
    pState->iIntcHandlerId = AddIntcHandler2(INTC_VBLANK_S, _RpcVertical, -1, pState);
    EnableIntc(INTC_VBLANK_S);
    StartThread(pState->iThreadId, pState);
    _Rpc_bStarted = 1;
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/rpc-e", RpcStopEE);
#ifdef SKIP_ASM
int RpcStopEE(void)
{
    RpcStateT* pState = &_Rpc_State;

    if (pState->iAlarmId >= 0) {
        ReleaseAlarm(pState->iAlarmId);
    }
    if (pState->iRetryAlarmId >= 0) {
        ReleaseAlarm(pState->iRetryAlarmId);
    }
    RemoveIntcHandler(INTC_VBLANK_S, pState->iIntcHandlerId);
    TerminateThread(pState->iThreadId);
    DeleteThread(pState->iThreadId);
    DeleteSema(pState->iSemaId);
    _Rpc_bStarted = 0;
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/rpc-e", RpcAliveEE);
#ifdef SKIP_ASM
int RpcAliveEE(void)
{
    return _Rpc_bStarted;
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
int _Rpc_bStarted = 0;
#endif
