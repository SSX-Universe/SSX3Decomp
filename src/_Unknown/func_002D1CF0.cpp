#include "common.h"
#include "util/objectinterface.h"
#include "visualfx/avalanche.h"

INCLUDE_ASM("_Unknown/func_002D1CF0", getAvaSplineTransform__16cObjectInterfaceP15tInstanceRecordR8t4Matrix);
#ifdef SKIP_ASM
void cObjectInterface::getAvaSplineTransform(tInstanceRecord* instance, t4Matrix& matrix)
{
    cAvalanche::getTransform(instance, matrix);
}
#endif
