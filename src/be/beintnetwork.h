#ifndef BE_BEINTNETWORK_H
#define BE_BEINTNETWORK_H

#include "common.h"
#include "be/beintplayer.h"
#include "be/belibrary.h"

// Only the members used by decompiled code are declared.
class cBENetworkInterface : public cBEInterface {
public:
    virtual void submit();
    virtual void discard();
    cBENetworkInterface() : cBEInterface(kNoInit) {}
    static cBENetworkInterface* getThis();

    static cBENetworkInterface* instance;
    static tBENetworkDB networkOpt; // the settings being edited
    bool getIsNetworkGame() const { return networkOpt.bIsNetworkGame; }
    bool getIsRankedGame() const { return networkOpt.bIsRankedGame; }
    bool getIsHost() const { return networkOpt.bIsHost; }
    int getSyncDataSize() const;
    void copyProfile(int source, int destination);
    void postInitBE();
    // Unnamed; see docs/unnamed_symbols.md.
    void func_0014EB08();
};

#endif /* BE_BEINTNETWORK_H */
