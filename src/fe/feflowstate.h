#ifndef FE_FEFLOWSTATE_H
#define FE_FEFLOWSTATE_H

#include "common.h"

// Remembers one value (such as the selected menu item) per front-end state. Size 0x8.
class cFEFlowState {
public:
    cFEFlowState() : mNumStates(0), mpValues(0) {}
    ~cFEFlowState() { purge(); }
    void purge();
    // Unnamed (see docs/unnamed_symbols.md): reallocates the values for numStates states and zeroes them.
    void setNumStates(char numStates);
    char getValue(char state);
    void setValue(char state, char value);

    /* 0x0 */ char mNumStates;
    /* 0x4 */ char* mpValues;
};

extern cFEFlowState gFlowState;

#endif /* FE_FEFLOWSTATE_H */
