#include "common.h"
#include "bx/memman.h"
#include "realmem.h"
#include "wscript/wscriptman.h"
#include "luno/lunotable.h"
#include "wscript/wscripttask.h"
#include "wscript/wscriptprocess.h"
#include "replay/frameptr.h"
#include "world/world.h"
#include "world/wscriptcache.h"

INCLUDE_ASM("wscript/wscriptprocess", __15cWScriptProcessP11cWScriptManUiPC19tWScriptProcessData);
#ifdef SKIP_ASM
cWScriptProcess::cWScriptProcess(cWScriptMan* manager, unsigned int sectionId, const tWScriptProcessData* data)
{
    MEM_fill(ProcessScriptCode, 0, sizeof(ProcessScriptCode));
    SectionId = sectionId;
    Manager = manager;
    ProcessId = data->ProcessId;
    Local = 0;
    for (int i = 0; i < 3; i++) {
        ProcessScriptCode[i] = Manager->getScriptCode(data->ProcessScriptId[i]);
    }
    for (int j = 0; j < 10; j++) {
        EventScriptCode[j] = Manager->getScriptCode(data->EventScriptId[j]);
    }
    NumTasks = data->NumTasks;
    // Retail keeps &Tasks in a register from before the event loop; assigning through a reference gives that.
    cWScriptTask*& tasks = Tasks;
    tasks = new ("WScriptTasks", 0x20000000, 0) cWScriptTask[NumTasks];
    tWScriptTaskData* taskData = data->Unknown08;
    for (int k = 0; k < NumTasks; k++) {
        Tasks[k].initTask(this, taskData++);
    }
    State = 0;
    RunningTask = NumTasks;
    Next = 0;
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", _$_15cWScriptProcess);
#ifdef SKIP_ASM
cWScriptProcess::~cWScriptProcess()
{
    delete[] Tasks;
    delete Local;
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", update__15cWScriptProcess);
#ifdef SKIP_ASM
void cWScriptProcess::update()
{
    switch (State) {
    case 0:
        break;
    case 1:
        State = 2;
    case 2:
        if (State == 2) {
            if (RunningTask < NumTasks) {
                Tasks[RunningTask].update();
            }
            if (State == 2) {
                processUpdate();
            }
        }
        break;
    }
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", dispatchProcessEvent__15cWScriptProcessRC13tWScriptEvent);
#ifdef SKIP_ASM
// The low half of the event ID picks the handler. Trick events expose the trick to the scripts meanwhile.
void cWScriptProcess::dispatchProcessEvent(const tWScriptEvent& event)
{
    switch (event.EventId & 0xFFFF) {
    case 0:
        eventOnCollide();
        break;
    case 1:
        eventOnJump();
        break;
    case 2:
        eventOnLand();
        break;
    case 3:
        Manager->TrickDef = &event.Trick;
        eventOnTrick();
        Manager->TrickDef = 0;
        break;
    case 4:
        eventOnWipeout();
        break;
    case 5:
        eventOnReset();
        break;
    case 6:
        eventOnCollect();
        break;
    case 7:
        eventOnEvent1();
        break;
    case 8:
        eventOnEvent2();
        break;
    case 9:
        eventOnEvent3();
        break;
    }
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", getRunningTaskId__C15cWScriptProcess);
#ifdef SKIP_ASM
unsigned int cWScriptProcess::getRunningTaskId() const
{
    if (RunningTask < NumTasks) {
        return Tasks[RunningTask].getTaskId();
    }
    return 0xFFFFFFFF;
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", dispatchTaskEvent__15cWScriptProcessRC13tWScriptEvent);
#ifdef SKIP_ASM
void cWScriptProcess::dispatchTaskEvent(const tWScriptEvent& event)
{
    if (RunningTask < NumTasks) {
        Tasks[RunningTask].dispatchTaskEvent(event);
    }
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", eventOnCollide__15cWScriptProcess);
#ifdef SKIP_ASM
void cWScriptProcess::eventOnCollide()
{
    if (EventScriptCode[0]) {
        Manager->runScriptCode(this, EventScriptCode[0]);
    }
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", eventOnJump__15cWScriptProcess);
#ifdef SKIP_ASM
void cWScriptProcess::eventOnJump()
{
    if (EventScriptCode[1] != 0) {
        Manager->runScriptCode(this, EventScriptCode[1]);
    }
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", eventOnLand__15cWScriptProcess);
#ifdef SKIP_ASM
void cWScriptProcess::eventOnLand()
{
    if (EventScriptCode[2] != 0) {
        Manager->runScriptCode(this, EventScriptCode[2]);
    }
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", eventOnTrick__15cWScriptProcess);
#ifdef SKIP_ASM
void cWScriptProcess::eventOnTrick()
{
    if (EventScriptCode[3] != 0) {
        Manager->runScriptCode(this, EventScriptCode[3]);
    }
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", eventOnWipeout__15cWScriptProcess);
#ifdef SKIP_ASM
void cWScriptProcess::eventOnWipeout()
{
    if (EventScriptCode[4] != 0) {
        Manager->runScriptCode(this, EventScriptCode[4]);
    }
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", eventOnReset__15cWScriptProcess);
#ifdef SKIP_ASM
void cWScriptProcess::eventOnReset()
{
    if (EventScriptCode[5] != 0) {
        Manager->runScriptCode(this, EventScriptCode[5]);
    }
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", eventOnCollect__15cWScriptProcess);
#ifdef SKIP_ASM
void cWScriptProcess::eventOnCollect()
{
    if (EventScriptCode[6] != 0) {
        Manager->runScriptCode(this, EventScriptCode[6]);
    }
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", eventOnEvent1__15cWScriptProcess);
#ifdef SKIP_ASM
void cWScriptProcess::eventOnEvent1()
{
    if (EventScriptCode[7] != 0) {
        Manager->runScriptCode(this, EventScriptCode[7]);
    }
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", eventOnEvent2__15cWScriptProcess);
#ifdef SKIP_ASM
void cWScriptProcess::eventOnEvent2()
{
    if (EventScriptCode[8] != 0) {
        Manager->runScriptCode(this, EventScriptCode[8]);
    }
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", eventOnEvent3__15cWScriptProcess);
#ifdef SKIP_ASM
void cWScriptProcess::eventOnEvent3()
{
    if (EventScriptCode[9] != 0) {
        Manager->runScriptCode(this, EventScriptCode[9]);
    }
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", processStart__15cWScriptProcess);
#ifdef SKIP_ASM
// Gives the process a fresh local table, runs its start script and starts the first task.
void cWScriptProcess::processStart()
{
    if (Local) {
        delete Local;
    }
    Local = new ("ProcessLocalTable", 0x20000000, 0) luno::cLunoTable(8);
    State = 1;
    RunningTask = 0;
    if (ProcessScriptCode[0]) {
        Manager->runScriptCode(this, ProcessScriptCode[0]);
    }
    Manager->processStart(this);
    if (RunningTask < NumTasks) {
        Tasks[RunningTask].taskStart();
    }
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", processUpdate__15cWScriptProcess);
#ifdef SKIP_ASM
void cWScriptProcess::processUpdate()
{
    if (ProcessScriptCode[1] != 0) {
        Manager->runScriptCode(this, ProcessScriptCode[1]);
    }
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", processEnd__15cWScriptProcess);
#ifdef SKIP_ASM
void cWScriptProcess::processEnd()
{
    State = 3;
    if (ProcessScriptCode[2] != 0) {
        Manager->runScriptCode(this, ProcessScriptCode[2]);
    }
    end();
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", end__15cWScriptProcess);
#ifdef SKIP_ASM
void cWScriptProcess::end()
{
    State = 3;
    Manager->processEnd(this);
    delete Local;
    Local = 0;
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", processComplete__15cWScriptProcess);
#ifdef SKIP_ASM
void cWScriptProcess::processComplete()
{
    if (Manager->isProcessActive(this)) {
        processEnd();
    }
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", endTask__15cWScriptProcess);
#ifdef SKIP_ASM
// Ends the running task and starts the next one, or completes the process after the last.
void cWScriptProcess::endTask()
{
    if (State == 3) {
        return;
    }
    Tasks[RunningTask].taskEnd();
    if (RunningTask + 1 < NumTasks) {
        Tasks[++RunningTask].taskStart();
    } else {
        processComplete();
    }
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", gotoTask__15cWScriptProcessUi);
#ifdef SKIP_ASM
// Ends the running task and starts the one with this id.
void cWScriptProcess::gotoTask(unsigned int taskId)
{
    for (int i = 0; i < NumTasks; i++) {
        if (Tasks[i].getTaskId() == taskId) {
            if (RunningTask < NumTasks) {
                Tasks[RunningTask].abortTask();
            }
            RunningTask = i;
            Tasks[i].taskStart();
            return;
        }
    }
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", advanceToTask__15cWScriptProcessUi);
#ifdef SKIP_ASM
// Like gotoTask, but the running task is ended properly first.
void cWScriptProcess::advanceToTask(unsigned int taskId)
{
    for (int i = 0; i < NumTasks; i++) {
        if (Tasks[i].getTaskId() == taskId) {
            if (RunningTask < NumTasks) {
                Tasks[RunningTask].taskEnd();
            }
            RunningTask = i;
            Tasks[i].taskStart();
            return;
        }
    }
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", getScriptCode__C15cWScriptProcessG11tResourceID);
#ifdef SKIP_ASM
const char* cWScriptProcess::getScriptCode(tResourceID scriptId) const
{
    return Manager->getScriptCode(scriptId);
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", writeToReplayFrame__15cWScriptProcessP15cReplayFramePtr);
#ifdef SKIP_ASM
// Saves the state, the local table (its strings relative to the section's scripts) and each task.
void cWScriptProcess::writeToReplayFrame(cReplayFramePtr* frame)
{
    const cWScriptProcessState* state = this;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cWScriptProcessState));
    const tScriptFileHeader* scriptBase = cWorld::getTheWorld()->getWScriptCache()->getScriptBase(SectionId);
    int hasLocal = Local != 0;
    frame->write(reinterpret_cast<const char*>(&hasLocal), sizeof(hasLocal));
    if (hasLocal) {
        Local->writeToReplayFrame(frame, reinterpret_cast<const char*>(scriptBase));
    }
    for (int i = 0; i < NumTasks; i++) {
        Tasks[i].writeToReplayFrame(frame);
    }
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", readFromReplayFrame__15cWScriptProcessP15cReplayFramePtr);
#ifdef SKIP_ASM
void cWScriptProcess::readFromReplayFrame(cReplayFramePtr* frame)
{
    cWScriptProcessState* state = this;
    frame->read(reinterpret_cast<char*>(state), sizeof(cWScriptProcessState));
    const tScriptFileHeader* scriptBase = cWorld::getTheWorld()->getWScriptCache()->getScriptBase(SectionId);
    delete Local;
    Local = 0;
    int hasLocal;
    frame->read(reinterpret_cast<char*>(&hasLocal), sizeof(hasLocal));
    if (hasLocal) {
        Local = new ("ProcessLocalTable", 0x20000000, 0) luno::cLunoTable(8);
        Local->readFromReplayFrame(frame, reinterpret_cast<const char*>(scriptBase));
    }
    for (int i = 0; i < NumTasks; i++) {
        Tasks[i].readFromReplayFrame(frame);
    }
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", __12cWScriptTask);
#ifdef SKIP_ASM
cWScriptTask::cWScriptTask()
{
    MEM_fill(TaskScriptCode, 0, sizeof(TaskScriptCode));
    Process = 0;
    TaskId = 0;
    State = kTaskState_Init;
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", initTask__12cWScriptTaskP15cWScriptProcessP16tWScriptTaskData);
#ifdef SKIP_ASM
// Looks up the task's and its events' script code in the process.
void cWScriptTask::initTask(cWScriptProcess* process, tWScriptTaskData* data)
{
    Process = process;
    TaskId = data->TaskId;
    for (int i = 0; i < 3; i++) {
        TaskScriptCode[i] = Process->getScriptCode(data->TaskScriptId[i]);
    }
    for (int i = 0; i < 10; i++) {
        EventScriptCode[i] = Process->getScriptCode(data->EventScriptId[i]);
    }
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", update__12cWScriptTask);
#ifdef SKIP_ASM
// A started task moves to update; an updating task runs its update script.
void cWScriptTask::update()
{
    switch (State) {
    case kTaskState_Init:
        break;
    case kTaskState_Start:
        State = kTaskState_Update;
        taskUpdate();
        break;
    case kTaskState_Update:
        taskUpdate();
        break;
    }
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", dispatchTaskEvent__12cWScriptTaskRC13tWScriptEvent);
#ifdef SKIP_ASM
// While the task updates, the low half of the event ID picks the handler, as in cWScriptProcess.
void cWScriptTask::dispatchTaskEvent(const tWScriptEvent& event)
{
    if (State == kTaskState_Update) {
        switch (event.EventId & 0xFFFF) {
        case 0:
            eventOnCollide();
            break;
        case 1:
            eventOnJump();
            break;
        case 2:
            eventOnLand();
            break;
        case 3:
            Process->Manager->TrickDef = &event.Trick;
            eventOnTrick();
            Process->Manager->TrickDef = 0;
            break;
        case 4:
            eventOnWipeout();
            break;
        case 5:
            eventOnReset();
            break;
        case 6:
            eventOnCollect();
            break;
        case 7:
            eventOnEvent1();
            break;
        case 8:
            eventOnEvent2();
            break;
        case 9:
            eventOnEvent3();
            break;
        }
    }
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", eventOnCollide__12cWScriptTask);
#ifdef SKIP_ASM
void cWScriptTask::eventOnCollide()
{
    if (EventScriptCode[0] != 0) {
        Process->Manager->runScriptCode(this, EventScriptCode[0]);
    }
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", eventOnJump__12cWScriptTask);
#ifdef SKIP_ASM
void cWScriptTask::eventOnJump()
{
    if (EventScriptCode[1] != 0) {
        Process->Manager->runScriptCode(this, EventScriptCode[1]);
    }
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", eventOnLand__12cWScriptTask);
#ifdef SKIP_ASM
void cWScriptTask::eventOnLand()
{
    if (EventScriptCode[2] != 0) {
        Process->Manager->runScriptCode(this, EventScriptCode[2]);
    }
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", eventOnTrick__12cWScriptTask);
#ifdef SKIP_ASM
void cWScriptTask::eventOnTrick()
{
    if (EventScriptCode[3] != 0) {
        Process->Manager->runScriptCode(this, EventScriptCode[3]);
    }
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", eventOnWipeout__12cWScriptTask);
#ifdef SKIP_ASM
void cWScriptTask::eventOnWipeout()
{
    if (EventScriptCode[4] != 0) {
        Process->Manager->runScriptCode(this, EventScriptCode[4]);
    }
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", eventOnReset__12cWScriptTask);
#ifdef SKIP_ASM
void cWScriptTask::eventOnReset()
{
    if (EventScriptCode[5] != 0) {
        Process->Manager->runScriptCode(this, EventScriptCode[5]);
    }
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", eventOnCollect__12cWScriptTask);
#ifdef SKIP_ASM
void cWScriptTask::eventOnCollect()
{
    if (EventScriptCode[6] != 0) {
        Process->Manager->runScriptCode(this, EventScriptCode[6]);
    }
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", eventOnEvent1__12cWScriptTask);
#ifdef SKIP_ASM
void cWScriptTask::eventOnEvent1()
{
    if (EventScriptCode[7] != 0) {
        Process->Manager->runScriptCode(this, EventScriptCode[7]);
    }
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", eventOnEvent2__12cWScriptTask);
#ifdef SKIP_ASM
void cWScriptTask::eventOnEvent2()
{
    if (EventScriptCode[8] != 0) {
        Process->Manager->runScriptCode(this, EventScriptCode[8]);
    }
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", eventOnEvent3__12cWScriptTask);
#ifdef SKIP_ASM
void cWScriptTask::eventOnEvent3()
{
    if (EventScriptCode[9] != 0) {
        Process->Manager->runScriptCode(this, EventScriptCode[9]);
    }
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", taskStart__12cWScriptTask);
#ifdef SKIP_ASM
void cWScriptTask::taskStart()
{
    if (State != kTaskState_Start) {
        State = kTaskState_Start;
        if (TaskScriptCode[0] != 0) {
            Process->Manager->runScriptCode(this, TaskScriptCode[0]);
        }
    }
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", taskUpdate__12cWScriptTask);
#ifdef SKIP_ASM
void cWScriptTask::taskUpdate()
{
    if (TaskScriptCode[1] != 0) {
        Process->Manager->runScriptCode(this, TaskScriptCode[1]);
    }
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", taskEnd__12cWScriptTask);
#ifdef SKIP_ASM
void cWScriptTask::taskEnd()
{
    if (State != kTaskState_End) {
        State = kTaskState_End;
        if (TaskScriptCode[2] != 0) {
            Process->Manager->runScriptCode(this, TaskScriptCode[2]);
        }
    }
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", writeToReplayFrame__12cWScriptTaskP15cReplayFramePtr);
#ifdef SKIP_ASM
void cWScriptTask::writeToReplayFrame(cReplayFramePtr* frame)
{
    const cWScriptTaskState* state = this;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cWScriptTaskState));
}
#endif

INCLUDE_ASM("wscript/wscriptprocess", readFromReplayFrame__12cWScriptTaskP15cReplayFramePtr);
#ifdef SKIP_ASM
void cWScriptTask::readFromReplayFrame(cReplayFramePtr* frame)
{
    cWScriptTaskState* state = this;
    frame->read(reinterpret_cast<char*>(state), sizeof(cWScriptTaskState));
}
#endif

