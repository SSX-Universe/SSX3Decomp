#ifndef BE_BEINTNETWORK_H
#define BE_BEINTNETWORK_H

#pragma interface
#include "common.h"
#include "string.h"
#include "be/beintplayer.h"
#include "be/belibrary.h"
#include "be/berules.h"

struct tRiderStats;

// What getSyncData packs for the other machines of a network game and setSyncData unpacks (no source name;
// the PSP passes it as void* too). Size 0xC44.
struct tBENetworkSyncData {
    /* 0x000 */ cBERaceDB raceDB;
    /* 0x04C */ cBEPlayerDB player; // the sending player's record
    /* 0x068 */ cBEPlayerDB players[6];
    /* 0x110 */ char cCharacterID; // the sending player's character
    /* 0x111 */ tBEStatDB statDB;  // and that character's career data
    /* 0x118 */ tUnknownBAGTData bagt;
    /* 0x316 */ tBEProfileSlot slots[525];
    /* 0xB4C */ tBETrackScore mScoreStats[26];
    /* 0xC1C */ tBERuleOptionDB rules;
    /* 0xC3C */ bool bIsBamLocation;
    /* 0xC40 */ int mNextLocation;
};

// Only the members used by decompiled code are declared.
class cBENetworkInterface : public cBEInterface {
public:
    static cBEPlayerDB BackupPlayerDB[6]; // the players backupCharProfile saves (PSP name)
    virtual void submit();
    virtual void discard();
    cBENetworkInterface() : cBEInterface(kNoInit) {}
    static cBENetworkInterface* getThis();

    static cBENetworkInterface* instance;
    static tBENetworkDB networkOpt; // the settings being edited
    bool getIsNetworkGame() const { return networkOpt.bIsNetworkGame; }
    bool getIsRankedGame() const { return networkOpt.bIsRankedGame; }
    bool getIsHost() const { return networkOpt.bIsHost; }
    int getSyncDataSize() const;
    void getSyncData(int player, void* data) const;
    void setSyncData(int player, void* data);
    void copyProfile(int source, int destination);
    static void purgeInterface();
    void setIsNetworkGame(bool value);
    void setIsRankedGame(bool value);
    void setIsHost(bool value);
    void setPort(int port);
    int getPort() const;
    void setLatency(float latency);
    float getLatency() const;
    void setPlayerID(int id);
    int getPlayerID() const;
    void setHostName(const char* text);
    const char* getHostName() const;
    void setGameName(const char* text);
    const char* getGameName() const;
    void setPassword(const char* text);
    const char* getPassword() const;
    static void setNetworkActive(bool value);
    void setMyCharacterID(int value);
    int getMyCharacterID() const;
    void setOpponentCharacterID(int value);
    int getOpponentCharacterID() const;
    void setMyStats(const tRiderStats& stats);
    const tRiderStats* getMyStats() const;
    void setOpponentStats(const tRiderStats& stats);
    const tRiderStats* getOpponentStats() const;
    char* func_0015C5A8();
    char* func_0015C5B8();
    void setOpponentAttributes(const unsigned char* attributes);
    const unsigned char* getOpponentAttributes() const;
    int getRankedGameCharacterLevel();
    int getOverallOpponentLevel() const;
    void preInitBE();
    void postInitBE();
    // Unnamed; see docs/unnamed_symbols.md.
    void swapBraggingRights();
    void backupCharProfile(int player); // PSP name
    // PS2 only (unnamed; see docs/unnamed_symbols.md): copy a string into networkOpt's 0x498 and 0x488 fields.
    void setRaceName(const char* str);
    void func_0014EBD8(const char* str);
    // PSP name and order (after backupCharProfile); like the PSP it starts with cBEProfileLib's restoreCharProfile.
    void restoreCharProfile(int player);
};


// Out-of-line copies in inline/beintnetwork_15C250 (#pragma implementation).

inline void cBENetworkInterface::purgeInterface()
{
    operator delete(instance);
    instance = 0;
}

inline void cBENetworkInterface::setIsNetworkGame(bool value)
{
    networkOpt.bIsNetworkGame = value;
}

inline void cBENetworkInterface::setIsRankedGame(bool value)
{
    networkOpt.bIsRankedGame = value;
}

inline void cBENetworkInterface::setIsHost(bool value)
{
    networkOpt.bIsHost = value;
}

inline void cBENetworkInterface::setPort(int port)
{
    networkOpt.iPort = port;
}

inline int cBENetworkInterface::getPort() const
{
    return networkOpt.iPort;
}

inline void cBENetworkInterface::setLatency(float latency)
{
    networkOpt.fLatency = latency;
}

inline float cBENetworkInterface::getLatency() const
{
    return networkOpt.fLatency;
}

inline void cBENetworkInterface::setPlayerID(int id)
{
    networkOpt.nPlayerID = id;
}

inline int cBENetworkInterface::getPlayerID() const
{
    return networkOpt.nPlayerID;
}

inline void cBENetworkInterface::setHostName(const char* text)
{
    strcpy(networkOpt.strHostName, text);
}

inline const char* cBENetworkInterface::getHostName() const
{
    return networkOpt.strHostName;
}

inline void cBENetworkInterface::setGameName(const char* text)
{
    strcpy(networkOpt.strGameName, text);
}

inline const char* cBENetworkInterface::getGameName() const
{
    return networkOpt.strGameName;
}

inline void cBENetworkInterface::setPassword(const char* text)
{
    strcpy(networkOpt.strPassword, text);
}

inline const char* cBENetworkInterface::getPassword() const
{
    return networkOpt.strPassword;
}

inline void cBENetworkInterface::setNetworkActive(bool value)
{
    instance->bIsActive = value;
}

inline void cBENetworkInterface::setMyCharacterID(int value)
{
    networkOpt.Unknown328 = value;
}

inline int cBENetworkInterface::getMyCharacterID() const
{
    return networkOpt.Unknown328;
}

inline void cBENetworkInterface::setOpponentCharacterID(int value)
{
    networkOpt.Unknown32C = value;
}

inline int cBENetworkInterface::getOpponentCharacterID() const
{
    return networkOpt.Unknown32C;
}

inline void cBENetworkInterface::setMyStats(const tRiderStats& stats)
{
    networkOpt.Unknown330 = reinterpret_cast<const tUnknownNetworkRecord&>(stats);
}

inline const tRiderStats* cBENetworkInterface::getMyStats() const
{
    return reinterpret_cast<const tRiderStats*>(&networkOpt.Unknown330);
}

inline void cBENetworkInterface::setOpponentStats(const tRiderStats& stats)
{
    networkOpt.Unknown3DC = reinterpret_cast<const tUnknownNetworkRecord&>(stats);
}

inline const tRiderStats* cBENetworkInterface::getOpponentStats() const
{
    return reinterpret_cast<const tRiderStats*>(&networkOpt.Unknown3DC);
}

inline char* cBENetworkInterface::func_0015C5A8()
{
    return networkOpt.Unknown498;
}

inline char* cBENetworkInterface::func_0015C5B8()
{
    return networkOpt.Unknown488;
}

inline void cBENetworkInterface::setOpponentAttributes(const unsigned char* attributes)
{
    memcpy(networkOpt.oppCharacterAttributes, attributes, 7);
}

inline const unsigned char* cBENetworkInterface::getOpponentAttributes() const
{
    return networkOpt.oppCharacterAttributes;
}

inline int cBENetworkInterface::getRankedGameCharacterLevel()
{
    return 8;
}

inline int cBENetworkInterface::getOverallOpponentLevel() const
{
    int total = 0;
    for (int i = 0; i < 7; i++) {
        total += networkOpt.oppCharacterAttributes[i];
    }
    return total / 35;
}

#endif /* BE_BEINTNETWORK_H */
