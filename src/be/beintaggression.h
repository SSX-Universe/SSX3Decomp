#ifndef BE_BEINTAGGRESSION_H
#define BE_BEINTAGGRESSION_H

#include "common.h"
#include "be/beintplayer.h"

// Back-end interface for how riders feel about each other. Size 0x10: unlike the PSP build, the PS2 object has
// no data of its own. Only the members decompiled so far are declared.
class cBEAggressionInterface : public cBEInterface {
public:
    cBEAggressionInterface() : cBEInterface(kNoInit) {}
    virtual void submit();
    virtual void discard();
    static cBEAggressionInterface* getThis();

    static cBEAggressionInterface* instance;
};

#endif /* BE_BEINTAGGRESSION_H */
