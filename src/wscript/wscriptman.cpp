#ifdef SKIP_ASM
#pragma implementation "wscriptman.h" // emits the header's vtables here, as before the header got #pragma interface
#endif
#include "common.h"
#include "luno/lunofunc.h"
#include "luno/lunovm.h"
#include "replay/frameptr.h"
#include "bx/hashname.h"
#include "wscript/wscriptman.h"
#include "ai/trickname.h"
#include "wscript/wscriptprocess.h"
#include "wscript/wscripttask.h"
#include "wscript/wscriptmission.h"
#include "world/world.h"
#include "world/wscriptcache.h"
#include "world/worldcache.h"
#include "luno/lunotable.h"
#include "object/instancenode.h"
#include "realmem.h"
#include "ai/ai.h"
#include "ai/rider.h"
#include "bx/memman.h"
#include "be/beintmission.h"
#include "be/be.h"
#include "replay/replay.h"
#include "replay/playbackman.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"
#include "be/beintnewrace.h"
#include "be/beintecon.h"
#include "intersect/intersectinfo.h"
#include "ai/being.h"
#include "be/belibrary.h"
#include "visualfx/avalanche.h"

INCLUDE_ASM("wscript/wscriptman", __11cWScriptMan);
#ifdef SKIP_ASM
// The base and member constructors run first (MissionHeightInstId -1, the menu queue, the three process lists and
// the collect pool); then the one manager is noted, the section tables cleared and init run.
cWScriptMan::cWScriptMan()
{
    TheWScriptMan = this;
    World = cWorld::getTheWorld();
    MEM_fill(GlobalTables, 0, sizeof(GlobalTables));
    init();
}
#endif

INCLUDE_ASM("wscript/wscriptman", _$_11cWScriptMan);
#ifdef SKIP_ASM
cWScriptMan::~cWScriptMan()
{
    purgeGlobalTables();
    TheWScriptMan = 0;
}
#endif

INCLUDE_ASM("wscript/wscriptman", init__11cWScriptMan);
#ifdef SKIP_ASM
void cWScriptMan::init()
{
    Inst = 0;
    Being = 0;
    CollideInfo = 0;
    IntersectInfo = 0;
    CurrentProcess = 0;
    CurrentTask = 0;
    TrickDef = 0;
    LocalMissionCmd = 0;
    MissionPointsEnable = false;
    MissionPoints = 0;
    MissionCountEnable = false;
    MissionCount = 0;
    MissionCountMax = 0;
    MissionTicksEnable = false;
    MissionTicks = 0;
    MissionHeightEnable = false;
    MissionHeightBeing = 0;
    MissionTrickEnable = false;
    LocalMissionId = 0xFFFFFFFF;
    LocalMissionCmdId = 0xFFFFFFFF;
    MissionPointsGoal = -1;
    MissionTicksDir = -1;
    MissionHeightInstId.m_ID = 0xFFFFFFFF;
    MEM_fill(&MissionTrick, 0, sizeof(MissionTrick));
    MissionMenuQueue.init();
    Events.NumEvents = 0;
    MEM_fill(Events.Events, 0, sizeof(Events.Events));
    rebuildGlobalTables();
}
#endif

INCLUDE_ASM("wscript/wscriptman", purgeGlobalTables__11cWScriptMan);
#ifdef SKIP_ASM
void cWScriptMan::purgeGlobalTables()
{
    for (int i = 0; i < 50; i++)
    {
        if (GlobalTables[i])
        {
            delete GlobalTables[i];
            GlobalTables[i] = 0;
        }
    }
}
#endif

INCLUDE_ASM("wscript/wscriptman", rebuildGlobalTables__11cWScriptMan);
#ifdef SKIP_ASM
// Makes the global tables again for every section whose scripts are loaded.
void cWScriptMan::rebuildGlobalTables()
{
    purgeGlobalTables();
    int numSections = World->getNumSections();
    for (int i = 0; i < numSections; i++) {
        if (World->getWScriptCache()->hasScriptData(i)) {
            allocateGlobalTable(i);
        }
    }
}
#endif

INCLUDE_ASM("wscript/wscriptman", loadSection__11cWScriptManUi);
#ifdef SKIP_ASM
void cWScriptMan::loadSection(unsigned int sectionId)
{
    allocateGlobalTable(sectionId);
}
#endif

INCLUDE_ASM("wscript/wscriptman", allocateGlobalTable__11cWScriptManUi);
#ifdef SKIP_ASM
void cWScriptMan::allocateGlobalTable(unsigned int sectionId)
{
    if (GlobalTables[sectionId]) {
        delete GlobalTables[sectionId];
    }
    GlobalTables[sectionId] = new ("cLunoTable", 0x20000000, 0) luno::cLunoTable(0x40);
}
#endif

INCLUDE_ASM("wscript/wscriptman", activeSection__11cWScriptManUi);
#ifdef SKIP_ASM
void cWScriptMan::activeSection(unsigned int sectionId)
{
    int numScripts = World->getNumProcessScripts(sectionId);
    const tWScriptProcessData* scripts = World->getProcessScripts(sectionId);

    for (int i = 0; i < numScripts; i++)
    {
        addProcess(sectionId, &scripts[i], false);
    }
}
#endif

INCLUDE_ASM("wscript/wscriptman", setupMissions__11cWScriptMan);
#ifdef SKIP_ASM
// Adds every section's missions in a mode-4 race with one player, then loads the location's playbacks.
void cWScriptMan::setupMissions()
{
    SSXApp->getGame()->getPlaybackMan()->purgeLocation();
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (race->getGameMode() == kGAMEMODE_FREERIDE && SSXApp->getGame()->getAI()->getNumPlayers() == 1) {
        int numSections = World->getNumSections();
        for (int section = 0; section < numSections; section++) {
            int numMissions = World->getNumMissionScripts(section);
            const tWScriptMissionData* missions = World->getMissionScripts(section);
            for (int i = 0; i < numMissions; i++) {
                addProcess(section, &missions[i], (section << 16) + section, false);
            }
        }
        SSXApp->getGame()->getPlaybackMan()->initLocation(race->getLocation()->fileName);
    }
    updateWorld();
}
#endif

INCLUDE_ASM("wscript/wscriptman", updateWorld__11cWScriptMan);
#ifdef SKIP_ASM
// Runs the world-update script of every mission but the local one, each on a temporary table.
void cWScriptMan::updateWorld()
{
    int numSections = World->getNumSections();
    for (int section = 0; section < numSections; section++) {
        int numMissions = World->getNumMissionScripts(section);
        const tWScriptMissionData* missions = World->getMissionScripts(section);
        for (int i = 0; i < numMissions; i++) {
            if (missions[i].ProcessId != LocalMissionId) {
                luno::cLunoTable* table = new ("SetupLocalTable", 0x20000000, 0) luno::cLunoTable(8);
                const char* code = getScriptCode(missions[i].MissionScriptId[3]);
                if (code) {
                    luno::cLunoFunc func(code, 0);
                    luno::cLunoVar result;
                    luno::cLunoVM vm;
                    vm.run(func, *table, result);
                }
                delete table;
            }
        }
    }
    Inst = 0;
    CollideInfo = 0;
    IntersectInfo = 0;
    CurrentProcess = 0;
    CurrentTask = 0;
}
#endif

INCLUDE_ASM("wscript/wscriptman", purgeMissions__11cWScriptMan);
#ifdef SKIP_ASM
void cWScriptMan::purgeMissions()
{
    ActiveList.deleteAll();
    AddList.deleteAll();
    IdleList.deleteAll();
}
#endif

INCLUDE_ASM("wscript/wscriptman", purgeSection__11cWScriptManUi);
#ifdef SKIP_ASM
void cWScriptMan::purgeSection(unsigned int sectionId)
{
    IdleList.unloadSection(sectionId);
    ActiveList.unloadSection(sectionId);
    AddList.unloadSection(sectionId);

    if (GlobalTables[sectionId])
    {
        delete GlobalTables[sectionId];
        GlobalTables[sectionId] = 0;
    }
}
#endif

INCLUDE_ASM("wscript/wscriptman", unloadSection__11cWScriptManUi);
#ifdef SKIP_ASM
void cWScriptMan::unloadSection(unsigned int sectionId)
{
    purgeSection(sectionId);
    World->getWScriptCache()->unload(sectionId);
}
#endif

INCLUDE_ASM("wscript/wscriptman", initMissions__11cWScriptMan);
#ifdef SKIP_ASM
// Drops every process, then reactivates the sections whose scripts are loaded and purges the others.
void cWScriptMan::initMissions()
{
    ActiveList.deleteAll();
    AddList.deleteAll();
    IdleList.deleteAll();
    init();
    int numSections = World->getNumSections();
    for (int section = 0; section < numSections; section++) {
        if (World->getWScriptCache()->hasScriptData(section)) {
            activeSection(section);
        } else {
            purgeSection(section);
        }
    }
}
#endif

INCLUDE_ASM("wscript/wscriptman", processLocalMissionCmd__11cWScriptMan);
#ifdef SKIP_ASM
// Carries out the pending local-mission command.
void cWScriptMan::processLocalMissionCmd()
{
    switch (LocalMissionCmd) {
    case 1:
        updateWorld();
        doMissionCmd(LocalMissionCmdId, 1, 0);
        cAudioInterface::bxAudio()->BigChallengeBegin(LocalMissionId);
        SSXApp->getGame()->getReplay()->startRace();
        break;
    case 2:
        doMissionCmd(LocalMissionCmdId, 3, 0);
        break;
    case 3:
        doMissionCmd(LocalMissionCmdId, 0x12, 0);
        updateWorld();
        cAudioInterface::bxAudio()->BigChallengeFailed(true);
        break;
    case 4:
        doMissionCmd(LocalMissionCmdId, 5, 0);
        updateWorld();
        cAudioInterface::bxAudio()->BigChallengeFailed(true);
        break;
    case 5:
        SSXApp->getGame()->getPlaybackMan()->startPreview();
        doMissionCmd(LocalMissionCmdId, 1, 1);
        updateWorld();
        break;
    case 6:
        doMissionCmd(LocalMissionCmdId, 0x12, 0);
        updateWorld();
        break;
    }
    LocalMissionCmd = 0;
    LocalMissionCmdId = 0xFFFFFFFF;
}
#endif

INCLUDE_ASM("wscript/wscriptman", update__11cWScriptMan);
#ifdef SKIP_ASM
// Runs the pending mission command, starts the added processes, then hands the events to the active
// processes and updates them.
void cWScriptMan::update()
{
    processLocalMissionCmd();
    MissionPointsEnable = false;
    MissionCountEnable = false;
    MissionTicksEnable = false;
    MissionHeightEnable = false;
    MissionTrickEnable = false;

    cWScriptProcess* process;
    while ((process = AddList.removeHead()) != 0) {
        IdleList.addProcess(process);
        startProcess(process);
    }

    tWScriptEventList events = Events;
    Events.NumEvents = 0;
    for (int i = 0; i < events.NumEvents; i++) {
        tWScriptEvent& event = events.Events[i];
        if (static_cast<unsigned short>(event.EventId) == 0) {
            Inst = World->getInstanceResource(event.InstId);
        }
        cWScriptProcess* next = ActiveList.getHead();
        while (next) {
            cWScriptProcess* current = next;
            next = current->getNext();
            CurrentProcess = current;
            if (event.EventId & 0x20000) {
                current->dispatchProcessEvent(event);
            }
            if (event.EventId & 0x10000) {
                current->dispatchTaskEvent(event);
            }
        }
        Inst = 0;
        CurrentProcess = 0;
    }

    cWScriptProcess* next = ActiveList.getHead();
    while (next) {
        cWScriptProcess* current = next;
        next = current->getNext();
        CurrentProcess = current;
        current->update();
    }
    CurrentProcess = 0;
}
#endif

INCLUDE_ASM("wscript/wscriptman", addProcess__11cWScriptManUiPC19tWScriptProcessDatab);
#ifdef SKIP_ASM
cWScriptProcess* cWScriptMan::addProcess(unsigned int sectionId, const tWScriptProcessData* data, bool start)
{
    cWScriptProcess* process = new ("WScriptProcess", 0x20000000, 0) cWScriptProcess(this, sectionId, data);
    if (start) {
        AddList.addProcess(process);
    } else {
        IdleList.addProcess(process);
    }
    return process;
}
#endif

INCLUDE_ASM("wscript/wscriptman", addProcess__11cWScriptManUiPC19tWScriptMissionDataib);
#ifdef SKIP_ASM
cWScriptMission* cWScriptMan::addProcess(unsigned int sectionId, const tWScriptMissionData* data, int sortKey,
                                         bool start)
{
    cWScriptMission* mission =
        new ("WScriptMission", 0x20000000, 0) cWScriptMission(this, sectionId, data, sortKey);
    if (start) {
        AddList.addProcess(mission);
    } else {
        IdleList.addProcess(mission);
    }
    return mission;
}
#endif

INCLUDE_ASM("wscript/wscriptman", remProcess__11cWScriptManUi);
#ifdef SKIP_ASM
// Deletes the process with this ID.
void cWScriptMan::remProcess(unsigned int processId)
{
    cWScriptProcess* process;
    if ((process = ActiveList.findProcess(processId)) != 0) {
        ActiveList.removeProcess(process);
        delete process;
    } else if ((process = AddList.findProcess(processId)) != 0) {
        AddList.removeProcess(process);
        delete process;
    } else if ((process = IdleList.findProcess(processId)) != 0) {
        IdleList.removeProcess(process);
        delete process;
    }
}
#endif

INCLUDE_ASM("wscript/wscriptman", removeProcess__11cWScriptManP15cWScriptProcess);
#ifdef SKIP_ASM
// Unlinks the process from whichever list holds it.
void cWScriptMan::removeProcess(cWScriptProcess* process)
{
    if (!ActiveList.removeProcess(process)) {
        if (!IdleList.removeProcess(process)) {
            AddList.removeProcess(process);
        }
    }
}
#endif

INCLUDE_ASM("wscript/wscriptman", startProcess__11cWScriptManP15cWScriptProcess);
#ifdef SKIP_ASM
void cWScriptMan::startProcess(cWScriptProcess* process)
{
    cWScriptProcess* previous = CurrentProcess;
    CurrentProcess = process;
    process->processStart();
    CurrentProcess = previous;
}
#endif

INCLUDE_ASM("wscript/wscriptman", stopProcess__11cWScriptManP15cWScriptProcess);
#ifdef SKIP_ASM
void cWScriptMan::stopProcess(cWScriptProcess* process)
{
    cWScriptProcess* previous = CurrentProcess;
    CurrentProcess = process;
    process->processEnd();
    CurrentProcess = previous;
}
#endif

INCLUDE_ASM("wscript/wscriptman", eventCollide__11cWScriptManG11tResourceID);
#ifdef SKIP_ASM
void cWScriptMan::eventCollide(tResourceID instId)
{
    tWScriptEvent event;
    event.EventId = 0x70000; // the collision event
    event.InstId = instId;
    Events.add(event);
}
#endif

INCLUDE_ASM("wscript/wscriptman", eventJump__11cWScriptMan);
#ifdef SKIP_ASM
void cWScriptMan::eventJump()
{
    tWScriptEvent event;
    event.EventId = 0x70001;
    Events.add(event);
}
#endif

INCLUDE_ASM("wscript/wscriptman", eventLand__11cWScriptMan);
#ifdef SKIP_ASM
void cWScriptMan::eventLand()
{
    tWScriptEvent event;
    event.EventId = 0x70002;
    Events.add(event);
}
#endif

INCLUDE_ASM("wscript/wscriptman", eventTrick__11cWScriptManPC13tTrickNameDef);
#ifdef SKIP_ASM
void cWScriptMan::eventTrick(const tTrickNameDef* trick)
{
    tWScriptEvent event;
    event.EventId = 0x70003;
    event.Trick = *trick;
    Events.add(event);
}
#endif

INCLUDE_ASM("wscript/wscriptman", eventWipeout__11cWScriptMan);
#ifdef SKIP_ASM
void cWScriptMan::eventWipeout()
{
    tWScriptEvent event;
    event.EventId = 0x70004;
    Events.add(event);
}
#endif

INCLUDE_ASM("wscript/wscriptman", eventReset__11cWScriptMan);
#ifdef SKIP_ASM
void cWScriptMan::eventReset()
{
    tWScriptEvent event;
    event.EventId = 0x70005;
    Events.add(event);
}
#endif

INCLUDE_ASM("wscript/wscriptman", processStart__11cWScriptManP15cWScriptProcess);
#ifdef SKIP_ASM
void cWScriptMan::processStart(cWScriptProcess* process)
{
    IdleList.removeProcess(process);
    ActiveList.addProcess(process);
}
#endif

INCLUDE_ASM("wscript/wscriptman", processEnd__11cWScriptManP15cWScriptProcess);
#ifdef SKIP_ASM
void cWScriptMan::processEnd(cWScriptProcess* process)
{
    if (ActiveList.findProcess(process)) {
        ActiveList.removeProcess(process);
        IdleList.addProcess(process);
    }
}
#endif

INCLUDE_ASM("wscript/wscriptman", processPass__11cWScriptManP15cWScriptProcess);
#ifdef SKIP_ASM
void cWScriptMan::processPass(cWScriptProcess* process)
{
    if (ActiveList.findProcess(process)) {
        ActiveList.removeProcess(process);
        IdleList.addProcess(process);
    }
    LocalMissionId = 0xFFFFFFFF;
}
#endif

INCLUDE_ASM("wscript/wscriptman", getScriptCode__C11cWScriptManG11tResourceID);
#ifdef SKIP_ASM
const char* cWScriptMan::getScriptCode(tResourceID scriptId) const
{
    if (scriptId.m_ID != tResourceID::Invalid().m_ID)
    {
        return World->getWScriptScript(scriptId);
    }
    return 0;
}
#endif

INCLUDE_ASM("wscript/wscriptman", getHeightCurr__11cWScriptMan);
#ifdef SKIP_ASM
float cWScriptMan::getHeightCurr()
{
    if (MissionHeightEnable) {
        tInstanceRecord* instance = World->getInstanceResource(MissionHeightInstId);
        cRider* rider = SSXApp->getGame()->getAI()->getRider(MissionHeightBeing);
        float riderHeight = rider->getPosition().z;
        t4Vector instancePosition = instance->m_fmTransform.getOffset();
        float height = riderHeight - instancePosition.z;
        if (height >= 0.0f) {
            return height;
        }
    }
    return 0.0f;
}
#endif

INCLUDE_ASM("wscript/wscriptman", runScript__11cWScriptManRC11tResourceID);
#ifdef SKIP_ASM
// 91.58%: one register (v1 for v0) and one store order differ. See docs/problematic_functions.md.
// Runs the script on its section's global table.
void cWScriptMan::runScript(const tResourceID& scriptId)
{
    luno::cLunoFunc func(World->getWScriptScript(scriptId), 0);
    luno::cLunoVar result;
    const luno::cLunoTable* table = GlobalTables[scriptId.m_Section];
    luno::cLunoVM vm;
    vm.run(func, *table, result);
}
#endif

INCLUDE_ASM("wscript/wscriptman", runScriptAs__11cWScriptManRC11tResourceIDP15tInstanceRecord);
#ifdef SKIP_ASM
// runScript with the given instance as the current one.
void cWScriptMan::runScriptAs(const tResourceID& scriptId, tInstanceRecord* instance)
{
    tInstanceRecord* previous = Inst;
    Inst = instance;
    luno::cLunoFunc func(World->getWScriptScript(scriptId), 0);
    luno::cLunoVar result;
    const luno::cLunoTable* table = GlobalTables[scriptId.m_Section];
    luno::cLunoVM vm;
    vm.run(func, *table, result);
    Inst = previous;
}
#endif

INCLUDE_ASM("wscript/wscriptman", isFunc__C11cWScriptManUiUi);
#ifdef SKIP_ASM
// Whether the section's global script table holds a function at this index.
bool cWScriptMan::isFunc(unsigned int sectionId, unsigned int funcId) const
{
    if (GlobalTables[sectionId]) {
        luno::cLunoVar index(funcId);
        return GlobalTables[sectionId]->get(index).isFunc();
    }
    return false;
}
#endif

INCLUDE_ASM("wscript/wscriptman", runFunc__11cWScriptManUiUi);
#ifdef SKIP_ASM
// Runs the function at this index of the section's global script table.
void cWScriptMan::runFunc(unsigned int sectionId, unsigned int funcId)
{
    luno::cLunoVar index(funcId);
    luno::cLunoFunc func = GlobalTables[sectionId]->get(index).asFunc();
    luno::cLunoVar result;
    luno::cLunoVM vm;
    vm.run(func, *GlobalTables[sectionId], result);
}
#endif

INCLUDE_ASM("wscript/wscriptman", runGlobalScripts__11cWScriptMan);
#ifdef SKIP_ASM
// Runs the global scripts of every fully loaded section, with no being.
void cWScriptMan::runGlobalScripts()
{
    cAvalanche::reset();
    for (int i = 0; i < 1; i++) {
        CollectPools[i].init();
    }
    int being = Being;
    Being = -1;
    Inst = 0;
    CollideInfo = 0;
    IntersectInfo = 0;
    CurrentProcess = 0;
    CurrentTask = 0;
    int numSections = World->getNumSections();
    for (int section = 0; section < numSections; section++) {
        if (World->getWScriptCache()->isResolved(section)) {
            const tWScriptGlobalData* scripts = World->getGlobalScripts(section);
            if (scripts) {
                int numScripts = World->getNumGlobalScripts(section);
                for (int i = 0; i < numScripts; i++, scripts++) {
                    runScript(scripts->ScriptId);
                }
            }
        }
    }
    Being = being;
    CollideInfo = 0;
    IntersectInfo = 0;
    CurrentProcess = 0;
    CurrentTask = 0;
    Inst = 0;
}
#endif

INCLUDE_ASM("wscript/wscriptman", doOnCollideScript__11cWScriptManPC12tCollideInfoPC14tIntersectInfoP6cBeing);
#ifdef SKIP_ASM
// Runs the collision script of the instance a being hit, unless it is a rider who didn't finish.
void cWScriptMan::doOnCollideScript(const tCollideInfo* collide, const tIntersectInfo* intersect, cBeing* being)
{
    int previous = Being;
    Being = being->getAIIndex();
    Inst = intersect->Inst;
    CollideInfo = collide;
    IntersectInfo = intersect;
    if (being->isHuman()) {
        if (SSXApp->getGame()->getCurrentState() != 4 && static_cast<cRider*>(being)->getDidNotFinish()) {
            Being = previous;
            CollideInfo = 0;
            IntersectInfo = 0;
            Inst = 0;
            return;
        }
        eventCollide(Inst->m_RID);
    }
    {
        tResourceID scriptId = World->getWScriptHeaderId(Inst, 2);
        if (scriptId != tResourceID::Invalid()) {
            if (!CurrentProcess && !CurrentTask) {
                runScript(scriptId);
            } else {
                luno::cLunoFunc func(World->getWScriptScript(scriptId), 0);
                luno::cLunoVar result;
                luno::cLunoVM vm;
                luno::cLunoTable* table =
                    CurrentTask ? CurrentTask->Process->getLocalTable() : CurrentProcess->getLocalTable();
                if (table) {
                    vm.run(func, *table, result);
                } else {
                    table = new ("SetupLocalTable", 0x20000000, 0) luno::cLunoTable(8);
                    vm.run(func, *table, result);
                    delete table;
                }
            }
        }
        if (Inst->m_pActiveNode) {
            Inst->m_pActiveNode->setDebounce(0.5f);
        }
    }
    Being = previous;
    CollideInfo = 0;
    IntersectInfo = 0;
    Inst = 0;
}
#endif

INCLUDE_ASM("wscript/wscriptman", hasOnFocusScript__C11cWScriptManP15tInstanceRecord);
#ifdef SKIP_ASM
bool cWScriptMan::hasOnFocusScript(tInstanceRecord* instance) const
{
    return World->getWScriptHeaderId(instance, 1) != tResourceID::Invalid();
}
#endif

INCLUDE_ASM("wscript/wscriptman", doOnFocusScript__11cWScriptManP15tInstanceRecord);
#ifdef SKIP_ASM
void cWScriptMan::doOnFocusScript(tInstanceRecord* instance)
{
    Inst = instance;
    tResourceID scriptId = World->getWScriptHeaderId(instance, 1);
    if (scriptId != tResourceID::Invalid()) {
        runScript(scriptId);
    }
    Inst = 0;
}
#endif

INCLUDE_ASM("wscript/wscriptman", hasOnLoseFocusScript__C11cWScriptManP15tInstanceRecord);
#ifdef SKIP_ASM
bool cWScriptMan::hasOnLoseFocusScript(tInstanceRecord* instance) const
{
    return World->getWScriptHeaderId(instance, 3) != tResourceID::Invalid();
}
#endif

INCLUDE_ASM("wscript/wscriptman", isFocusInstance__C11cWScriptManP15tInstanceRecord);
#ifdef SKIP_ASM
// Whether an instance needs focus: it has a node already, or its loaded section gives it a focus script.
bool cWScriptMan::isFocusInstance(tInstanceRecord* instance) const
{
    if (instance->m_pActiveNode) {
        return true;
    }
    if (World->getWScriptCache()->isResolved(instance->m_RID.m_Section)) {
        if (hasOnFocusScript(instance) || hasOnLoseFocusScript(instance)) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("wscript/wscriptman", upFocusScript__11cWScriptManP15tInstanceRecord);
#ifdef SKIP_ASM
// An instance with a node counts its focus there; otherwise its section's focus script runs.
void cWScriptMan::upFocusScript(tInstanceRecord* instance)
{
    if (instance->m_pActiveNode != 0) {
        if (instance->m_pActiveNode->hasFocusCount()) {
            instance->m_pActiveNode->incFocusCount(instance);
        }
    } else if (World->getWScriptCache()->isResolved(instance->m_RID.m_Section)) {
        if (hasOnFocusScript(instance)) {
            doOnFocusScript(instance);
        }
    }
}
#endif

INCLUDE_ASM("wscript/wscriptman", downFocusScript__11cWScriptManP15tInstanceRecord);
#ifdef SKIP_ASM
// An instance with a node drops its focus there. A node without a focus count (other than a dead one) runs
// its instance's lose-focus script, or loses the focus itself.
void cWScriptMan::downFocusScript(tInstanceRecord* instance)
{
    if (instance->m_pActiveNode != 0) {
        if (instance->m_pActiveNode->hasFocusCount()) {
            instance->m_pActiveNode->decFocusCount(instance);
        } else if (instance->m_pActiveNode->ObjNodeType != ATYPE_DEAD) {
            // From here on, the node's own instance.
            instance = instance->m_pActiveNode->Instance;
            if (hasOnLoseFocusScript(instance)) {
                doOnLoseFocusScript(instance);
            } else {
                instance->m_pActiveNode->loseFocus();
            }
        }
    } else if (hasOnLoseFocusScript(instance)) {
        doOnLoseFocusScript(instance);
    }
}
#endif

INCLUDE_ASM("wscript/wscriptman", doOnLoseFocusScript__11cWScriptManP15tInstanceRecord);
#ifdef SKIP_ASM
void cWScriptMan::doOnLoseFocusScript(tInstanceRecord* instance)
{
    Inst = instance;
    tResourceID scriptId = World->getWScriptHeaderId(instance, 3);
    if (scriptId != tResourceID::Invalid()) {
        runScript(scriptId);
    }
    Inst = 0;
}
#endif

INCLUDE_ASM("wscript/wscriptman", hasOnExpireScript__C11cWScriptManP15tInstanceRecord);
#ifdef SKIP_ASM
bool cWScriptMan::hasOnExpireScript(tInstanceRecord* instance) const
{
    return World->getWScriptHeaderId(instance, 4) != tResourceID::Invalid();
}
#endif

INCLUDE_ASM("wscript/wscriptman", doOnExpireScript__11cWScriptManP15tInstanceRecord);
#ifdef SKIP_ASM
void cWScriptMan::doOnExpireScript(tInstanceRecord* instance)
{
    Inst = instance;
    tResourceID scriptId = World->getWScriptHeaderId(instance, 4);
    if (scriptId != tResourceID::Invalid()) {
        runScript(scriptId);
    }
    Inst = 0;
}
#endif

INCLUDE_ASM("wscript/wscriptman", doOnInitScript__11cWScriptManP15tInstanceRecord);
#ifdef SKIP_ASM
// Runs the instance's script of header type 0.
void cWScriptMan::doOnInitScript(tInstanceRecord* instance)
{
    Inst = instance;
    tResourceID scriptId = World->getWScriptHeaderId(instance, 0);
    if (scriptId != tResourceID::Invalid()) {
        runScript(scriptId);
    }
    Inst = 0;
}
#endif

INCLUDE_ASM("wscript/wscriptman", hasOnFrameUpdateScript__11cWScriptManP15tInstanceRecord);
#ifdef SKIP_ASM
bool cWScriptMan::hasOnFrameUpdateScript(tInstanceRecord* instance)
{
    return World->getWScriptHeaderId(instance, 5) != tResourceID::Invalid();
}
#endif

INCLUDE_ASM("wscript/wscriptman", doOnFrameUpdateScript__11cWScriptManP15tInstanceRecord);
#ifdef SKIP_ASM
void cWScriptMan::doOnFrameUpdateScript(tInstanceRecord* instance)
{
    Inst = instance;
    tResourceID scriptId = World->getWScriptHeaderId(instance, 5);
    if (scriptId != tResourceID::Invalid()) {
        runScript(scriptId);
    }
    Inst = 0;
}
#endif

INCLUDE_ASM("wscript/wscriptman", gotoTask__11cWScriptManUi);
#ifdef SKIP_ASM
void cWScriptMan::gotoTask(unsigned int taskId)
{
    if (CurrentProcess) {
        CurrentProcess->gotoTask(taskId);
    }
}
#endif

INCLUDE_ASM("wscript/wscriptman", advanceToTask__11cWScriptManUi);
#ifdef SKIP_ASM
void cWScriptMan::advanceToTask(unsigned int taskId)
{
    if (CurrentProcess) {
        CurrentProcess->advanceToTask(taskId);
    }
}
#endif

INCLUDE_ASM("wscript/wscriptman", doProcessCmd__11cWScriptManUii);
#ifdef SKIP_ASM
// Starts, stops or ends the process with this ID (the current one for 0xFFFFFFFF).
void cWScriptMan::doProcessCmd(unsigned int processId, int cmd)
{
    cWScriptProcess* process = CurrentProcess;
    switch (cmd) {
    case 1:
        if (processId != 0xFFFFFFFF) {
            process = IdleList.findProcess(processId);
        }
        if (process) {
            startProcess(process);
        }
        break;
    case 0:
        if (processId != 0xFFFFFFFF) {
            process = ActiveList.findProcess(processId);
        }
        if (process) {
            stopProcess(process);
        }
        break;
    case 2:
        if (processId != 0xFFFFFFFF) {
            process = ActiveList.findProcess(processId);
        }
        if (process) {
            process->endTask();
        }
        break;
    case 0x12:
        if (processId != 0xFFFFFFFF) {
            process = ActiveList.findProcess(processId);
        }
        if (process) {
            process->end();
        }
        break;
    }
}
#endif

INCLUDE_ASM("wscript/wscriptman", doMissionCmd__11cWScriptManUiii);
#ifdef SKIP_ASM
// Runs a mission command. Commands 12 to 16 and 19 are queries that return their answer. Outside a mode-4
// race with one player only commands 15 and 19 work.
int cWScriptMan::doMissionCmd(unsigned int missionId, int cmd, int being)
{
    bool always = false;
    if (cmd == 0xF || cmd == 0x13) {
        always = true;
    }
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (!always) {
        if (race->getGameMode() != kGAMEMODE_FREERIDE || SSXApp->getGame()->getAI()->getNumPlayers() != 1) {
            return 0;
        }
    }

    int previous = Being;
    if (being != -1) {
        Being = being;
    }

    switch (cmd) {
    case 0:
    case 1:
    case 2:
    case 0x12:
        doProcessCmd(missionId, cmd);
        break;
    case 8:
    case 9:
    case 0xB:
        if (!SSXApp->getGame()->getReplay()->isPlayback()) {
            MissionMenuQueue.addEntry(missionId, cmd, Being);
        }
        break;
    }

    int result = 0;
    cWScriptMission* mission = getCurrentMission();
    cBEMissionInterface* missions = static_cast<cBEMissionInterface*>(cBE::getBE()->getInterface(kInt_Mission));
    switch (cmd) {
    case 0:
    case 1:
    case 2:
        break;
    case 3:
        if (missionId != 0xFFFFFFFF) {
            mission = ActiveList.findMission(missionId);
            if (!mission) {
                mission = IdleList.findMission(missionId);
            }
        }
        if (mission) {
            mission->missionRestart();
            cAudioInterface::bxAudio()->BigChallengeBegin(missionId);
        }
        break;
    case 4:
        if (missionId != 0xFFFFFFFF) {
            mission = ActiveList.findMission(missionId);
        }
        if (mission) {
            mission->processComplete();
        }
        break;
    case 5:
        if (missionId != 0xFFFFFFFF) {
            mission = ActiveList.findMission(missionId);
        }
        if (mission) {
            mission->missionFail();
            cAudioInterface::bxAudio()->BigChallengeFailed(false);
        }
        break;
    case 0x11:
        if (missionId != 0xFFFFFFFF) {
            mission = ActiveList.findMission(missionId);
            if (!mission) {
                mission = IdleList.findMission(missionId);
            }
        }
        if (mission) {
            mission->missionUpdateWorld();
        }
        break;
    case 0xD:
        if (missionId == 0xFFFFFFFF) {
            if (mission) {
                missionId = mission->getProcessId();
            }
        }
        if (missionId != 0xFFFFFFFF) {
            result = missions->isMissionLocked(missionId) != 0;
        }
        break;
    case 0xC:
        if (missionId == 0xFFFFFFFF) {
            if (mission) {
                missionId = mission->getProcessId();
            }
        }
        if (missionId != 0xFFFFFFFF) {
            result = missions->isMissionReady(missionId) != 0;
        }
        break;
    case 0x10:
        if (missionId == 0xFFFFFFFF) {
            if (mission) {
                missionId = mission->getProcessId();
            }
        }
        if (missionId != 0xFFFFFFFF && LocalMissionCmd != 1 && !isLocalMissionActive()) {
            if (missions->isMissionShowIcon(missionId)) {
                result = 1;
            }
        }
        break;
    case 0x13:
        if (missionId == 0xFFFFFFFF) {
            if (mission) {
                missionId = mission->getProcessId();
            }
        }
        if (missionId != 0xFFFFFFFF) {
            result = missions->getNextMissionID(missionId) == 0xFFFFFFFF;
        }
        break;
    case 0xE:
        if (missionId == 0xFFFFFFFF) {
            if (mission) {
                missionId = mission->getProcessId();
            }
        }
        if (missionId != 0xFFFFFFFF) {
            result = missions->isMissionAvailable(missionId) != 0;
        }
        break;
    case 0xF:
        if (missionId == 0xFFFFFFFF) {
            if (mission) {
                missionId = mission->getProcessId();
            }
        }
        if (missionId != 0xFFFFFFFF) {
            result = missions->isMissionCompleted(missionId) != 0;
        }
        break;
    }
    Being = previous;
    return result;
}
#endif

INCLUDE_ASM("wscript/wscriptman", runScriptCode__11cWScriptManP15cWScriptProcessPCc);
#ifdef SKIP_ASM
// Runs the code on the process's local table (a temporary table without one).
void cWScriptMan::runScriptCode(cWScriptProcess* process, const char* code)
{
    cWScriptProcess* previous = CurrentProcess;
    CurrentProcess = process;
    tInstanceRecord* instance = Inst;
    luno::cLunoFunc func(code, 0);
    luno::cLunoVar result;
    luno::cLunoVM vm;
    luno::cLunoTable* table = CurrentProcess->getLocalTable();
    if (table) {
        vm.run(func, *table, result);
    } else {
        table = new ("SetupLocalTable", 0x20000000, 0) luno::cLunoTable(8);
        vm.run(func, *table, result);
        delete table;
    }
    CurrentProcess = previous;
    Inst = instance;
}
#endif

INCLUDE_ASM("wscript/wscriptman", runScriptCode__11cWScriptManP12cWScriptTaskPCc);
#ifdef SKIP_ASM
// Runs the code on the task's local table (a temporary table without one).
void cWScriptMan::runScriptCode(cWScriptTask* task, const char* code)
{
    cWScriptTask* previous = CurrentTask;
    CurrentTask = task;
    tInstanceRecord* instance = Inst;
    luno::cLunoFunc func(code, 0);
    luno::cLunoVar result;
    luno::cLunoVM vm;
    luno::cLunoTable* table = CurrentTask->Process->getLocalTable();
    if (table) {
        vm.run(func, *table, result);
    } else {
        table = new ("SetupLocalTable", 0x20000000, 0) luno::cLunoTable(8);
        vm.run(func, *table, result);
        delete table;
    }
    CurrentTask = previous;
    Inst = instance;
}
#endif

INCLUDE_ASM("wscript/wscriptman", getCurrentMission__11cWScriptMan);
#ifdef SKIP_ASM
cWScriptMission* cWScriptMan::getCurrentMission()
{
    if (CurrentProcess && CurrentProcess->isMission()) {
        return static_cast<cWScriptMission*>(CurrentProcess);
    }
    return 0;
}
#endif

INCLUDE_ASM("wscript/wscriptman", getCurrentTrick__C11cWScriptManii);
#ifdef SKIP_ASM
// A field of the current trick's definition, by index (0 without a trick; the first argument is unused).
int cWScriptMan::getCurrentTrick(int, int field) const
{
    if (TrickDef) {
        switch (field) {
        case 0:
            return TrickDef->rail;
        case 1:
            return TrickDef->railSpin;
        case 2:
            return TrickDef->takeoff;
        case 3:
            return TrickDef->orient;
        case 4:
            return TrickDef->spin;
        case 5:
            return TrickDef->reps;
        case 6:
            return TrickDef->flip;
        case 7:
            return TrickDef->special;
        case 8:
            return TrickDef->postSpin;
        case 9:
            return TrickDef->uberGrind;
        case 10:
            return TrickDef->grab;
        case 11:
            return TrickDef->toLate;
        case 13:
            return TrickDef->handplant;
        case 14:
            return TrickDef->land;
        case 15:
            return TrickDef->press;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("wscript/wscriptman", __12cProcessList);
#ifdef SKIP_ASM
cProcessList::cProcessList()
{
    List = 0;
}
#endif

INCLUDE_ASM("wscript/wscriptman", _$_12cProcessList);
#ifdef SKIP_ASM
cProcessList::~cProcessList()
{
    cWScriptProcess* next = List;
    while (next) {
        cWScriptProcess* process = next;
        next = next->getNext();
        delete process;
    }
}
#endif

INCLUDE_ASM("wscript/wscriptman", unloadSection__12cProcessListUi);
#ifdef SKIP_ASM
// Deletes the section's processes at the head of the list, then the run of them after the new head (retail
// stops at the first other process and doesn't relink the list).
void cProcessList::unloadSection(unsigned int sectionId)
{
    if (List == 0) {
        return;
    }
    cWScriptProcess* next;
    while (next = List->getNext(), List->SectionId == sectionId) {
        delete List;
        List = next;
        if (List == 0) {
            return;
        }
    }
    if (List) {
        next = List->getNext();
        while (next) {
            cWScriptProcess* process = next;
            next = process->getNext();
            if (process->SectionId != sectionId) {
                break;
            }
            delete process;
        }
    }
}
#endif

INCLUDE_ASM("wscript/wscriptman", deleteAll__12cProcessList);
#ifdef SKIP_ASM
void cProcessList::deleteAll()
{
    cWScriptProcess* process;
    while ((process = removeHead()) != 0) {
        delete process;
    }
}
#endif

INCLUDE_ASM("wscript/wscriptman", removeHead__12cProcessList);
#ifdef SKIP_ASM
cWScriptProcess* cProcessList::removeHead()
{
    cWScriptProcess* head = List;
    if (head) {
        List = head->getNext();
    }
    return head;
}
#endif

INCLUDE_ASM("wscript/wscriptman", getCount__C12cProcessList);
#ifdef SKIP_ASM
int cProcessList::getCount() const
{
    int count = 0;
    for (cWScriptProcess* process = List; process; process = process->getNext()) {
        count++;
    }
    return count;
}
#endif

INCLUDE_ASM("wscript/wscriptman", addProcess__12cProcessListP15cWScriptProcess);
#ifdef SKIP_ASM
// Adds a process at the front of the list.
void cProcessList::addProcess(cWScriptProcess* process)
{
    process->setNext(List);
    List = process;
}
#endif

INCLUDE_ASM("wscript/wscriptman", appendProcess__12cProcessListP15cWScriptProcess);
#ifdef SKIP_ASM
// Adds a process at the end of the list.
void cProcessList::appendProcess(cWScriptProcess* process)
{
    process->setNext(0);

    cWScriptProcess* last = List;
    if (last) {
        while (last->getNext()) {
            last = last->getNext();
        }
        last->setNext(process);
    } else {
        List = process;
    }
}
#endif

INCLUDE_ASM("wscript/wscriptman", addProcess__12cProcessListP15cWScriptMission);
#ifdef SKIP_ASM
void cProcessList::addProcess(cWScriptMission* mission)
{
    mission->setNext(List);
    List = mission;
}
#endif

INCLUDE_ASM("wscript/wscriptman", removeProcess__12cProcessListP15cWScriptProcess);
#ifdef SKIP_ASM
// Unlinks a process. Returns false if it was not in the list.
bool cProcessList::removeProcess(cWScriptProcess* process)
{
    if (process == List) {
        List = process->getNext();
        return true;
    }

    cWScriptProcess* next = List;
    while (next) {
        cWScriptProcess* prev = next;
        next = next->getNext();
        if (next == process) {
            prev->setNext(next->getNext());
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("wscript/wscriptman", findProcess__C12cProcessListUi);
#ifdef SKIP_ASM
cWScriptProcess* cProcessList::findProcess(unsigned int processId) const
{
    for (cWScriptProcess* process = List; process; process = process->getNext()) {
        if (process->getProcessId() == processId) {
            return process;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("wscript/wscriptman", findProcess__C12cProcessListPCc);
#ifdef SKIP_ASM
cWScriptProcess* cProcessList::findProcess(const char* name) const
{
    return findProcess(GetHashValue32(name));
}
#endif

INCLUDE_ASM("wscript/wscriptman", findMission__C12cProcessListUi);
#ifdef SKIP_ASM
cWScriptMission* cProcessList::findMission(unsigned int processId) const
{
    cWScriptMission* mission = 0;

    if (processId != 0xFFFFFFFF) {
        cWScriptProcess* process = findProcess(processId);
        if (process && process->isMission()) {
            mission = (cWScriptMission*)process;
        }
    }
    return mission;
}
#endif

INCLUDE_ASM("wscript/wscriptman", findMission__C12cProcessListPCc);
#ifdef SKIP_ASM
cWScriptMission* cProcessList::findMission(const char* name) const
{
    return findMission(GetHashValue32(name));
}
#endif

INCLUDE_ASM("wscript/wscriptman", findProcess__C12cProcessListP15cWScriptProcess);
#ifdef SKIP_ASM
// Returns whether the process is in this list.
bool cProcessList::findProcess(cWScriptProcess* process) const
{
    for (cWScriptProcess* p = List; p; p = p->getNext()) {
        if (p == process) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("wscript/wscriptman", findMission__11cWScriptManUi);
#ifdef SKIP_ASM
cWScriptMission* cWScriptMan::findMission(unsigned int processId)
{
    cWScriptMission* mission;
    if ((mission = ActiveList.findMission(processId)) != 0) {
        return mission;
    }
    if ((mission = IdleList.findMission(processId)) != 0) {
        return mission;
    }
    return AddList.findMission(processId);
}
#endif

INCLUDE_ASM("wscript/wscriptman", render__11cWScriptMan);
#ifdef SKIP_ASM
void cWScriptMan::render()
{
}
#endif

INCLUDE_ASM("wscript/wscriptman", updateMissionPoints__11cWScriptManii);
#ifdef SKIP_ASM
void cWScriptMan::updateMissionPoints(int points, int goal)
{
    MissionPointsEnable = true;
    MissionPoints = points;
    MissionPointsGoal = goal;
}
#endif

INCLUDE_ASM("wscript/wscriptman", updateMissionCount__11cWScriptManii);
#ifdef SKIP_ASM
void cWScriptMan::updateMissionCount(int count, int max)
{
    MissionCountEnable = true;
    MissionCount = count;
    MissionCountMax = max;
}
#endif

INCLUDE_ASM("wscript/wscriptman", updateMissionTicks__11cWScriptManii);
#ifdef SKIP_ASM
void cWScriptMan::updateMissionTicks(int ticks, int direction)
{
    MissionTicksEnable = true;
    MissionTicks = ticks;
    MissionTicksDir = direction;
}
#endif

INCLUDE_ASM("wscript/wscriptman", updateMissionHeight__11cWScriptManiP15tInstanceRecord);
#ifdef SKIP_ASM
void cWScriptMan::updateMissionHeight(int height, tInstanceRecord* instance)
{
    MissionHeightEnable = true;
    MissionHeightBeing = height;
    MissionHeightInstId = instance->m_RID;
}
#endif

INCLUDE_ASM("wscript/wscriptman", updateMissionTrick__11cWScriptManRC13tTrickNameDef);
#ifdef SKIP_ASM
void cWScriptMan::updateMissionTrick(const tTrickNameDef& trick)
{
    MissionTrickEnable = true;
    MissionTrick = trick;
}
#endif

INCLUDE_ASM("wscript/wscriptman", startLocalMission__11cWScriptMan);
#ifdef SKIP_ASM
void cWScriptMan::startLocalMission()
{
    SSXApp->getGame()->getPlaybackMan()->stop();
    SSXApp->getGame()->getReplay()->reset();
    LocalMissionCmd = 1;
    LocalMissionCmdId = LocalMissionId;
}
#endif

INCLUDE_ASM("wscript/wscriptman", previewLocalMission__11cWScriptMan);
#ifdef SKIP_ASM
// Starts the current local mission's playback, if there is one for it.
bool cWScriptMan::previewLocalMission()
{
    SSXApp->getGame()->getPlaybackMan()->stop();
    SSXApp->getGame()->getReplay()->reset();
    if (SSXApp->getGame()->getPlaybackMan()->setupPreview(LocalMissionId)) {
        LocalMissionCmd = 5;
        LocalMissionCmdId = LocalMissionId;
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("wscript/wscriptman", cancelPreviewLocalMission__11cWScriptMan);
#ifdef SKIP_ASM
void cWScriptMan::cancelPreviewLocalMission()
{
    SSXApp->getGame()->getPlaybackMan()->stop();
    SSXApp->getGame()->getPlaybackMan()->reset();
    LocalMissionCmd = 6;
    LocalMissionCmdId = LocalMissionId;
}
#endif

INCLUDE_ASM("wscript/wscriptman", cancelLocalMission__11cWScriptMan);
#ifdef SKIP_ASM
void cWScriptMan::cancelLocalMission()
{
    SSXApp->getGame()->getPlaybackMan()->stop();
    SSXApp->getGame()->getPlaybackMan()->reset();
    SSXApp->getGame()->getReplay()->reset();
    SSXApp->getGame()->getReplay()->startRace();
    SSXApp->getGame()->getAI()->getRider(Being)->resetForMission();
    LocalMissionCmd = 3;
    LocalMissionCmdId = LocalMissionId;
    LocalMissionId = 0xFFFFFFFF;
}
#endif

INCLUDE_ASM("wscript/wscriptman", restartLocalMission__11cWScriptMan);
#ifdef SKIP_ASM
void cWScriptMan::restartLocalMission()
{
    SSXApp->getGame()->getPlaybackMan()->stop();
    SSXApp->getGame()->getReplay()->reset();
    SSXApp->getGame()->getReplay()->startRace();
    LocalMissionCmd = 2;
    LocalMissionCmdId = LocalMissionId;
}
#endif

INCLUDE_ASM("wscript/wscriptman", quitLocalMission__11cWScriptMan);
#ifdef SKIP_ASM
void cWScriptMan::quitLocalMission()
{
    SSXApp->getGame()->getPlaybackMan()->stop();
    SSXApp->getGame()->getPlaybackMan()->reset();
    SSXApp->getGame()->getReplay()->reset();
    SSXApp->getGame()->getReplay()->startRace();
    SSXApp->getGame()->getAI()->getRider(Being)->resetForMission();
    LocalMissionCmd = 4;
    LocalMissionCmdId = LocalMissionId;
    LocalMissionId = 0xFFFFFFFF;
}
#endif

INCLUDE_ASM("wscript/wscriptman", failActiveLocalMission__11cWScriptMan);
#ifdef SKIP_ASM
void cWScriptMan::failActiveLocalMission()
{
    if (LocalMissionId != 0xFFFFFFFF) {
        cWScriptMission* mission = ActiveList.findMission(LocalMissionId);
        if (mission) {
            mission->end();
        }
        LocalMissionCmd = 0;
        LocalMissionCmdId = 0xFFFFFFFF;
        LocalMissionId = 0xFFFFFFFF;
    }
    cWScriptProcess* process;
    while ((process = ActiveList.removeHead()) != 0) {
        process->State = 0;
        IdleList.addProcess(process);
    }
    MissionMenuQueue.empty();
}
#endif

INCLUDE_ASM("wscript/wscriptman", isProcessActive__C11cWScriptManP15cWScriptProcess);
#ifdef SKIP_ASM
bool cWScriptMan::isProcessActive(cWScriptProcess* process) const
{
    return ActiveList.findProcess(process->getProcessId()) != 0;
}
#endif

INCLUDE_ASM("wscript/wscriptman", isLocalMissionActive__C11cWScriptMan);
#ifdef SKIP_ASM
bool cWScriptMan::isLocalMissionActive() const
{
    int count = 0;
    for (cWScriptProcess* process = ActiveList.getHead(); process; process = process->getNext()) {
        if (process->isMission() && static_cast<cWScriptMission*>(process)->isScopeLocal()) {
            count++;
        }
    }
    return count != 0;
}
#endif

INCLUDE_ASM("wscript/wscriptman", collectPool__11cWScriptManUii);
#ifdef SKIP_ASM
void cWScriptMan::collectPool(unsigned int poolId, int size)
{
    cCollectPool* pool = CollectPools;
    for (int i = 0; i < 1; i++, pool++) {
        if (pool->PoolId == poolId) {
            return;
        }
        if (pool->PoolId == 0xFFFFFFFF) {
            pool->init();
            pool->PoolId = poolId;
            pool->Size = size;
            return;
        }
    }
}
#endif

INCLUDE_ASM("wscript/wscriptman", collect__11cWScriptManiUiG11tResourceID);
#ifdef SKIP_ASM
// Takes the instance out of the pool and awards the rider the cash a collectible is worth at this peak.
void cWScriptMan::collect(int riderIndex, unsigned int poolId, tResourceID instId)
{
    for (int i = 0; i < 1; i++) {
        cCollectPool& pool = CollectPools[i];
        if (pool.PoolId == poolId) {
            pool.collect(instId);
            cAudioInterface::bxAudio()->PlayIconSound(keIcon_Collectable, 0, 1.0f);
            cBENewRaceInterface* race =
                static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
            cBEEconInterface* econ = static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy));
            eBEPeakID peak = race->getLocationPeak();
            int cash = econ->getCollectableCash(peak);
            SSXApp->getGame()->getAI()->getRider(riderIndex)->flagEventAddCollectible(peak, cash);
            return;
        }
    }
}
#endif

INCLUDE_ASM("wscript/wscriptman", collectCount__11cWScriptManUi);
#ifdef SKIP_ASM
int cWScriptMan::collectCount(unsigned int poolId)
{
    cCollectPool* pool = CollectPools;
    for (int i = 0; i < 1; i++, pool++) {
        if (pool->PoolId == poolId) {
            return pool->collectCount();
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("wscript/wscriptman", collectInst__11cWScriptManUiP11tResourceIDi);
#ifdef SKIP_ASM
void cWScriptMan::collectInst(unsigned int poolId, tResourceID* instIds, int count)
{
    cCollectPool* pool = CollectPools;
    for (int i = 0; i < 1; i++, pool++) {
        if (pool->PoolId == poolId) {
            pool->collectInst(instIds, count);
            return;
        }
    }
}
#endif

INCLUDE_ASM("wscript/wscriptman", writeToReplayFrame__11cWScriptManP15cReplayFramePtr);
#ifdef SKIP_ASM
void cWScriptMan::writeToReplayFrame(cReplayFramePtr* frame)
{
    frame->write(reinterpret_cast<const char*>(this), 0x28C);
    for (int i = 0; i < 1; i++) {
        CollectPools[i].writeToReplayFrame(frame);
    }
    writeReplayProcessList(ActiveList, frame);
    writeReplayProcessList(AddList, frame);
    int numTables = 0;
    for (int i = 0; i < 50; i++) {
        if (GlobalTables[i]) {
            numTables++;
        }
    }
    frame->write(reinterpret_cast<const char*>(&numTables), sizeof(numTables));
    for (int table = 0; table < 50; table++) {
        if (GlobalTables[table]) {
            frame->write(reinterpret_cast<const char*>(&table), sizeof(table));
            const char* base = reinterpret_cast<const char*>(World->getWScriptCache()->getScriptBase(table));
            GlobalTables[table]->writeToReplayFrame(frame, base);
        }
    }
}
#endif

INCLUDE_ASM("wscript/wscriptman", writeReplayProcessList__11cWScriptManRC12cProcessListP15cReplayFramePtr);
#ifdef SKIP_ASM
// Writes the number of processes, then each one ID and saved state.
void cWScriptMan::writeReplayProcessList(const cProcessList& list, cReplayFramePtr* frame)
{
    int count = list.getCount();
    frame->write(reinterpret_cast<const char*>(&count), sizeof(count));
    for (cWScriptProcess* process = list.getHead(); process != 0; process = process->getNext()) {
        unsigned int processId = process->getProcessId();
        frame->write(reinterpret_cast<const char*>(&processId), sizeof(processId));
        process->writeToReplayFrame(frame);
    }
}
#endif

INCLUDE_ASM("wscript/wscriptman", readFromReplayFrame__11cWScriptManP15cReplayFramePtr);
#ifdef SKIP_ASM
// Restores the script state from a replay frame: the saved block, the collect pools, the running processes
// (all are first returned to the idle list) and the global tables.
void cWScriptMan::readFromReplayFrame(cReplayFramePtr* frame)
{
    frame->read(reinterpret_cast<char*>(this), 0x28C);
    for (int i = 0; i < 1; i++) {
        CollectPools[i].readFromReplayFrame(frame);
    }
    cWScriptProcess* process;
    while ((process = ActiveList.removeHead()) != 0) {
        process->State = 0;
        IdleList.addProcess(process);
    }
    while ((process = AddList.removeHead()) != 0) {
        process->State = 0;
        IdleList.addProcess(process);
    }
    readReplayProcessList(ActiveList, frame);
    readReplayProcessList(AddList, frame);
    for (int i = 0; i < 50; i++) {
        if (GlobalTables[i]) {
            GlobalTables[i]->emptyTable();
        }
    }
    int numTables;
    frame->read(reinterpret_cast<char*>(&numTables), sizeof(numTables));
    for (int i = 0; i < numTables; i++) {
        int table;
        frame->read(reinterpret_cast<char*>(&table), sizeof(table));
        const char* base = reinterpret_cast<const char*>(World->getWScriptCache()->getScriptBase(table));
        GlobalTables[table]->readFromReplayFrame(frame, base);
    }
    Inst = 0;
    CollideInfo = 0;
    IntersectInfo = 0;
    CurrentProcess = 0;
    CurrentTask = 0;
}
#endif

INCLUDE_ASM("wscript/wscriptman", readReplayProcessList__11cWScriptManR12cProcessListP15cReplayFramePtr);
#ifdef SKIP_ASM
// Moves each saved process from the idle list into list, reading its state.
void cWScriptMan::readReplayProcessList(cProcessList& list, cReplayFramePtr* frame)
{
    int count;
    frame->read(reinterpret_cast<char*>(&count), sizeof(count));
    for (int i = 0; i < count; i++) {
        unsigned int processId;
        frame->read(reinterpret_cast<char*>(&processId), sizeof(processId));
        cWScriptProcess* process = IdleList.findProcess(processId);
        IdleList.removeProcess(process);
        process->readFromReplayFrame(frame);
        list.appendProcess(process);
    }
}
#endif

INCLUDE_ASM("wscript/wscriptman", checkGate__11cWScriptManG11tResourceIDN21);
#ifdef SKIP_ASM
// How the current being stands to the gate instance gate between from and to (either may be invalid):
// 1 while it is intersecting, 0 while it is near enough to the gate, otherwise -1.
int cWScriptMan::checkGate(tResourceID from, tResourceID gate, tResourceID to)
{
    tInstanceRecord* gateInstance = 0;
    tInstanceRecord* fromInstance = 0;
    tInstanceRecord* toInstance = 0;
    if (from != tResourceID::Invalid()) {
        fromInstance = cWorld::getTheWorld()->getInstanceResource(from);
    }
    if (gate != tResourceID::Invalid()) {
        gateInstance = cWorld::getTheWorld()->getInstanceResource(gate);
    }
    if (to != tResourceID::Invalid()) {
        toInstance = cWorld::getTheWorld()->getInstanceResource(to);
    }

    cRider* being = SSXApp->getGame()->getAI()->getRider(Being);
    if (being->isIntersecting(gateInstance)) {
        return 1;
    }
    const t4Vector& position = being->getPosition();

    float distance;
    float limit;
    if (fromInstance) {
        distance = ~(position - fromInstance->m_fmTransform.getOffset());
        limit = ~(gateInstance->m_fmTransform.getOffset() - fromInstance->m_fmTransform.getOffset()) * 1.1f;
    } else {
        distance = ~(position - gateInstance->m_fmTransform.getOffset());
        limit = ~(toInstance->m_fmTransform.getOffset() - gateInstance->m_fmTransform.getOffset()) * 1.5f;
    }
    if (distance <= limit) {
        return 0;
    }

    if (toInstance) {
        distance = ~(position - gateInstance->m_fmTransform.getOffset());
        limit = ~(toInstance->m_fmTransform.getOffset() - gateInstance->m_fmTransform.getOffset()) * 1.1f;
    } else {
        distance = ~(position - gateInstance->m_fmTransform.getOffset());
        limit = ~(gateInstance->m_fmTransform.getOffset() - fromInstance->m_fmTransform.getOffset()) * 1.5f;
    }
    if (distance <= limit) {
        return 0;
    }
    return -1;
}
#endif

INCLUDE_ASM("wscript/wscriptman", init__12cCollectPool);
#ifdef SKIP_ASM
void cCollectPool::init()
{
    PoolId = 0xFFFFFFFF;
    Size = 0;
    NumInstIds = 0;
    unsigned int invalid = 0xFFFFFFFF;
    for (int i = 63; i >= 0; i--)
    {
        InstIds[i].m_ID = invalid;
    }
}
#endif

INCLUDE_ASM("wscript/wscriptman", collect__12cCollectPoolG11tResourceID);
#ifdef SKIP_ASM
void cCollectPool::collect(tResourceID instId)
{
    for (int i = 0; i < NumInstIds; i++) {
        if (InstIds[i] == instId) {
            cBEMissionInterface* mission = static_cast<cBEMissionInterface*>(cBE::getBE()->getInterface(kInt_Mission));
            mission->setBit(0, i, PoolId);
            return;
        }
    }
}
#endif

INCLUDE_ASM("wscript/wscriptman", collectCount__12cCollectPool);
#ifdef SKIP_ASM
int cCollectPool::collectCount()
{
    cBEMissionInterface* mission = static_cast<cBEMissionInterface*>(cBE::getBE()->getInterface(kInt_Mission));
    return mission->getCurrentCollectByType(0, PoolId);
}
#endif

INCLUDE_ASM("wscript/wscriptman", collectInst__12cCollectPoolP11tResourceIDi);
#ifdef SKIP_ASM
// Adds the instances (skipping -1 IDs) to the pool. Ones already collected (or every one, on a game path) are taken
// out of the world: the active node is deleted and replaced with a cDeadNode. The count isn't checked against 64.
void cCollectPool::collectInst(tResourceID* instIds, int count)
{
    cBEMissionInterface* mission = static_cast<cBEMissionInterface*>(cBE::getBE()->getInterface(kInt_Mission));
    if (count <= 0) {
        return;
    }
    for (int n = count; n != 0; n--, instIds++) {
        if (*instIds == tResourceID::Invalid()) {
            continue;
        }
        InstIds[NumInstIds] = *instIds;
        cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        if (race->getGamePath() == kGAMEPATH_WORLDCIRCUIT) {
            if (mission->isBitSet(0, NumInstIds, PoolId)) {
                tInstanceRecord* instance = cWorld::getTheWorld()->getInstanceResource(*instIds);
                if (instance->m_pActiveNode) {
                    delete instance->m_pActiveNode;
                }
                new ("DeadNode", 0x20000000, 0) cDeadNode(instance);
            }
        } else {
            tInstanceRecord* instance = cWorld::getTheWorld()->getInstanceResource(*instIds);
            if (instance->m_pActiveNode) {
                delete instance->m_pActiveNode;
            }
            new ("DeadNode", 0x20000000, 0) cDeadNode(instance);
        }
        NumInstIds++;
    }
}
#endif

INCLUDE_ASM("wscript/wscriptman", writeToReplayFrame__12cCollectPoolP15cReplayFramePtr);
#ifdef SKIP_ASM
void cCollectPool::writeToReplayFrame(cReplayFramePtr* frame)
{
    frame->write(reinterpret_cast<const char*>(this), sizeof(cCollectPool));
}
#endif

INCLUDE_ASM("wscript/wscriptman", readFromReplayFrame__12cCollectPoolP15cReplayFramePtr);
#ifdef SKIP_ASM
void cCollectPool::readFromReplayFrame(cReplayFramePtr* frame)
{
    frame->read(reinterpret_cast<char*>(this), sizeof(cCollectPool));
}
#endif

INCLUDE_ASM("wscript/wscriptman", __17tMissionMenuQueue);
#ifdef SKIP_ASM
tMissionMenuQueue::tMissionMenuQueue()
{
    init();
}
#endif

INCLUDE_ASM("wscript/wscriptman", init__17tMissionMenuQueue);
#ifdef SKIP_ASM
void tMissionMenuQueue::init()
{
    Current = 0;
    Next = 0;
    MEM_fill(Queue, 0, sizeof(Queue));
}
#endif

INCLUDE_ASM("wscript/wscriptman", empty__17tMissionMenuQueue);
#ifdef SKIP_ASM
void tMissionMenuQueue::empty()
{
    Current = 0;
    Next = 0;
    MEM_fill(Queue, 0, sizeof(Queue));
}
#endif

INCLUDE_ASM("wscript/wscriptman", addEntry__17tMissionMenuQueueUiii);
#ifdef SKIP_ASM
void tMissionMenuQueue::addEntry(unsigned int missionId, int cmd, int being)
{
    Queue[Next].MissionId = missionId;
    Queue[Next].Cmd = cmd;
    Queue[Next].Being = being;
    Next = (Next + 1) % 16;
}
#endif

INCLUDE_ASM("wscript/wscriptman", getNextEntry__17tMissionMenuQueue);
#ifdef SKIP_ASM
tMissionMenuQueueEntry* tMissionMenuQueue::getNextEntry()
{
    if (Current == Next) {
        return 0;
    }
    tMissionMenuQueueEntry* entry = &Queue[Current];
    Current = (Current + 1) % 16;
    return entry;
}
#endif

INCLUDE_ASM("wscript/wscriptman", getEntry__17tMissionMenuQueue);
#ifdef SKIP_ASM
tMissionMenuQueueEntry* tMissionMenuQueue::getEntry()
{
    if (Current == Next) {
        return 0;
    }
    return &Queue[Current];
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
cWScriptMan* cWScriptMan::TheWScriptMan = 0;
#endif
