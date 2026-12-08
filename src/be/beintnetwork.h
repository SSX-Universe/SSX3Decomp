#ifndef BE_BEINTNETWORK_H
#define BE_BEINTNETWORK_H

#pragma interface
#include "common.h"
#include "be/beintplayer.h"
#include "be/belibrary.h"
#include "be/berules.h"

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
    void func_0015C3D8(int value);
    int func_0015C3E8() const;
    void func_0015C3F8(int value);
    int func_0015C408() const;
    void func_0015C418(const tUnknownNetworkRecord& record);
    const tUnknownNetworkRecord* func_0015C4D0() const;
    void func_0015C4E0(const tUnknownNetworkRecord& record);
    const tUnknownNetworkRecord* func_0015C598() const;
    char* func_0015C5A8();
    char* func_0015C5B8();
    void setOpponentAttributes(const unsigned char* attributes);
    const unsigned char* getOpponentAttributes() const;
    int getRankedGameCharacterLevel();
    int getOverallOpponentLevel() const;
    void preInitBE();
    void postInitBE();
    // Unnamed; see docs/unnamed_symbols.md.
    void func_0014EB08();
    void backupCharProfile(int player); // PSP name
    // PS2 only (unnamed; see docs/unnamed_symbols.md): copy a string into networkOpt's 0x498 and 0x488 fields.
    void func_0014EBB8(const char* str);
    void func_0014EBD8(const char* str);
    // PSP name and order (after backupCharProfile); like the PSP it starts with cBEProfileLib's restoreCharProfile.
    void restoreCharProfile(int player);
};

#endif /* BE_BEINTNETWORK_H */
