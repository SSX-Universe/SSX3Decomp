// Out-of-line copies of the inlines in festateoptions.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_001DE0F0.
#include "common.h"
#include "fe/festateoptions.h"

INCLUDE_ASM("inline/festateoptions_1DE128", _$_23cFEStateOptionsSaveLoad);
#ifdef SKIP_ASM
cFEStateOptionsSaveLoad::~cFEStateOptionsSaveLoad()
{
}
#endif

INCLUDE_ASM("inline/festateoptions_1DE128", _$_27cFEStateOptionsDeviceSelect);
#ifdef SKIP_ASM
cFEStateOptionsDeviceSelect::~cFEStateOptionsDeviceSelect()
{
}
#endif
