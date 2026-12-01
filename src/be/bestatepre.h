#ifndef BE_BESTATEPRE_H
#define BE_BESTATEPRE_H
#pragma interface

#include "common.h"
#include "be/be.h"

// The back end's state before a race.
class cBEPreRaceState : public cBEState {
public:
    cBEPreRaceState() {}
    static cBEState* getState(eBE_State state);
    virtual cBEInterface* getInterface(eBE_Interface kind);
    virtual void onExit();
    virtual void onEnter();

    static cBEPreRaceState* instance;
};

#endif /* BE_BESTATEPRE_H */
