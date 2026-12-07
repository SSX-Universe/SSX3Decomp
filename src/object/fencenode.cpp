#include "common.h"
#include "object/fencenode.h"
#include "replay/frameptr.h"
#include "render/graphicsman.h"
#include "eamath.h"
#include "bx/memman.h"
#include "world/worldcache.h"
#include "render/ps2gridmesh.h"

INCLUDE_ASM("object/fencenode", __10cFenceNodeiP15tInstanceRecordP14tMakeFenceDataPC12tCollideInfo);
#ifdef SKIP_ASM
cFenceNode::cFenceNode(const int id, tInstanceRecord* instance, tMakeFenceData* data, const tCollideInfo* collide)
    : cInstanceNode(id, static_cast<tObjNodeType>(9), instance)
{
    FenceData = *data;
    FenceData.InstId.m_ID = 0xFFFFFFFF;
    ForceMax = 0.0f;
    Force = 0.0f;
    ForceStep = 0.0f;
    setupFence();
    NextPropTime = 0;
    PrevPropTime = 0;
    float force;
    if (GridMesh) {
        t4Vector axis = !(Instance->m_fmTransform * t4Vector::XAxis);
        force = axis * collide->Direct * 0.001f * EA::Math::fAbs(collide->Vel);
    } else {
        force = collide->Reflect * collide->Direct * 0.001f * EA::Math::fAbs(collide->Vel);
    }
    setForce(force);
    if (NextInstance) {
        makeNeighbour(NextInstance, true);
    }
    if (PrevInstance) {
        makeNeighbour(PrevInstance, false);
    }
}
#endif

INCLUDE_ASM("object/fencenode", __10cFenceNodeiP15tInstanceRecordP14tMakeFenceDatabf);
#ifdef SKIP_ASM
cFenceNode::cFenceNode(const int id, tInstanceRecord* instance, tMakeFenceData* data, bool next, float force)
    : cInstanceNode(id, static_cast<tObjNodeType>(9), instance)
{
    FenceData = *data;
    FenceData.InstId.m_ID = 0xFFFFFFFF;
    ForceMax = 0.0f;
    Force = 0.0f;
    ForceStep = 0.0f;
    setupFence();
    setForce(force);
    NextPropTime = 4;
    PrevPropTime = 4;
}
#endif

INCLUDE_ASM("object/fencenode", _$_10cFenceNode);
#ifdef SKIP_ASM
cFenceNode::~cFenceNode()
{
    if (GridMesh) {
        D_004A5B80->DeleteGridMesh(GridMesh);
    }
}
#endif

INCLUDE_ASM("object/fencenode", __10cFenceNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cFenceNode::cFenceNode(const int id, cBxReplayFrame* data) : cInstanceNode(id, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cFenceNodeState*>(this)), sizeof(cFenceNodeState));
    setupFence();
}
#endif

INCLUDE_ASM("object/fencenode", makeNeighbour__10cFenceNodeP15tInstanceRecordb);
#ifdef SKIP_ASM
// Passes the wave on to the fence beside this one, creating its node if it has none.
void cFenceNode::makeNeighbour(tInstanceRecord* instance, bool next)
{
    if (GridMesh && instance) {
        float force;
        if (ForceStep < 0.0f) {
            force = ForceMax * 0.4f;
        } else {
            force = ForceMax * -0.4f;
        }
        cInstanceNode* node = instance->m_pActiveNode;
        if (node) {
            if (node->isType(9) && EA::Math::fAbs(force) >= 0.25f) {
                if (next) {
                    if (NextInstance && NextInstance->m_pActiveNode) {
                        static_cast<cFenceNode*>(NextInstance->m_pActiveNode)->neighbourCollide(next, force);
                    }
                } else {
                    if (PrevInstance && PrevInstance->m_pActiveNode) {
                        static_cast<cFenceNode*>(PrevInstance->m_pActiveNode)->neighbourCollide(false, force);
                    }
                }
            }
        } else if (EA::Math::fAbs(force) >= 0.25f) {
            new ("Fence", 0x20000000, 0) cFenceNode(1, instance, &FenceData, next, force);
        }
    }
}
#endif

INCLUDE_ASM("object/fencenode", neighbourCollide__10cFenceNodebf);
#ifdef SKIP_ASM
void cFenceNode::neighbourCollide(bool next, float force)
{
    setForce(force);
    if (next) {
        if (!NextPropTime) {
            NextPropTime = 4;
        }
    } else {
        if (!PrevPropTime) {
            PrevPropTime = 4;
        }
    }
}
#endif

INCLUDE_ASM("object/fencenode", update__10cFenceNode);
#ifdef SKIP_ASM
void cFenceNode::update()
{
    if (NextPropTime > 0 && --NextPropTime == 0) {
        makeNeighbour(NextInstance, true);
    }
    if (PrevPropTime > 0 && --PrevPropTime == 0) {
        makeNeighbour(PrevInstance, false);
    }
    Force += ForceStep;
    if (ForceMax < 0.01f && EA::Math::fAbs(Force) < 0.01f) {
        expire(true);
        return;
    }
    if (ForceStep >= 0.0f) {
        if (Force >= ForceMax) {
            Force = ForceMax;
            ForceMax *= 0.5f;
            ForceStep = -ForceMax * 0.1f;
        }
    } else {
        if (Force <= -ForceMax) {
            Force = -ForceMax;
            ForceMax *= 0.5f;
            ForceStep = ForceMax * 0.1f;
        }
    }
    updateGrid();
}
#endif

INCLUDE_ASM("object/fencenode", updateGrid__10cFenceNode);

INCLUDE_ASM("object/fencenode", setupFence__10cFenceNode);


INCLUDE_ASM("object/fencenode", onCollide__10cFenceNodePC12tCollideInfoPC14tIntersectInfoP6cBeing);
#ifdef SKIP_ASM
void cFenceNode::onCollide(const tCollideInfo* collide, const tIntersectInfo* intersect, cBeing* being)
{
    if (ForceMax >= 1.0f) {
        return;
    }
    setForce(collide->Reflect * collide->Direct * 0.001f * collide->Vel);
    if (!NextPropTime) {
        NextPropTime = 4;
    }
    if (!PrevPropTime) {
        PrevPropTime = 4;
    }
}
#endif

INCLUDE_ASM("object/fencenode", setForce__10cFenceNodef);
#ifdef SKIP_ASM
void cFenceNode::setForce(float force)
{
    ForceMax += EA::Math::fAbs(force);
    if (ForceMax > 1.0f) {
        ForceMax = 1.0f;
    }
    if (ForceStep == 0.0f) {
        if (force < 0.0f) {
            ForceStep = ForceMax * -0.1f;
        } else {
            ForceStep = ForceMax * 0.1f;
        }
    } else if (ForceStep < 0.0f) {
        ForceStep = ForceMax * -0.1f;
    } else {
        ForceStep = ForceMax * 0.1f;
    }
}
#endif

INCLUDE_ASM("object/fencenode", render__10cFenceNode);
#ifdef SKIP_ASM
// Draws the fence grid mesh, or the instance model without one, unless its box is off screen.
void cFenceNode::render()
{
    if (!cWorld::getTheWorld()->isValid(Instance)) {
        return;
    }
    cGraphicsMan* graphics = D_004A5B80;
    if (graphics->ClipBoundBox(t4Vector(Instance->m_fvMin, 1.0f), t4Vector(Instance->m_fvMax, 1.0f),
                               graphics->GetNetMatrix()) == 1) {
        return;
    }
    graphics->PushDrawState();
    graphics->SetBlendMode(5);
    tInstanceRecord* instance = Instance;
    const t4Matrix* transform = &instance->m_fmTransform;
    if (GridMesh != 0) {
        GridMesh->Render(transform, reinterpret_cast<const tMaterialBlockRecord*>(instance->m_MaterialBlock),
                         0);
    } else {
        graphics->RenderModel(instance, 0, 0, 0);
    }
    graphics->PopDrawState();
}
#endif

INCLUDE_ASM("object/fencenode", writeToReplayFrame__10cFenceNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cFenceNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cInstanceNode::writeToReplayFrame(data);
    data->write(reinterpret_cast<const char*>(static_cast<cFenceNodeState*>(this)), sizeof(cFenceNodeState));
}
#endif

