#include "common.h"
#include "bx/replayframe.h"
#include "object/spring.h"
#include "bx/memman.h"

INCLUDE_ASM("object/spring", __7cSpring);
#ifdef SKIP_ASM
cSpring::cSpring()
{
    Nodes = 0;
}
#endif

INCLUDE_ASM("object/spring", _$_7cSpring);
#ifdef SKIP_ASM
cSpring::~cSpring()
{
    delete[] Nodes;
}
#endif

INCLUDE_ASM("object/spring", setupSpring__7cSpringP11tSpringDataf);
#ifdef SKIP_ASM
// Takes the spring settings from the world data and allocates the nodes; length is the strip's full length.
void cSpring::setupSpring(tSpringData* data, float length)
{
    Width = data->Width;
    LSpring = data->LSpring;
    LDamp = data->LDamp;
    ASpring = data->ASpring;
    ADamp = data->ADamp;
    ForceScale = data->ForceScale;
    TorqueScale = data->TorqueScale * 1.0e-6f;
    Length = data->LengthScale;
    SegLen = length / (Width - 1);
    setupNodes();
}
#endif

INCLUDE_ASM("object/spring", __7cSpringP14cBxReplayFrame);
#ifdef SKIP_ASM
// Reads the saved state and then the nodes back from a replay frame.
cSpring::cSpring(cBxReplayFrame* data)
{
    data->read(reinterpret_cast<char*>(static_cast<cSpringState*>(this)), sizeof(cSpringState));
    setupNodes();
    data->read(reinterpret_cast<char*>(Nodes), Width * sizeof(tSpringNode));
}
#endif

INCLUDE_ASM("object/spring", setupNodes__7cSpring);
#ifdef SKIP_ASM
void cSpring::setupNodes()
{
    tSpringNode*& nodes = Nodes;
    nodes = new ("SpringNodes", 0x20000000, 0) tSpringNode[Width];
    tSpringNode* node = Nodes;
    for (int i = 0; i < Width; i++) {
        node->P = t4Vector::Zero;
        node->V = t4Vector::Zero;
        node->F = t4Vector::Zero;
        node->W = 0.0f;
        node->O = 0.0f;
        node->T = 0.0f;
        node++;
    }
}
#endif

INCLUDE_RODATA("object/spring", D_0048E9C8);

INCLUDE_ASM("object/spring", update__7cSpring);

