#include "common.h"
#include "object/fencenode.h"
#include "replay/frameptr.h"
#include "render/graphicsman.h"
#include "argb.h"
#include "eamath.h"
#include "bx/memman.h"
#include "world/worldcache.h"
#include "render/ps2gridmesh.h"

// .data
// Half a sine wave sampled across the eight grid columns (sin 0 to sin 180 degrees, skipping the peak). PSP name:
// cFenceNode::updateGrid's function-local static "bendtable" there, with the same values.
float bendtable[8] = {0.0f, 0.38266998529434204f, 0.707099974155426f, 0.9238700270652771f, 0.9238700270652771f, 0.707099974155426f, 0.38266998529434204f, 0.0f};

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A4018[] = "Fence";
#endif

INCLUDE_ASM("object/fencenode", __10cFenceNodeiP15tInstanceRecordP14tMakeFenceDataPC12tCollideInfo);
#ifdef SKIP_ASM
cFenceNode::cFenceNode(const int id, tInstanceRecord* instance, tMakeFenceData* data, const tCollideInfo* collide)
    : cInstanceNode(id, ATYPE_FENCE, instance)
{
    FenceData = *data;
    FenceData.InstId.m_uiRID = 0xFFFFFFFF;
    ForceMax = 0.0f;
    Force = 0.0f;
    ForceStep = 0.0f;
    setupFence();
    NextPropTime = 0;
    PrevPropTime = 0;
    float force;
    if (GridMesh) {
        t4Vector axis = !(Instance->m_fmTransform * t4Vector::XAxis);
        force = axis * collide->Direct;
        float speed = EA::Math::fAbs(collide->Vel);
        force = speed * (force * 0.001f);
    } else {
        force = collide->Reflect * collide->Direct;
        force = force * 0.001f * EA::Math::fAbs(collide->Vel);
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
cFenceNode::cFenceNode(const int bucket, tInstanceRecord* pInst, tMakeFenceData* tdata, bool bNext, float force)
    : cInstanceNode(bucket, ATYPE_FENCE, pInst)
{
    FenceData = *tdata;
    FenceData.InstId.m_uiRID = 0xFFFFFFFF;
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
        GrMan->DeleteGridMesh(GridMesh);
    }
}
#endif

INCLUDE_ASM("object/fencenode", __10cFenceNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cFenceNode::cFenceNode(const int bucket, cBxReplayFrame* data) : cInstanceNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cFenceNodeState*>(this)), sizeof(cFenceNodeState));
    setupFence();
}
#endif

INCLUDE_ASM("object/fencenode", makeNeighbour__10cFenceNodeP15tInstanceRecordb);
#ifdef SKIP_ASM
// Passes the wave on to the fence beside this one, creating its node if it has none.
void cFenceNode::makeNeighbour(tInstanceRecord* pInst, bool bNext)
{
    if (GridMesh && pInst) {
        float force;
        if (ForceStep < 0.0f) {
            force = ForceMax * 0.4f;
        } else {
            force = ForceMax * -0.4f;
        }
        cInstanceNode* node = pInst->m_pActiveNode;
        if (node) {
            if (node->isType(9) && EA::Math::fAbs(force) >= 0.25f) {
                if (bNext) {
                    if (NextInstance && NextInstance->m_pActiveNode) {
                        static_cast<cFenceNode*>(NextInstance->m_pActiveNode)->neighbourCollide(bNext, force);
                    }
                } else {
                    if (PrevInstance && PrevInstance->m_pActiveNode) {
                        static_cast<cFenceNode*>(PrevInstance->m_pActiveNode)->neighbourCollide(false, force);
                    }
                }
            }
        } else if (EA::Math::fAbs(force) >= 0.25f) {
            new ("Fence", 0x20000000, 0) cFenceNode(1, pInst, &FenceData, bNext, force);
        }
    }
}
#endif

INCLUDE_ASM("object/fencenode", neighbourCollide__10cFenceNodebf);
#ifdef SKIP_ASM
void cFenceNode::neighbourCollide(bool bNext, float force)
{
    setForce(force);
    if (bNext) {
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
#ifdef SKIP_ASM

// Bends the grid into a half sine wave across its eight columns, scaled by the force and the fence's flexibility.
// A type 1 fence moves both rows; any other moves only the first (the second stays fixed).
void cFenceNode::updateGrid()
{
    if (GridMesh) {
        t4Vector amplitude(200.0f, 0.0f, 0.0f, 0.0f);
        amplitude *= Force * FenceData.Flexibility;
        t4Vector offsets[8];
        t4Vector* offset = offsets;
        for (int i = 0; i < 8; i++) {
            *offset++ = amplitude * bendtable[i];
        }
        t3Vector verts[16];
        if (FenceData.Type == 1) {
            for (int i = 0; i < 8; i++) {
                verts[i] = Verts[i] + reinterpret_cast<const t3Vector&>(offsets[i]);
                verts[i + 8] = Verts[i + 8] + reinterpret_cast<const t3Vector&>(offsets[i]);
            }
        } else {
            for (int i = 0; i < 8; i++) {
                verts[i] = Verts[i] + reinterpret_cast<const t3Vector&>(offsets[i]);
                verts[i + 8] = Verts[i + 8];
            }
        }
        GridMesh->Update(verts);
    }
}
#endif

INCLUDE_ASM("object/fencenode", setupFence__10cFenceNode);
#ifdef SKIP_ASM
// Builds the fence's 8 by 2 grid from the instance's first quad.
void cFenceNode::setupFence()
{
    NextInstance = 0;
    PrevInstance = 0;
    Instance->m_iFlags = (Instance->m_iFlags & 0xFFFFFFFD) | 4;
    cGraphicsMan* gfx = GrMan;
    GridMesh = gfx->CreateGridMesh(8, 2, 0x60000000);
    t3Vector pos[4];
    t2Vector quv[4];
    tARGB qcol[4];
    gfx->GetMeshQuad(Instance, 0, pos, quv, qcol);
    t2Vector uv[16];
    tARGB col[16];
    for (int column = 0; column < 8; column++) {
        Verts[column] = pos[0] + (pos[1] - pos[0]) * static_cast<float>(column) * (1.0f / 7.0f);
        Verts[column + 8] = pos[2] + (pos[3] - pos[2]) * static_cast<float>(column) * (1.0f / 7.0f);
        uv[column] = quv[0] + (quv[1] - quv[0]) * static_cast<float>(column) * (1.0f / 7.0f);
        uv[column + 8] = quv[2] + (quv[3] - quv[2]) * static_cast<float>(column) * (1.0f / 7.0f);
        col[column].A = 1.0f;
        col[column].R = qcol[0].R + (qcol[1].R - qcol[0].R) * static_cast<float>(column) * (1.0f / 7.0f);
        col[column].G = qcol[0].G + (qcol[1].G - qcol[0].G) * static_cast<float>(column) * (1.0f / 7.0f);
        col[column].B = qcol[0].B + (qcol[1].B - qcol[0].B) * static_cast<float>(column) * (1.0f / 7.0f);
        col[column + 8].A = 1.0f;
        col[column + 8].R = qcol[2].R + (qcol[3].R - qcol[2].R) * static_cast<float>(column) * (1.0f / 7.0f);
        col[column + 8].G = qcol[2].G + (qcol[3].G - qcol[2].G) * static_cast<float>(column) * (1.0f / 7.0f);
        col[column + 8].B = qcol[2].B + (qcol[3].B - qcol[2].B) * static_cast<float>(column) * (1.0f / 7.0f);
    }
    // The positions passed are the four corners; updateGrid follows.
    GridMesh->Update(pos, col, uv);
    updateGrid();
}
#endif


INCLUDE_ASM("object/fencenode", onCollide__10cFenceNodePC12tCollideInfoPC14tIntersectInfoP6cBeing);
#ifdef SKIP_ASM
void cFenceNode::onCollide(const tCollideInfo* tc, const tIntersectInfo* ti, cBeing* pBeing)
{
    if (ForceMax >= 1.0f) {
        return;
    }
    setForce(tc->Reflect * tc->Direct * 0.001f * tc->Vel);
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
    cGraphicsMan* graphics = GrMan;
    if (graphics->ClipBoundBox(t4Vector(Instance->m_fvMin, 1.0f), t4Vector(Instance->m_fvMax, 1.0f),
                               graphics->GetNetMatrix()) == 1) {
        return;
    }
    graphics->PushDrawState();
    graphics->SetBlendMode(GM_SRCxSRC_ALPHA__DSTxONE_MINUS_SRC_ALPHA);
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

