#include "common.h"
#include "bx/hashname.h"
#include "wscript/wscriptman.h"
#include "wscript/wscriptmission.h"
#include "world/world.h"
#include "world/wscriptcache.h"
#include "luno/lunotable.h"
#include "realmem.h"

INCLUDE_ASM("wscript/wscriptman", __11cWScriptMan);

INCLUDE_ASM("wscript/wscriptman", _$_11cWScriptMan);

INCLUDE_ASM("wscript/wscriptman", init__11cWScriptMan);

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

INCLUDE_ASM("wscript/wscriptman", func_00308B58);

INCLUDE_ASM("wscript/wscriptman", func_00308B78);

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

INCLUDE_ASM("wscript/wscriptman", func_00308DB8);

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

INCLUDE_ASM("wscript/wscriptman", func_00309118);

INCLUDE_ASM("wscript/wscriptman", func_00309270);

INCLUDE_ASM("wscript/wscriptman", addProcess__11cWScriptManUiPC19tWScriptProcessDatab);

INCLUDE_ASM("wscript/wscriptman", cWScriptMan_addProcess1);

INCLUDE_ASM("wscript/wscriptman", func_00309618);

INCLUDE_ASM("wscript/wscriptman", func_003096F0);

INCLUDE_ASM("wscript/wscriptman", func_00309750);

INCLUDE_ASM("wscript/wscriptman", func_00309798);

INCLUDE_ASM("wscript/wscriptman", func_003097E0);

INCLUDE_ASM("wscript/wscriptman", func_00309848);

INCLUDE_ASM("wscript/wscriptman", func_003098B0);

INCLUDE_ASM("wscript/wscriptman", func_00309918);

INCLUDE_ASM("wscript/wscriptman", func_00309990);

INCLUDE_ASM("wscript/wscriptman", func_003099F8);

INCLUDE_ASM("wscript/wscriptman", func_00309A60);

INCLUDE_ASM("wscript/wscriptman", func_00309AA0);

INCLUDE_ASM("wscript/wscriptman", func_00309B00);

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

INCLUDE_ASM("wscript/wscriptman", func_00309BA8);

INCLUDE_ASM("wscript/wscriptman", func_00309C88);

INCLUDE_ASM("wscript/wscriptman", func_00309D20);

INCLUDE_ASM("wscript/wscriptman", isFunc__C11cWScriptManUiUi);

INCLUDE_ASM("wscript/wscriptman", runFunc__11cWScriptManUiUi);

INCLUDE_ASM("wscript/wscriptman", runGlobalScripts__11cWScriptMan);

INCLUDE_ASM("wscript/wscriptman", func_0030A060);

INCLUDE_ASM("wscript/wscriptman", func_0030A270);

INCLUDE_ASM("wscript/wscriptman", func_0030A298);

INCLUDE_ASM("wscript/wscriptman", func_0030A2E8);

INCLUDE_ASM("wscript/wscriptman", func_0030A310);

INCLUDE_ASM("wscript/wscriptman", func_0030A3A0);

INCLUDE_ASM("wscript/wscriptman", func_0030A460);

INCLUDE_ASM("wscript/wscriptman", func_0030A548);

INCLUDE_ASM("wscript/wscriptman", func_0030A598);

INCLUDE_ASM("wscript/wscriptman", func_0030A5C0);

INCLUDE_ASM("wscript/wscriptman", func_0030A610);

INCLUDE_ASM("wscript/wscriptman", func_0030A660);

INCLUDE_ASM("wscript/wscriptman", func_0030A688);

INCLUDE_ASM("wscript/wscriptman", func_0030A6D8);

INCLUDE_ASM("wscript/wscriptman", func_0030A700);

INCLUDE_ASM("wscript/wscriptman", func_0030A728);

INCLUDE_ASM("wscript/wscriptman", func_0030A868);

INCLUDE_ASM("wscript/wscriptman", func_0030AC98);

INCLUDE_ASM("wscript/wscriptman", func_0030ADA8);

INCLUDE_ASM("wscript/wscriptman", func_0030AEB8);

INCLUDE_ASM("wscript/wscriptman", func_0030AF08);

INCLUDE_ASM("wscript/wscriptman", func_0030B058);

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

INCLUDE_ASM("wscript/wscriptman", func_0030B458);

INCLUDE_ASM("wscript/wscriptman", func_0030B4B8__Fv);

INCLUDE_ASM("wscript/wscriptman", func_0030B4C0);

INCLUDE_ASM("wscript/wscriptman", func_0030B4D8);

INCLUDE_ASM("wscript/wscriptman", func_0030B4F0);

INCLUDE_ASM("wscript/wscriptman", func_0030B508);

INCLUDE_ASM("wscript/wscriptman", func_0030B520);

INCLUDE_ASM("wscript/wscriptman", func_0030B540);

INCLUDE_ASM("wscript/wscriptman", func_0030B590);

INCLUDE_ASM("wscript/wscriptman", func_0030B608);

INCLUDE_ASM("wscript/wscriptman", func_0030B658);

INCLUDE_ASM("wscript/wscriptman", func_0030B6F8);

INCLUDE_ASM("wscript/wscriptman", func_0030B758);

INCLUDE_ASM("wscript/wscriptman", func_0030B7F8);

INCLUDE_ASM("wscript/wscriptman", func_0030B898);

INCLUDE_ASM("wscript/wscriptman", func_0030B8C0);

INCLUDE_ASM("wscript/wscriptman", func_0030B928);

INCLUDE_ASM("wscript/wscriptman", func_0030B9A0);

INCLUDE_ASM("wscript/wscriptman", func_0030BA80);

INCLUDE_ASM("wscript/wscriptman", func_0030BAC8);

INCLUDE_ASM("wscript/wscriptman", func_0030BB10);

INCLUDE_ASM("wscript/wscriptman", func_0030BC80);

INCLUDE_ASM("wscript/wscriptman", func_0030BD20);

INCLUDE_ASM("wscript/wscriptman", func_0030BEE8);

INCLUDE_ASM("wscript/wscriptman", func_0030BFC0);

INCLUDE_ASM("wscript/wscriptman", init__12cCollectPool);
#ifdef SKIP_ASM
void cCollectPool::init()
{
    PoolId = 0xFFFFFFFF;
    Size = 0;
    NumInstIds = 0;
    for (int i = 63; i >= 0; i--)
    {
        InstIds[i] = tResourceID::Invalid();
    }
}
#endif

INCLUDE_ASM("wscript/wscriptman", func_0030C3E0);

INCLUDE_ASM("wscript/wscriptman", func_0030C468);

INCLUDE_ASM("wscript/wscriptman", func_0030C4A8);

INCLUDE_ASM("wscript/wscriptman", func_0030C6C8);

INCLUDE_ASM("wscript/wscriptman", func_0030C700);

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

INCLUDE_ASM("wscript/wscriptman", func_0030C790);

INCLUDE_ASM("wscript/wscriptman", func_0030C7C0);

