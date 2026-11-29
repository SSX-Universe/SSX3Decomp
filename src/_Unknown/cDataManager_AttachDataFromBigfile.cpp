#include "common.h"
#include "scripter/datamanager.h"
#include "filesys.h"

INCLUDE_ASM("_Unknown/cDataManager_AttachDataFromBigfile", AttachDataFromBigfile__12cDataManagerPvP17tDataInstanceInfo);
#ifdef SKIP_ASM
// Attaches every member of a BIG file, chaining the instances after instance. Returns the last one.
tDataInstanceInfo* cDataManager::AttachDataFromBigfile(void* data, tDataInstanceInfo* instance)
{
    int offset = 0;
    int size = 0;
    char* name = BIG_locateentryz(data, 0, 0, &offset, &size);
    int index = 1;
    while (name) {
        char* member = static_cast<char*>(data) + offset;
        int saved = D_00450DD4[0];
        D_00450DD4[0] = 0;
        int headerSize = BIG_sizeofheader(member);
        D_00450DD4[0] = saved;
        if (headerSize) {
            instance = AttachDataFromBigfile(member, instance);
        } else {
            tDataInstanceInfo* next = GetEmptyInstance();
            next->pData = member;
            next->dataSize = size;
            instance->pNext = next;
            instance = next;
            OnAttachData(name, member, size, instance->pUserData1, instance->pUserData2);
        }
        // Only the first call asks for the size, so every member gets the first one.
        name = BIG_locateentryz(data, 0, index++, &offset, 0);
    }
    return instance;
}
#endif
