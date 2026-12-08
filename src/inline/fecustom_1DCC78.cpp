// cFECustom's destructor and onUpdate, emitted with the front end's vtables. In retail they follow
// _Unknown/func_001DCC60.
#include "common.h"
#include "fe/fecustom.h"

INCLUDE_ASM("inline/fecustom_1DCC78", _$_9cFECustom);
#ifdef SKIP_ASM
cFECustom::~cFECustom()
{
}
#endif

// Slot 2 of _vt$9cFECustom; does nothing.
INCLUDE_ASM("inline/fecustom_1DCC78", onUpdate__9cFECustom);
#ifdef SKIP_ASM
void cFECustom::onUpdate()
{
}
#endif
