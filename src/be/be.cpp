#include "common.h"
#include "string.h"
#include "realmem.h"
#include "be/be.h"
#include "be/belibrary.h"
#include "be/bestatepre.h"
#include "be/bestaterace.h"
#include "be/bestatepost.h"
#include "bx/memman.h"
#include "be/beintplayer.h"
#include "replay/frameptr.h"
#include "be/beintnetwork.h"
#include "be/beintcharacter.h"
#include "be/beintoption.h"
#include "be/beintbagt.h"
#include "be/beintecon.h"
#include "be/beintsavefile.h"
#include "be/beintmission.h"
#include "be/beintscore.h"
#include "be/beintaggression.h"
#include "be/beintreward.h"
#include "be/bedbreward.h"
#include "be/bedbprofile.h"

// The back end's statics. Retail's .sdata keeps them in one run (0x4A11E8-0x4A1278) for all of the be/ files, and the
// other files only refer to them, so they are all defined here. D_004A1240 is the "---" shown for an empty score entry.
extern char D_0045AAC0[];

int gTotalNumBolts = 0;
cBE* cBE::instance = 0;
int cBE::BEInitialized = 0;
int cBE::currentState = 4;
cBELibrary* cBE::library = 0;
int D_004A11FC = 0;
#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A1200[] = "BE";
#endif
cBENetworkInterface* cBENetworkInterface::instance = 0;
cBECharacterInterface* cBECharacterInterface::instance = 0;
cBEOptionInterface* cBEOptionInterface::instance = 0;
cBEBAGTInterface* cBEBAGTInterface::instance = 0;
cBEEconInterface* cBEEconInterface::instance = 0;
tBERelationDB kDefaultRelation[1] = { { 1, 0, 0 } };
cBESaveInterface* cBESaveInterface::instance = 0;
char* cBESaveInterface::buffer = 0;
char* cBESaveInterface::replayBuffer = 0;
bool cBESaveInterface::bDoReplay = false;
cBERaceState* cBERaceState::instance = 0;
#ifndef SKIP_ASM
char D_004A1230[] = "BERace";
#endif
cBEMissionInterface* cBEMissionInterface::instance = 0;
int D_004A123C = 0;
char D_004A1240[] = "---";
char* kpEmptyScoreName = D_004A1240;
cBEScoreInterface* cBEScoreInterface::instance = 0;
cBEAggressionInterface* cBEAggressionInterface::instance = 0;
cBE* cBEState::pBE = 0;
cBEPostRaceState* cBEPostRaceState::instance = 0;
cBEPreRaceState* cBEPreRaceState::instance = 0;
signed char gBackupCharacter = -1;
int gNextEarningsLimit = 0;
cBERewardInterface* cBERewardInterface::instance = 0;
int gLastAwardedReward[2] = { -1, -1 };
char* gRewardsFileName = D_0045AAC0;

INCLUDE_ASM("be/be", getBE__3cBE);
#ifdef SKIP_ASM
// Creates the back end, its library and its three states on first use.
cBE* cBE::getBE()
{
    if (instance == 0) {
        instance = new ("BE", 0, 0) cBE;
        library = new ("BELibrary", 0, 0) cBELibrary;
        aBEState[kBESTATE_PRERACE] = cBEPreRaceState::getState(kBESTATE_PRERACE);
        aBEState[kBESTATE_RACE] = cBERaceState::getState(kBESTATE_RACE);
        aBEState[kBESTATE_POSTRACE] = cBEPostRaceState::getState(kBESTATE_POSTRACE);
        currentState = kBESTATE_PRERACE;
        aBEState[kBESTATE_PRERACE]->onEnter();
        cBEState::setBE(instance);
        BEInitialized = true;
    }
    return instance;
}
#endif

INCLUDE_ASM("be/be", IsBEInitialized__3cBE);
#ifdef SKIP_ASM
bool cBE::IsBEInitialized()
{
    return BEInitialized;
}
#endif

INCLUDE_ASM("be/be", getInterface__3cBE13eBE_Interface);
#ifdef SKIP_ASM
cBEInterface* cBE::getInterface(eBE_Interface interfaceType)
{
    return aBEState[currentState]->getInterface(interfaceType);
}
#endif

INCLUDE_ASM("be/be", purgeBE__3cBE);
#ifdef SKIP_ASM
void cBE::purgeBE()
{
    delete library;
    aBEState[0]->purgeState();
    aBEState[1]->purgeState();
    aBEState[2]->purgeState();
    delete instance;
    instance = 0;
    BEInitialized = false;
}
#endif

INCLUDE_ASM("be/be", newProfile__3cBEc);
#ifdef SKIP_ASM
// Resets a player profile: in the library, then the back end's copy of each character's block.
void cBE::newProfile(char index)
{
    if (library != 0) {
        library->newProfile(index);
    }
    restoreBAGTChoices(index);
}
#endif

INCLUDE_ASM("be/be", setState__3cBEi);
#ifdef SKIP_ASM
void cBE::setState(int state)
{
    if (currentState != state) {
        aBEState[currentState]->onExit();
        currentState = state;
        aBEState[currentState]->onEnter();
    }
}
#endif

INCLUDE_ASM("be/be", reloadData__3cBE);
#ifdef SKIP_ASM
void cBE::reloadData()
{
    library->debugReloadData();
}
#endif

INCLUDE_ASM("be/be", writeToReplayFrame__3cBEP15cReplayFramePtr);
#ifdef SKIP_ASM
// Saves the current state number, then every interface the state has.
void cBE::writeToReplayFrame(cReplayFramePtr* data)
{
    data->write(reinterpret_cast<const char*>(&currentState), sizeof(currentState));
    for (int i = 0; i < kNum_Interfaces; i++) {
        if (getInterface(static_cast<eBE_Interface>(i))) {
            getInterface(static_cast<eBE_Interface>(i))->writeToReplayFrame(data);
        }
    }
}
#endif

INCLUDE_ASM("be/be", readFromReplayFrame__3cBEP15cReplayFramePtr);
#ifdef SKIP_ASM
void cBE::readFromReplayFrame(cReplayFramePtr* data)
{
    data->read(reinterpret_cast<char*>(&currentState), sizeof(currentState));
    for (int i = 0; i < kNum_Interfaces; i++) {
        if (getInterface(static_cast<eBE_Interface>(i))) {
            getInterface(static_cast<eBE_Interface>(i))->readFromReplayFrame(data);
        }
    }
}
#endif

INCLUDE_ASM("be/be", getDataSize__3cBE);
#ifdef SKIP_ASM
unsigned int cBE::getDataSize()
{
    return 0xBB78;
}
#endif

INCLUDE_RODATA("be/be", D_0045A638);

INCLUDE_ASM("be/be", writeToData__3cBEPv);
#ifdef SKIP_ASM
// Writes the save data with a CRC-16 of everything but its last word in that word.
void cBE::writeToData(void* data)
{
    char* bytes = static_cast<char*>(data);
    cBELibrary::writeToData(bytes);
    int crc = MEM_crc16(bytes, getDataSize() - 4, 0xFBEA);
    bytes += getDataSize() - 4;
    memcpy(bytes, &crc, 4);
}
#endif

INCLUDE_ASM("be/be", readFromData__3cBEPv);
#ifdef SKIP_ASM
void cBE::readFromData(void* data)
{
    cBELibrary::readFromData(data);
}
#endif
