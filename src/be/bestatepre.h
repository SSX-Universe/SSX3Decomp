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
    virtual cBEInterface* getInterface(eBE_Interface interfaceType);
    virtual void onExit();
    virtual void onEnter();
    // Deletes the state object (PSP name; emitted by #pragma implementation).
    virtual void purgeState()
    {
        delete instance;
        instance = 0;
    }

    static cBEPreRaceState* instance;
};

#endif /* BE_BESTATEPRE_H */
