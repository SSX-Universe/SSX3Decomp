#include "common.h"
#include "bx/memman.h"
#include "be/beintsavefile.h"
#include "be/be.h"
#include "be/beintoption.h"
#include "be/belibrary.h"
#include "be/beintscore.h"
#include "be/beintstat.h"
#include "be/beintmission.h"
#include "be/beintbagt.h"
#include "main/ssxapp.h"
#include "realmem.h"
#include <string.h>

// One player's controller settings as the save game stores them (no source name).
struct tSavedPlayerControl {
    unsigned int iUseDualShock : 1;
    unsigned int cControlMap : 8;
};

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
#ifdef SKIP_ASM
// Builds the save game in a new buffer: the options, the high scores, each player's controller settings and
// a CRC of everything before it.
char* cBESaveInterface::generateSaveGame()
{
    int size = getSaveGameSize();
    releaseBuffer();
    buffer = new ("save file buffer", 0x100, 0) char[size];
    char* out = buffer;
    memcpy(out, &cBELibrary::optionDB, sizeof(cBELibrary::optionDB));
    out += sizeof(cBELibrary::optionDB);
    int highScoreSize = sizeof(cBELibrary::highScores);
    memcpy(out, cBELibrary::highScores, highScoreSize);
    out += highScoreSize;
    tSavedPlayerControl controls[6];
    for (int i = 0; i < 6; i++) {
        controls[i].iUseDualShock = cBELibrary::playerDB[i].iUseDualShock;
        controls[i].cControlMap = cBELibrary::playerDB[i].cControlMap;
    }
    memcpy(out, controls, sizeof(controls));
    out += sizeof(controls);
    int crc = MEM_crc16(buffer, size - 4, 0xFBEA);
    memcpy(out, &crc, sizeof(crc));
    return buffer;
}
#endif

INCLUDE_ASM("be/beintsavefile", getSaveGameSize__16cBESaveInterface);
#ifdef SKIP_ASM
int cBESaveInterface::getSaveGameSize()
{
    return 0xCCC;
}
#endif

INCLUDE_ASM("be/beintsavefile", generateSaveProfile__16cBESaveInterfacei);
#ifdef SKIP_ASM
// Builds one player's save profile in a new buffer: the user name, the player's ten careers, the selected
// character and a CRC. The interfaces then drop their edits.
char* cBESaveInterface::generateSaveProfile(int player)
{
    int size = getSaveProfileSize();
    releaseBuffer();
    buffer = new ("save file buffer", 0x100, 0) char[size];
    char* out = buffer;
    cBEInterface* interface;
    strncpy(out, cBELibrary::playerDB[player].strUserName, sizeof(cBELibrary::playerDB[player].strUserName));
    out += sizeof(cBELibrary::playerDB[player].strUserName);
    memcpy(out, cBELibrary::profileLib[player].charProfile, sizeof(cBELibrary::profileLib[player]));
    out += sizeof(cBELibrary::profileLib[player]);
    memcpy(out, &cBELibrary::playerDB[player].cCharacterID, sizeof(cBELibrary::playerDB[player].cCharacterID));
    out += sizeof(cBELibrary::playerDB[player].cCharacterID);
    interface = cBENewPlayerInterface::getThis();
    interface->discard();
    interface = cBEBAGTInterface::getThis();
    interface->discard();
    interface = cBEMissionInterface::getThis();
    interface->discard();
    interface = cBEScoreInterface::getThis();
    interface->discard();
    interface = cBEStatInterface::getThis();
    interface->discard();
    int crc = MEM_crc16(buffer, size - 4, 0xFBEA);
    memcpy(out, &crc, sizeof(crc));
    return buffer;
}
#endif

INCLUDE_ASM("be/beintsavefile", getSaveProfileSize__16cBESaveInterface);
#ifdef SKIP_ASM
int cBESaveInterface::getSaveProfileSize()
{
    return 0x9B61;
}
#endif

INCLUDE_ASM("be/beintsavefile", loadSaveGame__16cBESaveInterfacePc);
#ifdef SKIP_ASM
// Checks the CRC, then loads what generateSaveGame wrote; each interface drops its edits to pick up the new data.
bool cBESaveInterface::loadSaveGame(char* buffer)
{
    int size = getSaveGameSize() - 4;
    int crc = MEM_crc16(buffer, size, 0xFBEA);
    int savedCrc = 0;
    memcpy(&savedCrc, buffer + size, sizeof(savedCrc));
    if (crc != savedCrc) {
        return false;
    }
    char* in = buffer;
    cBEInterface* interface;
    memcpy(&cBELibrary::optionDB, in, sizeof(cBELibrary::optionDB));
    interface = cBEOptionInterface::getThis();
    in += sizeof(cBELibrary::optionDB);
    interface->discard();
    int highScoreSize = sizeof(cBELibrary::highScores);
    memcpy(cBELibrary::highScores, in, highScoreSize);
    in += highScoreSize;
    interface = cBEScoreInterface::getThis();
    interface->discard();
    tSavedPlayerControl controls[6];
    memcpy(controls, in, sizeof(controls));
    for (int i = 0; i < 6; i++) {
        cBELibrary::playerDB[i].iUseDualShock = controls[i].iUseDualShock;
        cBELibrary::playerDB[i].cControlMap = controls[i].cControlMap;
    }
    interface = cBENewPlayerInterface::getThis();
    interface->discard();
    SSXApp->initLocale();
    SSXApp->activateBEOptions();
    return true;
}
#endif

INCLUDE_ASM("be/beintsavefile", loadSaveProfile__16cBESaveInterfacePci);
#ifdef SKIP_ASM
// Checks the CRC, then loads what generateSaveProfile wrote into the player's slot. Each career's mpBoltsMap
// table pointer is kept across the copy, and restoreEquipped then runs on every career.
bool cBESaveInterface::loadSaveProfile(char* buffer, int iProfile)
{
    int size = getSaveProfileSize() - 4;
    int crc = MEM_crc16(buffer, size, 0xFBEA);
    int savedCrc = 0;
    memcpy(&savedCrc, buffer + size, sizeof(savedCrc));
    if (crc != savedCrc) {
        return false;
    }
    short* tables[10];
    for (int i = 0; i < 10; i++) {
        tables[i] = cBELibrary::profileLib[iProfile].charProfile[i].mpBoltsMap;
    }
    char* in = buffer;
    strncpy(cBELibrary::playerDB[iProfile].strUserName, in, sizeof(cBELibrary::playerDB[iProfile].strUserName));
    in += sizeof(cBELibrary::playerDB[iProfile].strUserName);
    memcpy(cBELibrary::profileLib[iProfile].charProfile, in, sizeof(cBELibrary::profileLib[iProfile]));
    in += sizeof(cBELibrary::profileLib[iProfile]);
    memcpy(&cBELibrary::playerDB[iProfile].cCharacterID, in, sizeof(cBELibrary::playerDB[iProfile].cCharacterID));
    cBENewPlayerInterface::getThis()->discard();
    cBEStatInterface::getThis()->discard();
    cBEBAGTInterface::getThis()->discard();
    for (int j = 0; j < 10; j++) {
        cBELibrary::profileLib[iProfile].charProfile[j].mpBoltsMap = tables[j];
        cBELibrary::profileLib[iProfile].charProfile[j].restoreEquipped();
    }
    return true;
}
#endif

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

INCLUDE_RODATA("be/beintsavefile", D_0045A7E0);

INCLUDE_RODATA("be/beintsavefile", D_0045A7F0);

