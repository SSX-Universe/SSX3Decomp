#ifndef FE_FEFLOWSTATE_H
#define FE_FEFLOWSTATE_H

#include "common.h"

// Remembers one value (such as the selected menu item) per front-end state. Size 0x8.
class cFEFlowState {
public:
    void purge();
    // Unnamed (see docs/unnamed_symbols.md): reallocates the values for numStates states and zeroes them.
    void func_001A0648(char numStates);
    char getValue(char state);
    void setValue(char state, char value);

    /* 0x0 */ char mNumStates;
    /* 0x4 */ char* mpValues;
};

extern cFEFlowState gFlowState;

#endif /* FE_FEFLOWSTATE_H */
