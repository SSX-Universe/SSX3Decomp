#ifndef CROWDRENDER2D_H
#define CROWDRENDER2D_H

#include "common.h"
#include "shape.h"

// How a 2D crowd animation steps through its frames (PSP names).
enum eAnimPlayType {
    kAT_Fwd = 0,
    kAT_Bck = 1,
    kAT_CycF = 2,
    kAT_CycB = 3,
    kAT_CycLoop = 4,
};

// The 0x20-byte object initCrowdAnim builds (DevvyDont calls it cCrowdAnim2D; no PSP counterpart). The field
// meanings are not known yet.
struct tUnknownCrowdAnim2D {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08; // 4 when built
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ int Unknown10; // copied from the first texture set's Unknown98[0]
    /* 0x14 */ int Unknown14; // 3 when built
    /* 0x18 */ int Unknown18; // TheAppMan->Tick when built
    /* 0x1C */ void* Data;
};

// What the 2D crowd renderer keeps (name unknown); loadCrowdTextures fills it. Size 0x10.
struct tUnknownCrowdRender2D {
    tUnknownCrowdRender2D();  // loads the textures
    ~tUnknownCrowdRender2D(); // purges them
    /* 0x0 */ char* Unknown00; // the loaded shape file
    /* 0x4 */ int Unknown04;   // width of the first shape
    /* 0x8 */ int Unknown08;   // height of the first shape
    /* 0xC */ int Unknown0C; // the first byte of the shape's header
};

// One set of crowd textures (name unknown). Size 0xD8.
struct tUnknownCrowdTexSet {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04;          // number of shapes in the set
    /* 0x08 */ char Unknown08[16][5];  // their names in the shape file
    /* 0x58 */ SHAPE* Unknown58[16];   // the located shapes
    /* 0x98 */ int Unknown98[16];      // their texture IDs in the graphics manager
};

// The texture sets in .data (one).
extern tUnknownCrowdTexSet gCrowdTexSets[1];
// The shape file's name.
extern const char D_004875C0[];

// 2D crowd rendering. These functions have no PSP counterpart and keep func_ names until the class is known
// (see docs/unnamed_symbols.md).
void loadCrowdTextures(tUnknownCrowdRender2D* crowd); // descriptive name
void purgeCrowdTextures(tUnknownCrowdRender2D* crowd); // descriptive name
void* newCrowdAnim(void* data); // descriptive name
void updateCrowdAnim(void* anim); // advances a crowd animation
void* initCrowdAnim(void* memory, void* data); // descriptive name
int nextAnimFrame(void* object, int frame, int numFrames, eAnimPlayType* playType); // descriptive name

extern const char D_004875D8[];

#endif /* CROWDRENDER2D_H */
