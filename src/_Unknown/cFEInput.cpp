#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "feinput.h"
#endif
#include "fe/feinput.h"

// Out-of-line copies of the inlines in fe/feinput.h: cFEInput's constructor, destructor and key getters (#pragma implementation).
INCLUDE_ASM("_Unknown/cFEInput", __8cFEInput);

INCLUDE_ASM("_Unknown/cFEInput", _$_8cFEInput);

INCLUDE_ASM("_Unknown/cFEInput", getKeyReady__C8cFEInput);

INCLUDE_ASM("_Unknown/cFEInput", getVKey__C8cFEInput);

INCLUDE_ASM("_Unknown/cFEInput", getAsciiKey__C8cFEInput);
