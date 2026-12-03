#include "common.h"
#include "filesys.h"
#include "bx/memman.h"
#include "camera/trigger/cameratriggerlist.h"
#include "camera/trigger/cameratriggervolumes.h"

INCLUDE_ASM("camera/trigger/cameratriggerlist", __18cCameraTriggerList);
#ifdef SKIP_ASM
cCameraTriggerList::cCameraTriggerList()
{
    Triggers = 0;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerlist", _$_18cCameraTriggerList);
#ifdef SKIP_ASM
cCameraTriggerList::~cCameraTriggerList()
{
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerlist", init__18cCameraTriggerList);
#ifdef SKIP_ASM
void cCameraTriggerList::init()
{
    Triggers = 0;
    initHeader();
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerlist", reset__18cCameraTriggerList);
#ifdef SKIP_ASM
void cCameraTriggerList::reset()
{
    for (int i = 0; i < NumTriggers; i++) {
        if (Triggers[i]->Volume) {
            delete Triggers[i]->Volume;
            Triggers[i]->Volume = 0;
        }
        if (Triggers[i]->EnterAction) {
            Triggers[i]->EnterAction->purge();
            delete Triggers[i]->EnterAction;
            Triggers[i]->EnterAction = 0;
        }
        if (Triggers[i]->ExitAction) {
            Triggers[i]->ExitAction->purge();
            delete Triggers[i]->ExitAction;
            Triggers[i]->ExitAction = 0;
        }
        delete Triggers[i];
        Triggers[i] = 0;
    }
    initHeader();
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerlist", purge__18cCameraTriggerList);
#ifdef SKIP_ASM
void cCameraTriggerList::purge()
{
    reset();
    if (Triggers)
    {
        delete[] Triggers;
        Triggers = 0;
    }
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerlist", findTrigger__18cCameraTriggerListUi);
#ifdef SKIP_ASM
// The trigger with this ID, or 0 (PSP name).
tCameraTrigger* cCameraTriggerList::findTrigger(unsigned int id)
{
    for (int i = 0; i < NumTriggers; i++) {
        if (Triggers[i]->TriggerID == id) {
            return Triggers[i];
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerlist", insert__18cCameraTriggerListP14tCameraTriggeri);
#ifdef SKIP_ASM
// Puts the trigger at index, or appends it when index is negative; the list holds at most 120.
bool cCameraTriggerList::insert(tCameraTrigger* trigger, int index)
{
    if (index < 0)
    {
        if (NumTriggers >= 120)
        {
            return false;
        }
        Triggers[NumTriggers] = trigger;
        NumTriggers++;
    }
    else
    {
        Triggers[index] = trigger;
    }
    return true;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerlist", loadFromFile__18cCameraTriggerListPCc);
#ifdef SKIP_ASM
// 0 on success, 1 if there is no such file, 2 if the read buffer can't be allocated, otherwise
// loadFromBuffer's result.
int cCameraTriggerList::loadFromFile(const char* fileName)
{
    if (!BXFILE_exists(fileName)) {
        return 1;
    }
    reset();
    int size = BXFILE_size(fileName);
    char* buffer = new ("Read Buffer", 0x100, 0) char[size];
    FILE_loadpackat(fileName, buffer, size);
    if (!buffer) {
        return 2;
    }
    int result = loadFromBuffer(buffer);
    delete[] buffer;
    return result;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerlist", loadFromBuffer__18cCameraTriggerListPc);
#ifdef SKIP_ASM
// Reads the file's header and triggers. 0 on success, 3 for the wrong file version, otherwise the read error.
int cCameraTriggerList::loadFromBuffer(char* buffer)
{
    initHeader();
    readCookie(&buffer);
    if (Cookie != 7) {
        Cookie = 7;
        return 3;
    }
    int result = readHeader(&buffer, Cookie);
    if (result) {
        return result;
    }
    Triggers = new ("Camera Trigger Array", 0, 0) tCameraTrigger*[NumTriggers];
    for (int i = 0; i < NumTriggers; i++) {
        tCameraTrigger* trigger = new ("Camera Trigger", 0, 0) tCameraTrigger;
        result = readTrigger(&buffer, trigger, Cookie);
        if (result) {
            delete trigger;
            return result;
        }
        insert(trigger, i);
    }
    Cookie = 7;
    return 0;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerlist", headerSize__18cCameraTriggerList);
#ifdef SKIP_ASM
// The size of the file header: the cookie, time, trigger count and next ID (PSP name).
int cCameraTriggerList::headerSize()
{
    return 0x10;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerlist", initHeader__18cCameraTriggerList);
#ifdef SKIP_ASM
void cCameraTriggerList::initHeader()
{
    NumTriggers = 0;
    NextID = 0;
    Cookie = 7;
    Time = 0;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerlist", readCookie__18cCameraTriggerListPPc);
#ifdef SKIP_ASM
void cCameraTriggerList::readCookie(char** buffer)
{
    get_uint(buffer, (unsigned int&)Cookie);
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerlist", readHeader__18cCameraTriggerListPPci);
#ifdef SKIP_ASM
int cCameraTriggerList::readHeader(char** buffer, int version)
{
    get_uint(buffer, (unsigned int&)Time);
    get_uint(buffer, (unsigned int&)NumTriggers);
    get_uint(buffer, NextID);
    return 0;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerlist", readTrigger__FPPcRP14tCameraTriggeri);
#ifdef SKIP_ASM
int readTrigger(char** buffer, tCameraTrigger*& trigger, int version)
{
    get_uint(buffer, trigger->TriggerID);
    get_uint(buffer, trigger->GameMode);
    int result = readVolume(buffer, trigger->Volume, version);
    if (result) {
        return result;
    }
    result = readAction(buffer, trigger->EnterAction, version);
    if (result) {
        return result;
    }
    result = readAction(buffer, trigger->ExitAction, version);
    if (result) {
        return result;
    }
    return 0;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerlist", readVolume__FPPcRP9cCTVolumei);
#ifdef SKIP_ASM
// Returns 0, or 4 when the volume fails to load.
int readVolume(char** buffer, cCTVolume*& volume, int version)
{
    if (get_camvolume(buffer, volume)) {
        return 0;
    }
    return 4;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerlist", readBoundObj__FPPcRP11cCTBoundObji);
#ifdef SKIP_ASM
// Returns 0, or 5 when the bounding object fails to load.
int readBoundObj(char** buffer, cCTBoundObj*& boundObj, int version)
{
    if (get_camboundobj(buffer, boundObj)) {
        return 0;
    }
    return 5;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerlist", readAction__FPPcRP9cCTActioni);
#ifdef SKIP_ASM
int readAction(char** buffer, cCTAction*& action, int version)
{
    if (!get_camaction(buffer, action)) {
        return 6;
    }
    if (action->Type == eCTActionBoundedCam) {
        return readBoundObj(buffer, static_cast<cCTActionBoundedCam*>(action)->BoundObj, version);
    }
    if (action->Type == eCTActionSpline) {
        get_camspline(buffer, static_cast<cCTActionSpline*>(action)->Spline);
    }
    return 0;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerlist", _$_14tCameraTrigger);
#ifdef SKIP_ASM
tCameraTrigger::~tCameraTrigger()
{
}
#endif

