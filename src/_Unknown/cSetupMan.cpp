#include "common.h"
#include "online/setupman.h"
#include "online/lobbyman.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/cSetupMan", selectAcknowledged__9cSetupManii);
#ifdef SKIP_ASM
void cSetupMan::selectAcknowledged(int charID, int state)
{
    int type = 0xF3;
    mState = state;
    setMyCharacter(charID);
    LobbyMan* lobby = LobbyMan::mLobbyMan;
    lobby->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
}
#endif

INCLUDE_ASM("_Unknown/cSetupMan", confirmAcknowledged__9cSetupManii);
#ifdef SKIP_ASM
void cSetupMan::confirmAcknowledged(int charID, int state)
{
    int type = 0xF4;
    mState = state;
    setMyCharacter(charID);
    LobbyMan* lobby = LobbyMan::mLobbyMan;
    lobby->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
}
#endif

INCLUDE_ASM("_Unknown/cSetupMan", cancelAcknowledged__9cSetupMani);
#ifdef SKIP_ASM
void cSetupMan::cancelAcknowledged(int state)
{
    int type = 0xF7;
    mState = state;
    LobbyMan* lobby = LobbyMan::mLobbyMan;
    lobby->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
}
#endif

INCLUDE_ASM("_Unknown/cSetupMan", hostSelected__9cSetupManiiPCUc);
#ifdef SKIP_ASM
void cSetupMan::hostSelected(int charID, int state, const unsigned char* attributes)
{
    int type = 0xF3;
    mState = state;
    setOpponentCharacter(charID, attributes);
    LobbyMan* lobby = LobbyMan::mLobbyMan;
    lobby->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
}
#endif

INCLUDE_ASM("_Unknown/cSetupMan", hostConfirmed__9cSetupManii);
#ifdef SKIP_ASM
void cSetupMan::hostConfirmed(int charID, int state)
{
    int type = 0xF5;
    mState = state;
    setOpponentCharacter(charID, 0);
    LobbyMan* lobby = LobbyMan::mLobbyMan;
    lobby->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
}
#endif

INCLUDE_ASM("_Unknown/cSetupMan", hostCancelled__9cSetupMani);
#ifdef SKIP_ASM
void cSetupMan::hostCancelled(int state)
{
    int type = 0xF7;
    mState = state;
    LobbyMan* lobby = LobbyMan::mLobbyMan;
    lobby->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
}
#endif

INCLUDE_ASM("_Unknown/cSetupMan", clientRowSelected__9cSetupMani);
#ifdef SKIP_ASM
void cSetupMan::clientRowSelected(int row)
{
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tUnknownSetupRowEvent(row, 1));
}
#endif

INCLUDE_ASM("_Unknown/cSetupMan", clientSettingChanged__9cSetupManii);
#ifdef SKIP_ASM
void cSetupMan::clientSettingChanged(int row, int value)
{
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tUnknownSetupSettingEvent(row, value, 1));
}
#endif

INCLUDE_ASM("_Unknown/cSetupMan", clientReady__9cSetupMan);
#ifdef SKIP_ASM
void cSetupMan::clientReady()
{
    switch (mState) {
    case 6:
    case 7:
        mState = 8;
        break;
    case 9:
        mState = 10;
        break;
    }
    sendCharacter(11, mState, 0);
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tUnknownSetupReadyEvent(1));
}
#endif

INCLUDE_ASM("_Unknown/cSetupMan", clientUnready__9cSetupMan);
#ifdef SKIP_ASM
void cSetupMan::clientUnready()
{
    if (mState == 8) {
        mState = 7;
    }
    sendCharacter(12, mState, 0);
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tUnknownSetupUnreadyEvent(1));
}
#endif

INCLUDE_ASM("_Unknown/cSetupMan", hostRowSelected__9cSetupMani);
#ifdef SKIP_ASM
void cSetupMan::hostRowSelected(int row)
{
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tUnknownSetupRowEvent(row, 1));
}
#endif

INCLUDE_ASM("_Unknown/cSetupMan", rowAcknowledged__9cSetupMani);
#ifdef SKIP_ASM
void cSetupMan::rowAcknowledged(int row)
{
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tUnknownSetupRowEvent(row));
}
#endif

INCLUDE_ASM("_Unknown/cSetupMan", hostSettingChanged__9cSetupManii);
#ifdef SKIP_ASM
void cSetupMan::hostSettingChanged(int row, int value)
{
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tUnknownSetupSettingEvent(row, value, 1));
}
#endif

INCLUDE_ASM("_Unknown/cSetupMan", settingAcknowledged__9cSetupManii);
#ifdef SKIP_ASM
void cSetupMan::settingAcknowledged(int row, int value)
{
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tUnknownSetupSettingEvent(row, value));
}
#endif

INCLUDE_ASM("_Unknown/cSetupMan", hostReady__9cSetupMani);
#ifdef SKIP_ASM
void cSetupMan::hostReady(int state)
{
    mState = state;
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tUnknownSetupReadyEvent(1));
}
#endif

INCLUDE_ASM("_Unknown/cSetupMan", readyAcknowledged__9cSetupMani);
#ifdef SKIP_ASM
void cSetupMan::readyAcknowledged(int state)
{
    mState = state;
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tUnknownSetupReadyEvent(0));
}
#endif

INCLUDE_ASM("_Unknown/cSetupMan", hostUnready__9cSetupMani);
#ifdef SKIP_ASM
void cSetupMan::hostUnready(int state)
{
    mState = state;
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tUnknownSetupUnreadyEvent(1));
}
#endif

INCLUDE_ASM("_Unknown/cSetupMan", unreadyAcknowledged__9cSetupMani);
#ifdef SKIP_ASM
void cSetupMan::unreadyAcknowledged(int state)
{
    mState = state;
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tUnknownSetupUnreadyEvent(0));
}
#endif
