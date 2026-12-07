#include "common.h"
#include "object/railmodifier.h"
#include "object/physicsmodifier.h"
#include "object/transformmodifier.h"
#include "object/effectmodifier.h"
#include "object/movenode.h"
#include "object/modifierblock.h"
#include "object/splinemodifier.h"
#include "object/magnetmodifier.h"
#include "object/parentmodifier.h"
#include "object/rollermodifier.h"
#include "bx/memman.h"
#include "bx/appman.h"
#include "replay/frameptr.h"
#include "util/objectinterface.h"
#include "intersect/bxnash.h"
#include "render/graphicsman.h"
#include "world/worldcache.h"
#include "object/avasplinemodifier.h"
#include "visualfx/avalanche.h"

#ifdef SKIP_ASM
// Inline in the PSP build (defined here because movenode.h only forward-declares tModifierBlock).
inline cTransformModifier* cMoveNode::getTransformModifier() const
{
    if (ModifierBlock) {
        return ModifierBlock->getTransformModifier();
    }
    return 0;
}
#endif

#ifdef SKIP_ASM
inline bool cMoveNode::hasTextureMat() const
{
    return ModifierBlock && ModifierBlock->UVScroll;
}

inline const t4Matrix* cMoveNode::getTextureMat(t4Matrix& mat) const
{
    return hasTextureMat() ? ModifierBlock->getTextureMat(mat) : 0;
}

inline bool cMoveNode::hasMaterialBlock() const
{
    return ModifierBlock && ModifierBlock->TexFlip;
}

inline const tMaterialBlockRecord* cMoveNode::getMaterialBlock() const
{
    return hasMaterialBlock() ? ModifierBlock->getMaterialBlock()
                              : reinterpret_cast<const tMaterialBlockRecord*>(Instance->m_MaterialBlock);
}
#endif

INCLUDE_ASM("object/movenode", __9cMoveNodei12tObjNodeTypeP15tInstanceRecord);
#ifdef SKIP_ASM
cMoveNode::cMoveNode(const int id, tObjNodeType type, tInstanceRecord* instance)
    : cInstanceNode(id, type, instance)
{
    ModifierBlock = 0;
    Debounce = 0;
    Fade = 1.0f;
    TransferHack = false;
    setRootTransformDirty();
}
#endif

INCLUDE_ASM("object/movenode", __9cMoveNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cMoveNode::cMoveNode(const int id, cBxReplayFrame* data)
    : cInstanceNode(id, data)
{
    ModifierBlock = 0;
    data->read(reinterpret_cast<char*>(&Debounce), 4);
    data->read(reinterpret_cast<char*>(&Fade), 4);
    data->read(reinterpret_cast<char*>(&TransferHack), 4);
    bool hasModifierBlock;
    data->read(reinterpret_cast<char*>(&hasModifierBlock), 4);
    if (hasModifierBlock) {
        addModifierBlock();
        ModifierBlock->readFromReplayFrame(data);
    }
    setupOverlapSystem();
    setRootTransformDirty();
}
#endif

INCLUDE_ASM("object/movenode", _$_9cMoveNode);
#ifdef SKIP_ASM
cMoveNode::~cMoveNode()
{
    restoreOverlapSystem();
    delete ModifierBlock;
}
#endif

INCLUDE_ASM("object/movenode", shouldRebound__9cMoveNode);
#ifdef SKIP_ASM
bool cMoveNode::shouldRebound()
{
    if (ModifierBlock) {
        cTransformModifier* transform = ModifierBlock->getTransformModifier();
        if (transform) {
            return transform->shouldRebound();
        }
    }
    return true;
}
#endif

INCLUDE_ASM("object/movenode", addModifierBlock__9cMoveNode);
#ifdef SKIP_ASM
void cMoveNode::addModifierBlock()
{
    ModifierBlock = new ("ModifierBlock", 0x20000000, 0) tModifierBlock;
}
#endif

INCLUDE_ASM("object/movenode", addTransformModifier__9cMoveNodeP18cTransformModifier);
#ifdef SKIP_ASM
// Swaps in a new root transform, with the overlap system taken down while it changes. The instance flag
// 0x20 is cleared and 0x40 set (their names aren't known yet).
void cMoveNode::addTransformModifier(cTransformModifier* modifier)
{
    restoreOverlapSystem();
    if (ModifierBlock == 0) {
        addModifierBlock();
    } else {
        ModifierBlock->remTransformModifier();
    }
    ModifierBlock->RootTransform = modifier;
    setupOverlapSystem();
    Instance->m_iFlags = (Instance->m_iFlags & ~0x20u) | 0x40;
}
#endif

INCLUDE_ASM("object/movenode", addUVScrollModifier__9cMoveNodeP17cUVScrollModifier);
#ifdef SKIP_ASM
// A node has at most one: an existing one is removed first.
void cMoveNode::addUVScrollModifier(cUVScrollModifier* modifier)
{
    if (ModifierBlock == 0) {
        addModifierBlock();
    } else {
        ModifierBlock->remUVScrollModifier();
    }
    ModifierBlock->UVScroll = modifier;
}
#endif

INCLUDE_ASM("object/movenode", addTexFlipModifier__9cMoveNodeP16cTexFlipModifier);
#ifdef SKIP_ASM
// A node has at most one: an existing one is removed first.
void cMoveNode::addTexFlipModifier(cTexFlipModifier* modifier)
{
    if (ModifierBlock == 0) {
        addModifierBlock();
    } else {
        ModifierBlock->remTexFlipModifier();
    }
    ModifierBlock->TexFlip = modifier;
}
#endif

INCLUDE_ASM("object/movenode", addPhysicsModifier__9cMoveNodeP16cPhysicsModifier);
#ifdef SKIP_ASM
// A node has at most one: an existing one is removed first.
void cMoveNode::addPhysicsModifier(cPhysicsModifier* modifier)
{
    if (ModifierBlock == 0) {
        addModifierBlock();
    } else {
        ModifierBlock->remPhysicsModifier();
    }
    ModifierBlock->Physics = modifier;
}
#endif

INCLUDE_ASM("object/movenode", addEffectModifier__9cMoveNodeP15cEffectModifier);
#ifdef SKIP_ASM
void cMoveNode::addEffectModifier(cEffectModifier* modifier)
{
    if (ModifierBlock == 0) {
        addModifierBlock();
    }
    ModifierBlock->Effect.add(modifier);
}
#endif

INCLUDE_ASM("object/movenode", addRailModifier__9cMoveNodeP13cRailModifier);
#ifdef SKIP_ASM
void cMoveNode::addRailModifier(cRailModifier* modifier)
{
    if (!ModifierBlock) {
        addModifierBlock();
    }
    ModifierBlock->Rail.add(modifier);
}
#endif

INCLUDE_ASM("object/movenode", preUpdateModifierBlock__9cMoveNode);
#ifdef SKIP_ASM
void cMoveNode::preUpdateModifierBlock()
{
    if (ModifierBlock) {
        ModifierBlock->preUpdate();
        if (ModifierBlock->isRootTransformDirty()) {
            Flags |= 1;
        }
    }
}
#endif

INCLUDE_ASM("object/movenode", postUpdateModifierBlock__9cMoveNode);
#ifdef SKIP_ASM
void cMoveNode::postUpdateModifierBlock()
{
    if (ModifierBlock != 0) {
        ModifierBlock->postUpdate();
    }
}
#endif

INCLUDE_ASM("object/movenode", onCollide__9cMoveNodePC12tCollideInfoPC14tIntersectInfoP6cBeing);
#ifdef SKIP_ASM
// The transform modifier takes the hit first and can reject the rider; the script then runs at most once
// per half second.
void cMoveNode::onCollide(const tCollideInfo* collide, const tIntersectInfo* intersect, cBeing* being)
{
    if (ModifierBlock && ModifierBlock->getTransformModifier()) {
        ModifierBlock->getTransformModifier()->collide(collide, intersect);
        cTransformModifier* modifier = ModifierBlock->getTransformModifier();
        if (!modifier->runCollide(cObjectInterface::getAIIndex(being))) {
            return;
        }
    }
    if (Debounce <= 0) {
        Debounce = cAppMan::getAppMan()->getTimerHz() / 2;
        runCollideScript(collide, intersect, being);
    }
}
#endif

INCLUDE_ASM("object/movenode", setDebounce__9cMoveNodef);
#ifdef SKIP_ASM
// Debounce is kept in timer ticks.
void cMoveNode::setDebounce(float time)
{
    Debounce = static_cast<int>(cAppMan::TheAppMan->TimerHz * time);
}
#endif

INCLUDE_ASM("object/movenode", addFade__9cMoveNodeRC12tAddFadeData);
#ifdef SKIP_ASM
void cMoveNode::addFade(const tAddFadeData& data)
{
    Fade = data.Fade;
}
#endif

INCLUDE_ASM("object/movenode", addDebounce__9cMoveNodeRC16tAddDebounceData);
#ifdef SKIP_ASM
void cMoveNode::addDebounce(const tAddDebounceData& data)
{
    setDebounce(data.Time);
}
#endif

INCLUDE_ASM("object/movenode", addPosition__9cMoveNodeRC8t4Vector);
#ifdef SKIP_ASM
void cMoveNode::addPosition(const t4Vector& position)
{
    addTransformModifier(new ("PositionModifier", 0x20000000, 0) cPositionModifier(position));
}
#endif

INCLUDE_ASM("object/movenode", addPosition__9cMoveNodeRC8t4Matrix);
#ifdef SKIP_ASM
void cMoveNode::addPosition(const t4Matrix& transform)
{
    addTransformModifier(new ("PositionModifier", 0x20000000, 0) cPositionModifier(transform));
}
#endif

INCLUDE_ASM("object/movenode", addParent__9cMoveNodeP15tInstanceRecordiRC8t4Vector);
#ifdef SKIP_ASM
void cMoveNode::addParent(tInstanceRecord* parent, int mesh, const t4Vector& offset)
{
    addTransformModifier(new ("ParentModifier", 0x20000000, 0) cParentModifier(parent, mesh, offset));
}
#endif

INCLUDE_ASM("object/movenode", addMagnet__9cMoveNodeRC8t4Matrixff);
#ifdef SKIP_ASM
void cMoveNode::addMagnet(const t4Matrix& transform, float radius, float strength)
{
    addTransformModifier(new ("MagnetModifier", 0x20000000, 0) cMagnetModifier(Instance, transform, radius, strength));
}
#endif

INCLUDE_ASM("object/movenode", addAvaSpline__9cMoveNodeP15tInstanceRecord);
#ifdef SKIP_ASM
// No spline modifier is added while cAvalanche::m_badCookie is set. The argument is unused.
void cMoveNode::addAvaSpline(tInstanceRecord* instance)
{
    if (!cAvalanche::m_badCookie) {
        addTransformModifier(new ("AvaSplineModifier", 0x20000000, 0) cAvaSplineModifier(Instance));
    }
}
#endif

INCLUDE_ASM("object/movenode", addSpline__9cMoveNodeRC14tAddSplineData);
#ifdef SKIP_ASM
void cMoveNode::addSpline(const tAddSplineData& data)
{
    addTransformModifier(new ("SplineModifier", 0x20000000, 0) cSplineModifier(data));
}
#endif

INCLUDE_ASM("object/movenode", addSpline__9cMoveNodeRC19tAddMultiSplineData);
#ifdef SKIP_ASM
void cMoveNode::addSpline(const tAddMultiSplineData& data)
{
    addTransformModifier(new ("MultiSplineModifier", 0x20000000, 0) cMultiSplineModifier(data, Instance));
}
#endif

INCLUDE_ASM("object/movenode", addUVScroll__9cMoveNodeRC16tAddUVScrollData);
#ifdef SKIP_ASM
void cMoveNode::addUVScroll(const tAddUVScrollData& data)
{
    addUVScrollModifier(new ("UVScrollModifier", 0x20000000, 0) cUVScrollModifier(data));
}
#endif

INCLUDE_ASM("object/movenode", addTexFlip__9cMoveNodeRC15tAddTexFlipData);
#ifdef SKIP_ASM
void cMoveNode::addTexFlip(const tAddTexFlipData& data)
{
    addTexFlipModifier(new ("TexFlipModifier", 0x20000000, 0) cTexFlipModifier(data, Instance));
}
#endif

INCLUDE_ASM("object/movenode", addBoost__9cMoveNodeRC13tAddBoostData);
#ifdef SKIP_ASM
void cMoveNode::addBoost(const tAddBoostData& data)
{
    addPhysicsModifier(new ("BoostModifier", 0x20000000, 0) cBoostModifier(data, Instance));
}
#endif

INCLUDE_ASM("object/movenode", addParticle__9cMoveNodeP16tAddParticleData);
#ifdef SKIP_ASM
// tAddParticleData starts with the fields of tParticleData (PSP layouts), and the modifier takes it as one.
void cMoveNode::addParticle(tAddParticleData* data)
{
    addEffectModifier(new ("ParticleModifier", 0x20000000, 0) cParticleModifier(reinterpret_cast<tParticleData*>(data), Instance));
}
#endif

INCLUDE_ASM("object/movenode", addDynamicParticle__9cMoveNodeP13tParticleDataiRC8t4Vector);
#ifdef SKIP_ASM
// The data is freed here when the model has no such mesh; otherwise the modifier takes it over.
void cMoveNode::addDynamicParticle(tParticleData* data, int mesh, const t4Vector& offset)
{
    if (mesh < 0 || mesh >= Instance->m_pModel->m_iNumMeshes) {
        delete data;
        return;
    }
    addEffectModifier(new ("DynamicParticleModifier", 0x20000000, 0)
                          cDynamicParticleModifier(data, Instance, mesh, offset));
}
#endif

INCLUDE_ASM("object/movenode", addRoller__9cMoveNodeRC14tAddRollerDataPC14tIntersectInfoPC12tCollideInfo);
#ifdef SKIP_ASM
void cMoveNode::addRoller(const tAddRollerData& data, const tIntersectInfo* intersect, const tCollideInfo* collide)
{
    addTransformModifier(new ("RollerModifier", 0x20000000, 0) cRollerModifier(data, intersect, collide));
}
#endif

INCLUDE_ASM("object/movenode", addRail__9cMoveNodeRC12tAddRailData);
#ifdef SKIP_ASM
// A rail already attached from the same spline isn't added again.
void cMoveNode::addRail(const tAddRailData& data)
{
    if (ModifierBlock && ModifierBlock->findRail(data.SplineId))
    {
        return;
    }
    addRailModifier(new ("RailModifier", 0x20000000, 0) cRailModifier(data, Instance));
}
#endif

INCLUDE_ASM("object/movenode", addHalo__9cMoveNodeRC12tAddHaloData);
#ifdef SKIP_ASM
void cMoveNode::addHalo(const tAddHaloData& data)
{
    addEffectModifier(new ("HaloModifier", 0x20000000, 0) cHaloModifier(data, Instance));
}
#endif

INCLUDE_ASM("object/movenode", transferFromOld__9cMoveNodeP13cInstanceNode);
#ifdef SKIP_ASM
// Takes over from the instance's old node. Unless that node never moved the instance, its current transform
// is kept as a fixed position. Deleting the old node must not change the instance's flags.
void cMoveNode::transferFromOld(cInstanceNode* oldNode)
{
    if (oldNode) {
        if (oldNode->isMoveNode()) {
            transferEffectModifier(static_cast<cMoveNode*>(oldNode));
        }
        const t4Matrix* root = oldNode->getRootTransform();
        if (root == &Instance->m_fmTransform) {
            delete oldNode;
            return;
        }
        t4Matrix transform;
        transform = *root;
        int flags = Instance->m_iFlags;
        delete oldNode;
        Instance->m_iFlags = flags;
        addPosition(transform);
        TransferHack = true;
        updateOverlapSystem();
    }
}
#endif

INCLUDE_ASM("object/movenode", transferEffectModifier__9cMoveNodeP9cMoveNode);
#ifdef SKIP_ASM
// Moves the other node's effect modifiers to this node.
void cMoveNode::transferEffectModifier(cMoveNode* node)
{
    if (node->ModifierBlock) {
        if (!ModifierBlock) {
            addModifierBlock();
        }
        ModifierBlock->transferEffectModifier(node->ModifierBlock->Effect);
    }
}
#endif

INCLUDE_ASM("object/movenode", getRootTransform__9cMoveNode);
#ifdef SKIP_ASM
// The transform modifier's root transform if there is one, else the instance's own.
const t4Matrix* cMoveNode::getRootTransform()
{
    cTransformModifier* modifier = getTransformModifier();
    if (modifier) {
        return modifier->getRootTransform();
    }
    return &Instance->m_fmTransform;
}
#endif

INCLUDE_ASM("object/movenode", getInstAnimMats__9cMoveNodeP15tInstanceRecord);
#ifdef SKIP_ASM
// The transform modifier's matrices if it has any for this instance, else the node's own.
const t4Matrix* cMoveNode::getInstAnimMats(tInstanceRecord* instance)
{
    cTransformModifier* modifier = getTransformModifier();
    if (modifier)
    {
        const t4Matrix* mats = modifier->getAnimMats(instance);
        if (mats)
        {
            return mats;
        }
    }
    return getAnimMats();
}
#endif

INCLUDE_ASM("object/movenode", getRootTransform__9cMoveNodeP15tInstanceRecord);
#ifdef SKIP_ASM
// The transform modifier's transform for this instance, or its own root transform; else the instance's own.
const t4Matrix* cMoveNode::getRootTransform(tInstanceRecord* instance)
{
    cTransformModifier* modifier = getTransformModifier();
    if (modifier) {
        const t4Matrix* transform = modifier->getRootTransform(instance);
        if (transform) {
            return transform;
        }
        return modifier->getRootTransform();
    }
    return &Instance->m_fmTransform;
}
#endif

INCLUDE_ASM("object/movenode", update__9cMoveNode);
#ifdef SKIP_ASM
void cMoveNode::update()
{
    if (Debounce > 0) {
        Debounce--;
    }
    // Once nothing focuses on it, the node goes unless its script keeps it.
    if (hasFocusCount() && getFocusCount() <= 0 && !runOnLoseFocusScript()) {
        loseFocus();
        return;
    }
    preUpdateModifierBlock();
    if (updateNode()) {
        postUpdateModifierBlock();
        if (ModifierBlock && ModifierBlock->isComplete()) {
            ModifierBlock->clearComplete();
            expire(true);
        }
    }
}
#endif

INCLUDE_ASM("object/movenode", render__9cMoveNode);
#ifdef SKIP_ASM
// Runs the modifiers, then draws the model unless it is hidden, off screen or occluded (PSP statement order; the
// PSP build's collision-volume display is left out of the PS2 build).
void cMoveNode::render()
{
    if (!cWorld::getTheWorld()->isValid(Instance)) {
        return;
    }
    int flags = 0;
    cGraphicsMan* graphics = D_004A5B80;
    if (ModifierBlock) {
        ModifierBlock->render();
        if (ModifierBlock->getTransformModifier() && ModifierBlock->getTransformModifier()->getTransformType() == 7) {
            flags |= 0x2000;
        }
    }
    if (!(Instance->m_iFlags & 4)) {
        return;
    }
    if (TransferHack) {
        return;
    }
    bool hasBox = hasBoundBox();
    int clip;
    if (hasBox) {
        const tBoundBox* box = getBoundBox();
        clip = graphics->ClipBoundBox(box->MinPoint, box->MaxPoint, graphics->GetNetMatrix());
    } else {
        clip = graphics->ClipBoundBox(t4Vector(Instance->m_fvMin, 1.0f), t4Vector(Instance->m_fvMax, 1.0f),
                                      graphics->GetNetMatrix());
    }
    if (clip == 1) {
        return;
    }
    flags |= 0x400;
    if (clip) {
        flags |= 0x20;
    }
    if (!hasBox && cObjectInterface::isSphereOccluded(Instance->m_fvBSphere)) {
        return;
    }
    const t4Matrix* textureMat = 0;
    const t4Matrix* animMats;
    const t4Matrix* root;
    if (hasAnimMats()) {
        animMats = getAnimMats();
        root = &t4Matrix::Identity;
    } else {
        animMats = 0;
        root = getRootTransform();
    }
    t4Matrix mat;
    if (hasTextureMat()) {
        textureMat = getTextureMat(mat);
        flags |= 2;
    }
    const tMaterialBlockRecord* materials = hasMaterialBlock()
        ? getMaterialBlock()
        : reinterpret_cast<const tMaterialBlockRecord*>(Instance->m_MaterialBlock);
    graphics->RenderModel(Instance, materials, *root, Fade, animMats, textureMat, flags);
}
#endif

INCLUDE_ASM("object/movenode", renderModel__9cMoveNodePC8t4Matrixi);
#ifdef SKIP_ASM
// Draws the instance's model with the given animation matrices, using the modifiers' material block and
// texture matrix when there are any (draw flag 2 for the matrix).
void cMoveNode::renderModel(const t4Matrix* animMats, int flags)
{
    if (!cWorld::getTheWorld()->isValid(Instance)) {
        return;
    }
    const t4Matrix* textureMat = 0;
    cGraphicsMan* graphics = D_004A5B80;
    t4Matrix mat;
    if (hasTextureMat()) {
        textureMat = getTextureMat(mat);
        flags |= 2;
    }
    const tMaterialBlockRecord* materials = hasMaterialBlock()
        ? getMaterialBlock()
        : reinterpret_cast<const tMaterialBlockRecord*>(Instance->m_MaterialBlock);
    graphics->RenderModel(Instance, materials, t4Matrix::Identity, Fade, animMats, textureMat, flags);
}
#endif

INCLUDE_ASM("object/movenode", setupOverlapSystem__9cMoveNode);
#ifdef SKIP_ASM
// Gives the modifier block the instance's bound box and radius, if it has a transform modifier.
void cMoveNode::setupOverlapSystem()
{
    if (getTransformModifier()) {
        tBoundBox box;
        float radius;
        getBoundBoxInfo(box, radius);
        ModifierBlock->setBoundBox(box);
        ModifierBlock->setRadius(radius);
    }
}
#endif

INCLUDE_ASM("object/movenode", restoreOverlapSystem__9cMoveNode);
#ifdef SKIP_ASM
// With a transform modifier, gives the modifier block the instance's own bounding box again and moves the
// instance to match in the collision octree.
void cMoveNode::restoreOverlapSystem()
{
    if (getTransformModifier()) {
        tBoundBox box;
        tBoundBox oldBox = *ModifierBlock->getBoundBox();
        t4Vector point;
        point.x = Instance->m_fvMin.x;
        point.y = Instance->m_fvMin.y;
        point.z = Instance->m_fvMin.z;
        point.w = 1.0f;
        box.MinPoint = point;
        point.x = Instance->m_fvMax.x;
        point.y = Instance->m_fvMax.y;
        point.z = Instance->m_fvMax.z;
        box.MaxPoint = point;
        ModifierBlock->setBoundBox(box);
        nash::Node* node = reinterpret_cast<nash::Node*>(Instance); // starts with the node's links
        cObjectInterface::getNash()->movenode(nash::instance, node, box, oldBox);
    }
}
#endif

INCLUDE_ASM("object/movenode", updateOverlapSystem__9cMoveNode);
#ifdef SKIP_ASM
// With a transform modifier, fits the modifier block's bound box around the node's position, moves the
// instance to match in the collision octree and lets the modifier update.
void cMoveNode::updateOverlapSystem()
{
    cTransformModifier* transform = getTransformModifier();
    if (transform) {
        tBoundBox box;
        tBoundBox oldBox = *ModifierBlock->getBoundBox();
        float radius = ModifierBlock->getRadius();
        t4Vector extent;
        extent.x = radius;
        extent.y = radius;
        extent.z = radius;
        extent.w = 0.0f;
        box.MinPoint = getRootTransform()->getOffset() - extent;
        box.MaxPoint = getRootTransform()->getOffset() + extent;
        ModifierBlock->setBoundBox(box);
        nash::Node* node = reinterpret_cast<nash::Node*>(Instance); // starts with the node's links
        cObjectInterface::getNash()->movenode(nash::instance, node, box, oldBox);
        transform->updateOverlapSystem();
    }
}
#endif

INCLUDE_ASM("object/movenode", hasBoundBox__9cMoveNode);
#ifdef SKIP_ASM
bool cMoveNode::hasBoundBox()
{
    if (ModifierBlock != 0) {
        return ModifierBlock->getBoundBox() != 0;
    }
    return false;
}
#endif

INCLUDE_ASM("object/movenode", getBoundBox__C9cMoveNode);
#ifdef SKIP_ASM
const tBoundBox* cMoveNode::getBoundBox() const
{
    if (ModifierBlock != 0) {
        return ModifierBlock->getBoundBox();
    }
    return 0;
}
#endif

INCLUDE_ASM("object/movenode", hasIntersect__C9cMoveNode);
#ifdef SKIP_ASM
bool cMoveNode::hasIntersect() const
{
    if (ModifierBlock) {
        cTransformModifier* transform = ModifierBlock->getTransformModifier();
        if (transform) {
            return transform->hasIntersect();
        }
    }
    return false;
}
#endif

INCLUDE_ASM("object/movenode", intersect__9cMoveNodeR19cWorldIntersectTypeP14tIntersectInfoii);
#ifdef SKIP_ASM
int cMoveNode::intersect(cWorldIntersectType& type, tIntersectInfo* info, int mesh, int flags)
{
    if (ModifierBlock) {
        cTransformModifier* transform = ModifierBlock->getTransformModifier();
        if (transform) {
            return transform->intersect(type, info, mesh, flags);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("object/movenode", applyForce__9cMoveNodeRC14tIntersectInfoRC8t4Vector);
#ifdef SKIP_ASM
void cMoveNode::applyForce(const tIntersectInfo& info, const t4Vector& force)
{
    if (ModifierBlock != 0) {
        ModifierBlock->applyForce(info, force);
    }
}
#endif

INCLUDE_ASM("object/movenode", updateIntersectInfo__9cMoveNodeR14tIntersectInfo);
#ifdef SKIP_ASM
void cMoveNode::updateIntersectInfo(tIntersectInfo& info)
{
    if (ModifierBlock) {
        ModifierBlock->updateIntersectInfo(info);
    }
}
#endif

INCLUDE_ASM("object/movenode", signal__9cMoveNodeif);
#ifdef SKIP_ASM
// Passes the signal on to the modifiers (the PSP build also calls cInstanceNode::signal).
void cMoveNode::signal(int signal, float value)
{
    if (ModifierBlock != 0) {
        ModifierBlock->signal(signal, value);
    }
}
#endif

INCLUDE_ASM("object/movenode", writeToReplayFrame__9cMoveNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cMoveNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cInstanceNode::writeToReplayFrame(data);
    data->write(reinterpret_cast<const char*>(&Debounce), sizeof(Debounce));
    data->write(reinterpret_cast<const char*>(&Fade), sizeof(Fade));
    data->write(reinterpret_cast<const char*>(&TransferHack), sizeof(TransferHack));
    bool hasModifierBlock = ModifierBlock != 0;
    data->write(reinterpret_cast<const char*>(&hasModifierBlock), sizeof(hasModifierBlock));
    if (ModifierBlock) {
        ModifierBlock->writeToReplayFrame(data);
    }
}
#endif

INCLUDE_ASM("object/movenode", hasFocusCount__C9cMoveNode);
#ifdef SKIP_ASM
// Whether the node is moved by a multi-spline modifier, which keeps a focus count.
bool cMoveNode::hasFocusCount() const
{
    if (ModifierBlock && ModifierBlock->getTransformModifier()
        && ModifierBlock->getTransformModifier()->getTransformType() == 2) {
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("object/movenode", incFocusCount__9cMoveNodeP15tInstanceRecord);
#ifdef SKIP_ASM
// Only a node moved along several splines counts focus.
int cMoveNode::incFocusCount(tInstanceRecord* instance)
{
    if (ModifierBlock) {
        cTransformModifier* transform = ModifierBlock->getTransformModifier();
        if (transform && transform->getTransformType() == 2) { // a multi-spline modifier
            return static_cast<cMultiSplineModifier*>(ModifierBlock->getTransformModifier())->incFocusCount(instance);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("object/movenode", decFocusCount__9cMoveNodeP15tInstanceRecord);
#ifdef SKIP_ASM
// The new count of a multi-spline modifier, or 0 for any other node.
int cMoveNode::decFocusCount(tInstanceRecord* instance)
{
    if (ModifierBlock) {
        cTransformModifier* transform = ModifierBlock->getTransformModifier();
        if (transform && transform->getTransformType() == 2) { // a multi-spline modifier
            return static_cast<cMultiSplineModifier*>(ModifierBlock->getTransformModifier())->decFocusCount(instance);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("object/movenode", getFocusCount__C9cMoveNode);
#ifdef SKIP_ASM
// The focus count of a multi-spline modifier, or 0 for any other node.
int cMoveNode::getFocusCount() const
{
    if (ModifierBlock && ModifierBlock->getTransformModifier()
        && ModifierBlock->getTransformModifier()->getTransformType() == 2) {
        return static_cast<cMultiSplineModifier*>(ModifierBlock->getTransformModifier())->getFocusCount();
    }
    return 0;
}
#endif

INCLUDE_ASM("object/movenode", __11cObjectNodeiP15tInstanceRecordib);
#ifdef SKIP_ASM
cObjectNode::cObjectNode(const int id, tInstanceRecord* instance, int solid, bool forceVisible)
    : cMoveNode(id, static_cast<tObjNodeType>(0x11), instance)
{
    // forceVisible, or both low flags set, makes the instance visible (flag 4 instead of 2).
    if (forceVisible || (Instance->m_iFlags & 3) == 3) {
        Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
    }
    if (solid) {
        Instance->m_iFlags = (Instance->m_iFlags & ~0x40u) | 0x20;
    }
}
#endif

INCLUDE_ASM("object/movenode", __11cObjectNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cObjectNode::cObjectNode(const int id, cBxReplayFrame* data)
    : cMoveNode(id, data)
{
}
#endif

INCLUDE_ASM("object/movenode", writeToReplayFrame__11cObjectNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cObjectNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cMoveNode::writeToReplayFrame(data);
}
#endif

INCLUDE_ASM("object/movenode", __17cPositionModifierRC8t4Vector);
#ifdef SKIP_ASM
cPositionModifier::cPositionModifier(const t4Vector& position)
{
    Offset = position;
    Transform.setIdentity();
    // t4mat::setOffset in the PSP build: the translation row. As a t4Matrix method it stops matching.
    reinterpret_cast<t4Vector&>(Transform.Unknown00[3][0]) = Offset;
    RootTransformDirty = true;
}
#endif

INCLUDE_ASM("object/movenode", __17cPositionModifierRC8t4Matrix);
#ifdef SKIP_ASM
cPositionModifier::cPositionModifier(const t4Matrix& transform)
{
    t4Vector offset = reinterpret_cast<const t4Vector&>(transform.Unknown00[3]);
    Offset = offset;
    Transform = transform;
    RootTransformDirty = true;
}
#endif

INCLUDE_ASM("object/movenode", __17cPositionModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
// Only the state is saved: the matrix starts from the identity and is rebuilt.
cPositionModifier::cPositionModifier(cBxReplayFrame* data)
{
    data->read(reinterpret_cast<char*>(static_cast<cPositionModifierState*>(this)), sizeof(cPositionModifierState));
    Transform = t4Matrix::Identity;
    RootTransformDirty = true;
}
#endif

INCLUDE_RODATA("object/movenode", D_0048E9D8);

INCLUDE_RODATA("object/movenode", D_0048E9E8);

