#include "common.h"
#include "fe/debugfe.h"
#include "main/ssxapp.h"
#include "string.h"

// The debug lobby's account menus (template constructors; this unit is misnamed, see the split notes).

// The title is "Create Account" for both instantiations. The two text items start from the player's saved name
// and password.
template <class TCallback>
AccountDetailsMenu<TCallback>::AccountDetailsMenu(const TCallback& callback, const char* doneCaption)
    : Callback(callback), TitleItem("Create Account"), SpaceItem(10), FirstItem("Login Name:", ""),
      SecondItem("Password:", ""), DoneItem(0, doneCaption, 0), BackItem("Cancel")
{
    addItem(&TitleItem, -1);
    addItem(&SpaceItem, -1);
    addItem(&FirstItem, -1);
    addItem(&SecondItem, -1);
    addItem(&DoneItem, -1);
    addItem(&BackItem, -1);
    FirstItem.Text[0] = 0;
    strncat(FirstItem.Text, SSXApp->UserName, 15);
    SecondItem.Text[0] = 0;
    strncat(SecondItem.Text, SSXApp->Password, 15);
}

template <class TCreate, class TLogin>
AccountMenu<TCreate, TLogin>::AccountMenu(const TCreate& create, const TLogin& login)
    : CreateMenu(create, "Create Account"), LoginMenu(login, "Login"), TitleItem("Login Method"), SpaceItem(10),
      CreateItem(&CreateMenu, "Create Account"), LoginItem(&LoginMenu, "Login")
{
    addItem(&TitleItem, -1);
    addItem(&SpaceItem, -1);
    addItem(&CreateItem, -1);
    addItem(&LoginItem, -1);
}

INCLUDE_ASM("path/patheditmenu", __t18AccountDetailsMenu1ZQ217cDebugLobbyScreen8OnCreateRCQ217cDebugLobbyScreen8OnCreatePCc);
#ifdef SKIP_ASM
template AccountDetailsMenu<cDebugLobbyScreen::OnCreate>::AccountDetailsMenu(const cDebugLobbyScreen::OnCreate& callback,
                                                                             const char* doneCaption);
#endif

INCLUDE_ASM("path/patheditmenu", __t18AccountDetailsMenu1ZQ217cDebugLobbyScreen7OnLoginRCQ217cDebugLobbyScreen7OnLoginPCc);
#ifdef SKIP_ASM
template AccountDetailsMenu<cDebugLobbyScreen::OnLogin>::AccountDetailsMenu(const cDebugLobbyScreen::OnLogin& callback,
                                                                            const char* doneCaption);
#endif

INCLUDE_ASM("path/patheditmenu", __t11AccountMenu2ZQ217cDebugLobbyScreen8OnCreateZQ217cDebugLobbyScreen7OnLoginRCQ217cDebugLobbyScreen8OnCreateRCQ217cDebugLobbyScreen7OnLogin);
#ifdef SKIP_ASM
template AccountMenu<cDebugLobbyScreen::OnCreate, cDebugLobbyScreen::OnLogin>::AccountMenu(
    const cDebugLobbyScreen::OnCreate& create, const cDebugLobbyScreen::OnLogin& login);
#endif

INCLUDE_RODATA("path/patheditmenu", D_00467A20);

INCLUDE_RODATA("path/patheditmenu", D_00467A30);

INCLUDE_RODATA("path/patheditmenu", D_00467A40);

INCLUDE_RODATA("path/patheditmenu", D_00467A50);

INCLUDE_RODATA("path/patheditmenu", D_00467A58);

INCLUDE_RODATA("path/patheditmenu", D_00467A60);

INCLUDE_RODATA("path/patheditmenu", D_00467A70);

INCLUDE_RODATA("path/patheditmenu", D_00467A80);

INCLUDE_RODATA("path/patheditmenu", D_00467A90);

INCLUDE_RODATA("path/patheditmenu", D_00467A98);

INCLUDE_RODATA("path/patheditmenu", D_00467AA8);

INCLUDE_RODATA("path/patheditmenu", D_00467AB8);

INCLUDE_RODATA("path/patheditmenu", D_00467AC8);

INCLUDE_RODATA("path/patheditmenu", D_00467AD8);

INCLUDE_RODATA("path/patheditmenu", D_00467AE0);

INCLUDE_RODATA("path/patheditmenu", D_00467AF0);

INCLUDE_RODATA("path/patheditmenu", D_00467B00);

INCLUDE_RODATA("path/patheditmenu", D_00467B30);

INCLUDE_RODATA("path/patheditmenu", D_00467B40);

INCLUDE_RODATA("path/patheditmenu", D_00467B70);

INCLUDE_RODATA("path/patheditmenu", D_00467BA8);

INCLUDE_RODATA("path/patheditmenu", D_00467BD0);

INCLUDE_RODATA("path/patheditmenu", D_00467C08);

INCLUDE_RODATA("path/patheditmenu", D_00467C28);

INCLUDE_RODATA("path/patheditmenu", D_00467C58);

INCLUDE_RODATA("path/patheditmenu", D_00467C88);

INCLUDE_RODATA("path/patheditmenu", D_00467CC8);

INCLUDE_RODATA("path/patheditmenu", D_00467CF0);

INCLUDE_RODATA("path/patheditmenu", D_00467D20);

INCLUDE_RODATA("path/patheditmenu", D_00467D38);

INCLUDE_RODATA("path/patheditmenu", D_00467D70);

INCLUDE_RODATA("path/patheditmenu", D_00467DA8);

INCLUDE_RODATA("path/patheditmenu", D_00467DC0);

INCLUDE_RODATA("path/patheditmenu", D_00467DC8);

INCLUDE_RODATA("path/patheditmenu", D_00467DD0);

INCLUDE_RODATA("path/patheditmenu", D_00467DD8);

INCLUDE_RODATA("path/patheditmenu", D_00467DE0);

