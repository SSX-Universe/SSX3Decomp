#include "common.h"
#include "be/beintaggression.h"
#include "bx/memman.h"

INCLUDE_ASM("be/beintaggression", getThis__22cBEAggressionInterface);
#ifdef SKIP_ASM
cBEAggressionInterface* cBEAggressionInterface::getThis()
{
    if (instance == 0) {
        instance = new ("BEAggressionInt", 0, 0) cBEAggressionInterface;
        instance->bIsActive = false;
    }
    return instance;
}
#endif

INCLUDE_ASM("be/beintaggression", func_00155AA0__Fv);
#ifdef SKIP_ASM
void func_00155AA0() {}
#endif

INCLUDE_ASM("be/beintaggression", func_00155AA8__Fv);
#ifdef SKIP_ASM
void func_00155AA8() {}
#endif

INCLUDE_ASM("be/beintaggression", func_00155AB0);

INCLUDE_ASM("be/beintaggression", func_00155B50);

INCLUDE_ASM("be/beintaggression", applyAggression__22cBEAggressionInterfaceii15eBEAggBehaviors);

