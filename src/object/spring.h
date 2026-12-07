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

class cBxReplayFrame;

// A spring's settings in the world data (PSP layout). Size 0x20.
struct tSpringData {
    /* 0x00 */ float LSpring;
    /* 0x04 */ float LDamp;
    /* 0x08 */ float ASpring;
    /* 0x0C */ float ADamp;
    /* 0x10 */ float ForceScale;
    /* 0x14 */ float TorqueScale;
    /* 0x18 */ float LengthScale;
    /* 0x1C */ int Width;
};

// A spring's saved state (PSP layout). Size 0x24.
class cSpringState {
public:
    /* 0x00 */ int Width;
    /* 0x04 */ float LSpring;
    /* 0x08 */ float LDamp;
    /* 0x0C */ float ASpring;
    /* 0x10 */ float ADamp;
    /* 0x14 */ float ForceScale;
    /* 0x18 */ float TorqueScale;
    /* 0x1C */ float Length;
    /* 0x20 */ float SegLen;
};

// A damped spring strip (PSP layout). Size 0x28.
class cSpring : public cSpringState {
public:
    cSpring();
    cSpring(cBxReplayFrame* data);
    ~cSpring();
    void update(); // func_00353FC0 in the _Unknown unit: steps the strip (PSP name, first method after the dtor)
    // Allocates the nodes and zeroes them.
    void setupNodes();
    void setupSpring(tSpringData* data, float length);
    void writeToReplayFrame(cBxReplayFrame* data); // PSP name; writes the spring into a replay frame

    /* 0x24 */ tSpringNode* Nodes;
};

#endif /* OBJECT_SPRING_H */
