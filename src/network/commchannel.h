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
    virtual int readPacket(void* data, int size);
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

#endif /* NETWORK_COMMCHANNEL_H */
