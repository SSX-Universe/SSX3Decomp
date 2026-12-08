#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "transformmodifier.h"
#endif
#include "object/transformmodifier.h"

// An inline destructor (object/transformmodifier.h); this is its out-of-line copy.
INCLUDE_ASM("_Unknown/cTransformModifier", _$_18cTransformModifier);

INCLUDE_ASM("_Unknown/cTransformModifier", update__18cTransformModifier);
#ifdef SKIP_ASM
void cTransformModifier::update()
{
}
#endif

INCLUDE_ASM("_Unknown/cTransformModifier", updateRootTransform__18cTransformModifier);
#ifdef SKIP_ASM
void cTransformModifier::updateRootTransform()
{
}
#endif

INCLUDE_ASM("_Unknown/cTransformModifier", postUpdate__18cTransformModifier);
#ifdef SKIP_ASM
void cTransformModifier::postUpdate() {}
#endif

INCLUDE_ASM("_Unknown/cTransformModifier", signal__18cTransformModifierif);
#ifdef SKIP_ASM
void cTransformModifier::signal(int, float) {}
#endif

INCLUDE_ASM("_Unknown/cTransformModifier", isComplete__18cTransformModifier);
#ifdef SKIP_ASM
bool cTransformModifier::isComplete()
{
    return false;
}
#endif

INCLUDE_ASM("_Unknown/cTransformModifier", clearComplete__18cTransformModifier);
#ifdef SKIP_ASM
void cTransformModifier::clearComplete() {}
#endif

INCLUDE_ASM("_Unknown/cTransformModifier", shouldRebound__18cTransformModifier);
#ifdef SKIP_ASM
bool cTransformModifier::shouldRebound()
{
    return true;
}
#endif

INCLUDE_ASM("_Unknown/cTransformModifier", runCollide__18cTransformModifieri);
#ifdef SKIP_ASM
bool cTransformModifier::runCollide(int)
{
    return true;
}
#endif

INCLUDE_ASM("_Unknown/cTransformModifier", collide__18cTransformModifierPC12tCollideInfoPC14tIntersectInfo);
#ifdef SKIP_ASM
void cTransformModifier::collide(const tCollideInfo *, const tIntersectInfo *) {}
#endif

INCLUDE_ASM("_Unknown/cTransformModifier", render__18cTransformModifier);
#ifdef SKIP_ASM
void cTransformModifier::render() {}
#endif

INCLUDE_ASM("_Unknown/cTransformModifier", getBoundBox__C18cTransformModifier);
#ifdef SKIP_ASM
const tBoundBox* cTransformModifier::getBoundBox() const
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/cTransformModifier", setBoundBox__18cTransformModifierRC9tBoundBox);
#ifdef SKIP_ASM
void cTransformModifier::setBoundBox(const tBoundBox& box)
{
}
#endif

INCLUDE_ASM("_Unknown/cTransformModifier", getRadius__C18cTransformModifier);
#ifdef SKIP_ASM
float cTransformModifier::getRadius() const
{
    return 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/cTransformModifier", setRadius__18cTransformModifierf);
#ifdef SKIP_ASM
void cTransformModifier::setRadius(float radius)
{
}
#endif

INCLUDE_ASM("_Unknown/cTransformModifier", getMesh__C18cTransformModifier);
#ifdef SKIP_ASM
int cTransformModifier::getMesh() const
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/cTransformModifier", isRootTransformDirty__C18cTransformModifier);
#ifdef SKIP_ASM
bool cTransformModifier::isRootTransformDirty() const
{
    return false;
}
#endif

INCLUDE_ASM("_Unknown/cTransformModifier", getRootTransform__18cTransformModifier);
#ifdef SKIP_ASM
const t4Matrix* cTransformModifier::getRootTransform()
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/cTransformModifier", getRootTransform__18cTransformModifierP15tInstanceRecord);
#ifdef SKIP_ASM
const t4Matrix* cTransformModifier::getRootTransform(tInstanceRecord* instance)
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/cTransformModifier", hasIntersect__C18cTransformModifier);
#ifdef SKIP_ASM
bool cTransformModifier::hasIntersect() const
{
    return false;
}
#endif

INCLUDE_ASM("_Unknown/cTransformModifier", intersect__18cTransformModifierR19cWorldIntersectTypeP14tIntersectInfoii);
#ifdef SKIP_ASM
int cTransformModifier::intersect(cWorldIntersectType& type, tIntersectInfo* info, int mesh, int flags)
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/cTransformModifier", updateIntersectInfo__18cTransformModifierR14tIntersectInfo);
#ifdef SKIP_ASM
void cTransformModifier::updateIntersectInfo(tIntersectInfo &) {}
#endif

INCLUDE_ASM("_Unknown/cTransformModifier", getAnimMats__18cTransformModifierP15tInstanceRecord);
#ifdef SKIP_ASM
const t4Matrix* cTransformModifier::getAnimMats(tInstanceRecord* instance)
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/cTransformModifier", updateOverlapSystem__18cTransformModifier);
#ifdef SKIP_ASM
void cTransformModifier::updateOverlapSystem() {}
#endif

INCLUDE_ASM("_Unknown/cTransformModifier", getParent__C18cTransformModifier);
#ifdef SKIP_ASM
cMoveNode* cTransformModifier::getParent() const
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/cTransformModifier", getTransformType__C18cTransformModifier);
#ifdef SKIP_ASM
int cTransformModifier::getTransformType() const
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/cTransformModifier", writeToReplayFrame__18cTransformModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
void cTransformModifier::writeToReplayFrame(cBxReplayFrame* frame)
{
}
#endif
