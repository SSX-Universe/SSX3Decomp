#include "common.h"
#include "object/meshanimnode.h"
#include "object/instancenode.h"
#include "eamath.h"
#include "animation/animmodel.h"
#include "bx/appman.h"
#include "bx/replayframe.h"
#include "bx/bxutil.h"

INCLUDE_ASM("object/meshanimnode", __13cMeshAnimNodeiP15tInstanceRecordP17tMakeMeshAnimDataPC12tCollideInfoP13cInstanceNode);

INCLUDE_ASM("object/meshanimnode", __13cMeshAnimNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cMeshAnimNode::cMeshAnimNode(const int id, cBxReplayFrame* data) : cInstanceNode(id, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cMeshAnimNodeState*>(this)), sizeof(cMeshAnimNodeState));
    Life = -1.0f;
}
#endif

INCLUDE_ASM("object/meshanimnode", _$_13cMeshAnimNode);
#ifdef SKIP_ASM
cMeshAnimNode::~cMeshAnimNode()
{
}
#endif

INCLUDE_ASM("object/meshanimnode", init__13cMeshAnimNode);
#ifdef SKIP_ASM
// A random float in [0, range), multiplied range first (bxutil.h's frand(range) has the other operand order).
static inline float frandScaled(float range)
{
    union {
        unsigned int i;
        float f;
    } value;
    value.i = (BXrand() & 0x7FFFFF) | 0x3F800000;
    return range * (value.f - 1.0f);
}

// Gives each mesh a random spin (rate and unit axis) and a velocity: the initial velocity per tick plus a random
// spread of up to Disperse per second (x and y in either direction).
void cMeshAnimNode::init()
{
    tModelRecord* model = Instance->m_pModel;
    for (int i = 0; i < model->m_iNumMeshes; i++) {
        Angle[i] = AngVel * frand(0.5f, 1.0f);
        Axis[i] = t4Vector(frand(-1.0f, 1.0f), frand(-1.0f, 1.0f), frand(-1.0f, 1.0f), 0.0f);
        Axis[i] = !Axis[i];
    }
    for (int j = 0; j < model->m_iNumMeshes; j++) {
        float vx = frandScaled(Disperse.x) * (1.0f / (float)TheAppMan->TimerHz);
        if (BXrand() & 1) {
            vx = -vx;
        }
        float vy = frandScaled(Disperse.y) * (1.0f / (float)TheAppMan->TimerHz);
        if (BXrand() & 1) {
            vy = -vy;
        }
        float vz = frandScaled(Disperse.z) * (1.0f / (float)TheAppMan->TimerHz);
        Vel[j] = InitVel * TheAppMan->TimerPeriod;
        Vel[j] += t4Vector(vx, vy, vz, 0.0f);
    }
}
#endif

INCLUDE_ASM("object/meshanimnode", update__13cMeshAnimNode);
#ifdef SKIP_ASM
// 95.63%: only two stack slots and the loop counter scheduling differ (see docs/problematic_functions.md).
// Counts the life down (expiring at zero), then spins each mesh about its axis and lets it fall.
void cMeshAnimNode::update()
{
    if (Life > 0.0f) {
        Life -= TheAppMan->TimerPeriod;
        if (Life <= 0.0f) {
            expire(true);
            return;
        }
    }
    if (Life > 0.0f) {
        tModelRecord* model = Instance->m_pModel;
        for (int i = 0; i < model->m_iNumMeshes; i++) {
            float sinHalf;
            float cosHalf;
            EA::Math::fSinCos(Angle[i] * 0.5f, sinHalf, cosHalf);
            tQuaternion turn(cosHalf, sinHalf * Axis[i].x, sinHalf * Axis[i].y, sinHalf * Axis[i].z);
            tquat& rotation = Qrot[i];
            rotation = rotation * turn;
            rotation.normalize();
        }
        for (int i = 0; i < model->m_iNumMeshes; i++) {
            Pos[i] += Vel[i];
            Vel[i] += t4Vector(0.0f, 0.0f, Drag * -980.0f * TheAppMan->TimerPeriod, 0.0f);
        }
    }
}
#endif

INCLUDE_ASM("object/meshanimnode", expire__13cMeshAnimNodeb);
#ifdef SKIP_ASM
void cMeshAnimNode::expire(const bool runScript)
{
    if (runScript && runExpireScript()) {
        return;
    }
    if (Type == 0) {
        makeThisDead();
    }
    if (Type == 2) {
        delete this;
    }
}
#endif

INCLUDE_ASM("object/meshanimnode", loseFocus__13cMeshAnimNode);
#ifdef SKIP_ASM
// A node of type 0 just dies; the others give the instance its saved flags back and delete the node.
void cMeshAnimNode::loseFocus()
{
    if (Type) {
        Instance->m_iFlags &= 0xFFFF0300;
        Instance->m_iFlags |= Instance->m_iFlags >> 16;
        Instance->m_iFlags |= 2;
        delete this;
    } else {
        makeThisDead();
    }
}
#endif

INCLUDE_ASM("object/meshanimnode", render__13cMeshAnimNode);

INCLUDE_ASM("object/meshanimnode", writeToReplayFrame__13cMeshAnimNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cMeshAnimNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cInstanceNode::writeToReplayFrame(data);
    const cMeshAnimNodeState* state = this;
    data->write(reinterpret_cast<const char*>(state), sizeof(cMeshAnimNodeState));
}
#endif

