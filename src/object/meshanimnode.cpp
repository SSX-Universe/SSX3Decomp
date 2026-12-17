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
// Sets up the flying pieces of an instance: each mesh starts at its place in the world (under the parent node,
// or under the root instance data names) and gets its pose, then init picks the spins and velocities.
cMeshAnimNode::cMeshAnimNode(const int bucket, tInstanceRecord* pInstance, tMakeMeshAnimData* mdata,
                              const tCollideInfo* tc, cInstanceNode* pOldNode)
    : cInstanceNode(bucket, ATYPE_MESHANIM, pInstance)
{
    Type = mdata->Type;
    Life = mdata->Life;
    FadeTime = mdata->FadeTime;
    Drag = mdata->Drag;
    AngVel = deg2rad(mdata->AngVel) * cObjectInterface::getUpdateTime();

    tModelRecord* pModel = Instance->m_Model.m_pModel;
    t4Matrix local[24];
    const t4Matrix* rootMat = &Instance->m_fmTransform;
    const t4Matrix* mats = local;
    cInstanceNode* root = pOldNode;
    if (mdata->RootInstId != tResourceID::Invalid()) {
        tInstanceRecord* rootInst = cObjectInterface::getWorld()->getInstanceResource(mdata->RootInstId);
        if (rootInst && rootInst->m_pActiveNode) {
            root = rootInst->m_pActiveNode;
        }
    }
    if (root) {
        rootMat = root->getRootTransform();
        if (root->hasAnimMats()) {
            mats = root->getAnimMats();
            if (mdata->RootMesh != -1) {
                rootMat = &mats[mdata->RootMesh];
                mats = local;
            }
        }
    }
    if (mats == local) {
        tMeshHeirarchyRecord* mesh = reinterpret_cast<tMeshHeirarchyRecord*>(pModel->m_MeshHeirarchy);
        t4Vector scale(Instance->m_fScale, Instance->m_fScale, Instance->m_fScale, 1.0f);
        for (int i = 0; i < pModel->m_iNumMeshes; i++, mesh++) {
            if (mesh->m_iParentID != -1) {
                local[i] = animscalemult(local[mesh->m_iParentID], *mesh->m_MeshMatrix.m_pMatrix, scale);
            } else {
                local[i] = animscalemult(*rootMat, *mesh->m_MeshMatrix.m_pMatrix, scale);
            }
        }
    }
    for (int i = 0; i < pModel->m_iNumMeshes; i++) {
        tPose pose(mats[i]);
        Qrot[i] = *reinterpret_cast<tQuaternion*>(&pose.Q);
        Pos[i] = pose.P;
    }
    if (pOldNode) {
        delete pOldNode;
    }
    Disperse = t4Vector(mdata->DisperseX, mdata->DisperseY, mdata->DisperseZ, 0.0f);
    InitVel = t4Vector(mdata->VelX, mdata->VelY, mdata->VelZ, 0.0f);
    if (tc) {
        InitVel += tc->Direct * fabsf(tc->Vel) * mdata->VelScale;
    }
    Instance->m_iFlags = (Instance->m_iFlags & ~2U) | 4;
    Instance->m_iFlags &= ~0x60U;
    init();
}
#endif

INCLUDE_ASM("object/meshanimnode", __13cMeshAnimNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cMeshAnimNode::cMeshAnimNode(const int bucket, cBxReplayFrame* data) : cInstanceNode(bucket, data)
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
    tModelRecord* pModel = Instance->m_Model.m_pModel;
    for (int i = 0; i < pModel->m_iNumMeshes; i++) {
        Angle[i] = AngVel * frand(0.5f, 1.0f);
        Axis[i] = t4Vector(frand(-1.0f, 1.0f), frand(-1.0f, 1.0f), frand(-1.0f, 1.0f), 0.0f);
        Axis[i] = !Axis[i];
    }
    for (int j = 0; j < pModel->m_iNumMeshes; j++) {
        float vx = frandScaled(Disperse.Vector.X) * (1.0f / (float)cAppMan::TheAppMan->TimerHz);
        if (BXrand() & 1) {
            vx = -vx;
        }
        float vy = frandScaled(Disperse.Vector.Y) * (1.0f / (float)cAppMan::TheAppMan->TimerHz);
        if (BXrand() & 1) {
            vy = -vy;
        }
        float vz = frandScaled(Disperse.Vector.Z) * (1.0f / (float)cAppMan::TheAppMan->TimerHz);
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
        tModelRecord* model = Instance->m_Model.m_pModel;
        for (int i = 0; i < model->m_iNumMeshes; i++) {
            float sinHalf;
            float cosHalf;
            EA::Math::fSinCos(Angle[i] * 0.5f, sinHalf, cosHalf);
            tquat& rotation = Qrot[i];
            rotation = rotation * tQuaternion(cosHalf, sinHalf * Axis[i].Vector.X, sinHalf * Axis[i].Vector.Y, sinHalf * Axis[i].Vector.Z);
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
void cMeshAnimNode::expire(const bool runscript)
{
    if (runscript && runExpireScript()) {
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
// Draws each mesh at its own place and rotation once all of the model's textures are loaded; it fades out over the
// last FadeTime of its life.
void cMeshAnimNode::render()
{
    if (Life <= 0.0f) {
        return;
    }
    int numMaterials =
        reinterpret_cast<const tMaterialBlockRecord*>(Instance->m_Model.m_pModel->m_MaterialBlock)->m_iNumMaterials;
    for (int i = 0; i < numMaterials; i++) {
        const tMaterialBlockRecord* block = reinterpret_cast<const tMaterialBlockRecord*>(Instance->m_MaterialBlock);
        tResourceID id(0xFF, block->m_Materials[i].m_pMaterial->m_sTexture);
        if (!cWorld::getTheWorld()->isValidResouce(kBxStreamData_Image, id)) {
            return;
        }
    }
    t4Matrix mats[24];
    tModelRecord* model = Instance->m_Model.m_pModel;
    for (int j = 0; j < model->m_iNumMeshes; j++) {
        Qrot[j].matrix(mats[j]);
        mats[j].setOffset(Pos[j]);
    }
    float alpha = 1.0f;
    if (0.0f <= FadeTime && Life <= FadeTime) {
        alpha = Life;
    }
    GrMan->RenderModel(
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

