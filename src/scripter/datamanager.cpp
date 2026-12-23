#include "common.h"
#include "bx/memman.h"
#include "scripter/datamanager.h"
#include "filesys.h"
#include "abortmsg.h"

INCLUDE_RODATA("scripter/datamanager", D_00481AB8);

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
void* cDataManager::AttachData(const char* pName, void* pData, int dataSize)
{
    tDataInstanceInfo* instance = GetEmptyInstance();
    int saved = REALabortflag;
    instance->pData = pData;
    instance->dataSize = dataSize;
    instance->isRoot = true;
    REALabortflag = 0;
    int headerSize = BIG_sizeofheader(pData);
    REALabortflag = saved;
    if (headerSize) {
        OnAttachDataBigFile(pName, pData, dataSize, instance->pUserData1, instance->pUserData2);
        AttachDataFromBigfile(pData, instance);
    } else {
        OnAttachData(pName, pData, dataSize, instance->pUserData1, instance->pUserData2);
    }
    return instance;
}
#endif

INCLUDE_ASM("scripter/datamanager", DetachData__12cDataManagerPv);
#ifdef SKIP_ASM
// data is the instance AttachData returned. A BIG file detaches its members first. Returns the data block.
void* cDataManager::DetachData(void* pDataHandle)
{
    tDataInstanceInfo* instance = static_cast<tDataInstanceInfo*>(pDataHandle);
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

INCLUDE_ASM("scripter/datamanager", DetachAll__12cDataManager);
#ifdef SKIP_ASM
void cDataManager::DetachAll()
{
    for (int i = 0; i < mMaxDataInstances; i++) {
        if (mpDataInstanceHeap[i].isRoot)
            DetachData(&mpDataInstanceHeap[i]);
    }
}
#endif

INCLUDE_ASM("scripter/datamanager", GetData__12cDataManagerPv);
#ifdef SKIP_ASM
// The data of the instance AttachData returned (PSP name).
const void* cDataManager::GetData(void* handle)
{
    return static_cast<tDataInstanceInfo*>(handle)->pData;
}
#endif

INCLUDE_ASM("scripter/datamanager", GetDataUserData__12cDataManagerPvRPvT2);
#ifdef SKIP_ASM
// The user data OnAttachData gave the instance (PSP name).
void cDataManager::GetDataUserData(void* handle, void*& userData1, void*& userData2)
{
    tDataInstanceInfo* instance = static_cast<tDataInstanceInfo*>(handle);
    userData1 = instance->pUserData1;
    userData2 = instance->pUserData2;
}
#endif

INCLUDE_ASM("scripter/datamanager", AttachDataFromBigfile__12cDataManagerPvP17tDataInstanceInfo);
#ifdef SKIP_ASM
// Attaches every member of a BIG file, chaining the instances after instance. Returns the last one.
tDataInstanceInfo* cDataManager::AttachDataFromBigfile(void* pBigfile, tDataInstanceInfo* pStartInstance)
{
    int offset = 0;
    int size = 0;
    char* name = BIG_locateentryz(pBigfile, 0, 0, &offset, &size);
    int index = 1;
    while (name) {
        char* member = static_cast<char*>(pBigfile) + offset;
        int saved = REALabortflag;
        REALabortflag = 0;
        int headerSize = BIG_sizeofheader(member);
        REALabortflag = saved;
        if (headerSize) {
            pStartInstance = AttachDataFromBigfile(member, pStartInstance);
        } else {
            tDataInstanceInfo* next = GetEmptyInstance();
            next->pData = member;
            next->dataSize = size;
            pStartInstance->pNext = next;
            pStartInstance = next;
            OnAttachData(name, member, size, pStartInstance->pUserData1, pStartInstance->pUserData2);
        }
        // Only the first call asks for the size, so every member gets the first one.
        name = BIG_locateentryz(pBigfile, 0, index++, &offset, 0);
    }
    return pStartInstance;
}
#endif

INCLUDE_ASM("scripter/datamanager", AddToEmptyInstanceList__12cDataManagerP17tDataInstanceInfo);
#ifdef SKIP_ASM
// Clears the record and puts it at the front of the empty list.
void cDataManager::AddToEmptyInstanceList(tDataInstanceInfo* pInstance)
{
    pInstance->pData = 0;
    pInstance->dataSize = 0;
    pInstance->isRoot = false;
    pInstance->pUserData1 = 0;
    pInstance->pUserData2 = 0;
    pInstance->pNext = mpEmptyDataInstanceList;
    mpEmptyDataInstanceList = pInstance;
}
#endif

INCLUDE_ASM("scripter/datamanager", GetEmptyInstance__12cDataManager);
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
