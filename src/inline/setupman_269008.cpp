// Out-of-line copies of cSetupMan functions and the setup events' clone methods in the network unity unit's inline
// run (after inline/lobbyman_268890): retail emits them among the deferred inline copies. The bodies stay in this
// unit (see src/inline/README.md).
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "setupman.h"
#endif
#include "online/setupman.h"
#include "online/lobbyman.h"
#include "bx/memman.h"

INCLUDE_ASM("inline/setupman_269008", selectAcknowledged__9cSetupManii);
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

INCLUDE_ASM("inline/setupman_269008", confirmAcknowledged__9cSetupManii);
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

INCLUDE_ASM("inline/setupman_269008", cancelAcknowledged__9cSetupMani);
#ifdef SKIP_ASM
void cSetupMan::cancelAcknowledged(int state)
{
    int type = 0xF7;
    mState = state;
    LobbyMan* lobby = LobbyMan::mLobbyMan;
    lobby->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
}
#endif

INCLUDE_ASM("inline/setupman_269008", hostSelected__9cSetupManiiPCUc);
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

INCLUDE_ASM("inline/setupman_269008", hostConfirmed__9cSetupManii);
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

INCLUDE_ASM("inline/setupman_269008", hostCancelled__9cSetupMani);
#ifdef SKIP_ASM
void cSetupMan::hostCancelled(int state)
{
    int type = 0xF7;
    mState = state;
    LobbyMan* lobby = LobbyMan::mLobbyMan;
    lobby->mEvents.push_back(new ("NetEvent", 0x20000000, 0) online::Event(type));
}
#endif

INCLUDE_ASM("inline/setupman_269008", clientRowSelected__9cSetupMani);
#ifdef SKIP_ASM
void cSetupMan::clientRowSelected(int row)
{
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tSetupRowEvent(row, 1));
}
#endif

INCLUDE_ASM("inline/setupman_269008", clientSettingChanged__9cSetupManii);
#ifdef SKIP_ASM
void cSetupMan::clientSettingChanged(int row, int value)
{
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tSetupSettingEvent(row, value, 1));
}
#endif

INCLUDE_ASM("inline/setupman_269008", clientReady__9cSetupMan);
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
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tSetupReadyEvent(1));
}
#endif

INCLUDE_ASM("inline/setupman_269008", clientUnready__9cSetupMan);
#ifdef SKIP_ASM
void cSetupMan::clientUnready()
{
    if (mState == 8) {
        mState = 7;
    }
    sendCharacter(12, mState, 0);
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tSetupUnreadyEvent(1));
}
#endif

INCLUDE_ASM("inline/setupman_269008", hostRowSelected__9cSetupMani);
#ifdef SKIP_ASM
void cSetupMan::hostRowSelected(int row)
{
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tSetupRowEvent(row, 1));
}
#endif

INCLUDE_ASM("inline/setupman_269008", rowAcknowledged__9cSetupMani);
#ifdef SKIP_ASM
void cSetupMan::rowAcknowledged(int row)
{
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tSetupRowEvent(row));
}
#endif

INCLUDE_ASM("inline/setupman_269008", hostSettingChanged__9cSetupManii);
#ifdef SKIP_ASM
void cSetupMan::hostSettingChanged(int row, int value)
{
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tSetupSettingEvent(row, value, 1));
}
#endif

INCLUDE_ASM("inline/setupman_269008", settingAcknowledged__9cSetupManii);
#ifdef SKIP_ASM
void cSetupMan::settingAcknowledged(int row, int value)
{
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tSetupSettingEvent(row, value));
}
#endif

INCLUDE_ASM("inline/setupman_269008", hostReady__9cSetupMani);
#ifdef SKIP_ASM
void cSetupMan::hostReady(int state)
{
    mState = state;
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tSetupReadyEvent(1));
}
#endif

INCLUDE_ASM("inline/setupman_269008", readyAcknowledged__9cSetupMani);
#ifdef SKIP_ASM
void cSetupMan::readyAcknowledged(int state)
{
    mState = state;
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tSetupReadyEvent(0));
}
#endif

INCLUDE_ASM("inline/setupman_269008", hostUnready__9cSetupMani);
#ifdef SKIP_ASM
void cSetupMan::hostUnready(int state)
{
    mState = state;
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tSetupUnreadyEvent(1));
}
#endif

INCLUDE_ASM("inline/setupman_269008", unreadyAcknowledged__9cSetupMani);
#ifdef SKIP_ASM
void cSetupMan::unreadyAcknowledged(int state)
{
    mState = state;
    LobbyMan::mLobbyMan->mEvents.push_back(new ("cSetupMan_Update", 0x20000000, 0) tSetupUnreadyEvent(0));
}
#endif

// The cSetupMan ready and unready events' clones, with their vtables and destructors.

INCLUDE_ASM("inline/setupman_269008", _$_16tSetupReadyEvent);
#ifdef SKIP_ASM
// Partial, same behaviour (see docs/problematic_functions.md): the class declares no destructor, so this is the
// implicit one, emitted here with the vtable (#pragma implementation above). Retail calls ~Event out of line;
// ours expands it (the vtable store, then the delete).
#endif

INCLUDE_ASM("inline/setupman_269008", clone__C16tSetupReadyEvent);
#ifdef SKIP_ASM
online::Event* tSetupReadyEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) tSetupReadyEvent(Unknown08);
}
#endif

INCLUDE_ASM("inline/setupman_269008", _$_18tSetupUnreadyEvent);
#ifdef SKIP_ASM
// Partial, same behaviour (see docs/problematic_functions.md): the class declares no destructor, so this is the
// implicit one, emitted here with the vtable (#pragma implementation above). Retail calls ~Event out of line;
// ours expands it (the vtable store, then the delete).
#endif

INCLUDE_ASM("inline/setupman_269008", clone__C18tSetupUnreadyEvent);
#ifdef SKIP_ASM
online::Event* tSetupUnreadyEvent::clone() const
{
    return new ("NetEvent", 0x20000000, 0) tSetupUnreadyEvent(Unknown08);
}
#endif
