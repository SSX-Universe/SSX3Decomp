// Out-of-line copies of the inlines in uianimation.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_003A3F48.
#include "common.h"
#include "ui/uianimation.h"

INCLUDE_ASM("inline/uianimation_3A4778", __12cUIAnimation);
#ifdef SKIP_ASM
cUIAnimation::cUIAnimation()
{
}
#endif

INCLUDE_ASM("inline/uianimation_3A4778", getHashName__C12cUIAnimation);
#ifdef SKIP_ASM
unsigned int cUIAnimation::getHashName() const
{
    return mpAnimHeader->mHashID;
}
#endif

INCLUDE_ASM("inline/uianimation_3A4778", setFrameNumber__12cUIAnimations);
