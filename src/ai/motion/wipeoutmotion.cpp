#include "common.h"
#include "ai/motion/wipeoutmotion.h"

INCLUDE_ASM("ai/motion/wipeoutmotion", gainFocus__14cWipeoutMotion12eMotionState);

INCLUDE_ASM("ai/motion/wipeoutmotion", func_00136D40);

INCLUDE_ASM("ai/motion/wipeoutmotion", func_00136DE0);

INCLUDE_ASM("ai/motion/wipeoutmotion", step__14cWipeoutMotion);
#ifdef SKIP_ASM
void cWipeoutMotion::step()
{
    func_00136F30();
    if (WipeoutMotionState == 0) {
        stepGroundMotion();
    } else {
        stepAirMotion();
    }
}
#endif

INCLUDE_ASM("ai/motion/wipeoutmotion", resolve__14cWipeoutMotion);
#ifdef SKIP_ASM
void cWipeoutMotion::resolve()
{
    func_00137138();
    if (WipeoutMotionState == 0) {
        resolveGroundMotion();
    } else {
        resolveAirMotion();
    }
}
#endif

INCLUDE_ASM("ai/motion/wipeoutmotion", loseFocus__14cWipeoutMotion12eMotionState);
#ifdef SKIP_ASM
void cWipeoutMotion::loseFocus(eMotionState next)
{
}
#endif

INCLUDE_ASM("ai/motion/wipeoutmotion", func_00136F30__14cWipeoutMotion);

INCLUDE_ASM("ai/motion/wipeoutmotion", func_00137138__14cWipeoutMotion);

INCLUDE_ASM("ai/motion/wipeoutmotion", func_00137550);

INCLUDE_ASM("ai/motion/wipeoutmotion", stepAirMotion__14cWipeoutMotion);

INCLUDE_ASM("ai/motion/wipeoutmotion", resolveAirMotion__14cWipeoutMotion);

INCLUDE_ASM("ai/motion/wipeoutmotion", stepGroundMotion__14cWipeoutMotion);

INCLUDE_ASM("ai/motion/wipeoutmotion", resolveGroundMotion__14cWipeoutMotion);

INCLUDE_ASM("ai/motion/wipeoutmotion", func_00138960);

