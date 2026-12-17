#ifndef BE_BESTATEPOST_H
#define BE_BESTATEPOST_H
#pragma interface

#include "common.h"
#include "be/be.h"

// The back end's state after a race. Only what decompiled code uses is declared.
class cBEPostRaceState : public cBEState {
public:
    cBEPostRaceState() {}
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

    static cBEPostRaceState* instance;
};

#endif /* BE_BESTATEPOST_H */
