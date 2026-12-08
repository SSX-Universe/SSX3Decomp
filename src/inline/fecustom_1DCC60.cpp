// cFECustom's default constructor, destructor and onUpdate, emitted with the front end's vtables. In retail
// they follow _Unknown/cUILocaleInterface.
#include "common.h"
#include "fe/fecustom.h"

// The default constructor (never called).
INCLUDE_ASM("inline/fecustom_1DCC60", __9cFECustom);
#ifdef SKIP_ASM
cFECustom::cFECustom() : cUICustomInterface(0)
{
}
#endif

INCLUDE_ASM("inline/fecustom_1DCC60", _$_9cFECustom);
#ifdef SKIP_ASM
cFECustom::~cFECustom()
{
}
#endif

// Slot 2 of _vt$9cFECustom; does nothing.
INCLUDE_ASM("inline/fecustom_1DCC60", onUpdate__9cFECustom);
#ifdef SKIP_ASM
void cFECustom::onUpdate()
{
}
#endif
