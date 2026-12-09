#include "common.h"
#include "ai/computer.h"

INCLUDE_ASM("_Unknown/func_00100250", func_00100250__9cComputerPC8t4Vector);
#ifdef SKIP_ASM
// How steeply a direction runs along the rider's slope: removes the direction's component along the side axis,
// normalises the rest and returns the negated dot product with the up axis, scaled by the accuracy setting when it
// isn't 1.0 (devvy: cComputer::calcTilt).
float cComputer::func_00100250(const t4Vector* direction)
{
    cRider* rider = this;
    t4Vector side = rider->Transform.getXAxis();
    t4Vector up = rider->Transform.getZAxis();
    t4Vector planar = *direction - side * (*direction * side);
    float slope = -(!planar * up);
    float accuracy = mAccuracy;
    if (accuracy == 1.0f) {
        return slope;
    }
    return slope * 0.12667641043663025f * accuracy;
}
#endif
