#ifndef BE_BEINTNETWORK_H
#define BE_BEINTNETWORK_H

#include "common.h"
#include "be/beintplayer.h"
#include "be/belibrary.h"

// Only the members used by decompiled code are declared.
class cBENetworkInterface : public cBEInterface {
public:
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
