#include "visualfx/crowdrender2d.h"
#include <common.h>
#include "bx/memman.h"
#include "bx/appman.h"

// The functions in this file have no PSP counterpart, so they keep func_ names (DevvyDont calls them
// cCrowdRender2D/cCrowdAnim2D methods; see docs/unnamed_symbols.md). They take the object as a plain pointer
// until the class is known.

void func_002DB748();
int func_002DB890(int* object);
void* func_002DB9C8(void* memory, void* data);

INCLUDE_ASM("visualfx/crowdrender2d", func_002DB6D8__FPv);
#ifdef SKIP_ASM
void* func_002DB6D8(void* object)
{
    func_002DB748();
    return object;
}
#endif

INCLUDE_ASM("visualfx/crowdrender2d", func_002DB700__FPvi);
#ifdef SKIP_ASM
void func_002DB700(void* object, int flags)
{
    func_002DB890(static_cast<int*>(object));
    if ((flags & 1) != 0) {
        operator delete(object);
    }
}
#endif

INCLUDE_ASM("visualfx/crowdrender2d", func_002DB748__Fv);

INCLUDE_ASM("visualfx/crowdrender2d", func_002DB890__FPi);

INCLUDE_ASM("visualfx/crowdrender2d", func_002DB980__FPv);
#ifdef SKIP_ASM
// Allocates a 0x20-byte object and constructs it from data. The class is not known yet, so the new expression
// is written as its operator new call followed by the constructor, func_002DB9C8.
void* func_002DB980(void* data)
{
    void* memory = operator new(0x20, D_004875D8, 0x20000000, 0);
    return func_002DB9C8(memory, data);
}
#endif

INCLUDE_ASM("visualfx/crowdrender2d", func_002DB9C8__FPvT0);
#ifdef SKIP_ASM
// Constructs the 0x20-byte crowd animation object in memory (see tUnknownCrowdAnim2D).
void* func_002DB9C8(void* memory, void* data)
{
    tUnknownCrowdAnim2D* anim = static_cast<tUnknownCrowdAnim2D*>(memory);
    anim->Data = data;
    anim->Unknown08 = 4;
    anim->Unknown04 = 0;
    anim->Unknown0C = 0;
    anim->Unknown10 = D_00445DD0[0];
    anim->Unknown00 = 0;
    anim->Unknown18 = TheAppMan->Tick;
    anim->Unknown14 = 3;
    return memory;
}
#endif

INCLUDE_RODATA("visualfx/crowdrender2d", D_004875C0);

INCLUDE_RODATA("visualfx/crowdrender2d", D_004875D8);

INCLUDE_ASM("visualfx/crowdrender2d", func_002DBA08__FPviiP13eAnimPlayType);
#ifdef SKIP_ASM
// The next frame of a crowd animation. The two ping-pong types turn into each other at either end.
// object is the cCrowdAnim2D; it isn't used.
int func_002DBA08(void* object, int frame, int numFrames, eAnimPlayType* playType)
{
    switch (*playType) {
    case kAT_Fwd:
        frame++;
        if (frame >= numFrames) {
            frame = numFrames - 1;
        }
        break;
    case kAT_Bck:
        frame--;
        if (frame < 0) {
            frame = 0;
        }
        break;
    case kAT_CycF:
        if (numFrames != 1) {
            frame++;
            if (frame >= numFrames) {
                frame = numFrames - 2;
                *playType = kAT_CycB;
            }
        }
        break;
    case kAT_CycB:
        if (numFrames != 1) {
            frame--;
            if (frame < 0) {
                frame = 1;
                *playType = kAT_CycF;
            }
        }
        break;
    case kAT_CycLoop:
        if (numFrames != 1) {
            frame++;
            if (frame >= numFrames) {
                frame = 0;
            }
        }
        break;
    }
    return frame;
}
#endif

INCLUDE_ASM("visualfx/crowdrender2d", cCrowdAnim2D_update);

