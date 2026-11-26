#ifndef BE_BEINTNETWORK_H
#define BE_BEINTNETWORK_H

#include "common.h"
#include "be/beintplayer.h"

// Only the members used by decompiled code are declared.
class cBENetworkInterface : public cBEInterface {
public:
    virtual void submit();
    virtual void discard();
    cBENetworkInterface() : cBEInterface(kNoInit) {}
    static cBENetworkInterface* getThis();

    static cBENetworkInterface* instance;
    int getSyncDataSize() const;
    void copyProfile(int source, int destination);
};

#endif /* BE_BEINTNETWORK_H */
