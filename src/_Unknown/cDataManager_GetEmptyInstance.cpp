#include "common.h"
#include "scripter/datamanager.h"

INCLUDE_ASM("_Unknown/cDataManager_GetEmptyInstance", GetEmptyInstance__12cDataManager);
#ifdef SKIP_ASM
// Takes the first record off the empty list.
tDataInstanceInfo* cDataManager::GetEmptyInstance()
{
    tDataInstanceInfo* instance = mpEmptyDataInstanceList;
    mpEmptyDataInstanceList = instance->pNext;
    instance->pNext = 0;
    return instance;
}
#endif
