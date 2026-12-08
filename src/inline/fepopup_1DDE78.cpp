// Out-of-line copies of the inlines in fepopup.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/fememcard_1DDE18.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "fepopup.h"
#endif
#include "fe/fepopup.h"

// The default constructor (never called).
INCLUDE_ASM("inline/fepopup_1DDE78", __15cFEPopupConfirm);

INCLUDE_ASM("inline/fepopup_1DDE78", _$_15cFEPopupConfirm);
#ifdef SKIP_ASM
cFEPopupConfirm::~cFEPopupConfirm()
{
}
#endif

INCLUDE_ASM("inline/fepopup_1DDE78", setUsePreFE__15cFEPopupConfirmb);
