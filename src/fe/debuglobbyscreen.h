#ifndef FE_DEBUGLOBBYSCREEN_H
#define FE_DEBUGLOBBYSCREEN_H

#include "common.h"
#include "util/menu.h"

// The debug build's online lobby screen. Only its menus' callbacks are declared.
class cDebugLobbyScreen {
public:
    // What a menu calls back with: just the screen that opened it, as far as decompiled code shows.
    struct OnSelectPersona {
        /* 0x0 */ cDebugLobbyScreen* Screen;
    };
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
    // Out of line: PersonaMenu calls it rather than inlining it.
    DeletePersonaMenu(const T& callback);

    /* 0x130 */ T Callback;
    /* 0x134 */ cNullMenuItem Title;
    /* 0x150 */ cSpaceMenuItem Space;
    /* 0x168 */ cCommandMenuItem Personas[4];
};

// The menu that creates a persona. Size 0x1B8.
template <class T> class CreatePersonaMenu : public cMenu {
public:
    // Out of line: PersonaMenu calls it rather than inlining it.
    CreatePersonaMenu(const T& callback);

    /* 0x130 */ T Callback;
    /* 0x134 */ cNullMenuItem Title;
    /* 0x150 */ cSpaceMenuItem Space;
    /* 0x168 */ cTextMenuItem Name;
    /* 0x194 */ cCommandMenuItem Create;
};

template <class T>
DeletePersonaMenu<T>::DeletePersonaMenu(const T& callback) : Callback(callback), Title("Delete Persona"), Space(14)
{
    addItem(&Title, -1);
    addItem(&Space, -1);
    for (int i = 0; i < 4; i++) {
        addItem(&Personas[i], -1);
    }
}

template <class T>
CreatePersonaMenu<T>::CreatePersonaMenu(const T& callback)
    : Callback(callback), Title("Create Persona"), Space(14), Name("Persona Name:", ""), Create(0, "Create", 0)
{
    addItem(&Title, -1);
    addItem(&Space, -1);
    addItem(&Name, -1);
    addItem(&Create, -1);
}

// The debug lobby's persona menu: pick one of four personas, or open the create and delete menus. Size 0x5E0.
template <class S, class C, class D> class PersonaMenu : public cMenu {
public:
    PersonaMenu(const S& onSelect, const C& onCreate, const D& onDelete)
        : mCreateMenu(onCreate), mDeleteMenu(onDelete), Callback(onSelect), Title("Select Persona"), Space(14),
          CreateItem(&mCreateMenu, "Create Persona"), DeleteItem(&mDeleteMenu, "Delete Persona")
    {
        addItem(&Title, -1);
        addItem(&Space, -1);
        for (int i = 0; i < 4; i++) {
            addItem(&Personas[i], -1);
        }
        addItem(&CreateItem, -1);
        addItem(&DeleteItem, -1);
    }

    /* 0x130 */ CreatePersonaMenu<C> mCreateMenu;
    /* 0x2E8 */ DeletePersonaMenu<D> mDeleteMenu;
    /* 0x4E0 */ S Callback;
    /* 0x4E4 */ cNullMenuItem Title;
    /* 0x500 */ cSpaceMenuItem Space;
    /* 0x518 */ cCommandMenuItem Personas[4];
    /* 0x5A8 */ cSubMenuItem CreateItem;
    /* 0x5C4 */ cSubMenuItem DeleteItem;
};

#endif /* FE_DEBUGLOBBYSCREEN_H */
