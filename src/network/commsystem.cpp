#include "common.h"
#include "network/commsystem.h"
#include "bx/memman.h"

INCLUDE_ASM("network/commsystem", construct__11cCommSystem);
#ifdef SKIP_ASM
void cCommSystem::construct()
{
    mCommSystem = new ("cCommSystem", 0x20000000, 0) cCommSystem;
}
#endif

INCLUDE_ASM("network/commsystem", func_00255898);

INCLUDE_ASM("network/commsystem", __11cCommSystem);

INCLUDE_ASM("network/commsystem", _$_11cCommSystem);
#ifdef SKIP_ASM
cCommSystem::~cCommSystem()
{
    MUTEX_destroy(&mCommMsgAllocMutex);
    delete[] mPool;
    mPool = 0;
    mFree = 0;
}
#endif

INCLUDE_ASM("network/commsystem", cCommSystem_getSignature);

INCLUDE_ASM("network/commsystem", func_00255A20);

INCLUDE_ASM("network/commsystem", cCommSystem_openDSockChannel);

INCLUDE_ASM("network/commsystem", func_00255CC8);

INCLUDE_ASM("network/commsystem", func_00255D38);

INCLUDE_ASM("network/commsystem", func_00255D50);

INCLUDE_ASM("network/commsystem", func_00255D88);

INCLUDE_ASM("network/commsystem", func_00255DC0);

INCLUDE_ASM("network/commsystem", func_00255E00);

INCLUDE_ASM("network/commsystem", func_00255E40);

INCLUDE_ASM("network/commsystem", func_00255E68);

INCLUDE_ASM("network/commsystem", func_00255EC0);

INCLUDE_ASM("network/commsystem", func_00255F20);

INCLUDE_ASM("network/commsystem", func_00255F50);

INCLUDE_ASM("network/commsystem", func_00255FA0);

INCLUDE_ASM("network/commsystem", func_00255FE8);

