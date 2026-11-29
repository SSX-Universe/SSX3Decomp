#include "common.h"
#include "fe/festateruleselect.h"
#include "ui/uistate.h"
#include "ui/uithing.h"
#include "ui/uipair.h"
#include "ui/uitext.h"
#include "ui/uimenu.h"
#include "ui/uilistbox.h"
#include "bx/hashname.h"
#include "be/beintplayer.h"
#include "be/beintcharacter.h"
#include "be/be.h"
#include "be/berules.h"
#include "ui/uiscreen.h"

INCLUDE_RODATA("fe/festateruleselect", D_0045FA80);

INCLUDE_RODATA("fe/festateruleselect", D_0045FA90);

INCLUDE_RODATA("fe/festateruleselect", D_0045FAA8);

INCLUDE_RODATA("fe/festateruleselect", D_0045FAC0);

INCLUDE_RODATA("fe/festateruleselect", D_0045FAD8);

INCLUDE_ASM("fe/festateruleselect", cFEStateRuleSelect_setupMenu);

INCLUDE_RODATA("fe/festateruleselect", D_0045FB10);

INCLUDE_RODATA("fe/festateruleselect", D_0045FB20);

INCLUDE_ASM("fe/festateruleselect", cFEStateRuleSelect_onCreateScreen);

INCLUDE_ASM("fe/festateruleselect", onGainFocus__18cFEStateRuleSelectP8cUIState);
#ifdef SKIP_ASM
void cFEStateRuleSelect::onGainFocus(cUIState* state)
{
    cUIState::onGainFocus(state);
}
#endif

INCLUDE_ASM("fe/festateruleselect", func_00191C68);

INCLUDE_ASM("fe/festateruleselect", onWidgetPair__18cFEStateRuleSelectP7cUIPairUi);
#ifdef SKIP_ASM
int cFEStateRuleSelect::onWidgetPair(cUIPair* pair, unsigned int message)
{
    // cUIPair is a widget; ui/uipair.h doesn't declare its base yet.
    return pair->getHashName() == GetHashValue32("0") ? 0x101 : 0x100;
}
#endif

INCLUDE_ASM("fe/festateruleselect", func_00191E48);

INCLUDE_ASM("fe/festateruleselect", func_00192088);

INCLUDE_ASM("fe/festateruleselect", func_00192240);

INCLUDE_ASM("fe/festateruleselect", func_00192380);

INCLUDE_ASM("fe/festateruleselect", func_00192488);

INCLUDE_ASM("fe/festateruleselect", __19cBraggingRightsMenu);
#ifdef SKIP_ASM
cBraggingRightsMenu::cBraggingRightsMenu()
{
    for (int i = 0; i < 8; i++) {
        mpListBox[i] = 0;
    }
    mpPlayerMenu = 0;
    mcItemEnableFlag = 0;
    mbConfirmed = false;
    mpGroup = 0;
}
#endif

INCLUDE_ASM("fe/festateruleselect", setConfirmed__19cBraggingRightsMenub);
#ifdef SKIP_ASM
void cBraggingRightsMenu::setConfirmed(bool confirmed)
{
    mbConfirmed = confirmed;
    for (int i = 0; i < 8; i++) {
        if (mpListBox[i]) {
            mpListBox[i]->setStatic(confirmed);
        }
    }
}
#endif

INCLUDE_ASM("fe/festateruleselect", func_001927B0__19cBraggingRightsMenu);
#ifdef SKIP_ASM
// No source name. Only a named return value from an inline reproduces how retail builds each colour in the call.
static inline tARGB makeColour(float a, float r, float g, float b) return colour
{
    colour.set(a, r, g, b);
}

void cBraggingRightsMenu::func_001927B0()
{
    if (mpPlayerMenu) {
        int selected = static_cast<signed char>(mpPlayerMenu->mScrollItemCurrent);
        for (int i = 0; i < 8; i++) {
            if (mpListBox[i] && isItemEnable(i)) {
                if (i == selected) {
                    mpListBox[i]->setColour(makeColour(1.0f, 1.0f, 1.0f, 1.0f));
                } else if (mpListBox[i]->getCurrentEntryData()) {
                    mpListBox[i]->setColour(makeColour(1.0f, 151.0f * (1.0f / 255.0f), 11.0f * (1.0f / 255.0f), 0.0f));
                } else {
                    mpListBox[i]->setColour(makeColour(1.0f, 37.0f * (1.0f / 255.0f), 7.0f * (1.0f / 255.0f), 5.0f * (1.0f / 255.0f)));
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festateruleselect", findListBoxP__19cBraggingRightsMenuP10cUIListBox);
#ifdef SKIP_ASM
int cBraggingRightsMenu::findListBoxP(cUIListBox* listBox)
{
    for (int i = 0; i < 8; i++) {
        if (mpListBox[i] == listBox) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/festateruleselect", isItemEnable__19cBraggingRightsMenui);
#ifdef SKIP_ASM
bool cBraggingRightsMenu::isItemEnable(int item)
{
    return (mcItemEnableFlag & static_cast<signed char>(1 << item)) != 0;
}
#endif

INCLUDE_ASM("fe/festateruleselect", setEnableFlag__19cBraggingRightsMenui);
#ifdef SKIP_ASM
void cBraggingRightsMenu::setEnableFlag(int flag)
{
    mcItemEnableFlag = flag;
}
#endif

INCLUDE_ASM("fe/festateruleselect", func_00192970);

INCLUDE_ASM("fe/festateruleselect", __22cFEStateBraggingRightsP9cUIEngine);
#ifdef SKIP_ASM
cFEStateBraggingRights::cFEStateBraggingRights(cUIEngine* engine) : cFEStateNet(engine, 0)
{
    setHashName(0x14);
    Unknown738 = 0;
}
#endif

INCLUDE_RODATA("fe/festateruleselect", D_0045FBC8);

INCLUDE_RODATA("fe/festateruleselect", D_0045FBE0);

INCLUDE_RODATA("fe/festateruleselect", D_0045FBF8);

INCLUDE_RODATA("fe/festateruleselect", D_0045FC10);

INCLUDE_RODATA("fe/festateruleselect", D_0045FC28);

INCLUDE_RODATA("fe/festateruleselect", D_0045FC40);

INCLUDE_RODATA("fe/festateruleselect", D_0045FC58);

INCLUDE_RODATA("fe/festateruleselect", D_0045FC70);

INCLUDE_RODATA("fe/festateruleselect", D_0045FC88);

INCLUDE_RODATA("fe/festateruleselect", D_0045FC98);

INCLUDE_RODATA("fe/festateruleselect", D_0045FCA8);

INCLUDE_RODATA("fe/festateruleselect", D_0045FCB8);

INCLUDE_RODATA("fe/festateruleselect", D_0045FCC8);

INCLUDE_RODATA("fe/festateruleselect", D_0045FCD8);

INCLUDE_RODATA("fe/festateruleselect", D_0045FCE8);

INCLUDE_RODATA("fe/festateruleselect", D_0045FCF8);

INCLUDE_RODATA("fe/festateruleselect", D_0045FD08);

INCLUDE_ASM("fe/festateruleselect", cFEStateBraggingRights_onCreateScreen);

INCLUDE_ASM("fe/festateruleselect", onGainTransition__22cFEStateBraggingRightsb);
#ifdef SKIP_ASM
bool cFEStateBraggingRights::onGainTransition(bool gained)
{
    return false;
}
#endif

INCLUDE_ASM("fe/festateruleselect", onRender2D__22cFEStateBraggingRights);
#ifdef SKIP_ASM
void cFEStateBraggingRights::onRender2D()
{
    cUIState::onRender2D();
}
#endif

INCLUDE_ASM("fe/festateruleselect", func_00193338);

INCLUDE_ASM("fe/festateruleselect", onGainFocus__22cFEStateBraggingRightsP8cUIState);
#ifdef SKIP_ASM
void cFEStateBraggingRights::onGainFocus(cUIState* state)
{
    bool online = D_004A1A70 == 1;
    if (online) {
        cFEStateNet::onGainFocus(state);
    } else {
        cUIState::onGainFocus(state);
        if (mMenuCtrl[0].mbConfirmed && !mMenuCtrl[1].mbConfirmed) {
            unsigned short frame = mpScreen->getFrameByLabel(GetHashValue32("wait 1"));
            if (frame != 0xFFFF) {
                mpScreen->playFrame(frame, static_cast<cUIThread::tType>(1));
            }
        }
        if (!mMenuCtrl[0].mbConfirmed && mMenuCtrl[1].mbConfirmed) {
            unsigned short frame = mpScreen->getFrameByLabel(GetHashValue32("wait 2"));
            if (frame != 0xFFFF) {
                mpScreen->playFrame(frame, static_cast<cUIThread::tType>(1));
            }
        }
        mMenuCtrl[0].func_001927B0();
        mMenuCtrl[1].func_001927B0();
    }
}
#endif

INCLUDE_ASM("fe/festateruleselect", onWidgetCreate__22cFEStateBraggingRightsP8cUIThing);
#ifdef SKIP_ASM
// Takes the two players' widgets. The list boxes are named by two digits: the player, then the row.
void cFEStateBraggingRights::onWidgetCreate(cUIThing* widget)
{
    if (widget->getHashName() == GetHashValue32("1Menu")) {
        cUIMenu* menu = static_cast<cUIMenu*>(widget);
        mMenuCtrl[0].mpPlayerMenu = 0;
        menu->setFocus(true);
        mMenuCtrl[0].mpPlayerMenu = menu;
        menu->mAttr.mOrientation = 1;
        menu->mCreateThread = 1;
    } else if (widget->getHashName() == GetHashValue32("2Menu")) {
        cUIMenu* menu = static_cast<cUIMenu*>(widget);
        mMenuCtrl[1].mpPlayerMenu = 0;
        menu->setFocus(true);
        mMenuCtrl[1].mpPlayerMenu = menu;
        menu->mAttr.mOrientation = 1;
        menu->mCreateThread = 1;
    } else if (widget->getHashName() == GetHashValue32("Player1 title") ||
               widget->getHashName() == GetHashValue32("Player1 name")) {
        cBENewPlayerInterface* players =
            static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
        cBECharacterInterface* characters =
            static_cast<cBECharacterInterface*>(cBE::getBE()->getInterface(kInt_Character));
        static_cast<cUIText*>(widget)->setAsciiString(characters->getShortName(players->getHumanRider(false)));
    } else if (widget->getHashName() == GetHashValue32("Player2 title") ||
               widget->getHashName() == GetHashValue32("Player2 name")) {
        cBENewPlayerInterface* players =
            static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
        cBECharacterInterface* characters =
            static_cast<cBECharacterInterface*>(cBE::getBE()->getInterface(kInt_Character));
        static_cast<cUIText*>(widget)->setAsciiString(characters->getShortName(players->getHumanRider(true)));
    } else if (widget->getHashName() == GetHashValue32("player1 info")) {
        mMenuCtrl[0].mpGroup = static_cast<cUIGroup*>(widget);
    } else if (widget->getHashName() == GetHashValue32("player2 info")) {
        mMenuCtrl[1].mpGroup = static_cast<cUIGroup*>(widget);
    } else {
        char name[3];
        name[2] = '\0';
        for (int player = 0; player < 2; player++) {
            cBraggingRightsMenu& menuCtrl = mMenuCtrl[player];
            for (int row = 0; row < 8; row++) {
                name[0] = '1' + player;
                name[1] = '1' + row;
                unsigned int hash = GetHashValue32(name);
                if (widget->getHashName() == hash) {
                    cUIListBox* listBox = static_cast<cUIListBox*>(widget);
                    menuCtrl.mpListBox[row] = listBox;
                    listBox->setMiscData(player);
                    listBox->setOrientation(0);
                    listBox->setUseStaticColour(true);
                }
            }
        }
    }
}
#endif

INCLUDE_RODATA("fe/festateruleselect", D_0045FD38);

INCLUDE_RODATA("fe/festateruleselect", D_0045FD48);

INCLUDE_RODATA("fe/festateruleselect", D_0045FD58);

INCLUDE_RODATA("fe/festateruleselect", D_0045FD68);

INCLUDE_RODATA("fe/festateruleselect", D_0045FD78);

INCLUDE_RODATA("fe/festateruleselect", D_0045FD88);

INCLUDE_RODATA("fe/festateruleselect", D_0045FD98);

INCLUDE_ASM("fe/festateruleselect", func_001938F8);

INCLUDE_ASM("fe/festateruleselect", func_00193C00);

INCLUDE_RODATA("fe/festateruleselect", D_0045FDE8);

INCLUDE_RODATA("fe/festateruleselect", D_0045FE00);

INCLUDE_RODATA("fe/festateruleselect", D_0045FE20);

INCLUDE_RODATA("fe/festateruleselect", D_0045FE40);

INCLUDE_RODATA("fe/festateruleselect", D_0045FE60);

INCLUDE_RODATA("fe/festateruleselect", D_0045FE80);

INCLUDE_RODATA("fe/festateruleselect", D_0045FE98);

INCLUDE_ASM("fe/festateruleselect", onWidgetMenu__22cFEStateBraggingRightsP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateBraggingRights::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item)
{
    cBraggingRightsMenu* menuCtrl;
    bool first = false;
    if (mMenuCtrl[0].mpPlayerMenu == menu) {
        menuCtrl = &mMenuCtrl[0];
        first = true;
    } else {
        menuCtrl = &mMenuCtrl[1];
        if (mMenuCtrl[1].mpPlayerMenu != menu) {
            menuCtrl = 0;
        }
    }
    switch (event) {
    case 8:
    case 9:
        return 0x100;
    case 5: {
        bool online = D_004A1A70 == 1;
        if (online && first) {
            func_00265458(D_004A33CC, menu->mScrollItemCurrent);
        }
        menuCtrl->func_001927B0();
        return 0x101;
    }
    case 6:
        if (!mMenuCtrl[0].mbConfirmed || !mMenuCtrl[1].mbConfirmed) {
            return 1;
        }
        return 0x101;
    case 7: {
        bool online = D_004A1A70 == 1;
        if (online) {
            return 0;
        }
    }
    default:
        return 0x101;
    }
}
#endif

#ifdef SKIP_ASM
// The other player's index. Only an inline reproduces retail's code here.
static inline int otherPlayer(int player)
{
    return player == 0;
}
#endif

INCLUDE_ASM("fe/festateruleselect", func_00193DE0__22cFEStateBraggingRightsiii);
#ifdef SKIP_ASM
void cFEStateBraggingRights::func_00193DE0(int player, int option, int value)
{
    switch (option) {
    case 0:
        cBERules::mRules.Bragging[otherPlayer(player)].HeadStartSecs = value;
        break;
    case 1:
        cBERules::mRules.Bragging[otherPlayer(player)].StartFullBoost = value;
        break;
    case 2:
        cBERules::mRules.Bragging[otherPlayer(player)].FastRecovery = value;
        break;
    case 3:
        cBERules::mRules.Bragging[player].NoUberTricks = value;
        break;
    case 4:
        cBERules::mRules.Bragging[player].LooseAdrenalin = value;
        break;
    case 5:
        cBERules::mRules.Bragging[player].Level1Character = value;
        break;
    case 6:
        cBERules::mRules.Bragging[player].HalfPoints = value;
        break;
    case 7:
        cBERules::mRules.Bragging[otherPlayer(player)].StartingPoints = value;
        break;
    }
}
#endif

INCLUDE_ASM("fe/festateruleselect", func_00193F38__22cFEStateBraggingRightsii);
#ifdef SKIP_ASM
int cFEStateBraggingRights::func_00193F38(int player, int option)
{
    switch (option) {
    case 0:
        return cBERules::mRules.Bragging[otherPlayer(player)].HeadStartSecs;
    case 1:
        return cBERules::mRules.Bragging[otherPlayer(player)].StartFullBoost;
    case 2:
        return cBERules::mRules.Bragging[otherPlayer(player)].FastRecovery;
    case 3:
        return cBERules::mRules.Bragging[player].NoUberTricks;
    case 4:
        return cBERules::mRules.Bragging[player].LooseAdrenalin;
    case 5:
        return cBERules::mRules.Bragging[player].Level1Character;
    case 6:
        return cBERules::mRules.Bragging[player].HalfPoints;
    case 7:
        return cBERules::mRules.Bragging[otherPlayer(player)].StartingPoints;
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/festateruleselect", func_00194080__22cFEStateBraggingRights);
#ifdef SKIP_ASM
void cFEStateBraggingRights::func_00194080()
{
    if (mMenuCtrl[0].mbConfirmed && !mMenuCtrl[1].mbConfirmed) {
        unsigned short frame = mpScreen->getFrameByLabel(GetHashValue32("wait 1"));
        if (frame != 0xFFFF) {
            mpScreen->playFrame(frame, static_cast<cUIThread::tType>(1));
        }
        return;
    }
    if (!mMenuCtrl[0].mbConfirmed && mMenuCtrl[1].mbConfirmed) {
        unsigned short frame = mpScreen->getFrameByLabel(GetHashValue32("wait 2"));
        if (frame != 0xFFFF) {
            mpScreen->playFrame(frame, static_cast<cUIThread::tType>(1));
        }
    }
}
#endif

INCLUDE_ASM("fe/festateruleselect", handleEvent__22cFEStateBraggingRightsiPv);
#ifdef SKIP_ASM
int cFEStateBraggingRights::handleEvent(int event, void* data)
{
    bool online = D_004A1A70 == 1;
    if (online) {
        return cFEStateNet::handleEvent(event, data);
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/festateruleselect", onPopupEvent__22cFEStateBraggingRightsP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateBraggingRights::onPopupEvent(cUIState* state, unsigned int event)
{
    bool online = D_004A1A70 == 1;
    if (online) {
        if (state->miMiscData == 0x838) {
            func_00194440(state, event);
        } else {
            cFEStateNet::onPopupEvent(state, event);
        }
    }
}
#endif

INCLUDE_RODATA("fe/festateruleselect", D_0045FF10);

INCLUDE_RODATA("fe/festateruleselect", D_0045FF28);

INCLUDE_ASM("fe/festateruleselect", func_001941B0);

INCLUDE_ASM("fe/festateruleselect", func_00194440__22cFEStateBraggingRightsP8cUIStateUi);

