#ifndef FE_DEBUGFE_H
#define FE_DEBUGFE_H
#pragma interface

#include "common.h"
#include "fe/fadescreen.h"
#include "be/belibrary.h"
#include "world/world.h"
#include "util/menu.h"
#include "bx/bxstring.h"
#include "realmem.h"

class cFont;
class LobbyMan;
namespace online {
class Event;
}

// One track in the debug menu's list (PSP names; PS2 bools are 4 bytes). Size 0x8C.
struct tLocationInfo {
    /* 0x00 */ char File[64];
    /* 0x40 */ char BigFile[64];
    /* 0x80 */ eBELocationID locationID;
    /* 0x84 */ bool bIsBAM;
    /* 0x88 */ bool bIsWCBAMStart;
};

// The debug menu's list of tracks. Only the members used by decompiled code are declared.
class cTrackFileMan {
public:
    void scanLocations();
    void scanTrackIndex(const char* indexname);
    // Marks the sections found in the big file; false if it couldn't be read.
    bool checkLocation(int iNumSectionScan, cWorld::tWorldSectionScan* pSectionScan, const char* sBigFile);
    bool checkLocation(const char* sLocationFile, const char* sBigFile);
    // Whether a location can start a world circuit or big mountain run.
    bool testWCBAMStartLocation(eBELocationID loc);
    int getNextWCBAMStartLocation(int i);
    int getPrevWCBAMStartLocation(int i);
    bool legalTrackMode(int i, eBEGameMode mode);
    int getNextLocation(int location, eBEGameMode mode);
    int getPrevLocation(int location, eBEGameMode mode);
    // PSP inlines.
    int getNumWCBAMStartLocation() { return NumWCBAMStartLocations; }
    bool isWCBAMStartLocation(int i) { return LocationInfo[i].bIsWCBAMStart; }
    eBELocationID getLocationID(int i) { return LocationInfo[i].locationID; }
    bool isBAMLocation(int i) { return LocationInfo[i].bIsBAM; }
    const char* getLocationFile(int i) { return LocationInfo[i].File; }

    /* 0x0000 */ int NumLocations;
    /* 0x0004 */ tLocationInfo LocationInfo[256];
    /* 0x8C04 */ int NumBAMLocations;
    /* 0x8C08 */ int NumWCBAMStartLocations;
};

class cBackgroundMan {
public:
    cBackgroundMan();
    ~cBackgroundMan();
    bool loadImages();
    void renderImage();
    int getActiveImage() { return miActiveImage; } // PSP inline
    // Makes that image the active one, or none (-1) if it is out of range; returns true.
    bool setActiveImage(int image);
    int getNumImages() { return miNumImage; } // PSP inline

    /* 0x00 */ int* mpiImageTID;
    /* 0x04 */ int miNumImage;
    /* 0x08 */ int miActiveImage;
};

// The pulsing heartbeat effect. Size 0x214.
class cHeartBeat {
public:
    cHeartBeat() : Angle(0, 0), Phase(0, 0)
    {
        HistoryIdx = 0;
        MEM_fill(History, 0, sizeof(History));
    }
    void update();
    void draw(int tid);

    // PSP names and layout.
    /* 0x000 */ t2Vector Angle;
    /* 0x008 */ t2Vector Phase;
    /* 0x010 */ t2Vector History[64];
    /* 0x210 */ int HistoryIdx;
};

// A page of the debug front end.
class cDebugScreen {
public:
    virtual ~cDebugScreen() {} // out-of-line copy in inline/debugfe_1DC900 (#pragma implementation)
    virtual void update() = 0;
    virtual void draw() = 0;
};

// The debug menu's main page. Only the members used by decompiled code are declared.
class cDebugMenuScreen : public cDebugScreen {
public:
    cDebugMenuScreen();
    virtual void update();
    int getMaxAIRiders(eBEGamePath path, eBEGameMode mode, eBEGameEvent event);
    void setGamePath(int newPath);
    // Unnamed: in a network game, connects to the other test machine (its address depends on this machine's own),
    // waits for the channel, then starts the game session and VoIP. It doesn't use this.
    void connectNetworkGame(); // descriptive name
    virtual void draw();

    // The menu's lines, top to bottom. The PSP's tItems has the same name but a different list (it has MetaGame,
    // Board, PlayMovie lines and no calibration, HDTV, playlist, network or lobby lines); the names it shares
    // with the PS2's lines are the PSP's, the others are descriptive. The Board line changes CurrentHomo.
    enum tItems {
        kGamePathItem = 0,
        kGameModeItem = 1,
        kGameEventItem = 2,
        kFirstTimeWCItem = 3,
        kTrackItem = 4,
        kCharItem = 5,
        kCtrlMapItem = 6,
        kHomoItem = 7,
        kNumAIRidersItem = 8,
        kScreenCalibrationItem = 9, // descriptive name
        kHDTVItem = 10,             // descriptive name
        kPlayListItem = 11,         // descriptive name
        kNetworkItem = 12,          // descriptive name
        kLobbyItem = 13,            // descriptive name
        kRealFEItem = 14,
        kNumItems = 15,
    };
    // The Network line's settings, as its strings name them (PS2 only). (The real names aren't known.)
    enum tNetMode { // descriptive name
        kNetMode_Disabled = 0, // descriptive name
        kNetMode_Host = 1,     // descriptive name
        kNetMode_Join = 2,     // descriptive name
        kNetMode_NetGui = 3,   // descriptive name
        kNetMode_DNAS = 4,     // descriptive name
        kNetMode_Num = 5,      // descriptive name
    };

    // PSP names. The PS2 has no CurrentBoard, CurrentBoardTexture, CurrentMissionIdx or CurrentMovie.
    /* 0x0004 */ cTrackFileMan TrackFileMan;
    /* 0x8C10 */ cBackgroundMan BackgroundMan;
    /* 0x8C1C */ int SelectedItem; // tItems
    /* 0x8C20 */ int currentLocation;
    /* 0x8C24 */ int CurrentHomo; // tHomoTypes on the PSP
    /* 0x8C28 */ int CurrentChar;
    /* 0x8C2C */ int CurrentMap;
    /* 0x8C30 */ int CurrentBack;
    /* 0x8C34 */ int CurrentPlayList; // descriptive name; PS2 only: index of the cSSXAudio name the menu plays (mPlayListNames)
    /* 0x8C38 */ int LastGamePathGameMode[3]; // PSP 0x8844
    /* 0x8C44 */ int CurrentNetMode; // descriptive name; PS2 only: the network menu item's tNetMode
};

// A menu with one "Continue" item (class name from the July 17 prototype's _vt$12ContinueMenu and
// _$_12ContinueMenu sections; its destructor is implicit).
class ContinueMenu : public cMenu {
public:
    ContinueMenu();

    /* 0x130 */ cPopMenuItem ContinueItem;
};

// A menu with one abort item (name from the mangled symbols).
template <class TCallback>
class AbortMenu : public cMenu {
public:
    AbortMenu(const TCallback& callback);
    virtual tMIR onCommand(cMenuItem* item, int command);

    /* 0x130 */ TCallback Callback;
    /* 0x134 */ cCommandMenuItem AbortItem;
};

// A menu of personas to delete (name from the mangled symbols). Size 0x1F8.
template <class TCallback>
class DeletePersonaMenu : public cMenu {
public:
    DeletePersonaMenu(const TCallback& callback);
    virtual tMIR onCommand(cMenuItem* item, int command);
    void setpersonas(LobbyMan* lobby); // July 17 name; refreshes the items from the lobby personas

    // Item types from the constructor; plain descriptive names.
    /* 0x130 */ TCallback Callback;
    /* 0x134 */ cNullMenuItem TitleItem;
    /* 0x150 */ cSpaceMenuItem SpaceItem;
    /* 0x168 */ cCommandMenuItem PersonaItems[4];
};

// A menu that asks for a new persona's name (name from the mangled symbols). Size 0x1B8.
template <class TCallback>
class CreatePersonaMenu : public cMenu {
public:
    CreatePersonaMenu(const TCallback& callback);
    virtual tMIR onCommand(cMenuItem* item, int command);

    // Item types from the constructor; plain descriptive names.
    /* 0x130 */ TCallback Callback;
    /* 0x134 */ cNullMenuItem TitleItem;
    /* 0x150 */ cSpaceMenuItem SpaceItem;
    /* 0x168 */ cTextMenuItem NameItem;
    /* 0x194 */ cCommandMenuItem CreateItem;
};

// The personas menu (name from the mangled symbols). Size 0x5E0.
template <class TSelect, class TCreate, class TDelete>
class PersonaMenu : public cMenu {
public:
    PersonaMenu(const TSelect& select, const TCreate& create, const TDelete& remove);
    virtual tMIR onCommand(cMenuItem* item, int command);
    void setpersonas(LobbyMan* lobby); // July 17 name; rebuilds the items from the lobby's personas

    // Item types from the constructor; plain descriptive names.
    /* 0x130 */ CreatePersonaMenu<TCreate> CreateMenu;
    /* 0x2E8 */ DeletePersonaMenu<TDelete> DeleteMenu;
    /* 0x4E0 */ TSelect SelectCallback;
    /* 0x4E4 */ cNullMenuItem TitleItem;
    /* 0x500 */ cSpaceMenuItem SpaceItem;
    /* 0x518 */ cCommandMenuItem PersonaItems[4];
    /* 0x5A8 */ cSubMenuItem CreateItem; // opens CreateMenu
    /* 0x5C4 */ cSubMenuItem DeleteItem; // opens DeleteMenu
};

// A menu with two text items for an account's details (name from the mangled symbols). Size 0x1FC.
template <class TCallback>
class AccountDetailsMenu : public cMenu {
public:
    AccountDetailsMenu(const TCallback& callback, const char* doneCaption);
    virtual tMIR onCommand(cMenuItem* item, int command);

    // Item types from the constructor; plain descriptive names.
    /* 0x130 */ TCallback Callback;
    /* 0x134 */ cNullMenuItem TitleItem;
    /* 0x150 */ cSpaceMenuItem SpaceItem;
    /* 0x168 */ cTextMenuItem FirstItem;
    /* 0x194 */ cTextMenuItem SecondItem;
    /* 0x1C0 */ cCommandMenuItem DoneItem;
    /* 0x1E4 */ cPopMenuItem BackItem;
};

// A lobby room's menu (name from the mangled symbols). Only the two callbacks are declared. Item ID -2 is
// the chat item; -1 does nothing; any other ID is a user.
template <class TSelect, class TChat>
class RoomMenu : public cMenu {
public:
    RoomMenu(const TSelect& select, const TChat& chat);
    virtual tMIR onCommand(cMenuItem* item, int command);
    void updateusers(LobbyMan* lobby); // name from the mangled symbol

    // Item types from the constructor; plain descriptive names.
    /* 0x130 */ TSelect SelectCallback;
    /* 0x134 */ TChat ChatCallback;
    /* 0x138 */ cNullMenuItem TitleItem; // "Room Occupants"
    /* 0x154 */ cSpaceMenuItem SpaceItem;
    /* 0x16C */ cCommandMenuItem UserItems[24];
    /* 0x4CC */ cCommandMenuItem ChatItem; // "Chat"; size 0x4F0
};

// The accept (item 0) or decline (item 1) menu for a challenge (name from the mangled symbols). Only the two
// callbacks are declared.
template <class TAccept, class TDecline>
class ChallengeResponseMenu : public cMenu {
public:
    ChallengeResponseMenu(const TAccept& accept, const TDecline& decline);
    virtual tMIR onCommand(cMenuItem* item, int command);

    // Item types from the constructor; plain descriptive names.
    /* 0x130 */ TAccept AcceptCallback;
    /* 0x134 */ TDecline DeclineCallback;
    /* 0x138 */ cNullMenuItem TitleItem; // "You've been Challenged!"
    /* 0x154 */ cNullMenuItem ByItem;    // "by"
    /* 0x170 */ cNullMenuItem NameItem;  // its caption is the challenging player's name
    /* 0x18C */ cSpaceMenuItem SpaceItem;
    /* 0x1A4 */ cCommandMenuItem AcceptItem;  // "Accept"
    /* 0x1C8 */ cCommandMenuItem DeclineItem; // "Decline"; size 0x1EC
};

// The account menu (name from the mangled symbols). Size 0x594.
template <class TCreate, class TLogin>
class AccountMenu : public cMenu {
public:
    AccountMenu(const TCreate& create, const TLogin& login);

    // Item types from the constructor; plain descriptive names.
    /* 0x130 */ AccountDetailsMenu<TCreate> CreateMenu;
    /* 0x32C */ AccountDetailsMenu<TLogin> LoginMenu;
    /* 0x528 */ cNullMenuItem TitleItem;
    /* 0x544 */ cSpaceMenuItem SpaceItem;
    /* 0x55C */ cSubMenuItem CreateItem; // opens CreateMenu
    /* 0x578 */ cSubMenuItem LoginItem;  // opens LoginMenu
};

// The lobby's room list (name from the mangled symbols). Size 0x318.
template <class TCallback>
class LobbyMenu : public cMenu {
public:
    LobbyMenu(const TCallback& callback);
    virtual tMIR onCommand(cMenuItem* item, int command);
    void updaterooms(LobbyMan* lobby); // name from the mangled symbol

    // Item types from the constructor; plain descriptive names.
    /* 0x130 */ TCallback Callback;
    /* 0x134 */ cNullMenuItem TitleItem; // "Select Room"
    /* 0x150 */ cSpaceMenuItem SpaceItem;
    /* 0x168 */ cCommandMenuItem RoomItems[12];
};

// The lobby's chat page (name from the mangled symbols). Size 0x38C.
template <class TCallback>
class ChatMenu : public cMenu {
public:
    ChatMenu(const TCallback& callback);
    virtual tMIR onCommand(cMenuItem* item, int command);

    // Item types from the constructor; plain descriptive names.
    /* 0x130 */ TCallback Callback;
    /* 0x134 */ cNullMenuItem TitleItem; // "Chat Menu"
    /* 0x150 */ cSpaceMenuItem SpaceItem;
    /* 0x168 */ cTextMenuItem TextItem; // "Enter Chat:"
    /* 0x194 */ cCommandMenuItem MessageItems[14];
};

// The debug lobby page (class name from the PAL build's mangled template names).
class cDebugLobbyScreen : public cDebugScreen {
public:
    cDebugLobbyScreen();
    virtual ~cDebugLobbyScreen();
    virtual void update();
    virtual void draw();
    void updateConnect(); // unnamed; the last step of update
    void onLobbyEvent(online::Event* event); // unnamed; the page's response to a lobby event
    // Unnamed: run for lobby event 0xEF. Sets up a two-player network race and opens the channel to the
    // other player.
    void startNetworkRace();
    // Unnamed: keeps a lobby result and moves the page on from the one that was waiting for it (most pages then
    // show the continue menu; page 5 logs in straight away under -autolobby).
    void onLobbyResult(int result);
    // Closes every menu, keeps both texts as the lobby's account name and second account text, then connects.
    void login(const char* first, const char* second);
    void joinRoom(const char* room); // closes every menu, then joins the room without a password
    void sendChat(const char* message); // closes every menu, opens the one at 0x1044, then sends the text
    void createAccount(const char* first, const char* second); // closes every menu, then passes both texts on
    void openChatMenu(); // closes every menu and opens the one at 0x1534
    // Descriptive name: a room occupant was picked; closes every menu (user, the item's index, is not used).
    void selectUser(int user);

    // What RoomMenu runs when a user or the chat item is chosen (names from the mangled template arguments).
    struct OnSelectUser {
        OnSelectUser(cDebugLobbyScreen* screen) : Screen(screen) {}
        /* 0x0 */ cDebugLobbyScreen* Screen;
    };
    struct OnChat {
        OnChat(cDebugLobbyScreen* screen) : Screen(screen) {}
        /* 0x0 */ cDebugLobbyScreen* Screen;
    };
    void acceptChallenge(); // run when a challenge is accepted
    void declineChallenge(); // run when a challenge is declined

    // What ChallengeResponseMenu runs for its two items (names from the mangled template arguments).
    struct OnAcceptChallenge {
        OnAcceptChallenge(cDebugLobbyScreen* screen) : Screen(screen) {}
        /* 0x0 */ cDebugLobbyScreen* Screen;
    };
    struct OnDeclineChallenge {
        OnDeclineChallenge(cDebugLobbyScreen* screen) : Screen(screen) {}
        /* 0x0 */ cDebugLobbyScreen* Screen;
    };
    void cancelChallenge(); // closes every menu and opens the one at 0x1044
    void deletePersona(int id); // closes every menu, then passes the chosen item's ID on
    void createPersona(const char* name); // closes every menu, then passes the new persona's name on
    void selectPersona(int id); // like deletePersona and createPersona, for the chosen persona

    // The callbacks the lobby's menus run (names from the mangled template arguments).
    // The callbacks of the account, lobby and chat menus (names from the mangled template arguments).
    struct OnLogin {
        OnLogin(cDebugLobbyScreen* screen) : Screen(screen) {}
        // What AccountDetailsMenu<OnLogin>::onCommand runs with the two texts.
        void operator()(const char* first, const char* second) const { Screen->login(first, second); }
        /* 0x0 */ cDebugLobbyScreen* Screen;
    };
    struct OnSelectRoom {
        OnSelectRoom(cDebugLobbyScreen* screen) : Screen(screen) {}
        /* 0x0 */ cDebugLobbyScreen* Screen;
    };
    struct OnMessage {
        OnMessage(cDebugLobbyScreen* screen) : Screen(screen) {}
        /* 0x0 */ cDebugLobbyScreen* Screen;
    };
    struct OnCreate { // AccountDetailsMenu
        OnCreate(cDebugLobbyScreen* screen) : Screen(screen) {}
        // What AccountDetailsMenu<OnCreate>::onCommand runs with the two texts.
        void operator()(const char* first, const char* second) const { Screen->createAccount(first, second); }
        /* 0x0 */ cDebugLobbyScreen* Screen;
    };
    struct OnAbortChallenge { // AbortMenu
        OnAbortChallenge(cDebugLobbyScreen* screen) : Screen(screen) {}
        /* 0x0 */ cDebugLobbyScreen* Screen;
    };
    struct OnDeletePersona { // DeletePersonaMenu
        OnDeletePersona(cDebugLobbyScreen* screen) : Screen(screen) {}
        /* 0x0 */ cDebugLobbyScreen* Screen;
    };
    struct OnCreatePersona { // CreatePersonaMenu
        OnCreatePersona(cDebugLobbyScreen* screen) : Screen(screen) {}
        /* 0x0 */ cDebugLobbyScreen* Screen;
    };
    struct OnSelectPersona { // PersonaMenu (with OnCreatePersona and OnDeletePersona)
        OnSelectPersona(cDebugLobbyScreen* screen) : Screen(screen) {}
        /* 0x0 */ cDebugLobbyScreen* Screen;
    };

    /* 0x0004 */ int LobbyState; // descriptive name: which page the lobby shows (each handler sets its own value)
    /* 0x0008 */ cMenuSys MenuSys;
    /* 0x0070 */ AccountMenu<OnCreate, OnLogin> mAccountMenu;
    /* 0x0604 */ ContinueMenu mContinueMenu;
    /* 0x074C */ PersonaMenu<OnSelectPersona, OnCreatePersona, OnDeletePersona> mPersonaMenu;
    /* 0x0D2C */ LobbyMenu<OnSelectRoom> mLobbyMenu;
    /* 0x1044 */ RoomMenu<OnSelectUser, OnChat> mRoomMenu; // the menu the handlers open while they wait
    /* 0x1534 */ ChatMenu<OnMessage> mChatMenu; // the menu openChatMenu opens
    /* 0x18C0 */ ChallengeResponseMenu<OnAcceptChallenge, OnDeclineChallenge> mChallengeMenu;
    /* 0x1AAC */ AbortMenu<OnAbortChallenge> mAbortMenu;
    /* 0x1C04 */ cBXString UserName; // descriptive names: the user name and password login keeps
    /* 0x1C08 */ cBXString Password;
    /* 0x1C0C */ cBXString Challenger; // descriptive name: the other player of a challenge
    /* 0x1C10 */ int RaceChannel; // descriptive name: the race's DirtySock channel (startNetworkRace)
    /* 0x1C14 */ int LastResult; // descriptive name: the last result onLobbyResult was given
};

// The debug front end. Only the members used by decompiled code are declared.
class cDebugFE : public cFadeScreen {
public:
    cDebugFE();
    ~cDebugFE();
    void purge();
    void gainFocus();
    bool loseFocus();
    void load();
    void update();
    bool render();

    // PSP names; the PSP build has one screen.
    /* 0x0C */ cDebugScreen* Screens[2];
    /* 0x14 */ cDebugScreen* ActiveScreen;
    /* 0x18 */ cFont* Font;
    /* 0x1C */ int ParticleTID;
    /* 0x20 */ int BoxTID;
    /* 0x24 */ cHeartBeat HeartBeat;
};

// The debug lobby page while it exists (unnamed; the constructor sets it and the destructor clears it).
extern cDebugLobbyScreen* gpDebugLobbyScreen;


// The real build links every function from asm; only the objdiff build instantiates these (an implicit
// instantiation would clash with the asm copies).
#ifdef SKIP_ASM
#include "online/lobbyman.h"

// "No users in room" (inline/debugfe_1DAAC8's .rodata).
extern const char D_00467E00[];
// "Receiving Room List..." (inline/debugfe_1DAAC8's .rodata).
extern const char D_00467DE8[];
// The empty string (defined in fe/festatecharsetup).
extern const char D_004A1408[];
// The 14 canned chat messages ("Don't be so humble - you're not that great.", "Assassins!", ...), in the unsplit
// .data.
extern const char* const kChatMessages[14]; // descriptive name

// Template members; inline/debugfe_1DAAC8 instantiates the copies.

template <class TCallback>
CreatePersonaMenu<TCallback>::CreatePersonaMenu(const TCallback& callback)
    : Callback(callback), TitleItem("Create Persona"), SpaceItem(14), NameItem("Persona Name:", ""),
      CreateItem(0, "Create", 0)
{
    addItem(&TitleItem, -1);
    addItem(&SpaceItem, -1);
    addItem(&NameItem, -1);
    addItem(&CreateItem, -1);
}

template <class TCallback>
DeletePersonaMenu<TCallback>::DeletePersonaMenu(const TCallback& callback)
    : Callback(callback), TitleItem("Delete Persona"), SpaceItem(14)
{
    addItem(&TitleItem, -1);
    addItem(&SpaceItem, -1);
    for (int i = 0; i < 4; i++) {
        addItem(&PersonaItems[i], -1);
    }
}

template <class TSelect, class TCreate, class TDelete>
PersonaMenu<TSelect, TCreate, TDelete>::PersonaMenu(const TSelect& select, const TCreate& create,
                                                    const TDelete& remove)
    : CreateMenu(create), DeleteMenu(remove), SelectCallback(select), TitleItem("Select Persona"), SpaceItem(14),
      CreateItem(&CreateMenu, "Create Persona"), DeleteItem(&DeleteMenu, "Delete Persona")
{
    addItem(&TitleItem, -1);
    addItem(&SpaceItem, -1);
    for (int i = 0; i < 4; i++) {
        addItem(&PersonaItems[i], -1);
    }
    addItem(&CreateItem, -1);
    addItem(&DeleteItem, -1);
}

// The room items start empty; updaterooms fills them in.
template <class TCallback>
LobbyMenu<TCallback>::LobbyMenu(const TCallback& callback) : Callback(callback), TitleItem("Select Room"), SpaceItem(14)
{
    addItem(&TitleItem, -1);
    addItem(&SpaceItem, -1);
    for (int i = 0; i < 12; i++) {
        addItem(&RoomItems[i], -1);
    }
}

// The user items start empty; updateusers fills them in. The chat item's ID is -2.
template <class TSelect, class TChat>
RoomMenu<TSelect, TChat>::RoomMenu(const TSelect& select, const TChat& chat)
    : SelectCallback(select), ChatCallback(chat), TitleItem("Room Occupants"), SpaceItem(14), ChatItem(-2, "Chat", 0)
{
    addItem(&TitleItem, -1);
    addItem(&SpaceItem, -1);
    for (int i = 0; i < 24; i++) {
        addItem(&UserItems[i], -1);
    }
    addItem(&ChatItem, -1);
}

// Each message item's ID is its index and its caption the canned message; the text item is never added.
template <class TCallback>
ChatMenu<TCallback>::ChatMenu(const TCallback& callback)
    : Callback(callback), TitleItem("Chat Menu"), SpaceItem(14), TextItem("Enter Chat:", D_004A1408)
{
    addItem(&TitleItem, -1);
    addItem(&SpaceItem, -1);
    for (int i = 0; i < 14; i++) {
        cCommandMenuItem* item = &MessageItems[i];
        item->ID = i;
        item->setCaption(kChatMessages[i]);
        addItem(item, -1);
    }
}

// The name item starts empty; the lobby sets it to the challenging player's name.
template <class TAccept, class TDecline>
ChallengeResponseMenu<TAccept, TDecline>::ChallengeResponseMenu(const TAccept& accept, const TDecline& decline)
    : AcceptCallback(accept), DeclineCallback(decline), TitleItem("You've been Challenged!"), ByItem("by"),
      NameItem(""), SpaceItem(14), AcceptItem(0, "Accept", 0), DeclineItem(1, "Decline", 0)
{
    addItem(&TitleItem, -1);
    addItem(&ByItem, -1);
    addItem(&NameItem, -1);
    addItem(&SpaceItem, -1);
    addItem(&AcceptItem, -1);
    addItem(&DeclineItem, -1);
}

template <class TCallback>
AbortMenu<TCallback>::AbortMenu(const TCallback& callback) : Callback(callback), AbortItem(0, "Abort", 0)
{
    addItem(&AbortItem, -1);
}

// One active item per room (the item ID is the room's index), or an inactive-ID "Receiving Room List..." line; the
// rest are switched off.
template <class TCallback>
void LobbyMenu<TCallback>::updaterooms(LobbyMan* lobby)
{
    int i = 0;
    int count = lobby->getRoomCount();
    for (; i < count; i++) {
        RoomItems[i].setCaption(lobby->getRoomName(i));
        RoomItems[i].activate(1);
        RoomItems[i].ID = i;
    }
    if (i == 0) {
        RoomItems[0].setCaption(D_00467DE8);
        RoomItems[0].activate(1);
        i = 1;
        RoomItems[0].ID = -1;
    }
    for (; i < 12; i++) {
        RoomItems[i].activate(0);
    }
}

// One active item per player in the room (the item ID is the player's index), or an inactive-ID "No users in
// room" line; the rest are switched off.
template <class TSelect, class TChat>
void RoomMenu<TSelect, TChat>::updateusers(LobbyMan* lobby)
{
    int i = 0;
    int count = lobby->getUserCount();

    for (; i < count; i++) {
        UserItems[i].setCaption(lobby->getUserName(i, 0));
        UserItems[i].activate(1);
        UserItems[i].ID = i;
    }
    if (i == 0) {
        UserItems[0].setCaption(D_00467E00);
        UserItems[0].activate(1);
        i = 1;
        UserItems[0].ID = -1;
    }
    for (; i < 24; i++) {
        UserItems[i].activate(0);
    }
}

// A separate inline for the caption keeps its own item address (the original did not share it with the call).
static inline void SetCaption(cCommandMenuItem* item, const char* caption)
{
    item->Caption = caption;
}

// Fills the delete menu from the lobby personas: every persona but the first (which is never offered) gets an item
// with its name as caption and its index as ID; the remaining items are switched off.
template <class TCallback>
void DeletePersonaMenu<TCallback>::setpersonas(LobbyMan* lobby)
{
    int i = 0;
    while (i < lobby->numpersonas - 1) {
        int next = i + 1;
        SetCaption(&PersonaItems[i], (lobby->personas + next)->Str);
        PersonaItems[i].activate(1);
        (PersonaItems + i)->ID = next;
        i = next;
    }
    while (i < 4) {
        PersonaItems[i].activate(0);
        i++;
    }
}

// Fills the persona items from the lobby personas: each gets its name as caption and its index as ID, the rest are
// switched off. Then refreshes the delete menu, enables the delete item from 2 personas up and the create item while
// there are fewer than 4.
template <class TSelect, class TCreate, class TDelete>
void PersonaMenu<TSelect, TCreate, TDelete>::setpersonas(LobbyMan* lobby)
{
    int i;
    for (i = 0; i < lobby->numpersonas; i++) {
        PersonaItems[i].setCaption(lobby->personas[i]);
        PersonaItems[i].activate(1);
        PersonaItems[i].ID = i;
    }
    for (; i < 4; i++) {
        PersonaItems[i].activate(0);
    }
    DeleteMenu.setpersonas(lobby);
    DeleteItem.activate(lobby->numpersonas >= 2);
    CreateItem.activate(lobby->numpersonas < 4);
}

// Template members; inline/debugfe_1DBAB8 instantiates the copies.

template <class TCallback>
tMIR AbortMenu<TCallback>::onCommand(cMenuItem* item, int command)
{
    Callback.Screen->cancelChallenge();
    return MIR_Null;
}

template <class TAccept, class TDecline>
tMIR ChallengeResponseMenu<TAccept, TDecline>::onCommand(cMenuItem* item, int command)
{
    int id = item->getID();
    if (id == 0) {
        AcceptCallback.Screen->acceptChallenge();
    } else if (id == 1) {
        DeclineCallback.Screen->declineChallenge();
    }
    return MIR_Null;
}

// Each message item sends its caption.
template <class TCallback>
tMIR ChatMenu<TCallback>::onCommand(cMenuItem* item, int command)
{
    Callback.Screen->sendChat(static_cast<cCommandMenuItem*>(item)->getCaption());
    return MIR_Null;
}

template <class TSelect, class TChat>
tMIR RoomMenu<TSelect, TChat>::onCommand(cMenuItem* item, int command)
{
    int id = item->getID();
    if (id == -2) {
        ChatCallback.Screen->openChatMenu();
    } else if (id != -1) {
        SelectCallback.Screen->selectUser(id);
    }
    return MIR_Null;
}

// A room item's ID is the room's index; joinRoom still takes it as a const char* (see the LobbyMan room-index
// follow-up).
template <class TCallback>
tMIR LobbyMenu<TCallback>::onCommand(cMenuItem* item, int command)
{
    int id = item->getID();
    if (id >= 0) {
        Callback.Screen->joinRoom(reinterpret_cast<const char*>(id));
    }
    return MIR_Null;
}

template <class TSelect, class TCreate, class TDelete>
tMIR PersonaMenu<TSelect, TCreate, TDelete>::onCommand(cMenuItem* item, int command)
{
    SelectCallback.Screen->selectPersona(item->getID());
    return MIR_Null;
}

template <class TCallback>
tMIR CreatePersonaMenu<TCallback>::onCommand(cMenuItem* item, int command)
{
    Callback.Screen->createPersona(NameItem.Text);
    return MIR_Null;
}

template <class TCallback>
tMIR DeletePersonaMenu<TCallback>::onCommand(cMenuItem* item, int command)
{
    Callback.Screen->deletePersona(item->getID());
    return MIR_Null;
}

template <class TCallback>
tMIR AccountDetailsMenu<TCallback>::onCommand(cMenuItem* item, int command)
{
    Callback(FirstItem.Text, SecondItem.Text);
    return MIR_Null;
}

#endif

#endif
