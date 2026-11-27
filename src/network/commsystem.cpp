#include "common.h"
#include "network/commchannel.h"
#include "network/commsystem.h"
#include "network/dsockchannel.h"
#include "bx/memman.h"
#include "netconn.h"
#include "realmem.h"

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
    func_003F3B18("www.ea.com");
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

INCLUDE_ASM("network/commsystem", cCommSystem_getSignature);

INCLUDE_ASM("network/commsystem", update__11cCommSystem);

INCLUDE_ASM("network/commsystem", openDSockChannel__11cCommSystemPCcUsbi);
#ifdef SKIP_ASM
int cCommSystem::openDSockChannel(const char* host, unsigned short port, bool isClient, int unused)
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

INCLUDE_ASM("network/commsystem", func_00255D38);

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
int cCommSystem::readPacket(int channel, void* data, int size)
{
    return mChannels[channel]->readPacket(data, size);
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

INCLUDE_ASM("network/commsystem", func_00255E68);

INCLUDE_ASM("network/commsystem", func_00255EC0);

INCLUDE_ASM("network/commsystem", func_00255F20);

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
void cCommSystem::netConnFailed(int error)
{
    if (mActiveNetConn >= 0) {
        mActiveNetConn = -1;
        NetConnDisconnect();
    }
    mNetConnState = 6;
    mNetConnTimeOut = 0;
    mNetConnError = error;
}
#endif

