#ifndef BE_BESTATERACE_H
#define BE_BESTATERACE_H

#include "common.h"
#include "be/be.h"

// The back end's state during a race. Only the members used by decompiled code are declared.
class cBERaceState : public cBEState {
public:
    cBERaceState();
    virtual cBEInterface* getInterface(eBE_Interface kind);
};

#endif /* BE_BESTATERACE_H */
