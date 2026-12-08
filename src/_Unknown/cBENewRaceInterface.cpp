#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "beintnewrace.h"
#endif
#include "be/beintnewrace.h"

// Out-of-line copies of the inlines in be/beintnewrace.h (#pragma implementation).
INCLUDE_ASM("_Unknown/cBENewRaceInterface", purgeInterface__19cBENewRaceInterface);
#ifdef SKIP_ASM
void cBENewRaceInterface::purgeInterface()
{
    operator delete(instance);
    instance = 0;
}
#endif

INCLUDE_ASM("_Unknown/cBENewRaceInterface", getNumberRiders__C19cBENewRaceInterface);
#ifdef SKIP_ASM
int cBENewRaceInterface::getNumberRiders() const
{
    return newRace.iNumberRiders;
}
#endif

INCLUDE_ASM("_Unknown/cBENewRaceInterface", getNumberHumans__C19cBENewRaceInterface);
#ifdef SKIP_ASM
int cBENewRaceInterface::getNumberHumans() const
{
    return newRace.iNumberHumans;
}
#endif

INCLUDE_ASM("_Unknown/cBENewRaceInterface", getAIRiders_Num__C19cBENewRaceInterface);

INCLUDE_ASM("_Unknown/cBENewRaceInterface", getNumberMission__C19cBENewRaceInterface);
#ifdef SKIP_ASM
int cBENewRaceInterface::getNumberMission() const
{
    return newRace.iNumberMissionRiders;
}
#endif

INCLUDE_ASM("_Unknown/cBENewRaceInterface", setRaceTime__19cBENewRaceInterfacei);
#ifdef SKIP_ASM
void cBENewRaceInterface::setRaceTime(int time)
{
    newRace.iRaceTime = time;
}
#endif

INCLUDE_ASM("_Unknown/cBENewRaceInterface", getRaceTime__C19cBENewRaceInterface);
#ifdef SKIP_ASM
int cBENewRaceInterface::getRaceTime() const
{
    return newRace.iRaceTime;
}
#endif

INCLUDE_ASM("_Unknown/cBENewRaceInterface", getGameMode__C19cBENewRaceInterface);

INCLUDE_ASM("_Unknown/cBENewRaceInterface", getGameEvent__C19cBENewRaceInterface);

INCLUDE_ASM("_Unknown/cBENewRaceInterface", getGamePath__C19cBENewRaceInterface);

INCLUDE_ASM("_Unknown/cBENewRaceInterface", setLocationID__19cBENewRaceInterfacei);

INCLUDE_ASM("_Unknown/cBENewRaceInterface", setNextLocationID__19cBENewRaceInterfacei);
#ifdef SKIP_ASM
void cBENewRaceInterface::setNextLocationID(int location)
{
    mNextLocation = location;
}
#endif

INCLUDE_ASM("_Unknown/cBENewRaceInterface", getNextLocationID__19cBENewRaceInterface);
#ifdef SKIP_ASM
int cBENewRaceInterface::getNextLocationID()
{
    return mNextLocation;
}
#endif

INCLUDE_ASM("_Unknown/cBENewRaceInterface", isDebugBAMLocation__19cBENewRaceInterface);
#ifdef SKIP_ASM
bool cBENewRaceInterface::isDebugBAMLocation()
{
    return bIsBamLocation;
}
#endif

INCLUDE_ASM("_Unknown/cBENewRaceInterface", setDebugNonBAMLocation__19cBENewRaceInterface);
#ifdef SKIP_ASM
void cBENewRaceInterface::setDebugNonBAMLocation()
{
    bIsBamLocation = false;
}
#endif

INCLUDE_ASM("_Unknown/cBENewRaceInterface", setCmdLineTrack__19cBENewRaceInterfacePCc);
#ifdef SKIP_ASM
void cBENewRaceInterface::setCmdLineTrack(const char* track)
{
    commandLineTrack = track;
}
#endif

INCLUDE_ASM("_Unknown/cBENewRaceInterface", getCmdLineTrack__C19cBENewRaceInterface);
#ifdef SKIP_ASM
cBXString cBENewRaceInterface::getCmdLineTrack() const
{
    return commandLineTrack;
}
#endif

INCLUDE_ASM("_Unknown/cBENewRaceInterface", setNewRaceActive__19cBENewRaceInterfaceb);
#ifdef SKIP_ASM
void cBENewRaceInterface::setNewRaceActive(bool value)
{
    instance->bIsActive = value;
}
#endif
