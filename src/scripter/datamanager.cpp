#include "common.h"
#include "bx/memman.h"
#include "scripter/datamanager.h"
#include "filesys.h"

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

INCLUDE_ASM("scripter/datamanager", _$_12cDataManager);
#ifdef SKIP_ASM
// The PSP build also logs any data still attached.
cDataManager::~cDataManager()
{
    delete[] mpDataInstanceHeap;
}
#endif

INCLUDE_ASM("scripter/datamanager", AttachData__12cDataManagerPCcPvi);
#ifdef SKIP_ASM
// A BIG file is attached whole and then its members are attached too.
void* cDataManager::AttachData(const char* name, void* data, int size)
{
    tDataInstanceInfo* instance = GetEmptyInstance();
    int saved = D_00450DD4[0];
    instance->pData = data;
    instance->dataSize = size;
    instance->isRoot = true;
    D_00450DD4[0] = 0;
    int headerSize = BIG_sizeofheader(data);
    D_00450DD4[0] = saved;
    if (headerSize) {
        OnAttachDataBigFile(name, data, size, instance->pUserData1, instance->pUserData2);
        AttachDataFromBigfile(data, instance);
    } else {
        OnAttachData(name, data, size, instance->pUserData1, instance->pUserData2);
    }
    return instance;
}
#endif

INCLUDE_ASM("scripter/datamanager", DetachData__12cDataManagerPv);
#ifdef SKIP_ASM
// data is the instance AttachData returned. A BIG file detaches its members first. Returns the data block.
void* cDataManager::DetachData(void* data)
{
    tDataInstanceInfo* instance = static_cast<tDataInstanceInfo*>(data);
    if (instance->pNext) {
        tDataInstanceInfo* member = instance->pNext;
        while (member) {
            tDataInstanceInfo* next = member->pNext;
            OnDetachData(member->pData, member->dataSize, member->pUserData1, member->pUserData2);
            AddToEmptyInstanceList(member);
            member = next;
        }
        OnDetachDataBigFile(instance->pData, instance->dataSize, instance->pUserData1, instance->pUserData2);
    } else {
        OnDetachData(instance->pData, instance->dataSize, instance->pUserData1, instance->pUserData2);
    }
    void* block = instance->pData;
    AddToEmptyInstanceList(instance);
    return block;
}
#endif

