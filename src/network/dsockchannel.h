#ifndef NETWORK_DSOCKCHANNEL_H
#define NETWORK_DSOCKCHANNEL_H

#pragma interface

#include "common.h"
#include "network/commchannel.h"

struct NetGameUtilRefT;
struct NetGameLinkRefT;

// A channel over DirtySock. Names from the PSP build. Size 0x20.
class cDSockChannel : public cCommChannel {
public:
    cDSockChannel();
    virtual ~cDSockChannel();
    virtual void disconnect();
    virtual bool isConnected() const;
    virtual float getLatency() const;
    virtual int getChannelType() const;
    virtual int readPacket(void* data, int maxsize);
    virtual int writePacket(const void* data, int size);
    void listen(char* addr, unsigned short port);
    void connect(char* addr, unsigned short port);
    virtual void update();
    void updateConnecting(); // PSP names
    void updateConnected();

    /* 0x0C */ int mState;
    /* 0x10 */ float mLatency;
    /* 0x14 */ bool mPacketError;
    /* 0x18 */ NetGameUtilRefT* mGameUtil;
    /* 0x1C */ NetGameLinkRefT* mGameLink;
};


// Out-of-line copies in inline/dsockchannel_267E00 (#pragma implementation).

inline bool cDSockChannel::isConnected() const
{
    return mState == 2;
}

inline int cDSockChannel::getChannelType() const
{
    return 1;
}

#endif /* NETWORK_DSOCKCHANNEL_H */
