#ifndef SIFRPC_H
#define SIFRPC_H

// Sony's EE SIF RPC (sifrpc.h, C). Only what decompiled code uses is declared.

#ifdef __cplusplus
extern "C" {
#endif

// An RPC client (the SDK's sceSifClientData). Size 0x28.
struct sceSifClientData {
    /* 0x00 */ void* paddr; // the SDK's sceSifRpcData header (0x10 bytes)
    /* 0x04 */ unsigned int pid;
    /* 0x08 */ int tid;
    /* 0x0C */ unsigned int mode;
    /* 0x10 */ unsigned int command;
    /* 0x14 */ void* buff;
    /* 0x18 */ void* cbuff;
    /* 0x1C */ void (*func)(void* arg);
    /* 0x20 */ void* para;
    /* 0x24 */ void* serve; // nonzero once the server is bound
};

// Unnamed in the symbol map; by their use the SDK's sceSifInitRpc(mode) and sceSifBindRpc(client, id, mode).
void func_00426408(int mode);
int func_00426B48(struct sceSifClientData* client, unsigned int id, unsigned int mode);
int sceSifCallRpc(struct sceSifClientData* client, unsigned int number, unsigned int mode, void* send, int sendSize,
                  void* receive, int receiveSize, void (*endFunction)(void*), void* endParameter);
int sceSifCheckStatRpc(struct sceSifClientData* client); // nonzero while a call is running

// Reboots the IOP with an image, and waits until it is back.
int sceSifRebootIop(const char* image);
int sceSifSyncIop(void);

// A SIF DMA transfer to the IOP (the SDK's sceSifDmaData, from sif.h). Size 0x10.
struct sceSifDmaData {
    unsigned int data;
    unsigned int addr;
    unsigned int size;
    unsigned int mode;
};
// Starts len transfers and returns their id; the status is negative once the id is done (the i-variants are for
// interrupt handlers).
unsigned int sceSifSetDma(struct sceSifDmaData* sdd, int len);
unsigned int isceSifSetDma(struct sceSifDmaData* sdd, int len);
int sceSifDmaStat(unsigned int id);
int isceSifDmaStat(unsigned int id);

#ifdef __cplusplus
}
#endif

#endif /* SIFRPC_H */
