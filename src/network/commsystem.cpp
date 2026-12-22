#include "common.h"
#include "network/commchannel.h"
#include "network/commsystem.h"
#include "network/dsockchannel.h"
#include "bx/memman.h"
#include "netconn.h"
#include "realmem.h"

NetConfigRecT cCommSystem::mNetConns[10];

INCLUDE_ASM("network/commsystem", construct__11cCommSystem);
#ifdef SKIP_ASM
void cCommSystem::construct()
{
    mCommSystem = new ("cCommSystem", 0x20000000, 0) cCommSystem;
}
#endif

INCLUDE_ASM("network/commsystem", destroy__11cCommSystem);
#ifdef SKIP_ASM
void cCommSystem::destroy()
{
    if (mCommSystem) {
        delete mCommSystem;
        mCommSystem = 0;
    }
}
#endif

INCLUDE_ASM("network/commsystem", __11cCommSystem);
#ifdef SKIP_ASM
cCommSystem::cCommSystem()
{
    MUTEX_create(&mCommMsgAllocMutex);
    MEM_fill(mChannels, 0, sizeof(mChannels));
    mPool = reinterpret_cast<tCommMsgElem*>(new ("Comm pool", 0x20000000, 0) char[0xFC00]);
    MEM_fill(mPool, 0, 0xFC00);
    mFree = mPool;
    for (int i = 0; i < 255; i++) {
        mPool[i].link = &mPool[i + 1];
    }
    for (int j = 0; j < 1; j++) {
        mChannels[j] = 0;
    }
    mNumNetConn = 0;
    mActiveNetConn = -1;
    mNetConnTimeOut = 0;
    mNetConnError = 0;
    mBroadBand = false;
    mInterfaceType = 1;
    mNetConnState = 1;
    NetConnStartup("www.ea.com");
}
#endif

INCLUDE_ASM("network/commsystem", _$_11cCommSystem);
#ifdef SKIP_ASM
cCommSystem::~cCommSystem()
{
    MUTEX_destroy(&mCommMsgAllocMutex);
    delete[] mPool;
    mPool = 0;
    mFree = 0;
}
#endif

INCLUDE_ASM("network/commsystem", getSignature__11cCommSystem);
#ifdef SKIP_ASM
// Static: neither caller (LobbyMan::onchatmsg, challengePlayer) sets a0.
const char* cCommSystem::getSignature()
{
    return "NA_R_F004";
}
#endif

INCLUDE_RODATA("network/commsystem", D_00480300);

INCLUDE_RODATA("network/commsystem", D_00480310);

INCLUDE_RODATA("network/commsystem", D_00480320);

INCLUDE_ASM("network/commsystem", update__11cCommSystem);
#ifdef SKIP_ASM
// Runs the connection state machine (the states have no source names): 2 starts connecting, 3 waits until
// online, 4 waits for a local address and 5 updates the channel. A time-out fails the connection.
void cCommSystem::update()
{
    NetConnIdle();
    switch (mNetConnState) {
    case 0:
    case 1:
        break;
    case 2:
        if (NetConnStatus('onln', 0, 0) == 0) {
            NetConnConnect(&mNetConns[mActiveNetConn], 0);
            mNetConnState = 3;
        }
        break;
    case 3: {
        if (NetConnStatus('onln', 0, 0) && NetConnStatus('host', 0, 0)) {
            mNetConnState = 4;
            mNetConnTimeOut = 1800;
            mInterfaceType = NetConnStatus('type', 0, 0);
            if (NetConnStatus('bbnd', 0, 0) == 1) {
                mBroadBand = true;
            }
        }
        int status = NetConnStatus('conn', 0, 0);
        // A status starting with '-' is an error code.
        if ((status >> 24) == '-') {
            netConnFailed(status);
            mNetConnTimeOut = 0;
        }
        break;
    }
    case 4: {
        unsigned int address;
        netConnLocalAddr(&address);
        if (address) {
            mNetConnTimeOut = 0;
            mNetConnState = 5;
        }
        break;
    }
    case 5:
        for (int i = 0; i < 1; i++) {
            if (mChannels[i]) {
                mChannels[i]->update();
            }
        }
        break;
    case 6:
        break;
    }
    if (mNetConnTimeOut > 0) {
        if (--mNetConnTimeOut <= 0) {
            netConnFailed('time');
            mNetConnTimeOut = 0;
        }
    }
}
#endif

INCLUDE_ASM("network/commsystem", openDSockChannel__11cCommSystemPCcUsb);
#ifdef SKIP_ASM
int cCommSystem::openDSockChannel(const char* host, unsigned short port, bool isClient)
{
    for (int i = 0; i < 1; i++) {
        if (mChannels[i] == 0) {
            cDSockChannel* channel = new ("cDSockChannel", 0x20000000, 0) cDSockChannel;
            if (isClient) {
                channel->connect(const_cast<char*>(host), port);
            } else {
                channel->listen(const_cast<char*>(host), port);
            }
            mChannels[i] = channel;
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("network/commsystem", closeChannel__11cCommSystemi);
#ifdef SKIP_ASM
void cCommSystem::closeChannel(int channel)
{
    if (mChannels[channel]->isChannelOpen()) {
        mChannels[channel]->disconnect();
    }
    delete mChannels[channel];
    mChannels[channel] = 0;
}
#endif

INCLUDE_ASM("network/commsystem", isChannelOpen__C11cCommSystemi);
#ifdef SKIP_ASM
bool cCommSystem::isChannelOpen(int channel) const
{
    return mChannels[channel] != 0;
}
#endif

INCLUDE_ASM("network/commsystem", isChannelConnected__C11cCommSystemi);
#ifdef SKIP_ASM
bool cCommSystem::isChannelConnected(int channel) const
{
    return mChannels[channel]->isConnected();
}
#endif

INCLUDE_ASM("network/commsystem", getLatency__C11cCommSystemi);
#ifdef SKIP_ASM
float cCommSystem::getLatency(int channel) const
{
    return mChannels[channel]->getLatency();
}
#endif

INCLUDE_ASM("network/commsystem", readPacket__11cCommSystemiPvi);
#ifdef SKIP_ASM
int cCommSystem::readPacket(int channel, void* data, int maxsize)
{
    return mChannels[channel]->readPacket(data, maxsize);
}
#endif

INCLUDE_ASM("network/commsystem", writePacket__11cCommSystemiPCvi);
#ifdef SKIP_ASM
int cCommSystem::writePacket(int channel, const void* data, int size)
{
    return mChannels[channel]->writePacket(data, size);
}
#endif

INCLUDE_ASM("network/commsystem", getError__C11cCommSystemi);
#ifdef SKIP_ASM
bool cCommSystem::getError(int channel) const
{
    if (getNetConnError()) {
        return true;
    }
    return mChannels[channel]->getError();
}
#endif

INCLUDE_ASM("network/commsystem", allocCommMsgElem__11cCommSystem);
#ifdef SKIP_ASM
tCommMsgElem* cCommSystem::allocCommMsgElem()
{
    MUTEX_lock(&mCommMsgAllocMutex);
    tCommMsgElem* elem = mFree;
    mFree = elem->link;
    MUTEX_unlock(&mCommMsgAllocMutex);
    elem->link = 0;
    return elem;
}
#endif

INCLUDE_ASM("network/commsystem", freeCommMsgElem__11cCommSystemP12tCommMsgElem);
#ifdef SKIP_ASM
void cCommSystem::freeCommMsgElem(tCommMsgElem* elem)
{
    MUTEX_lock(&mCommMsgAllocMutex);
    elem->link = mFree;
    elem->mSize = 0;
    elem->mOffset = 0;
    mFree = elem;
    MUTEX_unlock(&mCommMsgAllocMutex);
}
#endif

INCLUDE_ASM("network/commsystem", queryNetConn__11cCommSystemPCc);
#ifdef SKIP_ASM
bool cCommSystem::queryNetConn(const char* name)
{
    mNumNetConn = NetConnQuery(name, gNetConfigList, 10);
    return true;
}
#endif

INCLUDE_ASM("network/commsystem", netConnConnect__11cCommSystemi);
#ifdef SKIP_ASM
// Drops any current connection and records the new one as connecting. Unlike the PSP build, this doesn't
// start the connection itself.
void cCommSystem::netConnConnect(int netConn)
{
    netConnDisconnect();
    mActiveNetConn = netConn;
    mInterfaceType = 1;
    mNetConnTimeOut = 9000;
    mNetConnState = 2;
    mBroadBand = false;
}
#endif

INCLUDE_ASM("network/commsystem", netConnDisconnect__11cCommSystem);
#ifdef SKIP_ASM
void cCommSystem::netConnDisconnect()
{
    if (mActiveNetConn >= 0) {
        mActiveNetConn = -1;
        NetConnDisconnect();
    }
    mNetConnState = 1;
    mNetConnTimeOut = 0;
    mNetConnError = 0;
}
#endif

INCLUDE_ASM("network/commsystem", netConnFailed__11cCommSystemi);
#ifdef SKIP_ASM
// Drops the connection and records why.
void cCommSystem::netConnFailed(int ErrorCode)
{
    if (mActiveNetConn >= 0) {
        mActiveNetConn = -1;
        NetConnDisconnect();
    }
    mNetConnState = 6;
    mNetConnTimeOut = 0;
    mNetConnError = ErrorCode;
}
#endif

INCLUDE_ASM("network/commsystem", netConnLocalAddr__11cCommSystemPUi);
#ifdef SKIP_ASM
void cCommSystem::netConnLocalAddr(unsigned int* addr)
{
    *addr = 0;
    unsigned int localAddr = NetConnStatus(0x61646472, 0, 0); // 'addr'
    if (localAddr & 0xFFFFFF00) { // the last byte alone is not a real address yet
        *addr = localAddr;
    }
}
#endif

INCLUDE_RODATA("network/commsystem", D_00480350);

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
cCommSystem* cCommSystem::mCommSystem = 0;
int cCommSystem::mNumNetConn = 0;
#endif
