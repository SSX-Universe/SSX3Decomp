#include "common.h"
#include "bx/replayframe.h"
#include "object/spring.h"
#include "bx/memman.h"
#include "bx/appman.h"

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
void cSpring::setupSpring(tSpringData* sdata, float length)
{
    Width = sdata->Width;
    LSpring = sdata->LSpring;
    LDamp = sdata->LDamp;
    ASpring = sdata->ASpring;
    ADamp = sdata->ADamp;
    ForceScale = sdata->ForceScale;
    TorqueScale = sdata->TorqueScale * 1.0e-6f;
    Length = sdata->LengthScale;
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
#ifdef SKIP_ASM
// 98.91%: only the third loop's counter and pointer increments are scheduled later (docs/problematic_functions.md).
// Steps the spring strip by one frame: spring, damping and gravity forces on each inner node, the forces applied
// from outside, then a semi-implicit integration of the velocities and positions. The two end nodes stay fixed.
void cSpring::update()
{
    t4Vector gravity(0.0f, 0.0f, -980.0f, 0.0f);
    float dt = 1.0f / cAppMan::getAppMan()->getTimerHz();
    t4Vector forces[16];
    float torques[16];

    forces[0] = forces[Width - 1] = t4Vector::Zero;
    torques[0] = torques[Width - 1] = 0.0f;

    for (int i = 1; i < Width - 1; i++) {
        t4Vector a = Nodes[i - 1].P - Nodes[i].P;
        t4Vector b = Nodes[i + 1].P - Nodes[i].P;
        a *= 1.0f - Length * SegLen / ~a;
        b *= 1.0f - Length * SegLen / ~b;
        forces[i] = LSpring * (a + b);
        forces[i] += (dt * LSpring) * ((Nodes[i - 1].V + Nodes[i + 1].V) - Nodes[i].V * 2.0f);
        torques[i] = ASpring * (Nodes[i - 1].O - Nodes[i].O + Nodes[i + 1].O - Nodes[i].O);
        torques[i] += dt * ASpring * (Nodes[i - 1].W + Nodes[i + 1].W - (Nodes[i].W + Nodes[i].W));
        forces[i] += Nodes[i].V * -LDamp + gravity;
        torques[i] += -ADamp * Nodes[i].W;
    }

    for (int i = 1; i < Width - 1; i++) {
        forces[i] += Nodes[i].F;
        torques[i] += Nodes[i].T;
    }

    for (int i = 1; i < Width - 1; i++) {
        t4Vector dv = forces[i] * dt + (dt * dt * dt * LSpring) * (forces[i - 1] + forces[i + 1]) /
                                           ((dt * dt + dt * dt) * LSpring + 1.0f);
        dv = dv / ((dt * dt + dt * dt) * LSpring + 1.0f);
        Nodes[i].V += dv;
        Nodes[i].P += Nodes[i].V * dt;
        Nodes[i].W += (dt * torques[i] + dt * dt * dt * ASpring * (torques[i - 1] + torques[i + 1]) /
                                             ((dt * dt + dt * dt) * ASpring + 1.0f)) /
                      ((dt * dt + dt * dt) * ASpring + 1.0f);
        Nodes[i].O += dt * Nodes[i].W;
    }

    for (int i = 0; i < Width; i++) {
        Nodes[i].F = t4Vector::Zero;
        Nodes[i].T = 0.0f;
    }
}
#endif


INCLUDE_ASM("object/spring", writeToReplayFrame__7cSpringP14cBxReplayFrame);
#ifdef SKIP_ASM
// Writes the saved state and then the nodes.
void cSpring::writeToReplayFrame(cBxReplayFrame* data)
{
    data->write(reinterpret_cast<const char*>(static_cast<cSpringState*>(this)), sizeof(cSpringState));
    data->write(reinterpret_cast<const char*>(Nodes), Width * sizeof(tSpringNode));
}
#endif
