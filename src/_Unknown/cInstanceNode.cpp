#include "common.h"
#include "object/instancenode.h"

INCLUDE_ASM("_Unknown/cInstanceNode", update__13cInstanceNode);
#ifdef SKIP_ASM
void cInstanceNode::update()
{
    updateNode();
}
#endif

INCLUDE_ASM("_Unknown/cInstanceNode", updateNode__13cInstanceNode);
#ifdef SKIP_ASM
bool cInstanceNode::updateNode()
{
    return true;
}
#endif

INCLUDE_ASM("_Unknown/cInstanceNode", isMoveNode__13cInstanceNode);
#ifdef SKIP_ASM
bool cInstanceNode::isMoveNode()
{
    return false;
}
#endif

INCLUDE_ASM("_Unknown/cInstanceNode", getSectionId__13cInstanceNode);
#ifdef SKIP_ASM
unsigned int cInstanceNode::getSectionId()
{
    return Instance->m_RID.m_Section;
}
#endif

INCLUDE_ASM("_Unknown/cInstanceNode", isComplete__13cInstanceNode);
#ifdef SKIP_ASM
bool cInstanceNode::isComplete()
{
    return true;
}
#endif

INCLUDE_ASM("_Unknown/cInstanceNode", throwMe__13cInstanceNodeRC8t4Vector);
#ifdef SKIP_ASM
// Empty in the base class (slot name from the PSP vtable).
void cInstanceNode::throwMe(const t4Vector& velocity)
{
}
#endif

INCLUDE_ASM("_Unknown/cInstanceNode", getNodeState__13cInstanceNode);
#ifdef SKIP_ASM
void* cInstanceNode::getNodeState()
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/cInstanceNode", hasFocusCount__C13cInstanceNode);
#ifdef SKIP_ASM
bool cInstanceNode::hasFocusCount() const
{
    return false;
}
#endif

INCLUDE_ASM("_Unknown/cInstanceNode", incFocusCount__13cInstanceNodeP15tInstanceRecord);
#ifdef SKIP_ASM
int cInstanceNode::incFocusCount(tInstanceRecord* instance)
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/cInstanceNode", decFocusCount__13cInstanceNodeP15tInstanceRecord);
#ifdef SKIP_ASM
int cInstanceNode::decFocusCount(tInstanceRecord* instance)
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/cInstanceNode", getFocusCount__C13cInstanceNode);
#ifdef SKIP_ASM
int cInstanceNode::getFocusCount() const
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/cInstanceNode", getInstance__13cInstanceNode);
#ifdef SKIP_ASM
tInstanceRecord* cInstanceNode::getInstance()
{
    return Instance;
}
#endif

INCLUDE_ASM("_Unknown/cInstanceNode", getRootTransform__13cInstanceNode);
#ifdef SKIP_ASM
const t4Matrix* cInstanceNode::getRootTransform()
{
    return &Instance->m_fmTransform;
}
#endif

INCLUDE_ASM("_Unknown/cInstanceNode", getRootTransform__13cInstanceNodeP15tInstanceRecord);
#ifdef SKIP_ASM
// Ignores its argument: always the node's own instance.
const t4Matrix* cInstanceNode::getRootTransform(tInstanceRecord* instance)
{
    return &Instance->m_fmTransform;
}
#endif

INCLUDE_ASM("_Unknown/cInstanceNode", hasAnimMats__C13cInstanceNode);
#ifdef SKIP_ASM
bool cInstanceNode::hasAnimMats() const
{
    return false;
}
#endif

INCLUDE_ASM("_Unknown/cInstanceNode", getAnimMats__13cInstanceNode);
#ifdef SKIP_ASM
const t4Matrix* cInstanceNode::getAnimMats()
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/cInstanceNode", getInstAnimMats__13cInstanceNodeP15tInstanceRecord);
#ifdef SKIP_ASM
const t4Matrix* cInstanceNode::getInstAnimMats(tInstanceRecord* instance)
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/cInstanceNode", getAnimMat__13cInstanceNodei);
#ifdef SKIP_ASM
const t4Matrix* cInstanceNode::getAnimMat(int index)
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/cInstanceNode", getAnimFrame__C13cInstanceNode);
#ifdef SKIP_ASM
float cInstanceNode::getAnimFrame() const
{
    return 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/cInstanceNode", getAnimDir__C13cInstanceNode);
#ifdef SKIP_ASM
int cInstanceNode::getAnimDir() const
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/cInstanceNode", frameUpdateEvent__13cInstanceNodef);
#ifdef SKIP_ASM
int cInstanceNode::frameUpdateEvent(float frame)
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/cInstanceNode", signal__13cInstanceNodeif);
#ifdef SKIP_ASM
// Empty in the base class (slot name from the PSP vtable).
void cInstanceNode::signal(int signal, float value)
{
}
#endif

INCLUDE_ASM("_Unknown/cInstanceNode", makeActive__13cInstanceNode);
#ifdef SKIP_ASM
// Empty in the base class (slot name from the PSP vtable).
void cInstanceNode::makeActive()
{
}
#endif

INCLUDE_ASM("_Unknown/cInstanceNode", hasIntersect__C13cInstanceNode);
#ifdef SKIP_ASM
bool cInstanceNode::hasIntersect() const
{
    return false;
}
#endif

INCLUDE_ASM("_Unknown/cInstanceNode", intersect__13cInstanceNodeR19cWorldIntersectTypeP14tIntersectInfoii);
#ifdef SKIP_ASM
int cInstanceNode::intersect(cWorldIntersectType& type, tIntersectInfo* info, int mesh, int flags)
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/cInstanceNode", onCollide__13cInstanceNodePC12tCollideInfoPC14tIntersectInfoP6cBeing);
#ifdef SKIP_ASM
// Empty in the base class (slot name from the PSP vtable).
void cInstanceNode::onCollide(const tCollideInfo* collide, const tIntersectInfo* intersect, cBeing* being)
{
}
#endif

INCLUDE_ASM("_Unknown/cInstanceNode", setDebounce__13cInstanceNodef);
#ifdef SKIP_ASM
// Empty in the base class (slot name from the PSP vtable).
void cInstanceNode::setDebounce(float time)
{
}
#endif

INCLUDE_ASM("_Unknown/cInstanceNode", updateIntersectInfo__13cInstanceNodeR14tIntersectInfo);
#ifdef SKIP_ASM
// Empty in the base class (slot name from the PSP vtable).
void cInstanceNode::updateIntersectInfo(tIntersectInfo& info)
{
}
#endif

INCLUDE_ASM("_Unknown/cInstanceNode", applyForce__13cInstanceNodeRC14tIntersectInfoRC8t4Vector);
#ifdef SKIP_ASM
// Empty in the base class (slot name from the PSP vtable).
void cInstanceNode::applyForce(const tIntersectInfo& info, const t4Vector& force)
{
}
#endif

INCLUDE_ASM("_Unknown/cInstanceNode", hasBoundBox__13cInstanceNode);
#ifdef SKIP_ASM
bool cInstanceNode::hasBoundBox()
{
    return false;
}
#endif

INCLUDE_ASM("_Unknown/cInstanceNode", getBoundBox__C13cInstanceNode);
#ifdef SKIP_ASM
const tBoundBox* cInstanceNode::getBoundBox() const
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/cInstanceNode", isFlexRail__C13cInstanceNode);
#ifdef SKIP_ASM
bool cInstanceNode::isFlexRail() const
{
    return false;
}
#endif
