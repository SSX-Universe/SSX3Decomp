#ifndef NETWORK_COMMSYSTEM_H
#define NETWORK_COMMSYSTEM_H

#include "common.h"
#include "mutex.h"
#include "network/commchannel.h"
#include "netconn.h"

// One pooled network message (0xFC bytes). The first word is the free-list link (PSP: base REALELEMENT).
struct tCommMsgElem {
    /* 0x00 */ tCommMsgElem* link;
    /* 0x04 */ int mSize;
    /* 0x08 */ int mOffset;
    /* 0x0C */ char mData[240];
};

// Network communication system (a singleton). Size 0x34 on the PS2. Only the members used by decompiled code
// are declared.
class cCommSystem {
public:
    cCommSystem();
    ~cCommSystem();
    void update();
    static void construct();
    static void destroy();
    const char* getSignature(); // not static: LobbyMan::onchatmsg calls it on mCommSystem
    // Lists the network settings saved on a device into gNetConfigList (mNumNetConn of them) and returns true; the
    // debug menu passes "mc0:" (unnamed).
    bool queryNetConn(const char* name); // descriptive name
    int getNetConnError() const { return mNetConnError; }
    void netConnConnect(int netConn);
    void netConnDisconnect();
    // Gets the local address, 0 while there is none yet.
    void netConnLocalAddr(unsigned int* address);
    void netConnFailed(int error);
    void closeChannel(int channel);
    bool isChannelOpen(int channel) const;
    tCommMsgElem* allocCommMsgElem();
    void freeCommMsgElem(tCommMsgElem* elem);
    // Puts a new DirtySock channel in a free slot and connects it or listens; returns the slot, or -1.
    int openDSockChannel(const char* host, unsigned short port, bool isClient);
    bool getError(int channel) const;
    bool isChannelConnected(int channel) const;
    float getLatency(int channel) const;
    int readPacket(int channel, void* data, int size);
    int writePacket(int channel, const void* data, int size);

    /* 0x00 */ cCommChannel* mChannels[1]; // the PSP build has 4
    /* 0x04 */ MUTEX mCommMsgAllocMutex;
    /* 0x14 */ tCommMsgElem* mPool;
    /* 0x18 */ tCommMsgElem* mFree;
    /* 0x1C */ int mActiveNetConn;
    /* 0x20 */ int mNetConnState;
    /* 0x24 */ int mNetConnTimeOut;
    /* 0x28 */ int mNetConnError;
    /* 0x2C */ bool mBroadBand;
    /* 0x30 */ int mInterfaceType;

    static cCommSystem* mCommSystem;
    static int mNumNetConn;
    static NetConfigRecT mNetConns[10];
};



// The listed settings are 0x100-byte records at 0x00536790; these point at their two strings.
extern NetConfigRecT gNetConfigList[10];
extern char D_00536794[10][0x100]; // names
extern char D_005367D2[10][0x100]; // titles, in UTF-8
extern int D_004A2EBC; // how many it listed

#endif /* NETWORK_COMMSYSTEM_H */
