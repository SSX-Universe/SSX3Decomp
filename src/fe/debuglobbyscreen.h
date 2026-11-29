#ifndef FE_DEBUGLOBBYSCREEN_H
#define FE_DEBUGLOBBYSCREEN_H

#include "common.h"
#include "util/menu.h"

// The debug build's online lobby screen. Only its menus' callbacks are declared.
class cDebugLobbyScreen {
public:
    // What a menu calls back with: just the screen that opened it, as far as decompiled code shows.
    struct OnCreatePersona {
        /* 0x0 */ cDebugLobbyScreen* Screen;
    };
    struct OnDeletePersona {
        /* 0x0 */ cDebugLobbyScreen* Screen;
    };
};

// The menu that picks a persona to delete. Size 0x1F8.
template <class T> class DeletePersonaMenu : public cMenu {
public:
    DeletePersonaMenu(const T& callback) : Callback(callback), Title("Delete Persona"), Space(14)
    {
        addItem(&Title, -1);
        addItem(&Space, -1);
        for (int i = 0; i < 4; i++) {
            addItem(&Personas[i], -1);
        }
    }

    /* 0x130 */ T Callback;
    /* 0x134 */ cNullMenuItem Title;
    /* 0x150 */ cSpaceMenuItem Space;
    /* 0x168 */ cCommandMenuItem Personas[4];
};

// The menu that creates a persona. Size 0x1B8.
template <class T> class CreatePersonaMenu : public cMenu {
public:
    CreatePersonaMenu(const T& callback)
        : Callback(callback), Title("Create Persona"), Space(14), Name("Persona Name:", ""), Create(0, "Create", 0)
    {
        addItem(&Title, -1);
        addItem(&Space, -1);
        addItem(&Name, -1);
        addItem(&Create, -1);
    }

    /* 0x130 */ T Callback;
    /* 0x134 */ cNullMenuItem Title;
    /* 0x150 */ cSpaceMenuItem Space;
    /* 0x168 */ cTextMenuItem Name;
    /* 0x194 */ cCommandMenuItem Create;
};

#endif /* FE_DEBUGLOBBYSCREEN_H */
