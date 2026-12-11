#ifndef SCRIPTER_DATAMANAGER_H
#define SCRIPTER_DATAMANAGER_H

#pragma interface

#include "common.h"

// One attached data block. Size 0x18 on the PS2 (the PSP build adds a 32-character dataName).
struct tDataInstanceInfo {
    /* 0x00 */ void* pUserData1;
    /* 0x04 */ void* pUserData2;
    /* 0x08 */ void* pData;
    /* 0x0C */ int dataSize;
    /* 0x10 */ bool isRoot;
    /* 0x14 */ tDataInstanceInfo* pNext;
};

// Keeps track of attached data blocks. Size 0x10 (PSP layout); only what decompiled code uses is declared.
class cDataManager {
public:
    cDataManager(int memFlags, int maxDataInstances);
    virtual ~cDataManager();
    void DetachAll(); // PSP name
    // PSP names; the two out-values are the instance's user data.
    virtual void OnAttachData(const char* name, void* data, int size, void*& userData1, void*& userData2);
    virtual void OnDetachData(void* data, int size, void* userData1, void* userData2);
    virtual void OnAttachDataBigFile(const char* name, void* data, int size, void*& userData1, void*& userData2);
    virtual void OnDetachDataBigFile(void* data, int size, void* userData1, void* userData2);
    void* AttachData(const char* name, void* data, int size);
    tDataInstanceInfo* AttachDataFromBigfile(void* data, tDataInstanceInfo* instance);
    tDataInstanceInfo* GetEmptyInstance();
    void* DetachData(void* data);
    // PSP names; handle is what AttachData returned.
    const void* GetData(void* handle);
    void GetDataUserData(void* handle, void*& userData1, void*& userData2);
    void AddToEmptyInstanceList(tDataInstanceInfo* instance);

    /* 0x0 */ int mMaxDataInstances;
    /* 0x4 */ tDataInstanceInfo* mpDataInstanceHeap;
    /* 0x8 */ tDataInstanceInfo* mpEmptyDataInstanceList;
    /* 0xC */ // vtable pointer
};

// Cleared while AttachData asks BIG_sizeofheader about the data (name unknown).
extern int REALabortflag[]; // an int in .data (realcore/system/ps2/inittmr), declared without a size so it isn't reached by $gp


// Out-of-line copies in inline/datamanager_2847A8 (#pragma implementation).

inline void cDataManager::OnAttachData(const char* name, void* data, int size, void*& userData1, void*& userData2) {}

inline void cDataManager::OnDetachData(void* data, int size, void* userData1, void* userData2) {}

inline void cDataManager::OnAttachDataBigFile(const char* name, void* data, int size, void*& userData1, void*& userData2) {}

inline void cDataManager::OnDetachDataBigFile(void* data, int size, void* userData1, void* userData2) {}

#endif /* SCRIPTER_DATAMANAGER_H */
