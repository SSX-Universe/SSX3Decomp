#include "common.h"
#include "ai/motion/staticmotion.h"

INCLUDE_ASM("ai/motion/staticmotion", step__13cStaticMotion);
#ifdef SKIP_ASM
void cStaticMotion::step()
{
    updateOrientationImplicit();
}
#endif

