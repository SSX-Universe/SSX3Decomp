#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "ovstates.h"
#endif
#include "fe/ovstates.h"

// Out-of-line copies of the inlines in fe/ovstates.h (#pragma implementation).
INCLUDE_ASM("_Unknown/cOVState", __8cOVStateP9cUIEngine12tOVStateEnum);

// An inline destructor (fe/ovstates.h); this is its out-of-line copy.
INCLUDE_ASM("_Unknown/cOVState", _$_8cOVState);

INCLUDE_ASM("_Unknown/cOVState", allowPauseMenu__8cOVState);
#ifdef SKIP_ASM
bool cOVState::allowPauseMenu()
{
    return mAllowPauseMenu;
}
#endif
