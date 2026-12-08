#include "common.h"
#include "online/setupman.h"
#include "online/lobbyman.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/cSetupMan", func_00269008__9cSetupManii);
#ifdef SKIP_ASM
void cSetupMan::func_00269008(int charID, int state)
{
    int type = 0xF3;
    mState = state;
    func_00264CF0(charID);
    LobbyMan* lobby = LobbyMan::mLobbyMan;
    lobby->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
}
#endif

INCLUDE_ASM("_Unknown/cSetupMan", func_002690C8__9cSetupManii);
#ifdef SKIP_ASM
void cSetupMan::func_002690C8(int charID, int state)
{
    int type = 0xF4;
    mState = state;
    func_00264CF0(charID);
    LobbyMan* lobby = LobbyMan::mLobbyMan;
    lobby->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
}
#endif

INCLUDE_ASM("_Unknown/cSetupMan", func_00269188__9cSetupMani);
#ifdef SKIP_ASM
void cSetupMan::func_00269188(int state)
{
    int type = 0xF7;
    mState = state;
    LobbyMan* lobby = LobbyMan::mLobbyMan;
    lobby->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
}
#endif

INCLUDE_ASM("_Unknown/cSetupMan", func_00269240__9cSetupManiiPCUc);
#ifdef SKIP_ASM
void cSetupMan::func_00269240(int charID, int state, const unsigned char* attributes)
{
    int type = 0xF3;
    mState = state;
    func_00264D80(charID, attributes);
    LobbyMan* lobby = LobbyMan::mLobbyMan;
    lobby->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
}
#endif

INCLUDE_ASM("_Unknown/cSetupMan", func_00269300__9cSetupManii);
#ifdef SKIP_ASM
void cSetupMan::func_00269300(int charID, int state)
{
    int type = 0xF5;
    mState = state;
    func_00264D80(charID, 0);
    LobbyMan* lobby = LobbyMan::mLobbyMan;
    lobby->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
}
#endif

INCLUDE_ASM("_Unknown/cSetupMan", func_002693C0__9cSetupMani);
#ifdef SKIP_ASM
void cSetupMan::func_002693C0(int state)
{
    int type = 0xF7;
    mState = state;
    LobbyMan* lobby = LobbyMan::mLobbyMan;
    lobby->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
}
#endif

INCLUDE_ASM("_Unknown/cSetupMan", func_00269478__9cSetupMani);
#ifdef SKIP_ASM
void cSetupMan::func_00269478(int row)
{
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tUnknownSetupRowEvent(row, 1));
}
#endif

INCLUDE_ASM("_Unknown/cSetupMan", func_00269538__9cSetupManii);
#ifdef SKIP_ASM
void cSetupMan::func_00269538(int row, int value)
{
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tUnknownSetupSettingEvent(row, value, 1));
}
#endif

INCLUDE_ASM("_Unknown/cSetupMan", func_00269608__9cSetupMan);
#ifdef SKIP_ASM
void cSetupMan::func_00269608()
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
    func_00264E50(11, mState, 0);
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tUnknownSetupReadyEvent(1));
}
#endif

INCLUDE_ASM("_Unknown/cSetupMan", func_002696F8__9cSetupMan);
#ifdef SKIP_ASM
void cSetupMan::func_002696F8()
{
    if (mState == 8) {
        mState = 7;
    }
    func_00264E50(12, mState, 0);
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tUnknownSetupUnreadyEvent(1));
}
#endif

INCLUDE_ASM("_Unknown/cSetupMan", func_002697D0__9cSetupMani);
#ifdef SKIP_ASM
void cSetupMan::func_002697D0(int row)
{
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tUnknownSetupRowEvent(row, 1));
}
#endif

INCLUDE_ASM("_Unknown/cSetupMan", func_00269890__9cSetupMani);
#ifdef SKIP_ASM
void cSetupMan::func_00269890(int row)
{
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tUnknownSetupRowEvent(row));
}
#endif

INCLUDE_ASM("_Unknown/cSetupMan", func_00269948__9cSetupManii);
#ifdef SKIP_ASM
void cSetupMan::func_00269948(int row, int value)
{
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tUnknownSetupSettingEvent(row, value, 1));
}
#endif

INCLUDE_ASM("_Unknown/cSetupMan", func_00269A18__9cSetupManii);
#ifdef SKIP_ASM
void cSetupMan::func_00269A18(int row, int value)
{
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tUnknownSetupSettingEvent(row, value));
}
#endif

INCLUDE_ASM("_Unknown/cSetupMan", func_00269AE0__9cSetupMani);
#ifdef SKIP_ASM
void cSetupMan::func_00269AE0(int state)
{
    mState = state;
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tUnknownSetupReadyEvent(1));
}
#endif

INCLUDE_ASM("_Unknown/cSetupMan", func_00269B90__9cSetupMani);
#ifdef SKIP_ASM
void cSetupMan::func_00269B90(int state)
{
    mState = state;
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tUnknownSetupReadyEvent(0));
}
#endif

INCLUDE_ASM("_Unknown/cSetupMan", func_00269C40__9cSetupMani);
#ifdef SKIP_ASM
void cSetupMan::func_00269C40(int state)
{
    mState = state;
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tUnknownSetupUnreadyEvent(1));
}
#endif

INCLUDE_ASM("_Unknown/cSetupMan", func_00269CF0__9cSetupMani);
#ifdef SKIP_ASM
void cSetupMan::func_00269CF0(int state)
{
    mState = state;
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tUnknownSetupUnreadyEvent(0));
}
#endif
