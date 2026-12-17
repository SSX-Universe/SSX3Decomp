#ifndef NETWORK_GAMECOMM_H
#define NETWORK_GAMECOMM_H

#pragma interface

#include "common.h"
#include "dirtysock.h"
#include "dirtysock/protoping.h"

// In front of every game packet (PSP layout). Size 0x4.
struct tGameCommHeader {
    /* 0x0 */ unsigned char mType;
    /* 0x1 */ unsigned char mPlayerID;
    /* 0x2 */ unsigned short mSize;
};

// A game packet. Size 0xF0 in the PSP build.
struct tGameCommPacket {
    /* 0x00 */ tGameCommHeader mHeader;
    /* 0x04 */ unsigned char mData[236];
};

// A ring of packets waiting to be sent or read. Size 0x88.
struct tGameCommQueue {
    bool empty() const { return mTail == mHead; }
    // The oldest packet, or 0 when there is none.
    tGameCommPacket* top() const { return mTail < mHead ? mQueue[mTail % 32] : 0; }
    tGameCommPacket* pop() { return mQueue[mTail++ % 32]; }
    bool full() const { return mHead - mTail >= 31; }
    void push(tGameCommPacket* packet) { mQueue[mHead++ % 32] = packet; }

    /* 0x00 */ int mHead;
    /* 0x04 */ int mTail;
    /* 0x08 */ tGameCommPacket* mQueue[32];
};

// What each machine sends in syncGame (no source name). Size 0x14.
struct tSyncSettings {
    /* 0x00 */ int Broadband; // cCommSystem's mBroadBand
    /* 0x04 */ char Version[16];
};

// The data of a pause packet (type 3). Size 0xC; only the first byte is set. No source name.
struct tPauseCmd {
    /* 0x0 */ unsigned char mUnPause;
    /* 0x1 */ char Unknown1[0xB];
};

// From the PSP debug build's DWARF.
enum tGameComm {
    kGameComm_Init = 0,
    kGameComm_SendSettings = 1,
    kGameComm_SendSettingsWait = 2,
    kGameComm_RecvSettings = 3,
    kGameComm_RecvSettingsWait = 4,
    kGameComm_SendBE = 5,
    kGameComm_SendBEWait = 6,
    kGameComm_RecvBE = 7,
    kGameComm_RecvBEWait = 8,
    kGameComm_SendLatency = 9,
    kGameComm_SendLatencyWait = 10,
    kGameComm_RecvLatency = 11,
    kGameComm_RecvLatencyWait = 12,
    kGameComm_InitGameActive = 13,
    kGameComm_GameActive = 14,
    kGameComm_GameOver = 15,
};

// The data of a command packet (type 3). Size 0xC.
struct tGameCmdPacket {
    /* 0x0 */ unsigned char Cmd; // the PS2 values are 0-5
    /* 0x1 */ unsigned char FromPlayerID;
    /* 0x4 */ int AITick;
    /* 0x8 */ unsigned int CheckSum;
};

// Unnamed (see docs/unnamed_symbols.md).
void clearDiscTrayOpened();
extern int gDiscTrayOpened;
void voipStop(void* object);
extern class cVoipMan* VoipMan;

// The in-race network session. Size 0x5F0 on the PS2 (0x101C in the PSP build). Only the members used by decompiled code are declared.
class cGameComm {
public:
    cGameComm(int playerID, int numPlayers);
    static void construct(int playerID, int numPlayers);
    ~cGameComm();
    static void destroy();
    void gameExit();
    bool checkErrors();
    void setFinishRaceAlone();
    void localDisconnected(bool force);
    tGameCommPacket* allocPacket();
    void gameStartGate();
    void gameStartRace();
    void stopSyncInput(); // PSP name (in main/gamerender)
    void finishLine()                           // PSP name (inlined on the PS2)
    {
        stopSyncInput();
        Unknown090 = 1;
    }
    void gameEnded();
    void freePacket(tGameCommPacket* packet);
    void updateWriteQueue();
    void updateCmdQueue();
    bool asyncReadComplete() const;
    bool asyncWriteComplete() const;
    void asyncRead(void* pData, int size);
    void asyncReadUpdate();
    // Takes the next received packet of this type and returns its data size; 0 if there is none. (No player ID
    // on the PS2.)
    int readPacket(int type, void* pData, int size);
    // Unnamed (see docs/unnamed_symbols.md).
    bool getQueuedChat(void* pData, int size);
    void pingServer(unsigned int address, int seconds); // descriptive name
    void updateReadQueue(); // see docs/unnamed_symbols.md
    void asyncWrite(void* pData, int size);
    void asyncWriteUpdate();
    // Sends a packet, or queues it; false when it could not be taken. (No player IDs on the PS2.)
    bool writePacket(int type, const void* pData, int size);
    void calcLatency();
    void setState(tGameComm state);
    void setCountdown(int ticks, int flags); // see docs/unnamed_symbols.md
    // Pauses the race or starts the unpause, and tells the other machine.
    void sendPauseCmd(bool pause);
    void update();
    // PSP name; out of line there, inlined on the PS2.
    bool networkGameActive() const { return mState == kGameComm_GameActive; }
    // PSP name; out of line there (0x42BE10), inlined on the PS2.
    bool disconnected() const { return mConnected == 0; }
    void syncGame();
    void syncWait();
    void updateTimeout();
    float getLatency();
    void setUnPauseTimer();
    void updateDisplayError();
    void displayError();
    void setCommError();
    // Per-tick watchdog for a stalled or lost session.
    void checkActive();
    void sendUnplugCmd();
    void sendControllerUnpluggedCmd(); // see docs/unnamed_symbols.md
    void sendChat(const char* text);
    void updateSyncPacket(int aitick, unsigned int checksum); // see docs/unnamed_symbols.md
    void updateMessageDisplay(); // see docs/unnamed_symbols.md
    void startOverlayTimeout(int seconds) { mOverlayTimeout = seconds * 60; } // PSP name
    bool isOverlayTimeout() const { return mOverlayTimeout == 0; }
    void stopPauseTimeout()
    {
        mPauseTimeout = -1;
        mOverlayTimeout = -1;
    }
    bool isPauseTimeout() const
    {
        bool result = false;
        if (mPauseTimeout == 0 || isOverlayTimeout()) {
            result = true;
        }
        return result;
    }

    // PS2 names are placed by the PSP member order: bools are 4 bytes and the player arrays have 2 entries.
    /* 0x000 */ bool mConnected;
    /* 0x004 */ bool mError;
    /* 0x008 */ int mDisplayError;
    /* 0x00C */ bool mDesync;
    /* 0x010 */ bool mLocalDisconnected;
    /* 0x014 */ bool mRemoteDisconnected;
    /* 0x018 */ bool mCommErrorWasSignificant;
    /* 0x01C */ tGameComm mStateOnCommError;
    /* 0x020 */ unsigned int mFlagsOnCommError; // setCommError packs the session flags into bits 0-10
    /* 0x024 */ int mCheating[2];
    /* 0x02C */ int Unknown02C; // set when the Unknown094 countdown runs out
    /* 0x030 */ bool mCommError;
    /* 0x034 */ int StartSec; // when the race started, in seconds (descriptive name)
    /* 0x038 */ int LocalEndSec; // when this machine disconnected, in seconds (descriptive name)
    /* 0x03C */ int RemoteEndSec; // when the other machine left, in seconds (descriptive name)
    /* 0x040 */ bool m_bInGame;
    /* 0x044 */ int mNumPlayers; // descriptive name
    /* 0x048 */ bool mAlone;
    // The next three are placed by the PSP statement order in sendPauseCmd (PSP per-player arrays).
    /* 0x04C */ int mPauseCount[2];
    /* 0x054 */ int mUnplugCount[2]; // per player: the controller-unplugged commands sent and received; checkErrors flags a player at 3 (descriptive name)
    /* 0x05C */ int mSyncInputDelay;
    /* 0x060 */ int mWaitingTimer;
    /* 0x064 */ int mOverlayTimeout; // PSP 0x9C
    /* 0x068 */ int mPauseTimeout;
    /* 0x06C */ int mChannel; // the comm system channel (descriptive name)
    /* 0x070 */ tGameComm mState;
    /* 0x074 */ bool mPauseMenu[2];
    /* 0x07C */ bool mGameStartGate;
    /* 0x080 */ bool mRaceInProgress;
    /* 0x084 */ bool mWaitingMessage;
    /* 0x088 */ bool mRemoteExitGame;
    /* 0x08C */ bool mRemoteEndGame;
    /* 0x090 */ int Unknown090; // bit 9 of mFlagsOnCommError
    /* 0x094 */ int Unknown094; // a countdown (see checkErrors); syncWait clears it after the wait
    /* 0x098 */ int mMessageDisplay; // PSP name (0xB4): 0 none, 1 other player paused, 2 waiting
    /* 0x09C */ int mPingResult; // reported as PINGRSLT; cleared by cOVState_PAUSE_ONLINE_ERROR::onUpdate when the ping times out (descriptive name)
    /* 0x0A0 */ bool mLocalFinishedRace;
    /* 0x0A4 */ bool mRemoteFinishedRace;
    /* 0x0A8 */ int mStallThreshold; // PSP name (0xC4, per player there): frames without input from the other machine
    /* 0x0AC */ bool mLoading; // when set, updateDisplayError does nothing
    /* 0x0B0 */ float mStallTimer; // PSP name (0xD8, per player there); checkErrors reports an error at 3600.0f
    /* 0x0B4 */ int mStallCount; // PSP name (0xE8, per player there); checkActive counts it each time mStallThreshold reaches 10
    // The ping requests (descriptive names).
    /* 0x0B8 */ int mNumPings;
    /* 0x0BC */ int mPingDelay; // frames until the next ping request (descriptive name)
    /* 0x0C0 */ unsigned int mPingAddress;
    /* 0x0C4 */ int mPingIDs[4];
    /* 0x0D4 */ unsigned int mAIRandSeed[6]; // the AI random seed that syncGame saves and restores
    /* 0x0EC */ tSyncSettings mSync[2]; // [0] is the host's, [1] the client's (descriptive names)
    /* 0x114 */ float mNetLatency[2];
    /* 0x11C */ float mLatency;
    /* 0x120 */ int mNumSamples;
    /* 0x124 */ char* mAsyncReadData; // 0 once the asynchronous read is done
    /* 0x128 */ int mAsyncReadSize;
    /* 0x12C */ char* mAsyncWriteData; // 0 once the asynchronous write is done
    /* 0x130 */ int mAsyncWriteSize;
    /* 0x134 */ tGameCommPacket* mPacketCache; // placed by the PSP destructor order
    /* 0x138 */ int mPingTimer; // descriptive name
    /* 0x13C */ int mPingReplied; // descriptive name
    /* 0x140 */ ProtoPingRefT* mPing; // descriptive name
    /* 0x144 */ tGameCommQueue mReadQueue[4]; // by packet type (the PSP has a player dimension too)
    /* 0x364 */ tGameCommQueue mWriteQueue;
    /* 0x3EC */ char* mBEBuffer; // placed by the PSP destructor order
    /* 0x3F0 */ int mSyncDataSize; // descriptive name
    /* 0x3F4 */ bool mSyncWaitComplete;
    /* 0x3F8 */ int mUnPauseFlag;
    /* 0x3FC */ int mUnPauseTimer; // PSP 0xC40
    // PSP names. The PSP's per-player arrays are [0] this machine, [1] the other one here; the checksum buffer's
    // player index comes first on the PS2 (the PSP has mCheckSumBuffer[60][4]).
    /* 0x400 */ int mCheckSumSent; // set once this machine has sent its checksum, until the answer arrives
    /* 0x404 */ int mCheckSumReceived; // set when a checksum arrives (command 4)
    /* 0x408 */ int mAITick[2]; // the AI tick of the checksum last sent, and of the one last received
    /* 0x410 */ unsigned int mCheckSumBuffer[2][60]; // the checksums sent and received, one per second

    static cGameComm* mGameComm; // PSP name
};

// The session (PSP name: a static inline in the PSP build, one copy per unit that calls it).
static inline cGameComm* GameComm()
{
    return cGameComm::mGameComm;
}


// Out-of-line copies in inline/game_244240 (#pragma implementation).

inline void cGameComm::stopSyncInput()
{
    m_bInGame = false;
}

#endif /* NETWORK_GAMECOMM_H */
