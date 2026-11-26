#ifndef NETWORK_GAMECOMM_H
#define NETWORK_GAMECOMM_H

#include "common.h"

// A game packet. Size 0xF0 in the PSP build.
struct tGameCommPacket {
    /* 0x00 */ char Unknown00[0x4]; // tGameCommHeader
    /* 0x04 */ unsigned char mData[236];
};

// The in-race network session. Size 0x5F0 on the PS2 (0x101C in the PSP build). Only the members used by decompiled code are declared.
class cGameComm {
public:
    cGameComm(int playerID, int numPlayers);
    static void construct(int playerID, int numPlayers);
    ~cGameComm();
    static void destroy();
    void setFinishRaceAlone();
    void freePacket(tGameCommPacket* pPacket);
    bool asyncReadComplete() const;
    bool asyncWriteComplete() const;
    void asyncRead(int playerID, void* pData, int size);
    void asyncWrite(void* pData, int size);
    void calcLatency();
    float getLatency();

    // PS2 names are placed by the PSP member order: bools are 4 bytes and the player arrays have 2 entries.
    /* 0x000 */ char Unknown000[0x48];
    /* 0x048 */ bool mAlone;
    /* 0x04C */ char Unknown04C[0x20];
    /* 0x06C */ int mChannel; // the comm system channel (descriptive name)
    /* 0x070 */ char Unknown070[0x4];
    /* 0x074 */ bool mPauseMenu[2];
    /* 0x07C */ char Unknown07C[0x8]; // mGameStartGate, mRaceInProgress
    /* 0x084 */ bool mWaitingMessage;
    /* 0x088 */ char Unknown088[0x8C];
    /* 0x114 */ float mNetLatency[2];
    /* 0x11C */ float mLatency;
    /* 0x120 */ int mNumSamples;
    /* 0x124 */ int Unknown124; // 0 once the asynchronous read is done
    /* 0x128 */ void* mAsyncReadData;
    /* 0x12C */ void* mAsyncWriteData; // 0 once the asynchronous write is done
    /* 0x130 */ int mAsyncWriteSize;
    /* 0x134 */ char Unknown134[0x4BC];

    static cGameComm* instance;
};

#endif /* NETWORK_GAMECOMM_H */
