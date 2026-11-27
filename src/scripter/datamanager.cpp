#include "common.h"
#include "bx/memman.h"
#include "scripter/datamanager.h"

INCLUDE_ASM("scripter/datamanager", __12cDataManagerii);
#ifdef SKIP_ASM
cDataManager::cDataManager(int memFlags, int maxDataInstances)
{
    mMaxDataInstances = maxDataInstances;
    mpDataInstanceHeap = new ("tDataInstanceInfo", memFlags, 0) tDataInstanceInfo[maxDataInstances];
    mpEmptyDataInstanceList = 0;
    for (int i = 0; i < maxDataInstances; i++) {
        AddToEmptyInstanceList(&mpDataInstanceHeap[i]);
    }
}
#endif

INCLUDE_ASM("scripter/datamanager", func_002758C0);

INCLUDE_ASM("scripter/datamanager", AttachData__12cDataManagerPCcPvi);

