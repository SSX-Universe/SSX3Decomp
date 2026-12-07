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

INCLUDE_ASM("online/setupman", func_00264030__9cSetupManibT2);
#ifdef SKIP_ASM
void cSetupMan::func_00264030(int channel, bool isHost, bool isRanked)
{
    mSetupMan = new ("cSetupMan", 0x20000000, 0) cSetupMan(channel, isHost, isRanked);
}
#endif

INCLUDE_ASM("online/setupman", func_00264098__9cSetupMan);
#ifdef SKIP_ASM
void cSetupMan::func_00264098()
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
        func_00264990(mPacketCache);
    }
    while (mReadQueue.top()) {
        func_00264990(mReadQueue.pop());
    }
    while (mWriteQueue.top()) {
        func_00264990(mWriteQueue.pop());
    }
    mState = 1;
}
#endif

INCLUDE_ASM("online/setupman", func_002642B8__9cSetupMan);
#ifdef SKIP_ASM
inline void cSetupMan::func_unknownCancel()
{
    mState = 11;
    if (BuddyMan::func_unknownInstance()->func_00263128(LobbyMan::mLobbyMan->Unknown98)) {
        BuddyMan::func_unknownInstance()->func_00263018(LobbyMan::mLobbyMan->Unknown98);
    }
}

void cSetupMan::func_002642B8()
{
    func_00264A58();
    func_00264B20();
    if (mState == 5 || mState == 10) {
        if (mIsRanked || mState == 10) {
            if (mIsHost) {
                mState = 12;
                tUnknownSetupMsg msg(15, 0, 0);
                func_00264BE8(&msg, sizeof(msg));
            }
        } else {
            int type = 0xF6;
            mState = 7;
            LobbyMan* lobby = LobbyMan::mLobbyMan;
            lobby->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
        }
    }

    tUnknownSetupMsg msg;
    if (!func_002649B0(&msg, sizeof(msg))) {
        return;
    }
    if (msg.Type == 15) {
        if (!mIsHost) {
            mState = 12;
            tUnknownSetupMsg reply(msg.Type, 0, 0);
            func_00264BE8(&reply, sizeof(reply));
        }
        mState = 13;
    } else if (msg.Type == 0x10) {
        tUnknownPlayerStats stats;
        stats.Rank = msg.Unknown04;
        LobbyMan::mLobbyMan->UnknownCC = stats;
        cBENewPlayerInterface* player =
            static_cast<cBENewPlayerInterface*>(SSXApp->getBE()->getInterface(kInt_Newplayer));
        func_00264F88(reinterpret_cast<void*>(player->getPlayerCharID(0)));
    } else if (mIsHost) {
        if (mState < 7) {
            switch (static_cast<unsigned int>(msg.Type)) {
            case 1:
                func_00265190(msg.Unknown04, msg.Attributes);
                break;
            case 3:
                func_00265290(msg.Unknown04);
                break;
            case 5:
                func_00265398();
                break;
            case 0xF8:
            case 0xFA:
                func_unknownCancel();
                LobbyMan::mLobbyMan->func_0025F740(msg.Type);
                break;
            }
        } else {
            switch (static_cast<unsigned int>(msg.Type)) {
            case 7:
                func_00269478(msg.Unknown04);
                break;
            case 9:
                func_00269538(msg.Unknown04, msg.Unknown08);
                break;
            case 11:
                func_00269608();
                break;
            case 13:
                func_002696F8();
                break;
            case 0xF8:
            case 0xFA:
                func_unknownCancel();
                LobbyMan::mLobbyMan->func_0025F740(msg.Type);
                break;
            }
        }
    } else {
        if (mState < 7) {
            switch (static_cast<unsigned int>(msg.Type)) {
            case 1:
                func_00269008(msg.Unknown04, msg.Unknown08);
                break;
            case 3:
                func_002690C8(msg.Unknown04, msg.Unknown08);
                break;
            case 5:
                func_00269188(msg.Unknown08);
                break;
            case 0:
                func_00269240(msg.Unknown04, msg.Unknown08, msg.Attributes);
                break;
            case 2:
                func_00269300(msg.Unknown04, msg.Unknown08);
                break;
            case 4:
                func_002693C0(msg.Unknown08);
                break;
            case 0xF8:
            case 0xFA:
                func_unknownCancel();
                LobbyMan::mLobbyMan->func_0025F740(msg.Type);
                break;
            }
        } else {
            switch (static_cast<unsigned int>(msg.Type)) {
            case 6:
                func_002697D0(msg.Unknown04);
                break;
            case 7:
                func_00269890(msg.Unknown04);
                break;
            case 8:
                func_00269948(msg.Unknown04, msg.Unknown08);
                break;
            case 9:
                func_00269A18(msg.Unknown04, msg.Unknown08);
                break;
            case 10:
                func_00269AE0(msg.Unknown04);
                break;
            case 11:
                func_00269B90(msg.Unknown04);
                break;
            case 12:
                func_00269C40(msg.Unknown04);
                break;
            case 13:
                func_00269CF0(msg.Unknown04);
                break;
            case 0xF8:
            case 0xFA:
                func_unknownCancel();
                LobbyMan::mLobbyMan->func_0025F740(msg.Type);
                break;
            }
        }
    }
}
#endif

INCLUDE_ASM("online/setupman", func_00264960__9cSetupMan);
#ifdef SKIP_ASM
tGameCommPacket* cSetupMan::func_00264960()
{
    return new ("tGameCommPacket", 0x20000000, 0) tGameCommPacket;
}
#endif

INCLUDE_ASM("online/setupman", func_00264990__9cSetupManP15tGameCommPacket);
#ifdef SKIP_ASM
void cSetupMan::func_00264990(tGameCommPacket* packet)
{
    delete packet;
}
#endif

INCLUDE_ASM("online/setupman", func_002649B0__9cSetupManPvi);
#ifdef SKIP_ASM
// Returns the data's size; 0 when nothing has arrived.
int cSetupMan::func_002649B0(void* data, int size)
{
    func_00264A58();
    if (!mReadQueue.empty()) {
        tGameCommPacket* packet = mReadQueue.pop();
        int dataSize = packet->mHeader.mSize - sizeof(tGameCommHeader);
        MEM_copy(data, packet->mData, dataSize);
        func_00264990(packet);
        return dataSize;
    }
    return 0;
}
#endif

INCLUDE_ASM("online/setupman", func_00264A58__9cSetupMan);
#ifdef SKIP_ASM
void cSetupMan::func_00264A58()
{
    for (;;) {
        if (!mPacketCache) {
            mPacketCache = func_00264960();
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

INCLUDE_ASM("online/setupman", func_00264B20__9cSetupMan);
#ifdef SKIP_ASM
void cSetupMan::func_00264B20()
{
    while (!mWriteQueue.empty()) {
        tGameCommPacket* packet = mWriteQueue.top();
        if (!cCommSystem::mCommSystem->writePacket(mChannel, packet, packet->mHeader.mSize)) {
            break;
        }
        mWriteQueue.mTail++;
        func_00264990(packet);
    }
}
#endif

INCLUDE_ASM("online/setupman", func_00264BE8__9cSetupManPCvi);
#ifdef SKIP_ASM
bool cSetupMan::func_00264BE8(const void* data, int size)
{
    func_00264B20();
    tGameCommPacket packet;
    packet.mHeader.mType = 0;
    packet.mHeader.mPlayerID = 0;
    packet.mHeader.mSize = size + sizeof(tGameCommHeader);
    MEM_copy(packet.mData, data, size);
    if (cCommSystem::mCommSystem->writePacket(mChannel, &packet, packet.mHeader.mSize)) {
        return true;
    }
    tGameCommPacket* queued = func_00264960();
    MEM_copy(queued, &packet, packet.mHeader.mSize);
    mWriteQueue.push(queued);
    return true;
}
#endif

INCLUDE_ASM("online/setupman", func_00264CB8__9cSetupManPCc);
#ifdef SKIP_ASM
void cSetupMan::func_00264CB8(const char* text)
{
    tUnknownSetupMsg msg(0x10, LobbyMan::mLobbyMan->UnknownB8.Rank, 0);
    func_00264BE8(&msg, sizeof(msg));
}
#endif

INCLUDE_ASM("online/setupman", func_00264CF0__9cSetupMani);
#ifdef SKIP_ASM
void cSetupMan::func_00264CF0(int charID)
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

INCLUDE_ASM("online/setupman", func_00264D80__9cSetupManiPCUc);
#ifdef SKIP_ASM
void cSetupMan::func_00264D80(int charID, const unsigned char* attributes)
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

INCLUDE_ASM("online/setupman", func_00264E50__9cSetupManiii);
#ifdef SKIP_ASM
void cSetupMan::func_00264E50(int type, int charID, int state)
{
    tUnknownSetupMsg msg;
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
    func_00264BE8(&msg, sizeof(msg));
}
#endif

INCLUDE_ASM("online/setupman", func_00264F88__9cSetupManPv);
#ifdef SKIP_ASM
void cSetupMan::func_00264F88(void* character)
{
    if (mState != 12) {
        if (mIsHost) {
            if (mState == 1) {
                mState = 2;
            }
            func_00264CF0(reinterpret_cast<int>(character));
            func_00264E50(0, reinterpret_cast<int>(character), mState);
        } else {
            func_00264E50(1, reinterpret_cast<int>(character), 0);
        }
    }
}
#endif

INCLUDE_ASM("online/setupman", func_00265018__9cSetupManPv);
#ifdef SKIP_ASM
void cSetupMan::func_00265018(void* character)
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
        func_00264CF0(reinterpret_cast<int>(character));
        int type = 0xF4;
        func_00264E50(2, reinterpret_cast<int>(character), mState);
        LobbyMan* lobby = LobbyMan::mLobbyMan;
        lobby->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
    } else {
        func_00264E50(3, reinterpret_cast<int>(character), mState);
    }
}
#endif

INCLUDE_ASM("online/setupman", func_00265140__9cSetupMan);
#ifdef SKIP_ASM
void cSetupMan::func_00265140()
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
        func_00264E50(type, -1, mState);
    }
}
#endif

INCLUDE_ASM("online/setupman", func_00265190__9cSetupManiPCUc);
#ifdef SKIP_ASM
void cSetupMan::func_00265190(int charID, const unsigned char* attributes)
{
    if (mState != 2) {
        if (mState < 3) {
            if (mState == 1) {
                mState = 2;
            }
        }
    }
    func_00264D80(charID, attributes);
    int type = 0xF3;
    func_00264E50(1, charID, mState);
    LobbyMan* lobby = LobbyMan::mLobbyMan;
    lobby->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
}
#endif

INCLUDE_ASM("online/setupman", func_00265290__9cSetupMani);
#ifdef SKIP_ASM
void cSetupMan::func_00265290(int charID)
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
    func_00264D80(charID, 0);
    int type = 0xF5;
    func_00264E50(3, charID, mState);
    LobbyMan* lobby = LobbyMan::mLobbyMan;
    lobby->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
}
#endif

INCLUDE_ASM("online/setupman", func_00265398__9cSetupMan);
#ifdef SKIP_ASM
void cSetupMan::func_00265398()
{
    if (mState == 3) {
        mState = 2;
    }
    LobbyMan* lobby = LobbyMan::mLobbyMan;
    lobby->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(0xF7));
}
#endif

INCLUDE_ASM("online/setupman", func_00265458__9cSetupMani);
#ifdef SKIP_ASM
void cSetupMan::func_00265458(int row)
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
        tUnknownSetupMsg msg(type, row, mState);
        func_00264BE8(&msg, sizeof(msg));
        LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tUnknownSetupRowEvent(row));
    }
}
#endif

INCLUDE_ASM("online/setupman", func_00265568__9cSetupManii);
#ifdef SKIP_ASM
void cSetupMan::func_00265568(int row, int value)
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
        tUnknownSetupMsg msg(type, row, value);
        func_00264BE8(&msg, sizeof(msg));
        LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tUnknownSetupSettingEvent(row, value));
    }
}
#endif

INCLUDE_ASM("online/setupman", func_00265688__9cSetupMan);
#ifdef SKIP_ASM
void cSetupMan::func_00265688()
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
    tUnknownSetupMsg msg(type, mState, 0xFFFFFFFF);
    func_00264BE8(&msg, sizeof(msg));
}
#endif

INCLUDE_ASM("online/setupman", func_00265700__9cSetupMan);
#ifdef SKIP_ASM
void cSetupMan::func_00265700()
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
        tUnknownSetupMsg msg(type, mState, 0xFFFFFFFF);
        func_00264BE8(&msg, sizeof(msg));
    }
}
#endif

INCLUDE_ASM("online/setupman", func_00265768__9cSetupMani);
#ifdef SKIP_ASM
void cSetupMan::func_00265768(int event)
{
    if (mState != 10) {
        int type = event;
        if (event == 0xF9) {
            int lobbyEvent = 0x10C;
            type = 0xF8;
            LobbyMan* lobby = LobbyMan::mLobbyMan;
            lobby->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(lobbyEvent));
        }
        tUnknownSetupMsg msg(type, 0xFFFFFFFF, 0);
        func_00264BE8(&msg, sizeof(msg));
        LobbyMan::mLobbyMan->func_0025F740(event);
        mState = 11;
    }
}
#endif

INCLUDE_RODATA("online/setupman", D_00480F08);

INCLUDE_RODATA("online/setupman", D_00480F18);
