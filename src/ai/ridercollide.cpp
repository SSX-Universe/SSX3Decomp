#include "common.h"
#include "ai/rider.h"
#include "intersect/riderspheretree.h"

INCLUDE_ASM("ai/ridercollide", objectIntersect__6cRiderR19cWorldIntersectTypeR14tIntersectInfo);

INCLUDE_ASM("ai/ridercollide", checkObjectCollisions__6cRiderPC8t4Vector);

INCLUDE_ASM("ai/ridercollide", doObjectCollision__6cRiderP15tInstanceRecordRC12tCollideInfoRC14tIntersectInfof);

INCLUDE_ASM("ai/ridercollide", reactToCollision__6cRiderRC12tCollideInfo12eSurfaceType);

INCLUDE_ASM("ai/ridercollide", moveFromCollision__6cRiderRC8t4Vector);
#ifdef SKIP_ASM
void cRider::moveFromCollision(const t4Vector& offset)
{
    Orientation.P += offset;
    ResolveOffset += offset;
    SphereTree->ApplyOffset(offset);
    BoundBox.MinPoint += offset;
    BoundBox.MaxPoint += offset;
}
#endif

INCLUDE_ASM("ai/ridercollide", turnFromCollision__6cRiderRC14tIntersectInfo);

INCLUDE_ASM("ai/ridercollide", updateCollideInfo__6cRider);
#ifdef SKIP_ASM
void cRider::updateCollideInfo()
{
    SphereTree->Update();
}
#endif

INCLUDE_ASM("ai/ridercollide", checkRailBoardCollisions__6cRider);

INCLUDE_ASM("ai/ridercollide", checkRailBodyCollisions__6cRider);

INCLUDE_ASM("ai/ridercollide", checkHandplantCollisions__6cRiderb);

INCLUDE_ASM("ai/ridercollide", checkOpponentCollisions__6cRider);

INCLUDE_ASM("ai/ridercollide", doOpponentCollision__6cRiderP6cRiderfR8t4Vectorb);

INCLUDE_ASM("ai/ridercollide", doBump__6cRiderRC12tCollideInfob);

INCLUDE_ASM("ai/ridercollide", isRailBoardIntersect__6cRiderRC8t4VectorT1);

INCLUDE_ASM("ai/ridercollide", isRailLandSuccess__6cRiderR14tIntersectInfo);

INCLUDE_ASM("ai/ridercollide", func_00108C28);
