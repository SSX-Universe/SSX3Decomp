#include "common.h"
#include "bx/memman.h"
#include "be/beintsavefile.h"

INCLUDE_ASM("be/beintsavefile", getThis__16cBESaveInterface);
#ifdef SKIP_ASM
// The save-file interface singleton, created on first use. The PSP build also clears buffer here.
cBESaveInterface* cBESaveInterface::getThis()
{
    if (instance == 0) {
        instance = new ("BESaveInt", 0, 0) cBESaveInterface;
        instance->bIsActive = false;
        bDoReplay = false;
    }
    return instance;
}
#endif

INCLUDE_ASM("be/beintsavefile", getReplayBuffer__16cBESaveInterface);

INCLUDE_ASM("be/beintsavefile", getGameReplayBuffer__16cBESaveInterface);

INCLUDE_ASM("be/beintsavefile", releaseBuffer__16cBESaveInterface);

INCLUDE_ASM("be/beintsavefile", releaseReplayBuffer__16cBESaveInterface);

INCLUDE_ASM("be/beintsavefile", generateSaveGame__16cBESaveInterface);

INCLUDE_ASM("be/beintsavefile", getSaveGameSize__16cBESaveInterface);

INCLUDE_ASM("be/beintsavefile", generateSaveProfile__16cBESaveInterfaceiPc);

INCLUDE_ASM("be/beintsavefile", getSaveProfileSize__16cBESaveInterface);

INCLUDE_ASM("be/beintsavefile", loadSaveGame__16cBESaveInterfacePc);

INCLUDE_ASM("be/beintsavefile", loadSaveProfile__16cBESaveInterfacePci);

INCLUDE_ASM("be/beintsavefile", purgeInterface__16cBESaveInterface);

