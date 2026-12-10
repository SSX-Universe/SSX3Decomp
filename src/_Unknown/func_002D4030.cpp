#include "common.h"

// An unidentified class whose only virtual is its destructor (vtable at 0x00487480, one slot). 0x34 bytes of
// members come before the vptr, as GCC 2.95 lays out a class with no polymorphic base. Nothing else is known.
#ifdef SKIP_ASM
class tUnknown2D4030 {
public:
    /* 0x00 */ int Unknown00[13];
    /* 0x34 */ virtual ~tUnknown2D4030();
};
#endif

INCLUDE_ASM("_Unknown/func_002D4030", _$_14tUnknown2D4030);
#ifdef SKIP_ASM
tUnknown2D4030::~tUnknown2D4030()
{
}
#endif
