#ifndef NETWORK_COMMCHANNEL_H
#define NETWORK_COMMCHANNEL_H

#include "common.h"

// A network channel. The vtable pointer follows the two flags (bool is 4 bytes on PS2). Only the virtual
// destructor is declared; which of the PSP build's methods are virtual is not confirmed yet.
class cCommChannel {
public:
    cCommChannel();
    virtual ~cCommChannel();
    void channelOpen();
    bool getError() const { return mError; }

    /* 0x0 */ bool mChannelOpen;
    /* 0x4 */ bool mError;
    // vtable pointer at 0x8
};

#endif /* NETWORK_COMMCHANNEL_H */
