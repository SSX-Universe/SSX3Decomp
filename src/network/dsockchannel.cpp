#include "common.h"
#include "network/dsockchannel.h"
#include "netgameutil.h"
#include <stdio.h>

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

INCLUDE_ASM("network/dsockchannel", func_00256730);

INCLUDE_ASM("network/dsockchannel", func_002567E0);

INCLUDE_ASM("network/dsockchannel", listen__13cDSockChannelPcUs);
#ifdef SKIP_ASM
void cDSockChannel::listen(char* host, unsigned short port)
{
    disconnect();
    channelOpen();
    mGameUtil = NetGameUtilCreate();
    if (mGameUtil) {
        char address[256];
        sprintf(address, "%s:%d:%d", host, port, port);
        NetGameUtilConnect(mGameUtil, 0x101, address);
        mState = 1;
    }
}
#endif

INCLUDE_ASM("network/dsockchannel", connect__13cDSockChannelPcUs);
#ifdef SKIP_ASM
void cDSockChannel::connect(char* host, unsigned short port)
{
    mError = false;
    disconnect();
    channelOpen();
    mGameUtil = NetGameUtilCreate();
    if (mGameUtil) {
        char address[256];
        sprintf(address, "%s:%d:%d", host, port, port);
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

