// Out-of-line copies of the inlines in ovstatereplay.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/ovstatenewrecord_221DF0.
#include "common.h"
#include "fe/ovstatereplay.h"

INCLUDE_ASM("inline/ovstatereplay_222030", _$_19cOVState_SAVEREPLAY);
#ifdef SKIP_ASM
cOVState_SAVEREPLAY::~cOVState_SAVEREPLAY()
{
}
#endif

// The default constructor (never called).
INCLUDE_ASM("inline/ovstatereplay_222030", __19cOVState_SAVEREPLAY);
#ifdef SKIP_ASM
cOVState_SAVEREPLAY::cOVState_SAVEREPLAY() : cFEMemCard(0, 0)
{
}
#endif

INCLUDE_ASM("inline/ovstatereplay_222030", _$_20cOVState_SAVEOPTIONS);
#ifdef SKIP_ASM
cOVState_SAVEOPTIONS::~cOVState_SAVEOPTIONS()
{
}
#endif

// The default constructor (never called).
INCLUDE_ASM("inline/ovstatereplay_222030", __20cOVState_SAVEOPTIONS);
#ifdef SKIP_ASM
cOVState_SAVEOPTIONS::cOVState_SAVEOPTIONS() : cFEMemCard(0, 0)
{
}
#endif
