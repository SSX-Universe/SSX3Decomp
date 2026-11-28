#include "common.h"
#include "scripter/datamanager.h"

INCLUDE_ASM("_Unknown/cDataManager_AddToEmptyInstanceList", AddToEmptyInstanceList__12cDataManagerP17tDataInstanceInfo);
#ifdef SKIP_ASM
// Clears the record and puts it at the front of the empty list.
void cDataManager::AddToEmptyInstanceList(tDataInstanceInfo* instance)
{
    instance->pData = 0;
    instance->dataSize = 0;
    instance->isRoot = false;
    instance->pUserData1 = 0;
    instance->pUserData2 = 0;
    instance->pNext = mpEmptyDataInstanceList;
    mpEmptyDataInstanceList = instance;
}
#endif
