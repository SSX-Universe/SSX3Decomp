#include "common.h"
#include "realmem.h"
#include "bx/memman.h"
#include "network/gamecomm.h"
#include "online/lobbyman.h"
#include "network/commsystem.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "fe/ovstates.h"
#include "ui/uiengine.h"
#include "ui/uistate.h"
#include "ai/ai.h"
#include "eamath.h"
#include "be/be.h"
#include "be/beintnetwork.h"
#include "be/beintplayer.h"
#include "be/berules.h"
#include "bx/bxutil.h"
#include "main/gamemode.h"
#include <string.h>
#include "thread.h"
#include "scripter/ssxscriptengine.h"
#include "fe/felocale.h"
#include "util/bxustr.h"
#include "realmem.h"

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A2EF0[] = "hud";
#endif

INCLUDE_ASM("network/gamecomm", construct__9cGameCommii);
#ifdef SKIP_ASM
void cGameComm::construct(int playerID, int numPlayers)
{
    mGameComm = new ("cGameComm", 0x20000000, 0) cGameComm(playerID, numPlayers);
}
#endif

INCLUDE_ASM("network/gamecomm", destroy__9cGameComm);
#ifdef SKIP_ASM
void cGameComm::destroy()
{
    if (mGameComm) {
        delete mGameComm;
        mGameComm = 0;
    }
}
#endif

INCLUDE_ASM("network/gamecomm", __9cGameCommii);
#ifdef SKIP_ASM
cGameComm::cGameComm(int playerID, int numPlayers)
{
    mChannel = playerID;
    mNumPlayers = numPlayers;
    setState(kGameComm_Init);
    mSyncDataSize = static_cast<cBENetworkInterface*>(SSXApp->BE->getInterface(kInt_Network))->getSyncDataSize();
    mWaitingTimer = 30;
    mConnected = true;
    mBEBuffer = 0;
    m_bInGame = true;
    mCheating[0] = 0;
    mCheating[1] = 0;
    mSyncInputDelay = 0;
    Unknown02C = 0;
    mOverlayTimeout = -1;
    mAlone = false;
    mGameStartGate = false;
    mRaceInProgress = false;
    mWaitingMessage = false;
    mCommError = false;
    mCommErrorWasSignificant = false;
    Unknown094 = 0;
    mRemoteExitGame = false;
    mRemoteEndGame = false;
    Unknown090 = 0;
    mPingResult = 1;
    mPauseTimeout = -1;
    mLoading = true;
    mLocalFinishedRace = false;
    mRemoteFinishedRace = false;
    mStallTimer = 0;
    mStallThreshold = 0;
    mMessageDisplay = 0;
    mPauseCount[0] = 0;
    mPauseCount[1] = 0;
    mUnplugCount[0] = 0;
    mUnplugCount[1] = 0;
    mAsyncReadData = 0;
    mAsyncWriteData = 0;
    mAsyncReadSize = 0;
    mNetLatency[0] = SSXApp->TimerPeriod;
    mNetLatency[1] = SSXApp->TimerPeriod;
    mLatency = SSXApp->TimerPeriod;
    mNumSamples = 3;
    mError = false;
    mDisplayError = 0;
    mLocalDisconnected = false;
    mRemoteDisconnected = false;
    mPacketCache = 0;
    mPauseMenu[0] = false;
    mPauseMenu[1] = false;
    mSyncWaitComplete = false;
    mDesync = false;
    mUnPauseFlag = 0;
    mUnPauseTimer = 0;
    mStallCount = 0;
    mNumPings = 0;
    mPingDelay = 0;
    mPingAddress = 0;
    for (int i = 3; i >= 0; i--) {
        mPingIDs[i] = 0;
    }
    StartSec = SSXApp->TimerTick / SSXApp->TimerHz;
    LocalEndSec = 0;
    RemoteEndSec = 0;
    mPingTimer = 0;
    mPing = 0;
    mPingReplied = 0;
    for (int i = 0; i < 4; i++) {
        tGameCommQueue* queue = &mReadQueue[i];
        queue->mHead = 0;
        queue->mTail = 0;
        MEM_fill(queue->mQueue, 0, sizeof(queue->mQueue));
    }
    mWriteQueue.mHead = 0;
    mWriteQueue.mTail = 0;
    MEM_fill(mWriteQueue.mQueue, 0, sizeof(mWriteQueue.mQueue));
    mCheckSumSent = 0;
    mCheckSumReceived = 0;
    mAITick[0] = -1;
    mAITick[1] = -1;
    MEM_fill(mCheckSumBuffer[0], 0, sizeof(mCheckSumBuffer[0]));
    MEM_fill(mCheckSumBuffer[1], 0, sizeof(mCheckSumBuffer[1]));
    mPing = ProtoPingCreate();
}
#endif

INCLUDE_ASM("network/gamecomm", _$_9cGameComm);
#ifdef SKIP_ASM
// Returns every packet still held and closes the ping connection.
cGameComm::~cGameComm()
{
    delete[] mBEBuffer;
    if (mPacketCache) {
        freePacket(mPacketCache);
    }
    for (int i = 0; i < 4; i++) {
        while (mReadQueue[i].top()) {
            freePacket(mReadQueue[i].pop());
        }
    }
    if (mPing) {
        ProtoPingDestroy(mPing);
        mPing = 0;
    }
}
#endif

INCLUDE_RODATA("network/gamecomm", D_00480448);

INCLUDE_RODATA("network/gamecomm", jtbl_00480460);

INCLUDE_RODATA("network/gamecomm", D_00480478);

INCLUDE_RODATA("network/gamecomm", D_00480488);

INCLUDE_RODATA("network/gamecomm", D_00480498);

INCLUDE_RODATA("network/gamecomm", D_004804A8);

INCLUDE_RODATA("network/gamecomm", D_004804B8);

INCLUDE_ASM("network/gamecomm", setState__9cGameComm9tGameComm);
#ifdef SKIP_ASM
void cGameComm::setState(tGameComm state)
{
    switch (state) {
    case kGameComm_GameActive:
        calcLatency();
        setCountdown(3600, 0);
        clearDiscTrayOpened();
        break;
    case kGameComm_GameOver:
        mWaitingMessage = false;
        mPauseMenu[1] = false;
        break;
    case kGameComm_SendSettings:
    case kGameComm_RecvSettings:
    case kGameComm_SendBE:
    case kGameComm_RecvBE:
    case kGameComm_SendLatency:
    case kGameComm_RecvLatency:
    case kGameComm_InitGameActive:
        setCountdown(1800, 0);
        break;
    case kGameComm_SendSettingsWait:
    case kGameComm_RecvSettingsWait:
    case kGameComm_SendBEWait:
    case kGameComm_RecvBEWait:
    case kGameComm_SendLatencyWait:
    case kGameComm_RecvLatencyWait:
        break;
    }
    mState = state;
}
#endif

INCLUDE_ASM("network/gamecomm", update__9cGameComm);
#ifdef SKIP_ASM
// "SSXPingServer" (defined in online/lobbyman).
extern const char D_00481380[];

// Once a frame: collects the server ping replies, runs the queues and error checks, then steps the session
// set-up state machine. The two machines walk the states in mirrored order (mNumPlayers set: the first table).
void cGameComm::update()
{
    if (mPingTimer > 0) {
        char data[0x100];
        ProtoPingResponseT response;
        int length;

        mPingTimer--;
        for (;;) {
            length = sizeof(data);
            if (!ProtoPingResponse(mPing, data, &length, &response)) {
                break;
            }
            if (strncmp(data, D_00481380, 0xD) == 0) {
                for (int i = 0; i < mNumPings; i++) {
                    if (mPingIDs[i] == response.Unknown08) {
                        mPingTimer = 0;
                        mPingReplied = 1;
                        break;
                    }
                }
                if (mPingTimer <= 0) {
                    break;
                }
            }
        }
        if (mPingTimer > 0 && mNumPings < 4) {
            if (mPingDelay > 0) {
                mPingDelay--;
            } else {
                mPingIDs[mNumPings++] = ProtoPingRequestServer(mPing, mPingAddress, D_00481380, 0xE);
                mPingDelay = 4;
            }
        }
    }
    mStallTimer -= 0.15f;
    if (mStallTimer < 0.0f) {
        mStallTimer = 0.0f;
    }
    if (mUnPauseTimer > 0) {
        mUnPauseTimer--;
    }
    updateMessageDisplay();
    updateTimeout();
    if (checkErrors()) {
        return;
    }
    updateReadQueue();
    updateWriteQueue();
    asyncReadUpdate();
    asyncWriteUpdate();
    updateCmdQueue();
    if (checkErrors()) {
        return;
    }
    cBENetworkInterface* network = static_cast<cBENetworkInterface*>(SSXApp->getBE()->getInterface(kInt_Network));
    if (mNumPlayers) {
        switch (mState) {
        case kGameComm_Init:
            setState(kGameComm_SendSettings);
            break;
        case kGameComm_SendSettings:
            asyncWrite(mAIRandSeed, 0x2C);
            setState(kGameComm_SendSettingsWait);
            break;
        case kGameComm_SendSettingsWait:
            if (asyncWriteComplete()) {
                setState(kGameComm_RecvSettings);
            }
            break;
        case kGameComm_RecvSettings:
            asyncRead(&mSync[1], sizeof(mSync[1]));
            setState(kGameComm_RecvSettingsWait);
            break;
        case kGameComm_RecvSettingsWait:
            if (asyncReadComplete()) {
                setState(kGameComm_SendBE);
            }
            break;
        case kGameComm_SendBE:
            network->getSyncData(0, mBEBuffer);
            asyncWrite(mBEBuffer, mSyncDataSize);
            setState(kGameComm_SendBEWait);
            break;
        case kGameComm_SendBEWait:
            if (asyncWriteComplete()) {
                setState(kGameComm_RecvBE);
            }
            break;
        case kGameComm_RecvBE:
            asyncRead(mBEBuffer, mSyncDataSize);
            setState(kGameComm_RecvBEWait);
            break;
        case kGameComm_RecvBEWait:
            if (asyncReadComplete()) {
                network->setSyncData(1, mBEBuffer);
                setState(kGameComm_SendLatency);
            }
            break;
        case kGameComm_SendLatency:
            mNetLatency[0] = cCommSystem::mCommSystem->getLatency(mChannel);
            asyncWrite(&mNetLatency[0], 4);
            setState(kGameComm_SendLatencyWait);
            break;
        case kGameComm_SendLatencyWait:
            if (asyncWriteComplete()) {
                setState(kGameComm_RecvLatency);
            }
            break;
        case kGameComm_RecvLatency:
            asyncRead(&mNetLatency[1], 4);
            setState(kGameComm_RecvLatencyWait);
            break;
        case kGameComm_RecvLatencyWait:
            if (asyncReadComplete()) {
                setState(kGameComm_InitGameActive);
            }
            break;
        case kGameComm_InitGameActive:
            setState(kGameComm_GameActive);
            break;
        case kGameComm_GameActive:
            checkActive();
            break;
        case kGameComm_GameOver:
            break;
        }
    } else {
        switch (mState) {
        case kGameComm_Init:
            setState(kGameComm_RecvSettings);
            break;
        case kGameComm_RecvSettings:
            asyncRead(mAIRandSeed, 0x2C);
            setState(kGameComm_RecvSettingsWait);
            break;
        case kGameComm_RecvSettingsWait:
            if (asyncReadComplete()) {
                setState(kGameComm_SendSettings);
            }
            break;
        case kGameComm_SendSettings:
            asyncWrite(&mSync[1], sizeof(mSync[1]));
            setState(kGameComm_SendSettingsWait);
            break;
        case kGameComm_SendSettingsWait:
            if (asyncWriteComplete()) {
                setState(kGameComm_RecvBE);
            }
            break;
        case kGameComm_RecvBE:
            asyncRead(mBEBuffer, mSyncDataSize);
            setState(kGameComm_RecvBEWait);
            break;
        case kGameComm_RecvBEWait:
            if (asyncReadComplete()) {
                network->setSyncData(0, mBEBuffer);
                setState(kGameComm_SendBE);
            }
            break;
        case kGameComm_SendBE:
            network->getSyncData(1, mBEBuffer);
            asyncWrite(mBEBuffer, mSyncDataSize);
            setState(kGameComm_SendBEWait);
            break;
        case kGameComm_SendBEWait:
            if (asyncWriteComplete()) {
                setState(kGameComm_RecvLatency);
            }
            break;
        case kGameComm_RecvLatency:
            asyncRead(&mNetLatency[0], 4);
            setState(kGameComm_RecvLatencyWait);
            break;
        case kGameComm_RecvLatencyWait:
            if (asyncReadComplete()) {
                setState(kGameComm_SendLatency);
            }
            break;
        case kGameComm_SendLatency:
            mNetLatency[1] = cCommSystem::mCommSystem->getLatency(mChannel);
            asyncWrite(&mNetLatency[1], 4);
            setState(kGameComm_SendLatencyWait);
            break;
        case kGameComm_SendLatencyWait:
            if (asyncWriteComplete()) {
                setState(kGameComm_InitGameActive);
            }
            break;
        case kGameComm_InitGameActive:
            setState(kGameComm_GameActive);
            break;
        case kGameComm_GameActive:
            checkActive();
            break;
        case kGameComm_GameOver:
            break;
        }
    }
}
#endif

INCLUDE_ASM("network/gamecomm", localDisconnected__9cGameCommb);
#ifdef SKIP_ASM
void cGameComm::localDisconnected(bool force)
{
    if ((force || (!mError && mState < kGameComm_GameOver)) && LocalEndSec == 0) {
        LocalEndSec = SSXApp->TimerTick / SSXApp->TimerHz;
    }
    mConnected = false;
    mRaceInProgress = false;
    mPauseMenu[1] = false;
    mLocalDisconnected = true;
}
#endif

INCLUDE_ASM("network/gamecomm", setCommError__9cGameComm);
#ifdef SKIP_ASM
// Records the session's state at the first communication error.
void cGameComm::setCommError()
{
    if (!mCommError) {
        mCommError = true;
        bool& significant = mCommErrorWasSignificant;
        bool isSignificant = false;
        if (!mLocalFinishedRace || !mRemoteFinishedRace) {
            // An int local for the test gives retail's slti and movn.
            int lateState = mState >= kGameComm_GameOver;
            if (!lateState) {
                isSignificant = true;
            }
        }
        significant = isSignificant;
        mStateOnCommError = mState;
        mFlagsOnCommError = mLocalFinishedRace | (mRemoteFinishedRace << 1) | (mLocalDisconnected << 2)
            | (mRemoteDisconnected << 3) | (mGameStartGate << 4) | (mRaceInProgress << 5) | (mAlone << 6)
            | (mRemoteExitGame << 7) | (mRemoteEndGame << 8) | (Unknown090 << 9) | (mLoading << 10);
    }
}
#endif

INCLUDE_ASM("network/gamecomm", updateTimeout__9cGameComm);
#ifdef SKIP_ASM
// Counts the overlay and pause timeouts down. The overlay one waits while both players are in the pause menu.
void cGameComm::updateTimeout()
{
    if (!mDisplayError && !mAlone && !(mError && mRaceInProgress)) {
        if (mOverlayTimeout > 0 && !(mPauseMenu[0] && mPauseMenu[1])) {
            mOverlayTimeout--;
        }
        if (mPauseTimeout > 0) {
            mPauseTimeout--;
        }
    }
}
#endif

INCLUDE_ASM("network/gamecomm", checkErrors__9cGameComm);
#ifdef SKIP_ASM
// Shows the pending error, or looks for a new one: a channel error, a player flagged by one of the counters,
// a 3600.0f limit or a countdown running out. Returns true when there is an error to deal with.
bool cGameComm::checkErrors()
{
    if (mDisplayError > 0) {
        updateDisplayError();
        return true;
    }
    if (mError) {
        return true;
    }
    if (mRemoteEndGame) {
        displayError();
        return true;
    }
    if (cCommSystem::mCommSystem->getError(mChannel)) {
        setCommError();
        displayError();
        return true;
    }
    if (mUnplugCount[0] >= 3) {
        mCheating[0] = 3;
        displayError();
        return true;
    }
    if (mPauseCount[0] >= 6) {
        mCheating[0] = 2;
        displayError();
        return true;
    }
    if (mUnplugCount[1] >= 3) {
        mCheating[1] = 3;
        displayError();
        return true;
    }
    if (mPauseCount[1] >= 6) {
        mCheating[1] = 2;
        displayError();
        return true;
    }
    if (mStallTimer >= 3600.0f) {
        setCommError();
        displayError();
        return true;
    }
    if (Unknown094 > 0 && --Unknown094 <= 0) {
        Unknown02C = 1;
        setCommError();
        displayError();
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("network/gamecomm", displayError__9cGameComm);
#ifdef SKIP_ASM
// Starts the network error: closes the connection and counts down to the error overlay, once.
void cGameComm::displayError()
{
    mWaitingMessage = false;
    mPauseMenu[1] = false;
    mUnPauseFlag = 0;
    mUnPauseTimer = 0;
    if (!mError) {
        if (!mDesync && !mCheating[0] && (!mCommError || mRemoteExitGame) && !mLocalFinishedRace
            && mRaceInProgress) {
            if (SSXApp->getGame()->ControllerUnplugged) {
                mCheating[0] = 4;
            }
        }
        if (VoipMan) {
            voipStop(VoipMan);
        }
        updateMessageDisplay();
        m_bInGame = false;
        mError = true;
        mConnected = false;
        mDisplayError = 1;
        updateDisplayError();
    }
}
#endif

INCLUDE_ASM("network/gamecomm", updateDisplayError__9cGameComm);
#ifdef SKIP_ASM
// Counts down to the network error overlay. It waits while a UI state of another mode than 5 is current.
void cGameComm::updateDisplayError()
{
    if (mLoading || mDisplayError <= 0) {
        return;
    }
    cUIEngine* ui = SSXApp->getGame()->getUI();
    if (ui == 0 || ui->getStateStack() == 0) {
        return;
    }
    cUIState* state = ui->getStateStack()->getCurrentState();
    if (state != 0 && state->getMode() != cUIState::kUPDATE) {
        return;
    }
    if (--mDisplayError <= 0) {
        cOVStateManager::triggerOverlay(kOVSTATE_PAUSE_ONLINE_ERROR);
        // The PS2 network error state: one more than the PSP kPauseState_NetworkError.
        cPauseState::push(kPauseState_Num);
    }
}
#endif

INCLUDE_ASM("network/gamecomm", checkActive__9cGameComm);
#ifdef SKIP_ASM
void cGameComm::checkActive()
{
    if (mCheating[0]) {
        return;
    }
    if (!mPauseMenu[0]) {
        if (mGameStartGate) {
            if (!mPauseMenu[1] && mUnPauseTimer <= 0) {
                mStallThreshold++;
                mWaitingTimer++;
                tAIState state = SSXApp->getGame()->getAI()->getAIState();
                if (state == AIS_Countdown || state == AIS_Race) {
                    if (mStallThreshold >= 10) {
                        mStallTimer += 1.0f;
                    }
                    if (mStallThreshold == 10) {
                        mStallCount++;
                    }
                }
            }
            if (mWaitingTimer == 60) {
                mWaitingMessage = true;
            }
        }
        if (mRaceInProgress) {
            if (!mDesync) {
                if (!mPauseMenu[1]) {
                    mSyncInputDelay++;
                }
                if (mSyncInputDelay >= 1800) {
                    Unknown02C = 1;
                    setCommError();
                    displayError();
                    return;
                }
            } else {
                setCommError();
                displayError();
                return;
            }
        }
    }
    if (gDiscTrayOpened) {
        mCheating[0] = 1;
        displayError();
    }
}
#endif

INCLUDE_ASM("network/gamecomm", readPacket__9cGameCommiPvi);
#ifdef SKIP_ASM
int cGameComm::readPacket(int type, void* pData, int size)
{
    if (mError) {
        return 0;
    }
    updateReadQueue();
    tGameCommQueue& queue = mReadQueue[type];
    if (!queue.empty()) {
        tGameCommPacket* packet = queue.mQueue[queue.mTail++ % 32];
        int dataSize = packet->mHeader.mSize - sizeof(tGameCommHeader);
        MEM_copy(pData, packet->mData, dataSize);
        freePacket(packet);
        if (type == 0) {
            mSyncInputDelay = 0;
            mWaitingTimer = 0;
            mStallThreshold = 0;
            mWaitingMessage = false;
        }
        if (Unknown094 > 0) {
            setCountdown(0x708, 0);
        }
        return dataSize;
    }
    return 0;
}
#endif

INCLUDE_ASM("network/gamecomm", updateReadQueue__9cGameComm);
#ifdef SKIP_ASM
// Moves the packets the comm system has received into their queues, until one doesn't fit.
void cGameComm::updateReadQueue()
{
    while (!mError) {
        if (!mPacketCache) {
            mPacketCache = allocPacket();
            if (!cCommSystem::mCommSystem->readPacket(mChannel, mPacketCache, 0xF0)) {
                delete mPacketCache;
                mPacketCache = 0;
                break;
            }
        }
        tGameCommQueue& queue = mReadQueue[mPacketCache->mHeader.mType];
        if (queue.full()) {
            break;
        }
        queue.push(mPacketCache);
        mPacketCache = 0;
    }
}
#endif

INCLUDE_ASM("network/gamecomm", updateWriteQueue__9cGameComm);
#ifdef SKIP_ASM
// Sends the queued packets, oldest first, until the comm system refuses one or there is an error.
void cGameComm::updateWriteQueue()
{
    while (mWriteQueue.mTail != mWriteQueue.mHead) {
        if (mError) {
            return;
        }
        tGameCommPacket* packet =
            mWriteQueue.mTail < mWriteQueue.mHead ? mWriteQueue.mQueue[mWriteQueue.mTail % 32] : 0;
        if (!cCommSystem::mCommSystem->writePacket(mChannel, packet, packet->mHeader.mSize)) {
            break;
        }
        mWriteQueue.mTail++;
        freePacket(packet);
    }
}
#endif

INCLUDE_ASM("network/gamecomm", writePacket__9cGameCommiPCvi);
#ifdef SKIP_ASM
// Sends at once when nothing is queued; otherwise, or if the comm system refuses it, queues a copy.
bool cGameComm::writePacket(int type, const void* pData, int size)
{
    if (mError) {
        return false;
    }
    updateWriteQueue();
    tGameCommPacket packet;
    packet.mHeader.mType = type;
    packet.mHeader.mPlayerID = 0;
    packet.mHeader.mSize = size + sizeof(tGameCommHeader);
    MEM_copy(packet.mData, pData, size);
    if (mWriteQueue.empty()
        && cCommSystem::mCommSystem->writePacket(mChannel, &packet, packet.mHeader.mSize)) {
        return true;
    }
    tGameCommPacket* queued = allocPacket();
    MEM_copy(queued, &packet, packet.mHeader.mSize);
    mWriteQueue.mQueue[mWriteQueue.mHead++ % 32] = queued;
    return true;
}
#endif

INCLUDE_ASM("network/gamecomm", updateCmdQueue__9cGameComm);
#ifdef SKIP_ASM
// Handles the commands the other machine (player 1) sent.
void cGameComm::updateCmdQueue()
{
    tGameCmdPacket packet;
    while (readPacket(3, &packet, sizeof(packet))) {
        switch (packet.Cmd) {
        case 0: // pause
            if (!mGameStartGate) {
                setCountdown(0xE4C, 1);
            } else {
                mUnPauseFlag = 1;
            }
            mPauseMenu[1] = true;
            mSyncInputDelay = 0;
            mPauseCount[1]++;
            mUnPauseTimer = 0;
            break;
        case 1: // unpause
            mSyncInputDelay = 0;
            mPauseMenu[1] = false;
            if (mPauseMenu[0] && mOverlayTimeout > 0) {
                mOverlayTimeout = 0x4B0;
            }
            mUnPauseFlag = 0;
            mWaitingTimer = 0;
            mWaitingMessage = false;
            if (!mGameStartGate) {
                setCountdown(0x708, 0);
            } else {
                setUnPauseTimer();
            }
            break;
        case 3:
            mSyncWaitComplete = true;
            break;
        case 5: // the other machine left
            mRemoteExitGame = true;
            if (!RemoteEndSec) {
                cAppMan* app = SSXApp; // retail reads -0x848(gp) = SSXApp, not cAppMan::TheAppMan
                RemoteEndSec = app->TimerTick / app->TimerHz;
            }
            mPauseMenu[1] = false;
            mConnected = false;
            mRemoteDisconnected = true;
            if (!mError && mState < kGameComm_GameOver) {
                mRemoteEndGame = true;
            }
            break;
        case 2:
            mUnplugCount[1]++;
            break;
        case 4: // a checksum to compare
            mCheckSumReceived = 1;
            mAITick[1] = packet.AITick;
            mCheckSumBuffer[1][(packet.AITick / 60) % 60] = packet.CheckSum;
            break;
        }
    }
}
#endif

INCLUDE_ASM("network/gamecomm", getQueuedChat__9cGameCommPvi);
#ifdef SKIP_ASM
bool cGameComm::getQueuedChat(void* pData, int size)
{
    return readPacket(1, pData, size) > 0;
}
#endif

INCLUDE_ASM("network/gamecomm", allocPacket__9cGameComm);
#ifdef SKIP_ASM
tGameCommPacket* cGameComm::allocPacket()
{
    return new ("tGameCommPacket", 0x20000000, 0) tGameCommPacket;
}
#endif

INCLUDE_ASM("network/gamecomm", freePacket__9cGameCommP15tGameCommPacket);
#ifdef SKIP_ASM
void cGameComm::freePacket(tGameCommPacket* packet)
{
    delete packet;
}
#endif

INCLUDE_ASM("network/gamecomm", asyncReadComplete__C9cGameComm);
#ifdef SKIP_ASM
bool cGameComm::asyncReadComplete() const
{
    return mAsyncReadData == 0;
}
#endif

INCLUDE_ASM("network/gamecomm", asyncRead__9cGameCommPvi);
#ifdef SKIP_ASM
// Starts an asynchronous read.
void cGameComm::asyncRead(void* pData, int size)
{
    mAsyncReadData = static_cast<char*>(pData);
    mAsyncReadSize = size;
}
#endif

INCLUDE_ASM("network/gamecomm", asyncReadUpdate__9cGameComm);
#ifdef SKIP_ASM
// Fills the asynchronous read from the packets of type 2, at most a packet's data at a time.
void cGameComm::asyncReadUpdate()
{
    while (mAsyncReadData != 0) {
        int size = mAsyncReadSize <? 236;
        if (!readPacket(2, mAsyncReadData, size)) {
            break;
        }
        mAsyncReadData += size;
        mAsyncReadSize -= size;
        if (mAsyncReadSize <= 0) {
            mAsyncReadData = 0;
            mAsyncReadSize = 0;
        }
    }
}
#endif

INCLUDE_ASM("network/gamecomm", asyncWriteComplete__C9cGameComm);
#ifdef SKIP_ASM
bool cGameComm::asyncWriteComplete() const
{
    return mAsyncWriteData == 0;
}
#endif

INCLUDE_ASM("network/gamecomm", asyncWrite__9cGameCommPvi);
#ifdef SKIP_ASM
// Starts an asynchronous write. asyncWriteComplete tests mAsyncWriteData.
void cGameComm::asyncWrite(void* pData, int size)
{
    mAsyncWriteData = static_cast<char*>(pData);
    mAsyncWriteSize = size;
}
#endif

INCLUDE_ASM("network/gamecomm", asyncWriteUpdate__9cGameComm);
#ifdef SKIP_ASM
// Sends the next piece of the asynchronous write once nothing is waiting to go out.
void cGameComm::asyncWriteUpdate()
{
    if (mAsyncWriteData && mWriteQueue.empty()) {
        int size = mAsyncWriteSize;
        if (size > 236) { // sizeof(tGameCommPacket::mData)
            size = 236;
        }
        if (writePacket(2, mAsyncWriteData, size)) { // packet type 2: asynchronous data
            mAsyncWriteData += size;
            mAsyncWriteSize -= size;
            if (mAsyncWriteSize <= 0) {
                mAsyncWriteData = 0;
                mAsyncWriteSize = 0;
            }
        }
    }
}
#endif

INCLUDE_ASM("network/gamecomm", calcLatency__9cGameComm);
#ifdef SKIP_ASM
// The larger of the two players' network latencies, but at least one timer tick.
// The g++ maximum operator (>?) gives the retail max.s register order; EA::Math::fMax swaps them.
void cGameComm::calcLatency()
{
    mLatency = mNetLatency[1] >? mNetLatency[0];
    if (mLatency < SSXApp->TimerPeriod) {
        mLatency = SSXApp->TimerPeriod;
    }
}
#endif

INCLUDE_ASM("network/gamecomm", getLatency__9cGameComm);
#ifdef SKIP_ASM
float cGameComm::getLatency()
{
    return cCommSystem::mCommSystem->getLatency(mChannel) + mNumSamples * SSXApp->TimerPeriod;
}
#endif

INCLUDE_ASM("network/gamecomm", pingServer__9cGameCommUii);
#ifdef SKIP_ASM
// Pings the server unless a ping is still being waited for.
void cGameComm::pingServer(unsigned int address, int seconds)
{
    if (mPingTimer <= 0) {
        mNumPings = 0;
        mPingAddress = address;
        mPingIDs[mNumPings++] = ProtoPingRequestServer(mPing, address, D_00481380, 0xE);
        mPingDelay = 4;
        mPingTimer = seconds * 60;
        mPingReplied = 0;
    }
    if (!cCommSystem::mCommSystem->mBroadBand) {
        mPingReplied = 1;
    }
}
#endif

INCLUDE_ASM("network/gamecomm", syncGame__9cGameComm);
#ifdef SKIP_ASM
// Exchanges the session settings with the other machine and waits for the state machine to reach the end (state 14).
void cGameComm::syncGame()
{
    cBENetworkInterface* network =
        static_cast<cBENetworkInterface*>(SSXApp->BE->getInterface(kInt_Network));
    mBEBuffer = new ("bebuffer", 0x100, 0) char[mSyncDataSize];
    network->preInitBE();
    if (cBENetworkInterface::networkOpt.bIsHost) {
        MEM_fill(mSync[0].Version, 0, sizeof(mSync[0].Version));
        strncpy(mSync[0].Version, "NA_R_F004", 15);
        mSync[0].Broadband = cCommSystem::mCommSystem->mBroadBand;
        network->getSyncData(0, mBEBuffer);
        network->setSyncData(0, mBEBuffer);
    } else {
        cBERules::swapBraggingRights();
        MEM_fill(mSync[1].Version, 0, sizeof(mSync[1].Version));
        strncpy(mSync[1].Version, "NA_R_F004", 15);
        mSync[1].Broadband = cCommSystem::mCommSystem->mBroadBand;
        network->getSyncData(1, mBEBuffer);
        network->setSyncData(1, mBEBuffer);
        cBENewPlayerInterface* player =
            static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
        player->setPlayerCtrlID(1, player->getPlayerCtrlID(0));
        player->submit();
    }
    AIgetseed(mAIRandSeed);
    while (!networkGameActive() && !mError) {
        update();
        THREAD_yieldticks(1);
    }
    delete[] mBEBuffer;
    mNumSamples = 3;
    mBEBuffer = 0;
    if (!mError) {
        network->postInitBE();
        AIsetseed(mAIRandSeed);
        GMsrand(_AIrand());
        cBENetworkInterface::networkOpt.fLatency = mLatency;
        if (mSync[0].Broadband && mSync[1].Broadband) {
            mNumSamples = 2;
        }
        if (!mError && strncmp(mSync[0].Version, mSync[1].Version, 9)) {
            setCommError();
            displayError();
        }
    }
}
#endif

INCLUDE_ASM("network/gamecomm", syncWait__9cGameComm);
#ifdef SKIP_ASM
// Waits for the other machine's sync command (3 in a packet of type 3). The host sends its command before
// waiting, the other machine after.
void cGameComm::syncWait()
{
    cBENetworkInterface* network =
        static_cast<cBENetworkInterface*>(SSXApp->getBE()->getInterface(kInt_Network));
    if (network->getIsHost()) {
        char packet[12];
        packet[0] = 3;
        writePacket(3, packet, sizeof(packet));
    }
    setCountdown(3600, 0);
    while (!mSyncWaitComplete && !mError) {
        update();
        THREAD_yieldticks(1);
    }
    Unknown094 = 0;
    if (!mError && !network->getIsHost()) {
        char packet[12];
        packet[0] = 3;
        writePacket(3, packet, sizeof(packet));
    }
    mLoading = false;
}
#endif

INCLUDE_ASM("network/gamecomm", sendPauseCmd__9cGameCommb);
#ifdef SKIP_ASM
void cGameComm::sendPauseCmd(bool pause)
{
    if (!mError && mConnected) {
        tPauseCmd cmd;
        if (pause) {
            if (!mGameStartGate) {
                setCountdown(0xE4C, 1);
            } else {
                mUnPauseFlag = 1;
            }
            mPauseMenu[0] = true;
            cmd.mUnPause = 0;
            mPauseCount[0]++;
            mUnPauseTimer = 0;
            mSyncInputDelay = 0;
        } else {
            mPauseMenu[0] = false;
            cmd.mUnPause = 1;
            mUnPauseFlag = 0;
            mWaitingTimer = 0;
            mWaitingMessage = false;
            mSyncInputDelay = 0;
            if (!mGameStartGate) {
                setCountdown(0x708, 0);
            } else {
                setUnPauseTimer();
            }
        }
        writePacket(3, &cmd, sizeof(cmd));
    }
}
#endif

INCLUDE_ASM("network/gamecomm", setCountdown__9cGameCommii);
#ifdef SKIP_ASM
// Sets the countdown. Without flags, it is left alone while a pause menu is up before the start gate.
void cGameComm::setCountdown(int ticks, int flags)
{
    if (flags || (!mPauseMenu[1] && !mPauseMenu[0]) || mGameStartGate) {
        Unknown094 = ticks;
    }
}
#endif

INCLUDE_ASM("network/gamecomm", setUnPauseTimer__9cGameComm);
#ifdef SKIP_ASM
// Starts the three-second unpause countdown, unless the race can't be paused at this point.
void cGameComm::setUnPauseTimer()
{
    mUnPauseTimer = 0;
    cGame* game = SSXApp->getGame();
    if (game->mCurrentStateID != kGFSM_PreEvent && !mError && !mAlone && mConnected && mState < kGameComm_GameOver) {
        cAI* ai = game->getAI();
        if ((ai->getAIState() != AIS_Countdown || ai->getCountdownTicksLeft() <= 150) &&
            ai->getEndOfRaceTimer() <= 0 && !mPauseMenu[0] && !mPauseMenu[1]) {
            mUnPauseTimer = 180;
        }
    }
}
#endif

INCLUDE_ASM("network/gamecomm", setFinishRaceAlone__9cGameComm);
#ifdef SKIP_ASM
// Carries on with the race alone: no waiting message, and the other player's pause menu is closed.
void cGameComm::setFinishRaceAlone()
{
    mAlone = true;
    mWaitingMessage = false;
    mPauseMenu[1] = false;
}
#endif

INCLUDE_ASM("network/gamecomm", gameStartGate__9cGameComm);
#ifdef SKIP_ASM
// Opens the start gate unless the game is already over.
void cGameComm::gameStartGate()
{
    if (mState < kGameComm_GameOver) {
        Unknown094 = 0;
        mGameStartGate = true;
    }
}
#endif

INCLUDE_ASM("network/gamecomm", gameStartRace__9cGameComm);
#ifdef SKIP_ASM
void cGameComm::gameStartRace()
{
    if (mState < kGameComm_GameOver) {
        if (!BuddyMan::mBuddyMan) {
            BuddyMan::construct();
        }
        if (!BuddyMan::mBuddyMan->isConnected()) {
            BuddyMan::mBuddyMan->reconnect();
        }
        if (!BuddyMan::mBuddyMan) {
            LobbyMan::mLobbyMan->disconnect();
        }
        BuddyMan* buddy = BuddyMan::mBuddyMan;
        if (buddy) {
            buddy->setPresence(1, 9, LobbyMan::mLobbyMan->Unknown98, 0, 0);
        }
        StartSec = SSXApp->TimerTick / SSXApp->TimerHz;
        mRaceInProgress = true;
        Unknown094 = 0;
    }
}
#endif

INCLUDE_ASM("network/gamecomm", gameEnded__9cGameComm);
#ifdef SKIP_ASM
void cGameComm::gameEnded()
{
    mRaceInProgress = false;
    m_bInGame = false;
    if (mState < kGameComm_GameOver) {
        setState(kGameComm_GameOver);
    }
    if (LocalEndSec == 0) {
        LocalEndSec = SSXApp->TimerTick / SSXApp->TimerHz;
    }
    if (RemoteEndSec == 0) {
        RemoteEndSec = SSXApp->TimerTick / SSXApp->TimerHz;
    }
}
#endif

INCLUDE_ASM("network/gamecomm", gameExit__9cGameComm);
#ifdef SKIP_ASM
void cGameComm::gameExit()
{
    if (!BuddyMan::mBuddyMan) {
        BuddyMan::construct();
    }
    if (!BuddyMan::mBuddyMan->isConnected()) {
        BuddyMan::mBuddyMan->reconnect();
    }
    if (!BuddyMan::mBuddyMan) {
        LobbyMan::mLobbyMan->disconnect();
    }
    BuddyMan* buddy = BuddyMan::mBuddyMan;
    if (buddy) {
        buddy->setPresence(1, 0, 0, 0, 0);
    }
    sendUnplugCmd();
    gameEnded();
    cBENetworkInterface* network =
        static_cast<cBENetworkInterface*>(SSXApp->getBE()->getInterface(kInt_Network));
    if (!cBENetworkInterface::networkOpt.bIsHost) {
        network->copyProfile(1, 0);
        cBE::getBE()->getInterface(kInt_Stat)->discard();
    }
}
#endif

INCLUDE_ASM("network/gamecomm", sendUnplugCmd__9cGameComm);
#ifdef SKIP_ASM
// Named by the PSP member order (sendPauseCmd, sendUnplugCmd, sendChat). Sends command 5 unless the session
// has an error.
void cGameComm::sendUnplugCmd()
{
    if (!mError) {
        tGameCmdPacket packet;
        packet.Cmd = 5;
        writePacket(3, &packet, sizeof(packet));
    }
}
#endif

INCLUDE_ASM("network/gamecomm", sendControllerUnpluggedCmd__9cGameComm);
#ifdef SKIP_ASM
// Sends command 2 to the other machine while the session is connected and has no error.
void cGameComm::sendControllerUnpluggedCmd()
{
    if (!mError && mConnected) {
        tGameCmdPacket packet;
        packet.Cmd = 2;
        mUnplugCount[0]++;
        writePacket(3, &packet, sizeof(packet));
    }
}
#endif

INCLUDE_ASM("network/gamecomm", sendChat__9cGameCommPCc);
#ifdef SKIP_ASM
// Named by the PSP member order. Sends a text line (packet type 1) while connected with no error.
void cGameComm::sendChat(const char* text)
{
    if (!mError && mConnected) {
        writePacket(1, text, strlen(text) + 1);
    }
}
#endif

INCLUDE_ASM("network/gamecomm", updateMessageDisplay__9cGameComm);
#ifdef SKIP_ASM
// Shows or hides the HUD's network message: "other player paused" while the other machine is in its pause
// menu, "waiting for player" while this one waits. mMessageDisplay is the message shown (0 none, 1 paused, 2 waiting).
void cGameComm::updateMessageDisplay()
{
    unsigned short text[0x80];

    if (mWaitingMessage) {
        mWaitingTimer = 0;
    }
    cUIEngine* ui = SSXApp->getGame()->getUI();
    if (ui == 0) {
        return;
    }
    cUIState* hud = ui->getStateStack()->findState(GetHashValue32("hud"));
    if (hud == 0) {
        return;
    }
    if (mPauseMenu[1]) {
        strcpy(text, SSXApp->getFELocale()->getString("kT_POPUPCMNOtherPauseMenu"));
    } else {
        strcpy(text, SSXApp->getFELocale()->getString("kT_OVRCMNWaitPlayer"));
    }
    switch (mMessageDisplay) {
    case 0:
        if (!mPauseMenu[0]) {
            if (mPauseMenu[1]) {
                tAIState state = SSXApp->getGame()->getAI()->getAIState();
                if (state == AIS_Countdown || state == AIS_Race || ScriptEngine->IsNISActive()) {
                    hud->handleEvent(0xE, text);
                    mMessageDisplay = 1;
                }
            } else if (mWaitingMessage) {
                hud->handleEvent(0xE, text);
                mMessageDisplay = 2;
            }
        }
        break;
    case 2:
        if (mPauseMenu[0]) {
            hud->handleEvent(0xF, 0);
            mMessageDisplay = 0;
        } else if (mPauseMenu[1]) {
            hud->handleEvent(0xE, text);
            mMessageDisplay = 1;
        } else if (!mWaitingMessage) {
            hud->handleEvent(0xF, 0);
            mMessageDisplay = 0;
        } else if (mUnPauseTimer > 0) {
            hud->handleEvent(0xF, 0);
            mMessageDisplay = 0;
        }
        break;
    case 1:
        if (SSXApp->getGame()->getCurrentState() == kGFSM_PreEvent && !ScriptEngine->IsNISActive()) {
            hud->handleEvent(0xF, 0);
            mMessageDisplay = 0;
        } else if (!mPauseMenu[1] || mPauseMenu[0]) {
            hud->handleEvent(0xF, 0);
            mMessageDisplay = 0;
        }
        break;
    default:
        hud->handleEvent(0xF, 0);
        mMessageDisplay = 0;
        break;
    }
}
#endif

INCLUDE_ASM("network/gamecomm", updateSyncPacket__9cGameCommiUi);
#ifdef SKIP_ASM
// Called once a second by cAI::onlineAICheck: records and sends the local checksum, and compares it with
// the one received for the same second (PSP name: updateSyncPacket).
void cGameComm::updateSyncPacket(int aitick, unsigned int checksum)
{
    tAIState aiState = SSXApp->getGame()->getAI()->getAIState();
    if (aiState == AIS_Race || (aiState == AIS_PreRace && SSXApp->getGame()->getCurrentState() == kGFSM_Gate)) {
        if (m_bInGame && !mError && mConnected && !mDesync) {
            mCheckSumBuffer[0][(aitick / 60) % 60] = checksum;
            mAITick[0] = aitick;
            if (mCheckSumSent) {
                if (mCheckSumReceived) {
                    mCheckSumReceived = 0;
                    mCheckSumSent = 0;
                }
            } else {
                tGameCmdPacket packet;
                packet.Cmd = 4;
                packet.AITick = aitick;
                packet.CheckSum = checksum;
                writePacket(3, &packet, sizeof(packet));
                mCheckSumSent = 1;
            }
            if (mAITick[0] >= 0) {
                if (mAITick[1] >= 0) {
                    int compareTick = mAITick[1] < mAITick[0] ? mAITick[1] : mAITick[0];
                    if (mCheckSumBuffer[0][(compareTick / 60) % 60] != mCheckSumBuffer[1][(compareTick / 60) % 60]) {
                        mDesync = true;
                    }
                }
            }
        }
    }
}
#endif

INCLUDE_RODATA("network/gamecomm", D_004805A8);

INCLUDE_RODATA("network/gamecomm", D_004805B8);

INCLUDE_RODATA("network/gamecomm", D_004805C8);

INCLUDE_RODATA("network/gamecomm", D_004805D8);

INCLUDE_RODATA("network/gamecomm", D_004805F8);

