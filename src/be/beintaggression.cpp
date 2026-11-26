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

