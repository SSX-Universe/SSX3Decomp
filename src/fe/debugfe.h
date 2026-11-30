#ifndef FE_DEBUGFE_H
#define FE_DEBUGFE_H

#include "common.h"
#include "fe/fadescreen.h"
#include "be/belibrary.h"
#include "world/world.h"
#include "util/menu.h"
#include "bx/bxstring.h"

class cFont;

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
    // Marks the sections found in the big file; false if it couldn't be read.
    bool checkLocation(int count, cWorld::tWorldSectionScan* sections, const char* bigFile);
    // Whether a location can start a world circuit or big mountain run.
    bool testWCBAMStartLocation(eBELocationID location);
    int getNextWCBAMStartLocation(int location);
    int getPrevWCBAMStartLocation(int location);
    bool legalTrackMode(int location, eBEGameMode mode);
    int getNextLocation(int location, eBEGameMode mode);
    int getPrevLocation(int location, eBEGameMode mode);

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
    // Makes that image the active one, or none (-1) if it is out of range; returns true (unnamed).
    bool func_0017AC98(int image);

    /* 0x00 */ int* mpiImageTID;
    /* 0x04 */ int miNumImage;
    /* 0x08 */ int miActiveImage;
};

// The pulsing heartbeat effect. Size 0x214.
class cHeartBeat {
public:
    void update();
    void draw(int textureId);

    // PSP names and layout.
    /* 0x000 */ t2Vector Angle;
    /* 0x008 */ t2Vector Phase;
    /* 0x010 */ t2Vector History[64];
    /* 0x210 */ int HistoryIdx;
};

// A page of the debug front end.
class cDebugScreen {
public:
    virtual ~cDebugScreen();
    virtual void update();
    virtual void draw();
};

// The debug menu's main page. Only the members used by decompiled code are declared.
class cDebugMenuScreen : public cDebugScreen {
public:
    cDebugMenuScreen();
    int getMaxAIRiders(eBEGamePath path, eBEGameMode mode, eBEGameEvent event);
    void setGamePath(int path);

    /* 0x0004 */ char Unknown0004[0x8C34];
    /* 0x8C38 */ int LastGamePathGameMode[3]; // PSP 0x8844
    /* 0x8C44 */ char Unknown8C44[0x4];
};

// The debug lobby page (class name from the PAL build's mangled template names).
class cDebugLobbyScreen : public cDebugScreen {
public:
    cDebugLobbyScreen();
    virtual ~cDebugLobbyScreen();
    virtual void update();
    void func_0017DB18(); // unnamed; the last step of update
    // Closes every menu, keeps both texts as the lobby's account name and second account text, then connects.
    void func_0017E118(const char* first, const char* second);
    void func_0017E2F8(const char* room); // closes every menu, then joins the room without a password
    void func_0017E418(const char* message); // closes every menu, opens the one at 0x1044, then sends the text
    void func_0017E030(const char* first, const char* second); // closes every menu, then passes both texts on
    void func_0017E3B8(); // closes every menu and opens the one at 0x1534
    void func_0017E368(); // closes every menu

    // What RoomMenu runs when a user or the chat item is chosen (names from the mangled template arguments).
    struct OnSelectUser {
        /* 0x0 */ cDebugLobbyScreen* Screen;
    };
    struct OnChat {
        /* 0x0 */ cDebugLobbyScreen* Screen;
    };
    void func_0017E490(); // run when a challenge is accepted
    void func_0017E4F0(); // run when a challenge is declined

    // What ChallengeResponseMenu runs for its two items (names from the mangled template arguments).
    struct OnAcceptChallenge {
        /* 0x0 */ cDebugLobbyScreen* Screen;
    };
    struct OnDeclineChallenge {
        /* 0x0 */ cDebugLobbyScreen* Screen;
    };
    void func_0017E558(); // closes every menu and opens the one at 0x1044
    void func_0017E228(int id); // closes every menu, then passes the chosen item's ID on
    void func_0017E1C0(const char* name); // closes every menu, then passes the new persona's name on
    void func_0017E290(int id); // like func_0017E228 and func_0017E1C0, for the chosen persona

    // The callbacks the lobby's menus run (names from the mangled template arguments).
    struct OnCreate { // AccountDetailsMenu
        /* 0x0 */ cDebugLobbyScreen* Screen;
    };
    struct OnAbortChallenge { // AbortMenu
        /* 0x0 */ cDebugLobbyScreen* Screen;
    };
    struct OnDeletePersona { // DeletePersonaMenu
        /* 0x0 */ cDebugLobbyScreen* Screen;
    };
    struct OnCreatePersona { // CreatePersonaMenu
        /* 0x0 */ cDebugLobbyScreen* Screen;
    };
    struct OnSelectPersona { // PersonaMenu (with OnCreatePersona and OnDeletePersona)
        /* 0x0 */ cDebugLobbyScreen* Screen;
    };

    /* 0x0004 */ int Unknown0004; // which page the lobby shows (each handler sets its own value)
    /* 0x0008 */ cMenuSys MenuSys;
    /* 0x0070 */ char Unknown0070[0xFD4];
    /* 0x1044 */ char Unknown1044[0x4F0]; // the menu the handlers open while they wait starts here
    /* 0x1534 */ char Unknown1534[0x6D0]; // the menu func_0017E3B8 opens starts here
    /* 0x1C04 */ cBXString Unknown1C04; // the two texts func_0017E118 keeps
    /* 0x1C08 */ cBXString Unknown1C08;
    /* 0x1C0C */ cBXString Unknown1C0C; // the other player of a challenge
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

// A menu of personas to delete (name from the mangled symbols). Only the callback is declared.
template <class TCallback>
class DeletePersonaMenu : public cMenu {
public:
    virtual tMIR onCommand(cMenuItem* item, int command);

    /* 0x130 */ TCallback Callback;
};

// A menu that asks for a new persona's name (name from the mangled symbols). Only the callback and the
// name's text item are declared.
template <class TCallback>
class CreatePersonaMenu : public cMenu {
public:
    CreatePersonaMenu(const TCallback& callback);
    virtual tMIR onCommand(cMenuItem* item, int command);

    /* 0x130 */ TCallback Callback;
    /* 0x134 */ char Unknown134[0x34];
    /* 0x168 */ cTextMenuItem NameItem;
};

// The personas menu (name from the mangled symbols). Only the select callback is declared.
template <class TSelect, class TCreate, class TDelete>
class PersonaMenu : public cMenu {
public:
    virtual tMIR onCommand(cMenuItem* item, int command);

    /* 0x130 */ char Unknown130[0x3B0];
    /* 0x4E0 */ TSelect SelectCallback;
};

// A menu with two text items for an account's details (name from the mangled symbols). Only the callback and
// the two text items are declared.
template <class TCallback>
class AccountDetailsMenu : public cMenu {
public:
    AccountDetailsMenu(const TCallback& callback);
    virtual tMIR onCommand(cMenuItem* item, int command);

    /* 0x130 */ TCallback Callback;
    /* 0x134 */ char Unknown134[0x34];
    /* 0x168 */ cTextMenuItem FirstItem;
    /* 0x194 */ cTextMenuItem SecondItem;
};

// A lobby room's menu (name from the mangled symbols). Only the two callbacks are declared. Item ID -2 is
// the chat item; -1 does nothing; any other ID is a user.
template <class TSelect, class TChat>
class RoomMenu : public cMenu {
public:
    virtual tMIR onCommand(cMenuItem* item, int command);

    /* 0x130 */ TSelect SelectCallback;
    /* 0x134 */ TChat ChatCallback;
};

// The accept (item 0) or decline (item 1) menu for a challenge (name from the mangled symbols). Only the two
// callbacks are declared.
template <class TAccept, class TDecline>
class ChallengeResponseMenu : public cMenu {
public:
    virtual tMIR onCommand(cMenuItem* item, int command);

    /* 0x130 */ TAccept AcceptCallback;
    /* 0x134 */ TDecline DeclineCallback;
};

// The debug front end. Only the members used by decompiled code are declared.
class cDebugFE : public cFadeScreen {
public:
    cDebugFE();
    ~cDebugFE();
    void purge();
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

#endif
