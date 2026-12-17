#ifndef BE_BEINTSAVEFILE_H
#define BE_BEINTSAVEFILE_H

#pragma interface

#include "common.h"
#include "be/beintplayer.h"

// The back end's save-file interface. Size 0x10 (just the base). Only what decompiled code uses is declared.
class cBESaveInterface : public cBEInterface {
public:
    cBESaveInterface() : cBEInterface(kNoInit) {}
    virtual void submit();
    virtual void discard();
    static cBESaveInterface* getThis();
    static void purgeInterface();
    char* generateSaveGame();
    char* generateSaveProfile(int player);
    // Both return false when the data fails its CRC check.
    bool loadSaveGame(char* buffer);
    bool loadSaveProfile(char* buffer, int iProfile);
    void releaseBuffer();
    void releaseReplayBuffer();
    char* getReplayBuffer();
    char* getGameReplayBuffer();
    static int getSaveGameSize();
    static int getSaveProfileSize();

    static cBESaveInterface* instance;
    static char* buffer;
    static char* replayBuffer;
    static bool bDoReplay;
};


// Out-of-line copies in inline/beintsavefile_15C6D8 (#pragma implementation).

inline void cBESaveInterface::submit() {}

inline void cBESaveInterface::discard() {}

#endif /* BE_BEINTSAVEFILE_H */
