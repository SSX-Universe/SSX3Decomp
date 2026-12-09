#ifndef LIBMRPC_H
#define LIBMRPC_H

// Stand-in for the Sony multi-thread SIF RPC library (libmrpc), until the SDK headers are in the tree.

#ifdef __cplusplus
extern "C" {
#endif

void sceSifMInitRpc(unsigned int mode);
void sceSifMExitRpc(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBMRPC_H */
