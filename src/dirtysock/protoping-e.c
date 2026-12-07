#include "common.h"
#include "dirtysock/rpc-e.h"
#include "dirtysock/protoping.h"

// DirtySock's ping (protoping-e; function names from Burnout 3's DirtySock symbols). The pinging runs on the IOP.

struct ProtoPingRefT {
    char pad00[0xC];
    int iRef; // the IOP side's ping ref
};

void NetFree(void* ptr);

INCLUDE_ASM("dirtysock/protoping-e", ProtoPingCreate);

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

