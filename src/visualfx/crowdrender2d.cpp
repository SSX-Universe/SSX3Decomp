#include "visualfx/crowdrender2d.h"
#include <common.h>

// The functions in this file have no PSP counterpart, so they keep func_ names (DevvyDont calls them
// cCrowdRender2D/cCrowdAnim2D methods; see docs/unnamed_symbols.md). They take the object as a plain pointer
// until the class is known.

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
#ifdef SKIP_ASM
// Partial: not decompiled yet (the body is a placeholder).
void func_002DB748()
{
}
#endif

INCLUDE_ASM("visualfx/crowdrender2d", func_002DB890__FPi);
#ifdef SKIP_ASM
// Partial: not decompiled yet (the body is a placeholder).
int func_002DB890(int* object)
{
    return *object;
}
#endif

INCLUDE_ASM("visualfx/crowdrender2d", func_002DB980__FPv);
#ifdef SKIP_ASM
void* cMemMan_alloc(int size, const char* tag, unsigned int flags, int align);

// Partial: allocates a 0x20-byte object and constructs it from data.
void* func_002DB980(void* data)
{
    void* memory = cMemMan_alloc(0x20, D_004875D8, 0x20000000, 0);
    return func_002DB9C8(memory, data);
}
#endif

INCLUDE_ASM("visualfx/crowdrender2d", func_002DB9C8__FPvT0);
#ifdef SKIP_ASM
// Partial: not decompiled yet (the body is a placeholder).
void* func_002DB9C8(void* memory, void* data)
{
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

