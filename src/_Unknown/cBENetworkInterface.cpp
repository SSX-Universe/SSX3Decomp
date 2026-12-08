#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "beintnetwork.h"
#endif
#include "be/beintnetwork.h"
#include <string.h>

INCLUDE_ASM("_Unknown/cBENetworkInterface", purgeInterface__19cBENetworkInterface);
#ifdef SKIP_ASM
void cBENetworkInterface::purgeInterface()
{
    operator delete(instance);
    instance = 0;
}
#endif

INCLUDE_ASM("_Unknown/cBENetworkInterface", setIsNetworkGame__19cBENetworkInterfaceb);
#ifdef SKIP_ASM
void cBENetworkInterface::setIsNetworkGame(bool value)
{
    networkOpt.bIsNetworkGame = value;
}
#endif

INCLUDE_ASM("_Unknown/cBENetworkInterface", getIsNetworkGame__C19cBENetworkInterface);

INCLUDE_ASM("_Unknown/cBENetworkInterface", setIsRankedGame__19cBENetworkInterfaceb);
#ifdef SKIP_ASM
void cBENetworkInterface::setIsRankedGame(bool value)
{
    networkOpt.bIsRankedGame = value;
}
#endif

INCLUDE_ASM("_Unknown/cBENetworkInterface", getIsRankedGame__C19cBENetworkInterface);

INCLUDE_ASM("_Unknown/cBENetworkInterface", setIsHost__19cBENetworkInterfaceb);
#ifdef SKIP_ASM
void cBENetworkInterface::setIsHost(bool value)
{
    networkOpt.bIsHost = value;
}
#endif

INCLUDE_ASM("_Unknown/cBENetworkInterface", getIsHost__C19cBENetworkInterface);

INCLUDE_ASM("_Unknown/cBENetworkInterface", setPort__19cBENetworkInterfacei);
#ifdef SKIP_ASM
void cBENetworkInterface::setPort(int port)
{
    networkOpt.iPort = port;
}
#endif

INCLUDE_ASM("_Unknown/cBENetworkInterface", getPort__C19cBENetworkInterface);
#ifdef SKIP_ASM
int cBENetworkInterface::getPort() const
{
    return networkOpt.iPort;
}
#endif

INCLUDE_ASM("_Unknown/cBENetworkInterface", setLatency__19cBENetworkInterfacef);
#ifdef SKIP_ASM
void cBENetworkInterface::setLatency(float latency)
{
    networkOpt.fLatency = latency;
}
#endif

INCLUDE_ASM("_Unknown/cBENetworkInterface", getLatency__C19cBENetworkInterface);
#ifdef SKIP_ASM
float cBENetworkInterface::getLatency() const
{
    return networkOpt.fLatency;
}
#endif

INCLUDE_ASM("_Unknown/cBENetworkInterface", setPlayerID__19cBENetworkInterfacei);
#ifdef SKIP_ASM
void cBENetworkInterface::setPlayerID(int id)
{
    networkOpt.nPlayerID = id;
}
#endif

INCLUDE_ASM("_Unknown/cBENetworkInterface", getPlayerID__C19cBENetworkInterface);
#ifdef SKIP_ASM
int cBENetworkInterface::getPlayerID() const
{
    return networkOpt.nPlayerID;
}
#endif

INCLUDE_ASM("_Unknown/cBENetworkInterface", setHostName__19cBENetworkInterfacePCc);
#ifdef SKIP_ASM
void cBENetworkInterface::setHostName(const char* text)
{
    strcpy(networkOpt.strHostName, text);
}
#endif

INCLUDE_ASM("_Unknown/cBENetworkInterface", getHostName__C19cBENetworkInterface);
#ifdef SKIP_ASM
const char* cBENetworkInterface::getHostName() const
{
    return networkOpt.strHostName;
}
#endif

INCLUDE_ASM("_Unknown/cBENetworkInterface", setGameName__19cBENetworkInterfacePCc);
#ifdef SKIP_ASM
void cBENetworkInterface::setGameName(const char* text)
{
    strcpy(networkOpt.strGameName, text);
}
#endif

INCLUDE_ASM("_Unknown/cBENetworkInterface", getGameName__C19cBENetworkInterface);
#ifdef SKIP_ASM
const char* cBENetworkInterface::getGameName() const
{
    return networkOpt.strGameName;
}
#endif

INCLUDE_ASM("_Unknown/cBENetworkInterface", setPassword__19cBENetworkInterfacePCc);
#ifdef SKIP_ASM
void cBENetworkInterface::setPassword(const char* text)
{
    strcpy(networkOpt.strPassword, text);
}
#endif

INCLUDE_ASM("_Unknown/cBENetworkInterface", getPassword__C19cBENetworkInterface);
#ifdef SKIP_ASM
const char* cBENetworkInterface::getPassword() const
{
    return networkOpt.strPassword;
}
#endif

INCLUDE_ASM("_Unknown/cBENetworkInterface", setNetworkActive__19cBENetworkInterfaceb);
#ifdef SKIP_ASM
void cBENetworkInterface::setNetworkActive(bool value)
{
    instance->bIsActive = value;
}
#endif

INCLUDE_ASM("_Unknown/cBENetworkInterface", func_0015C3D8__19cBENetworkInterfacei);
#ifdef SKIP_ASM
void cBENetworkInterface::func_0015C3D8(int value)
{
    networkOpt.Unknown328 = value;
}
#endif

INCLUDE_ASM("_Unknown/cBENetworkInterface", func_0015C3E8__C19cBENetworkInterface);
#ifdef SKIP_ASM
int cBENetworkInterface::func_0015C3E8() const
{
    return networkOpt.Unknown328;
}
#endif

INCLUDE_ASM("_Unknown/cBENetworkInterface", func_0015C3F8__19cBENetworkInterfacei);
#ifdef SKIP_ASM
void cBENetworkInterface::func_0015C3F8(int value)
{
    networkOpt.Unknown32C = value;
}
#endif

INCLUDE_ASM("_Unknown/cBENetworkInterface", func_0015C408__C19cBENetworkInterface);
#ifdef SKIP_ASM
int cBENetworkInterface::func_0015C408() const
{
    return networkOpt.Unknown32C;
}
#endif

INCLUDE_ASM("_Unknown/cBENetworkInterface", func_0015C418__19cBENetworkInterfaceRC21tUnknownNetworkRecord);
#ifdef SKIP_ASM
void cBENetworkInterface::func_0015C418(const tUnknownNetworkRecord& record)
{
    networkOpt.Unknown330 = record;
}
#endif

INCLUDE_ASM("_Unknown/cBENetworkInterface", func_0015C4D0__C19cBENetworkInterface);
#ifdef SKIP_ASM
const tUnknownNetworkRecord* cBENetworkInterface::func_0015C4D0() const
{
    return &networkOpt.Unknown330;
}
#endif

INCLUDE_ASM("_Unknown/cBENetworkInterface", func_0015C4E0__19cBENetworkInterfaceRC21tUnknownNetworkRecord);
#ifdef SKIP_ASM
void cBENetworkInterface::func_0015C4E0(const tUnknownNetworkRecord& record)
{
    networkOpt.Unknown3DC = record;
}
#endif

INCLUDE_ASM("_Unknown/cBENetworkInterface", func_0015C598__C19cBENetworkInterface);
#ifdef SKIP_ASM
const tUnknownNetworkRecord* cBENetworkInterface::func_0015C598() const
{
    return &networkOpt.Unknown3DC;
}
#endif

INCLUDE_ASM("_Unknown/cBENetworkInterface", func_0015C5A8__19cBENetworkInterface);
#ifdef SKIP_ASM
char* cBENetworkInterface::func_0015C5A8()
{
    return networkOpt.Unknown498;
}
#endif

INCLUDE_ASM("_Unknown/cBENetworkInterface", func_0015C5B8__19cBENetworkInterface);
#ifdef SKIP_ASM
char* cBENetworkInterface::func_0015C5B8()
{
    return networkOpt.Unknown488;
}
#endif

INCLUDE_ASM("_Unknown/cBENetworkInterface", setOpponentAttributes__19cBENetworkInterfacePCUc);
#ifdef SKIP_ASM
void cBENetworkInterface::setOpponentAttributes(const unsigned char* attributes)
{
    memcpy(networkOpt.oppCharacterAttributes, attributes, 7);
}
#endif

INCLUDE_ASM("_Unknown/cBENetworkInterface", getOpponentAttributes__C19cBENetworkInterface);
#ifdef SKIP_ASM
const unsigned char* cBENetworkInterface::getOpponentAttributes() const
{
    return networkOpt.oppCharacterAttributes;
}
#endif

INCLUDE_ASM("_Unknown/cBENetworkInterface", getRankedGameCharacterLevel__19cBENetworkInterface);
#ifdef SKIP_ASM
int cBENetworkInterface::getRankedGameCharacterLevel()
{
    return 8;
}
#endif

INCLUDE_ASM("_Unknown/cBENetworkInterface", getOverallOpponentLevel__C19cBENetworkInterface);
#ifdef SKIP_ASM
int cBENetworkInterface::getOverallOpponentLevel() const
{
    int total = 0;
    for (int i = 0; i < 7; i++) {
        total += networkOpt.oppCharacterAttributes[i];
    }
    return total / 35;
}
#endif
