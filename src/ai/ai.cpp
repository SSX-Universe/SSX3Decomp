#include "common.h"
#include "be/berules.h"
#include "be/beintnetwork.h"
#include "bx/bxutil.h"
#include "animation/animmodel.h"
#include "ai/computer.h"
#include "ai/ridermetrix.h"
#include "be/beintscore.h"
#include "ai/ai.h"
#include "ai/rider.h"
#include "ai/player.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include "be/beintstat.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "main/sectionman.h"
#include "path/pathsys.h"
#include "render/graphicsman.h"
#include "be/belibrary.h"
#include "animation/animdatabase.h"
#include "animation/gameanimmap.h"
#include "bx/memman.h"
#include "network/gamecomm.h"
#include "replay/replay.h"
#include "replay/playbackman.h"
#include "filesys.h"
#include "ai/riderhandler.h"
#include "visualfx/renderstateman.h"
#include "replay/frameptr.h"
#include "main/gamemodeman.h"
#include "main/inputsync.h"
#include "input/input.h"
#include "input/padcache.h"
#include "confman/cfm_sav_curves.h"
#include "confman/cfm_def.h"

INCLUDE_ASM("ai/ai", __3cAI);
#ifdef SKIP_ASM
cAI::cAI()
{
    FocusMan = new ("FocusMan", 0, 0) cFocusMan;
    DangerMan = new ("DangerMan", 0, 0) cDangerMan(this);
    RaceRankType = AI_RR_None;
}
#endif

INCLUDE_ASM("ai/ai", _$_3cAI);
#ifdef SKIP_ASM
cAI::~cAI()
{
    shutdown();
    delete FocusMan;
    delete DangerMan;
}
#endif

INCLUDE_ASM("ai/ai", init__3cAI);
#ifdef SKIP_ASM
void cAI::init()
{
    FocusMan->reset();
    DangerMan->Reset();
    IsAIReadyToRace = false;
    ComputerRidersActive = false;
    MissionRidersActive = false;
    NumberOfRidersAllocated = 0;
    NumberOfPlayersAllocated = 0;
    NumberOfComputersAllocated = 0;
    NumberOfActorsAllocated = 0;
    NumberOfMissionRidersLoaded = 0;
    CountdownTicksLeft = 0;
    CurrentAIStateHandler = 0;
    CurrentAIState = AIS_Null;
    setAIState(AIS_GameInit);
    for (int i = 0; i < 6; i++) {
        Riders[i] = 0;
    }
    for (int i = 0; i < 1; i++) {
        MissionRiders[i] = 0;
    }
    for (int i = 0; i < 5; i++) {
        Computers[i] = 0;
    }
    loadAnims();
    InitPlayers();
    commonInit(true);
    for (int i = 0; i < 2; i++) {
        PodiumActorList[i] = static_cast<eBECharacters>(0);
    }
}
#endif

INCLUDE_ASM("ai/ai", initAIRiders__3cAI);
#ifdef SKIP_ASM
void cAI::initAIRiders()
{
    NumberOfActorsRequired = 0;
    if (NumberOfMissionRidersLoaded > 0)
    {
        purgeMissionRiders();
    }
    initComputerRiders();
}
#endif

INCLUDE_ASM("ai/ai", initAIActors__3cAIi);
#ifdef SKIP_ASM
// Computer actors are only set up when no game path has been chosen.
void cAI::initAIActors(int numberOfActors)
{
    cBE::getBE()->getInterface(kInt_Newrace);
    if (cBENewRaceInterface::newRace.cGamePath == kGAMEPATH_WORLDCIRCUIT) {
        NumberOfActorsRequired = numberOfActors;
        initComputerActors();
    }
}
#endif

INCLUDE_ASM("ai/ai", resolveRace__3cAI);
#ifdef SKIP_ASM
void cAI::resolveRace()
{
    commonInit(false);
}
#endif

INCLUDE_ASM("ai/ai", initFreeride__3cAI);
#ifdef SKIP_ASM
void cAI::initFreeride()
{
    commonInit(false);
    setRaceRankType(AI_RR_None);
}
#endif

INCLUDE_ASM("ai/ai", setRaceRankType__3cAI13tRaceRankType);
#ifdef SKIP_ASM
// With rank type 0 every rider ranks 0; otherwise riders rank in allocation order.
void cAI::setRaceRankType(tRaceRankType type)
{
    RaceRankType = type;
    if (type == 0) {
        for (int i = 0; i < NumberOfRidersAllocated; i++) {
            Riders[i]->RaceRanking = 0;
        }
    } else {
        for (int i = 0; i < NumberOfRidersAllocated; i++) {
            Riders[i]->RaceRanking = i;
        }
    }
}
#endif

INCLUDE_ASM("ai/ai", reinitMissionRiders__3cAI);
#ifdef SKIP_ASM
void cAI::reinitMissionRiders()
{
    initMissionRiders();
    commonInit(false);
}
#endif

INCLUDE_ASM("ai/ai", update__3cAI);
#ifdef SKIP_ASM
// Updates the AI state, then every active rider one stage at a time (each stage runs over all the riders before
// the next starts), their effects, the focus manager and the danger manager.
void cAI::update()
{
    cRider* pRiders[8];
    cRiderHandler* pRiderHandlers[8];
    int nRiders = 0;
    int iRider;
    onlineAICheck();
    AIStateUpdate();
    UpdateGroupAI();
    if (NumberOfMissionRidersLoaded > 0 && NumberOfPlayersAllocated > 0) {
        cPlaybackMan* playbackMan = SSXApp->getGame()->getPlaybackMan();
        if (playbackMan && playbackMan->isIdle()) {
            nRiders = 1;
            pRiders[0] = Players[0];
            static_cast<cRider*>(MissionRiders[0])->updateFocus();
        } else {
            pRiders[nRiders] = Players[0];
            nRiders = 2;
            pRiders[1] = MissionRiders[0];
            static_cast<cRider*>(Players[0])->updateFocus();
        }
    } else {
        for (int i = 0; i < NumberOfPlayersAllocated; i++) {
            pRiders[nRiders++] = Players[i];
        }
        if (ComputerRidersActive) {
            for (int i = 0; i < NumberOfComputersAllocated; i++) {
                pRiders[nRiders++] = Computers[i];
            }
        }
        if (ComputerActorsActive) {
            for (int i = 0; i < NumberOfActorsAllocated; i++) {
                pRiders[nRiders++] = Actors[i];
            }
        }
    }
    if (cPauseState::isPaused(1)) {
        for (iRider = 0; iRider < nRiders; iRider++) {
            pRiders[iRider]->updateSplitPaused();
        }
    } else {
        for (iRider = 0; iRider < nRiders; iRider++) {
            pRiderHandlers[iRider] = pRiders[iRider]->getRiderHandler();
        }
        for (iRider = 0; iRider < nRiders; iRider++) {
            pRiders[iRider]->updateSplit1();
        }
        for (iRider = 0; iRider < nRiders; iRider++) {
            pRiders[iRider]->updateSplit2();
        }
        for (iRider = 0; iRider < nRiders; iRider++) {
            pRiders[iRider]->updateSplit3();
        }
        for (iRider = 0; iRider < nRiders; iRider++) {
            pRiders[iRider]->updateSplit4();
        }
        for (iRider = 0; iRider < nRiders; iRider++) {
            pRiders[iRider]->updateSplit5();
        }
        for (iRider = 0; iRider < nRiders; iRider++) {
            pRiders[iRider]->updateSplit6();
        }
        for (iRider = 0; iRider < nRiders; iRider++) {
            pRiders[iRider]->updateSplit7();
        }
        for (iRider = 0; iRider < nRiders; iRider++) {
            pRiders[iRider]->updateSplit8();
        }
        for (iRider = 0; iRider < nRiders; iRider++) {
            pRiders[iRider]->updateSplit9();
        }
        for (iRider = 0; iRider < nRiders; iRider++) {
            pRiders[iRider]->updateSplit10();
        }
        for (iRider = 0; iRider < nRiders; iRider++) {
            pRiders[iRider]->updateSplit11();
        }
        for (iRider = 0; iRider < nRiders; iRider++) {
            pRiders[iRider]->updateSplit12();
        }
        for (iRider = 0; iRider < nRiders; iRider++) {
            pRiderHandlers[iRider]->cBoardWakeFX::update();
        }
        for (iRider = 0; iRider < nRiders; iRider++) {
            pRiderHandlers[iRider]->cBoardSparkFX::update();
        }
        for (iRider = 0; iRider < nRiders; iRider++) {
            pRiderHandlers[iRider]->cBoardTrailFX::update();
        }
        for (iRider = 0; iRider < nRiders; iRider++) {
            pRiderHandlers[iRider]->cSpeedBoostFX::update();
        }
        for (iRider = 0; iRider < nRiders; iRider++) {
            pRiderHandlers[iRider]->cTrickBoostFX::update();
        }
        for (iRider = 0; iRider < nRiders; iRider++) {
            pRiderHandlers[iRider]->cAirStreamerFX::update();
        }
        for (iRider = 0; iRider < nRiders; iRider++) {
            pRiderHandlers[iRider]->cAngerFX::update();
        }
        for (iRider = 0; iRider < nRiders; iRider++) {
            pRiderHandlers[iRider]->cPlayerIndicatorFX::update();
        }
        for (iRider = 0; iRider < nRiders; iRider++) {
            pRiderHandlers[iRider]->cDynamicSprayFX::update();
        }
        for (iRider = 0; iRider < nRiders; iRider++) {
            pRiderHandlers[iRider]->cPunchFX::update();
        }
        for (iRider = 0; iRider < nRiders; iRider++) {
            pRiderHandlers[iRider]->cCheatFX::update();
        }
        for (iRider = 0; iRider < nRiders; iRider++) {
            pRiders[iRider]->updateSplitMiscFX();
        }
    }
    FocusMan->update();
    DangerMan->Update();
    AITick++;
}
#endif

INCLUDE_ASM("ai/ai", updateAnimation__3cAI);
#ifdef SKIP_ASM
void cAI::updateAnimation()
{
    for (int i = 0; i < NumberOfRidersAllocated; i++) {
        Riders[i]->updateAnimation(1.0f);
        Riders[i]->updateSkeleton();
        Riders[i]->AnimModel->buildSkelMatrices();
    }
}
#endif

INCLUDE_ASM("ai/ai", render__3cAI);
#ifdef SKIP_ASM
// Draws the riders and their effects: the mission rider (or the first player while a playback runs) or the
// players, computers and actors.
void cAI::render()
{
    cRider* riders[8];
    cRiderHandler* handlers[8];
    int visible[8];
    cBoardTrailFX* trails[8];
    cRider* unused[8]; // never used: it only gives retail's 0x100 frame (0x20 more than the four arrays need)
    int i;

    int count;
    for (count = 0; count < NumberOfRidersAllocated; count++) {
        if (!Riders[count]->RenderRider && Riders[count]->SafeRenderTick == -1) {
            Riders[count]->SafeRenderTick = cGraphicsMan::TheGraphicsMan->getCurrentFrameCount() + 4;
        }
    }

    count = 0;
    if (NumberOfMissionRidersLoaded > 0 && NumberOfPlayersAllocated > 0) {
        cPlaybackMan* playback = SSXApp->getGame()->getPlaybackMan();
        if (playback != 0 && playback->isIdle()) {
            riders[count++] = Players[0];
        } else {
            riders[count++] = MissionRiders[0];
        }
    } else {
        for (i = 0; i < NumberOfPlayersAllocated; i++) {
            riders[count++] = Players[i];
        }
        if (ComputerRidersActive) {
            for (i = 0; i < NumberOfComputersAllocated; i++) {
                riders[count++] = Computers[i];
            }
        }
        if (ComputerActorsActive) {
            for (i = 0; i < NumberOfActorsAllocated; i++) {
                riders[count++] = Actors[i];
            }
        }
    }

    for (i = 0; i < count; i++) {
        visible[i] = riders[i]->renderClip();
        handlers[i] = riders[i]->RiderHandler;
    }
    for (i = 0; i < count; i++) {
        if (visible[i]) {
            riders[i]->renderLights();
        }
    }
    for (i = 0; i < count; i++) {
        if (visible[i]) {
            riders[i]->renderBody();
        }
    }
    for (i = 0; i < count; i++) {
        if (visible[i]) {
            riders[i]->renderShadow();
        }
    }
    for (i = 0; i < count; i++) {
        trails[i] = handlers[i];
    }
    renderBoardTrails(trails, count);
    for (i = 0; i < count; i++) {
        handlers[i]->cPlayerIndicatorFX::render();
    }
    for (i = 0; i < count; i++) {
        handlers[i]->cCheatFX::render();
    }
    for (i = 0; i < count; i++) {
        handlers[i]->cBoardWakeFX::render();
    }
    for (i = 0; i < count; i++) {
        handlers[i]->cAirStreamerFX::render();
    }
    for (i = 0; i < count; i++) {
        handlers[i]->cSpeedBoostFX::render();
    }
    for (i = 0; i < count; i++) {
        handlers[i]->cTrickBoostFX::render();
    }
    for (i = 0; i < count; i++) {
        if (visible[i]) {
            handlers[i]->cBoardSparkFX::render();
        }
    }
    for (i = 0; i < count; i++) {
        if (visible[i]) {
            handlers[i]->cAngerFX::render();
        }
    }
    for (i = 0; i < count; i++) {
        if (visible[i]) {
            handlers[i]->cDynamicSprayFX::render();
        }
    }
    for (i = 0; i < count; i++) {
        if (visible[i]) {
            handlers[i]->cPunchFX::render();
        }
    }
    for (i = 0; i < count; i++) {
        riders[i]->renderMiscFX();
    }
}
#endif

INCLUDE_ASM("ai/ai", loadRiders__3cAI);
#ifdef SKIP_ASM
// Loads one rider per call, so the loading is spread over several frames.
void cAI::loadRiders()
{
    for (int i = 0; i < NumberOfRidersAllocated; i++)
    {
        if (Riders[i]->isLoaded())
        {
            continue;
        }
        Riders[i]->loadRider();
        break;
    }
}
#endif

INCLUDE_ASM("ai/ai", restart__3cAI8tAIState);
#ifdef SKIP_ASM
void cAI::restart(tAIState mode)
{
    FocusMan->reset();
    DangerMan->Reset();
    CurrentAIStateHandler = 0;
    CurrentAIState = AIS_Null;
    setAIState(mode);
    commonInit(true);
}
#endif

INCLUDE_ASM("ai/ai", commonInit__3cAIb);
#ifdef SKIP_ASM
// Resets the race timers and runs each rider's always-init; human riders only when shouldInitHuman is set.
void cAI::commonInit(bool shouldInitHuman)
{
    InitGroupAI();
    AITick = 0;
    if (shouldInitHuman) {
        EventTimerTick = 0;
    }
    EndOfRaceTimer = -1;
    CountdownTicksLeft = 0;
    for (int i = 0; i < NumberOfRidersAllocated; i++) {
        if (Riders[i]->isComputer() || shouldInitHuman) {
            cBEScoreInterface::processRiderStats(i, &Riders[i]->getMetrix()->getTotals());
            Riders[i]->initAlways();
        }
    }
    for (int i = 0; i < NumberOfMissionRidersLoaded; i++) {
        MissionRiders[i]->initAlways();
    }
}
#endif

INCLUDE_ASM("ai/ai", AITick__Fv);
#ifdef SKIP_ASM
int AITick()
{
    return SSXApp->getGame()->getAI()->getAITick();
}
#endif

INCLUDE_ASM("ai/ai", InitPlayers__3cAI);
#ifdef SKIP_ASM
// Makes a cPlayer for each human and gives it its input. In a network game one of the two players is remote.
void cAI::InitPlayers()
{
    for (int i = 0; i < 2; i++) {
        Players[i] = 0;
    }
    int riderIndex = 0;
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    int i = 0;
    int numPlayers = 0;
    cBENewPlayerInterface* players =
        static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    SSXApp->getBE()->getInterface(kInt_Network);
    int count = cBENewRaceInterface::newRace.iNumberHumans;
    for (; i < count; i++) {
        int controller = players->getRiderCtrlID(i);
        cPlayer* player = new ("Player", 0x80000000, 0) cPlayer;
        Riders[riderIndex] = player;
        Riders[riderIndex]->setAIIndex(riderIndex);
        Riders[riderIndex]->setViewIndex(riderIndex);
        int mapping = players->getControllerMapping(riderIndex);
        if (cBENetworkInterface::networkOpt.bIsNetworkGame) {
            if (cBENetworkInterface::networkOpt.bIsHost ? i != 1 : i != 0) {
                SSXApp->getInput(controller)->Map = static_cast<cInputMap*>(SSXApp->InputMaps[mapping]);
                cInput* input = SSXApp->getGame()->getInputSync()->createlocalinput(SSXApp->getInput(controller));
                cPadDevice* pad = PadCache->PadDevices[controller];
                player->Input = input;
                player->Pad = pad;
            } else {
                player->Local = false;
                player->Input = SSXApp->getGame()->getInputSync()->createremoteinput(
                    static_cast<cInputMap*>(SSXApp->InputMaps[mapping]));
                player->Pad = 0;
            }
        } else {
            SSXApp->getInput(controller)->Map = static_cast<cInputMap*>(SSXApp->InputMaps[mapping]);
            cInput* input = SSXApp->getInput(controller);
            cPadDevice* pad = PadCache->PadDevices[controller];
            player->Input = input;
            player->Pad = pad;
            Riders[riderIndex]->setViewIndex(riderIndex);
        }
        numPlayers++;
        player->addFocusBox();
        player->addRiderMetrix();
        applyPlayerRulesCustom(player, i);
        player->BoostPowerBar = 0.0f;
        Riders[riderIndex]->initOnce(false);
        race->assignPlayer(riderIndex, riderIndex);
        Players[i] = player;
        riderIndex++;
    }
    if (cBENetworkInterface::networkOpt.bIsNetworkGame) {
        if (cBENetworkInterface::networkOpt.bIsHost) {
            Players[0]->setViewIndex(0);
            Players[1]->setViewIndex(-2);
        } else {
            Players[0]->setViewIndex(-2);
            Players[1]->setViewIndex(0);
        }
    }
    race->submit();
    NumberOfRidersAllocated = riderIndex;
    NumberOfPlayersAllocated = numPlayers;
}
#endif

INCLUDE_ASM("ai/ai", initMissionRiders__3cAI);
#ifdef SKIP_ASM
// Makes the mission's rider (once), driven by the playback manager's input.
void cAI::initMissionRiders()
{
    if (NumberOfMissionRidersLoaded > 0) {
        return;
    }
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    int riderIndex = NumberOfRidersAllocated;
    cPlaybackMan* playback = SSXApp->getGame()->getPlaybackMan();
    cMissionRider* rider = new ("MissionRider", 0x80000000, 0) cMissionRider;
    rider->setInput(playback->getInput(0), 0);
    rider->getAnimModel()->setScale(0.5f, 0.5f);
    static_cast<cBEStatInterface*>(cBE::getBE()->getInterface(kInt_Stat))->setStatLevel(riderIndex, 5);
    Riders[riderIndex] = rider;
    Riders[riderIndex]->setAIIndex(riderIndex);
    Riders[riderIndex]->setViewIndex(0);
    rider->addFocusBox();
    rider->addRiderMetrix();
    Riders[riderIndex]->initOnce(false);
    race->assignPlayer(riderIndex, riderIndex);
    riderIndex++;
    MissionRiders[NumberOfMissionRidersLoaded] = rider;
    NumberOfRidersAllocated = riderIndex;
    NumberOfMissionRidersLoaded++;
}
#endif

INCLUDE_ASM("ai/ai", initComputerRiders__3cAI);
#ifdef SKIP_ASM
// Makes the computer riders the race still needs.
void cAI::initComputerRiders()
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    int count = race->getAIRiders_Num() - NumberOfComputersAllocated;
    int riderIndex = NumberOfRidersAllocated;
    for (int i = 0; i < count; i++) {
        int character = players->getRiderCharID(riderIndex);
        cComputer* computer = new ("ComputerRider", 0x80000000, 0) cComputer(false);
        Riders[riderIndex] = computer;
        Riders[riderIndex]->setAIIndex(riderIndex);
        players->setRiderCtrlID(riderIndex, -1);
        players->setRiderCharID(riderIndex, character);
        players->submit();
        Riders[riderIndex]->setViewIndex(-1);
        computer->addRiderMetrix();
        computer->setAttributeLevels();
        computer->updateRiderDifficulty();
        applyComputerRulesCustom(computer);
        race->assignPlayer(riderIndex, riderIndex);
        Computers[NumberOfComputersAllocated] = computer;
        NumberOfComputersAllocated++;
        riderIndex++;
    }
    race->submit();
    players->submit();
    NumberOfRidersAllocated = riderIndex;
    IsAIReadyToRace = true;
}
#endif

INCLUDE_ASM("ai/ai", initComputerActors__3cAI);
#ifdef SKIP_ASM
// Makes computer riders for the actors still needed, using the podium characters.
void cAI::initComputerActors()
{
    cBENewPlayerInterface* players =
        static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    int count = NumberOfActorsRequired - NumberOfActorsAllocated;
    int riderIndex = NumberOfRidersAllocated;
    for (int i = 0; i < count; i++) {
        eBECharacters character = PodiumActorList[NumberOfActorsAllocated];
        cComputer* computer = new ("ComputerActorRider", 0x80000000, 0) cComputer(true);
        Riders[riderIndex] = computer;
        Riders[riderIndex]->setAIIndex(riderIndex);
        players->setRiderCtrlID(riderIndex, -1);
        players->setRiderCharID(riderIndex, character);
        players->setRiderCheatCharID(riderIndex, 0);
        players->submit();
        Riders[riderIndex]->setViewIndex(-1);
        computer->addRiderMetrix();
        Actors[NumberOfActorsAllocated] = computer;
        NumberOfActorsAllocated++;
        riderIndex++;
    }
    players->submit();
    NumberOfRidersAllocated = riderIndex;
}
#endif

INCLUDE_ASM("ai/ai", isAILoadedAndReady__3cAI);
#ifdef SKIP_ASM
bool cAI::isAILoadedAndReady()
{
    bool IsReady = true;
    for (int i = 0; i < NumberOfRidersAllocated; i++) {
        if (!Riders[i]->isLoaded()) {
            IsReady = false;
        }
    }
    return IsReady;
}
#endif

INCLUDE_ASM("ai/ai", isRiderStillNeeded__3cAIi);
#ifdef SKIP_ASM
// Whether a rider's character is one of the first six in iCharRank.
bool cAI::isRiderStillNeeded(int aiIndex)
{
    bool found = false;
    for (int i = 0; i < 6; i++) {
        if (SSXApp->getGameManager()->iCharacters[aiIndex] == cGameModeMan::iCharRank[i]) {
            found = true;
        }
    }
    return found;
}
#endif

INCLUDE_ASM("ai/ai", hasRaceStarted__3cAI);
#ifdef SKIP_ASM
bool cAI::hasRaceStarted()
{
    return CurrentAIState == AIS_Race;
}
#endif

INCLUDE_ASM("ai/ai", isRaceFinished__3cAI);
#ifdef SKIP_ASM
bool cAI::isRaceFinished()
{
    for (int i = 0; i < getNumPlayers(); i++) {
        if (!Players[i]->isPastFinishLine()) {
            return false;
        }
    }
    return true;
}
#endif

INCLUDE_ASM("ai/ai", swaploadPathFile__3cAIPCc);
#ifdef SKIP_ASM
// Replaces the loaded paths and restarts every rider on them.
void cAI::swaploadPathFile(const char* filename)
{
    gPaths.purgePaths();
    gPaths.loadPaths(filename);
    for (int i = 0; i < NumberOfRidersAllocated; i++) {
        Riders[i]->initPath(false);
    }
}
#endif

INCLUDE_ASM("ai/ai", swaploadInjectedPathFile__3cAIUiUiPc);
#ifdef SKIP_ASM
bool cAI::swaploadInjectedPathFile(unsigned int uiSectionID, unsigned int uiUID, char* data)
{
    int section = SSXApp->getGame()->getSectionMan()->getBESectionIDFromWorldSectionID(uiSectionID);
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    // Sections 17 to 21 have one file for free rides and event 11, another for game mode 6.
    if (section >= 17 && section <= 21) {
        if (race->getGameMode() == kGAMEMODE_TIMECHALLENGE || race->getGameEvent() == kGAMEEVENT_POINTS_PEAK3) {
            if (uiUID != 1) {
                return false;
            }
        } else if (race->getGameMode() == kGAMEMODE_PNTSCHALLENGE) {
            if (uiUID != 2) {
                return false;
            }
        } else if (uiUID == 1 || uiUID == 2) {
            return false;
        }
    } else if (uiUID == 1 || uiUID == 2) {
        return false;
    }
    if (section < kLOCATION_DEBUG) {
        gPaths.purgePaths();
        gPaths.loadInjectedPaths(data);
        if (SSXApp->getGame()->getAI()) {
            for (int i = 0; i < NumberOfRidersAllocated; i++) {
                Riders[i]->initPath(false);
            }
        }
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("ai/ai", removeInjectedFile__3cAIUi);
#ifdef SKIP_ASM
// Drops the AI paths injected by a course section as it unloads.
void cAI::removeInjectedFile(unsigned int uiSectionID)
{
    if (SSXApp->getGame()->getSectionMan()->getBESectionIDFromWorldSectionID(uiSectionID) < kLOCATION_DEBUG) {
        gPaths.removeInjectedPathFile();
    }
}
#endif

INCLUDE_ASM("ai/ai", isPathFileLoaded__3cAI);
#ifdef SKIP_ASM
bool cAI::isPathFileLoaded()
{
    return gPaths.isPathfileLoaded();
}
#endif

INCLUDE_ASM("ai/ai", reloadPathFile__3cAI);
#ifdef SKIP_ASM
void cAI::reloadPathFile()
{
    for (int i = 0; i < NumberOfRidersAllocated; i++) {
        Riders[i]->initPath(false);
    }
}
#endif

INCLUDE_ASM("ai/ai", func_0012A558__Fv);
#ifdef SKIP_ASM
void func_0012A558() {}
#endif

INCLUDE_ASM("ai/ai", teleportRiderToEnd__3cAIi);
#ifdef SKIP_ASM
// Puts one rider (every rider when index is -1) 1000 units before the finish line of the first track path
// that has one.
void cAI::teleportRiderToEnd(int rider)
{
    int numPaths = gPaths.NumTrackPaths;
    for (int i = 0; i < numPaths; i++) {
        cTrackPath* path = gPaths.getTrackPath(i);
        float finish = path->getFinishLineParam();
        if (finish != -1.0f) {
            float start = finish - 1000.0f;
            if (start < 0.0f) {
                start = 0.0f;
            }
            t4Vector finishPos = path->getPathPos(finish, 0);
            t4Vector startPos = path->getPathPos(start, 0);
            for (int j = 0; j < NumberOfRidersAllocated; j++) {
                if (rider == -1 || rider == j) {
                    Riders[j]->setControlState(CS_Cruise);
                    Riders[j]->setMotionState(MS_Ground);
                    t4Vector direction = finishPos - startPos;
                    if (~direction > 1.0f) {
                        direction.normalizeInPlace();
                    } else {
                        direction = Riders[j]->getFront();
                    }
                    Riders[j]->putAt(startPos, direction, 0.0f, kAID_CruiseFwd);
                }
            }
            break;
        }
    }
}
#endif

INCLUDE_ASM("ai/ai", teleportRiderToEndInPosition__3cAIi);
#ifdef SKIP_ASM
// Lines the riders up before the finish line, 1000 units apart, the first one furthest back.
void cAI::teleportRiderToEndInPosition(int position)
{
    int numPaths = gPaths.NumTrackPaths;
    for (int i = 0; i < numPaths; i++) {
        cTrackPath* path = gPaths.getTrackPath(i);
        float finish = path->getFinishLineParam();
        if (finish != -1.0f) {
            for (int j = 0; j < NumberOfRidersAllocated; j++) {
                if (position == 0) {
                    return;
                }
                float start = finish - position * 1000.0f;
                position--;
                if (start < 0.0f) {
                    start = 0.0f;
                }
                t4Vector finishPos = path->getPathPos(finish, 0);
                t4Vector startPos = path->getPathPos(start, 0);
                Riders[j]->setControlState(CS_Cruise);
                Riders[j]->setMotionState(MS_Ground);
                Riders[j]->PenaltyTick = position * 3600 + 3600;
                t4Vector direction = finishPos - startPos;
                if (~direction > 1.0f) {
                    direction.normalizeInPlace();
                } else {
                    direction = Riders[j]->getFront();
                }
                Riders[j]->putAt(startPos, direction, 0.0f, kAID_CruiseFwd);
            }
            break;
        }
    }
}
#endif

INCLUDE_ASM("ai/ai", prepareToPurgeExpiredRiders__3cAI);
#ifdef SKIP_ASM
void cAI::prepareToPurgeExpiredRiders()
{
    for (int i = 0; i < NumberOfComputersAllocated; i++) {
        if (Computers[i]->getRenderFlag()) {
            if (isRiderStillNeeded(Computers[i]->getAIIndex())) {
                Computers[i]->setRenderFlag(false);
                Computers[i]->setSafeRenderTick(cGraphicsMan::TheGraphicsMan->getCurrentFrameCount() + 4);
            }
        }
    }
}
#endif

INCLUDE_ASM("ai/ai", isReadyToPurgeExpiredRiders__3cAI);
#ifdef SKIP_ASM
bool cAI::isReadyToPurgeExpiredRiders()
{
    bool safe = true;
    for (int i = 0; i < NumberOfComputersAllocated; i++) {
        if (!Computers[i]->isSafeToDelete()) {
            if (isRiderStillNeeded(Computers[i]->getAIIndex())) {
                safe = false;
            }
        }
    }
    return safe;
}
#endif

INCLUDE_ASM("ai/ai", prepareToPurgeComputerRiders__3cAI);
#ifdef SKIP_ASM
// Hides the computer riders; they are safe to delete a few frames later.
void cAI::prepareToPurgeComputerRiders()
{
    ComputerRidersActive = false;
    for (int i = 0; i < NumberOfComputersAllocated; i++) {
        if (Computers[i]->getRenderFlag()) {
            Computers[i]->setRenderFlag(false);
            Computers[i]->setSafeRenderTick(cGraphicsMan::TheGraphicsMan->getCurrentFrameCount() + 4);
        }
    }
}
#endif

INCLUDE_ASM("ai/ai", isReadyToPurgeComputerRiders__3cAI);
#ifdef SKIP_ASM
bool cAI::isReadyToPurgeComputerRiders()
{
    bool Ready = true;
    for (int i = 0; i < NumberOfComputersAllocated; i++) {
        if (!Computers[i]->isSafeToDelete()) {
            Ready = false;
        }
    }
    return Ready;
}
#endif

INCLUDE_ASM("ai/ai", prepareToPurgeComputerActors__3cAI);
#ifdef SKIP_ASM
// Hides the computer actors; they are safe to delete a few frames later.
void cAI::prepareToPurgeComputerActors()
{
    ComputerActorsActive = false;
    for (int i = 0; i < NumberOfActorsAllocated; i++) {
        if (Actors[i]->getRenderFlag()) {
            Actors[i]->setRenderFlag(false);
            Actors[i]->setSafeRenderTick(cGraphicsMan::TheGraphicsMan->getCurrentFrameCount() + 4);
        }
    }
}
#endif

INCLUDE_ASM("ai/ai", isReadyToPurgeComputerActors__3cAI);
#ifdef SKIP_ASM
bool cAI::isReadyToPurgeComputerActors()
{
    bool Ready = true;
    for (int i = 0; i < NumberOfActorsAllocated; i++) {
        if (!Actors[i]->isSafeToDelete()) {
            Ready = false;
        }
    }
    return Ready;
}
#endif

INCLUDE_ASM("ai/ai", prepareToPurgeMissionRiders__3cAI);
#ifdef SKIP_ASM
// Hides the mission riders.
void cAI::prepareToPurgeMissionRiders()
{
    for (int i = 0; i < NumberOfMissionRidersLoaded; i++) {
        if (MissionRiders[i]->getRenderFlag()) {
            MissionRiders[i]->setRenderFlag(false);
        }
    }
}
#endif

INCLUDE_ASM("ai/ai", isReadyToPurgeMissionRiders__3cAI);
#ifdef SKIP_ASM
bool cAI::isReadyToPurgeMissionRiders()
{
    bool safe = true;
    for (int i = 0; i < NumberOfMissionRidersLoaded; i++) {
        if (!MissionRiders[i]->isSafeToDelete()) {
            safe = false;
        }
    }
    return safe;
}
#endif

INCLUDE_ASM("ai/ai", purgeComputerRiders__3cAI);
#ifdef SKIP_ASM
// Deletes each computer rider's cRider and clears the computer slots.
void cAI::purgeComputerRiders()
{
    for (int i = 0; i < NumberOfComputersAllocated; i++) {
        if (Computers[i]) {
            delete Computers[i];
        }
        Computers[i] = 0;
    }
    NumberOfRidersAllocated -= NumberOfComputersAllocated;
    NumberOfComputersAllocated = 0;
    ComputerRidersActive = false;
}
#endif

INCLUDE_ASM("ai/ai", purgeComputerActors__3cAI);
#ifdef SKIP_ASM
void cAI::purgeComputerActors()
{
    for (int i = 0; i < NumberOfActorsAllocated; i++) {
        if (Actors[i]) {
            delete Actors[i];
        }
        Actors[i] = 0;
    }
    NumberOfRidersAllocated -= NumberOfActorsAllocated;
    NumberOfActorsAllocated = 0;
    ComputerActorsActive = false;
}
#endif

INCLUDE_ASM("ai/ai", purgeMissionRiders__3cAI);
#ifdef SKIP_ASM
void cAI::purgeMissionRiders()
{
    for (int i = 0; i < NumberOfMissionRidersLoaded; i++) {
        if (MissionRiders[i]) {
            delete MissionRiders[i];
        }
        MissionRiders[i] = 0;
    }
    NumberOfRidersAllocated -= NumberOfMissionRidersLoaded;
    NumberOfMissionRidersLoaded = 0;
    MissionRidersActive = false;
}
#endif

INCLUDE_ASM("ai/ai", cleanupActors__3cAI);
#ifdef SKIP_ASM
void cAI::cleanupActors()
{
    purgeComputerActors();
    RefreshGroupAI();
}
#endif

INCLUDE_ASM("ai/ai", cleanupAfterRace__3cAI);
#ifdef SKIP_ASM
void cAI::cleanupAfterRace()
{
    purgeComputerRiders();
    RefreshGroupAI();
    IsAIReadyToRace = false;
}
#endif

INCLUDE_ASM("ai/ai", cleanupAfterFreeride__3cAI);
#ifdef SKIP_ASM
void cAI::cleanupAfterFreeride()
{
    purgeMissionRiders();
    RefreshGroupAI();
    IsAIReadyToRace = false;
}
#endif

INCLUDE_ASM("ai/ai", shutdown__3cAI);
#ifdef SKIP_ASM
// Records the riders' stats, then frees every rider and the animations.
void cAI::shutdown()
{
    for (int i = 0; i < NumberOfRidersAllocated; i++) {
        cBEScoreInterface::processRiderStats(i, &Riders[i]->RiderMetrix->Totals);
    }
    for (int j = 0; j < NumberOfPlayersAllocated; j++) {
        delete Players[j];
        Players[j] = 0;
    }
    purgeMissionRiders();
    purgeComputerRiders();
    purgeComputerActors();
    NumberOfPlayersAllocated = 0;
    NumberOfRidersAllocated = 0;
    purgeAnims();
    RaceRankType = AI_RR_None;
}
#endif

INCLUDE_ASM("ai/ai", resetRidersStatTotals__3cAI);
#ifdef SKIP_ASM
// Hands each rider's totals to the score interface, then clears them.
void cAI::resetRidersStatTotals()
{
    for (int i = 0; i < NumberOfRidersAllocated; i++) {
        cBEScoreInterface::processRiderStats(i, &Riders[i]->RiderMetrix->Totals);
        Riders[i]->RiderMetrix->resetTotals();
    }
}
#endif

INCLUDE_ASM("ai/ai", purgeAnims__3cAI);
#ifdef SKIP_ASM
void cAI::purgeAnims()
{
    for (int i = 0; i < 1; i++) {
        cAdfDataSource* source = cAnimDataBase::getAnimDataBase()->getSource(i);
        if (source != 0) {
            cGameAnimMap::TheGameAnimMap->remSource(source);
            cAnimDataBase::getAnimDataBase()->removeSource(i);
            delete source;
        }
    }
}
#endif

INCLUDE_ASM("ai/ai", loadAnims__3cAI);
#ifdef SKIP_ASM
// Loads the riders' basic animations.
void cAI::loadAnims()
{
    static const char* animFiles[1] = { "data/char/anm.big|data/char/basic.afl" };
    int handle;
    FILESYS_addbigsync("data/char/anm.big", 0, 100, &handle);
    for (int i = 0; i < 1; i++) {
        cAdfDataSource* source = new ("AdfDataSource", 0, 0) cAdfDataSource(animFiles[i]);
        cAnimDataBase::getAnimDataBase()->addSource(i, source);
        cGameAnimMap::TheGameAnimMap->addSource(i, source);
    }
    cGameAnimMap::TheGameAnimMap->testResolve();
    FILESYS_delbigsync(handle, 100);
}
#endif

INCLUDE_ASM("ai/ai", finishRemotePlayer__3cAI);
#ifdef SKIP_ASM
// In a network race left alone, finishes the remote players' race without a result.
void cAI::finishRemotePlayer()
{
    if (CurrentAIState == AIS_Race) {
        cGameComm::mGameComm->setFinishRaceAlone();
        for (int i = 0; i < NumberOfPlayersAllocated; i++) {
            cPlayer* player = Players[i];
            if (!player->isLocal()) {
                if (player->isFinishedRace()) {
                    return;
                }
                SSXApp->getGame()->getReplay()->endReplay();
                player->setDidNotFinish(true);
                player->doFinishEvent();
            }
        }
    }
}
#endif

INCLUDE_ASM("ai/ai", syncCheckSum__3cAI);
#ifdef SKIP_ASM
unsigned int cAI::syncCheckSum()
{
    unsigned int checkSum = _AIrand();
    for (int i = 0; i < NumberOfRidersAllocated; i++) {
        checkSum += Riders[i]->syncCheckSum();
    }
    return checkSum;
}
#endif

INCLUDE_ASM("ai/ai", applyPlayerRulesCustom__3cAIP7cPlayeri);
#ifdef SKIP_ASM
void cAI::applyPlayerRulesCustom(cPlayer* pPlayer, int playerIndex)
{
    int boostMode = 1;
    if (cBERules::getNoBoost()) {
        boostMode = 3;
    } else if (cBERules::getUnlimitedBoost()) {
        boostMode = 0;
    } else if (cBERules::getLooseAdrenalin(playerIndex)) {
        boostMode = 2;
    }
    pPlayer->setBoostMode(boostMode);
    if (cBERules::getStartFullBoost(playerIndex)) {
        pPlayer->mInitialBoostPower = 1.0f;
    }
    if (cBERules::getKOBoostOnly()) {
        pPlayer->mAllowedBoostPowerSources = 2;
    }
    if (cBERules::getNoUberTricks(playerIndex)) {
        pPlayer->setUbersAllowed(0);
    } else if (cBERules::getNoUberRails()) {
        pPlayer->setUbersAllowed(1);
    }
    if (cBERules::getFastRecovery(playerIndex)) {
        pPlayer->mWipeoutRecoveryMode = kWRM_Faster;
    }
    pPlayer->mLaunchDelaySecs = cBERules::getPlayerStartDelaySecs(playerIndex);
    cBENetworkInterface* network =
        static_cast<cBENetworkInterface*>(SSXApp->getBE()->getInterface(kInt_Network));
    if (network->getIsNetworkGame()) {
        if (network->getIsRankedGame()) {
            pPlayer->mForcedAttribLevel = 8;
        }
    } else if (cBERules::getLevel1Character(playerIndex)) {
        pPlayer->mForcedAttribLevel = 1;
    }
    cRiderMetrix* metrix = pPlayer->getMetrix();
    if (cBERules::getHalfPoints(playerIndex)) {
        metrix->mPointsMultiplier = 0.5f;
    }
    metrix->setInitialPointsTotal(cBERules::getStartingPoints(playerIndex));
}
#endif

INCLUDE_ASM("ai/ai", applyComputerRulesCustom__3cAIP9cComputer);
#ifdef SKIP_ASM
// The raw boost mode and power source values have no PSP names here.
void cAI::applyComputerRulesCustom(cComputer* pComputer)
{
    int boostMode = 1;
    if (cBERules::getNoBoost()) {
        boostMode = 3;
    } else if (cBERules::getUnlimitedBoost()) {
        boostMode = 0;
    } else if (cBERules::getLooseAdrenalin(0)) {
        boostMode = 2;
    }
    pComputer->setBoostMode(boostMode);
    if (cBERules::getStartFullBoost(0)) {
        pComputer->mInitialBoostPower = 1.0f;
    }
    if (cBERules::getKOBoostOnly()) {
        pComputer->mAllowedBoostPowerSources = 2;
    }
    if (cBERules::getNoUberRails()) {
        pComputer->setUbersAllowed(1);
    }
    pComputer->mLaunchDelaySecs = cBERules::getAIStartDelaySecs();
}
#endif

INCLUDE_ASM("ai/ai", updateOverlapList__3cAI);
#ifdef SKIP_ASM
void cAI::updateOverlapList()
{
    for (int i = 0; i < NumberOfRidersAllocated; i++)
    {
        Riders[i]->updateOverlapList();
    }
}
#endif

INCLUDE_ASM("ai/ai", writeToReplayFrame__3cAIP15cReplayFramePtr);
#ifdef SKIP_ASM
void cAI::writeToReplayFrame(cReplayFramePtr* data)
{
    data->write(reinterpret_cast<const char*>(this), 0x28); // the cAIState base

    for (int i = 0; i < NumberOfPlayersAllocated; i++) {
        Players[i]->getRiderHandler()->writeToReplayFrame(data);
    }
    for (int i = 0; i < NumberOfComputersAllocated; i++) {
        Computers[i]->getRiderHandler()->writeToReplayFrame(data);
    }
    for (int i = 0; i < NumberOfActorsAllocated; i++) {
        Actors[i]->getRiderHandler()->writeToReplayFrame(data);
    }
    cRenderStateMan::writeToReplayFrame(data);
}
#endif

INCLUDE_ASM("ai/ai", readFromReplayFrame__3cAIP15cReplayFramePtr);
#ifdef SKIP_ASM
void cAI::readFromReplayFrame(cReplayFramePtr* data)
{
    data->read(reinterpret_cast<char*>(this), 0x28); // the cAIState base
    tAIState state = CurrentAIState;
    forceAIState(PreviousAIState);
    PreviousAIStateHandler = CurrentAIStateHandler;
    forceAIState(state);

    for (int i = 0; i < NumberOfPlayersAllocated; i++) {
        Players[i]->getRiderHandler()->readFromReplayFrame(data);
    }
    for (int i = 0; i < NumberOfComputersAllocated; i++) {
        Computers[i]->getRiderHandler()->readFromReplayFrame(data);
    }
    for (int i = 0; i < NumberOfActorsAllocated; i++) {
        Actors[i]->getRiderHandler()->readFromReplayFrame(data);
    }
    cRenderStateMan::readFromReplayFrame(data);
}
#endif

INCLUDE_ASM("ai/ai", setPodiumActorList__3cAIP13eBECharacters);
#ifdef SKIP_ASM
void cAI::setPodiumActorList(eBECharacters* list)
{
    for (int i = 0; i < 2; i++)
    {
        PodiumActorList[i] = list[i];
    }
}
#endif

INCLUDE_ASM("ai/ai", getPodiumActorList__3cAIP13eBECharacters);
#ifdef SKIP_ASM
void cAI::getPodiumActorList(eBECharacters* list)
{
    for (int i = 0; i < 2; i++)
    {
        list[i] = PodiumActorList[i];
    }
}
#endif

INCLUDE_ASM("ai/ai", onlineAICheck__3cAI);
#ifdef SKIP_ASM
// Network games only: ends the race when its timers run out and sends the other machine a checksum each second.
void cAI::onlineAICheck()
{
    SSXApp->getBE()->getInterface(kInt_Network);
    if (!cBENetworkInterface::networkOpt.bIsNetworkGame) {
        return;
    }
    unsigned int checkSum = 0;
    if (AITick % 60 == 0) {
        checkSum = syncCheckSum();
    }
    if (getAIState() != AIS_Race) {
        if (getAIState() != AIS_PreRace || SSXApp->getGame()->getCurrentState() != kGFSM_Gate) {
            return;
        }
    }
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (race->getGameEvent() == kGAMEEVENT_RACE || race->getGameEvent() == kGAMEEVENT_RIVALTIME) {
        if (EndOfRaceTimer >= 0) {
            if (EndOfRaceTimer > 0 && --EndOfRaceTimer <= 0) {
                for (int i = 0; i < NumberOfPlayersAllocated; i++) {
                    if (!Players[i]->isPastFinishLine()) {
                        Players[i]->setDidNotFinish(true);
                        Players[i]->doFinishEvent();
                    }
                }
                SSXApp->getGame()->getReplay()->endReplay();
                EndOfRaceTimer = -1;
            }
        } else {
            if (AITick < 54060 && !isRaceFinished()) {
                for (int i = 0; i < NumberOfPlayersAllocated; i++) {
                    if (Players[i]->isPastFinishLine() && !cGameComm::mGameComm->mRemoteEndGame
                        && !cGameComm::mGameComm->mAlone) {
                        int ticks = 54180 - AITick;
                        if (ticks > 7200) {
                            ticks = 7200;
                        }
                        EndOfRaceTimer = ticks;
                    }
                }
            }
            if (AITick >= 54180 && !isRaceFinished()) {
                for (int i = 0; i < NumberOfPlayersAllocated; i++) {
                    if (!Players[i]->isPastFinishLine()) {
                        Players[i]->setDidNotFinish(true);
                        Players[i]->doFinishEvent();
                    }
                }
                SSXApp->getGame()->getReplay()->endReplay();
                EndOfRaceTimer = -1;
            }
        }
    }
    if (!SSXApp->getGame()->getReplay()->isPlayback() && AITick % 60 == 0) {
        cGameComm::mGameComm->updateSyncPacket(AITick, checkSum);
    }
}
#endif

INCLUDE_RODATA("ai/ai", _vt$10cRiderAnim);

INCLUDE_RODATA("ai/ai", _vt$3cAI);

INCLUDE_RODATA("ai/ai", D_004584D8);

INCLUDE_RODATA("ai/ai", D_00458500);

INCLUDE_RODATA("ai/ai", D_00458528);

INCLUDE_RODATA("ai/ai", D_00458550);

INCLUDE_RODATA("ai/ai", D_00458578);

INCLUDE_RODATA("ai/ai", D_004585A0);

INCLUDE_RODATA("ai/ai", D_004585C8);

INCLUDE_RODATA("ai/ai", _vt$9cComputer);

INCLUDE_RODATA("ai/ai", D_00458618);

INCLUDE_RODATA("ai/ai", D_00458660);

INCLUDE_RODATA("ai/ai", _vt$13cRiderHandler);

INCLUDE_RODATA("ai/ai", _vt$13cRiderHandler$13cScriptObject);

INCLUDE_RODATA("ai/ai", _vt$13cRiderHandler$6cRider);

INCLUDE_RODATA("ai/ai", _vt$17cHandplantControl$13cScriptObject);

INCLUDE_RODATA("ai/ai", _vt$17cHandplantControl$6cRider);

INCLUDE_RODATA("ai/ai", _vt$12cVoidControl$13cScriptObject);

INCLUDE_RODATA("ai/ai", _vt$12cVoidControl$6cRider);

INCLUDE_RODATA("ai/ai", _vt$13cResetControl$13cScriptObject);

INCLUDE_RODATA("ai/ai", _vt$13cResetControl$6cRider);

INCLUDE_RODATA("ai/ai", _vt$18cFinishLineControl$13cScriptObject);

INCLUDE_RODATA("ai/ai", _vt$18cFinishLineControl$6cRider);

INCLUDE_RODATA("ai/ai", _vt$15cWipeoutControl$13cScriptObject);

INCLUDE_RODATA("ai/ai", _vt$15cWipeoutControl$6cRider);

INCLUDE_RODATA("ai/ai", _vt$17cUberGrindControl$13cScriptObject);

INCLUDE_RODATA("ai/ai", _vt$17cUberGrindControl$6cRider);

INCLUDE_RODATA("ai/ai", _vt$17cRailslideControl$13cScriptObject);

INCLUDE_RODATA("ai/ai", _vt$17cRailslideControl$6cRider);

INCLUDE_RODATA("ai/ai", _vt$12cGateControl$13cScriptObject);

INCLUDE_RODATA("ai/ai", _vt$12cGateControl$6cRider);

INCLUDE_RODATA("ai/ai", _vt$12cSpinControl$13cScriptObject);

INCLUDE_RODATA("ai/ai", _vt$12cSpinControl$6cRider);

INCLUDE_RODATA("ai/ai", _vt$18cNaturalAirControl$13cScriptObject);

INCLUDE_RODATA("ai/ai", _vt$18cNaturalAirControl$6cRider);

INCLUDE_RODATA("ai/ai", _vt$12cBumpControl$13cScriptObject);

INCLUDE_RODATA("ai/ai", _vt$12cBumpControl$6cRider);

INCLUDE_RODATA("ai/ai", _vt$15cPrewindControl$13cScriptObject);

INCLUDE_RODATA("ai/ai", _vt$15cPrewindControl$6cRider);

INCLUDE_RODATA("ai/ai", _vt$18cBoardPressControl$13cScriptObject);

INCLUDE_RODATA("ai/ai", _vt$18cBoardPressControl$6cRider);

INCLUDE_RODATA("ai/ai", _vt$14cCruiseControl$13cScriptObject);

INCLUDE_RODATA("ai/ai", _vt$14cCruiseControl$6cRider);

INCLUDE_RODATA("ai/ai", _vt$16cHandplantMotion$13cScriptObject);

INCLUDE_RODATA("ai/ai", _vt$16cHandplantMotion$6cRider);

INCLUDE_RODATA("ai/ai", _vt$13cStaticMotion$13cScriptObject);

INCLUDE_RODATA("ai/ai", _vt$13cStaticMotion$6cRider);

INCLUDE_RODATA("ai/ai", _vt$14cWipeoutMotion$13cScriptObject);

INCLUDE_RODATA("ai/ai", _vt$14cWipeoutMotion$6cRider);

INCLUDE_RODATA("ai/ai", D_004598A8);

INCLUDE_RODATA("ai/ai", _vt$16cRailslideMotion$6cRider);

INCLUDE_RODATA("ai/ai", _vt$10cAirMotion$13cScriptObject);

INCLUDE_RODATA("ai/ai", _vt$10cAirMotion$6cRider);

INCLUDE_RODATA("ai/ai", _vt$13cGroundMotion$13cScriptObject);

INCLUDE_RODATA("ai/ai", _vt$13cGroundMotion$6cRider);

INCLUDE_RODATA("ai/ai", D_00459B90);

INCLUDE_RODATA("ai/ai", D_00459BD0);

INCLUDE_RODATA("ai/ai", _vt$6cRider);

INCLUDE_RODATA("ai/ai", _vt$6cBeing);

INCLUDE_RODATA("ai/ai", D_00459D50);

INCLUDE_RODATA("ai/ai", D_00459D60);

INCLUDE_RODATA("ai/ai", MotionStateNames);
#ifdef SKIP_ASM
// "Air" is ai/ridermetrix's named array (D_004A0FD8, ai/ridermetrix.h); "Railslide" and "Handplant" are the literals
// above, shared with ControlStateNames.
const char* const MotionStateNames[] = {"Ground", D_004A0FD8, "Wipeout", "Static", "Railslide", "Handplant"};
#endif

INCLUDE_RODATA("ai/ai", D_00459D88);

INCLUDE_RODATA("ai/ai", D_00459D98);

INCLUDE_RODATA("ai/ai", D_00459DA8);

INCLUDE_RODATA("ai/ai", D_00459DB8);

INCLUDE_RODATA("ai/ai", ControlStateNames);
#ifdef SKIP_ASM
const char* const ControlStateNames[] = {"Cruise", "BoardPress", "Prewind", "Bump", "NaturalAir", "Spin", "Gate", "Railslide", "Wipeout", "Reset", "FinishLine", "Handplant", "UberGrind", "Void"};
#endif

INCLUDE_RODATA("ai/ai", kBigAirBonusDB);
#ifdef SKIP_ASM
const tHoldBonusDB kBigAirBonusDB[] = {{6.0f, 5000.0f}, {8.0f, 5000.0f}, {10.0f, 10000.0f}, {-1.0f, 0.0f}};
#endif

INCLUDE_RODATA("ai/ai", kLongGrabBonusDB);
#ifdef SKIP_ASM
const tHoldBonusDB kLongGrabBonusDB[] = {{3.0f, 4000.0f}, {6.0f, 2000.0f}, {9.0f, 1000.0f}, {-1.0f, 0.0f}};
#endif

INCLUDE_RODATA("ai/ai", kLongPressBonusDB);
#ifdef SKIP_ASM
const tHoldBonusDB kLongPressBonusDB[] = {{5.0f, 1000.0f}, {10.0f, 2000.0f}, {15.0f, 4000.0f}, {20.0f, 4000.0f}, {25.0f, 4000.0f}, {30.0f, 4000.0f}, {35.0f, 4000.0f}, {40.0f, 4000.0f}, {45.0f, 4000.0f}, {50.0f, 4000.0f}, {55.0f, 4000.0f}, {60.0f, 4000.0f}, {65.0f, 4000.0f}, {70.0f, 4000.0f}, {75.0f, 4000.0f}, {80.0f, 4000.0f}, {85.0f, 4000.0f}, {90.0f, 4000.0f}, {95.0f, 4000.0f}, {100.0f, 4000.0f}, {105.0f, 4000.0f}, {110.0f, 4000.0f}, {115.0f, 4000.0f}, {120.0f, 4000.0f}, {-1.0f, 0.0f}};
#endif

INCLUDE_RODATA("ai/ai", kLongPlantBonusDB);
#ifdef SKIP_ASM
const tHoldBonusDB kLongPlantBonusDB[] = {{2.0f, 2000.0f}, {3.0f, 2000.0f}, {4.0f, 2000.0f}, {5.0f, 2000.0f}, {6.0f, 2000.0f}, {7.0f, 2000.0f}, {8.0f, 2000.0f}, {9.0f, 2000.0f}, {10.0f, 2000.0f}, {11.0f, 2000.0f}, {12.0f, 2000.0f}, {-1.0f, 0.0f}};
#endif

INCLUDE_RODATA("ai/ai", kLongRailBonusDB);
#ifdef SKIP_ASM
const tHoldBonusDB kLongRailBonusDB[] = {{10000.0f, 1000.0f}, {12000.0f, 3000.0f}, {14000.0f, 5000.0f}, {16000.0f, 7000.0f}, {18000.0f, 9000.0f}, {20000.0f, 12000.0f}, {22000.0f, 16000.0f}, {24000.0f, 20000.0f}, {26000.0f, 30000.0f}, {28000.0f, 40000.0f}, {30000.0f, 50000.0f}, {-1.0f, 0.0f}};
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
// The board-press balance curves: the confman default (Def) and the live tuned copy, as in groundmotion.
const t2Vector* kBPEasyBalanceRateDef = cfm_def::Physics_BoardPress_kBPEasyBalanceRate_data;
const t2Vector* kBPEasyBalanceRate = cfm_sav::Physics_BoardPress_kBPEasyBalanceRate;
const t2Vector* kBPHardBalanceRateDef = cfm_def::Physics_BoardPress_kBPHardBalanceRate_data;
const t2Vector* kBPHardBalanceRate = cfm_sav::Physics_BoardPress_kBPHardBalanceRate;
unsigned int kInAirSphereMask = 3;
const t2Vector* kPowderTiltBwdDef = cfm_def::Physics_Cruise_kPowderTiltBwd_data;
#endif
