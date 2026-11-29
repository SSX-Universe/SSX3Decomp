#include "common.h"
#include "fe/festateruleselect.h"
#include "ui/uitext.h"
#include "ui/uimenu.h"
#include "ui/uilistbox.h"
#include "bx/hashname.h"
#include "be/beintplayer.h"
#include "be/beintcharacter.h"
#include "be/be.h"

INCLUDE_RODATA("fe/festateruleselect", D_0045FA80);

INCLUDE_RODATA("fe/festateruleselect", D_0045FA90);

INCLUDE_RODATA("fe/festateruleselect", D_0045FAA8);

INCLUDE_RODATA("fe/festateruleselect", D_0045FAC0);

INCLUDE_RODATA("fe/festateruleselect", D_0045FAD8);

INCLUDE_ASM("fe/festateruleselect", cFEStateRuleSelect_setupMenu);

INCLUDE_RODATA("fe/festateruleselect", D_0045FB10);

INCLUDE_RODATA("fe/festateruleselect", D_0045FB20);

INCLUDE_ASM("fe/festateruleselect", cFEStateRuleSelect_onCreateScreen);

INCLUDE_ASM("fe/festateruleselect", func_00191C48);

INCLUDE_ASM("fe/festateruleselect", func_00191C68);

INCLUDE_ASM("fe/festateruleselect", func_00191E08);

INCLUDE_ASM("fe/festateruleselect", func_00191E48);

INCLUDE_ASM("fe/festateruleselect", func_00192088);

INCLUDE_ASM("fe/festateruleselect", func_00192240);

INCLUDE_ASM("fe/festateruleselect", func_00192380);

INCLUDE_ASM("fe/festateruleselect", func_00192488);

INCLUDE_ASM("fe/festateruleselect", func_001926F0);

INCLUDE_ASM("fe/festateruleselect", func_00192740);

INCLUDE_ASM("fe/festateruleselect", func_001927B0);

INCLUDE_ASM("fe/festateruleselect", func_00192918);

INCLUDE_ASM("fe/festateruleselect", func_00192948);

INCLUDE_ASM("fe/festateruleselect", func_00192968);

INCLUDE_ASM("fe/festateruleselect", func_00192970);

INCLUDE_ASM("fe/festateruleselect", func_00192D00);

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

INCLUDE_ASM("fe/festateruleselect", func_00193310);

INCLUDE_ASM("fe/festateruleselect", func_00193318);

INCLUDE_ASM("fe/festateruleselect", func_00193338);

INCLUDE_ASM("fe/festateruleselect", func_00193568);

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

INCLUDE_ASM("fe/festateruleselect", func_00193CF8);

INCLUDE_ASM("fe/festateruleselect", func_00193DE0);

INCLUDE_ASM("fe/festateruleselect", func_00193F38);

INCLUDE_ASM("fe/festateruleselect", func_00194080);

INCLUDE_ASM("fe/festateruleselect", func_00194138);

INCLUDE_ASM("fe/festateruleselect", func_00194168);

INCLUDE_RODATA("fe/festateruleselect", D_0045FF10);

INCLUDE_RODATA("fe/festateruleselect", D_0045FF28);

INCLUDE_ASM("fe/festateruleselect", func_001941B0);

INCLUDE_ASM("fe/festateruleselect", func_00194440);

