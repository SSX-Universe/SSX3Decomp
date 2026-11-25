#include "common.h"
#include "object/splinemodifier.h"
#include "object/movenode.h"
#include "util/objectinterface.h"

INCLUDE_ASM("object/splinemodifier", func_00359460);

INCLUDE_ASM("object/splinemodifier", cSplineModifier_cSplineModifier);

INCLUDE_ASM("object/splinemodifier", func_00359688);

INCLUDE_ASM("object/splinemodifier", func_00359698);

INCLUDE_ASM("object/splinemodifier", func_00359830);

INCLUDE_ASM("object/splinemodifier", func_00359CF8);

INCLUDE_ASM("object/splinemodifier", func_00359EB8);

INCLUDE_ASM("object/splinemodifier", func_00359F30);

INCLUDE_ASM("object/splinemodifier", __20cMultiSplineModifierRC19tAddMultiSplineDataP15tInstanceRecord);

INCLUDE_ASM("object/splinemodifier", __20cMultiSplineModifierP14cBxReplayFrame);

INCLUDE_ASM("object/splinemodifier", _$_20cMultiSplineModifier);

INCLUDE_ASM("object/splinemodifier", cMultiSplineModifier_allocNodes);

INCLUDE_ASM("object/splinemodifier", allocInstances__20cMultiSplineModifier);
#ifdef SKIP_ASM
void cMultiSplineModifier::allocInstances()
{
    for (int i = 0; i < NumModels; i++) {
        NodeInst[i] = cObjectInterface::getInstanceMan()->allocInstance();
    }
}
#endif

INCLUDE_ASM("object/splinemodifier", cMultiSplineModifier_setupNodes);

INCLUDE_ASM("object/splinemodifier", func_0035A550);

INCLUDE_ASM("object/splinemodifier", update__20cMultiSplineModifier);

INCLUDE_ASM("object/splinemodifier", updateRootTransform__20cMultiSplineModifier);
#ifdef SKIP_ASM
void cMultiSplineModifier::updateRootTransform()
{
    updateNodes();
}
#endif

INCLUDE_ASM("object/splinemodifier", cMultiSplineModifier_setupOverlapSystem);

INCLUDE_ASM("object/splinemodifier", func_0035A780);

INCLUDE_ASM("object/splinemodifier", updateOverlapSystem__20cMultiSplineModifier);

INCLUDE_ASM("object/splinemodifier", incFocusCount__20cMultiSplineModifierP15tInstanceRecord);
#ifdef SKIP_ASM
void cMultiSplineModifier::incFocusCount(tInstanceRecord* instance)
{
    FocusCount++;
}
#endif

INCLUDE_ASM("object/splinemodifier", decFocusCount__20cMultiSplineModifierP15tInstanceRecord);
#ifdef SKIP_ASM
void cMultiSplineModifier::decFocusCount(tInstanceRecord* instance)
{
    FocusCount--;
}
#endif

INCLUDE_ASM("object/splinemodifier", getRootTransform__20cMultiSplineModifierP15tInstanceRecord);

INCLUDE_ASM("object/splinemodifier", getAnimMats__20cMultiSplineModifierP15tInstanceRecord);

INCLUDE_ASM("object/splinemodifier", postUpdate__20cMultiSplineModifier);
#ifdef SKIP_ASM
// The instance's active node is always this modifier's cMoveNode.
void cMultiSplineModifier::postUpdate()
{
    static_cast<cMoveNode*>(Instance->m_pActiveNode)->updateRootTransform();
}
#endif

INCLUDE_ASM("object/splinemodifier", updateNodes__20cMultiSplineModifier);

INCLUDE_ASM("object/splinemodifier", updateIntersectInfo__20cMultiSplineModifierR14tIntersectInfo);

INCLUDE_ASM("object/splinemodifier", render__20cMultiSplineModifier);

INCLUDE_ASM("object/splinemodifier", writeToReplayFrame__20cMultiSplineModifierP14cBxReplayFrame);

