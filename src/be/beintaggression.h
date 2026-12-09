#ifndef BE_BEINTAGGRESSION_H
#define BE_BEINTAGGRESSION_H

#pragma interface
#include "common.h"
#include "be/beintplayer.h"

// Back-end interface for how riders feel about each other. Size 0x10: unlike the PSP build, the PS2 object has
// no data of its own. Only the members decompiled so far are declared.
// How hard one rider hit another (PSP names).
enum eBEAggBehaviors {
    kAGG_MILDCONTACT = 0,
    kAGG_MODCONTACT = 1,
    kAGG_HARDCONTACT = 2,
    kAGG_BERTUZZI = 3,
    kAGG_NUMBEHAVIORS = 4,
};

class cBEAggressionInterface : public cBEInterface {
public:
    void regressAggression(); // PSP name
    cBEAggressionInterface() : cBEInterface(kNoInit) {}
    virtual void submit();
    virtual void discard();
    void writeToReplayFrame(cReplayFramePtr* frame); // PSP name
    void readFromReplayFrame(cReplayFramePtr* frame); // PSP name
    static cBEAggressionInterface* getThis();
    int getAggression(int attacker, int victim);
    int getState(int attacker, int victim); // unnamed (see docs/unnamed_symbols.md)
    void applyAggression(int attacker, int victim, eBEAggBehaviors behavior);

    static cBEAggressionInterface* instance;
    static void purgeInterface();
    static void setAggressionActive(bool value);
};


// Out-of-line copies in inline/beintaggression_15C7E0 (#pragma implementation).

inline void cBEAggressionInterface::purgeInterface()
{
    operator delete(instance);
    instance = 0;
}

inline void cBEAggressionInterface::setAggressionActive(bool value)
{
    instance->bIsActive = value;
}

#endif /* BE_BEINTAGGRESSION_H */
