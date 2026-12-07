#ifndef DIRTYSOCK_RPC_E_H
#define DIRTYSOCK_RPC_E_H

// DirtySock's EE side of the IOP rpc link (rpc-e). The IOP module's commands are bound by a module and a command
// tag ('gmut' 'comp' and so on) and called through RpcCall.

// A caller's binding to one IOP command, filled in by RpcBind.
typedef struct RpcCallT {
    int iIndex;   // the command's slot in the IOP's command table
    int iModule;  // the module tag
    int iCommand; // the command tag
    int iSerial;  // the table's serial when bound; 0 when unbound
} RpcCallT;

int RpcBind(RpcCallT* pCall, int iModule, int iCommand);
int RpcCall(RpcCallT* pCall, int iFlags, int iArg0, int iArg1, int iArg2, int iArg3, int iArg4, int iArg5, int iArg6,
            int* pResult);
int RpcDone(void);
int RpcSync(void);
int RpcAliveEE(void);

#endif /* DIRTYSOCK_RPC_E_H */
