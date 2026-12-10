#include "common.h"
#include "visualfx/visualeffectsman.h"

INCLUDE_ASM("_Unknown/func_002EFF90", getVisualEffectsMan__Fv);
#ifdef SKIP_ASM
// Returns gVisualEffectsMan. It sits right before visualfx/visualeffectsman; no caller in retail, and neither
// the PSP map nor the July 17 linkonce names give an accessor for it.
cVisualEffectsMan* getVisualEffectsMan()
{
    return gVisualEffectsMan;
}
#endif
