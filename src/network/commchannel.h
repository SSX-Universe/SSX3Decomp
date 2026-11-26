#ifndef NETWORK_COMMCHANNEL_H
#define NETWORK_COMMCHANNEL_H

#include "common.h"

// A network channel. The vtable pointer follows the two flags (bool is 4 bytes on PS2). The seven slots
// after the destructor in the retail vtable (0x00481320) follow the PSP build's declaration order, and
// their default bodies fit it. The PSP debug names don't give the packet methods' parameters, so those two
// aren't declared.
class cCommChannel {
public:
    cCommChannel();
    virtual ~cCommChannel();
    virtual void disconnect();
    virtual void update();
    virtual bool isConnected();
    virtual float getLatency();
    virtual int getChannelType();
    void channelOpen();
    bool getError() const { return mError; }

    /* 0x0 */ bool mChannelOpen;
    /* 0x4 */ bool mError;
    // vtable pointer at 0x8
};

#endif /* NETWORK_COMMCHANNEL_H */
