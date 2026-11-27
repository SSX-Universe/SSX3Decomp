#include "common.h"
#include "object/spring.h"
#include "bx/memman.h"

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

