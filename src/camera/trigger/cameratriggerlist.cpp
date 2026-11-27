#include "common.h"
#include "camera/trigger/cameratriggerlist.h"

INCLUDE_ASM("camera/trigger/cameratriggerlist", init__18cCameraTriggerList);
#ifdef SKIP_ASM
void cCameraTriggerList::init()
{
    Triggers = 0;
    initHeader();
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggerlist", reset__18cCameraTriggerList);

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

INCLUDE_ASM("camera/trigger/cameratriggerlist", func_0016C0D8);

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

INCLUDE_ASM("camera/trigger/cameratriggerlist", loadFromBuffer__18cCameraTriggerListPc);

INCLUDE_ASM("camera/trigger/cameratriggerlist", func_0016C388);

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

INCLUDE_ASM("camera/trigger/cameratriggerlist", readTrigger);

INCLUDE_ASM("camera/trigger/cameratriggerlist", readVolume);

INCLUDE_ASM("camera/trigger/cameratriggerlist", readBoundObj__FPPcRP11cCTBoundObji);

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

