#include "common.h"
#include "network/dsockchannel.h"
#include "netgameutil.h"
#include "dirtysock.h"
#include "realmem.h"
#include <stdio.h>
#include "bx/memman.h"

INCLUDE_ASM("network/dsockchannel", __13cDSockChannel);
#ifdef SKIP_ASM
cDSockChannel::cDSockChannel()
{
    mState = 0;
    mGameUtil = 0;
    mGameLink = 0;
    mLatency = 0.1f;
    mPacketError = false;
}
#endif

INCLUDE_ASM("network/dsockchannel", _$_13cDSockChannel);
#ifdef SKIP_ASM
cDSockChannel::~cDSockChannel()
{
    disconnect();
}
#endif

INCLUDE_ASM("network/dsockchannel", readPacket__13cDSockChannelPvi);
#ifdef SKIP_ASM
// Takes the next data packet (kind 5) that fits; any other kind marks a packet error.
int cDSockChannel::readPacket(void* data, int maxsize)
{
    unsigned char packet[0x104];
    if (mState == 2) {
        while (NetGameLinkRecv(mGameLink, packet, 1) > 0) {
            if (packet[2] == 5) {
                if (packet[3] != 0 && packet[3] <= maxsize) {
                    MEM_copy(data, &packet[4], packet[3]);
                    return packet[3];
                }
            } else {
                mPacketError = true;
                break;
            }
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("network/dsockchannel", writePacket__13cDSockChannelPCvi);
#ifdef SKIP_ASM
int cDSockChannel::writePacket(const void* data, int size)
{
    unsigned char packet[0x104];
    if (mState != 2) {
        return 0;
    }
    if (mError || size <= 0) {
        return 0;
    }
    packet[2] = 5;
    packet[3] = size;
    MEM_copy(&packet[4], data, size);
    if (NetGameLinkSend(mGameLink, packet, 1) > 0) {
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("network/dsockchannel", listen__13cDSockChannelPcUs);
#ifdef SKIP_ASM
void cDSockChannel::listen(char* addr, unsigned short port)
{
    disconnect();
    channelOpen();
    mGameUtil = NetGameUtilCreate();
    if (mGameUtil) {
        char address[256];
        sprintf(address, "%s:%d:%d", addr, port, port);
        NetGameUtilConnect(mGameUtil, 0x101, address);
        mState = 1;
    }
}
#endif

INCLUDE_ASM("network/dsockchannel", connect__13cDSockChannelPcUs);
#ifdef SKIP_ASM
void cDSockChannel::connect(char* addr, unsigned short port)
{
    mError = false;
    disconnect();
    channelOpen();
    mGameUtil = NetGameUtilCreate();
    if (mGameUtil) {
        char address[256];
        sprintf(address, "%s:%d:%d", addr, port, port);
        NetGameUtilConnect(mGameUtil, 0x102, address);
        mState = 1;
    }
}
#endif

INCLUDE_ASM("network/dsockchannel", disconnect__13cDSockChannel);
#ifdef SKIP_ASM
void cDSockChannel::disconnect()
{
    if (mState) {
        channelClose(); // the PSP build calls the inline cCommChannel::disconnect here
        if (mGameLink) {
            NetGameLinkDestroy(mGameLink);
            mGameLink = 0;
        }
        if (mGameUtil) {
            NetGameUtilDestroy(mGameUtil);
            mGameUtil = 0;
        }
        mState = 0;
    }
}
#endif

INCLUDE_ASM("network/dsockchannel", update__13cDSockChannel);
#ifdef SKIP_ASM
void cDSockChannel::update()
{
    switch (mState) {
    case 1:
        updateConnecting();
        break;
    case 2:
        updateConnected();
        break;
    case 0:
    case 3:
    case 4:
        break;
    }
}
#endif

INCLUDE_ASM("network/dsockchannel", updateConnecting__13cDSockChannel);
#ifdef SKIP_ASM
void cDSockChannel::updateConnecting()
{
    void* comm = NetGameUtilComplete(mGameUtil);
    if (comm) {
        mGameLink = NetGameLinkCreate(comm, 0, 0x237C);
        if (mGameLink) {
            mState = 2;
        }
    }
}
#endif

INCLUDE_ASM("network/dsockchannel", updateConnected__13cDSockChannel);
#ifdef SKIP_ASM
void cDSockChannel::updateConnected()
{
    NetGameLinkStatT* status = NetGameLinkStatus(mGameLink);
    if (status) {
        if ((int)(status->tick - status->rcvdlast) > 30000) {
            mState = 3;
            mError = true;
            return;
        }
        if (!status->isconn) {
            disconnect();
            mError = true;
            return;
        }
        float late = status->late * 0.001f;
        if (late > 1.0f) {
            late = 1.0f;
        }
        mLatency = (mLatency * 4.0f + late) * 0.2f;
    }
    if (mPacketError) {
        mState = 4;
        mError = true;
    }
}
#endif

INCLUDE_ASM("network/dsockchannel", getLatency__C13cDSockChannel);
#ifdef SKIP_ASM
float cDSockChannel::getLatency() const
{
    return mLatency;
}
#endif

INCLUDE_ASM("network/dsockchannel", RpcAlloc);
#ifdef SKIP_ASM
void* RpcAlloc(int size)
{
    return new ("RpcAlloc", 0x20000000, 0) char[size];
}
#endif

INCLUDE_ASM("network/dsockchannel", NetFree);
#ifdef SKIP_ASM
void NetFree(void* ptr)
{
    delete[] (char*)ptr;
}
#endif
