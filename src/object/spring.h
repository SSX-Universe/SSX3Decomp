#ifndef OBJECT_SPRING_H
#define OBJECT_SPRING_H

#include "common.h"
#include "vector.h"

// One point of a spring (PSP layout). Size 0x50.
struct tSpringNode {
    tSpringNode() {}

    /* 0x00 */ t4Vector P;
    /* 0x10 */ t4Vector V;
    /* 0x20 */ float O;
    /* 0x24 */ float W;
    /* 0x30 */ t4Vector F;
    /* 0x40 */ float T;
};

// A spring's saved state (PSP layout). Only the members used by decompiled code are declared. Size 0x24.
class cSpringState {
public:
    /* 0x00 */ int Width;
    /* 0x04 */ char Unknown04[0x20];
};

// A damped spring strip. Only the members used by decompiled code are declared.
class cSpring : public cSpringState {
public:
    // Allocates the nodes and zeroes them.
    void setupNodes();

    /* 0x24 */ tSpringNode* Nodes;
};

#endif /* OBJECT_SPRING_H */
