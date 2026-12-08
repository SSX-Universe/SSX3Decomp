// Out-of-line copies of the inlines in festatenetmainmenu.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_001DF5C8.
#include "common.h"
#include "fe/festatenetmainmenu.h"

INCLUDE_ASM("inline/festatenetmainmenu_1DF608", _$_22cFEStateOnlineMainMenu);
#ifdef SKIP_ASM
cFEStateOnlineMainMenu::~cFEStateOnlineMainMenu()
{
}
#endif

INCLUDE_ASM("inline/festatenetmainmenu_1DF608", onLoseTransition__23cFEStateOnlineAgreement);
#ifdef SKIP_ASM
bool cFEStateOnlineAgreement::onLoseTransition() {
    return true;
}
#endif
