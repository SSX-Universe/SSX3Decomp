#ifndef VISUALFX_OPAQUEVIRTUAL_H
#define VISUALFX_OPAQUEVIRTUAL_H

#pragma interface

#include "common.h"

// A class whose only virtual is its destructor (the real name isn't known; vtable at 0x00487480, one slot). 0x34
// bytes of members come before the vptr, as GCC 2.95 lays out a class with no polymorphic base. Nothing else is known.
// Retail has two out-of-line copies of the inline destructor: inline/menu_2D39F8 and visualfx/opaquevirtual.
class cOpaqueVirtual {
public:
    /* 0x00 */ int Unknown00[13];
    /* 0x34 */ virtual ~cOpaqueVirtual() {}
};

#endif /* VISUALFX_OPAQUEVIRTUAL_H */
