// Out-of-line copies of the inlines in festatenetmainmenu.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_001DF638.
#include "common.h"
#include "fe/festatenetmainmenu.h"

INCLUDE_ASM("inline/festatenetmainmenu_1DF678", _$_25cFEStateNetQuickPlayPopup);
#ifdef SKIP_ASM
cFEStateNetQuickPlayPopup::~cFEStateNetQuickPlayPopup()
{
}
#endif

INCLUDE_ASM("inline/festatenetmainmenu_1DF678", onLoseTransition__25cFEStateNetQuickPlayPopup);
#ifdef SKIP_ASM
bool cFEStateNetQuickPlayPopup::onLoseTransition()
{
    return true;
}
#endif
