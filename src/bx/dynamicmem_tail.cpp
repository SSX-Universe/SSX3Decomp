// descriptive file name: the deferred tail of dynamicmem.cpp (template copies, static initialiser stubs), emitted after the inline/ copies; same translation unit as dynamicmem.cpp
#include "common.h"
#include "vector.h"
#include "argb.h"
#include "bx/bxutil.h"
#include "bx/dynamicmem.h"
#include "bx/ps2main.h"

INCLUDE_ASM("bx/dynamicmem_tail", func_00320550__Fii);
#ifdef SKIP_ASM
// The bx library's statics (DevvyDont: the all-in-one bx unit, __sti__all_in_one_bx_cpp). GCC builds this unit's
// static initialiser from them, in this order; its symbol gets the name func_00320550__Fii through
// config/static_inits.txt (the $I and $D stubs are in bx/dynamicmem_tail2).
// Rough partial: see docs/problematic_functions.md.

int* initBlockManRecord(int* record);

// The block manager's record (gBlockMan in DevvyDont), set up by initBlockManRecord (no source name).
struct tBlockMan {
    tBlockMan() { initBlockManRecord(Unknown00); }
    int Unknown00[6];
};
tBlockMan gBlockManRecord;

cRandom BXrandom;
cRandom AIrandom;

const tRGB tRGB::kRed(1.0f, 0.0f, 0.0f);
const tRGB tRGB::kBlue(0.0f, 0.0f, 1.0f);
const tRGB tRGB::kYellow(1.0f, 1.0f, 0.0f);
const tRGB tRGB::kPurple(1.0f, 0.0f, 1.0f);
const tRGB tRGB::kGreen(0.0f, 1.0f, 0.0f);
const tRGB tRGB::kOrange(1.0f, 0.5f, 0.0f);
const tRGB tRGB::kBlack(0.0f, 0.0f, 0.0f);
const tRGB tRGB::kWhite(1.0f, 1.0f, 1.0f);
const tRGB tRGB::kGray(0.25f, 0.25f, 0.25f);

// The IOP loader object; gpIopLoader points at it.
extern tIopLoader gIopLoader;
tIopLoader* gpIopLoader = &gIopLoader;

const t2Vector t2Vector::Zero(0.0f, 0.0f);
const t2Vector t2Vector::XAxis(1.0f, 0.0f);
const t2Vector t2Vector::YAxis(0.0f, 1.0f);
const t3Vector t3Vector::Zero(0.0f, 0.0f, 0.0f);
const t3Vector t3Vector::XAxis(1.0f, 0.0f, 0.0f);
const t3Vector t3Vector::YAxis(0.0f, 1.0f, 0.0f);
const t3Vector t3Vector::ZAxis(0.0f, 0.0f, 1.0f);
const t4Vector t4Vector::Zero(0.0f, 0.0f, 0.0f, 0.0f);
const t4Vector t4Vector::Origin(0.0f, 0.0f, 0.0f, 1.0f);
const t4Vector t4Vector::XAxis(1.0f, 0.0f, 0.0f, 0.0f);
const t4Vector t4Vector::YAxis(0.0f, 1.0f, 0.0f, 0.0f);
const t4Vector t4Vector::ZAxis(0.0f, 0.0f, 1.0f, 0.0f);
// t3Matrix has no constructor, so this one is static data here (retail stores it at start-up).
const t3Matrix t3Matrix::Identity = { { { 1.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 1.0f } } };
const t4Matrix t4Matrix::Identity(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
                                  0.0f, 1.0f);
const t4Matrix t4Matrix::Zero(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                              0.0f);
const tQuaternion tquat::Identity(1.0f, 0.0f, 0.0f, 0.0f);
const tPose tPose::Identity(t4Vector::Origin, tquat::Identity);
cDynamicMemMan TheDynamicMemMan;
#endif
