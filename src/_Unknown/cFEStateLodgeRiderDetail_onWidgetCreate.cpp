#include "common.h"
#include "be/beintcharacter.h"
#include "be/beintplayer.h"
#include "be/be.h"
#include "ui/uitext.h"
#include "ui/uithing.h"
#include "bx/hashname.h"
#include "fe/festatelodgeriderdetail.h"

INCLUDE_ASM("_Unknown/cFEStateLodgeRiderDetail_onWidgetCreate", onWidgetCreate__24cFEStateLodgeRiderDetailP8cUIThing);
#ifdef SKIP_ASM
// Tags the seven menu options and writes the current rider's name.
void cFEStateLodgeRiderDetail::onWidgetCreate(cUIThing* widget)
{
    unsigned int hashName = widget->getHashName();
    if (hashName == GetHashValue32("Option_1")) {
        widget->setMiscData(9);
    } else if (hashName == GetHashValue32("Option_2")) {
        widget->setMiscData(0xA);
    } else if (hashName == GetHashValue32("Option_3")) {
        widget->setMiscData(0xB);
    } else if (hashName == GetHashValue32("Option_4")) {
        widget->setMiscData(0xC);
    } else if (hashName == GetHashValue32("Option_5")) {
        widget->setMiscData(0xD);
    } else if (hashName == GetHashValue32("Option_6")) {
        widget->setMiscData(0xE);
    } else if (hashName == GetHashValue32("Option_7")) {
        widget->setMiscData(0xF);
    } else if (hashName == GetHashValue32("rider name")) {
        cBENewPlayerInterface* players =
            static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
        signed char character = players->getRiderCharID(players->getHumanRider(false));
        cBECharacterInterface* characters =
            static_cast<cBECharacterInterface*>(cBE::getBE()->getInterface(kInt_Character));
        static_cast<cUIText*>(widget)->setAsciiString(characters->func_0014EEC8(character, 0));
    }
}
#endif
