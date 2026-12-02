#include "common.h"
#include "fe/ovstatereplay.h"

INCLUDE_ASM("_Unknown/func_001FDBF0", __19cOVState_SAVEREPLAYP9cUIEngine12tOVStateEnum);
#ifdef SKIP_ASM
cOVState_SAVEREPLAY::cOVState_SAVEREPLAY(cUIEngine* engine, tOVStateEnum state)
    : cFEMemCard(engine, 1, state)
{
    mIsHidden = false;
}
#endif
