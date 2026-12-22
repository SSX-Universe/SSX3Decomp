#include "common.h"
#include "dirtysock/rpc-e.h"
#include "dirtysock/protoping.h"

// DirtySock's ping (protoping-e; function names from Burnout 3's DirtySock symbols). The pinging runs on the IOP.

struct ProtoPingRefT {
    volatile int iLength; // 0x00: the waiting reply's length; -1 while the IOP fills the buffer
    volatile int bPending; // 0x04: a response request is out (cleared by ProtoPingResponseCB)
    int uSentTime;     // 0x08: RpcElapsed when the request went out
    int iRef;          // 0x0C: the IOP side's ping ref
    char* pBuffer;     // 0x10: aBuffer rounded up to 64 bytes, for the IOP to write to
    char aBuffer[0x840];
};

void NetFree(void* ptr);
void* RpcAlloc(int size);
void* memset(void* dest, int c, unsigned int n);
void* memcpy(void* dest, const void* src, unsigned int n);
void InvalidDCache(void* start, void* end);
int RpcElapsed(void);
int ProtoPingResponseCB(int iArg0, int iArg1, int iArg2, int iArg3, int iArg4, int iArg5, int iArg6, int iResult,
                        volatile int* pOut);
#ifdef SKIP_ASM
static RpcCallT _ProtoPing_ResponseCall; // ProtoPingResponse's binding (descriptive name)
#endif

INCLUDE_ASM("dirtysock/protoping-e", ProtoPingCreate);
#ifdef SKIP_ASM
ProtoPingRefT* ProtoPingCreate(void)
{
    RpcCallT Call;
    ProtoPingRefT* ref = (ProtoPingRefT*)RpcAlloc(sizeof(ProtoPingRefT));

    memset(ref, 0, sizeof(ProtoPingRefT));
    ref->pBuffer = (char*)(((unsigned int)ref->aBuffer + 63) & 0xFFFFFFC0);
    RpcBind(&Call, 'ping', 'crea');
    RpcCall(&Call, 1, 0, 0, 0, 0, 0, 0, 1, &ref->iRef);
    return ref;
}
#endif

INCLUDE_ASM("dirtysock/protoping-e", ProtoPingDestroy);
#ifdef SKIP_ASM
void ProtoPingDestroy(ProtoPingRefT* ref)
{
    RpcCallT Call;

    RpcBind(&Call, 'ping', 'dest');
    RpcCall(&Call, 0, ref->iRef, 0, 0, 0, 0, 0, 1, 0);
    NetFree(ref);
}
#endif

INCLUDE_ASM("dirtysock/protoping-e", ProtoPingRequestServer);
#ifdef SKIP_ASM
// Sends a ping to the server at uAddress; returns the request's sequence number.
int ProtoPingRequestServer(ProtoPingRefT* ref, unsigned int uAddress, const char* pData, int iLength)
{
    RpcCallT Call;
    int iResult;

    RpcBind(&Call, 'ping', 'requ');
    RpcCall(&Call, 1, ref->iRef, uAddress, (int)pData, iLength, 0, 0, 1, &iResult);
    return iResult;
}
#endif

INCLUDE_ASM("dirtysock/protoping-e", ProtoPingResponseCB);
#ifdef SKIP_ASM
// The IOP's reply to ProtoPingResponse: stores the result for the caller.
int ProtoPingResponseCB(int iArg0, int iArg1, int iArg2, int iArg3, int iArg4, int iArg5, int iArg6, int iResult,
                        volatile int* pOut)
{
    pOut[0] = iResult;
    pOut[1] = 0;
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/protoping-e", ProtoPingResponse);
#ifdef SKIP_ASM
// Takes the waiting reply, if there is one: its sequence number is returned, its header copied to pResponse
// and its data (at most *pLength bytes) to pData. Then asks the IOP for the next reply, at most every 6 ticks.
int ProtoPingResponse(ProtoPingRefT* ref, char* pData, int* pLength, ProtoPingResponseT* pResponse)
{
    int iSeqn = 0;

    if (ref->iLength > 0) {
        memcpy(&iSeqn, ref->pBuffer, 4);
        if (pResponse != 0) {
            *(int*)pResponse = iSeqn;
            memcpy((char*)pResponse + 4, ref->pBuffer + 4, 4);
            memcpy((char*)pResponse + 8, ref->pBuffer + 8, 4);
            memcpy((char*)pResponse + 12, ref->pBuffer + 12, 4);
        }
        if (pLength != 0) {
            if (ref->iLength - 16 < *pLength) {
                *pLength = ref->iLength - 16;
            }
            memcpy(pData, ref->pBuffer + 16, *pLength);
        }
        ref->iLength = 0;
        ref->uSentTime = 0;
    }
    if ((ref->bPending == 0) && (ref->iLength <= 0)) {
        if ((ref->uSentTime == 0) || (RpcElapsed() - ref->uSentTime >= 6)) {
            ref->uSentTime = RpcElapsed();
            ref->bPending = 1;
            if (ref->iLength == 0) {
                InvalidDCache(ref->pBuffer, ref->pBuffer + 0x7FF);
                ref->iLength = -1;
            }
            RpcBind(&_ProtoPing_ResponseCall, 'ping', 'resp');
            RpcCall(&_ProtoPing_ResponseCall, 1, ref->iRef, 0, 0, 0, (int)ref->pBuffer, 0x800, (int)ProtoPingResponseCB,
                    (int*)ref);
        }
    }
    return iSeqn;
}
#endif

