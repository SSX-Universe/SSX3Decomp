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
cBEInterface* cBE::getInterface(eBE_Interface kind)
{
    return aBEState[currentState]->getInterface(kind);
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
void cBE::newProfile(char profile)
{
    if (library != 0) {
        library->newProfile(profile);
    }
    func_0014FC40(profile);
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
void cBE::writeToReplayFrame(cReplayFramePtr* frame)
{
    frame->write(reinterpret_cast<const char*>(&currentState), sizeof(currentState));
    for (int i = 0; i < kNum_Interfaces; i++) {
        if (getInterface(static_cast<eBE_Interface>(i))) {
            getInterface(static_cast<eBE_Interface>(i))->writeToReplayFrame(frame);
        }
    }
}
#endif

INCLUDE_ASM("be/be", readFromReplayFrame__3cBEP15cReplayFramePtr);
#ifdef SKIP_ASM
void cBE::readFromReplayFrame(cReplayFramePtr* frame)
{
    frame->read(reinterpret_cast<char*>(&currentState), sizeof(currentState));
    for (int i = 0; i < kNum_Interfaces; i++) {
        if (getInterface(static_cast<eBE_Interface>(i))) {
            getInterface(static_cast<eBE_Interface>(i))->readFromReplayFrame(frame);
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
