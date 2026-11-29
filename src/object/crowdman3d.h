#ifndef OBJECT_CROWDMAN3D_H
#define OBJECT_CROWDMAN3D_H

#include "common.h"

// One of the five blocks the 3D crowd manager keeps (no source name). Size 0x1F4.
struct tUnknownCrowd3DSection {
    char Unknown000[0x1F4];
};

// The manager object starts with the five blocks.
struct tUnknownCrowd3DSections {
    tUnknownCrowd3DSection Sections[5];
};

// Unnamed (see docs/unnamed_symbols.md).
void func_00344348(tUnknownCrowd3DSection* section);
void func_003442E0(tUnknownCrowd3DSection* section);

#endif /* OBJECT_CROWDMAN3D_H */
