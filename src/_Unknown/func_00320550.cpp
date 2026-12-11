#include "common.h"

INCLUDE_ASM("_Unknown/func_00320550", func_00320550__Fii);
#ifdef SKIP_ASM
// The bx library's statics (DevvyDont: the all-in-one bx unit, __sti__all_in_one_bx_cpp). GCC builds this unit's
// static initialiser from them, in this order; its symbol gets the name func_00320550__Fii through
// config/static_inits.txt (the $I and $D stubs are in _Unknown/func_00320B28 and _Unknown/func_00320B48).
// Rough partial: see docs/problematic_functions.md.
#include "vector.h"
#include "argb.h"
#include "bx/bxutil.h"
#include "bx/dynamicmem.h"
#include "bx/ps2main.h"

int* initBlockManRecord(int* record);

// The block manager's record (gBlockMan in DevvyDont), set up by initBlockManRecord (no source name).
struct tUnknownBlockManRecord {
    tUnknownBlockManRecord() { initBlockManRecord(Unknown00); }
    int Unknown00[6];
};
tUnknownBlockManRecord gBlockManRecord;

cRandom BXrandom;
cRandom AIrandom;

// Red, blue, yellow, purple, green, orange, black, white and grey (DevvyDont: tRGB::kRed ... kGray).
tRGB D_004FF048(1.0f, 0.0f, 0.0f);
tRGB D_004FF058(0.0f, 0.0f, 1.0f);
tRGB D_004FF068(1.0f, 1.0f, 0.0f);
tRGB D_004FF078(1.0f, 0.0f, 1.0f);
tRGB D_004FF088(0.0f, 1.0f, 0.0f);
tRGB D_004FF098(1.0f, 0.5f, 0.0f);
tRGB D_004FF0A8(0.0f, 0.0f, 0.0f);
tRGB D_004FF0B8(1.0f, 1.0f, 1.0f);
tRGB D_004FF0C8(0.25f, 0.25f, 0.25f);

// The IOP loader object; gpIopLoader points at it.
extern tUnknownIopLoader gIopLoader;
tUnknownIopLoader* gpIopLoader = &gIopLoader;

const t2Vector t2Vector::Zero(0.0f, 0.0f);
t2Vector D_004A5968(1.0f, 0.0f); // the 2D X axis
t2Vector D_004A5970(0.0f, 1.0f); // the 2D Y axis
const t3Vector t3Vector::Zero(0.0f, 0.0f, 0.0f);
t3Vector D_004FF0E8(1.0f, 0.0f, 0.0f); // the 3D X axis
t3Vector D_004FF0F8(0.0f, 1.0f, 0.0f); // the 3D Y axis
t3Vector D_004FF108(0.0f, 0.0f, 1.0f); // the 3D Z axis
const t4Vector t4Vector::Zero(0.0f, 0.0f, 0.0f, 0.0f);
const t4Vector t4Vector::Origin(0.0f, 0.0f, 0.0f, 1.0f);
const t4Vector t4Vector::XAxis(1.0f, 0.0f, 0.0f, 0.0f);
const t4Vector t4Vector::YAxis(0.0f, 1.0f, 0.0f, 0.0f);
const t4Vector t4Vector::ZAxis(0.0f, 0.0f, 1.0f, 0.0f);
// t3Matrix has no constructor, so this one is static data here (retail stores it at start-up).
const t3Matrix t3Matrix::Identity = { { { 1.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 1.0f } } };
const t4Matrix t4Matrix::Identity(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
                                  0.0f, 1.0f);
t4Matrix D_004FF1E0(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                    0.0f); // the zero matrix
const tQuaternion tquat::Identity(1.0f, 0.0f, 0.0f, 0.0f);
const tPose tPose::Identity(t4Vector::Origin, tquat::Identity);
cDynamicMemMan TheDynamicMemMan;
#endif
