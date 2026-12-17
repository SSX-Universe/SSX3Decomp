#include "common.h"
#include "online/setupman.h"
#include "online/lobbyman.h"
#include "network/commsystem.h"
#include "realmem.h"
#include "bx/memman.h"
#include "main/ssxapp.h"
#include "be/be.h"
#include "be/beintnetwork.h"
#include "be/beintplayer.h"
#include "be/beintstat.h"
#include <string.h>

INCLUDE_ASM("online/setupman", construct__9cSetupManibT2);
#ifdef SKIP_ASM
void cSetupMan::construct(int channel, bool isHost, bool isRanked)
{
    mSetupMan = new ("cSetupMan", 0x20000000, 0) cSetupMan(channel, isHost, isRanked);
}
#endif

INCLUDE_ASM("online/setupman", destroy__9cSetupMan);
#ifdef SKIP_ASM
void cSetupMan::destroy()
{
    if (mSetupMan) {
        delete mSetupMan;
        mSetupMan = 0;
    }
}
#endif

INCLUDE_ASM("online/setupman", __9cSetupManibT2);
#ifdef SKIP_ASM
cSetupMan::cSetupMan(int channel, bool isHost, bool isRanked)
{
    mState = 1;
    mChannel = channel;
    mIsHost = isHost;
    mPacketCache = 0;
    Unknown118 = 0;
    Unknown11C = 0;
    mIsRanked = isRanked;
    mReadQueue.mHead = 0;
    mReadQueue.mTail = 0;
    MEM_fill(mReadQueue.mQueue, 0, sizeof(mReadQueue.mQueue));
    mWriteQueue.mHead = 0;
    mWriteQueue.mTail = 0;
    MEM_fill(mWriteQueue.mQueue, 0, sizeof(mWriteQueue.mQueue));
}
#endif

INCLUDE_ASM("online/setupman", _$_9cSetupMan);
#ifdef SKIP_ASM
cSetupMan::~cSetupMan()
{
    if (mPacketCache) {
        freePacket(mPacketCache);
    }
    while (mReadQueue.top()) {
        freePacket(mReadQueue.pop());
    }
    while (mWriteQueue.top()) {
        freePacket(mWriteQueue.pop());
    }
    mState = 1;
}
#endif

INCLUDE_ASM("online/setupman", update__9cSetupMan);
#ifdef SKIP_ASM
inline void cSetupMan::func_unknownCancel()
{
    mState = 11;
    if (BuddyMan::func_unknownInstance()->hasChallenged(static_cast<const char*>(LobbyMan::mLobbyMan->opponent))) {
        BuddyMan::func_unknownInstance()->removeChallenger(LobbyMan::mLobbyMan->opponent);
    }
}

void cSetupMan::update()
{
    receivePackets();
    sendPackets();
    if (mState == 5 || mState == 10) {
        if (mIsRanked || mState == 10) {
            if (mIsHost) {
                mState = 12;
                tSetupMsg msg(15, 0, 0);
                sendMessage(&msg, sizeof(msg));
            }
        } else {
            int type = 0xF6;
            mState = 7;
            LobbyMan* lobby = LobbyMan::mLobbyMan;
            lobby->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
        }
    }

    tSetupMsg msg;
    if (!readMessage(&msg, sizeof(msg))) {
        return;
    }
    if (msg.Type == 15) {
        if (!mIsHost) {
            mState = 12;
            tSetupMsg reply(msg.Type, 0, 0);
            sendMessage(&reply, sizeof(reply));
        }
        mState = 13;
    } else if (msg.Type == 0x10) {
        tLobbyPlayerStats stats;
        stats.Rank = msg.Unknown04;
        LobbyMan::mLobbyMan->opponentstats = stats;
        cBENewPlayerInterface* player =
            static_cast<cBENewPlayerInterface*>(SSXApp->getBE()->getInterface(kInt_Newplayer));
        selectCharacter(reinterpret_cast<void*>(player->getPlayerCharID(0)));
    } else if (mIsHost) {
        if (mState < 7) {
            switch (static_cast<unsigned int>(msg.Type)) {
            case 1:
                opponentSelected(msg.Unknown04, msg.Attributes);
                break;
            case 3:
                opponentConfirmed(msg.Unknown04);
                break;
            case 5:
                opponentCancelled();
                break;
            case 0xF8:
            case 0xFA:
                func_unknownCancel();
                LobbyMan::mLobbyMan->withdrawChallenge(msg.Type);
                break;
            }
        } else {
            switch (static_cast<unsigned int>(msg.Type)) {
            case 7:
                clientRowSelected(msg.Unknown04);
                break;
            case 9:
                clientSettingChanged(msg.Unknown04, msg.Unknown08);
                break;
            case 11:
                clientReady();
                break;
            case 13:
                clientUnready();
                break;
            case 0xF8:
            case 0xFA:
                func_unknownCancel();
                LobbyMan::mLobbyMan->withdrawChallenge(msg.Type);
                break;
            }
        }
    } else {
        if (mState < 7) {
            switch (static_cast<unsigned int>(msg.Type)) {
            case 1:
                selectAcknowledged(msg.Unknown04, msg.Unknown08);
                break;
            case 3:
                confirmAcknowledged(msg.Unknown04, msg.Unknown08);
                break;
            case 5:
                cancelAcknowledged(msg.Unknown08);
                break;
            case 0:
                hostSelected(msg.Unknown04, msg.Unknown08, msg.Attributes);
                break;
            case 2:
                hostConfirmed(msg.Unknown04, msg.Unknown08);
                break;
            case 4:
                hostCancelled(msg.Unknown08);
                break;
            case 0xF8:
            case 0xFA:
                func_unknownCancel();
                LobbyMan::mLobbyMan->withdrawChallenge(msg.Type);
                break;
            }
        } else {
            switch (static_cast<unsigned int>(msg.Type)) {
            case 6:
                hostRowSelected(msg.Unknown04);
                break;
            case 7:
                rowAcknowledged(msg.Unknown04);
                break;
            case 8:
                hostSettingChanged(msg.Unknown04, msg.Unknown08);
                break;
            case 9:
                settingAcknowledged(msg.Unknown04, msg.Unknown08);
                break;
            case 10:
                hostReady(msg.Unknown04);
                break;
            case 11:
                readyAcknowledged(msg.Unknown04);
                break;
            case 12:
                hostUnready(msg.Unknown04);
                break;
            case 13:
                unreadyAcknowledged(msg.Unknown04);
                break;
            case 0xF8:
            case 0xFA:
                func_unknownCancel();
                LobbyMan::mLobbyMan->withdrawChallenge(msg.Type);
                break;
            }
        }
    }
}
#endif

INCLUDE_ASM("online/setupman", allocPacket__9cSetupMan);
#ifdef SKIP_ASM
tGameCommPacket* cSetupMan::allocPacket()
{
    return new ("tGameCommPacket", 0x20000000, 0) tGameCommPacket;
}
#endif

INCLUDE_ASM("online/setupman", freePacket__9cSetupManP15tGameCommPacket);
#ifdef SKIP_ASM
void cSetupMan::freePacket(tGameCommPacket* packet)
{
    delete packet;
}
#endif

INCLUDE_ASM("online/setupman", readMessage__9cSetupManPvi);
#ifdef SKIP_ASM
// Returns the data's size; 0 when nothing has arrived.
int cSetupMan::readMessage(void* data, int size)
{
    receivePackets();
    if (!mReadQueue.empty()) {
        tGameCommPacket* packet = mReadQueue.pop();
        int dataSize = packet->mHeader.mSize - sizeof(tGameCommHeader);
        MEM_copy(data, packet->mData, dataSize);
        freePacket(packet);
        return dataSize;
    }
    return 0;
}
#endif

INCLUDE_ASM("online/setupman", receivePackets__9cSetupMan);
#ifdef SKIP_ASM
void cSetupMan::receivePackets()
{
    for (;;) {
        if (!mPacketCache) {
            mPacketCache = allocPacket();
            if (!cCommSystem::mCommSystem->readPacket(mChannel, mPacketCache, 0xF0)) {
                delete mPacketCache;
                mPacketCache = 0;
                break;
            }
        }
        if (mReadQueue.full()) {
            break;
        }
        mReadQueue.push(mPacketCache);
        mPacketCache = 0;
    }
}
#endif

INCLUDE_ASM("online/setupman", sendPackets__9cSetupMan);
#ifdef SKIP_ASM
void cSetupMan::sendPackets()
{
    while (!mWriteQueue.empty()) {
        tGameCommPacket* packet = mWriteQueue.top();
        if (!cCommSystem::mCommSystem->writePacket(mChannel, packet, packet->mHeader.mSize)) {
            break;
        }
        mWriteQueue.mTail++;
        freePacket(packet);
    }
}
#endif

INCLUDE_ASM("online/setupman", sendMessage__9cSetupManPCvi);
#ifdef SKIP_ASM
bool cSetupMan::sendMessage(const void* data, int size)
{
    sendPackets();
    tGameCommPacket packet;
    packet.mHeader.mType = 0;
    packet.mHeader.mPlayerID = 0;
    packet.mHeader.mSize = size + sizeof(tGameCommHeader);
    MEM_copy(packet.mData, data, size);
    if (cCommSystem::mCommSystem->writePacket(mChannel, &packet, packet.mHeader.mSize)) {
        return true;
    }
    tGameCommPacket* queued = allocPacket();
    MEM_copy(queued, &packet, packet.mHeader.mSize);
    mWriteQueue.push(queued);
    return true;
}
#endif

INCLUDE_ASM("online/setupman", sendRank__9cSetupManPCc);
#ifdef SKIP_ASM
void cSetupMan::sendRank(const char* text)
{
    tSetupMsg msg(0x10, LobbyMan::mLobbyMan->playerstats.Rank, 0);
    sendMessage(&msg, sizeof(msg));
}
#endif

INCLUDE_ASM("online/setupman", setMyCharacter__9cSetupMani);
#ifdef SKIP_ASM
void cSetupMan::setMyCharacter(int charID)
{
    cBENewPlayerInterface* player =
        static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    player->setPlayerCharID(0, charID);
    player->submit();
    cBENetworkInterface* network = static_cast<cBENetworkInterface*>(SSXApp->getBE()->getInterface(kInt_Network));
    cBENetworkInterface::networkOpt.Unknown328 = charID;
    network->submit();
}
#endif

INCLUDE_ASM("online/setupman", setOpponentCharacter__9cSetupManiPCUc);
#ifdef SKIP_ASM
void cSetupMan::setOpponentCharacter(int charID, const unsigned char* attributes)
{
    cBENewPlayerInterface* player =
        static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    player->setPlayerCharID(1, charID);
    player->submit();
    cBENetworkInterface* network = static_cast<cBENetworkInterface*>(SSXApp->getBE()->getInterface(kInt_Network));
    cBENetworkInterface::networkOpt.Unknown32C = charID;
    if (attributes) {
        memcpy(cBENetworkInterface::networkOpt.oppCharacterAttributes, attributes, 7);
    }
    network->submit();
}
#endif

INCLUDE_ASM("online/setupman", sendCharacter__9cSetupManiii);
#ifdef SKIP_ASM
void cSetupMan::sendCharacter(int type, int charID, int state)
{
    tSetupMsg msg;
    msg.Type = type;
    msg.Unknown04 = charID;
    msg.Unknown08 = state;
    cBEStatInterface* stat = static_cast<cBEStatInterface*>(cBE::getBE()->getInterface(kInt_Stat));
    SSXApp->getBE()->getInterface(kInt_Network);
    if (mIsRanked) {
        for (int i = 0; i < 7; i++) {
            msg.Attributes[i] = 40;
        }
    } else {
        msg.Attributes[0] = stat->getHumanAccel(0, charID);
        msg.Attributes[1] = stat->getHumanEdging(0, charID);
        msg.Attributes[2] = stat->getHumanSpeed(0, charID);
        msg.Attributes[3] = stat->getHumanSpin(0, charID);
        msg.Attributes[4] = stat->getHumanStability(0, charID);
        msg.Attributes[5] = stat->getHumanToughness(0, charID);
        msg.Attributes[6] = stat->getHumanTrick(0, charID);
    }
    sendMessage(&msg, sizeof(msg));
}
#endif

INCLUDE_ASM("online/setupman", selectCharacter__9cSetupManPv);
#ifdef SKIP_ASM
void cSetupMan::selectCharacter(void* character)
{
    if (mState != 12) {
        if (mIsHost) {
            if (mState == 1) {
                mState = 2;
            }
            setMyCharacter(reinterpret_cast<int>(character));
            sendCharacter(0, reinterpret_cast<int>(character), mState);
        } else {
            sendCharacter(1, reinterpret_cast<int>(character), 0);
        }
    }
}
#endif

INCLUDE_ASM("online/setupman", confirmCharacter__9cSetupManPv);
#ifdef SKIP_ASM
void cSetupMan::confirmCharacter(void* character)
{
    if (mIsHost) {
        switch (mState) {
        case 1:
        case 2:
            mState = 4;
            break;
        case 3:
            mState = 5;
            break;
        }
        setMyCharacter(reinterpret_cast<int>(character));
        int type = 0xF4;
        sendCharacter(2, reinterpret_cast<int>(character), mState);
        LobbyMan* lobby = LobbyMan::mLobbyMan;
        lobby->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
    } else {
        sendCharacter(3, reinterpret_cast<int>(character), mState);
    }
}
#endif

INCLUDE_ASM("online/setupman", cancelCharacter__9cSetupMan);
#ifdef SKIP_ASM
void cSetupMan::cancelCharacter()
{
    if (mState != 12) {
        int type;
        if (mIsHost) {
            if (mState == 4) {
                mState = 2;
            }
            type = 4;
        } else {
            type = 5;
        }
        sendCharacter(type, -1, mState);
    }
}
#endif

INCLUDE_ASM("online/setupman", opponentSelected__9cSetupManiPCUc);
#ifdef SKIP_ASM
void cSetupMan::opponentSelected(int charID, const unsigned char* attributes)
{
    if (mState != 2) {
        if (mState < 3) {
            if (mState == 1) {
                mState = 2;
            }
        }
    }
    setOpponentCharacter(charID, attributes);
    int type = 0xF3;
    sendCharacter(1, charID, mState);
    LobbyMan* lobby = LobbyMan::mLobbyMan;
    lobby->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
}
#endif

INCLUDE_ASM("online/setupman", opponentConfirmed__9cSetupMani);
#ifdef SKIP_ASM
void cSetupMan::opponentConfirmed(int charID)
{
    switch (mState) {
    case 1:
    case 2:
        mState = 3;
        break;
    case 4:
        mState = 5;
        break;
    }
    setOpponentCharacter(charID, 0);
    int type = 0xF5;
    sendCharacter(3, charID, mState);
    LobbyMan* lobby = LobbyMan::mLobbyMan;
    lobby->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
}
#endif

INCLUDE_ASM("online/setupman", opponentCancelled__9cSetupMan);
#ifdef SKIP_ASM
void cSetupMan::opponentCancelled()
{
    if (mState == 3) {
        mState = 2;
    }
    LobbyMan* lobby = LobbyMan::mLobbyMan;
    lobby->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(0xF7));
}
#endif

INCLUDE_ASM("online/setupman", selectRow__9cSetupMani);
#ifdef SKIP_ASM
void cSetupMan::selectRow(int row)
{
    if (mState != 12) {
        int type;
        if (mIsHost) {
            if (mState >= 5) {
                if (mState < 7) {
                    mState = 7;
                }
            }
            type = 6;
        } else {
            type = 7;
        }
        tSetupMsg msg(type, row, mState);
        sendMessage(&msg, sizeof(msg));
        LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tSetupRowEvent(0, row));
    }
}
#endif

INCLUDE_ASM("online/setupman", setSetting__9cSetupManii);
#ifdef SKIP_ASM
void cSetupMan::setSetting(int row, int value)
{
    if (mState != 12) {
        int type;
        if (mIsHost) {
            if (mState >= 5) {
                if (mState < 7) {
                    mState = 7;
                }
            }
            type = 8;
        } else {
            type = 9;
        }
        tSetupMsg msg(type, row, value);
        sendMessage(&msg, sizeof(msg));
        LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tSetupSettingEvent(0, row, value));
    }
}
#endif

INCLUDE_ASM("online/setupman", sendReady__9cSetupMan);
#ifdef SKIP_ASM
void cSetupMan::sendReady()
{
    int type;
    if (mIsHost) {
        switch (mState) {
        case 5:
        case 6:
        case 7:
            mState = 9;
            break;
        case 8:
            mState = 10;
            break;
        }
        type = 10;
    } else {
        type = 11;
    }
    tSetupMsg msg(type, mState, 0xFFFFFFFF);
    sendMessage(&msg, sizeof(msg));
}
#endif

INCLUDE_ASM("online/setupman", sendUnready__9cSetupMan);
#ifdef SKIP_ASM
void cSetupMan::sendUnready()
{
    if (mState != 12) {
        int type;
        if (mIsHost) {
            if (mState == 9) {
                mState = 7;
            }
            type = 12;
        } else {
            type = 13;
        }
        tSetupMsg msg(type, mState, 0xFFFFFFFF);
        sendMessage(&msg, sizeof(msg));
    }
}
#endif

INCLUDE_ASM("online/setupman", abort__9cSetupMani);
#ifdef SKIP_ASM
void cSetupMan::abort(int event)
{
    if (mState != 10) {
        int type = event;
        if (event == 0xF9) {
            int lobbyEvent = 0x10C;
            type = 0xF8;
            LobbyMan* lobby = LobbyMan::mLobbyMan;
            lobby->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(lobbyEvent));
        }
        tSetupMsg msg(type, 0xFFFFFFFF, 0);
        sendMessage(&msg, sizeof(msg));
        LobbyMan::mLobbyMan->withdrawChallenge(event);
        mState = 11;
    }
}
#endif

INCLUDE_RODATA("online/setupman", D_00480F08);

INCLUDE_RODATA("online/setupman", D_00480F18);

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
cSetupMan* cSetupMan::mSetupMan = 0;
#endif
