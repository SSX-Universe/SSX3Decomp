#include "common.h"
#include "ai/motion/staticmotion.h"

INCLUDE_ASM("ai/motion/staticmotion", step__13cStaticMotion);
#ifdef SKIP_ASM
void cStaticMotion::step()
{
    updateOrientationImplicit();
}
#endif

INCLUDE_ASM("ai/motion/staticmotion", resolve__13cStaticMotion);
#ifdef SKIP_ASM
void cStaticMotion::resolve()
{
}
#endif

