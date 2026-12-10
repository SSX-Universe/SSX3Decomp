#ifndef TUNKNOWN2D4030_H
#define TUNKNOWN2D4030_H

#pragma interface

#include "common.h"

// An unidentified class whose only virtual is its destructor (vtable at 0x00487480, one slot). 0x34 bytes of
// members come before the vptr, as GCC 2.95 lays out a class with no polymorphic base. Nothing else is known.
// Retail has two out-of-line copies of the inline destructor: _Unknown/func_002D3FD8 and _Unknown/func_002D4030.
class tUnknown2D4030 {
public:
    /* 0x00 */ int Unknown00[13];
    /* 0x34 */ virtual ~tUnknown2D4030() {}
};

#endif /* TUNKNOWN2D4030_H */
