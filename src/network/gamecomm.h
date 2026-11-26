#ifndef NETWORK_GAMECOMM_H
#define NETWORK_GAMECOMM_H

#include "common.h"

// The in-race network session. Size 0x5F0 on the PS2 (0x101C in the PSP build). Only the members used by decompiled code are declared.
class cGameComm {
public:
    cGameComm(int playerID, int numPlayers);
    static void construct(int playerID, int numPlayers);
    bool asyncReadComplete() const;
    bool asyncWriteComplete() const;
    void asyncRead(int playerID, void* pData, int size);
    void asyncWrite(void* pData, int size);

    /* 0x000 */ char Unknown000[0x124];
    /* 0x124 */ int Unknown124; // 0 once the asynchronous read is done
    /* 0x128 */ void* mAsyncReadData;
    /* 0x12C */ void* mAsyncWriteData; // 0 once the asynchronous write is done
    /* 0x130 */ int mAsyncWriteSize;
    /* 0x134 */ char Unknown134[0x4BC];

    static cGameComm* instance;
};

#endif /* NETWORK_GAMECOMM_H */
