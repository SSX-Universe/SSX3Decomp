// Out-of-line copies of the inlines in beintnewrace.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/beintplayer_15BB10.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "beintnewrace.h"
#endif
#include "be/beintnewrace.h"
// Out-of-line copies of the inlines in be/beintnewrace.h (#pragma implementation).

INCLUDE_ASM("inline/beintnewrace_15BB20", purgeInterface__19cBENewRaceInterface);
#ifdef SKIP_ASM
void cBENewRaceInterface::purgeInterface()
{
    operator delete(instance);
    instance = 0;
}
#endif

INCLUDE_ASM("inline/beintnewrace_15BB20", getNumberRiders__C19cBENewRaceInterface);
#ifdef SKIP_ASM
int cBENewRaceInterface::getNumberRiders() const
{
    return newRace.iNumberRiders;
}
#endif

INCLUDE_ASM("inline/beintnewrace_15BB20", getNumberHumans__C19cBENewRaceInterface);
#ifdef SKIP_ASM
int cBENewRaceInterface::getNumberHumans() const
{
    return newRace.iNumberHumans;
}
#endif

INCLUDE_ASM("inline/beintnewrace_15BB20", getAIRiders_Num__C19cBENewRaceInterface);

INCLUDE_ASM("inline/beintnewrace_15BB20", getNumberMission__C19cBENewRaceInterface);
#ifdef SKIP_ASM
int cBENewRaceInterface::getNumberMission() const
{
    return newRace.iNumberMissionRiders;
}
#endif

INCLUDE_ASM("inline/beintnewrace_15BB20", setRaceTime__19cBENewRaceInterfacei);
#ifdef SKIP_ASM
void cBENewRaceInterface::setRaceTime(int time)
{
    newRace.iRaceTime = time;
}
#endif

INCLUDE_ASM("inline/beintnewrace_15BB20", getRaceTime__C19cBENewRaceInterface);
#ifdef SKIP_ASM
int cBENewRaceInterface::getRaceTime() const
{
    return newRace.iRaceTime;
}
#endif

INCLUDE_ASM("inline/beintnewrace_15BB20", getGameMode__C19cBENewRaceInterface);

INCLUDE_ASM("inline/beintnewrace_15BB20", getGameEvent__C19cBENewRaceInterface);

INCLUDE_ASM("inline/beintnewrace_15BB20", getGamePath__C19cBENewRaceInterface);

INCLUDE_ASM("inline/beintnewrace_15BB20", setLocationID__19cBENewRaceInterfacei);

INCLUDE_ASM("inline/beintnewrace_15BB20", setNextLocationID__19cBENewRaceInterfacei);
#ifdef SKIP_ASM
void cBENewRaceInterface::setNextLocationID(int location)
{
    mNextLocation = location;
}
#endif

INCLUDE_ASM("inline/beintnewrace_15BB20", getNextLocationID__19cBENewRaceInterface);
#ifdef SKIP_ASM
int cBENewRaceInterface::getNextLocationID()
{
    return mNextLocation;
}
#endif

INCLUDE_ASM("inline/beintnewrace_15BB20", isDebugBAMLocation__19cBENewRaceInterface);
#ifdef SKIP_ASM
bool cBENewRaceInterface::isDebugBAMLocation()
{
    return bIsBamLocation;
}
#endif

INCLUDE_ASM("inline/beintnewrace_15BB20", setDebugNonBAMLocation__19cBENewRaceInterface);
#ifdef SKIP_ASM
void cBENewRaceInterface::setDebugNonBAMLocation()
{
    bIsBamLocation = false;
}
#endif

INCLUDE_ASM("inline/beintnewrace_15BB20", setCmdLineTrack__19cBENewRaceInterfacePCc);
#ifdef SKIP_ASM
void cBENewRaceInterface::setCmdLineTrack(const char* track)
{
    commandLineTrack = track;
}
#endif

INCLUDE_ASM("inline/beintnewrace_15BB20", getCmdLineTrack__C19cBENewRaceInterface);
#ifdef SKIP_ASM
cBXString cBENewRaceInterface::getCmdLineTrack() const
{
    return commandLineTrack;
}
#endif

INCLUDE_ASM("inline/beintnewrace_15BB20", setNewRaceActive__19cBENewRaceInterfaceb);
#ifdef SKIP_ASM
void cBENewRaceInterface::setNewRaceActive(bool value)
{
    instance->bIsActive = value;
}
#endif
