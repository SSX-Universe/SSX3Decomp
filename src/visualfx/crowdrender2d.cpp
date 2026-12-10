#include "visualfx/crowdrender2d.h"
#include <common.h>
#include "bx/memman.h"
#include "bx/appman.h"
#include "filesys.h"
#include "realmem.h"
#include "render/graphicsman.h"

// The functions in this file have no PSP counterpart, so they keep func_ names (DevvyDont calls them
// cCrowdRender2D/cCrowdAnim2D methods; see docs/unnamed_symbols.md). They take the object as a plain pointer
// until the class is known.

// The one texture set: 16 shape names, the located shapes (zero) and texture IDs (-1) filled in by loadCrowdTextures.
tUnknownCrowdTexSet D_00445D38[1] = {{0, 16, {"an00", "an01", "an02", "an03", "an04", "an05", "an06", "an07", "an08", "an09", "an10", "an11", "an12", "an13", "an14", "an15"}, {0}, {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1}}};
// One step of a crowd animation's state change (no source name).
struct tUnknownCrowdAnimStep {
    int Set;      // the texture set to change to
    int PlayType; // how to play it
    int When;     // 0: at the first frame, 1: at the last frame, 2: at once
};
tUnknownCrowdAnimStep gCrowdAnimSteps[1] = {{0, 4, 3}}; // the next 4 bytes are alignment padding
int gCrowdStateFirstStep[4] = {0}; // each state's first step

INCLUDE_ASM("visualfx/crowdrender2d", func_002DB6D8__FPv);
#ifdef SKIP_ASM
void* func_002DB6D8(void* object)
{
    loadCrowdTextures(static_cast<tUnknownCrowdRender2D*>(object));
    return object;
}
#endif

INCLUDE_ASM("visualfx/crowdrender2d", func_002DB700__FPvi);
#ifdef SKIP_ASM
void func_002DB700(void* object, int flags)
{
    purgeCrowdTextures(static_cast<tUnknownCrowdRender2D*>(object));
    if ((flags & 1) != 0) {
        operator delete(object);
    }
}
#endif

INCLUDE_ASM("visualfx/crowdrender2d", loadCrowdTextures__FP21tUnknownCrowdRender2D);
#ifdef SKIP_ASM
// Loads the shape file and adds a texture for every shape of every set.
void loadCrowdTextures(tUnknownCrowdRender2D* crowd)
{
    crowd->Unknown00 = FILE_load(D_004875C0, 0x5000000);
    for (int i = 0; i < 1; i++) {
        for (int j = 0; j < D_00445D38[i].Unknown04; j++) {
            D_00445D38[i].Unknown58[j] = SHAPE_locate(crowd->Unknown00, D_00445D38[i].Unknown08[j]);
            D_00445D38[i].Unknown98[j] = GrMan->AddTexture(
                D_00445D38[i].Unknown58[j], D_00445D38[i].Unknown08[j], GM_TEXTYPE_DYNAMIC, false, -1);
        }
    }
    SHAPE* shape = D_00445D38[0].Unknown58[0];
    crowd->Unknown04 = shape->width;
    crowd->Unknown08 = shape->height;
    crowd->Unknown0C = *reinterpret_cast<unsigned char*>(shape);
}
#endif

INCLUDE_ASM("visualfx/crowdrender2d", purgeCrowdTextures__FP21tUnknownCrowdRender2D);
#ifdef SKIP_ASM
void purgeCrowdTextures(tUnknownCrowdRender2D* crowd)
{
    for (int i = 0; i < 1; i++) {
        for (int j = 0; j < D_00445D38[i].Unknown04; j++) {
            GrMan->RemoveTexture(D_00445D38[i].Unknown98[j]);
        }
    }
    MEM_free(crowd->Unknown00);
}
#endif

INCLUDE_ASM("visualfx/crowdrender2d", newCrowdAnim__FPv);
#ifdef SKIP_ASM
// Allocates a 0x20-byte object and constructs it from data. The class is not known yet, so the new expression
// is written as its operator new call followed by the constructor, initCrowdAnim.
void* newCrowdAnim(void* data)
{
    void* memory = operator new(0x20, D_004875D8, 0x20000000, 0);
    return initCrowdAnim(memory, data);
}
#endif

INCLUDE_ASM("visualfx/crowdrender2d", initCrowdAnim__FPvT0);
#ifdef SKIP_ASM
// Constructs the 0x20-byte crowd animation object in memory (see tUnknownCrowdAnim2D).
void* initCrowdAnim(void* memory, void* data)
{
    tUnknownCrowdAnim2D* anim = static_cast<tUnknownCrowdAnim2D*>(memory);
    anim->Data = data;
    anim->Unknown08 = 4;
    anim->Unknown04 = 0;
    anim->Unknown0C = 0;
    anim->Unknown10 = D_00445D38[0].Unknown98[0];
    anim->Unknown00 = 0;
    anim->Unknown18 = cAppMan::TheAppMan->Tick;
    anim->Unknown14 = 3;
    return memory;
}
#endif

INCLUDE_RODATA("visualfx/crowdrender2d", D_004875C0);

INCLUDE_RODATA("visualfx/crowdrender2d", D_004875D8);

INCLUDE_ASM("visualfx/crowdrender2d", nextAnimFrame__FPviiP13eAnimPlayType);
#ifdef SKIP_ASM
// The next frame of a crowd animation. The two ping-pong types turn into each other at either end.
// object is the cCrowdAnim2D; it isn't used.
int nextAnimFrame(void* object, int frame, int numFrames, eAnimPlayType* playType)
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

INCLUDE_ASM("visualfx/crowdrender2d", updateCrowdAnim__FPv);
#ifdef SKIP_ASM
// Advances a crowd animation: after its interval, steps the frame, changing to the state's texture set when
// the step allows it.
void updateCrowdAnim(void* object)
{
    tUnknownCrowdAnim2D* anim = static_cast<tUnknownCrowdAnim2D*>(object);
    int tick = cAppMan::TheAppMan->Tick;
    if (tick - anim->Unknown18 < anim->Unknown14) {
        return;
    }
    anim->Unknown18 = tick;
    tUnknownCrowdAnimStep* row = &gCrowdAnimSteps[gCrowdStateFirstStep[anim->Unknown00]];
    // Retail adds the offset first, as integer arithmetic does.
    tUnknownCrowdAnimStep* step = reinterpret_cast<tUnknownCrowdAnimStep*>(
        anim->Unknown04 * sizeof(tUnknownCrowdAnimStep) + reinterpret_cast<unsigned int>(row));
    if (step->Set == anim->Unknown04) {
        anim->Unknown0C = nextAnimFrame(anim, anim->Unknown0C, D_00445D38[step->Set].Unknown04,
                                        reinterpret_cast<eAnimPlayType*>(&anim->Unknown08));
    } else {
        switch (step->When) {
        case 0:
            if (anim->Unknown08 == kAT_Fwd) {
                anim->Unknown08 = kAT_Bck;
            }
            if (anim->Unknown0C == 0) {
                anim->Unknown04 = step->Set;
                anim->Unknown08 = step->PlayType;
                if (anim->Unknown08 == kAT_Bck) {
                    anim->Unknown0C = D_00445D38[anim->Unknown04].Unknown04 - 1;
                } else {
                    anim->Unknown0C = 0;
                }
            } else {
                anim->Unknown0C = nextAnimFrame(anim, anim->Unknown0C, D_00445D38[anim->Unknown04].Unknown04,
                                                reinterpret_cast<eAnimPlayType*>(&anim->Unknown08));
            }
            break;
        case 1:
            if (anim->Unknown08 == kAT_Bck) {
                anim->Unknown08 = kAT_Fwd;
            }
            if (anim->Unknown0C == D_00445D38[anim->Unknown04].Unknown04 - 1) {
                anim->Unknown04 = step->Set;
                anim->Unknown08 = step->PlayType;
                if (anim->Unknown08 == kAT_Bck) {
                    anim->Unknown0C = D_00445D38[anim->Unknown04].Unknown04 - 1;
                } else {
                    anim->Unknown0C = 0;
                }
            } else {
                anim->Unknown0C = nextAnimFrame(anim, anim->Unknown0C, D_00445D38[anim->Unknown04].Unknown04,
                                                reinterpret_cast<eAnimPlayType*>(&anim->Unknown08));
            }
            break;
        case 2:
            anim->Unknown04 = step->Set;
            anim->Unknown08 = step->PlayType;
            anim->Unknown0C = nextAnimFrame(anim, anim->Unknown0C, D_00445D38[anim->Unknown04].Unknown04,
                                            reinterpret_cast<eAnimPlayType*>(&anim->Unknown08));
            break;
        }
    }
    anim->Unknown10 = D_00445D38[anim->Unknown04].Unknown98[anim->Unknown0C];
}
#endif

