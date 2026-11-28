#include "common.h"
#include "fe/festatecharselect.h"
#include "be/be.h"
#include "be/beintcharacter.h"
#include "be/beintnewrace.h"
#include "bx/hashname.h"
#include "ui/uitext.h"

INCLUDE_ASM("fe/festatecharselect", cFEStateCharSelect_onCreateScreen);

INCLUDE_ASM("fe/festatecharselect", func_00181238);

INCLUDE_ASM("fe/festatecharselect", func_001812A8);

INCLUDE_ASM("fe/festatecharselect", func_00181308);

INCLUDE_ASM("fe/festatecharselect", func_00181400);

INCLUDE_ASM("fe/festatecharselect", func_00181420);

INCLUDE_ASM("fe/festatecharselect", func_00181450);

INCLUDE_ASM("fe/festatecharselect", onWidgetCreate__18cFEStateCharSelectP8cUIThing);
#ifdef SKIP_ASM
// The character at each place in the names menu (see docs/unnamed_symbols.md).
extern char D_00440F68[10];

// Sets up the names menu, the title (hidden on the multiplayer path; the multiplayer title is worded per player) and the
// ten character name entries "0" to "9".
void cFEStateCharSelect::onWidgetCreate(cUIThing* widget)
{
    unsigned int hashName = widget->getHashName();
    if (hashName == GetHashValue32("names menu")) {
        widget->setOrientation(0);
        widget->setWrap(true);
        return;
    }
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (hashName == GetHashValue32("titlesel_character") && race->getGamePath() == kGAMEPATH_MULTIPLAYER) {
        widget->setVisible(false);
    } else if (hashName == GetHashValue32("titlesel_character_multi")) {
        if (race->getGamePath() == kGAMEPATH_MULTIPLAYER) {
            switch (mUserNum) {
            case 0:
                static_cast<cUIText*>(widget)->setUnicodeStringByID(
                    GetHashValue32("kT_TITLEPlayer1SelectCharacter"));
                break;
            case 1:
                static_cast<cUIText*>(widget)->setUnicodeStringByID(
                    GetHashValue32("kT_TITLEPlayer2SelectCharacter"));
                break;
            }
        } else {
            widget->setVisible(false);
        }
    } else {
        char name[2] = "0";
        for (int i = 0; i < 10; i++) {
            name[0] = '0' + i;
            if (hashName == GetHashValue32(name)) {
                cBECharacterInterface* character =
                    static_cast<cBECharacterInterface*>(cBE::getBE()->getInterface(kInt_Character));
                static_cast<cUIText*>(widget)->setAsciiString(character->func_0014EEC8(D_00440F68[i], 0));
                widget->setMiscData(i);
                widget->setVisible(false);
                break;
            }
        }
    }
}
#endif

INCLUDE_RODATA("fe/festatecharselect", D_0045D600);

INCLUDE_RODATA("fe/festatecharselect", D_0045D610);

INCLUDE_RODATA("fe/festatecharselect", D_0045D620);

INCLUDE_RODATA("fe/festatecharselect", D_0045D638);

INCLUDE_RODATA("fe/festatecharselect", D_0045D658);

INCLUDE_RODATA("fe/festatecharselect", D_0045D678);

