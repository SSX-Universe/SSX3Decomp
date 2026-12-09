#include "common.h"
#include "object/meshanimnode.h"
#include "object/instancenode.h"
#include "eamath.h"
#include "animation/animmodel.h"
#include "bx/appman.h"
#include "bx/replayframe.h"
#include "bx/bxutil.h"
#include "render/graphicsman.h"
#include "world/chunkresolve.h"
#include "world/worldcache.h"
#include "world/world.h"
#include "wscript/wscriptargs.h"
#include "util/objectinterface.h"
#include "intersect/intersectinfo.h"

INCLUDE_ASM("object/meshanimnode", __13cMeshAnimNodeiP15tInstanceRecordP17tMakeMeshAnimDataPC12tCollideInfoP13cInstanceNode);
#ifdef SKIP_ASM
// 66.79%, see docs/problematic_functions.md.
// Sets up the flying pieces of an instance: each mesh starts at its place in the world (under the parent node,
// or under the root instance data names) and gets its pose, then init picks the spins and velocities.
cMeshAnimNode::cMeshAnimNode(const int id, tInstanceRecord* instance, tMakeMeshAnimData* data,
                             const tCollideInfo* collide, cInstanceNode* parent)
    : cInstanceNode(id, ATYPE_MESHANIM, instance)
{
    Type = data->Type;
    Life = data->Life;
    FadeTime = data->FadeTime;
    Drag = data->Drag;
    AngVel = data->AngVel * 0.017453292f * cObjectInterface::getUpdateTime();

    tModelRecord* model = Instance->m_pModel;
    t4Matrix local[24];
    const t4Matrix* rootMat = &Instance->m_fmTransform;
    const t4Matrix* mats = local;
    cInstanceNode* root = parent;
    if (data->RootInstId.m_ID != -1) {
        tInstanceRecord* rootInst = cObjectInterface::getWorld()->getInstanceResource(data->RootInstId);
        if (rootInst && rootInst->m_pActiveNode) {
            root = rootInst->m_pActiveNode;
        }
    }
    if (root) {
        rootMat = root->getRootTransform();
        if (root->hasAnimMats()) {
            mats = root->getAnimMats();
            if (data->RootMesh != -1) {
                rootMat = &mats[data->RootMesh];
            }
        }
    }
    if (mats == local) {
        tMeshHeirarchyRecord* mesh = reinterpret_cast<tMeshHeirarchyRecord*>(model->m_MeshHeirarchy);
        t4Vector scale(Instance->m_fScale, Instance->m_fScale, Instance->m_fScale, 1.0f);
        for (int i = 0; i < model->m_iNumMeshes; i++) {
            t4Matrix m = *mesh[i].m_MeshMatrix.m_pMatrix;
            t4Vector& offset = reinterpret_cast<t4Vector*>(&m)[3];
            offset = t4Vector(offset.x * scale.x, offset.y * scale.y, offset.z * scale.z, offset.w * scale.w);
            const t4Matrix* base = (mesh[i].m_iParentID != -1) ? &local[mesh[i].m_iParentID] : rootMat;
            local[i] = m * *base;
        }
    }
    for (int i = 0; i < model->m_iNumMeshes; i++) {
        tPose pose(mats[i]);
        Pos[i] = pose.P;
        Qrot[i] = *reinterpret_cast<tQuaternion*>(&pose.Q);
    }
    if (parent) {
        delete parent;
    }
    Disperse = t4Vector(data->DisperseX, data->DisperseY, data->DisperseZ, 0.0f);
    InitVel = t4Vector(data->VelX, data->VelY, data->VelZ, 0.0f);
    if (collide) {
        InitVel += collide->Direct * fabsf(collide->Vel) * data->VelScale;
    }
    Instance->m_iFlags = (Instance->m_iFlags & ~2) | 4;
    Instance->m_iFlags &= ~0x60;
    init();
}
#endif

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
        float vx = frandScaled(Disperse.x) * (1.0f / (float)cAppMan::TheAppMan->TimerHz);
        if (BXrand() & 1) {
            vx = -vx;
        }
        float vy = frandScaled(Disperse.y) * (1.0f / (float)cAppMan::TheAppMan->TimerHz);
        if (BXrand() & 1) {
            vy = -vy;
        }
        float vz = frandScaled(Disperse.z) * (1.0f / (float)cAppMan::TheAppMan->TimerHz);
        Vel[j] = InitVel * cAppMan::TheAppMan->TimerPeriod;
        Vel[j] += t4Vector(vx, vy, vz, 0.0f);
    }
}
#endif

INCLUDE_ASM("object/meshanimnode", update__13cMeshAnimNode);
#ifdef SKIP_ASM
// Counts the life down (expiring at zero), then spins each mesh about its axis and lets it fall.
void cMeshAnimNode::update()
{
    if (Life > 0.0f) {
        Life -= cAppMan::TheAppMan->TimerPeriod;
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
            tquat& rotation = Qrot[i];
            rotation = rotation * tQuaternion(cosHalf, sinHalf * Axis[i].x, sinHalf * Axis[i].y, sinHalf * Axis[i].z);
            rotation.normalize();
        }
        for (int i = 0; i < model->m_iNumMeshes; i++) {
            Pos[i] += Vel[i];
            Vel[i] += t4Vector(0.0f, 0.0f, Drag * -980.0f * cAppMan::TheAppMan->TimerPeriod, 0.0f);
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
#ifdef SKIP_ASM
// 96.33%, see docs/problematic_functions.md.
// Draws each mesh at its own place and rotation once all of the model's textures are loaded; it fades out over the
// last FadeTime of its life.
void cMeshAnimNode::render()
{
    if (Life <= 0.0f) {
        return;
    }
    int numMaterials =
        reinterpret_cast<const tMaterialBlockRecord*>(Instance->m_pModel->m_MaterialBlock)->m_iNumMaterials;
    for (int i = 0; i < numMaterials; i++) {
        const tMaterialBlockRecord* block = reinterpret_cast<const tMaterialBlockRecord*>(Instance->m_MaterialBlock);
        tResourceID id;
        id.m_Section = 0xFF;
        id.m_Index = block->m_Materials[i].m_pMaterial->m_sTexture;
        if (!cWorld::getTheWorld()->isValidResouce(kBxStreamData_Image, id)) {
            return;
        }
    }
    t4Matrix mats[24];
    for (int j = 0; j < Instance->m_pModel->m_iNumMeshes; j++) {
        Qrot[j].matrix(mats[j]);
        mats[j].setOffset(Pos[j]);
    }
    float alpha = 1.0f;
    if (0.0f <= FadeTime && Life <= FadeTime) {
        alpha = Life;
    }
    D_004A5B80->RenderModel(
        Instance, reinterpret_cast<const tMaterialBlockRecord*>(Instance->m_MaterialBlock), t4Matrix::Identity, alpha,
        mats, 0, 0x420);
}
#endif

INCLUDE_ASM("object/meshanimnode", writeToReplayFrame__13cMeshAnimNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cMeshAnimNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cInstanceNode::writeToReplayFrame(data);
    const cMeshAnimNodeState* state = this;
    data->write(reinterpret_cast<const char*>(state), sizeof(cMeshAnimNodeState));
}
#endif

