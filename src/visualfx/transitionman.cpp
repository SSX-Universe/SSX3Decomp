#include "common.h"
#include "visualfx/transitionman.h"

INCLUDE_ASM("visualfx/transitionman", __14cTransitionManii);

INCLUDE_ASM("visualfx/transitionman", func_002E42D0);

INCLUDE_ASM("visualfx/transitionman", func_002E4370);

INCLUDE_ASM("visualfx/transitionman", func_002E44C8);

INCLUDE_ASM("visualfx/transitionman", func_002E44F0);

INCLUDE_ASM("visualfx/transitionman", func_002E4540);

INCLUDE_ASM("visualfx/transitionman", EndTransition__14cTransitionMan);

INCLUDE_ASM("visualfx/transitionman", func_002E4638);

INCLUDE_ASM("visualfx/transitionman", GetTransitionTimeLeft__14cTransitionMan);
#ifdef SKIP_ASM
// Seconds until the playing transition ends, 0 if none is playing.
float cTransitionMan::GetTransitionTimeLeft()
{
    if (!mbPlayingTransition) {
        return 0.0f;
    }
    float timeLeft = mfInTime + mfHoldTime + mfOutTime - mfCurrentTime;
    if (timeLeft < 0.0f) {
        return 0.0f;
    }
    return timeLeft;
}
#endif

INCLUDE_ASM("visualfx/transitionman", func_002E46C8);

INCLUDE_ASM("visualfx/transitionman", func_002E47E8);

INCLUDE_ASM("visualfx/transitionman", func_002E4B98);

INCLUDE_ASM("visualfx/transitionman", func_002E4C60);

INCLUDE_ASM("visualfx/transitionman", func_002E4C90);

INCLUDE_ASM("visualfx/transitionman", InitializeBuffers__14cTransitionObj);
#ifdef SKIP_ASM
void cTransitionObj::InitializeBuffers()
{
    for (int i = 0; i < 4; i++) {
        mbBufferUsed[i] = false;
    }
}
#endif

INCLUDE_RODATA("visualfx/transitionman", D_00488100);

INCLUDE_RODATA("visualfx/transitionman", D_00488158);

