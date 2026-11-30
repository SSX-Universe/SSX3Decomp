#ifndef BE_BESTATERACE_H
#define BE_BESTATERACE_H
#pragma interface

#include "common.h"
#include "be/be.h"

// The back end's state during a race. Only the members used by decompiled code are declared.
class cBERaceState : public cBEState {
public:
    cBERaceState() {}
    static cBEState* getState(eBE_State state);
    virtual cBEInterface* getInterface(eBE_Interface kind);
    virtual void onExit();
    virtual void onEnter();

    static cBERaceState* instance;
};

#endif /* BE_BESTATERACE_H */
