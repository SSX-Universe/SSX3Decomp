#include "common.h"
#include "bx/memman.h"
#include "be/beintsavefile.h"
#include "be/be.h"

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
#ifdef SKIP_ASM
char* cBESaveInterface::getReplayBuffer()
{
    bDoReplay = true;
    if (replayBuffer == 0) {
        replayBuffer = new ("save file buffer", 0x100, 0) char[0x80000];
    }
    return replayBuffer;
}
#endif

INCLUDE_ASM("be/beintsavefile", getGameReplayBuffer__16cBESaveInterface);
#ifdef SKIP_ASM
// The part of the replay buffer after the back end's own data.
char* cBESaveInterface::getGameReplayBuffer()
{
    return replayBuffer + cBE::getBE()->getDataSize();
}
#endif

INCLUDE_ASM("be/beintsavefile", releaseBuffer__16cBESaveInterface);
#ifdef SKIP_ASM
void cBESaveInterface::releaseBuffer()
{
    if (buffer != 0) {
        delete[] buffer;
    }
    buffer = 0;
}
#endif

INCLUDE_ASM("be/beintsavefile", releaseReplayBuffer__16cBESaveInterface);
#ifdef SKIP_ASM
void cBESaveInterface::releaseReplayBuffer()
{
    if (replayBuffer != 0) {
        delete[] replayBuffer;
    }
    replayBuffer = 0;
    bDoReplay = false;
}
#endif

INCLUDE_ASM("be/beintsavefile", generateSaveGame__16cBESaveInterface);

INCLUDE_ASM("be/beintsavefile", getSaveGameSize__16cBESaveInterface);
#ifdef SKIP_ASM
int cBESaveInterface::getSaveGameSize()
{
    return 0xCCC;
}
#endif

INCLUDE_ASM("be/beintsavefile", generateSaveProfile__16cBESaveInterfaceiPc);

INCLUDE_ASM("be/beintsavefile", getSaveProfileSize__16cBESaveInterface);
#ifdef SKIP_ASM
int cBESaveInterface::getSaveProfileSize()
{
    return 0x9B61;
}
#endif

INCLUDE_ASM("be/beintsavefile", loadSaveGame__16cBESaveInterfacePc);

INCLUDE_ASM("be/beintsavefile", loadSaveProfile__16cBESaveInterfacePci);

INCLUDE_ASM("be/beintsavefile", purgeInterface__16cBESaveInterface);
#ifdef SKIP_ASM
void cBESaveInterface::purgeInterface()
{
    delete instance;
    instance = 0;
    if (buffer != 0) {
        delete[] buffer;
    }
    buffer = 0;
}
#endif

