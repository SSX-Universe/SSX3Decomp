#ifndef NETWORK_COMMCHANNEL_H
#define NETWORK_COMMCHANNEL_H
#pragma interface

#include "common.h"

// A network channel. The vtable pointer follows the two flags (bool is 4 bytes on PS2). The seven slots
// after the destructor in the retail vtable (0x00481320) follow the PSP build's declaration order, and
// their default bodies fit it. readPacket's and writePacket's parameters follow cCommSystem's, which forward
// to them.
class cCommChannel {
public:
    cCommChannel();
    virtual ~cCommChannel();
    virtual void disconnect();
    virtual void update();
    virtual bool isConnected() const;
    virtual float getLatency() const;
    virtual int getChannelType() const;
    virtual int readPacket(void* data, int maxsize);
    virtual int writePacket(const void* data, int size);
    void channelOpen();
    void channelClose();
    bool isChannelOpen() const { return mChannelOpen; } // PSP names and order
    void setError() { mError = true; }
    bool getError() const { return mError; }

    /* 0x0 */ bool mChannelOpen;
    /* 0x4 */ bool mError;
    // vtable pointer at 0x8
};


// Out-of-line copies in inline/commchannel_267D88 (#pragma implementation).

inline void cCommChannel::disconnect()
{
    channelClose();
}

inline void cCommChannel::update() {}

inline bool cCommChannel::isConnected() const
{
    return false;
}

inline float cCommChannel::getLatency() const
{
    return 1.0f / 60.0f;
}

// The base channel's type is 0.
inline int cCommChannel::getChannelType() const
{
    return 0;
}

// The base channel has nothing to read.
inline int cCommChannel::readPacket(void* data, int maxsize)
{
    return 0;
}

// The base channel can't send.
inline int cCommChannel::writePacket(const void* data, int size)
{
    return 0;
}

#endif /* NETWORK_COMMCHANNEL_H */
